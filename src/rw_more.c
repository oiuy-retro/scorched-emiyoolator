/*
 * Rewritten functions that the matches added in stage 19 reach (tests/ai4_team.txt and
 * tests/ai4_rules.txt: teams, synchronous and simultaneous play, the gauges, the turn
 * order and more). See rewrite_impl.h for how they still work on the simulated machine.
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

/* ---- 1199 (list_help): list helpers that 0ecc, the score and the player code share ---- */

/* 1199:0714: a list_help routine (calls crt_2d25, bigint_0000, bigint_0153, ftol, bigint_01bc, bigint_00e3 and more; floating point) */
int rw_listh_0714(void)
{
	enter(0x3a);
	STACK_CHECK(3, 0x0723);
	rAX = 0x1199;
	rBX = 0x6e6;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x072e);
	SET_BPW(-0x2e, 0x6);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(5);
	CALLF(0x0c07, 0x0000, 0x073d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0xe, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(9);
	CALLF(0x0c07, 0x0153, 0x0754);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	SET_BPW(-0x2e, 0xe);
	x87_fld_m64(DSA(0x5190));
	x87_op_m32(X87_MUL, DSA(0x0124));
	IC(5);
	GAME_STACK_PUSHED(0x076b); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rDX);
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x01bc, 0x0777);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(sSS);
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(13);
	CALL_OWN(0x0991, 0x078e);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x079d);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x07ac);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	SET_BPW(-0x2e, 0x16);
	push16(0);
	push16(0x2710);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	IC(8);
	CALLF(0x0c07, 0x01bc, 0x07c3);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(sSS);
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffec));
	push16(rAX);
	IC(13);
	CALL_OWN(0x0a18, 0x07da);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffec));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x07e9);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x07f8);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	SET_BPW(-0x2e, 0x1e);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0x12, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe8));
	push16(rAX);
	IC(15);
	CALL_OWN(0x090a, 0x0819);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe8));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x0828);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	SET_BPW(-0x2e, 0x26);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0xe, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe4));
	push16(rAX);
	IC(15);
	CALL_OWN(0x090a, 0x0849);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe4));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x0858);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x0867);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rAX = BPW(-0x3a);
	wrs16(LIN(sSS, 0x0014), rAX);
	leave();
	IC(5);
	return retf();
}

/* ---- 1b5a (round): a round of play: turns, falling tanks ("Tanks ~Fall"), the speed check ("Getting MIPS") ---- */

/* 1b5a:06fc: a round routine (calls sin, ftol; floating point) */
int rw_round_06fc(void)
{
	enter(0xa);
	STACK_CHECK(3, 0x070b);
	rAX = BPW(0x8);
	SET_BPW(-0xa, rAX);
	x87_fild_m16(SSA(rBP - 0xa));
	x87_op_m64(X87_MUL, DSA(0x1d08));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x12), 1);
	IC(8);
	CALLF(0x0110, 0x1204, 0x0728);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = BPW(0xa);
	SET_BPW(-0xa, rAX);
	x87_fild_m16(SSA(rBP - 0xa));
	x87_reg(6, 0xc9);
	x87_fst_m64(SSA(rBP - 0x8), 1);
	x87_fld_m64(SSA(rBP - 0x8));
	x87_op_m64(X87_MUL, SSA(rBP - 0x8));
	x87_fld_m32(DSA(0x1d20));
	x87_op_m64(X87_MUL, DSA(0x512a));
	x87_reg(6, 0xf9);
	IC(13);
	GAME_STACK_PUSHED(0x0758); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	rAX = BPW(0x6);
	rDX = pop16();
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x3f);
	leave();
	IC(6);
	return retf();
}

/* ---- 22f6 (keyboard): the keyboard handler (INT 9) and the game's key buffer ---- */

/* 22f6:0498: a keyboard routine (calls crt_4d51) */
int rw_kbd_0498(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x04a6);
	a_[3] = 0x100;
	a_[2] = 0;
	a_[1] = sDS;
	a_[0] = 0xd0ba;
	IC(5);
	LIB_CALL(4, L_MEMSET, CALLF(0x0110, 0x4d51, 0x04b4), 0x04b4, lib_memset(FP(a_[1], a_[0]), a_[2], a_[3]));
	(void)alu_add((uint16_t)(rSP - 0x8), 0x8, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 22f6:04e8: a keyboard routine (no calls) */
int rw_kbd_04e8(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x04f6);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	IC(2);
	goto L_051b;
L_04fa:;
	rBX = rDX;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xd0ba)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(4);
	if (cond(4))
		goto L_050f;
	rBX = rDX;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xd0ba)); uint32_t r = alu_dec(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(4);
	goto L_051a;
L_050f:;
	rBX = rDX;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = BPW(0x6);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xd0ba)), rAX);
	IC(4);
L_051a:;
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	IC(1);
L_051b:;
	{ (void)alu_sub(rDX, 0x80, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x04fa);
		goto L_04fa;
	}
	rBP = pop16();
	IC(2);
	return retf();
}

/* 22f6:0525: a keyboard routine (no calls) */
int rw_kbd_0525(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0533);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_DGW(0xd1bc, rDX);
	SET_DGW(0xd1ba, rAX);
	rBP = pop16();
	IC(6);
	return retf();
}

/* ---- 273c (misc273c): three functions ---- */

/* 273c:004e: a misc273c routine (calls crt_2d25, bigint_01bc, listh_0038, bigint_26d0, bigint_00e3, 2d09:01d5 and more; floating point) */
int rw_misc273c_004e(void)
{
	enter(0x178);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x005f);
	rAX = 0x273c;
	rBX = 0x38;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x006a);
	x87_reg(1, 0xee);
	x87_fst_m64(SSA(rBP - 0x36), 1);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(5);
	goto L_0151;
L_0078:;
	SET_BPW(-0x22, 0x6);
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x21);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1212)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1210)))));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(9);
	CALLF(0x0c07, 0x01bc, 0x0094);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBX = rAX;
	sES = rDX;
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(sSS);
	push16(rAX);
	push16(sSS);
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(13);
	CALLF(0x1199, 0x0038, 0x00b1);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(4);
	CALLF(0x0c07, 0x26d0, 0x00bd);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_00e9;
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1216)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(4);
	if (cond(4))
		goto L_00e9;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(7);
	if (cond(5))
		goto L_00e9;
	rAX = 0x1;
	IC(2);
	goto L_00eb;
L_00e9:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_00eb:;
	push16(rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x00f8);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x0107);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rAX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(4);
	if (cond(4))
		goto L_013c;
	rBX = rDI;
	rBX = (uint16_t)alu_shift(23, rBX, 3, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfe88));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rSI = rDI;
	rSI = (uint16_t)alu_shift(23, rSI, 3, 2, 0x0);
	x87_fld_m64(LIN(sDS, (uint16_t)(rSI + 0x52ae)));
	x87_fst_m64(LIN(sCS, rBX), 1);
	rBX = rDI;
	rBX = (uint16_t)alu_shift(23, rBX, 3, 2, 0x0);
	x87_fld_m64(LIN(sDS, (uint16_t)(rBX + 0x52ae)));
	x87_op_m64(X87_ADD, SSA(rBP - 0x36));
	x87_fst_m64(SSA(rBP - 0x36), 1);
	IC(14);
	goto L_014e;
L_013c:;
	rBX = rDI;
	rBX = (uint16_t)alu_shift(23, rBX, 3, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfe88));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_reg(1, 0xee);
	x87_fst_m64(LIN(sCS, rBX), 1);
	IC(6);
L_014e:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(2);
L_0151:;
	{ (void)alu_sub(rDI, 0x1e, 0, 2, 0x3e); }
	IC(2);
	if (cond(13))
		goto L_0159;
	IC(1);
	LOOP(0x0078);
	goto L_0078;
L_0159:;
	x87_fld_m64(SSA(rBP - 0x36));
	x87_reg(1, 0xee);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x38));
	rAX = BPW(-0x38);
	exec_sahf();
	IC(8);
	if (cond(5))
		goto L_0172;
	IC(1);
	goto L_0234;
L_0172:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfe88));
	push16(rAX);
	push16(0x1e);
	IC(5);
	CALLF(0x2d09, 0x01d5, 0x017f);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rDI = 0xa;
	IC(3);
	goto L_022d;
L_0188:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfe88));
	push16(rAX);
	push16(0x1e);
	IC(5);
	CALLF(0x2d09, 0x0165, 0x0195);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x1e);
	rSI = rAX;
	SET_BPW(-0x22, 0xe);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x21);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1212)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1210)))));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(11);
	CALLF(0x0c07, 0x01bc, 0x01b6);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBX = rAX;
	sES = rDX;
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(sSS);
	push16(rAX);
	push16(sSS);
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	IC(13);
	CALLF(0x1199, 0x0038, 0x01d3);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	IC(4);
	CALLF(0x0c07, 0x26d0, 0x01df);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_01f7;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1216)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_01f7;
	rAX = 0x1;
	IC(2);
	goto L_01f9;
L_01f7:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_01f9:;
	push16(rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x0206);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x0215);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rAX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_022c;
	push16(rSI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALLF(0x0ecc, 0x0364, 0x0229);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_022c:;
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	IC(1);
L_022d:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x3f);
	IC(2);
	if (cond(14))
		goto L_0234;
	IC(1);
	LOOP(0x0188);
	goto L_0188;
L_0234:;
	rAX = BPW(-0x2e);
	wrs16(LIN(sSS, 0x0014), rAX);
	IC(3);
	goto L_023d;
L_023d:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* ---- 29c5 (play): source file play.cpp: a tank's turn, the status line ---- */

/* 29c5:067b: a play routine (calls text_0b87) */
int rw_play_067b(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	STACK_CHECK(6, 0x068b);
	SET_DGW(0xe9d4, 0x5);
	push16(DGW(0x220e));
	push16(DGW(0x220c));
	IC(4);
	CALLF(0x4699, 0x0b87, 0x069e);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x8, 0, 2, 0x3f);
	rSI = rAX;
	push16(DGW(0x2366));
	push16(DGW(0x2364));
	IC(6);
	CALLF(0x4699, 0x0b87, 0x06b3);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(rAX);
	push16(sDS);
	push16(0x5767);
	IC(5);
	CALLF(0x4699, 0x0b87, 0x06c0);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDX = pop16();
	rDX = (uint16_t)alu_add(rDX, rAX, 0, 2, 0x0);
	rDI = rDX;
	{ (void)alu_sub(rDI, rSI, 0, 2, 0x38); }
	IC(6);
	if (cond(14))
		goto L_06ce;
	rSI = rDI;
	IC(1);
L_06ce:;
	rAX = DGW(0xe9d4);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x0);
	SET_DGW(0xe9d6, rAX);
	rSI = 0x3e;
	rAX = DGW(0xe9d6);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x0);
	SET_DGW(0xe9d8, rAX);
	rAX = DGW(0xe9d8);
	SET_DGW(0xe9da, rAX);
	rAX = DGW(0xe9d4);
	SET_DGW(0xe9e8, rAX);
	rAX = DGW(0xe9d6);
	SET_DGW(0xe9ea, rAX);
	rSI = 0x3e;
	rAX = DGW(0xe9ea);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x3f);
	SET_DGW(0xe9ec, rAX);
	push16(DGW(0x236a));
	push16(DGW(0x2368));
	IC(22);
	CALLF(0x4699, 0x0b87, 0x0711);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(rAX);
	push16(sDS);
	push16(0x5769);
	IC(5);
	CALLF(0x4699, 0x0b87, 0x071e);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDX = pop16();
	rDX = (uint16_t)alu_add(rDX, rAX, 0, 2, 0x0);
	rSI = rDX;
	rAX = DGW(0xe9ec);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x3f);
	SET_DGW(0xe9ee, rAX);
	IC(8);
	goto L_0730;
L_0730:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 29c5:0734: a play routine (calls gfx_state_028f, crt_5754, text_0684, gfx_util_0180, 3359:0662, icons_00c7 and more; calls through a pointer) */
int rw_play_0734(void)
{
	enter(0x6);
	STACK_CHECK(3, 0x0743);
	SET_BPW(-0x6, 0x0);
	push16(DGW(0xef28));
	rAX = DGW(0xef40);
	rAX = (uint16_t)alu_add(rAX, 0xfff9, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xef3e);
	rAX = (uint16_t)alu_add(rAX, 0xfffb, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0x518e));
	push16(0x5);
	IC(11);
	CALLF_PTR(0xef14, 0x0764);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(DGW(0xef22));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x0770);
	rCX = pop16();
	push16(DGW(0x220e));
	push16(DGW(0x220c));
	push16(sDS);
	push16(0x576c);
	push16(sDS);
	push16(0xe05e);
	IC(8);
	CALLF(0x0110, 0x5754, 0x0786);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(sDS);
	push16(0xe05e);
	push16(DGW(0x518e));
	push16(DGW(0xe9d4));
	IC(6);
	CALLF(0x4699, 0x0684, 0x079a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xb, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(DG_CFG_MAXPLAYERS);
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xe9d6), 0, 2, 0x1);
	push16(rAX);
	push16(DGW(0x518e));
	rAX = DGW(0xe9d6);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	IC(13);
	CALLF(0x3ebb, 0x0180, 0x07bd);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(DGW(0xef2c));
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(DG_CFG_MAXPLAYERS);
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xe9d6), 0, 2, 0x1);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	push16(rAX);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	push16(rAX);
	push16(DGW(0xe9d6));
	IC(15);
	CALLF_PTR(0xef14, 0x07e4);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_STATUS_BAR), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_07f1;
	IC(1);
	goto L_08f7;
L_07f1:;
	push16(DGW(0xef22));
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x07fa);
	rCX = pop16();
	push16(DGW(0x2366));
	push16(DGW(0x2364));
	push16(sDS);
	push16(0x5770);
	push16(sDS);
	push16(0xe05e);
	IC(8);
	CALLF(0x0110, 0x5754, 0x0810);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	push16(sDS);
	push16(0xe05e);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xe9e8));
	IC(8);
	CALLF(0x4699, 0x0684, 0x0827);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0x17, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(DG_CFG_MAXPLAYERS);
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xe9ea), 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x1);
	push16(rAX);
	rAX = DGW(0xe9ea);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	IC(15);
	CALLF(0x3ebb, 0x0180, 0x084d);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(DGW(0xef2c));
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0x16, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(DG_CFG_MAXPLAYERS);
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xe9ea), 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	push16(rAX);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xd, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xe9ea));
	IC(15);
	CALLF_PTR(0xef14, 0x0876);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(DGW(0x236a));
	push16(DGW(0x2368));
	push16(sDS);
	push16(0x5774);
	push16(sDS);
	push16(0xe05e);
	IC(8);
	CALLF(0x0110, 0x5754, 0x088e);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	push16(sDS);
	push16(0xe05e);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xe9ec));
	IC(8);
	CALLF(0x4699, 0x0684, 0x08a5);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0x17, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(DG_CFG_MAXPLAYERS);
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xe9ee), 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x1);
	push16(rAX);
	rAX = DGW(0xe9ee);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	IC(15);
	CALLF(0x3ebb, 0x0180, 0x08cb);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(DGW(0xef2c));
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0x16, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(DG_CFG_MAXPLAYERS);
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xe9ee), 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	push16(rAX);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xd, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xe9ee));
	IC(15);
	CALLF_PTR(0xef14, 0x08f4);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	IC(1);
L_08f7:;
	IC(1);
	goto L_0954;
L_08f9:;
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(3);
	CALLF(0x3359, 0x0662, 0x0904);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx(-0x4);
	push16(ESW(0x1a));
	les_bx(-0x4);
	push16(ESW(0x16));
	push16(DGW(0x518e));
	les_bx(-0x4);
	rAX = ESW(0xa0);
	rAX = (uint16_t)alu_imul(rAX, 0xb, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xe9da), 0, 2, 0x3f);
	push16(rAX);
	IC(12);
	CALLF(0x2081, 0x00c7, 0x092e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_STATUS_BAR), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0954;
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(3);
	CALLF(0x3359, 0x06b4, 0x0943);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(4);
	CALLF(0x3359, 0x070f, 0x0951);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_0954:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	IC(7);
	CALLF(0x2b26, 0x1606, 0x0963);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x08f9);
		goto L_08f9;
	}
	leave();
	IC(2);
	return retf();
}

/* ---- 2b26 (player): source file player.cpp: the players ---- */

/* 2b26:06e9: a player routine (no calls) */
int rw_player_06e9(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x06f7);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd564);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_imul(rAX, 0xa, 2, 0x0);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0xaa), 0, 2, 0x3f);
	rBP = pop16();
	IC(11);
	return retf();
}

/* ---- 2d09 (vector): floating point helpers (29%) used by 32 parts; also the game's random numbers (r250, random) ---- */

/* 2d09:0165: a vector routine (calls rand; floating point) */
int rw_vector_0165(void)
{
	enter(0xa);
	push16(rSI);
	push16(rDI);
	rDI = BPW(0x6);
	STACK_CHECK(6, 0x0179);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x3f);
	IC(2);
	CALLF(0x0110, 0x1fa5, 0x0180);
	SET_BPW(-0xa, rAX);
	x87_fild_m16(SSA(rBP - 0xa));
	x87_op_m32(X87_DIV, DSA(0x5ee4));
	x87_fst_m64(SSA(rBP - 0x8), 1);
	IC(6);
	goto L_01aa;
L_0194:;
	les_bx(0x8);
	x87_fld_m64(LIN(sES, rBX));
	x87_op_m64(X87_SUBR, SSA(rBP - 0x8));
	x87_fst_m64(SSA(rBP - 0x8), 1);
	{ uint32_t A = SSA(rBP + 0x8); uint32_t r = alu_add(rds16(A), 0x8, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(7);
L_01aa:;
	x87_fld_m64(SSA(rBP - 0x8));
	x87_reg(1, 0xee);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0xa));
	rAX = BPW(-0xa);
	exec_sahf();
	IC(8);
	if (cond(3))
		goto L_01c4;
	{ (void)alu_sub(rSI, rDI, 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0194);
		goto L_0194;
	}
L_01c4:;
	{ (void)alu_sub(rSI, rDI, 0, 2, 0x3f); }
	IC(2);
	if (cond(12))
		goto L_01cd;
	rAX = (uint16_t)((uint16_t)(rDI + 0xffff));
	rSI = rAX;
	IC(2);
L_01cd:;
	rAX = rSI;
	IC(2);
	goto L_01d1;
L_01d1:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 2d09:01d5: a vector routine (no calls; floating point) */
int rw_vector_01d5(void)
{
	enter(0xa);
	rCX = BPW(0x6);
	STACK_CHECK(4, 0x01e7);
	x87_reg(1, 0xee);
	x87_fst_m64(SSA(rBP - 0x8), 1);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	IC(5);
	goto L_020d;
L_01f4:;
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	les_bx(0x8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fld_m64(LIN(sES, rBX));
	x87_op_m64(X87_ADD, SSA(rBP - 0x8));
	x87_fst_m64(SSA(rBP - 0x8), 1);
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	IC(9);
L_020d:;
	{ (void)alu_sub(rDX, rCX, 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x01f4);
		goto L_01f4;
	}
	x87_fld_m64(SSA(rBP - 0x8));
	x87_reg(1, 0xee);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0xa));
	rAX = BPW(-0xa);
	exec_sahf();
	IC(8);
	if (cond(3))
		goto L_0261;
	x87_reg(1, 0xe8);
	x87_op_m64(X87_DIV, SSA(rBP - 0x8));
	x87_fst_m64(SSA(rBP - 0x8), 1);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	IC(6);
	goto L_025b;
L_0238:;
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	les_bx(0x8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fld_m64(LIN(sES, rBX));
	x87_op_m64(X87_MUL, SSA(rBP - 0x8));
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	les_bx(0x8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fst_m64(LIN(sES, rBX), 1);
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	IC(13);
L_025b:;
	{ (void)alu_sub(rDX, rCX, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0238);
		goto L_0238;
	}
	IC(1);
	goto L_0271;
L_0261:;
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) | (uint32_t)(rCX), 2, 0x3f);
	IC(2);
	if (cond(14))
		goto L_0271;
	les_bx(0x8);
	x87_reg(1, 0xe8);
	x87_fst_m64(LIN(sES, rBX), 1);
	IC(4);
L_0271:;
	leave();
	IC(2);
	return retf();
}

/* ---- 3005 (dlg3005): a dialog with drawing ---- */

/* 3005:0742: a dlg3005 routine (calls through a pointer) */
int rw_dlg3005_0742(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x8);
	rDI = BPW(0xc);
	STACK_CHECK(8, 0x0758);
	push16(DGW(0xef28));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	push16(rAX);
	push16(BPW(0xa));
	rAX = (uint16_t)((uint16_t)(rSI + 0xffff));
	push16(rAX);
	push16(BPW(0x6));
	IC(8);
	CALLF_PTR(0xef14, 0x076e);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	(void)alu_sub(BPW(0xe), 0x0, 0, 2, 0x9);
	IC(3);
	if (cond(4))
		goto L_078b;
	rBX = BPW(0xe);
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	rAX = 0xd49e;
	rAX = (uint16_t)alu_add(rAX, 0x18, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sDS, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(7);
	if (cond(5))
		goto L_079e;
L_078b:;
	push16(DGW(0xef28));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0xffff));
	push16(rAX);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	IC(9);
	goto L_07bc;
L_079e:;
	push16(DGW(0xef32));
	rAX = (uint16_t)((uint16_t)(rSI + 0xffff));
	push16(rAX);
	push16(BPW(0x6));
	IC(5);
	CALLF_PTR(0xeef4, 0x07ad);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef26));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	push16(rAX);
	push16(rSI);
	push16(BPW(0x6));
	IC(6);
L_07bc:;
	IC(1);
	CALLF_PTR(0xef10, 0x07c0);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = DGW(DG_CFG_MAXPLAYERS);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(0xe), 0, 2, 0x9); }
	IC(5);
	if (cond(4))
		goto L_07da;
	rBX = BPW(0xe);
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xd64a)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_07f4;
L_07da:;
	push16(DGW(0xef28));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0xffff));
	push16(rAX);
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	push16(rAX);
	IC(9);
	CALLF_PTR(0xef10, 0x07ef);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_0819;
L_07f4:;
	push16(DGW(0xef30));
	push16(rDI);
	rAX = (uint16_t)((uint16_t)(rSI + 0xffff));
	push16(rAX);
	push16(BPW(0xa));
	IC(6);
	CALLF_PTR(0xef10, 0x0804);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xef2e));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	push16(rAX);
	push16(BPW(0xa));
	IC(6);
	CALLF_PTR(0xeef4, 0x0816);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(1);
L_0819:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* ---- 31a8 (score): source file score.cpp: scoring ---- */

/* 31a8:052d: a score routine (calls crt_2d25, bigint_01bc, listh_090a, bigint_00e3) */
int rw_score_052d(void)
{
	enter(0x26);
	STACK_CHECK(3, 0x053c);
	rAX = 0x31a8;
	rBX = 0x51f;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x0547);
	SET_BPW(-0x1a, 0x6);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x01bc, 0x055c);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(sSS);
	push16(rAX);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(12);
	CALLF(0x1199, 0x090a, 0x0578);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x0587);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x0596);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rAX = BPW(-0x26);
	wrs16(LIN(sSS, 0x0014), rAX);
	leave();
	IC(5);
	return retf();
}

/* ---- 3359 (turn): turn order helpers ---- */

/* 3359:000f: a turn routine (calls 22f6:0498, 22f6:04bb, 22f6:04e8, kbd_0039, crt_4d51, 22f6:0525 and more) */
int rw_turn_000f(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x6);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0020);
	rAX = DGW(DG_TIMER_TICKS);
	SET_BPW(-0x6, rAX);
	IC(3);
	CALLF(0x22f6, 0x0498, 0x002b);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0068;
L_002f:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xd58a)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_0067;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xd580)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(4);
	if (cond(4))
		goto L_0067;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(2);
	goto L_0062;
L_004d:;
	push16(rSI);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xc, 2, 0x21);
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + rDI + 0xe2c8))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	push16(rAX);
	IC(7);
	CALLF(0x22f6, 0x04bb, 0x005e);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(2);
L_0062:;
	{ (void)alu_sub(rDI, 0x6, 0, 2, 0x3e); }
	IC(2);
	if (cond(12)) {
		LOOP(0x004d);
		goto L_004d;
	}
L_0067:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0068:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x002f);
		goto L_002f;
	}
	push16(0xa);
	IC(2);
	CALLF(0x22f6, 0x04e8, 0x0075);
	rCX = pop16();
	push16(0x2);
	IC(3);
	CALLF(0x22f6, 0x0039, 0x007d);
	rCX = pop16();
	SET_BPW(-0x2, rAX);
	a_[3] = 0x16;
	a_[2] = 0;
	a_[1] = sDS;
	a_[0] = 0xeca2;
	IC(7);
	LIB_CALL(4, L_MEMSET, CALLF(0x0110, 0x4d51, 0x008e), 0x008e, lib_memset(FP(a_[1], a_[0]), a_[2], a_[3]));
	(void)alu_add((uint16_t)(rSP - 0x8), 0x8, 0, 2, 0x3f);
	push16(sDS);
	push16(0xeca2);
	IC(4);
	CALLF(0x22f6, 0x0525, 0x009a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_DGW(0xe1e2, 0x0);
	IC(3);
	CALLF(0x29c5, 0x0734, 0x00a8);
	SET_DGW(0xeca0, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(3);
	goto L_00fa;
L_00b2:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xd58a)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x38); }
	IC(4);
	if (cond(14))
		goto L_00f9;
	rBX = DGW(0xeca0);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xec8c)), rSI);
	{ uint32_t A = DSA(0xeca0); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x0);
	SET_DGW(0x5184, sDS);
	SET_DGW(DG_CUR_TANK, rAX);
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	rBX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd58a))));
	rBX = (uint16_t)alu_shift(23, rBX, 4, 2, 0x3f);
	IC(16);
	{ uint32_t a_ = LIN(sDS, (uint16_t)(rBX + 0x26a)); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x00f6); }
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_00f9:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_00fa:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x00b2);
		goto L_00b2;
	}
	SET_BPW(-0x4, 0x0);
	IC(2);
	CALLF(0x1b5a, 0x2a0e, 0x010a);
	IC(1);
	goto L_01b9;
L_010d:;
	(void)alu_sub(DGW(0xe1e2), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_011b;
	(void)alu_sub(DGW(0x50f6), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_012a;
L_011b:;
	(void)alu_sub(DGW(0xe1e2), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0127;
	IC(1);
	CALLF(0x24b1, 0x0e84, 0x0127);
L_0127:;
	IC(1);
	goto L_01ea;
L_012a:;
	(void)alu_sub(DGW(0xecb6), 0x3b, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0148;
	IC(1);
	CALLF(0x39a1, 0x01e8, 0x0136);
	a_[3] = 0x16;
	a_[2] = 0;
	a_[1] = sDS;
	a_[0] = 0xeca2;
	IC(5);
	LIB_CALL(4, L_MEMSET, CALLF(0x0110, 0x4d51, 0x0143), 0x0143, lib_memset(FP(a_[1], a_[0]), a_[2], a_[3]));
	(void)alu_add((uint16_t)(rSP - 0x8), 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_01b9;
L_0148:;
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_add(rAX, 0x14, 0, 2, 0x0);
	{ (void)alu_sub(rAX, DGW(DG_TIMER_TICKS), 0, 2, 0x3f); }
	IC(4);
	if (cond(15))
		goto L_015f;
	rAX = DGW(DG_TIMER_TICKS);
	SET_BPW(-0x6, rAX);
	IC(5);
	CALL_OWN(0x01ee, 0x015f);
L_015f:;
	IC(1);
	CALLF(0x1b5a, 0x0b1f, 0x0164);
	(void)alu_sub(DGW(0xeca0), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(14))
		goto L_01b9;
	(void)alu_sub(DGW(0xe340), 0x1, 0, 2, 0x3f);
	IC(2);
	if (cond(14))
		goto L_01b9;
	(void)alu_sub(DGW(DG_CFG_FAST_COMPUTERS), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_018a;
	IC(1);
	CALLF(0x24b1, 0x06aa, 0x017e);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_018a;
	SET_DGW(0x50f0, 0x1);
	IC(2);
	goto L_0190;
L_018a:;
	SET_DGW(0x50f0, 0x0);
	IC(1);
L_0190:;
	(void)alu_sub(DGW(0x50f0), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_01a9;
	rAX = 0x28;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, DGW(0xeca0), 2))) { IC(2); BAIL_RW(0x019b); }
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rDX = BPW(-0x4);
	{ (void)alu_sub(rAX, rDX, 0, 2, 0x3f); }
	IC(7);
	if (cond(13))
		goto L_01b9;
L_01a9:;
	SET_BPW(-0x4, 0x0);
	SET_DGW(0x50ec, 0x0);
	IC(5);
	CALL_OWN(0x03d6, 0x01b9);
L_01b9:;
	IC(1);
	CALLF(0x24b1, 0x0ff5, 0x01be);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_01c5;
	IC(1);
	LOOP(0x010d);
	goto L_010d;
L_01c5:;
	IC(1);
	goto L_01cc;
L_01c7:;
	IC(1);
	CALLF(0x1b5a, 0x0b1f, 0x01cc);
L_01cc:;
	(void)alu_sub(DGW(0x1c78), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(15)) {
		LOOP(0x01c7);
		goto L_01c7;
	}
	push16(0);
	push16(0);
	IC(3);
	CALLF(0x22f6, 0x0525, 0x01dc);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(BPW(-0x2));
	IC(3);
	CALLF(0x22f6, 0x0039, 0x01e7);
	rCX = pop16();
	IC(2);
	goto L_01ea;
L_01ea:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 3359:01ee: a turn routine (calls 02fe) */
int rw_turn_01ee(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	STACK_CHECK(6, 0x01fe);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0249;
L_0202:;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xeca2)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(4);
	if (cond(4))
		goto L_0248;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xd580)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(4);
	if (cond(4))
		goto L_0248;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(2);
	goto L_0243;
L_021e:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xc, 2, 0x0);
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + rDI + 0xe2c8))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	{ (void)alu_sub(rAX, rd16(LIN(sDS, (uint16_t)(rBX + 0xeca2))), 0, 2, 0x3f); }
	IC(8);
	if (cond(5))
		goto L_0242;
	SET_DGW(0x50ec, 0x0);
	push16(rDI);
	push16(rSI);
	IC(6);
	CALL_OWN(0x02fe, 0x023f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_0242:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(1);
L_0243:;
	{ (void)alu_sub(rDI, 0x6, 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x021e);
		goto L_021e;
	}
L_0248:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0249:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0202);
		goto L_0202;
	}
	IC(1);
	goto L_0251;
L_0251:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 3359:0255: a turn routine (calls gfx_467b_0005) */
int rw_turn_0255(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	rSI = BPW(0x6);
	STACK_CHECK(6, 0x0267);
	(void)alu_sub(DGW(DG_CFG_SKY), 0x6, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0271;
	IC(1);
	goto L_02fb;
L_0271:;
	rAX = BPW(0x8);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x1e);
	IC(3);
	if (cond(4))
		goto L_027f;
	{ (void)alu_sub(rAX, 0x1, 0, 2, 0x1e); }
	IC(2);
	if (cond(4))
		goto L_0287;
	IC(1);
	goto L_028f;
L_027f:;
	push16(0);
	push16(0);
	push16(0);
	IC(4);
	goto L_02b9;
L_0287:;
	push16(0x3f);
	push16(0x3f);
	push16(0x3f);
	IC(4);
	goto L_02b9;
L_028f:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	rAX = 0x3f;
	rAX = (uint16_t)alu_sub(rAX, rd16(LIN(sDS, (uint16_t)(rBX + 0xd588))), 0, 2, 0x0);
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	rAX = 0x3f;
	rAX = (uint16_t)alu_sub(rAX, rd16(LIN(sDS, (uint16_t)(rBX + 0xd586))), 0, 2, 0x0);
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	rAX = 0x3f;
	rAX = (uint16_t)alu_sub(rAX, rd16(LIN(sDS, (uint16_t)(rBX + 0xd584))), 0, 2, 0x1e);
	push16(rAX);
	IC(15);
L_02b9:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x21);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd582)))));
	IC(4);
	CALLF(0x467b, 0x0005, 0x02c8);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x1e);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd588)))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd586)))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd584)))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x21);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd582)))));
	IC(14);
	CALLF(0x467b, 0x0005, 0x02f8);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(1);
L_02fb:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 3359:03d6: a turn routine (calls player_0abe, tank_0ad4, player_12e0, play_145b, play_1102, 0255) */
int rw_turn_03d6(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	STACK_CHECK(6, 0x03e6);
	(void)alu_sub(DGW(0xeca0), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_03f0;
	IC(1);
	goto L_05ee;
L_03f0:;
	{ uint32_t A = DSA(0x6218); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = DGW(0x6218);
	{ (void)alu_sub(rAX, DGW(0xeca0), 0, 2, 0x30); }
	IC(4);
	if (cond(12))
		goto L_0403;
	SET_DGW(0x6218, 0x0);
	IC(1);
L_0403:;
	rBX = DGW(0x6218);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rBX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xec8c))));
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xd580)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(6);
	if (cond(5))
		goto L_0430;
	{ uint32_t A = DSA(0xeca0); uint32_t r = alu_dec(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	rBX = DGW(0xeca0);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xec8c))));
	rBX = DGW(0x6218);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xec8c)), rAX);
	IC(7);
L_0430:;
	rBX = DGW(0x6218);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rBX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xec8c))));
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xd580)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(6);
	if (cond(4)) {
		LOOP(0x03f0);
		goto L_03f0;
	}
	rBX = DGW(0x6218);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xec8c))));
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x0);
	SET_DGW(0x5184, sDS);
	SET_DGW(DG_CUR_TANK, rAX);
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(0x16);
	SET_DGW(0xe344, rAX);
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x002e)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(13);
	if (cond(4))
		goto L_0476;
	IC(1);
	goto L_05ee;
L_0476:;
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(0xae);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(ESW(0xb0)), 2, 0x8);
	IC(4);
	if (cond(4))
		goto L_0499;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00ae)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0018)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(4);
	if (cond(4))
		goto L_0499;
	IC(1);
	goto L_051a;
L_0499:;
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	les_bx_ds(DG_CUR_TANK);
	rBX = ESW(0x22);
	rBX = (uint16_t)alu_shift(23, rBX, 4, 2, 0x3f);
	IC(6);
	{ uint32_t a_ = LIN(sDS, (uint16_t)(rBX + 0x26a)); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x04b0); }
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0032)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x30); }
	IC(4);
	if (cond(13))
		goto L_04c8;
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(0x32, 0x0);
	IC(2);
L_04c8:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0034)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x30); }
	IC(3);
	if (cond(13))
		goto L_04dd;
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(0x34, 0x0);
	IC(2);
L_04dd:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0032)); (void)alu_sub(rd16(A), 0xb4, 0, 2, 0x38); }
	IC(3);
	if (cond(14))
		goto L_04f3;
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(0x32, 0xb4);
	IC(2);
L_04f3:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(sES);
	{ uint32_t A = DSA(DG_CUR_TANK); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rAX = (uint16_t)(rd16(LIN(sES, (uint16_t)(rSI + 0x0036))));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	sES = pop16();
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(10);
	if (cond(5))
		goto L_051a;
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(0x36, 0x0);
	IC(2);
L_051a:;
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(TANK_POWER);
	les_bx_ds(DG_CUR_TANK);
	{ (void)alu_sub(rAX, ESW(0x34), 0, 2, 0x3f); }
	IC(5);
	if (cond(4))
		goto L_058f;
	les_bx_ds(DG_CUR_TANK);
	rDI = ESW(TANK_POWER);
	les_bx_ds(DG_CUR_TANK);
	rAX = rDI;
	rAX = (uint16_t)alu_sub(rAX, ESW(0x34), 0, 2, 0x0);
	rSI = rAX;
	{ (void)alu_sub(rSI, 0xfff1, 0, 2, 0x3f); }
	IC(8);
	if (cond(13))
		goto L_054c;
	rSI = 0xfff1;
	IC(2);
	goto L_054f;
L_054c:;
	rSI = 0xf;
	IC(1);
L_054f:;
	push16(rSI);
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(4);
	CALLF(0x2b26, 0x0abe, 0x055d);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x3f);
	IC(3);
	if (cond(14))
		goto L_0568;
	push16(0x1);
	IC(2);
	goto L_056a;
L_0568:;
	push16(0);
	IC(1);
L_056a:;
	les_bx_ds(DG_CUR_TANK);
	push16(ESW(0xa0));
	IC(4);
	CALL_OWN(0x0255, 0x0577);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + TANK_POWER)); (void)alu_sub(rd16(A), rDI, 0, 2, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_058d;
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(0x34, rDI);
	IC(2);
L_058d:;
	IC(1);
	goto L_05ee;
L_058f:;
	IC(1);
	goto L_05b8;
L_0591:;
	IC(1);
	CALLF(0x3a22, 0x0ad4, 0x0596);
	les_bx_ds(DG_CUR_TANK);
	{ (void)alu_sub(rAX, ESW(0x32), 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_05a4;
	push16(0xffff);
	IC(2);
	goto L_05a6;
L_05a4:;
	push16(0x1);
	IC(1);
L_05a6:;
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(3);
	CALLF(0x2b26, 0x12e0, 0x05b3);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(2);
	goto L_05ee;
L_05b8:;
	IC(1);
	CALLF(0x3a22, 0x0ad4, 0x05bd);
	les_bx_ds(DG_CUR_TANK);
	{ (void)alu_sub(rAX, ESW(0x32), 0, 2, 0x3f); }
	IC(3);
	if (cond(5)) {
		LOOP(0x0591);
		goto L_0591;
	}
	les_bx_ds(DG_CUR_TANK);
	push16(ESW(0x36));
	IC(3);
	CALLF(0x29c5, 0x145b, 0x05d4);
	rCX = pop16();
	push16(0x2);
	les_bx_ds(DG_CUR_TANK);
	push16(ESW(0xa0));
	IC(6);
	CALL_OWN(0x0255, 0x05e4);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	CALLF(0x29c5, 0x1102, 0x05ec);
	IC(1);
	goto L_05ee;
L_05ee:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 3359:05f2: a turn routine (calls through a pointer) */
int rw_turn_05f2(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rDI = BPW(0x6);
	rSI = BPW(0xa);
	STACK_CHECK(8, 0x0608);
	{ (void)alu_sub(rSI, 0xa, 0, 2, 0x38); }
	IC(2);
	if (cond(14))
		goto L_0612;
	rSI = 0xa;
	IC(2);
	goto L_0618;
L_0612:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x30);
	IC(2);
	if (cond(13))
		goto L_0618;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(1);
L_0618:;
	{ (void)alu_sub(rSI, 0xa, 0, 2, 0x8); }
	IC(2);
	if (cond(4))
		goto L_0639;
	push16(DGW(0xef2c));
	rAX = BPW(0x8);
	rAX = (uint16_t)alu_add(rAX, 0x9, 0, 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x3f);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0x0005));
	push16(rAX);
	push16(BPW(0x8));
	push16(rDI);
	IC(10);
	CALLF_PTR(0xef14, 0x0636);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	IC(1);
L_0639:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x3f);
	IC(2);
	if (cond(14))
		goto L_065c;
	push16(BPW(0xc));
	rAX = BPW(0x8);
	rAX = (uint16_t)alu_add(rAX, 0x9, 0, 2, 0x0);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0x0005));
	push16(rAX);
	rAX = BPW(0x8);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x3f);
	push16(rAX);
	push16(rDI);
	IC(12);
	CALLF_PTR(0xef14, 0x0659);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	IC(1);
L_065c:;
	IC(1);
	goto L_065e;
L_065e:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 3359:0662: a turn routine (calls 05f2) */
int rw_turn_0662(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x0671);
	les_bx(0x6);
	rSI = ESW(0x9e);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x38);
	IC(4);
	if (cond(15))
		goto L_0681;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_068b;
L_0681:;
	rBX = 0x64;
	rAX = rSI;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(3); BAIL_RW(0x0687); }
	rSI = rAX;
	IC(5);
L_068b:;
	les_bx(0x6);
	push16(ESW(0x1a));
	push16(rSI);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0xa0);
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xe9d6), 0, 2, 0x3f);
	push16(rAX);
	IC(13);
	CALL_OWN(0x05f2, 0x06ac);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_06b1;
L_06b1:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 3359:06b4: a turn routine (calls player_121f, 05f2) */
int rw_turn_06b4(void)
{
	enter(0x2);
	STACK_CHECK(3, 0x06c3);
	(void)alu_sub(DGW(DG_CFG_STATUS_BAR), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_06cc;
	leave();
	IC(2);
	return retf();
L_06cc:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x2b26, 0x121f, 0x06d7);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rBX = 0xa;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(3); BAIL_RW(0x06de); }
	SET_BPW(-0x2, rAX);
	les_bx(0x6);
	push16(ESW(0x1a));
	push16(BPW(-0x2));
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xd, 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0xa0);
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xe9ee), 0, 2, 0x3f);
	push16(rAX);
	IC(18);
	CALL_OWN(0x05f2, 0x0708);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	leave();
	IC(3);
	return retf();
}

/* 3359:070f: a turn routine (calls lxmul, crt_1816, 05f2) */
int rw_turn_070f(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x071e);
	(void)alu_sub(DGW(DG_CFG_STATUS_BAR), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0727;
	IC(1);
	goto L_0795;
L_0727:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00a4)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x38); }
	IC(3);
	if (cond(15))
		goto L_0740;
	IC(1);
	if (cond(5))
		goto L_073c;
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00a2)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x9); }
	IC(2);
	if (cond(7))
		goto L_0740;
L_073c:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_076d;
L_0740:;
	les_bx(0x6);
	push16(ESW(0xa8));
	push16(ESW(0xa6));
	les_bx(0x6);
	rCX = ESW(0xa4);
	rBX = ESW(0xa2);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x3f);
	rAX = 0xa;
	IC(9);
	GAME_STACK_PUSHED(0x0764); { uint32_t p_ = game_lxmul((uint32_t)rDX << 16 | rAX, (uint32_t)rCX << 16 | rBX); rAX = (uint16_t)p_; rDX = (uint16_t)(p_ >> 16); }
	push16(rDX);
	push16(rAX);
	IC(3);
	CALLF(0x0110, 0x1816, 0x076b);
	rSI = rAX;
	IC(1);
L_076d:;
	les_bx(0x6);
	push16(ESW(0x1a));
	push16(rSI);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xd, 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0xa0);
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xe9ea), 0, 2, 0x3f);
	push16(rAX);
	IC(13);
	CALL_OWN(0x05f2, 0x0790);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_0795;
L_0795:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* ---- 35c2 (ai_35c2): computer player helper ---- */

/* 35c2:0163: a ai_35c2 routine (calls random, main_0ff5, 3005:029a, aicom_0abc, ai_35c2_000a, 0163) */
int rw_ai_35c2_0163(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x1a);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0174);
	les_bx(0x6);
	rAX = ESW(0xae);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(ESW(0xb0)), 2, 0x8);
	IC(4);
	if (cond(4))
		goto L_01b0;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00ae)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0018)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(4);
	if (cond(4))
		goto L_01b0;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00ae)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xa0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x007a)); (void)alu_sub(rd16(A), 0x1, 0, 2, 0x3f); }
	IC(8);
	if (cond(4))
		goto L_01b0;
	IC(1);
	goto L_02df;
L_01b0:;
	SET_BPW(-0x4, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(3);
	goto L_01e7;
L_01b9:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xd580)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(4);
	if (cond(4))
		goto L_01e6;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x007a)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(6);
	if (cond(5))
		goto L_01e6;
	rBX = BPW(-0x4);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe6));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	wrs16(LIN(sSS, rBX), rSI);
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(6);
L_01e6:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_01e7:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x01b9);
		goto L_01b9;
	}
	(void)alu_sub(BPW(-0x4), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_01f6;
	IC(1);
	goto L_02ef;
L_01f6:;
	a_[0] = BPW(-0x4);
	IC(2);
	GAME_STACK(1, 0x01fe); rAX = game_random(a_[0]);
	rCX = a_[0];
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rDX = (uint16_t)((uint16_t)(rBP + 0xffe6));
	rAX = (uint16_t)alu_add(rAX, rDX, 0, 2, 0x0);
	rBX = rAX;
	rAX = (uint16_t)(rds16(LIN(sSS, rBX)));
	SET_BPW(-0x2, rAX);
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x0);
	les_bx(0x6);
	SET_ESW(0xb0, sDS);
	SET_ESW(0xae, rAX);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00ae)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	les_bx(0x6);
	{ (void)alu_sub(rAX, ESW(0xe), 0, 2, 0x3f); }
	IC(19);
	if (cond(14))
		goto L_0245;
	les_bx(0x6);
	SET_ESW(0x32, 0x41);
	IC(3);
	goto L_024e;
L_0245:;
	les_bx(0x6);
	SET_ESW(0x32, 0x73);
	IC(2);
L_024e:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALL_OWN(0x000a, 0x0258);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00ae)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xa0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x007a)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(9);
	if (cond(4))
		goto L_02df;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	SET_BPW(-0x6, 0x0);
	IC(3);
	goto L_02ac;
L_027f:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00a0)); (void)alu_sub(rd16(A), rDI, 0, 2, 0x8); }
	IC(3);
	if (cond(4))
		goto L_02ab;
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xd580)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(4);
	if (cond(4))
		goto L_02ab;
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x007a)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(6);
	if (cond(5))
		goto L_02ab;
	SET_BPW(-0x6, 0x1);
	IC(1);
L_02ab:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(1);
L_02ac:;
	{ (void)alu_sub(rDI, 0xa, 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x027f);
		goto L_027f;
	}
	(void)alu_sub(BPW(-0x6), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_02d0;
	IC(1);
	CALLF(0x24b1, 0x0ff5, 0x02bc);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_02ce;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x3005, 0x029a, 0x02cb);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_02ce:;
	IC(1);
	goto L_02ef;
L_02d0:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALL_OWN(0x0163, 0x02da);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_02ef;
L_02df:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x12c5, 0x0abc, 0x02ea);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_02ef;
L_02ef:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* ---- 3823 (gauges): the gauges ("%d%%", "%3d") ---- */

/* 3823:0000: a gauges routine (calls icons_0210, gfx_state_028f, text_0684, icons_00c7, player_121f, crt_5754; calls through a pointer) */
int rw_gauges_0000(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x000f);
	push16(DGW(0xef28));
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0x17, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xe9fa);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	push16(rAX);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xe9f4));
	IC(12);
	CALLF_PTR(0xef14, 0x002e);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	les_bx_ds(0xe1de);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x000e)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(4);
	if (cond(13))
		goto L_006b;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0096)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x38); }
	IC(3);
	if (cond(14))
		goto L_004f;
	push16(DGW(0xef2c));
	push16(0x3);
	IC(3);
	goto L_0055;
L_004f:;
	push16(DGW(0xef24));
	push16(0xa);
	IC(2);
L_0055:;
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xe9f6));
	IC(5);
	CALLF(0x2081, 0x0210, 0x0065);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(2);
	goto L_00f5;
L_006b:;
	push16(DGW(0xef22));
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x0074);
	rCX = pop16();
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(sES);
	{ uint32_t A = DSA(0xe1de); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rAX = (uint16_t)(rd16(LIN(sES, (uint16_t)(rSI + 0x000e))));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	sES = pop16();
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	push16(sDS);
	push16(0x646e);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xe9f4));
	IC(17);
	CALLF(0x4699, 0x0684, 0x00a2);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0096)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x38); }
	IC(4);
	if (cond(14))
		goto L_00d6;
	les_bx(0x6);
	rDX = ESW(0xc8);
	rAX = ESW(0xc6);
	{ (void)alu_sub(rDX, DGW(0xe1e0), 0, 2, 0x8); }
	IC(5);
	if (cond(5))
		goto L_00d6;
	{ (void)alu_sub(rAX, DGW(0xe1de), 0, 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_00d6;
	les_bx(0x6);
	rAX = ESW(0x1a);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x0);
	push16(rAX);
	IC(5);
	goto L_00da;
L_00d6:;
	push16(DGW(0xef22));
	IC(1);
L_00da:;
	les_bx_ds(0xe1de);
	push16(ESW(0xe));
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xe9f6));
	IC(7);
	CALLF(0x2081, 0x00c7, 0x00f2);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_00f5:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0096)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_0119;
	les_bx(0x6);
	rDX = ESW(0xc8);
	rAX = ESW(0xc6);
	{ (void)alu_sub(rDX, DGW(0xe1e0), 0, 2, 0x3f); }
	IC(5);
	if (cond(5))
		goto L_0119;
	{ (void)alu_sub(rAX, DGW(0xe1de), 0, 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_011f;
L_0119:;
	push16(DGW(0xef24));
	IC(2);
	goto L_0123;
L_011f:;
	push16(DGW(0xef22));
	IC(1);
L_0123:;
	IC(1);
	CALLF(0x3fb1, 0x028f, 0x0128);
	rCX = pop16();
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALLF(0x2b26, 0x121f, 0x0134);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(rAX);
	push16(sDS);
	push16(0x6471);
	push16(sDS);
	push16(0xe05e);
	IC(7);
	CALLF(0x0110, 0x5754, 0x0145);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	push16(sDS);
	push16(0xe05e);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xe9f8));
	IC(8);
	CALLF(0x4699, 0x0684, 0x015c);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_0161;
L_0161:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 3823:0164: a gauges routine (calls gfx_state_028f, crt_5754, text_0684, icons_00c7, icons_0210; calls through a pointer) */
int rw_gauges_0164(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x0173);
	push16(DGW(0xef28));
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0x17, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xe9fe);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	push16(rAX);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xe9fa));
	IC(12);
	CALLF_PTR(0xef14, 0x0192);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	les_bx(0x6);
	rAX = ESW(0x9a);
	{ (void)alu_sub(rAX, DGW(0xd548), 0, 2, 0x3f); }
	IC(5);
	if (cond(4))
		goto L_020b;
	push16(DGW(0xef22));
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x01ac);
	rCX = pop16();
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(sES);
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rAX = (uint16_t)(rd16(LIN(sES, (uint16_t)(rSI + 0x009a))));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	sES = pop16();
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	push16(sDS);
	push16(0x6476);
	push16(sDS);
	push16(0xe05e);
	IC(15);
	CALLF(0x0110, 0x5754, 0x01d3);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	push16(sDS);
	push16(0xe05e);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xe9fa));
	IC(8);
	CALLF(0x4699, 0x0684, 0x01ea);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(DGW(0xef22));
	les_bx(0x6);
	push16(ESW(0x9a));
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xe9fc));
	IC(9);
	CALLF(0x2081, 0x00c7, 0x0209);
	IC(1);
	goto L_0221;
L_020b:;
	push16(DGW(0xef22));
	push16(0xa);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xe9fc));
	IC(7);
	CALLF(0x2081, 0x0210, 0x0221);
L_0221:;
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_0226;
L_0226:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 3823:0229: a gauges routine (calls icons_00c7) */
int rw_gauges_0229(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0237);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x002a)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(3);
	if (cond(5))
		goto L_0246;
	rAX = DGW(0xef24);
	IC(2);
	goto L_0249;
L_0246:;
	rAX = DGW(0xef22);
	IC(1);
L_0249:;
	push16(rAX);
	push16(DGW(0xd566));
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xea00));
	IC(7);
	CALLF(0x2081, 0x00c7, 0x025e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 3823:0265: a gauges routine (calls 2b26:06e9, 2b26:06be, gfx_state_028f, crt_5754, text_0684, icons_00c7; calls through a pointer) */
int rw_gauges_0265(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x0274);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x2b26, 0x06e9, 0x027f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0298;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x2b26, 0x06be, 0x0291);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_029d;
L_0298:;
	rAX = DGW(0xef24);
	IC(2);
	goto L_02a0;
L_029d:;
	rAX = DGW(0xef22);
	IC(1);
L_02a0:;
	rSI = rAX;
	(void)alu_sub(DGW(0xea02), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_02ac;
	IC(1);
	goto L_032b;
L_02ac:;
	(void)alu_sub(BPW(0xa), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_02d4;
	push16(DGW(0xef28));
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0x17, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xea04);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	push16(rAX);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xea02));
	IC(12);
	CALLF_PTR(0xef14, 0x02d1);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	IC(1);
L_02d4:;
	push16(rSI);
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x02da);
	rCX = pop16();
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALLF(0x2b26, 0x06e9, 0x02e6);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(rAX);
	push16(sDS);
	push16(0x6479);
	push16(sDS);
	push16(0xe05e);
	IC(7);
	CALLF(0x0110, 0x5754, 0x02f7);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	push16(sDS);
	push16(0xe05e);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xea02));
	IC(8);
	CALLF(0x4699, 0x0684, 0x030e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(rSI);
	push16(DGW(0xd564));
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xea04));
	IC(8);
	CALLF(0x2081, 0x00c7, 0x0326);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_032b;
L_032b:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 3823:032e: a gauges routine (calls icons_00c7) */
int rw_gauges_032e(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x033c);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0028)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x38); }
	IC(3);
	if (cond(14))
		goto L_034c;
	push16(DGW(0xef22));
	IC(2);
	goto L_0350;
L_034c:;
	push16(DGW(0xef24));
	IC(1);
L_0350:;
	push16(DGW(0xd554));
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xe9f2));
	IC(6);
	CALLF(0x2081, 0x00c7, 0x0364);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 3823:036b: a gauges routine (calls gfx_state_028f, crt_5754, text_0684, icons_00c7; calls through a pointer) */
int rw_gauges_036b(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0379);
	(void)alu_sub(DGW(DG_CFG_STATUS_BAR), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0382;
	rBP = pop16();
	IC(2);
	return retf();
L_0382:;
	push16(DGW(0xef28));
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0x17, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xe9ee);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	push16(rAX);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xe9ec));
	IC(12);
	CALLF_PTR(0xef14, 0x03a1);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd556);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(8);
	if (cond(14))
		goto L_03bf;
	push16(DGW(0xef22));
	IC(2);
	goto L_03c3;
L_03bf:;
	push16(DGW(0xef24));
	IC(1);
L_03c3:;
	IC(1);
	CALLF(0x3fb1, 0x028f, 0x03c8);
	rCX = pop16();
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd556);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	push16(sDS);
	push16(0x647d);
	push16(sDS);
	push16(0xe05e);
	IC(12);
	CALLF(0x0110, 0x5754, 0x03e8);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	push16(sDS);
	push16(0xe05e);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xe9ec));
	IC(8);
	CALLF(0x4699, 0x0684, 0x03ff);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(DGW(0x6e2a));
	push16(DGW(0xd556));
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xe9ee));
	IC(8);
	CALLF(0x2081, 0x00c7, 0x041a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* ---- 3965 (misc3965): four functions called by main ---- */

/* 3965:000e: a misc3965 routine (calls key_check, 24b1:06aa, 24b1:0e84, play_0c62, aicom_0003, mouse_0533 and more; calls through a pointer) */
int rw_misc3965_000e(void)
{
	enter(0x8);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x001f);
	SET_BPW(-0x6, 0x0);
	SET_DGW(0xe1e2, 0x0);
	IC(3);
	goto L_02bf;
L_002d:;
	IC(1);
	CALLF(0x22f6, 0x0220, 0x0032);
	(void)alu_sub(DGW(DG_CFG_FAST_COMPUTERS), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_004a;
	IC(1);
	CALLF(0x24b1, 0x06aa, 0x003e);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_004a;
	SET_DGW(0x50f0, 0x1);
	IC(2);
	goto L_0050;
L_004a:;
	SET_DGW(0x50f0, 0x0);
	IC(1);
L_0050:;
	(void)alu_sub(DGW(0xe1e2), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_005f;
	IC(1);
	CALLF(0x24b1, 0x0e84, 0x005c);
	IC(1);
	goto L_02d9;
L_005f:;
	(void)alu_sub(DGW(0x50f6), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0069;
	IC(1);
	goto L_02d9;
L_0069:;
	rSI = BPW(0x6);
	SET_DGW(0x50d6, 0x1);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(4);
	goto L_0151;
L_0077:;
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rDX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe4f8))));
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe4f6))));
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0018)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(9);
	if (cond(4))
		goto L_00f9;
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(3);
	CALLF(0x29c5, 0x0c62, 0x009f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0022)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(4);
	if (cond(14))
		goto L_00b3;
	IC(1);
	CALLF(0x12c5, 0x0003, 0x00b1);
	IC(1);
	goto L_00df;
L_00b3:;
	IC(1);
	goto L_00b5;
L_00b5:;
	IC(1);
	CALLF(0x22f6, 0x0220, 0x00ba);
	{ (void)alu_sub(rAX, 0x80, 0, 2, 0x3f); }
	IC(2);
	if (cond(5)) {
		LOOP(0x00b5);
		goto L_00b5;
	}
	IC(1);
	goto L_00c1;
L_00c1:;
	push16(0);
	push16(0);
	push16(0);
	push16(0);
	IC(5);
	CALLF(0x45f7, 0x0533, 0x00ce);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x00c1);
		goto L_00c1;
	}
	IC(1);
	CALLF(0x29c5, 0x0000, 0x00da);
	IC(1);
	CALLF(0x29c5, 0x0fe1, 0x00df);
L_00df:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0018)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_00f9;
	push16(0);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(6);
	CALL_OWN(0x0373, 0x00f6);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_00f9:;
	(void)alu_sub(DGW(0xe1e2), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_0135;
	SET_BPW(-0x8, 0x0);
	IC(2);
	goto L_0122;
L_0107:;
	push16(0x1);
	rBX = BPW(-0x8);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe4f8)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe4f6)))));
	IC(8);
	CALL_OWN(0x0373, 0x011c);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x8); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(2);
L_0122:;
	(void)alu_sub(BPW(-0x8), rDI, 0, 2, 0x3f);
	IC(2);
	if (cond(14)) {
		LOOP(0x0107);
		goto L_0107;
	}
	IC(1);
	CALLF(0x24b1, 0x0e84, 0x012c);
	SET_DGW(0x50d6, 0x0);
	IC(2);
	goto L_02d9;
L_0135:;
	(void)alu_sub(DGW(0x50f6), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0145;
	SET_DGW(0x50d6, 0x0);
	IC(2);
	goto L_02d9;
L_0145:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	rAX = rSI;
	{ (void)alu_sub(rAX, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_0150;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(1);
L_0150:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(1);
L_0151:;
	{ (void)alu_sub(rDI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_015a;
	IC(1);
	LOOP(0x0077);
	goto L_0077;
L_015a:;
	SET_DGW(0x50d6, 0x0);
	SET_DGW(0x50ec, 0x0);
	SET_DGW(0x5184, 0x0);
	SET_DGW(DG_CUR_TANK, 0x0);
	push16(DGW(0xef28));
	rAX = DGW(0xef40);
	rAX = (uint16_t)alu_add(rAX, 0xfff8, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xef3e);
	rAX = (uint16_t)alu_add(rAX, 0xfffb, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0x518e));
	push16(0x5);
	IC(14);
	CALLF_PTR(0xef14, 0x018e);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	IC(2);
	CALLF(0x1b5a, 0x2a0e, 0x0196);
	SET_BPW(-0x6, 0x0);
	IC(2);
	goto L_01ad;
L_019d:;
	push16(0x1);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(6);
	CALL_OWN(0x0373, 0x01aa);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(1);
L_01ad:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	IC(7);
	CALLF(0x2b26, 0x1648, 0x01bc);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x019d);
		goto L_019d;
	}
	rSI = BPW(0x6);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(3);
	goto L_0210;
L_01ca:;
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rDX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe4f8))));
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe4f6))));
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0018)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(9);
	if (cond(4))
		goto L_0204;
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_DGW(0x5184, rDX);
	SET_DGW(DG_CUR_TANK, rAX);
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(0x16);
	SET_DGW(0xe344, rAX);
	IC(8);
	CALLF(0x29c5, 0x1102, 0x0204);
L_0204:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	rAX = rSI;
	{ (void)alu_sub(rAX, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_020f;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(1);
L_020f:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(1);
L_0210:;
	{ (void)alu_sub(rDI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x01ca);
		goto L_01ca;
	}
	IC(1);
	goto L_021d;
L_0218:;
	IC(1);
	CALLF(0x1b5a, 0x0b1f, 0x021d);
L_021d:;
	(void)alu_sub(DGW(0x1c78), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(15)) {
		LOOP(0x0218);
		goto L_0218;
	}
	SET_BPW(-0x6, 0x0);
	IC(2);
	goto L_028b;
L_022b:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0022)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_028b;
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_DGW(0x5184, rDX);
	SET_DGW(DG_CUR_TANK, rAX);
	les_bx_ds(DG_CUR_TANK);
	rBX = ESW(0x22);
	rBX = (uint16_t)alu_shift(23, rBX, 4, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x026e))));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x0270)))), 2, 0x8);
	IC(10);
	if (cond(4))
		goto L_0271;
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	les_bx_ds(DG_CUR_TANK);
	rBX = ESW(0x22);
	rBX = (uint16_t)alu_shift(23, rBX, 4, 2, 0x3f);
	IC(6);
	{ uint32_t a_ = LIN(sDS, (uint16_t)(rBX + 0x26e)); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x026e); }
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_0271:;
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	les_bx_ds(DG_CUR_TANK);
	rBX = ESW(0x22);
	rBX = (uint16_t)alu_shift(23, rBX, 4, 2, 0x3f);
	IC(6);
	{ uint32_t a_ = LIN(sDS, (uint16_t)(rBX + 0x26a)); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x0288); }
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_028b:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	IC(7);
	CALLF(0x2b26, 0x1648, 0x029a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x022b);
		goto L_022b;
	}
	IC(1);
	CALLF(0x234a, 0x017d, 0x02a6);
	push16(0x1);
	IC(2);
	CALLF(0x33d2, 0x1789, 0x02ad);
	rCX = pop16();
	{ uint32_t A = SSA(rBP + 0x6); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = BPW(0x6);
	{ (void)alu_sub(rAX, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x3f); }
	IC(5);
	if (cond(12))
		goto L_02bf;
	SET_BPW(0x6, 0x0);
	IC(1);
L_02bf:;
	IC(1);
	CALLF(0x24b1, 0x0ff5, 0x02c4);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_02cb;
	IC(1);
	LOOP(0x002d);
	goto L_002d;
L_02cb:;
	SET_DGW(0x5184, 0x0);
	SET_DGW(DG_CUR_TANK, 0x0);
	IC(3);
	goto L_02d9;
L_02d9:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 3965:02dd: a misc3965 routine (calls through a pointer) */
int rw_misc3965_02dd(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(8, 0x02f3);
	(void)alu_sub(DGW(0xef42), rSI, 0, 2, 0x3f);
	IC(2);
	if (cond(15))
		goto L_0325;
	{ (void)alu_sub(rSI, DGW(0xef3c), 0, 2, 0x3f); }
	IC(2);
	if (cond(15))
		goto L_0325;
	(void)alu_sub(DGW(0xef40), rDI, 0, 2, 0x3f);
	IC(2);
	if (cond(15))
		goto L_0325;
	{ (void)alu_sub(rDI, DGW(0xef38), 0, 2, 0x3f); }
	IC(2);
	if (cond(15))
		goto L_0325;
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF_PTR(0xeef8, 0x0311);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x69, 0, 2, 0x3f); }
	IC(3);
	if (cond(6))
		goto L_0325;
	push16(0xff);
	push16(rDI);
	push16(rSI);
	IC(4);
	CALLF_PTR(0xeef4, 0x0322);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(1);
L_0325:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 3965:0329: a misc3965 routine (calls sky_point; calls through a pointer) */
int rw_misc3965_0329(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(8, 0x033f);
	(void)alu_sub(DGW(0xef42), rSI, 0, 2, 0x3f);
	IC(2);
	if (cond(15))
		goto L_036f;
	{ (void)alu_sub(rSI, DGW(0xef3c), 0, 2, 0x3f); }
	IC(2);
	if (cond(15))
		goto L_036f;
	(void)alu_sub(DGW(0xef40), rDI, 0, 2, 0x3f);
	IC(2);
	if (cond(15))
		goto L_036f;
	{ (void)alu_sub(rDI, DGW(0xef38), 0, 2, 0x3f); }
	IC(2);
	if (cond(15))
		goto L_036f;
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF_PTR(0xeef8, 0x035d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0xff, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_036f;
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF(0x33d2, 0x1519, 0x036c);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_036f:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 3965:0373: a misc3965 routine (calls gfx_467b_0005, tshape_0636) */
int rw_misc3965_0373(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0381);
	(void)alu_sub(DGW(DG_CFG_SKY), 0x6, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_038a;
	rBP = pop16();
	IC(2);
	return retf();
L_038a:;
	(void)alu_sub(BPW(0xa), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_03a9;
	push16(0x3f);
	push16(0x3f);
	push16(0x3f);
	push16(0xff);
	IC(5);
	CALLF(0x467b, 0x0005, 0x039e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x3965);
	push16(0x2dd);
	IC(4);
	goto L_03af;
L_03a9:;
	push16(0x3965);
	push16(0x329);
	IC(2);
L_03af:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x3ae4, 0x0636, 0x03ba);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* ---- 3a22 (tank): drawing tanks: turret, shields ---- */

/* 3a22:0b04: a tank routine (calls player_135d, tank_0007) */
int rw_tank_0b04(void)
{
	enter(0x16);
	STACK_CHECK(3, 0x0b13);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	les_bx(-0x4);
	rAX = ESW(0xe);
	SET_BPW(-0x6, rAX);
	les_bx(-0x4);
	rAX = ESW(0x10);
	SET_BPW(-0x8, rAX);
	les_bx(-0x4);
	rAX = ESW(0x12);
	SET_BPW(-0xa, rAX);
	les_bx(-0x4);
	rAX = ESW(0x14);
	SET_BPW(-0xc, rAX);
	les_bx(-0x4);
	rAX = ESW(0x92);
	SET_BPW(-0x10, rAX);
	les_bx(-0x4);
	rAX = ESW(0x94);
	SET_BPW(-0x12, rAX);
	les_bx(-0x4);
	rAX = ESW(0x96);
	SET_BPW(-0x16, rAX);
	les_bx(-0x4);
	rAX = ESW(0xc);
	SET_BPW(-0xe, rAX);
	rAX = DGW(0x50e2);
	SET_BPW(-0x14, rAX);
	SET_DGW(0x50e2, 0x0);
	les_bx(-0x4);
	rAX = BPW(0xa);
	SET_ESW(0xe, rAX);
	les_bx(-0x4);
	rAX = BPW(0xc);
	SET_ESW(0x10, rAX);
	push16(BPW(0x10));
	push16(BPW(0xe));
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(42);
	CALLF(0x2b26, 0x135d, 0x0ba3);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	les_bx(-0x4);
	SET_ESW(0x96, 0x0);
	les_bx(-0x4);
	SET_ESW(0xc, 0x0);
	push16(0);
	push16(0x1);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(11);
	CALL_OWN(0x0007, 0x0bc7);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	les_bx(-0x4);
	rAX = BPW(-0x6);
	SET_ESW(0xe, rAX);
	les_bx(-0x4);
	rAX = BPW(-0x8);
	SET_ESW(0x10, rAX);
	les_bx(-0x4);
	rAX = BPW(-0xa);
	SET_ESW(0x12, rAX);
	les_bx(-0x4);
	rAX = BPW(-0xc);
	SET_ESW(0x14, rAX);
	les_bx(-0x4);
	rAX = BPW(-0x10);
	SET_ESW(0x92, rAX);
	les_bx(-0x4);
	rAX = BPW(-0x12);
	SET_ESW(0x94, rAX);
	les_bx(-0x4);
	rAX = BPW(-0x16);
	SET_ESW(0x96, rAX);
	les_bx(-0x4);
	rAX = BPW(-0xe);
	SET_ESW(0xc, rAX);
	rAX = BPW(-0x14);
	SET_DGW(0x50e2, rAX);
	leave();
	IC(29);
	return retf();
}

/* ---- 3b5c (team): source file team.cpp: teams ---- */

/* 3b5c:0008: a team routine (calls 1e1b:00da) */
int rw_team_0008(void)
{
	enter(0x16);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0019);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_002c;
L_001d:;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffea));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	wrs16(LIN(sSS, rBX), 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(6);
L_002c:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x001d);
		goto L_001d;
	}
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0077;
L_0036:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xd598)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(4);
	if (cond(12))
		goto L_0052;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xd598)); (void)alu_sub(rd16(A), 0xa, 0, 2, 0x3f); }
	IC(4);
	if (cond(13))
		goto L_0052;
	IC(1);
	goto L_0062;
L_0052:;
	push16(0);
	push16(0x1e);
	push16(sDS);
	push16(0x67d4);
	IC(5);
	CALLF(0x1e1b, 0x00da, 0x005f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_0062:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	rBX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd598))));
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffea));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sSS, rBX); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(8);
L_0077:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0036);
		goto L_0036;
	}
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(3);
	goto L_0097;
L_0083:;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffea));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sSS, rBX); (void)alu_sub(rds16(A), 0x0, 0, 2, 0x8); }
	IC(6);
	if (cond(4))
		goto L_0096;
	SET_BPW(-0x2, rSI);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(2);
L_0096:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0097:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0083);
		goto L_0083;
	}
	{ (void)alu_sub(rDI, 0x1, 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_00b6;
	push16(0);
	push16(0x29);
	push16(sDS);
	push16(0x67dd);
	IC(5);
	CALLF(0x1e1b, 0x00da, 0x00af);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(2);
	goto L_00cf;
L_00b6:;
	rBX = BPW(-0x2);
	rBX = (uint16_t)alu_imul(rBX, 0x16, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xe1ee)); (void)alu_sub(rd16(A), 0x3, 0, 2, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_00c5;
	IC(1);
	goto L_00ca;
L_00c5:;
	{ (void)alu_sub(rDI, 0x1, 0, 2, 0x3f); }
	IC(2);
	if (cond(14))
		goto L_00cf;
L_00ca:;
	rAX = 0x1;
	IC(2);
	goto L_00d3;
L_00cf:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_00d3;
L_00d3:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 3b5c:00d7: a team routine (calls bigint_02c4) */
int rw_team_00d7(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x00e5);
	les_bx(0x6);
	SET_ESW(0x4, 0x0);
	push16(0);
	push16(0);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(rAX);
	IC(9);
	CALLF(0x0c07, 0x02c4, 0x0101);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(0);
	push16(0);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0x12, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(rAX);
	IC(8);
	CALLF(0x0c07, 0x02c4, 0x0117);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	les_bx(0x6);
	rAX = DGW(DG_CFG_TEAM_MODE);
	SET_ESW(0x2, rAX);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); (void)alu_sub(rd16(A), 0x2, 0, 2, 0x8); }
	IC(7);
	if (cond(5))
		goto L_0138;
	push16(DGW(DG_CFG_INITIAL_CASH + 2));
	push16(DGW(DG_CFG_INITIAL_CASH));
	IC(3);
	goto L_013c;
L_0138:;
	push16(0);
	push16(0);
	IC(2);
L_013c:;
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0xe, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(rAX);
	IC(5);
	CALLF(0x0c07, 0x02c4, 0x014b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 3b5c:0152: a team routine (calls 00d7) */
int rw_team_0152(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x0161);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0181;
L_0165:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xd598)), rSI);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x16, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xe1ec, 0, 2, 0x3f);
	push16(sDS);
	push16(rAX);
	IC(10);
	CALL_OWN(0x00d7, 0x017d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_0181:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0165);
		goto L_0165;
	}
	IC(1);
	goto L_0189;
L_0189:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 3b5c:018c: a team routine (calls 1e1b:00da) */
int rw_team_018c(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x019b);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_01ab;
L_019f:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x16, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xe1ec)), 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(4);
L_01ab:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x019f);
		goto L_019f;
	}
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_01f3;
L_01b5:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xd598)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(4);
	if (cond(12))
		goto L_01d1;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xd598)); (void)alu_sub(rd16(A), 0xa, 0, 2, 0x3f); }
	IC(4);
	if (cond(13))
		goto L_01d1;
	IC(1);
	goto L_01e1;
L_01d1:;
	push16(0);
	push16(0x53);
	push16(sDS);
	push16(0x67e6);
	IC(5);
	CALLF(0x1e1b, 0x00da, 0x01de);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_01e1:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	rBX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd598))));
	rBX = (uint16_t)alu_imul(rBX, 0x16, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xe1ec)); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(6);
L_01f3:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x01b5);
		goto L_01b5;
	}
	SET_DGW(0x50e8, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(3);
	goto L_0216;
L_0203:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x16, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xe1ec)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_0211;
	IC(1);
	goto L_0215;
L_0211:;
	{ uint32_t A = DSA(0x50e8); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(1);
L_0215:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0216:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0203);
		goto L_0203;
	}
	IC(1);
	goto L_021e;
L_021e:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 3b5c:0221: a team routine (calls gfx_util_0180, 3ebb:01df, 3a22:0b04, crt_5754, text_0b87, text_0684; calls through a pointer) */
int rw_team_0221(void)
{
	enter(0x12);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0232);
	les_bx(0x6);
	rAX = ESW(0x2);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4a), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfffb, 0, 2, 0x0);
	SET_BPW(-0x4, rAX);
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
	IC(24);
	CALLF_PTR(0xef0c, 0x027d);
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
	CALLF_PTR(0xef0c, 0x02b3);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(3);
	goto L_0393;
L_02bb:;
	rAX = rSI;
	alu_mul1(1, DGW(0xee6c), 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xee66), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(DG_CFG_MAXPLAYERS);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	alu_mul1(1, DGW(0xee68), 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xee64), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xee6a), 0, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	alu_mul1(1, DGW(0xee6c), 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xee66), 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xee64));
	IC(17);
	CALLF(0x3ebb, 0x0180, 0x02ee);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rDI = 0x1;
	IC(3);
	goto L_0329;
L_02f6:;
	rAX = rSI;
	alu_mul1(1, DGW(0xee6c), 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xee66), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	alu_mul1(1, DGW(0xee6c), 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xee66), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	alu_mul1(1, DGW(0xee68), 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xee64), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x3f);
	push16(rAX);
	IC(16);
	CALLF(0x3ebb, 0x01df, 0x0325);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(2);
L_0329:;
	{ (void)alu_sub(rDI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x02f6);
		goto L_02f6;
	}
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x0);
	SET_BPW(-0x10, sDS);
	SET_BPW(-0x12, rAX);
	push16(0x1e);
	les_bx(-0x12);
	rAX = DGW(DG_CFG_MAXPLAYERS);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0030)); (void)alu_sub(rd16(A), rAX, 0, 2, 0x30); }
	IC(13);
	if (cond(13))
		goto L_0356;
	rAX = 0x1;
	IC(2);
	goto L_0359;
L_0356:;
	rAX = 0xffff;
	IC(1);
L_0359:;
	push16(rAX);
	rAX = rSI;
	alu_mul1(1, DGW(0xee6c), 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xee66), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x0);
	push16(rAX);
	les_bx(-0x12);
	rAX = ESW(0x30);
	alu_mul1(1, DGW(0xee68), 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xee64), 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xee6a);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	rDX = pop16();
	rDX = (uint16_t)alu_add(rDX, rAX, 0, 2, 0x3f);
	push16(rDX);
	push16(BPW(-0x10));
	push16(BPW(-0x12));
	IC(21);
	CALLF(0x3a22, 0x0b04, 0x038f);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_0393:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_039c;
	IC(1);
	LOOP(0x02bb);
	goto L_02bb;
L_039c:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_03f5;
L_03a0:;
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	push16(rAX);
	push16(sDS);
	push16(0x67ef);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff2));
	push16(rAX);
	IC(8);
	CALLF(0x0110, 0x5754, 0x03b2);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff2));
	push16(rAX);
	IC(5);
	CALLF(0x4699, 0x0b87, 0x03bf);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDX = DGW(0xee68);
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x0);
	rAX = rDX;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	SET_BPW(-0x2, rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff2));
	push16(rAX);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_add(rAX, 0x14, 0, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	alu_mul1(1, DGW(0xee68), 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xee64), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x2), 0, 2, 0x3f);
	push16(rAX);
	IC(20);
	CALLF(0x4699, 0x0684, 0x03f1);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_03f5:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x03a0);
		goto L_03a0;
	}
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 3b5c:03ff: a team routine (calls speaker_0007, 3a22:0b04, dlg_37bc; calls through a pointer) */
int rw_team_03ff(void)
{
	enter(0x6);
	push16(rSI);
	push16(rDI);
	rDI = BPW(0xa);
	STACK_CHECK(6, 0x0413);
	push16(0x28);
	push16(0xc8);
	IC(3);
	CALLF(0x4681, 0x0007, 0x041d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_sub(rAX, DGW(0xee64), 0, 2, 0x0);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rDI = rAX;
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = BPW(0xc);
	rDX = (uint16_t)alu_sub(rDX, DGW(0xee66), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rDX, 0, 2, 0x0);
	SET_BPW(0xc, rAX);
	rAX = BPW(0xc);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, DGW(0xee6c), 2))) { IC(14); BAIL_RW(0x0445); }
	rSI = rAX;
	rAX = rDI;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, DGW(0xee68), 2))) { IC(18); BAIL_RW(0x044e); }
	SET_BPW(-0x2, rAX);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x30);
	IC(22);
	if (cond(12))
		goto L_046d;
	(void)alu_sub(DGW(DG_CFG_MAXPLAYERS), rSI, 0, 2, 0x38);
	IC(2);
	if (cond(14))
		goto L_046d;
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x30);
	IC(2);
	if (cond(12))
		goto L_046d;
	rAX = DGW(DG_CFG_MAXPLAYERS);
	{ (void)alu_sub(rAX, BPW(-0x2), 0, 2, 0x38); }
	IC(3);
	if (cond(15))
		goto L_0470;
L_046d:;
	IC(1);
	goto L_0536;
L_0470:;
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x0);
	SET_BPW(-0x4, sDS);
	SET_BPW(-0x6, rAX);
	push16(DGW(0xef28));
	rAX = rSI;
	alu_mul1(1, DGW(0xee6c), 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xee66), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xb, 0, 2, 0x0);
	push16(rAX);
	les_bx(-0x6);
	rAX = ESW(0x30);
	alu_mul1(1, DGW(0xee68), 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xee64), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xee6a), 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	alu_mul1(1, DGW(0xee6c), 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xee66), 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	push16(rAX);
	les_bx(-0x6);
	rAX = ESW(0x30);
	alu_mul1(1, DGW(0xee68), 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xee64), 0, 2, 0x1);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	push16(rAX);
	IC(30);
	CALLF_PTR(0xef14, 0x04c7);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	les_bx(-0x6);
	rAX = BPW(-0x2);
	SET_ESW(0x30, rAX);
	push16(0x1e);
	les_bx(-0x6);
	rAX = DGW(DG_CFG_MAXPLAYERS);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0030)); (void)alu_sub(rd16(A), rAX, 0, 2, 0x30); }
	IC(12);
	if (cond(13))
		goto L_04ec;
	rAX = 0x1;
	IC(2);
	goto L_04ef;
L_04ec:;
	rAX = 0xffff;
	IC(1);
L_04ef:;
	push16(rAX);
	rAX = rSI;
	alu_mul1(1, DGW(0xee6c), 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xee66), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x0);
	push16(rAX);
	les_bx(-0x6);
	rAX = ESW(0x30);
	alu_mul1(1, DGW(0xee68), 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xee64), 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xee6a);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	rDX = pop16();
	rDX = (uint16_t)alu_add(rDX, rAX, 0, 2, 0x3f);
	push16(rDX);
	push16(BPW(-0x4));
	push16(BPW(-0x6));
	IC(21);
	CALLF(0x3a22, 0x0b04, 0x0525);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALLF(0x4029, 0x37bc, 0x0533);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_0536:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_053a;
L_053a:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 3b5c:0646: a team routine (calls crt_5754, dlg_00e2, dlg_2577, dlg_2862, dlg_2a9b, dialogs_298b and more) */
int rw_team_0646(void)
{
	enter(0x16);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0657);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0686;
L_065b:;
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	push16(rAX);
	push16(sDS);
	push16(0x67f2);
	push16(sDS);
	push16(0xe05e);
	IC(7);
	CALLF(0x0110, 0x5754, 0x066c);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	push16(sDS);
	push16(0xe05e);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x16, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xe1ec, 0, 2, 0x3f);
	push16(sDS);
	push16(rAX);
	IC(11);
	CALL_OWN(0x0cbc, 0x0682);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_0686:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x065b);
		goto L_065b;
	}
	push16(0);
	push16(0);
	push16(0);
	push16(0);
	IC(5);
	CALLF(0x4029, 0x00e2, 0x0699);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	SET_BPW(-0x8, rDX);
	SET_BPW(-0xa, rAX);
	rDX = BPW(-0x8);
	rAX = BPW(-0xa);
	SET_BPW(-0xc, rDX);
	SET_BPW(-0xe, rAX);
	les_bx(-0xe);
	SET_ESW(0xc, 0x1);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x235a));
	push16(DGW(0x2358));
	push16(0x5);
	push16(0);
	push16(BPW(-0x8));
	push16(BPW(-0xa));
	IC(18);
	CALLF(0x4029, 0x2577, 0x06d4);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x0);
	rDX = BPW(-0x8);
	rAX = BPW(-0xa);
	SET_BPW(-0x10, rDX);
	SET_BPW(-0x12, rAX);
	les_bx(-0x12);
	SET_ESW(0x16, 0x3b5c);
	SET_ESW(0x14, 0x221);
	SET_BPW(-0x2, 0xa);
	rDI = 0x1;
	(void)alu_sub(DGW(0xef3a), 0xdc, 0, 2, 0x30);
	IC(12);
	if (cond(13))
		goto L_070e;
	(void)alu_sub(DGW(DG_CFG_MAXPLAYERS), 0x6, 0, 2, 0x38);
	IC(2);
	if (cond(14))
		goto L_070e;
	rAX = 0x1;
	IC(2);
	goto L_0710;
L_070e:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_0710:;
	SET_BPW(-0x6, rAX);
	(void)alu_sub(BPW(-0x6), 0x0, 0, 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_071e;
	rAX = 0xe;
	IC(2);
	goto L_0721;
L_071e:;
	rAX = 0xf;
	IC(1);
L_0721:;
	SET_DGW(0xee6c, rAX);
	(void)alu_sub(BPW(-0x6), 0x0, 0, 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_072f;
	rAX = 0x16;
	IC(2);
	goto L_0732;
L_072f:;
	rAX = 0x18;
	IC(1);
L_0732:;
	SET_DGW(0xee6e, rAX);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(3);
	goto L_0770;
L_0739:;
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	alu_mul1(1, DGW(0xee6c), 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xee6e), 0, 2, 0x1e);
	SET_BPW(-0x4, rAX);
	push16(0x4029);
	push16(0x17d0);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x21);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd620)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd61e)))));
	push16(BPW(-0x4));
	push16(BPW(-0x2));
	push16(BPW(-0x8));
	push16(BPW(-0xa));
	IC(15);
	CALLF(0x4029, 0x2577, 0x076c);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_0770:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0739);
		goto L_0739;
	}
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_07a7;
L_077a:;
	push16(0x3b5c);
	push16(0x53e);
	rAX = (uint16_t)((uint16_t)(rSI + 0xfff6));
	push16(rAX);
	push16(0x4029);
	push16(0x17d0);
	{ (void)alu_sub(rSI, 0x9, 0, 2, 0x3f); }
	IC(8);
	if (cond(5))
		goto L_0794;
	rAX = 0x30;
	IC(2);
	goto L_0797;
L_0794:;
	rAX = (uint16_t)((uint16_t)(rSI + 0x0031));
	IC(1);
L_0797:;
	push16(rAX);
	push16(BPW(-0x8));
	push16(BPW(-0xa));
	IC(4);
	CALLF(0x4029, 0x2862, 0x07a3);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_07a7:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x077a);
		goto L_077a;
	}
	push16(0x4029);
	push16(0x5c8d);
	push16(0);
	push16(0x3b5c);
	push16(0x8);
	push16(DGW(0x231a));
	push16(DGW(0x2318));
	push16(0xffff);
	push16(0xffff);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_add(rAX, DGW(0xee6c), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x8));
	push16(BPW(-0xa));
	IC(17);
	CALLF(0x4029, 0x2a9b, 0x07df);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x3f);
	rDI = rAX;
	push16(0x4029);
	push16(0x5c8d);
	push16(rDI);
	push16(0x3b5c);
	push16(0x8);
	push16(0x20);
	push16(BPW(-0x8));
	push16(BPW(-0xa));
	IC(11);
	CALLF(0x4029, 0x2862, 0x07fe);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(0x4029);
	push16(0x5c8d);
	push16(rDI);
	push16(0x3b5c);
	push16(0x8);
	push16(0xd);
	push16(BPW(-0x8));
	push16(BPW(-0xa));
	IC(10);
	CALLF(0x4029, 0x2862, 0x081b);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x0);
	les_bx(-0xa);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0024)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4c);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x0);
	SET_DGW(0xee64, rAX);
	rSI = 0x2;
	IC(8);
	goto L_0868;
L_0834:;
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-0xa);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4c);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x0);
	{ (void)alu_sub(rAX, DGW(0xee64), 0, 2, 0x38); }
	IC(9);
	if (cond(14))
		goto L_0867;
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-0xa);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4c);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x0);
	SET_DGW(0xee64, rAX);
	IC(8);
L_0867:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0868:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x38); }
	IC(2);
	if (cond(14)) {
		LOOP(0x0834);
		goto L_0834;
	}
	les_bx(-0xa);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0024)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4a);
	SET_DGW(0xee66, rAX);
	SET_DGW(0xee6a, 0xf);
	SET_DGW(0xee68, 0x14);
	push16(0x3b5c);
	push16(0x3ff);
	rAX = DGW(DG_CFG_MAXPLAYERS);
	alu_mul1(1, DGW(0xee6c), 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xee66), 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(DG_CFG_MAXPLAYERS);
	alu_mul1(1, DGW(0xee68), 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xee64), 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xee66));
	push16(DGW(0xee64));
	push16(BPW(-0x8));
	push16(BPW(-0xa));
	IC(21);
	CALLF(0x4029, 0x298b, 0x08b9);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x0);
	(void)alu_sub(DGW(0xef3a), 0xdc, 0, 2, 0x3f);
	IC(3);
	if (cond(13))
		goto L_08cf;
	(void)alu_sub(DGW(DG_CFG_MAXPLAYERS), 0x9, 0, 2, 0x3f);
	IC(2);
	if (cond(14))
		goto L_08cf;
	push16(0x3);
	IC(2);
	goto L_08d1;
L_08cf:;
	push16(0xa);
	IC(1);
L_08d1:;
	push16(BPW(-0x8));
	push16(BPW(-0xa));
	IC(3);
	CALLF(0x4029, 0x36db, 0x08dc);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0);
	push16(BPW(-0x8));
	push16(BPW(-0xa));
	IC(5);
	CALLF(0x4029, 0x2c62, 0x08ec);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(rDI);
	push16(BPW(-0x8));
	push16(BPW(-0xa));
	IC(5);
	CALLF(0x4029, 0x2c62, 0x08fb);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rDX = BPW(-0x8);
	rAX = BPW(-0xa);
	SET_BPW(-0x14, rDX);
	SET_BPW(-0x16, rAX);
	push16(DGW(0xef3a));
	push16(DGW(0xef3e));
	push16(0);
	push16(0);
	push16(BPW(-0x14));
	push16(BPW(-0x16));
	IC(12);
	CALLF(0x4029, 0x019c, 0x0921);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	les_bx(-0xa);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	{ uint32_t A = DSA(0xee64); uint32_t r = alu_add(rd16(A), rAX, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	les_bx(-0xa);
	rAX = ESW(0x2);
	{ uint32_t A = DSA(0xee66); uint32_t r = alu_add(rd16(A), rAX, 0, 2, 0x3f); wr16(A, (uint16_t)(r)); }
	push16(0x1);
	push16(BPW(-0x8));
	push16(BPW(-0xa));
	IC(11);
	CALLF(0x4029, 0x045d, 0x0946);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(BPW(-0x8));
	push16(BPW(-0xa));
	IC(4);
	CALLF(0x4029, 0x024c, 0x0954);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(3);
	CALL_OWN(0x018c, 0x095b);
	IC(1);
	goto L_095d;
L_095d:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 3b5c:0cbc: a team routine (calls crt_581d, crt_164f, gfx_4025_000e, crt_5902) */
int rw_team_0cbc(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x4);
	STACK_CHECK(3, 0x0ccb);
	IC(1);
	goto L_0cd0;
L_0ccd:;
	{ uint32_t A = SSA(rBP + 0xa); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(1);
L_0cd0:;
	les_bx(0xa);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rBX = rAX;
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + 0xc2eb))));
	rAH = (uint8_t)(0x0);
	{ (void)alu_logic((uint32_t)(rAL) & (uint32_t)(0x1), 1, 0x8); }
	IC(8);
	if (cond(5)) {
		LOOP(0x0ccd);
		goto L_0ccd;
	}
	les_bx(0x6);
	rAX = ESW(0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(ESW(0x8)), 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_0d0f;
	les_bx(0x6);
	a_[3] = ESW(0x8);
	a_[2] = ESW(0x6);
	a_[1] = BPW(0xc);
	a_[0] = BPW(0xa);
	IC(6);
	LIB_CALL(4, L_STRCMP, CALLF(0x0110, 0x581d, 0x0d06), 0x0d06, lib_strcmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0d0f;
	leave();
	IC(2);
	return retf();
L_0d0f:;
	les_bx(0x6);
	push16(ESW(0x8));
	push16(ESW(0x6));
	IC(4);
	CALLF(0x0110, 0x164f, 0x0d1f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx(0xa);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd8(A), 0x0, 0, 1, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_0d44;
	push16(sDS);
	push16(0x680c);
	IC(3);
	CALLF(0x4025, 0x000e, 0x0d34);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	les_bx(0x6);
	SET_ESW(0x8, rDX);
	SET_ESW(0x6, rAX);
	IC(5);
	goto L_0daa;
L_0d44:;
	push16(BPW(0xc));
	push16(BPW(0xa));
	IC(3);
	CALLF(0x4025, 0x000e, 0x0d4f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	les_bx(0x6);
	SET_ESW(0x8, rDX);
	SET_ESW(0x6, rAX);
	les_bx(0x6);
	a_[1] = ESW(0x8);
	a_[0] = ESW(0x6);
	IC(8);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x0d6d), 0x0d6d, lib_strlen(FP(a_[1], a_[0])));
	les_bx(0x6);
	rDX = ESW(0x8);
	rAX = (uint16_t)alu_add(rAX, ESW(0x6), 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	IC(8);
	goto L_0d8e;
L_0d84:;
	les_bx(-0x4);
	wr8(LIN(sES, rBX), (uint8_t)(0x0));
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(3);
L_0d8e:;
	les_bx(0x6);
	rAX = ESW(0x6);
	{ (void)alu_sub(rAX, BPW(-0x4), 0, 2, 0x3f); }
	IC(4);
	if (cond(3))
		goto L_0daa;
	les_bx(-0x4);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rBX = rAX;
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xc2eb)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x1), 1, 0x3f); }
	IC(6);
	if (cond(5)) {
		LOOP(0x0d84);
		goto L_0d84;
	}
L_0daa:;
	leave();
	IC(2);
	return retf();
}

/* ---- 3ebb (gfx_util): low level helpers used by 18 parts ---- */

/* 3ebb:01df: a gfx_util routine (calls through a pointer) */
int rw_gfx_util_01df(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	push16(DGW(0xef26));
	push16(BPW(0xa));
	push16(rDI);
	push16(rSI);
	IC(11);
	CALLF_PTR(0xef10, 0x01f7);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xef30));
	push16(BPW(0xa));
	push16(rDI);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	push16(rAX);
	IC(7);
	CALLF_PTR(0xef10, 0x020a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_020f;
L_020f:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* ---- 4029 (dialogs): the dialog and menu system ("Bad arg to MenuSlider") ---- */

/* 4029:333b: a dialogs routine (calls crt_1c5a, text_0b87) */
int rw_dlg_333b(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rDI = BPW(0xc);
	push16(0x5a);
	IC(7);
	CALLF(0x0110, 0x1c5a, 0x334a);
	rCX = pop16();
	les_bx(0x6);
	rBX = ESW(0x8);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rSI = (uint16_t)alu_add(rSI, rBX, 0, 2, 0x0);
	wr16(LIN(sES, (uint16_t)(rSI + 0x0022)), rDX);
	wr16(LIN(sES, (uint16_t)(rSI + 0x0020)), rAX);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	wr16(LIN(sES, rBX), 0xa);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0xc, 0x0);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rDX = BPW(0x10);
	rAX = BPW(0xe);
	SET_ESW(0x6, rDX);
	SET_ESW(0x4, rAX);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rDX = BPW(0x16);
	rAX = BPW(0x14);
	SET_ESW(0xa, rDX);
	SET_ESW(0x8, rAX);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = BPW(0x12);
	SET_ESW(0xe, rAX);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = BPW(0xa);
	SET_ESW(0x48, rAX);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x4a, rDI);
	push16(sDS);
	push16(0x7009);
	IC(68);
	CALLF(0x4699, 0x0b87, 0x3429);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx(0x6);
	rDX = ESW(0x8);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x48), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x3, 0, 2, 0x0);
	les_bx(0x6);
	rDX = ESW(0x8);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x4c, rAX);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x1);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)((uint16_t)(rDI + 0x000c));
	SET_ESW(0x4e, rAX);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0008)); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	IC(30);
	goto L_3488;
L_3488:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 4029:4d75: a dialogs routine (calls kbd_low_0013, text_0684; calls through a pointer) */
int rw_dlg_4d75(void)
{
	enter(0x4);
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	rAX = BPW(0xa);
	SET_BPW(-0x4, rAX);
	rCX = 0x7;
	rBX = 0x4faf;
	IC(9);
L_4d8d:;
	rAX = (uint16_t)(rd16(LIN(sCS, rBX)));
	{ (void)alu_sub(rAX, BPW(-0x4), 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_4d9d;
	rBX = (uint16_t)alu_add(rBX, 0x2, 0, 2, 0x3f);
	IC(2);
	if (--rCX != 0) {
		LOOP(0x4d8d);
		goto L_4d8d;
	}
	IC(1);
	goto L_4f2c;
L_4d9d:;
	IC(1);
	{ uint16_t t = rd16(LIN(sCS, (uint16_t)(rBX + 0xe)));
	return jump_any(0x4029, t); }
L_4f2c:;
	push16(0);
	push16(BPW(0xa));
	IC(3);
	CALLF(0x476a, 0x0013, 0x4f36);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x3f);
	IC(4);
	if (cond(5))
		goto L_4f98;
	push16(DGW(0xef22));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0004));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0003));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	push16(rAX);
	IC(8);
	CALLF_PTR(0xef0c, 0x4f56);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xef22));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0006));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0003));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	push16(rAX);
	IC(9);
	CALLF_PTR(0xef0c, 0x4f6d);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xef22));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0005));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	push16(rAX);
	IC(7);
	CALLF_PTR(0xeef4, 0x4f80);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef22));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0005));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0003));
	push16(rAX);
	IC(7);
	CALLF_PTR(0xeef4, 0x4f93);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(2);
	goto L_4fa9;
L_4f98:;
	push16(BPW(-0x2));
	push16(sDS);
	push16(0x702d);
	push16(rDI);
	push16(rSI);
	IC(6);
	CALLF(0x4699, 0x0684, 0x4fa6);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	IC(1);
L_4fa9:;
	IC(1);
	goto L_4fab;
L_4fab:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}
