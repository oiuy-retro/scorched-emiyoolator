/*
 * Rewritten functions of the keyboard code (22f6), the graphics library's
 * boxes (4a7d) and the drawing switch (3f8e: lines, boxes, pictures), and
 * the round of play (1b5a: the speed check, a turn's shots, the turn's
 * screen, what happens after the shots). See rewrite_impl.h for how they
 * still work on the simulated machine.
 *
 * The functions were drafted from the translated code by
 * tools/rw_from_gen.py (the same instructions, with the game's variables by
 * name and the original's jumps kept as labels named by its addresses) and
 * then read over; hal.c's hooks stay where the original has them. Where
 * the original's name is unknown the function keeps its address; the note
 * on each says what it does as far as its calls show. The keyboard
 * handler itself (22f6:012e) and the timer handler stay translated: they
 * are interrupt handlers.
 */
#include "rewrite_impl.h"
#include "tank.h"
#include "dg_names.h"
#include "hal.h"
#include "x87.h"

/* 1b5a:000d: memory for the round (the runtime's 0110:1e97) */
int rw_round_000d(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x001b);
	push16(0x2a30);
	IC(2);
	CALLF(0x0110, 0x1e97, 0x0023);
	rCX = pop16();
	SET_DGW(0xceba, rDX);
	SET_DGW(0xceb8, rAX);
	rBP = pop16();
	IC(5);
	return retf();
}

/* 1b5a:002d: pixels looked at (getpixel eef8) */
int rw_round_002d(void)
{
	enter(0x2);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x003e);
	rAX = DGW(0xef40);
	SET_DGW(0xceb4, rAX);
	rSI = DGW(0xef38);
	IC(4);
	goto L_0076;
L_004a:;
	push16(rSI);
	push16(DGW(0xef42));
	IC(3);
	GETPIXEL_PTR(0x0053);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDI = rAX;
	{ (void)alu_sub(rDI, 0x50, 0, 2, 0x30); }
	IC(4);
	if (cond(12))
		goto L_0067;
	{ (void)alu_sub(rDI, 0x68, 0, 2, 0x38); }
	IC(2);
	if (cond(15))
		goto L_0067;
	rAX = 0x1;
	IC(2);
	goto L_0069;
L_0067:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_0069:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_0075;
	SET_DGW(0xceb4, rSI);
	rSI = DGW(0xef40);
	IC(2);
L_0075:;
	rSI = (uint16_t)alu_dec(rSI, 2, 0x0);
	IC(1);
L_0076:;
	{ (void)alu_sub(rSI, DGW(0xef40), 0, 2, 0x3f); }
	IC(2);
	if (cond(15)) {
		LOOP(0x004a);
		goto L_004a;
	}
	rAX = DGW(0xef40);
	SET_DGW(0xceb6, rAX);
	rSI = DGW(0xef38);
	IC(4);
	goto L_00b7;
L_0088:;
	push16(rSI);
	push16(DGW(0xef3c));
	IC(3);
	GETPIXEL_PTR(0x0091);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	(void)alu_sub(BPW(-0x2), 0x50, 0, 2, 0x30);
	IC(4);
	if (cond(12))
		goto L_00a8;
	(void)alu_sub(BPW(-0x2), 0x68, 0, 2, 0x38);
	IC(2);
	if (cond(15))
		goto L_00a8;
	rAX = 0x1;
	IC(2);
	goto L_00aa;
L_00a8:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_00aa:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_00b6;
	SET_DGW(0xceb6, rSI);
	rSI = DGW(0xef40);
	IC(2);
L_00b6:;
	rSI = (uint16_t)alu_dec(rSI, 2, 0x0);
	IC(1);
L_00b7:;
	{ (void)alu_sub(rSI, DGW(0xef40), 0, 2, 0x3f); }
	IC(2);
	if (cond(15)) {
		LOOP(0x0088);
		goto L_0088;
	}
	IC(1);
	goto L_00bf;
L_00bf:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 1b5a:00c3: a timed loop of pixels read and put (3f70:000d, eef8, eef4), used by the speed check */
int rw_round_00c3(void)
{
	enter(0x8);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x00d4);
	SET_BPW(-0x6, 0x0);
	SET_BPW(-0x8, 0x0);
	rDI = DGW(DG_TIMER_TICKS);
	IC(4);
	goto L_010d;
L_00e4:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0100;
L_00e8:;
	push16(0);
	push16(0);
	IC(3);
	GETPIXEL_PTR(0x00f0);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(rAX);
	push16(0);
	push16(0);
	IC(5);
	POINT_PTR(0x00fc);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_0100:;
	{ (void)alu_sub(rSI, 0xf, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x00e8);
		goto L_00e8;
	}
	{ uint32_t A = SSA(rBP - 0x8); uint32_t r = alu_add(rds16(A), 0x1, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x6); uint32_t r = alu_add(rds16(A), 0x0, cpu.cf, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(2);
L_010d:;
	(void)alu_sub(DGW(DG_TIMER_TICKS), rDI, 0, 2, 0x30);
	IC(2);
	if (cond(12))
		goto L_011d;
	rAX = DGW(DG_TIMER_TICKS);
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x14, 0, 2, 0x30); }
	IC(4);
	if (cond(12)) {
		LOOP(0x00e4);
		goto L_00e4;
	}
L_011d:;
	(void)alu_sub(DGW(0x1c84), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_018e;
	SET_BPW(-0x2, 0x0);
	SET_BPW(-0x4, 0x0);
	rDI = DGW(DG_TIMER_TICKS);
	IC(4);
	goto L_017c;
L_0134:;
	x87_fld_m32(DSA(0x1c8e));
	x87_fst_m64(DSA(0xcebe), 1);
	x87_fld_m64(DSA(0x1c92));
	x87_fst_m64(DSA(0xcec6), 1);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(7);
	goto L_016f;
L_014e:;
	x87_fld_m64(DSA(0x1c9a));
	x87_op_m64(X87_ADD, DSA(0xcebe));
	x87_fst_m64(DSA(0xcebe), 1);
	x87_fld_m32(DSA(0x1ca2));
	x87_op_m64(X87_MUL, DSA(0xcec6));
	x87_fst_m64(DSA(0xcec6), 1);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(8);
L_016f:;
	{ (void)alu_sub(rSI, 0x32, 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x014e);
		goto L_014e;
	}
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_add(rds16(A), 0x1, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_add(rds16(A), 0x0, cpu.cf, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(2);
L_017c:;
	(void)alu_sub(DGW(DG_TIMER_TICKS), rDI, 0, 2, 0x3f);
	IC(2);
	if (cond(12))
		goto L_018c;
	rAX = DGW(DG_TIMER_TICKS);
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x14, 0, 2, 0x3f); }
	IC(4);
	if (cond(12)) {
		LOOP(0x0134);
		goto L_0134;
	}
L_018c:;
	IC(1);
	goto L_019a;
L_018e:;
	rDX = BPW(-0x6);
	rAX = BPW(-0x8);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	IC(4);
L_019a:;
	push16(BPW(-0x6));
	push16(BPW(-0x8));
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(sDS);
	push16(0x1ca6);
	IC(7);
	CALLF(0x3f70, 0x000d, 0x01af);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x8), 0, 2, 0x1);
	rDX = (uint16_t)alu_add(rDX, BPW(-0x6), cpu.cf, 2, 0x3f);
	IC(6);
	goto L_01c0;
L_01c0:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 1b5a:01c4: measure_mips: the speed check ("Getting MIPS") */
int rw_measure_mips(void)
{
	enter(0xc);
	STACK_CHECK(3, 0x01d3);
	(void)alu_sub(DGW(0x1c78), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_01dc;
	leave();
	IC(2);
	return retf();
L_01dc:;
	push16(sDS);
	push16(0x1cb9);
	IC(3);
	CALLF(0x3f70, 0x000d, 0x01e5);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = DGW(0x1c86);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0x1c88)), 2, 0x3f);
	IC(4);
	if (cond(5))
		goto L_01fc;
	IC(2);
	CALL_OWN(0x00c3, 0x01f5);
	SET_DGW(0x1c88, rDX);
	SET_DGW(0x1c86, rAX);
	IC(2);
L_01fc:;
	rAX = DGW(DG_CFG_FIRE_DELAY);
	SET_BPW(-0xc, rAX);
	x87_fild_m16(SSA(rBP - 0xc));
	rDX = DGW(0x1c88);
	rAX = DGW(0x1c86);
	SET_BPW(-0xc, rAX);
	SET_BPW(-0xa, rDX);
	x87_fild_m32(SSA(rBP - 0xc));
	x87_reg(6, 0xc9);
	rAX = DGW(0x1c78);
	SET_BPW(-0xc, rAX);
	x87_fild_m16(SSA(rBP - 0xc));
	x87_op_m32(X87_MUL, DSA(0x1cc8));
	x87_reg(6, 0xf9);
	x87_fst_m64(SSA(rBP - 0x8), 1);
	push16(DGW(0x1c78));
	push16(DGW(DG_CFG_FIRE_DELAY));
	x87_fld_m64(SSA(rBP - 0x8));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x18), 1);
	push16(sDS);
	push16(0x1ccc);
	IC(25);
	CALLF(0x3f70, 0x000d, 0x0250);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x20);
	x87_fld_m64(SSA(rBP - 0x8));
	x87_reg(1, 0xee);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0xc));
	rAX = BPW(-0xc);
	exec_sahf();
	IC(9);
	if (cond(3))
		goto L_02b1;
	(void)alu_sub(DGW(0x50f0), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_02b1;
	x87_fld_m32(DSA(0x1cf2));
	x87_op_m64(X87_MUL, DSA(0x512a));
	x87_op_m64(X87_DIV, SSA(rBP - 0x8));
	x87_fst_m64(DSA(0xce9c), 1);
	rAX = DGW(DG_WIND);
	SET_BPW(-0xc, rAX);
	x87_fild_m16(SSA(rBP - 0xc));
	x87_fld_m64(SSA(rBP - 0x8));
	x87_op_m32(X87_MUL, DSA(0x1cf6));
	x87_reg(6, 0xf9);
	x87_fst_m64(DSA(0xcea4), 1);
	x87_fld_m32(DSA(0x1cf2));
	x87_op_m64(X87_MUL, SSA(rBP - 0x8));
	x87_reg(1, 0xe8);
	x87_reg(6, 0xf1);
	IC(17);
	goto L_02db;
L_02b1:;
	x87_fld_m32(DSA(0x1cf2));
	x87_op_m64(X87_MUL, DSA(0x512a));
	x87_fst_m64(DSA(0xce9c), 1);
	rAX = DGW(DG_WIND);
	SET_BPW(-0xc, rAX);
	x87_fild_m16(SSA(rBP - 0xc));
	x87_op_m32(X87_DIV, DSA(0x1cf6));
	x87_fst_m64(DSA(0xcea4), 1);
	x87_fld_m64(DSA(0x1cfa));
	IC(10);
L_02db:;
	x87_fst_m64(DSA(0xceac), 1);
	push16(sDS);
	push16(0x1d02);
	IC(5);
	CALLF(0x3f70, 0x000d, 0x02eb);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	leave();
	IC(3);
	return retf();
}

/* 1b5a:02f2: a turn's shots: their start (sin, cos), sounds, the shots stepped (shots_step) and what follows (23f8) */
int rw_round_02f2(void)
{
	enter(0x16);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0303);
	rAX = BPW(0xc);
	SET_BPW(-0xa, rAX);
	x87_fild_m16(SSA(rBP - 0xa));
	x87_op_m64(X87_MUL, DSA(0x1d08));
	x87_fst_m64(SSA(rBP - 0x8), 1);
	rBX = DGW(0xe344);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1202)); (void)alu_sub(rd16(A), 0x3086, 0, 2, 0x8); }
	IC(10);
	if (cond(5))
		goto L_032f;
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1200)); (void)alu_sub(rd16(A), 0xd, 0, 2, 0x1e); }
	IC(2);
	if (cond(4))
		goto L_035d;
L_032f:;
	rBX = DGW(0xe344);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1202)); (void)alu_sub(rd16(A), 0x3cba, 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_0346;
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1200)); (void)alu_sub(rd16(A), 0xe, 0, 2, 0x1e); }
	IC(2);
	if (cond(4))
		goto L_035d;
L_0346:;
	rBX = DGW(0xe344);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1202)); (void)alu_sub(rd16(A), 0x2880, 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_0379;
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1200)); (void)alu_sub(rd16(A), 0x9, 0, 2, 0x1e); }
	IC(2);
	if (cond(5))
		goto L_0379;
L_035d:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	rBX = DGW(0xe344);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x21);
	IC(5);
	{ uint32_t a_ = LIN(sDS, (uint16_t)(rBX + 0x1200)); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x036e); }
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(4);
	CALL_OWN(0x23f8, 0x0376);
	IC(1);
	goto L_06f8;
L_0379:;
	rBX = DGW(0xe344);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1202)); (void)alu_sub(rd16(A), 0x2429, 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_03b6;
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1200)); (void)alu_sub(rd16(A), 0x4, 0, 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_03b6;
	x87_fld_m64(SSA(rBP - 0x8));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x22), 1);
	push16(BPW(0xa));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(8);
	CALLF(0x2429, 0x0516, 0x03ab);
	rSP = (uint16_t)alu_add(rSP, 0xe, 0, 2, 0x3f);
	IC(4);
	CALL_OWN(0x23f8, 0x03b3);
	IC(1);
	goto L_06f8;
L_03b6:;
	rAX = BPW(0x8);
	SET_DGW(0xce96, rAX);
	(void)alu_sub(DGW(DG_CFG_EDGES_EXTEND), 0x0, 0, 2, 0x3f);
	IC(4);
	if (cond(14))
		goto L_03c7;
	IC(2);
	CALL_OWN(0x002d, 0x03c7);
L_03c7:;
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x1, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_03f6;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_03ec;
L_03d2:;
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x64, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x3e8, 0, 2, 0x3f);
	push16(rAX);
	IC(5);
	CALLF(0x0110, 0xa281, 0x03e0);
	rCX = pop16();
	push16(0x5);
	IC(3);
	CALLF(0x0110, 0x9af6, 0x03e8);
	rCX = pop16();
	rSI = (uint16_t)alu_add(rSI, 0xf, 0, 2, 0x0);
	IC(2);
L_03ec:;
	{ (void)alu_sub(rSI, 0x64, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x03d2);
		goto L_03d2;
	}
	IC(1);
	CALLF(0x4681, 0x0168, 0x03f6);
L_03f6:;
	push16(0x3f);
	push16(0x3f);
	push16(0x3f);
	push16(0xff);
	IC(5);
	CALLF(0x467b, 0x0005, 0x0404);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	SET_DGW(0x1c7a, 0x0);
	SET_DGW(0xdd52, 0x0);
	SET_DGW(0xce98, 0x0);
	SET_DGW(0xce9a, 0x0);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff2));
	push16(rAX);
	x87_fld_m64(SSA(rBP - 0x8));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x2a), 1);
	IC(16);
	CALLF(0x0110, 0x1204, 0x043b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = BPW(0xa);
	SET_BPW(-0xa, rAX);
	x87_fild_m16(SSA(rBP - 0xa));
	x87_reg(6, 0xc9);
	IC(6);
	GAME_STACK_PUSHED(0x0450); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	x87_fld_m64(SSA(rBP - 0x8));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x2c), 1);
	IC(6);
	CALLF(0x0110, 0x13d1, 0x0463);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = BPW(0xa);
	SET_BPW(-0xa, rAX);
	x87_fild_m16(SSA(rBP - 0xa));
	x87_reg(6, 0xc9);
	IC(6);
	GAME_STACK_PUSHED(0x0478); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	push16(0);
	push16(0);
	IC(4);
	CALLF(0x3edc, 0x00a1, 0x0482);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x0);
	rAX = BPW(-0x10);
	SET_BPW(-0xa, rAX);
	x87_fild_m16(SSA(rBP - 0xa));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x22), 1);
	rAX = BPW(-0xe);
	SET_BPW(-0xa, rAX);
	x87_fild_m16(SSA(rBP - 0xa));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x2a), 1);
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(0);
	push16(DGW(0xe4ee));
	push16(DGW(0x1c76));
	push16(DGW(0xe344));
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(24);
	CALL_OWN(0x0763, 0x04cc);
	rSP = (uint16_t)alu_add(rSP, 0x20, 0, 2, 0x0);
	rDI = rAX;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x30);
	IC(4);
	if (cond(12))
		goto L_0551;
	rBX = DGW(0xe344);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1202)); (void)alu_sub(rd16(A), 0x2492, 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_052f;
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1200)); (void)alu_sub(rd16(A), 0x6, 0, 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_052f;
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	SET_ESW(0x54, 0x2);
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(0xa);
	SET_BPW(-0xa, rAX);
	x87_fild_m16(SSA(rBP - 0xa));
	x87_fst_m64(LIN(sES, (uint16_t)(rBX + 0x56)), 1);
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fld_m64(SSA(rBP - 0x8));
	x87_fst_m64(LIN(sES, (uint16_t)(rBX + 0x5e)), 1);
	IC(21);
L_052f:;
	rBX = DGW(0xe344);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	rDX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1208))));
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1206))));
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0x6c, 2, 0x0);
	{ uint32_t A = DSA(0xceb8); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rSI = (uint16_t)alu_add(rSI, rBX, 0, 2, 0x0);
	wr16(LIN(sES, (uint16_t)(rSI + 0x0052)), rDX);
	wr16(LIN(sES, (uint16_t)(rSI + 0x0050)), rAX);
	IC(10);
L_0551:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x30);
	IC(2);
	if (cond(13))
		goto L_0558;
	IC(1);
	goto L_06e1;
L_0558:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x6, 0, 2, 0x8); }
	IC(3);
	if (cond(4))
		goto L_0565;
	IC(1);
	goto L_06e1;
L_0565:;
	(void)alu_sub(DGW(0xe344), 0x2, 0, 2, 0x30);
	IC(2);
	if (cond(12))
		goto L_056f;
	IC(1);
	goto L_06e1;
L_056f:;
	(void)alu_sub(DGW(DG_CFG_DIE_COMMENTS), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_058c;
	SET_DGW(0xcebc, 0x1);
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x003a)); uint32_t r = alu_logic((uint32_t)(rd16(A)) | (uint32_t)(0x1), 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(6);
L_058c:;
	SET_DGW(0x1c76, 0x1);
	SET_BPW(-0xc, 0x0);
	IC(3);
	goto L_06d8;
L_059a:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	SET_BPW(-0x16, rAX);
	rSI = rAX;
	(void)alu_sub(BPW(-0xc), 0x0, 0, 2, 0x8);
	IC(5);
	if (cond(5))
		goto L_05ef;
	x87_fld_m64(DSA(0x1d10));
	x87_fst_m64(SSA(rBP - 0x14), 1);
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + TANK_ANGLE)); (void)alu_sub(rd16(A), 0x4b, 0, 2, 0x38); }
	IC(6);
	if (cond(14))
		goto L_05cd;
	les_bx_ds(DG_CUR_TANK);
	rAX = TANK_ES->side;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x0);
	rSI = rAX;
	IC(5);
	goto L_05ed;
L_05cd:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + TANK_ANGLE)); (void)alu_sub(rd16(A), 0xf, 0, 2, 0x30); }
	IC(3);
	if (cond(13))
		goto L_05db;
	IC(1);
	goto L_05e8;
L_05db:;
	les_bx_ds(DG_CUR_TANK);
	rAX = TANK_ES->side;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x0);
	rSI = rAX;
	IC(4);
L_05e8:;
	SET_BPW(-0x16, 0xffff);
	IC(1);
L_05ed:;
	IC(1);
	goto L_062d;
L_05ef:;
	x87_fld_m64(DSA(0x1d18));
	x87_fst_m64(SSA(rBP - 0x14), 1);
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + TANK_ANGLE)); (void)alu_sub(rd16(A), 0x4b, 0, 2, 0x38); }
	IC(6);
	if (cond(14))
		goto L_0611;
	les_bx_ds(DG_CUR_TANK);
	rSI = TANK_ES->side;
	IC(3);
	goto L_062d;
L_0611:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + TANK_ANGLE)); (void)alu_sub(rd16(A), 0xf, 0, 2, 0x30); }
	IC(3);
	if (cond(13))
		goto L_061f;
	IC(1);
	goto L_0628;
L_061f:;
	les_bx_ds(DG_CUR_TANK);
	rSI = TANK_ES->side;
	IC(2);
L_0628:;
	SET_BPW(-0x16, 0x1);
	IC(1);
L_062d:;
	x87_fld_m64(SSA(rBP - 0x8));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x22), 1);
	IC(5);
	CALLF(0x0110, 0x1204, 0x063f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = BPW(0xa);
	SET_BPW(-0xa, rAX);
	x87_fild_m16(SSA(rBP - 0xa));
	x87_op_m64(X87_MUL, SSA(rBP - 0x14));
	x87_reg(6, 0xc9);
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x22), 1);
	x87_fld_m64(SSA(rBP - 0x8));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x2a), 1);
	IC(13);
	CALLF(0x0110, 0x13d1, 0x066c);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = BPW(0xa);
	SET_BPW(-0xa, rAX);
	x87_fild_m16(SSA(rBP - 0xa));
	x87_op_m64(X87_MUL, SSA(rBP - 0x14));
	x87_reg(6, 0xc9);
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x2a), 1);
	rAX = BPW(0x8);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x16), 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x3f);
	push16(rAX);
	push16(0);
	push16(DGW(0xe4ee));
	push16(DGW(0x1c76));
	push16(DGW(0xe344));
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(24);
	CALL_OWN(0x0763, 0x06b1);
	rSP = (uint16_t)alu_add(rSP, 0x20, 0, 2, 0x0);
	rDI = rAX;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x30);
	IC(4);
	if (cond(12))
		goto L_06d5;
	(void)alu_sub(DGW(DG_CFG_DIE_COMMENTS), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_06d5;
	{ uint32_t A = DSA(0xcebc); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x003a)); uint32_t r = alu_logic((uint32_t)(rd16(A)) | (uint32_t)(0x1), 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(6);
L_06d5:;
	{ uint32_t A = SSA(rBP - 0xc); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(1);
L_06d8:;
	(void)alu_sub(BPW(-0xc), 0x2, 0, 2, 0x30);
	IC(2);
	if (cond(13))
		goto L_06e1;
	IC(1);
	LOOP(0x059a);
	goto L_059a;
L_06e1:;
	(void)alu_sub(DGW(DG_CFG_DIE_COMMENTS), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_06f6;
	IC(1);
	goto L_06ef;
L_06ea:;
	IC(3);
	CALL_OWN(0x0b1f, 0x06ef);
L_06ef:;
	(void)alu_sub(DGW(0x1c78), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(15)) {
		LOOP(0x06ea);
		goto L_06ea;
	}
L_06f6:;
	IC(1);
	goto L_06f8;
L_06f8:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 1b5a:0763: a loop round the speed check (01c4) */
int rw_round_0763(void)
{
	enter(0x2);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0774);
	(void)alu_sub(DGW(0x1c78), 0x64, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_077d;
	IC(1);
	goto L_07b5;
L_077d:;
	rAX = DGW(0x1c78);
	{ (void)alu_sub(rAX, DGW(0x1c7c), 0, 2, 0x8); }
	IC(3);
	if (cond(5))
		goto L_0790;
	rDI = DGW(0x1c7c);
	{ uint32_t A = DSA(0x1c7c); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(3);
	goto L_07bb;
L_0790:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(2);
	goto L_07a9;
L_0794:;
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x003c)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(6);
	if (cond(5))
		goto L_07a8;
	IC(1);
	goto L_07af;
L_07a8:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(1);
L_07a9:;
	{ (void)alu_sub(rDI, DGW(0x1c7c), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0794);
		goto L_0794;
	}
L_07af:;
	{ (void)alu_sub(rDI, DGW(0x1c7c), 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_07bb;
L_07b5:;
	rAX = 0xffff;
	IC(2);
	goto L_0a8c;
L_07bb:;
	{ uint32_t A = DSA(0x1c78); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x002e)); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	rBX = rDI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xe34a)), 0x0);
	rBX = rDI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xe412)), 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	SET_ESW(0x48, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fld_m64(SSA(rBP + 0x16));
	x87_fst_m64(LIN(sES, (uint16_t)(rBX + 0x4)), 1);
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fld_m64(SSA(rBP + 0x1e));
	x87_fst_m64(LIN(sES, (uint16_t)(rBX + 0xc)), 1);
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(0x12);
	wr16(LIN(sES, rBX), rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(0x14);
	SET_ESW(0x2, rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(0x12);
	SET_BPW(-0x2, rAX);
	x87_fild_m16(SSA(rBP - 0x2));
	x87_fst_m64(LIN(sES, (uint16_t)(rBX + 0x14)), 1);
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(0x14);
	SET_BPW(-0x2, rAX);
	x87_fild_m16(SSA(rBP - 0x2));
	x87_fst_m64(LIN(sES, (uint16_t)(rBX + 0x1c)), 1);
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	SET_ESW(0x3c, 0x1);
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_ESW(0x2c, rDX);
	SET_ESW(0x2a, rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(0xa);
	SET_ESW(0x26, rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(0xc);
	SET_ESW(0x2e, rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	SET_ESW(0x52, 0x0);
	SET_ESW(0x50, 0x0);
	rAX = BPW(0xe);
	{ (void)alu_sub(rAX, DGW(0xd548), 0, 2, 0x8); }
	IC(92);
	if (cond(5))
		goto L_08e4;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(2);
	goto L_08e7;
L_08e4:;
	rAX = BPW(0xe);
	IC(1);
L_08e7:;
	rDX = rDI;
	rDX = (uint16_t)alu_imul(rDX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	SET_ESW(0x24, rAX);
	rAX = BPW(0xe);
	{ (void)alu_sub(rAX, DGW(0xd548), 0, 2, 0x8); }
	IC(8);
	if (cond(4))
		goto L_0910;
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	SET_ESW(0x2e, 0x1);
	IC(5);
L_0910:;
	les_bx(0x6);
	rAX = ESW(0x3a);
	rDX = rDI;
	rDX = (uint16_t)alu_imul(rDX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	SET_ESW(0x44, rAX);
	les_bx(0x6);
	rAX = ESW(0x3c);
	rDX = rDI;
	rDX = (uint16_t)alu_imul(rDX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	SET_ESW(0x46, rAX);
	les_bx(0x6);
	rDX = ESW(0xb0);
	rAX = ESW(0xae);
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0x6c, 2, 0x0);
	{ uint32_t A = DSA(0xceb8); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rSI = (uint16_t)alu_add(rSI, rBX, 0, 2, 0x0);
	wr16(LIN(sES, (uint16_t)(rSI + 0x0040)), rDX);
	wr16(LIN(sES, (uint16_t)(rSI + 0x003e)), rAX);
	rAX = BPW(0xe);
	{ (void)alu_sub(rAX, DGW(0xd552), 0, 2, 0x8); }
	IC(26);
	if (cond(5))
		goto L_097e;
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	SET_ESW(0x4e, 0x1f60);
	SET_ESW(0x4c, 0xcf);
	IC(7);
	goto L_0995;
L_097e:;
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	SET_ESW(0x4e, 0x0);
	SET_ESW(0x4c, 0x0);
	IC(6);
L_0995:;
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(0x10);
	SET_ESW(0x3a, rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fld_m64(DSA(0x1d24));
	x87_fst_m64(LIN(sES, (uint16_t)(rBX + 0x32)), 1);
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	SET_ESW(0x30, 0x0);
	(void)alu_sub(DGW(DG_CFG_TRACE), 0x0, 0, 2, 0x8);
	IC(20);
	if (cond(5))
		goto L_09df;
	rAX = BPW(0xa);
	{ (void)alu_sub(rAX, DGW(0xd546), 0, 2, 0x8); }
	IC(3);
	if (cond(5))
		goto L_0a0d;
L_09df:;
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x002a)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xa0);
	rAX = (uint16_t)alu_add(rAX, 0x6e, 0, 2, 0x0);
	rDX = rDI;
	rDX = (uint16_t)alu_imul(rDX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	SET_ESW(0x28, rAX);
	SET_DGW(0x50f8, 0x1);
	IC(14);
	goto L_0a1e;
L_0a0d:;
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	SET_ESW(0x28, 0x78);
	IC(5);
L_0a1e:;
	rBX = BPW(0xa);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1202)); (void)alu_sub(rd16(A), 0x30cd, 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_0a34;
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1200)); (void)alu_sub(rd16(A), 0x3, 0, 2, 0x8); }
	IC(2);
	if (cond(4))
		goto L_0a60;
L_0a34:;
	rBX = BPW(0xa);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1202)); (void)alu_sub(rd16(A), 0x3e2e, 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_0a4a;
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1200)); (void)alu_sub(rd16(A), 0x2, 0, 2, 0x8); }
	IC(2);
	if (cond(4))
		goto L_0a60;
L_0a4a:;
	rBX = BPW(0xa);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1202)); (void)alu_sub(rd16(A), 0x16b0, 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_0a73;
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1200)); (void)alu_sub(rd16(A), 0x81, 0, 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_0a73;
L_0a60:;
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	SET_ESW(0x4a, 0x0);
	IC(6);
	goto L_0a84;
L_0a73:;
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	SET_ESW(0x4a, 0xffff);
	IC(5);
L_0a84:;
	IC(2);
	CALL_OWN(0x01c4, 0x0a88);
	rAX = rDI;
	IC(2);
	goto L_0a8c;
L_0a8c:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 1b5a:1b74: a fill of the field's pixels, calling itself, with sky_point where the sky comes back */
int rw_round_1b74(void)
{
	enter(0x2a);
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(7, 0x1b8b);
	(void)alu_sub(BPW(0xa), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_1b94;
	IC(1);
	goto L_1d48;
L_1b94:;
	(void)alu_sub(DGW(0x514e), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_1b9e;
	IC(1);
	goto L_1f56;
L_1b9e:;
	push16(0x1);
	push16(rDI);
	push16(rSI);
	IC(5);
	CALL_OWN(0x1b74, 0x1ba6);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	SET_BPW(-0x2, rDI);
	SET_BPW(-0x4, rSI);
	rAX = BPW(-0x4);
	{ (void)alu_sub(rAX, DGW(0xef42), 0, 2, 0x30); }
	IC(6);
	if (cond(12))
		goto L_1bd3;
	rAX = BPW(-0x4);
	{ (void)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x38); }
	IC(3);
	if (cond(15))
		goto L_1bd3;
	rAX = BPW(-0x2);
	{ (void)alu_sub(rAX, DGW(0xef40), 0, 2, 0x30); }
	IC(3);
	if (cond(12))
		goto L_1bd3;
	rAX = BPW(-0x2);
	{ (void)alu_sub(rAX, DGW(0xef38), 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_1bd5;
L_1bd3:;
	IC(1);
	goto L_1bf9;
L_1bd5:;
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(3);
	GETPIXEL_PTR(0x1bdf);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x77, 0, 2, 0x3f); }
	IC(3);
	if (cond(6))
		goto L_1bf9;
	push16(0xff);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(4);
	POINT_PTR(0x1bf4);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(2);
	goto L_1bf9;
L_1bf9:;
	SET_BPW(-0x6, rDI);
	rAX = (uint16_t)((uint16_t)(rSI + 0xffff));
	SET_BPW(-0x8, rAX);
	rAX = BPW(-0x8);
	{ (void)alu_sub(rAX, DGW(0xef42), 0, 2, 0x30); }
	IC(6);
	if (cond(12))
		goto L_1c26;
	rAX = BPW(-0x8);
	{ (void)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x38); }
	IC(3);
	if (cond(15))
		goto L_1c26;
	rAX = BPW(-0x6);
	{ (void)alu_sub(rAX, DGW(0xef40), 0, 2, 0x30); }
	IC(3);
	if (cond(12))
		goto L_1c26;
	rAX = BPW(-0x6);
	{ (void)alu_sub(rAX, DGW(0xef38), 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_1c28;
L_1c26:;
	IC(1);
	goto L_1c4c;
L_1c28:;
	push16(BPW(-0x6));
	push16(BPW(-0x8));
	IC(3);
	GETPIXEL_PTR(0x1c32);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x77, 0, 2, 0x3f); }
	IC(3);
	if (cond(6))
		goto L_1c4c;
	push16(0xff);
	push16(BPW(-0x6));
	push16(BPW(-0x8));
	IC(4);
	POINT_PTR(0x1c47);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(2);
	goto L_1c4c;
L_1c4c:;
	SET_BPW(-0xa, rDI);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	SET_BPW(-0xc, rAX);
	rAX = BPW(-0xc);
	{ (void)alu_sub(rAX, DGW(0xef42), 0, 2, 0x30); }
	IC(6);
	if (cond(12))
		goto L_1c79;
	rAX = BPW(-0xc);
	{ (void)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x38); }
	IC(3);
	if (cond(15))
		goto L_1c79;
	rAX = BPW(-0xa);
	{ (void)alu_sub(rAX, DGW(0xef40), 0, 2, 0x30); }
	IC(3);
	if (cond(12))
		goto L_1c79;
	rAX = BPW(-0xa);
	{ (void)alu_sub(rAX, DGW(0xef38), 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_1c7b;
L_1c79:;
	IC(1);
	goto L_1c9f;
L_1c7b:;
	push16(BPW(-0xa));
	push16(BPW(-0xc));
	IC(3);
	GETPIXEL_PTR(0x1c85);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x77, 0, 2, 0x3f); }
	IC(3);
	if (cond(6))
		goto L_1c9f;
	push16(0xff);
	push16(BPW(-0xa));
	push16(BPW(-0xc));
	IC(4);
	POINT_PTR(0x1c9a);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(2);
	goto L_1c9f;
L_1c9f:;
	rAX = (uint16_t)((uint16_t)(rDI + 0xffff));
	SET_BPW(-0xe, rAX);
	SET_BPW(-0x10, rSI);
	rAX = BPW(-0x10);
	{ (void)alu_sub(rAX, DGW(0xef42), 0, 2, 0x30); }
	IC(6);
	if (cond(12))
		goto L_1ccc;
	rAX = BPW(-0x10);
	{ (void)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x38); }
	IC(3);
	if (cond(15))
		goto L_1ccc;
	rAX = BPW(-0xe);
	{ (void)alu_sub(rAX, DGW(0xef40), 0, 2, 0x30); }
	IC(3);
	if (cond(12))
		goto L_1ccc;
	rAX = BPW(-0xe);
	{ (void)alu_sub(rAX, DGW(0xef38), 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_1cce;
L_1ccc:;
	IC(1);
	goto L_1cf2;
L_1cce:;
	push16(BPW(-0xe));
	push16(BPW(-0x10));
	IC(3);
	GETPIXEL_PTR(0x1cd8);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x77, 0, 2, 0x3f); }
	IC(3);
	if (cond(6))
		goto L_1cf2;
	push16(0xff);
	push16(BPW(-0xe));
	push16(BPW(-0x10));
	IC(4);
	POINT_PTR(0x1ced);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(2);
	goto L_1cf2;
L_1cf2:;
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	SET_BPW(-0x12, rAX);
	SET_BPW(-0x14, rSI);
	rAX = BPW(-0x14);
	{ (void)alu_sub(rAX, DGW(0xef42), 0, 2, 0x3f); }
	IC(6);
	if (cond(12))
		goto L_1d1f;
	rAX = BPW(-0x14);
	{ (void)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x3f); }
	IC(3);
	if (cond(15))
		goto L_1d1f;
	rAX = BPW(-0x12);
	{ (void)alu_sub(rAX, DGW(0xef40), 0, 2, 0x3f); }
	IC(3);
	if (cond(12))
		goto L_1d1f;
	rAX = BPW(-0x12);
	{ (void)alu_sub(rAX, DGW(0xef38), 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_1d21;
L_1d1f:;
	IC(1);
	goto L_1d45;
L_1d21:;
	push16(BPW(-0x12));
	push16(BPW(-0x14));
	IC(3);
	GETPIXEL_PTR(0x1d2b);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x77, 0, 2, 0x3f); }
	IC(3);
	if (cond(6))
		goto L_1d45;
	push16(0xff);
	push16(BPW(-0x12));
	push16(BPW(-0x14));
	IC(4);
	POINT_PTR(0x1d40);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(2);
	goto L_1d45;
L_1d45:;
	IC(1);
	goto L_1f54;
L_1d48:;
	rAX = DGW(0xe4ec);
	SET_BPW(-0x16, rAX);
	rBX = DGW(0xe4da);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe412))));
	SET_BPW(-0x18, rAX);
	rBX = DGW(0xe4da);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe34a))));
	SET_BPW(-0x1a, rAX);
	rAX = BPW(-0x1a);
	{ (void)alu_sub(rAX, DGW(0xef42), 0, 2, 0x30); }
	IC(13);
	if (cond(12))
		goto L_1d8c;
	rAX = BPW(-0x1a);
	{ (void)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x38); }
	IC(3);
	if (cond(15))
		goto L_1d8c;
	rAX = BPW(-0x18);
	{ (void)alu_sub(rAX, DGW(0xef40), 0, 2, 0x30); }
	IC(3);
	if (cond(12))
		goto L_1d8c;
	rAX = BPW(-0x18);
	{ (void)alu_sub(rAX, DGW(0xef38), 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_1d8e;
L_1d8c:;
	IC(1);
	goto L_1dc8;
L_1d8e:;
	push16(BPW(-0x18));
	push16(BPW(-0x1a));
	IC(3);
	GETPIXEL_PTR(0x1d98);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0xff, 0, 2, 0x8); }
	IC(3);
	if (cond(5))
		goto L_1dc8;
	(void)alu_sub(BPW(-0x16), 0x78, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_1db6;
	push16(BPW(-0x18));
	push16(BPW(-0x1a));
	IC(3);
	CALLF(0x33d2, 0x1519, 0x1db1);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_1dc6;
L_1db6:;
	push16(BPW(-0x16));
	push16(BPW(-0x18));
	push16(BPW(-0x1a));
	IC(4);
	POINT_PTR(0x1dc3);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_1dc6:;
	IC(1);
	goto L_1dc8;
L_1dc8:;
	rBX = DGW(0xe4da);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe412))));
	SET_BPW(-0x1c, rAX);
	rBX = DGW(0xe4da);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe34a))));
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	SET_BPW(-0x1e, rAX);
	rAX = BPW(-0x1e);
	{ (void)alu_sub(rAX, DGW(0xef42), 0, 2, 0x30); }
	IC(12);
	if (cond(12))
		goto L_1e07;
	rAX = BPW(-0x1e);
	{ (void)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x38); }
	IC(3);
	if (cond(15))
		goto L_1e07;
	rAX = BPW(-0x1c);
	{ (void)alu_sub(rAX, DGW(0xef40), 0, 2, 0x30); }
	IC(3);
	if (cond(12))
		goto L_1e07;
	rAX = BPW(-0x1c);
	{ (void)alu_sub(rAX, DGW(0xef38), 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_1e09;
L_1e07:;
	IC(1);
	goto L_1e2b;
L_1e09:;
	push16(BPW(-0x1c));
	push16(BPW(-0x1e));
	IC(3);
	GETPIXEL_PTR(0x1e13);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0xff, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_1e2b;
	push16(BPW(-0x1c));
	push16(BPW(-0x1e));
	IC(3);
	CALLF(0x33d2, 0x1519, 0x1e26);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_1e2b;
L_1e2b:;
	rBX = DGW(0xe4da);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe412))));
	SET_BPW(-0x20, rAX);
	rBX = DGW(0xe4da);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe34a))));
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	SET_BPW(-0x22, rAX);
	rAX = BPW(-0x22);
	{ (void)alu_sub(rAX, DGW(0xef42), 0, 2, 0x30); }
	IC(12);
	if (cond(12))
		goto L_1e6a;
	rAX = BPW(-0x22);
	{ (void)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x38); }
	IC(3);
	if (cond(15))
		goto L_1e6a;
	rAX = BPW(-0x20);
	{ (void)alu_sub(rAX, DGW(0xef40), 0, 2, 0x30); }
	IC(3);
	if (cond(12))
		goto L_1e6a;
	rAX = BPW(-0x20);
	{ (void)alu_sub(rAX, DGW(0xef38), 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_1e6c;
L_1e6a:;
	IC(1);
	goto L_1e8e;
L_1e6c:;
	push16(BPW(-0x20));
	push16(BPW(-0x22));
	IC(3);
	GETPIXEL_PTR(0x1e76);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0xff, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_1e8e;
	push16(BPW(-0x20));
	push16(BPW(-0x22));
	IC(3);
	CALLF(0x33d2, 0x1519, 0x1e89);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_1e8e;
L_1e8e:;
	rBX = DGW(0xe4da);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe412))));
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	SET_BPW(-0x24, rAX);
	rBX = DGW(0xe4da);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe34a))));
	SET_BPW(-0x26, rAX);
	rAX = BPW(-0x26);
	{ (void)alu_sub(rAX, DGW(0xef42), 0, 2, 0x30); }
	IC(12);
	if (cond(12))
		goto L_1ecd;
	rAX = BPW(-0x26);
	{ (void)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x38); }
	IC(3);
	if (cond(15))
		goto L_1ecd;
	rAX = BPW(-0x24);
	{ (void)alu_sub(rAX, DGW(0xef40), 0, 2, 0x30); }
	IC(3);
	if (cond(12))
		goto L_1ecd;
	rAX = BPW(-0x24);
	{ (void)alu_sub(rAX, DGW(0xef38), 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_1ecf;
L_1ecd:;
	IC(1);
	goto L_1ef1;
L_1ecf:;
	push16(BPW(-0x24));
	push16(BPW(-0x26));
	IC(3);
	GETPIXEL_PTR(0x1ed9);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0xff, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_1ef1;
	push16(BPW(-0x24));
	push16(BPW(-0x26));
	IC(3);
	CALLF(0x33d2, 0x1519, 0x1eec);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_1ef1;
L_1ef1:;
	rBX = DGW(0xe4da);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe412))));
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	SET_BPW(-0x28, rAX);
	rBX = DGW(0xe4da);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe34a))));
	SET_BPW(-0x2a, rAX);
	rAX = BPW(-0x2a);
	{ (void)alu_sub(rAX, DGW(0xef42), 0, 2, 0x3f); }
	IC(12);
	if (cond(12))
		goto L_1f30;
	rAX = BPW(-0x2a);
	{ (void)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x3f); }
	IC(3);
	if (cond(15))
		goto L_1f30;
	rAX = BPW(-0x28);
	{ (void)alu_sub(rAX, DGW(0xef40), 0, 2, 0x3f); }
	IC(3);
	if (cond(12))
		goto L_1f30;
	rAX = BPW(-0x28);
	{ (void)alu_sub(rAX, DGW(0xef38), 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_1f32;
L_1f30:;
	IC(1);
	goto L_1f54;
L_1f32:;
	push16(BPW(-0x28));
	push16(BPW(-0x2a));
	IC(3);
	GETPIXEL_PTR(0x1f3c);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0xff, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_1f54;
	push16(BPW(-0x28));
	push16(BPW(-0x2a));
	IC(3);
	CALLF(0x33d2, 0x1519, 0x1f4f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_1f54;
L_1f54:;
	IC(1);
	goto L_1f56;
L_1f56:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 1b5a:211c: the field's border drawn (putpixel eef4) and the routine at 1c8a */
int rw_round_211c(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x212a);
	(void)alu_sub(DGW(0x514e), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_2133;
	rBP = pop16();
	IC(2);
	return retf();
L_2133:;
	rBX = DGW(0xe4da);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xe34a)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_2142;
	rBP = pop16();
	IC(2);
	return retf();
L_2142:;
	rBX = DGW(0xe4da);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe412))));
	{ (void)alu_sub(rAX, DGW(0xef40), 0, 2, 0x31); }
	IC(5);
	if (cond(13))
		goto L_216f;
	push16(DGW(0xef2c));
	rAX = DGW(0xef40);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	push16(0x1);
	IC(6);
	POINT_PTR(0x2161);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x1);
	push16(DGW(0xef2c));
	rAX = DGW(0xef40);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	push16(rAX);
	IC(6);
	goto L_2194;
L_216f:;
	push16(DGW(0xef2c));
	rBX = DGW(0xe4da);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe412)))));
	push16(0x1);
	IC(6);
	POINT_PTR(0x2183);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xef2c));
	rBX = DGW(0xe4da);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x1);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe412)))));
	IC(5);
L_2194:;
	rAX = DGW(0xef3e);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	IC(4);
	POINT_PTR(0x219d);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rBX = DGW(0xe4da);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe34a))));
	{ (void)alu_sub(rAX, DGW(0xef42), 0, 2, 0x30); }
	IC(6);
	if (cond(13))
		goto L_21c9;
	push16(DGW(0xef2c));
	rAX = DGW(0xef40);
	rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x1);
	push16(rAX);
	rAX = DGW(0xef42);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	IC(8);
	POINT_PTR(0x21c4);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(2);
	goto L_2207;
L_21c9:;
	rBX = DGW(0xe4da);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe34a))));
	{ (void)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x38); }
	IC(5);
	if (cond(14))
		goto L_21eb;
	push16(DGW(0xef2c));
	rAX = DGW(0xef40);
	rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x1);
	push16(rAX);
	rAX = DGW(0xef3c);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	push16(rAX);
	IC(8);
	goto L_2200;
L_21eb:;
	push16(DGW(0xef2c));
	rAX = DGW(0xef40);
	rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x0);
	push16(rAX);
	rBX = DGW(0xe4da);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe34a)))));
	IC(7);
L_2200:;
	IC(1);
	POINT_PTR(0x2204);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_2207:;
	push16(0x1);
	rBX = DGW(0xe4da);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe412)))));
	rBX = DGW(0xe4da);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe34a)))));
	IC(8);
	CALLF_PTR(0x1c8a, 0x2221);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 1b5a:2228: the turn's screen: border (211c), sky colours, 24b1, 26e5 and 23f8 */
int rw_round_2228(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(8, 0x223e);
	{ uint32_t A = DSA(0xce94); uint32_t r = alu_inc(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	push16(0x1);
	IC(3);
	CALLF(0x33d2, 0x0a79, 0x2249);
	rCX = pop16();
	IC(3);
	CALL_OWN(0x211c, 0x224e);
	rBX = DGW(0xe4da);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe34a))));
	SET_DGW(0xe346, rAX);
	rBX = DGW(0xe4da);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe412))));
	SET_DGW(0xe348, rAX);
	rAX = DGW(0xe4da);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x003a)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x1), 1, 0x1f); }
	IC(14);
	if (cond(4))
		goto L_2297;
	{ uint32_t A = DSA(0xcebc); uint32_t r = alu_dec(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	push16(rDI);
	push16(rSI);
	IC(4);
	CALLF(0x26e5, 0x0239, 0x2286);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	(void)alu_sub(DGW(0xcebc), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(15))
		goto L_2295;
	IC(1);
	CALLF(0x26e5, 0x0009, 0x2295);
L_2295:;
	IC(1);
	goto L_22a7;
L_2297:;
	push16(rDI);
	push16(rSI);
	rBX = DGW(0xe344);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x21);
	IC(5);
	{ uint32_t a_ = LIN(sDS, (uint16_t)(rBX + 0x1200)); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x22a4); }
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_22a7:;
	(void)alu_sub(DGW(0xcebc), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(15))
		goto L_22b3;
	IC(3);
	CALL_OWN(0x23f8, 0x22b3);
L_22b3:;
	(void)alu_sub(DGW(0x1c78), 0x1, 0, 2, 0x3f);
	IC(2);
	if (cond(15))
		goto L_22c3;
	IC(1);
	CALLF(0x24b1, 0x0ff5, 0x22bf);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_22cb;
L_22c3:;
	push16(0);
	IC(2);
	CALLF(0x33d2, 0x0a79, 0x22ca);
	rCX = pop16();
	IC(1);
L_22cb:;
	(void)alu_sub(DGW(DG_CFG_DIE_COMMENTS), 0x1, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_2331;
	les_bx_ds(DG_CUR_TANK);
	{ (void)alu_sub(TANK_ES->w_22, 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_2331;
	les_bx_ds(DG_CUR_TANK);
	{ (void)alu_sub(TANK_ES->in_play, 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_2331;
	les_bx_ds(DG_CUR_TANK);
	rBX = TANK_ES->w_22;
	rBX = (uint16_t)alu_shift(23, rBX, 4, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x026e))));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x0270)))), 2, 0x8);
	IC(6);
	if (cond(4))
		goto L_2317;
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	les_bx_ds(DG_CUR_TANK);
	rBX = TANK_ES->w_22;
	rBX = (uint16_t)alu_shift(23, rBX, 4, 2, 0x3f);
	IC(6);
	{ uint32_t a_ = LIN(sDS, (uint16_t)(rBX + 0x26e)); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x2314); }
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_2317:;
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	les_bx_ds(DG_CUR_TANK);
	rBX = TANK_ES->w_22;
	rBX = (uint16_t)alu_shift(23, rBX, 4, 2, 0x3f);
	IC(6);
	{ uint32_t a_ = LIN(sDS, (uint16_t)(rBX + 0x26a)); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x232e); }
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_2331:;
	IC(1);
	goto L_2333;
L_2333:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 1b5a:2337: 26e5:0009 and 23f8 through a routine passed to it */
int rw_round_2337(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x2345);
	rBX = DGW(0xe4da);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe34a))));
	SET_DGW(0xe346, rAX);
	rBX = DGW(0xe4da);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe412))));
	SET_DGW(0xe348, rAX);
	rAX = DGW(0xe4da);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x003a)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x1), 1, 0x8); }
	IC(14);
	if (cond(4))
		goto L_2382;
	{ uint32_t A = DSA(0xcebc); uint32_t r = alu_dec(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	(void)alu_sub(DGW(0xcebc), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(15))
		goto L_2382;
	IC(1);
	CALLF(0x26e5, 0x0009, 0x2382);
L_2382:;
	(void)alu_sub(DGW(0xcebc), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(15))
		goto L_238e;
	IC(3);
	CALL_OWN(0x23f8, 0x238e);
L_238e:;
	(void)alu_sub(DGW(DG_CFG_DIE_COMMENTS), 0x1, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_23f4;
	les_bx_ds(DG_CUR_TANK);
	{ (void)alu_sub(TANK_ES->w_22, 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_23f4;
	les_bx_ds(DG_CUR_TANK);
	{ (void)alu_sub(TANK_ES->in_play, 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_23f4;
	les_bx_ds(DG_CUR_TANK);
	rBX = TANK_ES->w_22;
	rBX = (uint16_t)alu_shift(23, rBX, 4, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x026e))));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x0270)))), 2, 0x8);
	IC(6);
	if (cond(4))
		goto L_23da;
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	les_bx_ds(DG_CUR_TANK);
	rBX = TANK_ES->w_22;
	rBX = (uint16_t)alu_shift(23, rBX, 4, 2, 0x3f);
	IC(6);
	{ uint32_t a_ = LIN(sDS, (uint16_t)(rBX + 0x26e)); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x23d7); }
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_23da:;
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	les_bx_ds(DG_CUR_TANK);
	rBX = TANK_ES->w_22;
	rBX = (uint16_t)alu_shift(23, rBX, 4, 2, 0x3f);
	IC(6);
	{ uint32_t a_ = LIN(sDS, (uint16_t)(rBX + 0x26a)); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x23f1); }
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_23f4:;
	rBP = pop16();
	IC(2);
	return retf();
}

/* 1b5a:23f8: after the shots: each tank redrawn (3a22:0465), the dirt settles, deaths (tank_death) */
int rw_round_23f8(void)
{
	enter(0x6);
	push16(rSI);
	STACK_CHECK(4, 0x2408);
	SET_BPW(-0x2, 0x0);
	IC(2);
	CALLF(0x3a22, 0x0465, 0x2412);
L_2412:;
	IC(1);
	CALLF(0x173c, 0x0238, 0x2417);
	IC(1);
	CALLF(0x1a85, 0x0008, 0x241c);
	IC(1);
	CALLF(0x173c, 0x0238, 0x2421);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x3f);
	SET_BPW(-0x2, 0x0);
	IC(3);
	goto L_2468;
L_242a:;
	les_bx(-0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00a4)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(15))
		goto L_2468;
	IC(1);
	if (cond(5))
		goto L_243f;
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00a2)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(2);
	if (cond(7))
		goto L_2468;
L_243f:;
	push16(BPW(-0x4));
	push16(BPW(-0x6));
	IC(3);
	CALLF(0x182b, 0x0005, 0x244a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x1);
	{ uint32_t A = DSA(0xe340); uint32_t r = alu_dec(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	rSI = 0x1;
	IC(4);
	CALLF(0x3a22, 0x0465, 0x2459);
	IC(1);
	CALLF(0x173c, 0x0238, 0x245e);
	IC(1);
	CALLF(0x1a85, 0x0008, 0x2463);
	IC(1);
	CALLF(0x173c, 0x0238, 0x2468);
L_2468:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffe));
	push16(rAX);
	IC(7);
	CALLF(0x2b26, 0x1648, 0x2477);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(5)) {
		LOOP(0x242a);
		goto L_242a;
	}
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x3f);
	IC(2);
	if (cond(5)) {
		LOOP(0x2412);
		goto L_2412;
	}
	IC(1);
	goto L_2484;
L_2484:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* 1b5a:2827: the speed check (01c4) and 2a40 */
int rw_round_2827(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	rSI = BPW(0x6);
	STACK_CHECK(6, 0x2839);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x002a)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x002e)); uint32_t r = alu_dec(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x1);
	SET_ESW(0x3c, 0x0);
	{ uint32_t A = DSA(0x1c78); uint32_t r = alu_dec(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	IC(14);
	CALL_OWN(0x01c4, 0x2865);
	SET_DGW(0xe1e6, 0x0);
	SET_DGW(0xe1e4, 0x0);
	SET_DGW(0xe1e8, 0x0);
	(void)alu_sub(DGW(DG_CFG_DIE_COMMENTS), 0x1, 0, 2, 0x3f);
	IC(5);
	if (cond(5))
		goto L_28af;
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x002a)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x002e)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(7);
	if (cond(5))
		goto L_28af;
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	push16(ESW(0x2c));
	push16(ESW(0x2a));
	IC(9);
	CALL_OWN(0x2a40, 0x28ac);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_28af:;
	IC(1);
	goto L_28b1;
L_28b1:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 1b5a:2a0e: 2a40 called */
int rw_round_2a0e(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x2a1d);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_2a35;
L_2a21:;
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x3f);
	push16(sDS);
	push16(rAX);
	IC(8);
	CALL_OWN(0x2a40, 0x2a31);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_2a35:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x2a21);
		goto L_2a21;
	}
	IC(1);
	goto L_2a3d;
L_2a3d:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 1b5a:2a40: the tanks' list gone through (2b26:11f6, 2b26:15e3) with runtime calls */
int rw_round_2a40(void)
{
	enter(0x4);
	STACK_CHECK(3, 0x2a4f);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0096)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_2a78;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00c6)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x000c)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x6), 1, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_2a78;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0018)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_2a78;
	push16(0x3e8);
	IC(2);
	goto L_2a7a;
L_2a78:;
	push16(0);
	IC(1);
L_2a7a:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x2b26, 0x15e3, 0x2a85);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rDX = DGW(0x1c82);
	rAX = DGW(0x1c80);
	IC(4);
	goto L_2ac5;
L_2a91:;
	les_bx(-0x4);
	rDX = ESW(0x2);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	{ (void)alu_sub(rDX, BPW(0x8), 0, 2, 0x8); }
	IC(5);
	if (cond(5))
		goto L_2aba;
	{ (void)alu_sub(rAX, BPW(0x6), 0, 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_2aba;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0006)); (void)alu_sub(rd16(A), 0x1b5a, 0, 2, 0x8); }
	IC(3);
	if (cond(5))
		goto L_2aba;
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0004)); (void)alu_sub(rd16(A), 0x28b4, 0, 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_2aba;
	IC(1);
	goto L_2ad3;
L_2aba:;
	les_bx(-0x4);
	rDX = ESW(0xe);
	rAX = ESW(0xc);
	IC(3);
L_2ac5:;
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0x2)), 2, 0x8);
	IC(5);
	if (cond(5)) {
		LOOP(0x2a91);
		goto L_2a91;
	}
L_2ad3:;
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0x2)), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_2ade;
	IC(1);
	goto L_2b80;
L_2ade:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x2b26, 0x11f6, 0x2ae9);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_2afd;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0018)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_2afd;
	IC(1);
	goto L_2b7d;
L_2afd:;
	les_bx(-0x4);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(ESW(0xa)), 2, 0x8);
	IC(4);
	if (cond(4))
		goto L_2b24;
	les_bx(-0x4);
	rDX = ESW(0xe);
	rAX = ESW(0xc);
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0008)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0xe, rDX);
	SET_ESW(0xc, rAX);
	IC(7);
L_2b24:;
	les_bx(-0x4);
	rAX = ESW(0xc);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(ESW(0xe)), 2, 0x8);
	IC(4);
	if (cond(4))
		goto L_2b4b;
	les_bx(-0x4);
	rDX = ESW(0xa);
	rAX = ESW(0x8);
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x000c)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0xa, rDX);
	SET_ESW(0x8, rAX);
	IC(7);
L_2b4b:;
	rDX = DGW(0x1c82);
	rAX = DGW(0x1c80);
	{ (void)alu_sub(rDX, BPW(-0x2), 0, 2, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_2b6f;
	{ (void)alu_sub(rAX, BPW(-0x4), 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_2b6f;
	les_bx_ds(0x1c80);
	rDX = ESW(0xe);
	rAX = ESW(0xc);
	SET_DGW(0x1c82, rDX);
	SET_DGW(0x1c80, rAX);
	IC(5);
L_2b6f:;
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(3);
	CALLF(0x0110, 0x1639, 0x2b7a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_2b7d:;
	IC(1);
	goto L_2c15;
L_2b80:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x2b26, 0x11f6, 0x2b8b);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_2b95;
	IC(1);
	goto L_2c15;
L_2b95:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0018)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_2c15;
	push16(0x10);
	IC(2);
	CALLF(0x0110, 0x1c5a, 0x2ba6);
	rCX = pop16();
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rAX = DGW(0x1c80);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0x1c82)), 2, 0x3f);
	IC(6);
	if (cond(4))
		goto L_2bc8;
	les_bx_ds(0x1c80);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_ESW(0xa, rDX);
	SET_ESW(0x8, rAX);
	IC(5);
L_2bc8:;
	les_bx(-0x4);
	rDX = DGW(0x1c82);
	rAX = DGW(0x1c80);
	SET_ESW(0xe, rDX);
	SET_ESW(0xc, rAX);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_DGW(0x1c82, rDX);
	SET_DGW(0x1c80, rAX);
	les_bx(-0x4);
	SET_ESW(0xa, 0x0);
	SET_ESW(0x8, 0x0);
	les_bx(-0x4);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_ESW(0x2, rDX);
	wr16(LIN(sES, rBX), rAX);
	les_bx(-0x4);
	SET_ESW(0x6, 0x1b5a);
	SET_ESW(0x4, 0x28b4);
	IC(20);
L_2c15:;
	leave();
	IC(2);
	return retf();
}

/* 22f6:0006: a keyboard helper with no calls */
int rw_kbd_0006(void)
{
	enter(0x4);
	STACK_CHECK(3, 0x0015);
	rDX = DGW(0xd0b6);
	rAX = DGW(0xd0b4);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_DGW(0xd0b6, rDX);
	SET_DGW(0xd0b4, rAX);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	leave();
	IC(12);
	return retf();
}

/* 22f6:0039: the key buffer set up (with the runtime's 0110:4d51) */
int rw_kbd_0039(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x2);
	push16(rSI);
	rSI = BPW(0x6);
	STACK_CHECK(5, 0x004c);
	rAX = DGW(0x5030);
	SET_BPW(-0x2, rAX);
	{ (void)alu_sub(rSI, DGW(0x5030), 0, 2, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_008e;
	SET_DGW(0x5030, rSI);
	rAX = DGW(0x5030);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_0079;
	{ (void)alu_sub(rAX, 0x1, 0, 2, 0x8); }
	IC(2);
	if (cond(4))
		goto L_006f;
	{ (void)alu_sub(rAX, 0x2, 0, 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_007b;
	IC(1);
	goto L_008e;
L_006f:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	SET_DGW(DG_KBD_STATE, rAX);
	SET_DGW(0x5032, rAX);
	IC(4);
	goto L_008e;
L_0079:;
	IC(1);
	goto L_008e;
L_007b:;
	a_[3] = 0x100;
	a_[2] = 0;
	a_[1] = sDS;
	a_[0] = 0xd1be;
	IC(5);
	LIB_CALL(4, L_MEMSET, CALLF(0x0110, 0x4d51, 0x0089), 0x0089, lib_memset(FP(a_[1], a_[0]), a_[2], a_[3]));
	(void)alu_add((uint16_t)(rSP - 0x8), 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_008e;
L_008e:;
	rAX = BPW(-0x2);
	IC(2);
	goto L_0093;
L_0093:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* 22f6:0096: a keyboard helper with no calls */
int rw_kbd_0096(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x00a4);
	rAX = DGW(DG_KBD_STATE);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rDX = rAX;
	{ (void)alu_sub(rDX, 0x80, 0, 2, 0x30); }
	IC(5);
	if (cond(12))
		goto L_00b2;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	IC(1);
L_00b2:;
	{ (void)alu_sub(rDX, DGW(0x5032), 0, 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_00d6;
	rBX = DGW(DG_KBD_STATE);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = BPW(0x6);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xd2be)), rAX);
	rBX = DGW(DG_KBD_STATE);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	rAX = BPW(0x8);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xd3be)), rAX);
	SET_DGW(DG_KBD_STATE, rDX);
	IC(9);
L_00d6:;
	rBP = pop16();
	IC(2);
	return retf();
}

/* 22f6:00da: the game's own key state for key_check (no calls) */
int rw_kbd_00da(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x00e8);
	rAX = DGW(0x5032);
	{ (void)alu_sub(rAX, DGW(DG_KBD_STATE), 0, 2, 0x8); }
	IC(3);
	if (cond(5))
		goto L_00f5;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
L_00f5:;
	rBX = DGW(0x5032);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd2be))));
	les_bx(0x6);
	wr16(LIN(sES, rBX), rAX);
	rBX = DGW(0x5032);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd3be))));
	les_bx(0xa);
	wr16(LIN(sES, rBX), rAX);
	rAX = DGW(0x5032);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rDX = rAX;
	{ (void)alu_sub(rDX, 0x80, 0, 2, 0x3f); }
	IC(15);
	if (cond(12))
		goto L_0123;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x3f);
	IC(1);
L_0123:;
	SET_DGW(0x5032, rDX);
	rAX = 0x1;
	rBP = pop16();
	IC(4);
	return retf();
}

/* 22f6:02d1: a key read: from the BIOS buffer (kbhit, getch, mapped by 476a:0003) or from the game's handler (00da), then the game's routine at d0b4 */
int rw_kbd_02d1(void)
{
	enter(0x4);
	push16(rSI);
	STACK_CHECK(4, 0x02e1);
	(void)alu_sub(DGW(DG_CFG_BIOS_KEYBOARD), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_032a;
	IC(1);
	CALLF(0x0110, 0x9c93, 0x02ed);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_02f4;
	IC(1);
	goto L_038d;
L_02f4:;
	IC(1);
	CALLF(0x0110, 0x9b57, 0x02f9);
	rSI = rAX;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0309;
	IC(1);
	CALLF(0x0110, 0x9b57, 0x0304);
	rAX = (uint16_t)alu_add(rAX, 0x100, 0, 2, 0x3f);
	rSI = rAX;
	IC(2);
L_0309:;
	push16(rSI);
	IC(2);
	CALLF(0x476a, 0x0003, 0x030f);
	rCX = pop16();
	SET_BPW(-0x2, rAX);
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x8);
	IC(4);
	if (cond(5))
		goto L_031b;
	IC(1);
	goto L_038d;
L_031b:;
	rAX = 0x40;
	sES = rAX;
	rAL = (uint8_t)(rd8(LIN(sES, 0x0017)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	SET_BPW(-0x4, rAX);
	IC(6);
	goto L_036d;
L_032a:;
	rAX = DGW(0x5030);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_033d;
	{ (void)alu_sub(rAX, 0x1, 0, 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_0354;
	{ (void)alu_sub(rAX, 0x2, 0, 2, 0x8); }
	IC(2);
	if (cond(4))
		goto L_033d;
	IC(1);
	goto L_036d;
L_033d:;
	(void)alu_sub(DGW(0xd0b8), 0x7f, 0, 2, 0x38);
	IC(2);
	if (cond(14))
		goto L_0346;
	IC(1);
	goto L_038d;
L_0346:;
	rAX = DGW(0xd0b8);
	SET_BPW(-0x2, rAX);
	rAX = DGW(DG_KEY_BUF_HEAD);
	SET_BPW(-0x4, rAX);
	IC(5);
	goto L_036d;
L_0354:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffe));
	push16(rAX);
	IC(8);
	CALL_OWN(0x00da, 0x0362);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_036b;
	IC(1);
	goto L_038d;
L_036b:;
	IC(1);
	goto L_036d;
L_036d:;
	rAX = DGW(0xd0b4);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0xd0b6)), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0391;
	push16(BPW(-0x4));
	push16(BPW(-0x2));
	IC(3);
	CALLF_PTR(0xd0b4, 0x0380);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	(void)alu_sub(BPW(-0x2), 0x80, 0, 2, 0x3f);
	IC(4);
	if (cond(5))
		goto L_0391;
L_038d:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_03a8;
L_0391:;
	les_bx(0x6);
	rAX = BPW(-0x2);
	wr16(LIN(sES, rBX), rAX);
	les_bx(0xa);
	rAX = BPW(-0x4);
	wr16(LIN(sES, rBX), rAX);
	rAX = 0x1;
	IC(8);
	goto L_03a8;
L_03a8:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* 22f6:03ab: a key waited for (02d1) and mapped by 476a:0013 */
int rw_kbd_03ab(void)
{
	enter(0x4);
	STACK_CHECK(3, 0x03ba);
	IC(1);
	goto L_03d8;
L_03bc:;
	push16(BPW(-0x4));
	push16(BPW(-0x2));
	IC(3);
	CALLF(0x476a, 0x0013, 0x03c7);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_03d8;
	rAX = BPW(-0x2);
	leave();
	IC(3);
	return retf();
L_03d8:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffe));
	push16(rAX);
	IC(8);
	CALL_OWN(0x02d1, 0x03e6);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x03bc);
		goto L_03bc;
	}
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	leave();
	IC(3);
	return retf();
}

/* 22f6:03f3: the keyboard handler put back (runtime calls) */
int rw_kbd_03f3(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0401);
	(void)alu_sub(DGW(DG_CFG_BIOS_KEYBOARD), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0441;
	push16(0x9);
	IC(2);
	CALLF(0x0110, 0x17eb, 0x040f);
	rCX = pop16();
	SET_DGW(0xd0b0, rDX);
	SET_DGW(0xd0ae, rAX);
	push16(0x22f6);
	push16(0x12e);
	push16(0x9);
	IC(7);
	CALLF(0x0110, 0x17fe, 0x0424);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	SET_DGW(0xf058, 0x22f6);
	SET_DGW(0xf056, 0x220);
	push16(0x22f6);
	push16(0x451);
	IC(6);
	CALLF(0x0110, 0x1577, 0x043e);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_0441:;
	SET_DGW(0x6ff8, 0x22f6);
	SET_DGW(0x6ff6, 0x3ab);
	rBP = pop16();
	IC(4);
	return retf();
}

/* 3f8e:00c7: draw_hline: a line across in a colour (set_colour_fg, 4770:0007; hal.c for the bigger pieces) */
int rw_draw_hline(void)
{
	/* with an interrupt due the original runs, which takes it where it would */
	if (lib_due())
		return 0;
	if (unlikely(hal_on) && hal_run(HAL_big_hline))
		return 1;
	/* stage 29: the C function, where the port draws natively */
	if (game_draw_hline((int16_t)rds16(SSA((uint16_t)(rSP + 4))), (int16_t)rds16(SSA((uint16_t)(rSP + 6))), (int16_t)rds16(SSA((uint16_t)(rSP + 8))), rds16(SSA((uint16_t)(rSP + 10)))) == 0) {
		rAX = 0;
		game_line_stack((uint16_t)(rSP + 4), 0);
		GAME_DX();
		return retf();
	}
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	rSI = BPW(0xa);
	push16(BPW(0xc));
	IC(6);
	CALLF(0x4acb, 0x0009, 0x00d6);
	rCX = pop16();
	push16(rSI);
	push16(BPW(0x6));
	IC(4);
	CALLF(0x2777, 0x07c1, 0x00e0);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(rSI);
	push16(BPW(0x8));
	IC(4);
	CALLF(0x4770, 0x0007, 0x00ec);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 3f8e:00f2: draw_vline: a line down in a colour (set_colour_fg, 4770:0007; hal.c for the bigger pieces) */
int rw_draw_vline(void)
{
	/* with an interrupt due the original runs, which takes it where it would */
	if (lib_due())
		return 0;
	if (unlikely(hal_on) && hal_run(HAL_big_vline))
		return 1;
	/* stage 29: the C function, where the port draws natively */
	if (game_draw_vline((int16_t)rds16(SSA((uint16_t)(rSP + 4))), (int16_t)rds16(SSA((uint16_t)(rSP + 6))), (int16_t)rds16(SSA((uint16_t)(rSP + 8))), rds16(SSA((uint16_t)(rSP + 10)))) == 0) {
		rAX = 0;
		game_line_stack((uint16_t)(rSP + 4), 1);
		GAME_DX();
		return retf();
	}
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	rSI = BPW(0x6);
	push16(BPW(0xc));
	IC(6);
	CALLF(0x4acb, 0x0009, 0x0101);
	rCX = pop16();
	push16(BPW(0x8));
	push16(rSI);
	IC(4);
	CALLF(0x2777, 0x07c1, 0x010b);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(BPW(0xa));
	push16(rSI);
	IC(4);
	CALLF(0x4770, 0x0007, 0x0117);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 3f8e:011d: draw_box: a filled box in a colour (set_colour_fg, fg_rect; hal.c for the bigger pieces) */
int rw_draw_box(void)
{
	if (unlikely(hal_on) && hal_run(HAL_big_box))
		return 1;
	/* stage 28: the C function, where the port draws natively */
	if (game_draw_box((int16_t)rds16(SSA((uint16_t)(rSP + 4))), (int16_t)rds16(SSA((uint16_t)(rSP + 6))),
	                  (int16_t)rds16(SSA((uint16_t)(rSP + 8))), (int16_t)rds16(SSA((uint16_t)(rSP + 10))),
	                  rds16(SSA((uint16_t)(rSP + 12)))) == 0) {
		rAX = 0;
		game_draw_box_stack((uint16_t)(rSP + 4));
		GAME_DX();
		return retf();
	}
	enter(0x2);
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	push16(BPW(0xe));
	IC(7);
	CALLF(0x4acb, 0x0009, 0x0131);
	rCX = pop16();
	{ (void)alu_sub(rSI, BPW(0xa), 0, 2, 0x38); }
	IC(3);
	if (cond(14))
		goto L_0143;
	rAX = BPW(0xa);
	SET_BPW(-0x2, rAX);
	SET_BPW(0xa, rSI);
	rSI = BPW(-0x2);
	IC(4);
L_0143:;
	{ (void)alu_sub(rDI, BPW(0xc), 0, 2, 0x3f); }
	IC(2);
	if (cond(14))
		goto L_0154;
	rAX = BPW(0xc);
	SET_BPW(-0x2, rAX);
	SET_BPW(0xc, rDI);
	rDI = BPW(-0x2);
	IC(4);
L_0154:;
	push16(BPW(0xc));
	push16(rDI);
	push16(BPW(0xa));
	push16(rSI);
	IC(5);
	CALLF(0x4a7d, 0x0006, 0x0161);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(5);
	return retf();
}

/* 3f8e:0168: a picture taken from the screen (48bd:000b) */
int rw_gfx_0168(void)
{
	/* with an interrupt due the original runs, which takes it where it would */
	if (lib_due())
		return 0;
	/* stage 29: the C function, where the port draws natively */
	if (game_save_picture((int16_t)rds16(SSA((uint16_t)(rSP + 4))), (int16_t)rds16(SSA((uint16_t)(rSP + 6))), (int16_t)rds16(SSA((uint16_t)(rSP + 8))), (int16_t)rds16(SSA((uint16_t)(rSP + 10))), FP(rds16(SSA((uint16_t)(rSP + 14))), rds16(SSA((uint16_t)(rSP + 12)))), (uint16_t)(rSP + 4)) == 0) {
		rAX = 0;
		GAME_DX();
		return retf();
	}
	enter(0x2);
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0xc);
	{ (void)alu_sub(rSI, BPW(0xa), 0, 2, 0x38); }
	IC(7);
	if (cond(14))
		goto L_0185;
	rAX = BPW(0xa);
	SET_BPW(-0x2, rAX);
	SET_BPW(0xa, rSI);
	rSI = BPW(-0x2);
	IC(4);
L_0185:;
	(void)alu_sub(BPW(0x8), rDI, 0, 2, 0x3f);
	IC(2);
	if (cond(14))
		goto L_0196;
	SET_BPW(-0x2, rDI);
	rDI = BPW(0x8);
	rAX = BPW(-0x2);
	SET_BPW(0x8, rAX);
	IC(4);
L_0196:;
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF(0x2777, 0x07c1, 0x019d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	les_bx(0xe);
	wr16(LIN(sES, rBX), rAX);
	les_bx(0xe);
	rAX = rDI;
	rAX = (uint16_t)alu_sub(rAX, BPW(0x8), 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	SET_ESW(0x2, rAX);
	les_bx(0xe);
	push16(ESW(0x2));
	les_bx(0xe);
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	rAX = BPW(0xe);
	rAX = (uint16_t)alu_add(rAX, 0x4, 0, 2, 0x3f);
	push16(BPW(0x10));
	push16(rAX);
	IC(20);
	CALLF(0x48bd, 0x000b, 0x01d5);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(5);
	return retf();
}

/* 3f8e:01dc: a picture put on the screen (4a0b:0001) */
int rw_gfx_01dc(void)
{
	/* with an interrupt due the original runs, which takes it where it would */
	if (lib_due())
		return 0;
	/* stage 29: the C function, where the port draws natively */
	if (game_put_picture((int16_t)rds16(SSA((uint16_t)(rSP + 4))), (int16_t)rds16(SSA((uint16_t)(rSP + 6))), FP(rds16(SSA((uint16_t)(rSP + 10))), rds16(SSA((uint16_t)(rSP + 8)))), (uint16_t)(rSP + 4)) == 0) {
		rAX = 0;
		GAME_DX();
		return retf();
	}
	push16(rBP);
	rBP = rSP;
	les_bx(0xa);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_add(rAX, BPW(0x8), 0, 2, 0x1);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	push16(BPW(0x6));
	IC(9);
	CALLF(0x2777, 0x07c1, 0x01f3);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx(0xa);
	push16(ESW(0x2));
	les_bx(0xa);
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_add(rAX, 0x4, 0, 2, 0x3f);
	push16(BPW(0xc));
	push16(rAX);
	IC(10);
	CALLF(0x4a0b, 0x0001, 0x0212);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 4a7d:0006: fg_rect: a filled box; the screen mode's code is picked from the table at cs:04ad and run as the original's jump does (jump_any) */
int rw_fg_rect(void)
{
	if (game_fg_rect((int16_t)rds16(SSA((uint16_t)(rSP + 4))), (int16_t)rds16(SSA((uint16_t)(rSP + 6))),
	                 (int16_t)rds16(SSA((uint16_t)(rSP + 8))), (int16_t)rds16(SSA((uint16_t)(rSP + 10)))) == 0) {
		rAX = 0;
		game_fg_rect_stack((uint16_t)(rSP + 4));
		GAME_DX();
		return retf();
	}
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x6, 0, 2, 0x3f);
	push16(rDI);
	push16(rSI);
	cpu.df = 0;
	rDI = BPW(0x6);
	rSI = BPW(0xa);
	sES = DGW(DG_FG_VSEG);
	rBX = DGW(0x99ee);
	IC(11);
	{ uint16_t t = rd16(LIN(sCS, (uint16_t)(rBX + 0x4ad)));
	return jump_any(0x4a7d, t); }
}
