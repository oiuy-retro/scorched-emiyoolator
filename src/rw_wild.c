/*
 * Rewritten functions that the session added in stage 24 reaches (tests/ai4_wild.txt:
 * a match of computer players with random walls, sky and land, falling tanks,
 * a hostile environment and other rules no other session uses).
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

/* 1b5a:2487: a round routine (calls sky_point, crt_1421, cos, sin, crt_0fc8, ftol and more; floating point) */
int rw_round_2487(void)
{
	enter(0x30);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x2498);
	SET_DGW(0xce9a, 0x3);
	les_bx(0x6);
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_sub(rAX, ESW(0xe), 0, 2, 0x0);
	rSI = rAX;
	les_bx(0x6);
	rAX = ESW(0x10);
	rAX = (uint16_t)alu_sub(rAX, BPW(0xc), 0, 2, 0x3f);
	rDI = rAX;
	push16(BPW(0xc));
	push16(BPW(0xa));
	IC(12);
	CALLF(0x33d2, 0x1519, 0x24c1);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x2a, rSI);
	x87_fild_m16(SSA(rBP - 0x2a));
	x87_reg(1, 0xee);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x2a));
	rAX = BPW(-0x2a);
	exec_sahf();
	IC(10);
	if (cond(6))
		goto L_24e2;
	rAX = 0xffff;
	IC(2);
	goto L_2502;
L_24e2:;
	SET_BPW(-0x2a, rSI);
	x87_fild_m16(SSA(rBP - 0x2a));
	x87_reg(1, 0xee);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x2a));
	rAX = BPW(-0x2a);
	exec_sahf();
	IC(9);
	if (cond(3))
		goto L_2500;
	rAX = 0x1;
	IC(2);
	goto L_2502;
L_2500:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_2502:;
	push16(rAX);
	x87_fld_m64(DSA(0xe4dc));
	x87_reg(1, 0xee);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x2a));
	rAX = BPW(-0x2a);
	exec_sahf();
	IC(9);
	if (cond(6))
		goto L_251f;
	rAX = 0xffff;
	IC(2);
	goto L_253d;
L_251f:;
	x87_fld_m64(DSA(0xe4dc));
	x87_reg(1, 0xee);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x2a));
	rAX = BPW(-0x2a);
	exec_sahf();
	IC(8);
	if (cond(3))
		goto L_253b;
	rAX = 0x1;
	IC(2);
	goto L_253d;
L_253b:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_253d:;
	rDX = pop16();
	{ (void)alu_sub(rDX, rAX, 0, 2, 0x8); }
	IC(3);
	if (cond(4))
		goto L_2545;
	IC(1);
	goto L_25c9;
L_2545:;
	SET_BPW(-0x2a, rDI);
	x87_fild_m16(SSA(rBP - 0x2a));
	x87_reg(1, 0xee);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x2a));
	rAX = BPW(-0x2a);
	exec_sahf();
	IC(9);
	if (cond(6))
		goto L_2563;
	rAX = 0xffff;
	IC(2);
	goto L_2583;
L_2563:;
	SET_BPW(-0x2a, rDI);
	x87_fild_m16(SSA(rBP - 0x2a));
	x87_reg(1, 0xee);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x2a));
	rAX = BPW(-0x2a);
	exec_sahf();
	IC(9);
	if (cond(3))
		goto L_2581;
	rAX = 0x1;
	IC(2);
	goto L_2583;
L_2581:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_2583:;
	push16(rAX);
	x87_fld_m64(DSA(0xe4e4));
	x87_reg(1, 0xee);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x2a));
	rAX = BPW(-0x2a);
	exec_sahf();
	IC(9);
	if (cond(6))
		goto L_25a0;
	rAX = 0xffff;
	IC(2);
	goto L_25be;
L_25a0:;
	x87_fld_m64(DSA(0xe4e4));
	x87_reg(1, 0xee);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x2a));
	rAX = BPW(-0x2a);
	exec_sahf();
	IC(8);
	if (cond(3))
		goto L_25bc;
	rAX = 0x1;
	IC(2);
	goto L_25be;
L_25bc:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_25be:;
	rDX = pop16();
	{ (void)alu_sub(rDX, rAX, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_25c9;
	rAX = 0x1;
	IC(2);
	goto L_273a;
L_25c9:;
	SET_DGW(0x1c7a, 0x1);
	SET_BPW(-0x2a, rSI);
	x87_fild_m16(SSA(rBP - 0x2a));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x3c), 1);
	SET_BPW(-0x2a, rDI);
	x87_fild_m16(SSA(rBP - 0x2a));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x44), 1);
	IC(12);
	CALLF(0x0110, 0x1421, 0x25f4);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x8), 1);
	x87_fld_m64(DSA(0xe4dc));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x3c), 1);
	x87_fld_m64(DSA(0xe4e4));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x44), 1);
	IC(10);
	CALLF(0x0110, 0x1421, 0x261a);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x10), 1);
	x87_fld_m64(SSA(rBP - 0x10));
	x87_op_m64(X87_SUB, SSA(rBP - 0x8));
	x87_op_m32(X87_MUL, DSA(0x1d5c));
	x87_fst_m64(SSA(rBP - 0x8), 1);
	x87_fld_m64(SSA(rBP - 0x8));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x3c), 1);
	IC(11);
	CALLF(0x0110, 0x13d1, 0x2644);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x18), 1);
	x87_fld_m64(SSA(rBP - 0x8));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x3c), 1);
	IC(7);
	CALLF(0x0110, 0x1204, 0x265d);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x20), 1);
	x87_fld_m64(DSA(0xe4dc));
	x87_reg(1, 0xe0);
	x87_fst_m64(DSA(0xe4dc), 1);
	x87_fld_m64(DSA(0xe4e4));
	x87_reg(1, 0xe0);
	x87_fst_m64(DSA(0xe4e4), 1);
	x87_fld_m64(SSA(rBP - 0x18));
	x87_op_m64(X87_MUL, DSA(0xe4dc));
	x87_fld_m64(SSA(rBP - 0x20));
	x87_op_m64(X87_MUL, DSA(0xe4e4));
	x87_reg(6, 0xc1);
	x87_fst_m64(SSA(rBP - 0x28), 1);
	x87_fld_m64(SSA(rBP - 0x18));
	x87_op_m64(X87_MUL, DSA(0xe4e4));
	x87_fld_m64(SSA(rBP - 0x20));
	x87_op_m64(X87_MUL, DSA(0xe4dc));
	x87_reg(6, 0xe9);
	x87_fst_m64(DSA(0xe4e4), 1);
	x87_fld_m64(SSA(rBP - 0x28));
	x87_fst_m64(DSA(0xe4dc), 1);
	x87_fld_m64(DSA(0xe4dc));
	x87_op_m64(X87_MUL, DSA(0xe4dc));
	x87_fld_m64(DSA(0xe4e4));
	x87_op_m64(X87_MUL, DSA(0xe4e4));
	x87_reg(6, 0xc1);
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x3c), 1);
	IC(31);
	CALLF(0x0110, 0x0fc8, 0x26df);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	x87_op_m32(X87_DIV, DSA(0x1cc8));
	x87_fst_m64(SSA(rBP - 0x18), 1);
	x87_fld_m64(SSA(rBP - 0x18));
	IC(5);
	GAME_STACK_PUSHED(0x26f4); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	SET_BPW(-0x2c, rAX);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_BPW(-0x2e, rDX);
	SET_BPW(-0x30, rAX);
	push16(0);
	push16(BPW(-0x2c));
	push16(BPW(-0x2e));
	push16(BPW(-0x30));
	IC(10);
	CALLF(0x3a22, 0x04b2, 0x2713);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	x87_fld_m64(DSA(0x1d60));
	x87_op_m64(X87_MUL, DSA(0xe4dc));
	x87_fst_m64(DSA(0xe4dc), 1);
	x87_fld_m64(DSA(0x1d60));
	x87_op_m64(X87_MUL, DSA(0xe4e4));
	x87_fst_m64(DSA(0xe4e4), 1);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(10);
	goto L_273a;
L_273a:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* ---- 234a (land): the playing field: the ground (rolling hills, columns), sky colours, the frame, the wind indicator ---- */

/* 234a:07c4: a land routine (calls random) */
int rw_land_07c4(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x07d2);
	a_[0] = 0x2;
	IC(2);
	GAME_STACK(1, 0x07d9); rAX = game_random(a_[0]);
	rCX = a_[0];
	SET_DGW(DG_CFG_FLATLAND, rAX);
	a_[0] = 0x64;
	IC(4);
	GAME_STACK(1, 0x07e4); rAX = game_random(a_[0]);
	rCX = a_[0];
	SET_DGW(DG_CFG_LAND1, rAX);
	a_[0] = 0x64;
	IC(4);
	GAME_STACK(1, 0x07ef); rAX = game_random(a_[0]);
	rCX = a_[0];
	SET_DGW(DG_CFG_LAND2, rAX);
	rBP = pop16();
	IC(4);
	return retf();
}

/* ---- 24b1 (main): start-up and the main loop: title, "<<Press any key>>", the copyright ---- */

/* 24b1:06aa: a main routine (calls player_1648) */
int rw_main_06aa(void)
{
	enter(0x6);
	STACK_CHECK(3, 0x06b9);
	SET_BPW(-0x2, 0x0);
	IC(2);
	goto L_06cf;
L_06c0:;
	les_bx(-0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0022)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_06cf;
	rAX = 0x1;
	leave();
	IC(3);
	return retf();
L_06cf:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffe));
	push16(rAX);
	IC(7);
	CALLF(0x2b26, 0x1648, 0x06de);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(5)) {
		LOOP(0x06c0);
		goto L_06c0;
	}
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	leave();
	IC(3);
	return retf();
}

/* ---- 3005 (dlg3005): a dialog with drawing ---- */

/* 3005:01f0: a dlg3005 routine (calls through a pointer) */
int rw_dlg3005_01f0(void)
{
	enter(0x2);
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(7, 0x0207);
	{ (void)alu_sub(rDI, DGW(0xef40), 0, 2, 0x3f); }
	IC(2);
	if (cond(12))
		goto L_021f;
	{ (void)alu_sub(rDI, DGW(0xef38), 0, 2, 0x3f); }
	IC(2);
	if (cond(15))
		goto L_021f;
	{ (void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x3f); }
	IC(2);
	if (cond(12))
		goto L_021f;
	{ (void)alu_sub(rSI, DGW(0xef3c), 0, 2, 0x3f); }
	IC(2);
	if (cond(14))
		goto L_0221;
L_021f:;
	IC(1);
	goto L_0248;
L_0221:;
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF_PTR(0xeef8, 0x0227);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	(void)alu_sub(BPW(-0x2), 0x69, 0, 2, 0x3f);
	IC(4);
	if (cond(12))
		goto L_0246;
	(void)alu_sub(BPW(-0x2), 0xff, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0246;
	push16(BPW(0xa));
	push16(rDI);
	push16(rSI);
	IC(4);
	CALLF_PTR(0xeef4, 0x0243);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(1);
L_0246:;
	IC(1);
	goto L_0248;
L_0248:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 3005:024c: a dlg3005 routine (calls sky_point; calls through a pointer) */
int rw_dlg3005_024c(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(8, 0x0262);
	{ (void)alu_sub(rDI, DGW(0xef40), 0, 2, 0x3f); }
	IC(2);
	if (cond(12))
		goto L_027a;
	{ (void)alu_sub(rDI, DGW(0xef38), 0, 2, 0x3f); }
	IC(2);
	if (cond(15))
		goto L_027a;
	{ (void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x3f); }
	IC(2);
	if (cond(12))
		goto L_027a;
	{ (void)alu_sub(rSI, DGW(0xef3c), 0, 2, 0x3f); }
	IC(2);
	if (cond(14))
		goto L_027c;
L_027a:;
	IC(1);
	goto L_0296;
L_027c:;
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF_PTR(0xeef8, 0x0282);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(0xa), 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_0294;
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF(0x33d2, 0x1519, 0x0291);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_0294:;
	IC(1);
	goto L_0296;
L_0296:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 3005:029a: a dlg3005 routine (calls mouse_0117, mouse_01c5, gfx_467b_0005, ftol, player_12e0, speaker_0007 and more; floating point; calls through a pointer) */
int rw_dlg3005_029a(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x10);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x02ab);
	IC(1);
	CALLF(0x45f7, 0x0117, 0x02b0);
	SET_BPW(-0xe, rAX);
	(void)alu_sub(BPW(-0xe), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_02be;
	IC(1);
	CALLF(0x45f7, 0x01c5, 0x02be);
L_02be:;
	push16(0x3f);
	push16(0x3f);
	push16(0x3f);
	push16(0xff);
	IC(5);
	CALLF(0x467b, 0x0005, 0x02cc);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x3c);
	push16(0x3c);
	push16(0x3c);
	push16(0xc8);
	IC(6);
	CALLF(0x467b, 0x0005, 0x02dd);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	x87_fld_m64(DSA(0x60f0));
	x87_fst_m64(SSA(rBP - 0xc), 1);
	les_bx(0x6);
	rAX = ESW(0x20);
	SET_BPW(-0x10, rAX);
	x87_fild_m16(SSA(rBP - 0x10));
	x87_op_m64(X87_MUL, SSA(rBP - 0xc));
	IC(10);
	GAME_STACK_PUSHED(0x0302); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x1e);
	SET_BPW(-0x10, rAX);
	x87_fild_m16(SSA(rBP - 0x10));
	x87_op_m64(X87_MUL, SSA(rBP - 0xc));
	IC(7);
	GAME_STACK_PUSHED(0x031a); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x1c);
	SET_BPW(-0x10, rAX);
	x87_fild_m16(SSA(rBP - 0x10));
	x87_op_m64(X87_MUL, SSA(rBP - 0xc));
	IC(7);
	GAME_STACK_PUSHED(0x0332); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	push16(0xc9);
	IC(3);
	CALLF(0x467b, 0x0005, 0x033b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	les_bx(0x6);
	push16(ESW(0x20));
	les_bx(0x6);
	push16(ESW(0x1e));
	les_bx(0x6);
	push16(ESW(0x1c));
	push16(0xca);
	IC(9);
	CALLF(0x467b, 0x0005, 0x035b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x28);
	push16(0x28);
	push16(0x28);
	push16(0xcb);
	IC(6);
	CALLF(0x467b, 0x0005, 0x036c);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(2);
	goto L_0390;
L_0371:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0094)); (void)alu_sub(rd16(A), 0x1, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_0380;
	push16(0x1);
	IC(2);
	goto L_0382;
L_0380:;
	push16(0xffff);
	IC(1);
L_0382:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x2b26, 0x12e0, 0x038d);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_0390:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0092)); (void)alu_sub(rd16(A), 0x5a, 0, 2, 0x8); }
	IC(3);
	if (cond(5)) {
		LOOP(0x0371);
		goto L_0371;
	}
	(void)alu_sub(DGW(DG_WIND), 0x0, 0, 2, 0x30);
	IC(2);
	if (cond(13))
		goto L_03a7;
	rAX = 0xffff;
	IC(2);
	goto L_03aa;
L_03a7:;
	rAX = 0x1;
	IC(1);
L_03aa:;
	SET_BPW(-0x2, rAX);
	rSI = 0x1;
	IC(3);
	goto L_03e3;
L_03b2:;
	rDI = BPW(-0x2);
	IC(2);
	goto L_03d8;
L_03b7:;
	push16(0xff);
	les_bx(0x6);
	rAX = ESW(0x14);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x12);
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x3f);
	push16(rAX);
	IC(10);
	CALLF_PTR(0xeef4, 0x03d2);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rDI = (uint16_t)alu_add(rDI, BPW(-0x2), 0, 2, 0x0);
	IC(2);
L_03d8:;
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_imul(rAX, 0x3, 2, 0x0);
	{ (void)alu_sub(rAX, rDI, 0, 2, 0x8); }
	IC(4);
	if (cond(5)) {
		LOOP(0x03b7);
		goto L_03b7;
	}
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_03e3:;
	{ (void)alu_sub(rSI, 0x3, 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x03b2);
		goto L_03b2;
	}
	les_bx(0x6);
	SET_ESW(0x18, 0x0);
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x8);
	IC(4);
	if (cond(4))
		goto L_0420;
	rSI = 0xa;
	IC(2);
	goto L_041b;
L_03fd:;
	push16(0);
	push16(0x14);
	IC(3);
	CALLF(0x4681, 0x0007, 0x0406);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rSI + 0xfff6));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rDX = 0x19;
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x3f);
	push16(rDX);
	IC(7);
	CALLF(0x0110, 0x9af6, 0x0419);
	rCX = pop16();
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_041b:;
	{ (void)alu_sub(rSI, 0x14, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x03fd);
		goto L_03fd;
	}
L_0420:;
	les_bx(0x6);
	rAX = ESW(0xe);
	SET_BPW(-0x4, rAX);
	les_bx(0x6);
	rSI = ESW(0x10);
	IC(6);
	goto L_052c;
L_0434:;
	a_[0] = 0x3;
	IC(2);
	GAME_STACK(1, 0x043b); rAX = game_random(a_[0]);
	rCX = a_[0];
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rDI = rAX;
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_add(rds16(A), rDI, 0, 2, 0x3f); wrs16(A, (uint16_t)(r)); }
	push16(0x3005);
	push16(0x1f0);
	push16(0);
	push16(0xc8);
	push16(rSI);
	push16(BPW(-0x4));
	IC(13);
	CALL_OWN(0x067b, 0x0456);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(0);
	push16(0x14);
	IC(4);
	CALLF(0x4681, 0x0007, 0x0462);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	push16(0x3005);
	push16(0x24c);
	push16(0xffff);
	push16(rDI);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	push16(rAX);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x3f);
	push16(rAX);
	IC(13);
	CALL_OWN(0x06d4, 0x047d);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(0x3005);
	push16(0x1f0);
	push16(0x1);
	push16(0xc8);
	push16(rSI);
	push16(BPW(-0x4));
	IC(10);
	CALL_OWN(0x067b, 0x0494);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(0);
	push16(0x14);
	IC(4);
	CALLF(0x4681, 0x0007, 0x04a0);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(0x3005);
	push16(0x24c);
	push16(0);
	push16(0);
	push16(rSI);
	push16(BPW(-0x4));
	IC(10);
	CALL_OWN(0x06d4, 0x04b6);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(0x3005);
	push16(0x1f0);
	push16(0);
	push16(0xc8);
	push16(rSI);
	push16(BPW(-0x4));
	IC(10);
	CALL_OWN(0x067b, 0x04cd);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(0);
	push16(0x14);
	IC(4);
	CALLF(0x4681, 0x0007, 0x04d9);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(0x3005);
	push16(0x24c);
	push16(0);
	push16(0);
	push16(rSI);
	push16(BPW(-0x4));
	IC(10);
	CALL_OWN(0x06d4, 0x04ef);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(0x3005);
	push16(0x1f0);
	push16(0x1);
	push16(0xc8);
	push16(rSI);
	push16(BPW(-0x4));
	IC(10);
	CALL_OWN(0x067b, 0x0506);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(0);
	push16(0x14);
	IC(4);
	CALLF(0x4681, 0x0007, 0x0512);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(0x3005);
	push16(0x24c);
	push16(0);
	push16(0);
	push16(rSI);
	push16(BPW(-0x4));
	IC(10);
	CALL_OWN(0x06d4, 0x0528);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rSI = (uint16_t)alu_dec(rSI, 2, 0x0);
	IC(2);
L_052c:;
	rAX = DGW(0xef40);
	rAX = (uint16_t)alu_add(rAX, 0xfff9, 0, 2, 0x0);
	{ (void)alu_sub(rAX, rSI, 0, 2, 0x3f); }
	IC(4);
	if (cond(15))
		goto L_0539;
	IC(1);
	LOOP(0x0434);
	goto L_0434;
L_0539:;
	rSI = 0x1;
	IC(2);
	goto L_056d;
L_053e:;
	rDI = BPW(-0x2);
	IC(2);
	goto L_0562;
L_0543:;
	les_bx(0x6);
	rAX = ESW(0x14);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x12);
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x3f);
	push16(rAX);
	IC(9);
	CALLF(0x33d2, 0x1519, 0x055c);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDI = (uint16_t)alu_add(rDI, BPW(-0x2), 0, 2, 0x0);
	IC(2);
L_0562:;
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	{ (void)alu_sub(rAX, rDI, 0, 2, 0x8); }
	IC(4);
	if (cond(5)) {
		LOOP(0x0543);
		goto L_0543;
	}
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_056d:;
	{ (void)alu_sub(rSI, 0x3, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x053e);
		goto L_053e;
	}
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x3a22, 0x015d, 0x057d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_DIE_COMMENTS), 0x1, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_058a;
	IC(1);
	goto L_0645;
L_058a:;
	push16(rSI);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xe9d6), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xe9d6), 0, 2, 0x3f);
	push16(rAX);
	IC(19);
	CALL_OWN(0x0742, 0x05b3);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	push16(DGW(0xef28));
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xb, 0, 2, 0x0);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	rAX = (uint16_t)alu_imul(rAX, 0xb, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xe9da), 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	push16(rAX);
	push16(DGW(0x518e));
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0xb, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xe9da), 0, 2, 0x3f);
	push16(rAX);
	IC(16);
	CALLF_PTR(0xef14, 0x05df);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_STATUS_BAR), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0645;
	push16(rSI);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0x16, 0, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xe9ea), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xd, 0, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xe9ea), 0, 2, 0x3f);
	push16(rAX);
	IC(19);
	CALL_OWN(0x0742, 0x0614);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	push16(rSI);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0x16, 0, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xe9ee), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xd, 0, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xe9ee), 0, 2, 0x3f);
	push16(rAX);
	IC(20);
	CALL_OWN(0x0742, 0x0642);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	IC(1);
L_0645:;
	push16(0x1);
	push16(DGW(0x120e));
	les_bx(0x6);
	push16(ESW(0x10));
	les_bx(0x6);
	push16(ESW(0xe));
	IC(7);
	CALLF(0x3e2e, 0x015a, 0x065e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x1);
	{ uint32_t A = DSA(0xe340); uint32_t r = alu_dec(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	IC(3);
	CALLF(0x1b5a, 0x23f8, 0x066a);
	(void)alu_sub(BPW(-0xe), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0675;
	IC(1);
	CALLF(0x45f7, 0x0147, 0x0675);
L_0675:;
	IC(1);
	goto L_0677;
L_0677:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 3005:067b: a dlg3005 routine (calls through a pointer, its argument at bp+0e) */
int rw_dlg3005_067b(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	STACK_CHECK(6, 0x068b);
	{ uint32_t A = SSA(rBP + 0xa); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rSI = 0xfffe;
	IC(3);
	goto L_06cb;
L_0693:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(2);
	goto L_06c5;
L_0697:;
	rBX = rDI;
	rBX = (uint16_t)alu_shift(23, rBX, 3, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + rSI + 0x60c3)); (void)alu_sub(rd8(A), 0x0, 0, 1, 0x8); }
	IC(4);
	if (cond(4))
		goto L_06c4;
	rBX = rDI;
	rBX = (uint16_t)alu_shift(23, rBX, 3, 2, 0x0);
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + rSI + 0x60c3))));
	rAH = (uint8_t)(0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(0xa), 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(0x8);
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x3f);
	push16(rAX);
	IC(13);
	{ uint32_t a_ = SSA(rBP + 0xe); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x06c1); }
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_06c4:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(1);
L_06c5:;
	{ (void)alu_sub(rDI, 0x5, 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0697);
		goto L_0697;
	}
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_06cb:;
	{ (void)alu_sub(rSI, 0x4, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0693);
		goto L_0693;
	}
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 3005:06d4: a dlg3005 routine (calls through a pointer, its argument at bp+0e) */
int rw_dlg3005_06d4(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	STACK_CHECK(6, 0x06e4);
	rSI = 0xfffe;
	IC(2);
	goto L_0739;
L_06e9:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(2);
	goto L_0733;
L_06ed:;
	rBX = rDI;
	rBX = (uint16_t)alu_shift(23, rBX, 3, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + rSI + 0x60c3)); (void)alu_sub(rd8(A), 0x0, 0, 1, 0x8); }
	IC(4);
	if (cond(4))
		goto L_0732;
	rBX = (uint16_t)((uint16_t)(rDI + 0x0001));
	rBX = (uint16_t)alu_sub(rBX, BPW(0xc), 0, 2, 0x0);
	rBX = (uint16_t)alu_shift(23, rBX, 3, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0003));
	rAX = (uint16_t)alu_sub(rAX, BPW(0xa), 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x60b8)); (void)alu_sub(rd8(A), 0x0, 0, 1, 0x8); }
	IC(8);
	if (cond(5))
		goto L_0732;
	rBX = rDI;
	rBX = (uint16_t)alu_shift(23, rBX, 3, 2, 0x0);
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + rSI + 0x60c3))));
	rAH = (uint8_t)(0x0);
	rAX = (uint16_t)alu_add(rAX, 0xc7, 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(0x8);
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x3f);
	push16(rAX);
	IC(13);
	{ uint32_t a_ = SSA(rBP + 0xe); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x072f); }
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_0732:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(1);
L_0733:;
	{ (void)alu_sub(rDI, 0x5, 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x06ed);
		goto L_06ed;
	}
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0739:;
	{ (void)alu_sub(rSI, 0x4, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x06e9);
		goto L_06e9;
	}
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}
