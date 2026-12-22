/*
 * Rewritten functions that the session added in stage 23 reaches (tests/sysmenu.txt:
 * the game's System Menu: reassigning players, restoring a game, the error
 * message, mass kill, quitting, with the dialogs' number fields and buttons).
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
#include "dg_names.h"
#include "hal.h"
#include "x87.h"

/* ---- 1b5a (round): a round of play: turns, falling tanks ("Tanks ~Fall"), the speed check ("Getting MIPS") ---- */

/* 1b5a:0a90: a round routine (calls round_211c, round_2827) */
int rw_round_0a90(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x0a9f);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0b16;
L_0aa3:;
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x003c)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(6);
	if (cond(4))
		goto L_0b15;
	SET_DGW(0xe4da, rSI);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = ESW(0x26);
	SET_DGW(0xe344, rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = ESW(0x28);
	SET_DGW(0xe4ec, rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = ESW(0x2e);
	SET_DGW(0x1c76, rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	rDX = ESW(0x2c);
	rAX = ESW(0x2a);
	SET_DGW(0x5184, rDX);
	SET_DGW(DG_CUR_TANK, rAX);
	IC(30);
	CALL_OWN(0x211c, 0x0b0e);
	push16(rSI);
	IC(4);
	CALL_OWN(0x2827, 0x0b14);
	rCX = pop16();
	IC(1);
L_0b15:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0b16:;
	{ (void)alu_sub(rSI, DGW(0x1c7c), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0aa3);
		goto L_0aa3;
	}
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* ---- 24b1 (main): start-up and the main loop: title, "<<Press any key>>", the copyright ---- */

/* 24b1:0e84: a main routine (calls 1b5a:0a90, 31a8:0001, tank_091b, death_drop, sfx_0104, player_1648 and more) */
int rw_main_0e84(void)
{
	enter(0x6);
	STACK_CHECK(3, 0x0e93);
	SET_BPW(-0x2, 0x0);
	IC(2);
	CALLF(0x1b5a, 0x0a90, 0x0e9d);
	IC(1);
	CALLF(0x31a8, 0x0001, 0x0ea2);
	SET_DGW(0x5184, 0x0);
	SET_DGW(DG_CUR_TANK, 0x0);
	IC(3);
	goto L_0f00;
L_0eb0:;
	les_bx(-0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0096)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_0ecb;
	push16(0x1);
	push16(BPW(-0x4));
	push16(BPW(-0x6));
	IC(4);
	CALLF(0x3a22, 0x091b, 0x0ec8);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(1);
L_0ecb:;
	push16(BPW(-0x4));
	push16(BPW(-0x6));
	IC(3);
	CALLF(0x182b, 0x081b, 0x0ed6);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx(-0x6);
	rAX = ESW(0xe);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x0);
	push16(rAX);
	les_bx(-0x6);
	rAX = ESW(0xe);
	rAX = (uint16_t)alu_add(rAX, 0xfff6, 0, 2, 0x3f);
	push16(rAX);
	IC(10);
	CALLF(0x173c, 0x0104, 0x0ef4);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	les_bx(-0x6);
	SET_ESW(0x18, 0x0);
	IC(3);
L_0f00:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffe));
	push16(rAX);
	IC(7);
	CALLF(0x2b26, 0x1648, 0x0f0f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x0eb0);
		goto L_0eb0;
	}
	IC(1);
	CALLF(0x173c, 0x0238, 0x0f1b);
	SET_DGW(0xe340, 0x0);
	leave();
	IC(3);
	return retf();
}

/* ---- 2f86 (sliders): number settings ("Minimum", "~%d") ---- */

/* 2f86:000c: a sliders routine (no calls) */
int rw_sliders_000c(void)
{
	push16(rBP);
	rBP = rSP;
	rDX = BPW(0x6);
	rBX = BPW(0x8);
	STACK_CHECK(6, 0x0020);
	{ (void)alu_sub(rDX, rBX, 0, 2, 0x3f); }
	IC(2);
	if (cond(14))
		goto L_0028;
	rAX = rDX;
	rBP = pop16();
	IC(3);
	return retf();
L_0028:;
	rAX = rBX;
	rBP = pop16();
	IC(3);
	return retf();
}

/* 2f86:002e: a sliders routine (calls text_0b87, 000c) */
int rw_sliders_002e(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x003d);
	(void)alu_sub(DGW(0x60a6), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0046;
	IC(1);
	goto L_00af;
L_0046:;
	SET_DGW(0x60a6, 0x1);
	push16(DGW(0x2096));
	push16(DGW(0x2094));
	IC(4);
	CALLF(0x4699, 0x0b87, 0x0059);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_DGW(0xec48, rAX);
	push16(DGW(0x209a));
	push16(DGW(0x2098));
	IC(5);
	CALLF(0x4699, 0x0b87, 0x006c);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xec48));
	IC(5);
	CALL_OWN(0x000c, 0x0078);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_DGW(0xec48, rAX);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(4);
	goto L_00a7;
L_0082:;
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 4, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x0274)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x0272)))));
	IC(5);
	CALLF(0x4699, 0x0b87, 0x0094);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xec48));
	IC(5);
	CALL_OWN(0x000c, 0x00a0);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_DGW(0xec48, rAX);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(3);
L_00a7:;
	{ (void)alu_sub(rSI, DGW(0x02fe), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0082);
		goto L_0082;
	}
	IC(1);
	goto L_00af;
L_00af:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 2f86:00b2: a sliders routine (calls text_0b87, player_1715, player_1606, 002e, 000c) */
int rw_sliders_00b2(void)
{
	enter(0x6);
	STACK_CHECK(3, 0x00c1);
	SET_BPW(-0x6, 0x0);
	IC(3);
	CALL_OWN(0x002e, 0x00ca);
	push16(sDS);
	push16(0x60a8);
	IC(3);
	CALLF(0x4699, 0x0b87, 0x00d3);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	les_bx(0x6);
	wr16(LIN(sES, rBX), rAX);
	les_bx(0xa);
	wr16(LIN(sES, rBX), 0x0);
	IC(6);
	goto L_013d;
L_00e6:;
	les_bx(-0x4);
	push16(ESW(0xb8));
	push16(ESW(0xb6));
	IC(4);
	CALLF(0x4699, 0x0b87, 0x00f8);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(rAX);
	les_bx(0x6);
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	IC(6);
	CALL_OWN(0x000c, 0x0106);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	les_bx(0x6);
	wr16(LIN(sES, rBX), rAX);
	push16(0);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(7);
	CALLF(0x2b26, 0x1715, 0x011c);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(rDX);
	push16(rAX);
	IC(4);
	CALLF(0x4699, 0x0b87, 0x0126);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(rAX);
	les_bx(0xa);
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	IC(6);
	CALL_OWN(0x000c, 0x0134);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	les_bx(0xa);
	wr16(LIN(sES, rBX), rAX);
	IC(3);
L_013d:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	IC(7);
	CALLF(0x2b26, 0x1606, 0x014c);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x00e6);
		goto L_00e6;
	}
	leave();
	IC(2);
	return retf();
}

/* 2f86:0436: a sliders routine (calls gfx_state_028f, text_0684, player_1715; calls through a pointer) */
int rw_sliders_0436(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x0445);
	push16(DGW(0xef2e));
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = DGW(DG_CFG_MAXPLAYERS);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4e), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, 0xfffb, 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	IC(20);
	CALLF_PTR(0xef0c, 0x0481);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(DGW(0xef30));
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = DGW(DG_CFG_MAXPLAYERS);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4e), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x3, 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, 0xfffb, 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	IC(21);
	CALLF_PTR(0xef0c, 0x04c0);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(3);
	goto L_058e;
L_04c8:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x21);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd582)))));
	IC(4);
	CALLF(0x3fb1, 0x028f, 0x04d7);
	rCX = pop16();
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd620)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd61e)))));
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = rSI;
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4a), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4c);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	IC(26);
	CALLF(0x4699, 0x0684, 0x0524);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xef22));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x0530);
	rCX = pop16();
	push16(0);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x3f);
	push16(sDS);
	push16(rAX);
	IC(8);
	CALLF(0x2b26, 0x1715, 0x0543);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(rDX);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = rSI;
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4a), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4c);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xec46), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x3f);
	push16(rAX);
	IC(25);
	CALLF(0x4699, 0x0684, 0x058a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_058e:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_0597;
	IC(1);
	LOOP(0x04c8);
	goto L_04c8;
L_0597:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 2f86:059a: a sliders routine (calls text_0b87, dlg_2c62, dlg_019c, 4029:39b5) */
int rw_sliders_059a(void)
{
	enter(0x4);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x05ab);
	rAX = DGW(DG_CFG_MAXPLAYERS);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x14));
	push16(ESW(0x12));
	IC(8);
	CALLF(0x4699, 0x0b87, 0x05c7);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDI = rAX;
	rAX = (uint16_t)((uint16_t)(rDI + 0x0028));
	rDX = DGW(0xec46);
	rDX = (uint16_t)alu_add(rDX, DGW(0xec48), 0, 2, 0x0);
	rDX = (uint16_t)alu_add(rDX, 0x28, 0, 2, 0x0);
	{ (void)alu_sub(rAX, rDX, 0, 2, 0x38); }
	IC(8);
	if (cond(14))
		goto L_05ec;
	les_bx(0x6);
	push16(sES);
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rAX = (uint16_t)(rd16(LIN(sES, rSI)));
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
	IC(6);
	goto L_05fe;
L_05ec:;
	les_bx(0x6);
	push16(sES);
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rAX = (uint16_t)(rd16(LIN(sES, rSI)));
	rAX = (uint16_t)alu_add(rAX, DGW(0xec46), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xec48), 0, 2, 0x0);
	IC(6);
L_05fe:;
	rAX = (uint16_t)alu_add(rAX, 0x28, 0, 2, 0x3f);
	sES = pop16();
	SET_ESW(0x4, rAX);
	push16(DGW(DG_CFG_MAXPLAYERS));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(7);
	CALLF(0x4029, 0x2c62, 0x0615);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	push16(DGW(0xef3a));
	push16(DGW(0xef3e));
	push16(0);
	push16(0);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(12);
	CALLF(0x4029, 0x019c, 0x063b);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALLF(0x4029, 0x39b5, 0x0649);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(5);
	return retf();
}

/* 2f86:0650: a sliders routine (calls dlg_00e2, crt_5754, dlg_2a9b, dlg_2577, dlg_36db, dlg_045d and more) */
int rw_sliders_0650(void)
{
	enter(0x52);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0661);
	push16(0);
	push16(0);
	push16(0);
	push16(0);
	IC(5);
	CALLF(0x4029, 0x00e2, 0x066e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	SET_BPW(-0x6, rDX);
	SET_BPW(-0x8, rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffe));
	push16(rAX);
	IC(11);
	CALL_OWN(0x00b2, 0x0685);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = DGW(0xec48);
	SET_BPW(-0x4, rAX);
	rAX = BPW(-0x2);
	SET_DGW(0xec46, rAX);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(7);
	goto L_0719;
L_0699:;
	{ (void)alu_sub(rSI, 0x9, 0, 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_06b8;
	push16(sDS);
	push16(0x60b0);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x5, 2, 0x0);
	rDX = (uint16_t)((uint16_t)(rBP + 0xffae));
	rAX = (uint16_t)alu_add(rAX, rDX, 0, 2, 0x3f);
	push16(sSS);
	push16(rAX);
	IC(9);
	CALLF(0x0110, 0x5754, 0x06b3);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(2);
	goto L_06d4;
L_06b8:;
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	push16(rAX);
	push16(sDS);
	push16(0x60b4);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x5, 2, 0x0);
	rDX = (uint16_t)((uint16_t)(rBP + 0xffae));
	rAX = (uint16_t)alu_add(rAX, rDX, 0, 2, 0x3f);
	push16(sSS);
	push16(rAX);
	IC(11);
	CALLF(0x0110, 0x5754, 0x06d1);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	IC(1);
L_06d4:;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe0));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	wrs16(LIN(sSS, rBX), 0x0);
	push16(0x2f86);
	push16(0x157);
	push16(rSI);
	push16(0x4029);
	push16(0x17d0);
	push16(sSS);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x5, 2, 0x0);
	rDX = (uint16_t)((uint16_t)(rBP + 0xffae));
	rAX = (uint16_t)alu_add(rAX, rDX, 0, 2, 0x0);
	push16(rAX);
	push16(0xffff);
	push16(0xffff);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x12, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x19, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x6));
	push16(BPW(-0x8));
	IC(26);
	CALLF(0x4029, 0x2a9b, 0x0715);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_0719:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_0722;
	IC(1);
	LOOP(0x0699);
	goto L_0699;
L_0722:;
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x2236));
	push16(DGW(0x2234));
	push16(0x5);
	push16(0);
	push16(BPW(-0x6));
	push16(BPW(-0x8));
	IC(9);
	CALLF(0x4029, 0x2577, 0x073f);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(0xa);
	push16(BPW(-0x6));
	push16(BPW(-0x8));
	IC(5);
	CALLF(0x4029, 0x36db, 0x074f);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	les_bx(-0x8);
	rAX = ESW(0x6);
	les_bx(-0x8);
	rAX = (uint16_t)alu_sub(rAX, ESW(0x2), 0, 2, 0x0);
	{ (void)alu_sub(rAX, DGW(0xef38), 0, 2, 0x3f); }
	IC(7);
	if (cond(14))
		goto L_07aa;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0794;
L_076a:;
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	rDI = rAX;
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-0x8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x004a)); uint32_t r = alu_sub(rd16(A), rDI, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-0x8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x004e)); uint32_t r = alu_sub(rd16(A), rDI, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(15);
L_0794:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x076a);
		goto L_076a;
	}
	push16(0x4);
	push16(BPW(-0x6));
	push16(BPW(-0x8));
	IC(4);
	CALLF(0x4029, 0x36db, 0x07a7);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(1);
L_07aa:;
	push16(BPW(-0x6));
	push16(BPW(-0x8));
	IC(4);
	CALL_OWN(0x059a, 0x07b4);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rDX = BPW(-0x6);
	rAX = BPW(-0x8);
	SET_BPW(-0xa, rDX);
	SET_BPW(-0xc, rAX);
	les_bx(-0xc);
	SET_ESW(0x16, 0x2f86);
	SET_ESW(0x14, 0x436);
	push16(0x1);
	push16(BPW(-0x6));
	push16(BPW(-0x8));
	IC(12);
	CALLF(0x4029, 0x045d, 0x07df);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(BPW(-0x6));
	push16(BPW(-0x8));
	IC(4);
	CALLF(0x4029, 0x024c, 0x07ed);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_07f2;
L_07f2:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* ---- 311b (save_dlg): dialogs that save settings ---- */

/* 311b:000f: a save_dlg routine (calls through a pointer) */
int rw_save_dlg_000f(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x001d);
	push16(DGW(0xef2e));
	les_bx(0x6);
	rAX = ESW(0x2);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4e), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, 0xfffb, 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	IC(17);
	CALLF_PTR(0xef0c, 0x0050);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(DGW(0xef30));
	les_bx(0x6);
	rAX = ESW(0x2);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4e), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x3, 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, 0xfffb, 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	IC(18);
	CALLF_PTR(0xef0c, 0x0086);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 311b:008b: a save_dlg routine (no calls) */
int rw_save_dlg_008b(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0099);
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	SET_DGW(0xec54, rAX);
	rAX = 0x1;
	rBP = pop16();
	IC(10);
	return retf();
}

/* 311b:00b6: a save_dlg routine (calls crt_5902, dlg_37bc) */
int rw_save_dlg_00b6(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x2);
	STACK_CHECK(3, 0x00c5);
	rAX = DGW(0xec58);
	SET_BPW(-0x2, rAX);
	rAX = DGW(0xec56);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	a_[1] = ESW(0x18);
	a_[0] = ESW(0x16);
	IC(10);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x00e7), 0x00e7, lib_strlen(FP(a_[1], a_[0])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x9);
	IC(3);
	if (cond(6))
		goto L_00f6;
	SET_DGW(0xec58, 0x1);
	IC(2);
	goto L_00fc;
L_00f6:;
	SET_DGW(0xec58, 0x0);
	IC(1);
L_00fc:;
	rAX = BPW(-0x2);
	{ (void)alu_sub(rAX, DGW(0xec58), 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_0113;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x4029, 0x37bc, 0x0110);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_0113:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	leave();
	IC(3);
	return retf();
}

/* 311b:0119: a save_dlg routine (no calls) */
int rw_save_dlg_0119(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0127);
	rAX = DGW(0xec58);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 311b:012e: a save_dlg routine (calls dlg_00e2, dlg_2577, dlg_30be, dlg_2a9b, dlg_2862, dlg_36db and more) */
int rw_save_dlg_012e(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x14);
	STACK_CHECK(3, 0x013d);
	SET_DGW(0xec54, 0x0);
	SET_DGW(0xec58, 0x0);
	push16(0);
	push16(0);
	push16(0);
	push16(0);
	IC(7);
	CALLF(0x4029, 0x00e2, 0x0156);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	push16(0x4029);
	push16(0x17d0);
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(0x5);
	push16(0);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(12);
	CALLF(0x4029, 0x2577, 0x017a);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_BPW(-0xa, rDX);
	SET_BPW(-0xc, rAX);
	les_bx(-0xc);
	SET_ESW(0x16, 0x311b);
	SET_ESW(0x14, 0xf);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_BPW(-0xe, rDX);
	SET_BPW(-0x10, rAX);
	les_bx(-0x10);
	SET_ESW(0x1a, 0x311b);
	SET_ESW(0x18, 0xb6);
	push16(0xf);
	push16(0x35fd);
	push16(0x66);
	push16(0);
	push16(0);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x23ca));
	push16(DGW(0x23c8));
	push16(0x19);
	push16(0xf);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(29);
	CALLF(0x4029, 0x30be, 0x01dc);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x3f);
	SET_DGW(0xec56, rAX);
	push16(0x311b);
	push16(0x8b);
	push16(0x1);
	push16(0x311b);
	push16(0x119);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(0xffff);
	push16(0xffff);
	push16(0x2d);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(16);
	CALLF(0x4029, 0x2a9b, 0x0209);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x3f);
	SET_BPW(-0x8, rAX);
	push16(0x311b);
	push16(0x8b);
	push16(0);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x23de));
	push16(DGW(0x23dc));
	push16(0xffff);
	push16(0xffff);
	push16(0x2d);
	push16(0x28);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(16);
	CALLF(0x4029, 0x2a9b, 0x0238);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x3f);
	SET_BPW(-0x6, rAX);
	push16(0x311b);
	push16(0x8b);
	push16(BPW(-0x8));
	push16(0x311b);
	push16(0x119);
	push16(0xd);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(11);
	CALLF(0x4029, 0x2862, 0x025a);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(5);
	CALLF(0x4029, 0x36db, 0x026a);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(5);
	CALLF(0x4029, 0x2c62, 0x027a);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xec56));
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(5);
	CALLF(0x4029, 0x2c62, 0x028c);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(8);
	CALLF(0x4029, 0x4808, 0x02a1);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_BPW(-0x12, rDX);
	SET_BPW(-0x14, rAX);
	push16(DGW(0xef3a));
	push16(DGW(0xef3e));
	push16(0);
	push16(0);
	push16(BPW(-0x12));
	push16(BPW(-0x14));
	IC(12);
	CALLF(0x4029, 0x019c, 0x02c7);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rAX = DGW(0xec56);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-0x4);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0xc));
	IC(8);
	CALLF(0x4029, 0x4d6a, 0x02e2);
	rCX = pop16();
	push16(0x1);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(5);
	CALLF(0x4029, 0x045d, 0x02f0);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rAX = DGW(0xec56);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-0x4);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	a_[3] = ESW(0x18);
	a_[2] = ESW(0x16);
	a_[1] = sDS;
	a_[0] = 0xec5a;
	IC(11);
	LIB_CALL(4, L_STRCPY, CALLF(0x0110, 0x584d, 0x0313), 0x0313, lib_strcpy(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	(void)alu_add((uint16_t)(rSP - 0x8), 0x8, 0, 2, 0x3f);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(4);
	CALLF(0x4029, 0x024c, 0x0321);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	(void)alu_sub(DGW(0xec54), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0331;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	goto L_0336;
L_0331:;
	rDX = sDS;
	rAX = 0xec5a;
	IC(2);
L_0336:;
	leave();
	IC(2);
	return retf();
}

/* 311b:033a: a save_dlg routine (calls crt_577a, dlg_00e2, dlg_2577, dlg_2a9b, dlg_2862, dlg_36db and more) */
int rw_save_dlg_033a(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x12);
	STACK_CHECK(3, 0x0349);
	rAX = (uint16_t)((uint16_t)(rBP + 0x000a));
	SET_BPW(-0x6, sSS);
	SET_BPW(-0x8, rAX);
	push16(BPW(-0x6));
	push16(a_[4] = BPW(-0x8));
	push16(a_[3] = BPW(0x8));
	push16(a_[2] = BPW(0x6));
	push16(a_[1] = sDS);
	push16(a_[0] = 0xe05e);
	IC(10);
	LIB_CALL_PUSHED(L_SPRINTF, CALLF(0x0110, 0x577a, 0x0367), 0x0367, lib_vsprintf(FP(a_[1], a_[0]), FP(a_[3], a_[2]), a_[4]));
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(0);
	push16(0);
	push16(0);
	push16(0);
	IC(6);
	CALLF(0x4029, 0x00e2, 0x0377);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x23e2));
	push16(DGW(0x23e0));
	push16(0x5);
	push16(0);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(12);
	CALLF(0x4029, 0x2577, 0x039d);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_BPW(-0xc, rDX);
	SET_BPW(-0xe, rAX);
	les_bx(-0xe);
	SET_ESW(0x16, 0x311b);
	SET_ESW(0x14, 0xf);
	push16(0x4029);
	push16(0x17d0);
	push16(sDS);
	push16(0xe05e);
	push16(0x19);
	push16(0xf);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(17);
	CALLF(0x4029, 0x2577, 0x03d4);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(0x311b);
	push16(0x8b);
	push16(0);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x231a));
	push16(DGW(0x2318));
	push16(0xffff);
	push16(0xffff);
	push16(0x2d);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(15);
	CALLF(0x4029, 0x2a9b, 0x0400);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x3f);
	SET_BPW(-0xa, rAX);
	push16(0x311b);
	push16(0x8b);
	push16(BPW(-0xa));
	push16(0x4029);
	push16(0x17d0);
	push16(0xd);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(11);
	CALLF(0x4029, 0x2862, 0x0422);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(5);
	CALLF(0x4029, 0x36db, 0x0432);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(5);
	CALLF(0x4029, 0x2c62, 0x0442);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x1);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(5);
	CALLF(0x4029, 0x2c62, 0x0452);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(5);
	CALLF(0x4029, 0x2c62, 0x0462);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_BPW(-0x10, rDX);
	SET_BPW(-0x12, rAX);
	push16(DGW(0xef3a));
	push16(DGW(0xef3e));
	push16(0);
	push16(0);
	push16(BPW(-0x10));
	push16(BPW(-0x12));
	IC(12);
	CALLF(0x4029, 0x019c, 0x0488);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(0x1);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(5);
	CALLF(0x4029, 0x045d, 0x0498);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(4);
	CALLF(0x4029, 0x024c, 0x04a6);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	leave();
	IC(3);
	return retf();
}

/* 311b:0686: a save_dlg routine (calls speaker_0007, cfg_0470, crt_45a2, crt_476b, 0110:5923, crt_40d0 and more) */
int rw_save_dlg_0686(void)
{
	enter(0x14);
	push16(rSI);
	STACK_CHECK(4, 0x0696);
	SET_BPW(-0xc, 0x0);
	SET_BPW(-0xe, 0x0);
	IC(2);
L_06a0:;
	rAX = BPW(-0xe);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0xc)), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_06ca;
	push16(0x28);
	push16(0xc8);
	IC(3);
	CALLF(0x4681, 0x0007, 0x06b2);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	push16(DGW(0x23da));
	push16(DGW(0x23d8));
	IC(7);
	CALL_OWN(0x033a, 0x06c7);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(1);
L_06ca:;
	push16(DGW(0x23f2));
	push16(DGW(0x23f0));
	push16(DGW(0x23ea));
	push16(DGW(0x23e8));
	IC(6);
	CALL_OWN(0x012e, 0x06de);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	SET_BPW(-0xc, rDX);
	SET_BPW(-0xe, rAX);
	rAX = BPW(-0xe);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0xc)), 2, 0x3f);
	IC(6);
	if (cond(5))
		goto L_06f2;
	IC(1);
	goto L_08ce;
L_06f2:;
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(3);
	CALLF(0x157a, 0x0470, 0x06fd);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4)) {
		LOOP(0x06a0);
		goto L_06a0;
	}
	push16(sDS);
	push16(0x612e);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(5);
	CALLF(0x0110, 0x45a2, 0x0713);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0x2)), 2, 0x3f);
	IC(6);
	if (cond(5))
		goto L_0749;
	push16(0x28);
	push16(0xc8);
	IC(3);
	CALLF(0x4681, 0x0007, 0x072e);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	push16(DGW(0x239e));
	push16(DGW(0x239c));
	IC(7);
	CALL_OWN(0x033a, 0x0743);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_08ce;
L_0749:;
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(0x6);
	push16(0x1);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffec));
	push16(rAX);
	IC(8);
	CALLF(0x0110, 0x476b, 0x075d);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(0x1);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff6));
	push16(rAX);
	IC(9);
	CALLF(0x0110, 0x476b, 0x0774);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(0x6);
	push16(DGW(0x6122));
	push16(DGW(0x6120));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffec));
	push16(rAX);
	IC(8);
	CALLF(0x0110, 0x5923, 0x078b);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0798;
	(void)alu_sub(BPW(-0xa), 0x18, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_07cb;
L_0798:;
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(3);
	CALLF(0x0110, 0x40d0, 0x07a3);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(0x28);
	push16(0xc8);
	IC(4);
	CALLF(0x4681, 0x0007, 0x07b0);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	push16(DGW(0x23f6));
	push16(DGW(0x23f4));
	IC(7);
	CALL_OWN(0x033a, 0x07c5);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_08ce;
L_07cb:;
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(0x1);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	IC(8);
	CALLF(0x0110, 0x476b, 0x07df);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(0x1);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(9);
	CALLF(0x0110, 0x476b, 0x07f6);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	(void)alu_sub(BPW(-0x6), 0x96, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0807;
	(void)alu_sub(BPW(-0x8), 0xca, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_083a;
L_0807:;
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(3);
	CALLF(0x0110, 0x40d0, 0x0812);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(0x28);
	push16(0xc8);
	IC(4);
	CALLF(0x4681, 0x0007, 0x081f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	push16(DGW(0x23fa));
	push16(DGW(0x23f8));
	IC(7);
	CALL_OWN(0x033a, 0x0834);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_08ce;
L_083a:;
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(0x1);
	push16(0x2);
	push16(sDS);
	push16(0x50d4);
	IC(7);
	CALLF(0x0110, 0x476b, 0x084d);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(DGW(DG_CFG_MAXPLAYERS));
	push16(0xc);
	push16(sDS);
	push16(0xe2c8);
	IC(8);
	CALLF(0x0110, 0x476b, 0x0865);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(3);
	goto L_0886;
L_086c:;
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x3f);
	push16(sDS);
	push16(rAX);
	IC(8);
	CALLF(0x2b26, 0x05a2, 0x0882);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_0886:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x086c);
		goto L_086c;
	}
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(0x1);
	push16(0x2);
	push16(sDS);
	push16(0xe342);
	IC(7);
	CALLF(0x0110, 0x476b, 0x089f);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(0x1);
	push16(0x2);
	push16(sDS);
	push16(0x5160);
	IC(8);
	CALLF(0x0110, 0x476b, 0x08b5);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(4);
	CALLF(0x0110, 0x40d0, 0x08c3);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_DGW(0x50f6, 0x2);
	IC(3);
	goto L_08ce;
L_08ce:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* ---- 31a8 (score): source file score.cpp: scoring ---- */

/* 31a8:0001: a score routine (calls lxmul, ftol, score_0459; floating point) */
int rw_score_0001(void)
{
	enter(0xc);
	push16(rSI);
	STACK_CHECK(4, 0x0011);
	(void)alu_sub(DGW(DG_CFG_SCORING), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_0092;
	rAX = DGW(0xe340);
	rAX = (uint16_t)alu_imul(rAX, 0x1f4, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x1388, 0, 2, 0x0);
	SET_BPW(-0xc, rAX);
	x87_fild_m16(SSA(rBP - 0xc));
	x87_fst_m64(SSA(rBP - 0x8), 1);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(9);
	goto L_008a;
L_0033:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xd580)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(4);
	if (cond(4))
		goto L_0089;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	rCX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd60c))));
	rBX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd60a))));
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x3f);
	rAX = 0x1e;
	IC(7);
	GAME_STACK_PUSHED(0x0058); { uint32_t p_ = game_lxmul((uint32_t)rDX << 16 | rAX, (uint32_t)rCX << 16 | rBX); rAX = (uint16_t)p_; rDX = (uint16_t)(p_ >> 16); }
	SET_BPW(-0xc, rAX);
	SET_BPW(-0xa, rDX);
	x87_fild_m32(SSA(rBP - 0xc));
	x87_op_m64(X87_ADD, SSA(rBP - 0x8));
	x87_fst_m64(SSA(rBP - 0x8), 1);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd5fe))));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	SET_BPW(-0xc, rAX);
	x87_fild_m16(SSA(rBP - 0xc));
	x87_op_m64(X87_ADD, SSA(rBP - 0x8));
	x87_fst_m64(SSA(rBP - 0x8), 1);
	IC(15);
L_0089:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_008a:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0033);
		goto L_0033;
	}
	IC(1);
	goto L_00b0;
L_0092:;
	rAX = DGW(DG_CFG_MAXPLAYERS);
	rAX = (uint16_t)alu_imul(rAX, 0x3e8, 2, 0x0);
	rDX = DGW(0xe340);
	rDX = (uint16_t)alu_imul(rDX, 0xfa0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rDX, 0, 2, 0x0);
	SET_BPW(-0xc, rAX);
	x87_fild_m16(SSA(rBP - 0xc));
	x87_fst_m64(SSA(rBP - 0x8), 1);
	IC(9);
L_00b0:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_00ea;
L_00b4:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xd580)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_00e9;
	rAX = DGW(0xe340);
	SET_BPW(-0xc, rAX);
	x87_fild_m16(SSA(rBP - 0xc));
	x87_op_m64(X87_DIVR, SSA(rBP - 0x8));
	IC(5);
	GAME_STACK_PUSHED(0x00d4); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rDX);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x3f);
	push16(sDS);
	push16(rAX);
	IC(10);
	CALL_OWN(0x0459, 0x00e6);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_00e9:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_00ea:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x00b4);
		goto L_00b4;
	}
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* ---- 35fd (title): the title screen and its menus ("** Shareware Version **") ---- */

/* 35fd:0066: a title routine (no calls) */
int rw_title_0066(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	rSI = BPW(0x6);
	STACK_CHECK(6, 0x0078);
	{ uint32_t A = LIN(sDS, (uint16_t)(rSI + 0xc2eb)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0xe), 1, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_0084;
	{ (void)alu_sub(rSI, 0x2e, 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_0089;
L_0084:;
	rAX = 0x1;
	IC(2);
	goto L_008d;
L_0089:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_008d;
L_008d:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* ---- 39a1 (cfg_text): the settings file's text (its comment header) ---- */

/* 39a1:05c6: a cfg_text routine (calls 1b5a:0a90, cfg_text_062b) */
int rw_cfg_text_05c6(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x05d4);
	(void)alu_sub(DGW(0xe1e2), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_05dd;
	rBP = pop16();
	IC(2);
	return retf();
L_05dd:;
	push16(DGW(0x2262));
	push16(DGW(0x2260));
	IC(5);
	CALL_OWN(0x062b, 0x05ea);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_05fc;
	SET_DGW(0xe1e2, 0x1);
	IC(2);
	CALLF(0x1b5a, 0x0a90, 0x05fc);
L_05fc:;
	rBP = pop16();
	IC(2);
	return retf();
}

/* ---- 4029 (dialogs): the dialog and menu system ("Bad arg to MenuSlider") ---- */

/* 4029:39b5: a dialogs routine (no calls) */
int rw_dlg_39b5(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	les_bx(0x6);
	rAX = ESW(0x4);
	les_bx(0x6);
	rAX = (uint16_t)alu_sub(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rCX = rAX;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	IC(11);
	goto L_3a2f;
L_39ce:;
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x1, 0, 2, 0x8); }
	IC(7);
	if (cond(5))
		goto L_3a2e;
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x004c)); (void)alu_sub(rd16(A), rSI, 0, 2, 0x38); }
	IC(7);
	if (cond(14))
		goto L_3a08;
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rSI = ESW(0x4c);
	IC(6);
L_3a08:;
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0048)); (void)alu_sub(rd16(A), rCX, 0, 2, 0x30); }
	IC(7);
	if (cond(13))
		goto L_3a2e;
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rCX = ESW(0x48);
	IC(6);
L_3a2e:;
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	IC(1);
L_3a2f:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0008)); (void)alu_sub(rd16(A), rDX, 0, 2, 0x38); }
	IC(3);
	if (cond(15)) {
		LOOP(0x39ce);
		goto L_39ce;
	}
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	IC(2);
	goto L_3a75;
L_3a3c:;
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x1, 0, 2, 0x8); }
	IC(7);
	if (cond(5))
		goto L_3a74;
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x4c, rSI);
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x48, rCX);
	IC(12);
L_3a74:;
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	IC(1);
L_3a75:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0008)); (void)alu_sub(rd16(A), rDX, 0, 2, 0x3f); }
	IC(3);
	if (cond(15)) {
		LOOP(0x3a3c);
		goto L_3a3c;
	}
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}
