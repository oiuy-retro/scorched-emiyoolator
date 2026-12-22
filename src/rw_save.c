/*
 * Rewritten functions that the session added in stage 26 reaches (tests/savegame.txt:
 * saving the game from the shop, restoring it and playing on).
 * See rewrite_impl.h for how they still work on
 * the simulated machine.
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

/* ---- 0110 (crt): Borland C++ runtime: startup, heap, files, strings, printf, maths, the stack check ---- */

/* 0110:49f1: a crt routine (calls lxmul_near, crt_5294, crt_1923) */
int rw_crt_49f1(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x6, 0, 2, 0x0);
	push16(rSI);
	push16(rDI);
	(void)alu_sub(BPW(0xa), 0x0, 0, 2, 0x3f);
	IC(7);
	if (cond(5))
		goto L_4a02;
	IC(1);
	goto L_4a81;
L_4a02:;
	rBX = BPW(0xa);
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) ^ (uint32_t)(rCX), 2, 0x0);
	rAX = BPW(0xc);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x3f);
	IC(5);
	CALL_NEAR(0x1f14, 0x4a0f);
	SET_BPW(-0x4, rDX);
	SET_BPW(-0x6, rAX);
	{ (void)alu_sub(rDX, 0x1, 0, 2, 0x3f); }
	IC(4);
	if (cond(7))
		goto L_4a39;
	IC(1);
	if (cond(2))
		goto L_4a20;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(3))
		goto L_4a39;
L_4a20:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(BPW(-0x6));
	push16(BPW(0x10));
	push16(BPW(0xe));
	IC(6);
	CALL_NEAR(0x5294, 0x4a32);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x3f);
	if (unlikely(alu_div(0, BPW(0xa), 2))) { IC(1); BAIL_RW(0x4a34); }
	IC(3);
	goto L_4a84;
L_4a39:;
	SET_BPW(-0x2, 0x0);
	IC(2);
	goto L_4a79;
L_4a40:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(BPW(0xa));
	push16(BPW(0x10));
	push16(BPW(0xe));
	IC(6);
	CALL_NEAR(0x5294, 0x4a52);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(rDX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_4a5d;
	{ (void)alu_sub(rAX, BPW(0xa), 0, 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_4a62;
L_4a5d:;
	rAX = BPW(-0x2);
	IC(2);
	goto L_4a84;
L_4a62:;
	rBX = BPW(0xa);
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) ^ (uint32_t)(rCX), 2, 0x3f);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	IC(5);
	CALL_NEAR(0x1923, 0x4a70);
	SET_BPW(0x8, rDX);
	SET_BPW(0x6, rAX);
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(3);
L_4a79:;
	rAX = BPW(-0x2);
	{ (void)alu_sub(rAX, BPW(0xc), 0, 2, 0x3f); }
	IC(3);
	if (cond(2)) {
		LOOP(0x4a40);
		goto L_4a40;
	}
L_4a81:;
	rAX = BPW(0xc);
	IC(1);
L_4a84:;
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(5);
	return retf();
}

/* 0110:5923: a crt routine (no calls) */
int rw_crt_5923(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rDX = sDS;
	cpu.df = 0;
	{ uint32_t A = SSA(rBP + 0xa); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rDI = o_; sES = s_; }
	rSI = rDI;
	rAX = BPW(0xe);
	rCX = rAX;
	IC(11);
	if (rCX == 0)
		goto L_5955;
	rBX = rAX;
	{ uint32_t r = alu_logic((uint32_t)(rAL) ^ (uint32_t)(rAL), 1, 0x0); rAL = (uint8_t)(r); }
	str_scas(1, 0xf2);
	rBX = (uint16_t)alu_sub(rBX, rCX, 0, 2, 0x0);
	rCX = rBX;
	rDI = rSI;
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sDS = s_; }
	str_cmps(1, 3, 0xf3);
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rSI + 0xffff))));
	rBL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rDI + 0xffff))));
	{ uint32_t r = alu_logic((uint32_t)(rAH) ^ (uint32_t)(rAH), 1, 0x0); rAH = (uint8_t)(r); }
	rBH = (uint8_t)(rAH);
	rAX = (uint16_t)alu_sub(rAX, rBX, 0, 2, 0x3f);
	IC(13);
L_5955:;
	sDS = rDX;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(5);
	return retf();
}

/* ---- 0bb8 (fmt): number formatting ("%4.4u", "%c.%ce%d"), used by many parts ---- */

/* 0bb8:039d: a fmt routine (calls 0110:49f1) */
int rw_fmt_039d(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x03ab);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(0x1);
	push16(0x2);
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, 0x4, 0, 2, 0x3f);
	push16(ESW(0x2));
	push16(rAX);
	IC(10);
	CALLF(0x0110, 0x49f1, 0x03c8);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(BPW(0xc));
	push16(BPW(0xa));
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x4));
	push16(0x2);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	IC(12);
	CALLF(0x0110, 0x49f1, 0x03ef);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 0bb8:0413: a fmt routine (calls crt_2d25, crt_476b, crt_1e97, bigint_0705, bigint_0153, bigint_00e3) */
int rw_fmt_0413(void)
{
	enter(0x28);
	STACK_CHECK(3, 0x0422);
	rAX = 0xbb8;
	rBX = 0x405;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x042d);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(0x1);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffdc));
	push16(rAX);
	IC(8);
	CALLF(0x0110, 0x476b, 0x0441);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rAX = BPW(-0x24);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	push16(rAX);
	IC(5);
	CALLF(0x0110, 0x1e97, 0x044f);
	rCX = pop16();
	SET_BPW(-0x26, rDX);
	SET_BPW(-0x28, rAX);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(BPW(-0x24));
	push16(0x2);
	push16(BPW(-0x26));
	push16(BPW(-0x28));
	IC(10);
	CALLF(0x0110, 0x476b, 0x046c);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	SET_BPW(-0x16, 0x6);
	push16(BPW(-0x24));
	push16(BPW(-0x26));
	push16(BPW(-0x28));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(9);
	CALLF(0x0c07, 0x0705, 0x0487);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(7);
	CALLF(0x0c07, 0x0153, 0x049a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x04a9);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rDX = BPW(-0x22);
	wrs16(LIN(sSS, 0x0014), rDX);
	leave();
	IC(5);
	return retf();
}

/* ---- 22f6 (keyboard): the keyboard handler (INT 9) and the game's key buffer ---- */

/* 22f6:012e: a keyboard routine (calls kbd_0096; calls through a pointer) */
int rw_kbd_012e(void)
{
	push16(rAX);
	push16(rBX);
	push16(rCX);
	push16(rDX);
	push16(sES);
	push16(sDS);
	push16(rSI);
	push16(rDI);
	push16(rBP);
	rBP = 0x5048;
	sDS = rBP;
	rBP = rSP;
	rDX = 0x60;
	IC(13);
	rAL = (uint8_t)port_in(rDX, 1);
	rAH = (uint8_t)(0x0);
	rSI = rAX;
	rAX = 0x40;
	sES = rAX;
	rAL = (uint8_t)(rd8(LIN(sES, 0x0017)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	SET_DGW(0xd0b2, rAX);
	les_bx_ds(0x502a);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	les_bx_ds(0x5026);
	wr16(LIN(sES, rBX), rAX);
	{ (void)alu_sub(rSI, DGW(0xd0b8), 0, 2, 0x3f); }
	IC(14);
	if (cond(5))
		goto L_016a;
	IC(1);
	goto L_020f;
L_016a:;
	SET_DGW(0xd0b8, rSI);
	rAX = DGW(0x5030);
	{ (void)alu_sub(rAX, 0x1, 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_0179;
	IC(1);
	goto L_01fb;
L_0179:;
	{ (void)alu_sub(rAX, 0x2, 0, 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_0181;
	IC(1);
	goto L_020f;
L_0181:;
	{ (void)alu_sub(rSI, 0x7f, 0, 2, 0x38); }
	IC(2);
	if (cond(14))
		goto L_01d3;
	rBX = rSI;
	rBX = (uint16_t)alu_logic((uint32_t)(rBX) & (uint32_t)(0x7f), 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xd1be)), 0x0);
	rAX = DGW(0xd1ba);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0xd1bc)), 2, 0x3f);
	IC(7);
	if (cond(4))
		goto L_01d1;
	rBX = rSI;
	rBX = (uint16_t)alu_logic((uint32_t)(rBX) & (uint32_t)(0x7f), 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd0ba))));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx_ds(0xd1ba);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = rSI;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) & (uint32_t)(0x7f), 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), rAX, 0, 2, 0x3f); }
	IC(11);
	if (cond(5))
		goto L_01d1;
	rBX = rSI;
	rBX = (uint16_t)alu_logic((uint32_t)(rBX) & (uint32_t)(0x7f), 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd0ba))));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx_ds(0xd1ba);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	wr16(LIN(sES, rBX), 0x0);
	IC(8);
L_01d1:;
	IC(1);
	goto L_01f9;
L_01d3:;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xd1be)), 0x1);
	rAX = DGW(0xd1ba);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0xd1bc)), 2, 0x3f);
	IC(6);
	if (cond(4))
		goto L_01f9;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd0ba))));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx_ds(0xd1ba);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	wr16(LIN(sES, rBX), rSI);
	IC(7);
L_01f9:;
	IC(1);
	goto L_020f;
L_01fb:;
	{ (void)alu_sub(rSI, 0x80, 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_020d;
	push16(DGW(0xd0b2));
	push16(rSI);
	IC(4);
	CALL_OWN(0x0096, 0x020a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_020d:;
	IC(1);
	goto L_020f;
L_020f:;
	push16(flags_get());
	IC(2);
	CALLF_PTR(0xd0ae, 0x0214);
	IC(1);
	goto L_0216;
L_0216:;
	rBP = pop16();
	rDI = pop16();
	rSI = pop16();
	sDS = pop16();
	sES = pop16();
	rDX = pop16();
	rCX = pop16();
	rBX = pop16();
	rAX = pop16();
	IC(10);
	cpu.ip = pop16(); sCS = pop16(); flags_set(pop16()); POLL_IRET(); return 1;
}

/* ---- 2b26 (player): source file player.cpp: the players ---- */

/* 2b26:04bf: a player routine (calls 0110:49f1, crt_5902, 0bb8:039d) */
int rw_player_04bf(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x2);
	STACK_CHECK(3, 0x04ce);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(0x1);
	push16(0xb2);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(7);
	CALLF(0x0110, 0x49f1, 0x04e4);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	les_bx(0x6);
	a_[1] = ESW(0xb8);
	a_[0] = ESW(0xb6);
	IC(5);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x04f9), 0x04f9, lib_strlen(FP(a_[1], a_[0])));
	(void)alu_add((uint16_t)(rSP - 0x4), 0x4, 0, 2, 0x1);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	SET_BPW(-0x2, rAX);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(0x1);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffe));
	push16(rAX);
	IC(11);
	CALLF(0x0110, 0x49f1, 0x0514);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(BPW(-0x2));
	push16(0x1);
	les_bx(0x6);
	push16(ESW(0xb8));
	push16(ESW(0xb6));
	IC(9);
	CALLF(0x0110, 0x49f1, 0x0534);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(DGW(0x1bb6));
	push16(0x2);
	les_bx(0x6);
	push16(ESW(0xb4));
	push16(ESW(0xb2));
	IC(9);
	CALLF(0x0110, 0x49f1, 0x0555);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	push16(BPW(0xc));
	push16(BPW(0xa));
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0xba, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(rAX);
	IC(8);
	CALLF(0x0bb8, 0x039d, 0x056d);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(BPW(0xc));
	push16(BPW(0xa));
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0xbe, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(rAX);
	IC(8);
	CALLF(0x0bb8, 0x039d, 0x0585);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(BPW(0xc));
	push16(BPW(0xa));
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0xc2, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(rAX);
	IC(8);
	CALLF(0x0bb8, 0x039d, 0x059d);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	leave();
	IC(3);
	return retf();
}

/* 2b26:05a2: a player routine (calls crt_476b, crt_164f, crt_1e97, 0bb8:0413) */
int rw_player_05a2(void)
{
	enter(0x2);
	STACK_CHECK(3, 0x05b1);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(0x1);
	push16(0xb2);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(7);
	CALLF(0x0110, 0x476b, 0x05c7);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(0x1);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffe));
	push16(rAX);
	IC(9);
	CALLF(0x0110, 0x476b, 0x05de);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	les_bx(0x6);
	push16(ESW(0xb8));
	push16(ESW(0xb6));
	IC(5);
	CALLF(0x0110, 0x164f, 0x05f3);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(BPW(-0x2));
	IC(3);
	CALLF(0x0110, 0x1e97, 0x05fe);
	rCX = pop16();
	les_bx(0x6);
	SET_ESW(0xb8, rDX);
	SET_ESW(0xb6, rAX);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(BPW(-0x2));
	push16(0x1);
	les_bx(0x6);
	push16(ESW(0xb8));
	push16(ESW(0xb6));
	IC(12);
	CALLF(0x0110, 0x476b, 0x0629);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(DGW(0x1bb6));
	push16(0x2);
	les_bx(0x6);
	push16(ESW(0xb4));
	push16(ESW(0xb2));
	IC(9);
	CALLF(0x0110, 0x476b, 0x064a);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	push16(BPW(0xc));
	push16(BPW(0xa));
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0xba, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(rAX);
	IC(8);
	CALLF(0x0bb8, 0x0413, 0x0662);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(BPW(0xc));
	push16(BPW(0xa));
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0xbe, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(rAX);
	IC(8);
	CALLF(0x0bb8, 0x0413, 0x067a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(BPW(0xc));
	push16(BPW(0xa));
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0xc2, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(rAX);
	IC(8);
	CALLF(0x0bb8, 0x0413, 0x0692);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	les_bx(0x6);
	rDX = DGW(0x61ce);
	rAX = DGW(0x61cc);
	SET_ESW(0xc8, rDX);
	SET_ESW(0xc6, rAX);
	les_bx(0x6);
	SET_ESW(0x90, 0x0);
	SET_ESW(0x8e, 0x0);
	leave();
	IC(11);
	return retf();
}

/* ---- 311b (save_dlg): dialogs that save settings ---- */

/* 311b:04ab: a save_dlg routine (calls cfg_0470, crt_5754, cfg_text_062b, crt_2212, crt_45a2, speaker_0007 and more) */
int rw_save_dlg_04ab(void)
{
	enter(0xe);
	push16(rSI);
	STACK_CHECK(4, 0x04bb);
	SET_BPW(-0xa, 0x96);
	SET_BPW(-0xc, 0x18);
	SET_BPW(-0xe, 0xca);
	IC(3);
L_04ca:;
	push16(DGW(0x23ee));
	push16(DGW(0x23ec));
	push16(DGW(0x23e6));
	push16(DGW(0x23e4));
	IC(6);
	CALL_OWN(0x012e, 0x04de);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	SET_BPW(-0x6, rDX);
	SET_BPW(-0x8, rAX);
	rAX = BPW(-0x8);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0x6)), 2, 0x3f);
	IC(6);
	if (cond(5))
		goto L_04f2;
	IC(1);
	goto L_0683;
L_04f2:;
	push16(BPW(-0x6));
	push16(BPW(-0x8));
	IC(3);
	CALLF(0x157a, 0x0470, 0x04fd);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_053c;
	push16(BPW(-0x6));
	push16(BPW(-0x8));
	push16(DGW(0x23ce));
	push16(DGW(0x23cc));
	push16(sDS);
	push16(0xe05e);
	IC(7);
	CALLF(0x0110, 0x5754, 0x051b);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(sDS);
	push16(0xe05e);
	IC(4);
	CALLF(0x39a1, 0x062b, 0x0527);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_053c;
	push16(BPW(-0x6));
	push16(BPW(-0x8));
	IC(3);
	CALLF(0x0110, 0x2212, 0x0539);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_053c:;
	push16(BPW(-0x6));
	push16(BPW(-0x8));
	IC(3);
	CALLF(0x157a, 0x0470, 0x0547);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0551;
	IC(1);
	LOOP(0x04ca);
	goto L_04ca;
L_0551:;
	push16(sDS);
	push16(0x612b);
	push16(BPW(-0x6));
	push16(BPW(-0x8));
	IC(5);
	CALLF(0x0110, 0x45a2, 0x0560);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0x2)), 2, 0x3f);
	IC(6);
	if (cond(5))
		goto L_0596;
	push16(0x28);
	push16(0xc8);
	IC(3);
	CALLF(0x4681, 0x0007, 0x057b);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(BPW(-0x6));
	push16(BPW(-0x8));
	push16(DGW(0x23d6));
	push16(DGW(0x23d4));
	IC(7);
	CALL_OWN(0x033a, 0x0590);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_0683;
L_0596:;
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(0x6);
	push16(0x1);
	push16(DGW(0x6122));
	push16(DGW(0x6120));
	IC(7);
	CALLF(0x0110, 0x49f1, 0x05ad);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(0x1);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(9);
	CALLF(0x0110, 0x49f1, 0x05c4);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(0x1);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff6));
	push16(rAX);
	IC(9);
	CALLF(0x0110, 0x49f1, 0x05db);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(0x1);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff2));
	push16(rAX);
	IC(9);
	CALLF(0x0110, 0x49f1, 0x05f2);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(0x1);
	push16(0x2);
	push16(sDS);
	push16(0x50d4);
	IC(8);
	CALLF(0x0110, 0x49f1, 0x0608);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(DGW(0x50d4));
	push16(0xc);
	push16(sDS);
	push16(0xe2c8);
	IC(8);
	CALLF(0x0110, 0x49f1, 0x0620);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(3);
	goto L_0641;
L_0627:;
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xd568, 0, 2, 0x3f);
	push16(sDS);
	push16(rAX);
	IC(8);
	CALLF(0x2b26, 0x04bf, 0x063d);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_0641:;
	{ (void)alu_sub(rSI, DGW(0x50d4), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0627);
		goto L_0627;
	}
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(0x1);
	push16(0x2);
	push16(sDS);
	push16(0xe342);
	IC(7);
	CALLF(0x0110, 0x49f1, 0x065a);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(0x1);
	push16(0x2);
	push16(sDS);
	push16(0x5160);
	IC(8);
	CALLF(0x0110, 0x49f1, 0x0670);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(4);
	CALLF(0x0110, 0x40d0, 0x067e);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_0683;
L_0683:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* ---- 3c69 (timer): the timer handler (INT 8) and its tick count ---- */

/* 3c69:0000: a timer routine (calls crt_15cd) */
int rw_timer_0000(void)
{
	push16(rAX);
	push16(rBX);
	push16(rCX);
	push16(rDX);
	push16(sES);
	push16(sDS);
	push16(rSI);
	push16(rDI);
	push16(rBP);
	rBP = 0x5048;
	sDS = rBP;
	rBP = rSP;
	{ uint32_t A = DSA(0xee78); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = DGW(0xee74);
	{ uint32_t A = DSA(0xee74); uint32_t r = alu_dec(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(17);
	if (cond(4))
		goto L_0027;
	rDX = 0x20;
	rAL = (uint8_t)(0x20);
	IC(2);
	port_out(rDX, rAL, 1);
	IC(2);
	goto L_003d;
L_0027:;
	rAX = DGW(0xee76);
	SET_DGW(0xee74, rAX);
	push16(DGW(0xee72));
	push16(DGW(0xee70));
	IC(5);
	CALLF(0x0110, 0x15cd, 0x003a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_003d:;
	IC(1);
	goto L_003f;
L_003f:;
	rBP = pop16();
	rDI = pop16();
	rSI = pop16();
	sDS = pop16();
	sES = pop16();
	rDX = pop16();
	rCX = pop16();
	rBX = pop16();
	rAX = pop16();
	IC(10);
	cpu.ip = pop16(); sCS = pop16(); flags_set(pop16()); POLL_IRET(); return 1;
}

/* ---- 4acb (fg_4acb): graphics library ---- */

/* 4acb:00c8: a fg_4acb routine (no calls) */
int rw_fg_4acb_00c8(void)
{
	wr8(DSA(0x99cc), (uint8_t)(rAL));
	wr8(DSA(0x99c9), (uint8_t)(rAL));
	rAH = (uint8_t)(rAL);
	SET_DGW(0x99ca, rAX);
	IC(5);
	goto L_00d5;
L_00d5:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}
