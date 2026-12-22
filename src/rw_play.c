/*
 * Rewritten functions of the players and their turns: players (2b26, player.cpp), a turn and the status
 * line (29c5, play.cpp), shields (32a1), small tank helpers (1386), what tanks say
 * (12c5, 1254 comments.cpp): every function of these parts that the recordings
 * reach. See rewrite_impl.h for how they still work on the simulated machine.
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

/* 2b26:0005: a players routine (player.cpp) (calls crt_1c5a, bigint_0000, crt_1e97) */
int rw_player_0005(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0013);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x8)), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_002e;
	push16(0xca);
	IC(2);
	CALLF(0x0110, 0x1c5a, 0x0023);
	rCX = pop16();
	SET_BPW(0x8, rDX);
	SET_BPW(0x6, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rDX), 2, 0x8);
	IC(5);
	if (cond(4))
		goto L_008f;
L_002e:;
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0xba, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(rAX);
	IC(5);
	CALLF(0x0c07, 0x0000, 0x003d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0xbe, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x0000, 0x004f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0xc2, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x0000, 0x0061);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx(0x6);
	SET_ESW(0xb8, 0x0);
	SET_ESW(0xb6, 0x0);
	rAX = DGW(0x1bb6);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	push16(rAX);
	IC(9);
	CALLF(0x0110, 0x1e97, 0x0081);
	rCX = pop16();
	les_bx(0x6);
	SET_ESW(0xb4, rDX);
	SET_ESW(0xb2, rAX);
	IC(4);
L_008f:;
	{ uint32_t A = LIN(sSS, 0x0010); uint32_t r = alu_add(rds16(A), 0x1, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = LIN(sSS, 0x0012); uint32_t r = alu_add(rds16(A), 0x0, cpu.cf, 2, 0x3f); wrs16(A, (uint16_t)(r)); }
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	rBP = pop16();
	IC(6);
	return retf();
}

/* 2b26:00a3: a players routine (player.cpp) (calls crt_164f, bigint_00e3, crt_1639) */
int rw_player_00a3(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	rSI = BPW(0xa);
	STACK_CHECK(6, 0x00b5);
	{ uint32_t A = LIN(sSS, 0x0010); uint32_t r = alu_sub(rds16(A), 0x1, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = LIN(sSS, 0x0012); uint32_t r = alu_sub(rds16(A), 0x0, cpu.cf, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x8)), 2, 0x3f);
	IC(5);
	if (cond(4))
		goto L_0143;
	les_bx(0x6);
	push16(ESW(0xb8));
	push16(ESW(0xb6));
	IC(4);
	CALLF(0x0110, 0x164f, 0x00db);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	les_bx(0x6);
	push16(ESW(0xb4));
	push16(ESW(0xb2));
	IC(5);
	CALLF(0x0110, 0x164f, 0x00f0);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	push16(0x2);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0xc2, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x00e3, 0x0104);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(0x2);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0xbe, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x00e3, 0x0118);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(0x2);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0xba, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x00e3, 0x012c);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	{ (void)alu_logic((uint32_t)(rSI) & (uint32_t)(0x1), 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_0143;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x0110, 0x1639, 0x0140);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_0143:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 2b26:0146: a players routine (player.cpp) (calls crt_5902, crt_164f, crt_1e97, crt_584d, crt_4d07) */
int rw_player_0146(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x2);
	STACK_CHECK(3, 0x0155);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	{ (void)alu_sub(rDX, BPW(0xc), 0, 2, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_0168;
	{ (void)alu_sub(rAX, BPW(0xa), 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_0168;
	IC(1);
	goto L_023b;
L_0168:;
	les_bx(0xa);
	a_[1] = ESW(0xb8);
	a_[0] = ESW(0xb6);
	IC(4);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x017a), 0x017a, lib_strlen(FP(a_[1], a_[0])));
	(void)alu_add((uint16_t)(rSP - 0x4), 0x4, 0, 2, 0x1);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	SET_BPW(-0x2, rAX);
	les_bx(0x6);
	push16(ESW(0xb8));
	push16(ESW(0xb6));
	IC(7);
	CALLF(0x0110, 0x164f, 0x0193);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(BPW(-0x2));
	IC(3);
	CALLF(0x0110, 0x1e97, 0x019e);
	rCX = pop16();
	les_bx(0x6);
	SET_ESW(0xb8, rDX);
	SET_ESW(0xb6, rAX);
	les_bx(0xa);
	a_[3] = ESW(0xb8);
	a_[2] = ESW(0xb6);
	les_bx(0x6);
	a_[1] = ESW(0xb8);
	a_[0] = ESW(0xb6);
	IC(11);
	LIB_CALL(4, L_STRCPY, CALLF(0x0110, 0x584d, 0x01cb), 0x01cb, lib_strcpy(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = DGW(0x1bb6);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	a_[4] = rAX;
	les_bx(0xa);
	a_[3] = ESW(0xb4);
	a_[2] = ESW(0xb2);
	les_bx(0x6);
	a_[1] = ESW(0xb4);
	a_[0] = ESW(0xb2);
	IC(12);
	LIB_CALL(5, L_MEMCPY, CALLF(0x0110, 0x4d07, 0x01f4), 0x01f4, lib_memcpy(FP(a_[1], a_[0]), FP(a_[3], a_[2]), a_[4]));
	(void)alu_add((uint16_t)(rSP - 0xa), 0xa, 0, 2, 0x3f);
	les_bx(0xa);
	rAX = ESW(0x1a);
	les_bx(0x6);
	SET_ESW(0x1a, rAX);
	les_bx(0xa);
	rAX = ESW(0x1c);
	les_bx(0x6);
	SET_ESW(0x1c, rAX);
	les_bx(0xa);
	rAX = ESW(0x1e);
	les_bx(0x6);
	SET_ESW(0x1e, rAX);
	les_bx(0xa);
	rAX = ESW(0x20);
	les_bx(0x6);
	SET_ESW(0x20, rAX);
	les_bx(0xa);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	les_bx(0x6);
	wr16(LIN(sES, rBX), rAX);
	IC(21);
L_023b:;
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	leave();
	IC(4);
	return retf();
}

/* 2b26:0245: a players routine (player.cpp) (calls player_0b03) */
int rw_player_0245(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x0254);
	les_bx(0x6);
	SET_ESW(0x18, 0x1);
	les_bx(0x6);
	SET_ESW(0x2a, 0x0);
	les_bx(0x6);
	rDX = DGW(0x50e6);
	rAX = DGW(0x50e4);
	SET_ESW(0xa8, rDX);
	SET_ESW(0xa6, rAX);
	les_bx(0x6);
	rDX = ESW(0xa8);
	rAX = ESW(0xa6);
	les_bx(0x6);
	SET_ESW(0xa4, rDX);
	SET_ESW(0xa2, rAX);
	les_bx(0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	SET_ESW(0x14, rAX);
	les_bx(0x6);
	SET_ESW(0x12, rAX);
	les_bx(0x6);
	SET_ESW(0x96, 0x0);
	les_bx(0x6);
	rAX = DGW(0xd548);
	SET_ESW(0x9a, rAX);
	les_bx(0x6);
	SET_ESW(0xb0, 0x0);
	SET_ESW(0xae, 0x0);
	les_bx(0x6);
	SET_ESW(0x90, 0x0);
	SET_ESW(0x8e, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(33);
	goto L_02fe;
L_02df:;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	SET_ESW(0x66, 0x0);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	SET_ESW(0x7a, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(11);
L_02fe:;
	{ (void)alu_sub(rSI, 0xa, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x02df);
		goto L_02df;
	}
	les_bx(0x6);
	SET_ESW(0x9e, 0xc8);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(7);
	CALL_OWN(0x0b03, 0x0318);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_031d;
L_031d:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 2b26:0320: a players routine (player.cpp) (calls bigint_02c4) */
int rw_player_0320(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rDI = BPW(0xa);
	STACK_CHECK(7, 0x0333);
	les_bx(0x6);
	SET_ESW(0xa0, rDI);
	les_bx(0x6);
	rBX = ESW(0xa0);
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x57e2))));
	les_bx(0x6);
	SET_ESW(TANK_RED, rAX);
	les_bx(0x6);
	rBX = ESW(0xa0);
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x57e4))));
	les_bx(0x6);
	SET_ESW(TANK_GREEN, rAX);
	les_bx(0x6);
	rBX = ESW(0xa0);
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x57e6))));
	les_bx(0x6);
	SET_ESW(TANK_BLUE, rAX);
	les_bx(0x6);
	SET_ESW(TANK_TEAM, rDI);
	les_bx(0x6);
	SET_ESW(0x96, 0x0);
	les_bx(0x6);
	rDX = DGW(0x61ce);
	rAX = DGW(0x61cc);
	SET_ESW(0xc8, rDX);
	SET_ESW(0xc6, rAX);
	les_bx(0x6);
	SET_ESW(0x28, 0x0);
	les_bx(0x6);
	SET_ESW(0x2c, 0x5);
	les_bx(0x6);
	SET_ESW(0x22, 0x0);
	les_bx(0x6);
	SET_ESW(0x24, 0xffff);
	les_bx(0x6);
	SET_ESW(0xac, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	les_bx(0x6);
	SET_ESW(0x1a, rAX);
	les_bx(0x6);
	SET_ESW(0x16, 0x0);
	les_bx(0x6);
	SET_ESW(0x2e, 0x0);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	wr16(LIN(sES, rBX), 0x63);
	rSI = 0x1;
	IC(52);
	goto L_043c;
L_0400:;
	(void)alu_sub(DGW(0x50f2), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_0428;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1216)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(4);
	if (cond(4))
		goto L_0428;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	wr16(LIN(sES, rBX), 0x63);
	IC(7);
	goto L_043b;
L_0428:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	wr16(LIN(sES, rBX), 0x0);
	IC(6);
L_043b:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_043c:;
	{ (void)alu_sub(rSI, DGW(0x1bb6), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0400);
		goto L_0400;
	}
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0456;
L_0446:;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	SET_ESW(0x52, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(6);
L_0456:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0446);
		goto L_0446;
	}
	les_bx(0x6);
	SET_ESW(0xaa, 0x0);
	push16(0);
	push16(0);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, TANK_SCORE, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(rAX);
	IC(9);
	CALLF(0x0c07, 0x02c4, 0x0479);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(0);
	push16(0);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0xc2, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(rAX);
	IC(8);
	CALLF(0x0c07, 0x02c4, 0x048f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_TEAM_MODE), 0x2, 0, 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_04a3;
	push16(DGW(DG_CFG_INITIAL_CASH + 2));
	push16(DGW(DG_CFG_INITIAL_CASH));
	IC(3);
	goto L_04a7;
L_04a3:;
	push16(0);
	push16(0);
	IC(2);
L_04a7:;
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, TANK_CASH, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(rAX);
	IC(5);
	CALLF(0x0c07, 0x02c4, 0x04b6);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_04bb;
L_04bb:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 2b26:0819: a players routine (player.cpp) (calls crt_2d25, bigint_0000, listh_0038, bigint_0153, bigint_00e3, ftol and more; floating point) */
int rw_player_0819(void)
{
	enter(0x32);
	push16(rSI);
	STACK_CHECK(4, 0x0829);
	rAX = 0x2b26;
	rBX = 0x7e3;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x0834);
	(void)alu_sub(DGW(DG_CFG_SCORING), 0x2, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_083e;
	IC(1);
	goto L_098b;
L_083e:;
	SET_BPW(-0x22, 0x6);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(5);
	CALLF(0x0c07, 0x0000, 0x084d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(sSS);
	SET_BPW(-0x22, 0xe);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(9);
	CALLF(0x1199, 0x0038, 0x0866);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x0153, 0x0877);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x0886);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rSI = 0x1;
	IC(3);
	goto L_093f;
L_088f:;
	les_bx(0xa);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x38); }
	IC(7);
	if (cond(15))
		goto L_08a6;
	IC(1);
	goto L_093e;
L_08a6:;
	SET_BPW(-0x22, 0x16);
	les_bx(0xa);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x1e);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	SET_BPW(-0x32, rAX);
	x87_fild_m16(SSA(rBP - 0x32));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	rDX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1212))));
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1210))));
	SET_BPW(-0x32, rAX);
	SET_BPW(-0x30, rDX);
	x87_fild_m32(SSA(rBP - 0x32));
	x87_reg(6, 0xc9);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x21);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x11fc))));
	SET_BPW(-0x32, rAX);
	x87_fild_m16(SSA(rBP - 0x32));
	x87_reg(6, 0xf9);
	x87_op_m64(X87_MUL, DSA(0x5820));
	IC(25);
	GAME_STACK_PUSHED(0x08fa); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rDX);
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x01bc, 0x0906);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(sSS);
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	IC(11);
	CALLF(0x1199, 0x090a, 0x091d);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x092c);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x093b);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_093e:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_093f:;
	{ (void)alu_sub(rSI, DGW(0x1bb6), 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_0948;
	IC(1);
	LOOP(0x088f);
	goto L_088f;
L_0948:;
	SET_BPW(-0x22, 0x1e);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(7);
	CALLF(0x0c07, 0x0089, 0x095d);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBX = rAX;
	sES = rDX;
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_BPW(-0x22, 0x26);
	push16(rDX);
	push16(rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(13);
	CALLF(0x0c07, 0x00e3, 0x097d);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rAX = BPW(-0x2e);
	wrs16(LIN(sSS, 0x0014), rAX);
	rAX = pop16();
	rDX = pop16();
	IC(6);
	goto L_09bc;
L_098b:;
	SET_BPW(-0x22, 0x2e);
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_add(rAX, TANK_SCORE, 0, 2, 0x3f);
	push16(BPW(0xc));
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(8);
	CALLF(0x0c07, 0x0089, 0x09a5);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBX = rAX;
	sES = rDX;
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	rBX = BPW(-0x2e);
	wrs16(LIN(sSS, 0x0014), rBX);
	IC(8);
	goto L_09bc;
L_09bc:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* 2b26:09bf: a players routine (player.cpp) (calls crt_581d, crt_164f, 4025:000e, crt_5902) */
int rw_player_09bf(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x4);
	STACK_CHECK(3, 0x09ce);
	IC(1);
	goto L_09d3;
L_09d0:;
	{ uint32_t A = SSA(rBP + 0xa); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(1);
L_09d3:;
	les_bx(0xa);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rBX = rAX;
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + 0xc2eb))));
	rAH = (uint8_t)(0x0);
	{ (void)alu_logic((uint32_t)(rAL) & (uint32_t)(0x1), 1, 0x8); }
	IC(8);
	if (cond(5)) {
		LOOP(0x09d0);
		goto L_09d0;
	}
	les_bx(0x6);
	rAX = ESW(0xb6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(ESW(0xb8)), 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_0a16;
	les_bx(0x6);
	a_[3] = ESW(0xb8);
	a_[2] = ESW(0xb6);
	a_[1] = BPW(0xc);
	a_[0] = BPW(0xa);
	IC(6);
	LIB_CALL(4, L_STRCMP, CALLF(0x0110, 0x581d, 0x0a0d), 0x0a0d, lib_strcmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0a16;
	leave();
	IC(2);
	return retf();
L_0a16:;
	les_bx(0x6);
	push16(ESW(0xb8));
	push16(ESW(0xb6));
	IC(4);
	CALLF(0x0110, 0x164f, 0x0a28);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx(0xa);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd8(A), 0x0, 0, 1, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_0a4f;
	push16(sDS);
	push16(0x5828);
	IC(3);
	CALLF(0x4025, 0x000e, 0x0a3d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	les_bx(0x6);
	SET_ESW(0xb8, rDX);
	SET_ESW(0xb6, rAX);
	IC(5);
	goto L_0abc;
L_0a4f:;
	push16(BPW(0xc));
	push16(BPW(0xa));
	IC(3);
	CALLF(0x4025, 0x000e, 0x0a5a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	les_bx(0x6);
	SET_ESW(0xb8, rDX);
	SET_ESW(0xb6, rAX);
	les_bx(0x6);
	a_[1] = ESW(0xb8);
	a_[0] = ESW(0xb6);
	IC(8);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x0a7c), 0x0a7c, lib_strlen(FP(a_[1], a_[0])));
	les_bx(0x6);
	rDX = ESW(0xb8);
	rAX = (uint16_t)alu_add(rAX, ESW(0xb6), 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	IC(8);
	goto L_0a9f;
L_0a95:;
	les_bx(-0x4);
	wr8(LIN(sES, rBX), (uint8_t)(0x0));
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(3);
L_0a9f:;
	les_bx(0x6);
	rAX = ESW(0xb6);
	{ (void)alu_sub(rAX, BPW(-0x4), 0, 2, 0x3f); }
	IC(4);
	if (cond(3))
		goto L_0abc;
	les_bx(-0x4);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rBX = rAX;
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xc2eb)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x1), 1, 0x3f); }
	IC(6);
	if (cond(5)) {
		LOOP(0x0a95);
		goto L_0a95;
	}
L_0abc:;
	leave();
	IC(2);
	return retf();
}

/* 2b26:0abe: a players routine (player.cpp) (calls 0110:a281, 4681:0168, player_0b6e) */
int rw_player_0abe(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0acc);
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x1, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0adb;
	push16(0x14);
	IC(2);
	CALLF(0x0110, 0xa281, 0x0ada);
	rCX = pop16();
	IC(1);
L_0adb:;
	les_bx(0x6);
	rAX = ESW(TANK_POWER);
	rAX = (uint16_t)alu_add(rAX, BPW(0xa), 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(9);
	CALL_OWN(0x0b6e, 0x0af2);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x1, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0b01;
	IC(1);
	CALLF(0x4681, 0x0168, 0x0b01);
L_0b01:;
	rBP = pop16();
	IC(2);
	return retf();
}

/* 2b26:0b03: a players routine (player.cpp) (calls lxmul, crt_1816, player_0b6e) */
int rw_player_0b03(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0b11);
	les_bx(0x6);
	push16(ESW(0xa8));
	push16(ESW(0xa6));
	les_bx(0x6);
	rCX = ESW(0xa4);
	rBX = ESW(0xa2);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x3f);
	rAX = 0x3e8;
	IC(9);
	GAME_STACK_PUSHED(0x0b35); { uint32_t p_ = game_lxmul((uint32_t)rDX << 16 | rAX, (uint32_t)rCX << 16 | rBX); rAX = (uint16_t)p_; rDX = (uint16_t)(p_ >> 16); }
	push16(rDX);
	push16(rAX);
	IC(3);
	CALLF(0x0110, 0x1816, 0x0b3c);
	les_bx(0x6);
	SET_ESW(TANK_MAXPOWER, rAX);
	les_bx(0x6);
	rAX = ESW(TANK_POWER);
	les_bx(0x6);
	{ (void)alu_sub(rAX, ESW(TANK_MAXPOWER), 0, 2, 0x3f); }
	IC(7);
	if (cond(14))
		goto L_0b6c;
	les_bx(0x6);
	push16(ESW(TANK_MAXPOWER));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(7);
	CALL_OWN(0x0b6e, 0x0b69);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(1);
L_0b6c:;
	rBP = pop16();
	IC(2);
	return retf();
}

/* 2b26:0b6e: a players routine (player.cpp) (calls 3359:0662, crt_5754, 3fb1:028f, text_0684; calls through a pointer) */
int rw_player_0b6e(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	rSI = BPW(0xa);
	STACK_CHECK(6, 0x0b80);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x30);
	IC(2);
	if (cond(13))
		goto L_0b88;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0b9a;
L_0b88:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + TANK_MAXPOWER)); (void)alu_sub(rd16(A), rSI, 0, 2, 0x30); }
	IC(3);
	if (cond(13))
		goto L_0b9a;
	les_bx(0x6);
	rSI = ESW(TANK_MAXPOWER);
	IC(2);
L_0b9a:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + TANK_POWER)); (void)alu_sub(rd16(A), rSI, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_0ba7;
	IC(1);
	goto L_0c33;
L_0ba7:;
	les_bx(0x6);
	SET_ESW(TANK_POWER, rSI);
	(void)alu_sub(DGW(DG_CFG_DIE_COMMENTS), 0x1, 0, 2, 0x3f);
	IC(4);
	if (cond(5))
		goto L_0bc6;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x3359, 0x0662, 0x0bc1);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_0c33;
L_0bc6:;
	(void)alu_sub(DGW(0x50d6), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0c33;
	rDX = DGW(0x5184);
	rAX = DGW(DG_CUR_TANK);
	{ (void)alu_sub(rDX, BPW(0x8), 0, 2, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_0c33;
	{ (void)alu_sub(rAX, BPW(0x6), 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_0c33;
	les_bx(0x6);
	push16(ESW(TANK_POWER));
	push16(sDS);
	push16(0x582c);
	push16(sDS);
	push16(0xe05e);
	IC(7);
	CALLF(0x0110, 0x5754, 0x0bf3);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	push16(DGW(0xef28));
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xb, 0, 2, 0x1);
	push16(rAX);
	rAX = DGW(0xe9d8);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	push16(DGW(0x518e));
	push16(DGW(0xe9d6));
	IC(11);
	CALLF_PTR(0xef14, 0x0c12);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(DGW(0xef22));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x0c1e);
	rCX = pop16();
	push16(sDS);
	push16(0xe05e);
	push16(DGW(0x518e));
	push16(DGW(0xe9d6));
	IC(6);
	CALLF(0x4699, 0x0684, 0x0c30);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(1);
L_0c33:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 2b26:0c71: a players routine (player.cpp) (calls crt_2d25, bigint_01bc, bigint_1008, bigint_25c9, bigint_00e3, player_0819) */
int rw_player_0c71(void)
{
	enter(0x2e);
	STACK_CHECK(3, 0x0c80);
	rAX = 0x2b26;
	rBX = 0xc63;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x0c8b);
	(void)alu_sub(DGW(DG_CFG_SCORING), 0x2, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0cbe;
	les_bx(0x6);
	rAX = ESW(0xac);
	les_bx(0xa);
	{ (void)alu_sub(rAX, ESW(0xac), 0, 2, 0x3f); }
	IC(5);
	if (cond(4))
		goto L_0cbe;
	les_bx(0x6);
	rAX = ESW(0xac);
	les_bx(0xa);
	rAX = (uint16_t)alu_sub(rAX, ESW(0xac), 0, 2, 0x3f);
	rDX = BPW(-0x2e);
	wrs16(LIN(sSS, 0x0014), rDX);
	leave();
	IC(8);
	return retf();
L_0cbe:;
	SET_BPW(-0x22, 0x6);
	push16(0);
	push16(0);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x01bc, 0x0cd1);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBX = rAX;
	sES = rDX;
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(sSS);
	push16(rAX);
	push16(sSS);
	push16(sSS);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(15);
	CALL_OWN(0x0819, 0x0cee);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	push16(sSS);
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(11);
	CALL_OWN(0x0819, 0x0d05);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x1008, 0x0d16);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	IC(4);
	CALLF(0x0c07, 0x25c9, 0x0d22);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0d2e;
	rAX = 0xffff;
	IC(2);
	goto L_0d31;
L_0d2e:;
	rAX = 0x1;
	IC(1);
L_0d31:;
	push16(rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x0d3e);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x0d4d);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x0d5c);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x0d6b);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rAX = BPW(-0x2e);
	wrs16(LIN(sSS, 0x0014), rAX);
	rAX = pop16();
	leave();
	IC(6);
	return retf();
}

/* 2b26:0d78: a players routine (player.cpp) (calls lxmul, crt_1816, ftol, set_colour, 3359:070f, crt_5754 and more; floating point; calls through a pointer) */
int rw_player_0d78(void)
{
	enter(0x10);
	push16(rSI);
	STACK_CHECK(4, 0x0d88);
	les_bx(0x6);
	push16(ESW(0xa8));
	push16(ESW(0xa6));
	les_bx(0x6);
	rCX = ESW(0xa8);
	rAX = ESW(0xa6);
	les_bx(0x6);
	rAX = (uint16_t)alu_sub(rAX, ESW(0xa2), 0, 2, 0x1);
	rCX = (uint16_t)alu_sub(rCX, ESW(0xa4), cpu.cf, 2, 0x0);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x3f);
	push16(rAX);
	rAX = 0x64;
	rBX = pop16();
	IC(14);
	GAME_STACK_PUSHED(0x0dbb); { uint32_t p_ = game_lxmul((uint32_t)rDX << 16 | rAX, (uint32_t)rCX << 16 | rBX); rAX = (uint16_t)p_; rDX = (uint16_t)(p_ >> 16); }
	push16(rDX);
	push16(rAX);
	IC(3);
	CALLF(0x0110, 0x1816, 0x0dc2);
	SET_BPW(-0x2, rAX);
	(void)alu_sub(DGW(DG_CFG_SKY), 0x6, 0, 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_0dcf;
	IC(1);
	goto L_0e5c;
L_0dcf:;
	rSI = 0x1;
	IC(2);
	goto L_0e54;
L_0dd5:;
	rAX = rSI;
	alu_mul1(1, BPW(-0x2), 2, 0x0);
	rBX = 0x3;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(4); BAIL_RW(0x0dde); }
	rDX = 0x64;
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x3f);
	SET_BPW(-0xc, rDX);
	x87_fild_m16(SSA(rBP - 0xc));
	x87_op_m32(X87_DIV, DSA(0x5830));
	x87_fst_m64(SSA(rBP - 0xa), 1);
	push16(0x1);
	les_bx(0x6);
	rAX = ESW(0x20);
	SET_BPW(-0xc, rAX);
	x87_fild_m16(SSA(rBP - 0xc));
	x87_op_m64(X87_MUL, SSA(rBP - 0xa));
	IC(19);
	GAME_STACK_PUSHED(0x0e10); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x1e);
	SET_BPW(-0xc, rAX);
	x87_fild_m16(SSA(rBP - 0xc));
	x87_op_m64(X87_MUL, SSA(rBP - 0xa));
	IC(7);
	GAME_STACK_PUSHED(0x0e28); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x1c);
	SET_BPW(-0xc, rAX);
	x87_fild_m16(SSA(rBP - 0xc));
	x87_op_m64(X87_MUL, SSA(rBP - 0xa));
	IC(7);
	GAME_STACK_PUSHED(0x0e40); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x1a);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x3f);
	push16(rAX);
	IC(6);
	CALLF(0x33d2, 0x0a26, 0x0e50);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_0e54:;
	{ (void)alu_sub(rSI, 0x4, 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_0e5c;
	IC(1);
	LOOP(0x0dd5);
	goto L_0dd5;
L_0e5c:;
	(void)alu_sub(DGW(DG_CFG_STATUS_BAR), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0e66;
	IC(1);
	goto L_0f3f;
L_0e66:;
	(void)alu_sub(DGW(DG_CFG_DIE_COMMENTS), 0x1, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0e7e;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x3359, 0x070f, 0x0e78);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_0f3f;
L_0e7e:;
	(void)alu_sub(DGW(0x50d6), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0e88;
	IC(1);
	goto L_0f3f;
L_0e88:;
	rDX = DGW(0x5184);
	rAX = DGW(DG_CUR_TANK);
	{ (void)alu_sub(rDX, BPW(0x8), 0, 2, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_0e97;
	IC(1);
	goto L_0f3f;
L_0e97:;
	{ (void)alu_sub(rAX, BPW(0x6), 0, 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_0e9f;
	IC(1);
	goto L_0f3f;
L_0e9f:;
	les_bx(0x6);
	push16(ESW(0xa8));
	push16(ESW(0xa6));
	les_bx(0x6);
	rCX = ESW(0xa4);
	rBX = ESW(0xa2);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x3f);
	rAX = 0x3e8;
	IC(9);
	GAME_STACK_PUSHED(0x0ec3); { uint32_t p_ = game_lxmul((uint32_t)rDX << 16 | rAX, (uint32_t)rCX << 16 | rBX); rAX = (uint16_t)p_; rDX = (uint16_t)(p_ >> 16); }
	push16(rDX);
	push16(rAX);
	IC(3);
	CALLF(0x0110, 0x1816, 0x0eca);
	SET_BPW(-0xe, rDX);
	SET_BPW(-0x10, rAX);
	(void)alu_sub(BPW(-0xe), 0x0, 0, 2, 0x3f);
	IC(4);
	if (cond(15))
		goto L_0ee4;
	IC(1);
	if (cond(12))
		goto L_0ede;
	(void)alu_sub(BPW(-0x10), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(3))
		goto L_0ee4;
L_0ede:;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	goto L_0eea;
L_0ee4:;
	rDX = BPW(-0xe);
	rAX = BPW(-0x10);
	IC(2);
L_0eea:;
	push16(rDX);
	push16(rAX);
	push16(sDS);
	push16(0x5834);
	push16(sDS);
	push16(0xe05e);
	IC(7);
	CALLF(0x0110, 0x5754, 0x0ef9);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	push16(DGW(0xef28));
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0x17, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xe9d8);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	push16(rAX);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xe9d6));
	IC(13);
	CALLF_PTR(0xef14, 0x0f1b);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(DGW(0xef22));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x0f27);
	rCX = pop16();
	push16(sDS);
	push16(0xe05e);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xe9ea));
	IC(8);
	CALLF(0x4699, 0x0684, 0x0f3c);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(1);
L_0f3f:;
	IC(1);
	goto L_0f41;
L_0f41:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* 2b26:0f44: a players routine (player.cpp) (calls 467b:0005, 4681:0007, 0110:9af6, tank_0007) */
int rw_player_0f44(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x0f53);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0f70;
L_0f57:;
	push16(0x14);
	push16(0x14);
	push16(0x3f);
	les_bx(0x6);
	rAX = ESW(0x1a);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x3f);
	push16(rAX);
	IC(8);
	CALLF(0x467b, 0x0005, 0x0f6c);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_0f70:;
	{ (void)alu_sub(rSI, 0x4, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0f57);
		goto L_0f57;
	}
	push16(0xf);
	push16(0x64);
	IC(3);
	CALLF(0x4681, 0x0007, 0x0f7e);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(0x5);
	IC(3);
	CALLF(0x0110, 0x9af6, 0x0f88);
	rCX = pop16();
	push16(0xa);
	push16(0xc8);
	IC(4);
	CALLF(0x4681, 0x0007, 0x0f93);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(0xa);
	IC(3);
	CALLF(0x0110, 0x9af6, 0x0f9d);
	rCX = pop16();
	push16(0x14);
	push16(0x64);
	IC(4);
	CALLF(0x4681, 0x0007, 0x0fa7);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0096)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_0fe3;
	push16(0x1);
	push16(0);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALLF(0x3a22, 0x0007, 0x0fc4);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	les_bx(0x6);
	SET_ESW(0x96, 0x0);
	push16(0);
	push16(0);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(8);
	CALLF(0x3a22, 0x0007, 0x0fe0);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(1);
L_0fe3:;
	IC(1);
	goto L_0fe5;
L_0fe5:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 2b26:0fe8: a players routine (player.cpp) (calls 31a8:0308, player_0d78, player_0b03, player_0f44) */
int rw_player_0fe8(void)
{
	enter(0x4);
	push16(rSI);
	push16(rDI);
	rDI = BPW(0xa);
	STACK_CHECK(6, 0x0ffc);
	les_bx(0x6);
	rAX = ESW(0xa2);
	SET_BPW(-0x4, rAX);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x30);
	IC(5);
	if (cond(13))
		goto L_1087;
	rAX = rDI;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00a2)); uint32_t r = alu_sub(rd16(A), rAX, 0, 2, 0x1); wr16(A, (uint16_t)(r)); }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00a4)); uint32_t r = alu_sub(rd16(A), rDX, cpu.cf, 2, 0x0); wr16(A, (uint16_t)(r)); }
	les_bx(0x6);
	rDX = ESW(0xa4);
	rAX = ESW(0xa2);
	les_bx(0x6);
	{ (void)alu_sub(rDX, ESW(0xa8), 0, 2, 0x38); }
	IC(11);
	if (cond(12))
		goto L_1055;
	IC(1);
	if (cond(15))
		goto L_103b;
	{ (void)alu_sub(rAX, ESW(0xa6), 0, 2, 0x9); }
	IC(2);
	if (cond(6))
		goto L_1055;
L_103b:;
	les_bx(0x6);
	rDX = ESW(0xa8);
	rAX = ESW(0xa6);
	les_bx(0x6);
	SET_ESW(0xa4, rDX);
	SET_ESW(0xa2, rAX);
	IC(6);
L_1055:;
	rAX = BPW(-0x4);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	les_bx(0x6);
	{ (void)alu_sub(rDX, ESW(0xa4), 0, 2, 0x3f); }
	IC(5);
	if (cond(5))
		goto L_106a;
	{ (void)alu_sub(rAX, ESW(0xa2), 0, 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_1084;
L_106a:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALL_OWN(0x0d78, 0x1074);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALL_OWN(0x0b03, 0x1081);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_1084:;
	IC(1);
	goto L_11f2;
L_1087:;
	rAX = rDI;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	les_bx(0x6);
	{ (void)alu_sub(rDX, ESW(0xa4), 0, 2, 0x38); }
	IC(5);
	if (cond(15))
		goto L_10a2;
	IC(1);
	if (cond(5))
		goto L_109d;
	{ (void)alu_sub(rAX, ESW(0xa2), 0, 2, 0x9); }
	IC(2);
	if (cond(7))
		goto L_10a2;
L_109d:;
	SET_BPW(-0x2, rDI);
	IC(2);
	goto L_10b8;
L_10a2:;
	les_bx(0x6);
	rAX = ESW(0xa2);
	SET_BPW(-0x2, rAX);
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x30);
	IC(5);
	if (cond(13))
		goto L_10b8;
	SET_BPW(-0x2, 0x0);
	IC(1);
L_10b8:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x3f);
	IC(2);
	if (cond(15))
		goto L_10bf;
	IC(1);
	goto L_11d6;
L_10bf:;
	(void)alu_sub(DGW(0xdd5c), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_10fd;
	(void)alu_sub(BPW(0xc), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_10fd;
	rAX = DGW(DG_CUR_TANK);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0x5184)), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_10fd;
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(0xa0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0052)); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(0xa0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x1);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0066)); uint32_t r = alu_inc(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	IC(12);
L_10fd:;
	push16(0);
	rAX = BPW(-0x2);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	push16(rDX);
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(10);
	CALLF(0x31a8, 0x0308, 0x1118);
	rSP = (uint16_t)alu_add(rSP, 0xe, 0, 2, 0x0);
	rAX = rDI;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00a2)); uint32_t r = alu_sub(rd16(A), rAX, 0, 2, 0x1); wr16(A, (uint16_t)(r)); }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00a4)); uint32_t r = alu_sub(rd16(A), rDX, cpu.cf, 2, 0x0); wr16(A, (uint16_t)(r)); }
	(void)alu_sub(BPW(-0x4), 0x0, 0, 2, 0x38);
	IC(8);
	if (cond(14))
		goto L_115a;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00a4)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x38); }
	IC(3);
	if (cond(15))
		goto L_115a;
	IC(1);
	if (cond(5))
		goto L_1146;
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00a2)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x9); }
	IC(2);
	if (cond(7))
		goto L_115a;
L_1146:;
	(void)alu_sub(DGW(0xdd5c), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_115a;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALL_OWN(0x0f44, 0x1157);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_115a:;
	IC(1);
	goto L_117d;
L_115c:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd556);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_dec(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00a2)); uint32_t r = alu_add(rd16(A), 0xa, 0, 2, 0x1); wr16(A, (uint16_t)(r)); }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00a4)); uint32_t r = alu_add(rd16(A), 0x0, cpu.cf, 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(9);
L_117d:;
	(void)alu_sub(DGW(DG_CFG_DIE_COMMENTS), 0x1, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_11d6;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd556);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(7);
	if (cond(14))
		goto L_11d6;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00a4)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(12))
		goto L_11d6;
	IC(1);
	if (cond(15))
		goto L_11ae;
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00a2)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(2);
	if (cond(6))
		goto L_11d6;
L_11ae:;
	les_bx(0x6);
	push16(sES);
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rDX = (uint16_t)(rd16(LIN(sES, (uint16_t)(rSI + 0x00a8))));
	rAX = (uint16_t)(rd16(LIN(sES, (uint16_t)(rSI + 0x00a6))));
	rAX = (uint16_t)alu_add(rAX, 0xfff6, 0, 2, 0x1);
	rDX = (uint16_t)alu_add(rDX, 0xffff, cpu.cf, 2, 0x0);
	sES = pop16();
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00a4)); (void)alu_sub(rd16(A), rDX, 0, 2, 0x3f); }
	IC(10);
	if (cond(12)) {
		LOOP(0x115c);
		goto L_115c;
	}
	IC(1);
	if (cond(5))
		goto L_11d6;
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00a2)); (void)alu_sub(rd16(A), rAX, 0, 2, 0x3f); }
	IC(2);
	if (cond(2)) {
		LOOP(0x115c);
		goto L_115c;
	}
L_11d6:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALL_OWN(0x0d78, 0x11e0);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALL_OWN(0x0b03, 0x11ed);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_11f2;
L_11f2:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 2b26:11f6: a players routine (player.cpp) (no calls) */
int rw_player_11f6(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x1204);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0096)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_1213;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
L_1213:;
	les_bx(0x6);
	rAX = ESW(0x98);
	rBP = pop16();
	IC(4);
	return retf();
}

/* 2b26:121f: a players routine (player.cpp) (calls 1e1b:00da, ftol; floating point) */
int rw_player_121f(void)
{
	enter(0x2);
	push16(rSI);
	STACK_CHECK(4, 0x122f);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0096)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(3);
	if (cond(5))
		goto L_123f;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_12dd;
L_123f:;
	les_bx(0x6);
	rAX = ESW(0xc6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(ESW(0xc8)), 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_1250;
	IC(1);
	goto L_1261;
L_1250:;
	push16(0);
	push16(0x16d);
	push16(sDS);
	push16(0x5839);
	IC(5);
	CALLF(0x1e1b, 0x00da, 0x125e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_1261:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00c6)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(4);
	if (cond(14))
		goto L_1272;
	IC(1);
	goto L_1283;
L_1272:;
	push16(0);
	push16(0x16e);
	push16(sDS);
	push16(0x5844);
	IC(5);
	CALLF(0x1e1b, 0x00da, 0x1280);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(1);
L_1283:;
	les_bx(0x6);
	rAX = ESW(0x96);
	SET_BPW(-0x2, rAX);
	x87_fild_m16(SSA(rBP - 0x2));
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00c6)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x2);
	SET_BPW(-0x2, rAX);
	x87_fild_m16(SSA(rBP - 0x2));
	x87_reg(6, 0xf9);
	x87_op_m32(X87_MUL, DSA(0x5830));
	IC(12);
	GAME_STACK_PUSHED(0x12b2); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	rSI = rAX;
	{ (void)alu_sub(rSI, 0x64, 0, 2, 0x8); }
	IC(3);
	if (cond(5))
		goto L_12d2;
	les_bx(0x6);
	rAX = ESW(0x96);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00c6)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ (void)alu_sub(rAX, ESW(0x2), 0, 2, 0x8); }
	IC(6);
	if (cond(4))
		goto L_12d2;
	rSI = 0x63;
	IC(1);
L_12d2:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_12d9;
	rSI = 0x1;
	IC(1);
L_12d9:;
	rAX = rSI;
	IC(2);
	goto L_12dd;
L_12dd:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* 2b26:12e0: a players routine (player.cpp) (calls player_135d) */
int rw_player_12e0(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	STACK_CHECK(6, 0x12f0);
	les_bx(0x6);
	rDI = ESW(0x94);
	{ (void)alu_sub(rDI, 0x1, 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_1323;
	les_bx(0x6);
	rAX = ESW(0x92);
	rAX = (uint16_t)alu_add(rAX, BPW(0xa), 0, 2, 0x0);
	rSI = rAX;
	{ (void)alu_sub(rSI, 0x5b, 0, 2, 0x3f); }
	IC(6);
	if (cond(5))
		goto L_1317;
	rSI = 0x59;
	rDI = 0xffff;
	IC(3);
	goto L_1321;
L_1317:;
	{ (void)alu_sub(rSI, 0xffff, 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_1321;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x3f);
	rDI = 0xffff;
	IC(2);
L_1321:;
	IC(1);
	goto L_1347;
L_1323:;
	les_bx(0x6);
	rAX = ESW(0x92);
	rAX = (uint16_t)alu_sub(rAX, BPW(0xa), 0, 2, 0x0);
	rSI = rAX;
	{ (void)alu_sub(rSI, 0xffff, 0, 2, 0x8); }
	IC(6);
	if (cond(5))
		goto L_133c;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x3f);
	rDI = 0x1;
	IC(3);
	goto L_1347;
L_133c:;
	{ (void)alu_sub(rSI, 0x5b, 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_1347;
	rSI = 0x59;
	rDI = 0x1;
	IC(2);
L_1347:;
	push16(rSI);
	push16(rDI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(7);
	CALL_OWN(0x135d, 0x1354);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_1359;
L_1359:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 2b26:135d: a players routine (player.cpp) (calls tank_015d, tank_0007, 0110:a281, crt_5754, 3fb1:028f, text_0684 and more; calls through a pointer) */
int rw_player_135d(void)
{
	enter(0x1a);
	push16(rSI);
	rSI = BPW(0xa);
	STACK_CHECK(5, 0x1370);
	(void)alu_sub(DGW(0x50e2), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_13df;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0094)); (void)alu_sub(rd16(A), rSI, 0, 2, 0x8); }
	IC(3);
	if (cond(4))
		goto L_13df;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0004)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_13df;
	les_bx(0x6);
	rAX = ESW(0x96);
	SET_BPW(-0x2, rAX);
	les_bx(0x6);
	SET_ESW(0x96, 0x0);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(8);
	CALLF(0x3a22, 0x015d, 0x13ab);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	les_bx(0x6);
	SET_ESW(0x94, rSI);
	les_bx(0x6);
	rAX = BPW(-0x2);
	SET_ESW(0x96, rAX);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_BPW(-0x4, rDX);
	SET_BPW(-0x6, rAX);
	push16(0);
	push16(0x1);
	push16(BPW(-0x4));
	push16(BPW(-0x6));
	IC(15);
	CALLF(0x3a22, 0x0007, 0x13dc);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_13df:;
	les_bx(0x6);
	SET_ESW(0x94, rSI);
	les_bx(0x6);
	rAX = BPW(0xc);
	SET_ESW(0x92, rAX);
	(void)alu_sub(DGW(0x50e2), 0x0, 0, 2, 0x3f);
	IC(7);
	if (cond(4))
		goto L_1467;
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x1, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_1408;
	push16(0x14);
	IC(2);
	CALLF(0x0110, 0xa281, 0x1407);
	rCX = pop16();
	IC(1);
L_1408:;
	(void)alu_sub(DGW(DG_CFG_DIE_COMMENTS), 0x1, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_1467;
	les_bx_ds(DG_CUR_TANK);
	push16(ESW(TANK_ANGLE));
	push16(sDS);
	push16(0x5850);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe6));
	push16(rAX);
	IC(8);
	CALLF(0x0110, 0x5754, 0x1426);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	push16(DGW(0xef28));
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xb, 0, 2, 0x1);
	push16(rAX);
	rAX = DGW(0xe9dc);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	push16(DGW(0x518e));
	push16(DGW(0xe9da));
	IC(11);
	CALLF_PTR(0xef14, 0x1445);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(DGW(0xef22));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x1451);
	rCX = pop16();
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe6));
	push16(rAX);
	push16(DGW(0x518e));
	push16(DGW(0xe9da));
	IC(7);
	CALLF(0x4699, 0x0684, 0x1464);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(1);
L_1467:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x3a22, 0x021f, 0x1472);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_14d1;
	(void)alu_sub(DGW(0x50e2), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_14d1;
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(0x1a);
	rAX = (uint16_t)alu_add(rAX, 0x4, 0, 2, 0x0);
	push16(rAX);
	push16(0);
	les_bx_ds(DG_CUR_TANK);
	push16(ESW(0x14));
	les_bx_ds(DG_CUR_TANK);
	push16(ESW(0x12));
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(0x10);
	les_bx_ds(DG_CUR_TANK);
	rAX = (uint16_t)alu_add(rAX, ESW(0x6), 0, 2, 0x0);
	push16(rAX);
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(0x94);
	les_bx_ds(DG_CUR_TANK);
	alu_mul1(1, ESW(0x4), 2, 0x0);
	les_bx_ds(DG_CUR_TANK);
	rAX = (uint16_t)alu_add(rAX, ESW(0xe), 0, 2, 0x3f);
	push16(rAX);
	IC(22);
	CALLF(0x3a22, 0x08d5, 0x14ce);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	IC(1);
L_14d1:;
	(void)alu_sub(DGW(0x50e2), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_14e4;
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x1, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_14e4;
	IC(1);
	CALLF(0x4681, 0x0168, 0x14e4);
L_14e4:;
	IC(1);
	goto L_14e6;
L_14e6:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* 2b26:14e9: a players routine (player.cpp) (calls 3823:0164) */
int rw_player_14e9(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	rSI = BPW(0xa);
	STACK_CHECK(6, 0x14fb);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x009a)); (void)alu_sub(rd16(A), rSI, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_1507;
	IC(1);
	goto L_152d;
L_1507:;
	les_bx(0x6);
	SET_ESW(0x9a, rSI);
	(void)alu_sub(DGW(0x5108), 0x0, 0, 2, 0x3f);
	IC(4);
	if (cond(5))
		goto L_152b;
	(void)alu_sub(DGW(DG_CFG_STATUS_BAR), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_152b;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x3823, 0x0164, 0x1528);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_152b:;
	IC(1);
	goto L_152d;
L_152d:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 2b26:15e3: a players routine (player.cpp) (no calls) */
int rw_player_15e3(void)
{
	push16(rBP);
	rBP = rSP;
	rDX = BPW(0xa);
	STACK_CHECK(5, 0x15f4);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(rDX), 2, 0x3f);
	IC(2);
	if (cond(13))
		goto L_15fa;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x3f);
	IC(1);
L_15fa:;
	les_bx(0x6);
	SET_ESW(0x98, rDX);
	rBP = pop16();
	IC(4);
	return retf();
}

/* 2b26:1606: a players routine (player.cpp) (no calls) */
int rw_player_1606(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x1614);
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	{ (void)alu_sub(rAX, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x30); }
	IC(4);
	if (cond(13))
		goto L_1642;
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x1);
	les_bx(0xa);
	SET_ESW(0x2, sDS);
	wr16(LIN(sES, rBX), rAX);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_inc(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	rAX = 0x1;
	rBP = pop16();
	IC(12);
	return retf();
L_1642:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 2b26:1648: a players routine (player.cpp) (no calls) */
int rw_player_1648(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x1656);
	IC(1);
	goto L_1691;
L_1658:;
	les_bx(0x6);
	rBX = (uint16_t)(rd16(LIN(sES, rBX)));
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xd580)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(5);
	if (cond(4))
		goto L_168b;
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x1);
	les_bx(0xa);
	SET_ESW(0x2, sDS);
	wr16(LIN(sES, rBX), rAX);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_inc(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	rAX = 0x1;
	rBP = pop16();
	IC(12);
	return retf();
L_168b:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(2);
L_1691:;
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	{ (void)alu_sub(rAX, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x30); }
	IC(4);
	if (cond(12)) {
		LOOP(0x1658);
		goto L_1658;
	}
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 2b26:1715: a players routine (player.cpp) (calls crt_2d25, bigint_01bc, bigint_26d0, bigint_00e3, bigint_0153, bigint_2526 and more) */
int rw_player_1715(void)
{
	enter(0x3c);
	STACK_CHECK(3, 0x1724);
	rAX = 0x2b26;
	rBX = 0x16ef;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x172f);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0022)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_173c;
	IC(1);
	goto L_189b;
L_173c:;
	SET_BPW(-0x3c, 0x0);
	SET_BPW(-0x2a, 0x6);
	push16(0);
	push16(0);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(8);
	CALLF(0x0c07, 0x01bc, 0x1754);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_17cf;
L_1759:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(sSS);
	SET_BPW(-0x2a, 0xe);
	push16(BPW(-0x38));
	push16(BPW(-0x3a));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(12);
	CALL_OWN(0x0819, 0x1773);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(4);
	CALLF(0x0c07, 0x26d0, 0x177f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x00e3, 0x178f);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rAX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_17cf;
	push16(sSS);
	SET_BPW(-0x2a, 0x16);
	push16(BPW(-0x38));
	push16(BPW(-0x3a));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(9);
	CALL_OWN(0x0819, 0x17ac);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x0153, 0x17bd);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x17cc);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(1);
L_17cf:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffc6));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffc4));
	push16(rAX);
	IC(8);
	CALL_OWN(0x1606, 0x17dd);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_17e7;
	IC(1);
	LOOP(0x1759);
	goto L_1759;
L_17e7:;
	push16(sSS);
	SET_BPW(-0x2a, 0x1e);
	push16(0);
	push16(0xa);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	IC(8);
	CALLF(0x0c07, 0x01bc, 0x17fb);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBX = rAX;
	sES = rDX;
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
	CALLF(0x0c07, 0x2526, 0x1816);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffec));
	push16(rAX);
	push16(sSS);
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe8));
	push16(rAX);
	IC(11);
	CALL_OWN(0x0819, 0x182d);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe8));
	push16(rAX);
	IC(4);
	CALLF(0x0c07, 0x25c9, 0x1839);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffec));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x00e3, 0x1849);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x1858);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe8));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x1867);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rAX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_1878;
	rDX = DGW(0x209a);
	rAX = DGW(0x2098);
	IC(3);
	goto L_187f;
L_1878:;
	rDX = DGW(0x2096);
	rAX = DGW(0x2094);
	IC(2);
L_187f:;
	push16(rDX);
	push16(rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x00e3, 0x188d);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rAX = BPW(-0x36);
	wrs16(LIN(sSS, 0x0014), rAX);
	rAX = pop16();
	rDX = pop16();
	leave();
	IC(7);
	return retf();
L_189b:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0024)); (void)alu_sub(rd16(A), 0xfffe, 0, 2, 0x8); }
	IC(3);
	if (cond(5))
		goto L_18b4;
	(void)alu_sub(BPW(0xa), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_18b4;
	rDX = DGW(0x2092);
	rAX = DGW(0x2090);
	IC(3);
	goto L_18c6;
L_18b4:;
	les_bx(0x6);
	rBX = ESW(0x22);
	rBX = (uint16_t)alu_shift(23, rBX, 4, 2, 0x3f);
	rDX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x0264))));
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x0262))));
	IC(5);
L_18c6:;
	rBX = BPW(-0x36);
	wrs16(LIN(sSS, 0x0014), rBX);
	leave();
	IC(4);
	return retf();
}

/* 2b26:18d0: a players routine (player.cpp) (calls 467b:0005) */
int rw_player_18d0(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x18df);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_190b;
L_18e3:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x57e6)))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x57e4)))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x21);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x57e2)))));
	rAX = (uint16_t)((uint16_t)(rSI + 0x006e));
	push16(rAX);
	IC(12);
	CALLF(0x467b, 0x0005, 0x1907);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_190b:;
	{ (void)alu_sub(rSI, 0xa, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x18e3);
		goto L_18e3;
	}
	IC(1);
	goto L_1912;
L_1912:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 2b26:198d: a players routine (player.cpp) (calls 1e1b:00da, 1915; calls through a pointer) */
int rw_player_198d(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x199b);
	les_bx(0x6);
	rAX = ESW(0xa0);
	les_bx(0xa);
	{ (void)alu_sub(rAX, ESW(0xa0), 0, 2, 0x8); }
	IC(5);
	if (cond(5))
		goto L_19af;
	IC(1);
	goto L_1a12;
L_19af:;
	rBX = DGW(DG_CFG_TEAM_MODE);
	{ (void)alu_sub(rBX, 0x3, 0, 2, 0x3f); }
	IC(3);
	if (cond(7))
		goto L_1a01;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	IC(2);
	{ uint16_t t = rd16(LIN(sCS, (uint16_t)(rBX + 0x1a18)));
	switch (t) {
	case 0x19bf:
		goto L_19bf;
	case 0x19c1:
		goto L_19c1;
	case 0x19da:
		goto L_19da;
	default: break;
	}
	return jump_any(0x2b26, t); }
L_19bf:;
	IC(1);
	goto L_19e3;
L_19c1:;
	les_bx(0x6);
	rAX = ESW(0x30);
	les_bx(0xa);
	{ (void)alu_sub(rAX, ESW(0x30), 0, 2, 0x3f); }
	IC(5);
	if (cond(4))
		goto L_19d6;
	rAX = 0x1;
	IC(2);
	goto L_19d8;
L_19d6:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_19d8:;
	IC(1);
	goto L_19ff;
L_19da:;
	IC(2);
	CALL_OWN(0x1915, 0x19de);
	{ (void)alu_sub(rAX, 0x1, 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_19e8;
L_19e3:;
	rAX = 0x1;
	rBP = pop16();
	IC(3);
	return retf();
L_19e8:;
	les_bx(0x6);
	rAX = ESW(0x30);
	les_bx(0xa);
	{ (void)alu_sub(rAX, ESW(0x30), 0, 2, 0x3f); }
	IC(5);
	if (cond(4))
		goto L_19fd;
	rAX = 0x1;
	IC(2);
	goto L_19ff;
L_19fd:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_19ff:;
	rBP = pop16();
	IC(2);
	return retf();
L_1a01:;
	push16(0);
	push16(0x235);
	push16(sDS);
	push16(0x5854);
	IC(5);
	CALLF(0x1e1b, 0x00da, 0x1a0f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_1a12:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 2b26:1a20: a players routine (player.cpp) (calls through a pointer) */
int rw_player_1a20(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	STACK_CHECK(6, 0x1a30);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF_PTR(0xeef8, 0x1a3a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDI = rAX;
	{ (void)alu_sub(rDI, 0x50, 0, 2, 0x3f); }
	IC(4);
	if (cond(13))
		goto L_1a47;
	IC(1);
	goto L_1ad4;
L_1a47:;
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0x3, 2, 0x0);
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + 0xdd5e))));
	rAH = (uint8_t)(0x0);
	les_bx_ds(DG_CUR_TANK);
	rAX = (uint16_t)alu_sub(rAX, ESW(TANK_RED), 0, 2, 0x0);
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0x3, 2, 0x0);
	rDL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + 0xdd5e))));
	rDH = (uint8_t)(0x0);
	les_bx_ds(DG_CUR_TANK);
	rDX = (uint16_t)alu_sub(rDX, ESW(TANK_RED), 0, 2, 0x0);
	alu_mul1(1, rDX, 2, 0x0);
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0x3, 2, 0x0);
	rDL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + 0xdd5f))));
	rDH = (uint8_t)(0x0);
	les_bx_ds(DG_CUR_TANK);
	rDX = (uint16_t)alu_sub(rDX, ESW(TANK_GREEN), 0, 2, 0x0);
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0x3, 2, 0x0);
	rBL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + 0xdd5f))));
	rBH = (uint8_t)(0x0);
	{ uint32_t A = DSA(DG_CUR_TANK); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rBX = (uint16_t)alu_sub(rBX, rd16(LIN(sES, (uint16_t)(rSI + 0x001e))), 0, 2, 0x0);
	push16(rAX);
	rAX = rDX;
	alu_mul1(1, rBX, 2, 0x0);
	rDX = pop16();
	rDX = (uint16_t)alu_add(rDX, rAX, 0, 2, 0x0);
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0x3, 2, 0x0);
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + 0xdd60))));
	rAH = (uint8_t)(0x0);
	les_bx_ds(DG_CUR_TANK);
	rAX = (uint16_t)alu_sub(rAX, ESW(TANK_BLUE), 0, 2, 0x0);
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0x3, 2, 0x0);
	rBL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + 0xdd60))));
	rBH = (uint8_t)(0x0);
	{ uint32_t A = DSA(DG_CUR_TANK); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rBX = (uint16_t)alu_sub(rBX, rd16(LIN(sES, (uint16_t)(rSI + 0x0020))), 0, 2, 0x0);
	push16(rDX);
	alu_mul1(1, rBX, 2, 0x0);
	rDX = pop16();
	rDX = (uint16_t)alu_add(rDX, rAX, 0, 2, 0x0);
	{ (void)alu_sub(rDX, 0x64, 0, 2, 0x3f); }
	IC(48);
	if (cond(15))
		goto L_1ad2;
	{ uint32_t A = DSA(0x581e); uint32_t r = alu_inc(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	IC(1);
L_1ad2:;
	IC(1);
	goto L_1ad4;
L_1ad4:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 2b26:1ad8: a players routine (player.cpp) (calls tshape_0636, menu_1a52) */
int rw_player_1ad8(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	STACK_CHECK(6, 0x1ae8);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	les_bx_ds(DG_CUR_TANK);
	rSI = ESW(0xa0);
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(TANK_RED);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	{ (void)alu_sub(rAX, rd16(LIN(sDS, (uint16_t)(rBX + 0x57e2))), 0, 2, 0x1e); }
	IC(9);
	if (cond(5))
		goto L_1b2c;
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(TANK_GREEN);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	{ (void)alu_sub(rAX, rd16(LIN(sDS, (uint16_t)(rBX + 0x57e4))), 0, 2, 0x1e); }
	IC(6);
	if (cond(5))
		goto L_1b2c;
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(TANK_BLUE);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	{ (void)alu_sub(rAX, rd16(LIN(sDS, (uint16_t)(rBX + 0x57e6))), 0, 2, 0x3f); }
	IC(6);
	if (cond(4))
		goto L_1b62;
L_1b2c:;
	rDI = 0x1;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x57e2))));
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(TANK_RED, rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x57e4))));
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(TANK_GREEN, rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x21);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x57e6))));
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(TANK_BLUE, rAX);
	IC(16);
L_1b62:;
	SET_DGW(0x581e, 0x0);
	push16(0x2b26);
	push16(0x1a20);
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(6);
	CALLF(0x3ae4, 0x0636, 0x1b7b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	(void)alu_sub(DGW(0x581e), 0xf, 0, 2, 0x38);
	IC(3);
	if (cond(14))
		goto L_1bde;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x57e2))));
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	rBX = 0xa;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(6); BAIL_RW(0x1b95); }
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(TANK_RED, rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x57e4))));
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	rBX = 0xa;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(15); BAIL_RW(0x1baf); }
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(TANK_GREEN, rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x57e6))));
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	rBX = 0xa;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(24); BAIL_RW(0x1bc9); }
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(TANK_BLUE, rAX);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x3f);
	IC(29);
	if (cond(5))
		goto L_1bdc;
	IC(1);
	CALLF(0x2124, 0x1a52, 0x1bdc);
L_1bdc:;
	IC(1);
	goto L_1be7;
L_1bde:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_1be7;
	IC(1);
	CALLF(0x2124, 0x1a52, 0x1be7);
L_1be7:;
	IC(1);
	goto L_1be9;
L_1be9:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 29c5:096e: a turn routine (play.cpp) (calls text_0b87) */
int rw_play_096e(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	STACK_CHECK(6, 0x097e);
	(void)alu_sub(DGW(DG_CFG_STATUS_BAR), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_098d;
	SET_DGW(0xea10, 0x4);
	IC(2);
	goto L_0993;
L_098d:;
	SET_DGW(0xea10, 0xb);
	IC(1);
L_0993:;
	SET_DGW(0xe9d4, 0x5);
	push16(DGW(0x220e));
	push16(DGW(0x220c));
	IC(4);
	CALLF(0x4699, 0x0b87, 0x09a6);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x8, 0, 2, 0x0);
	rSI = rAX;
	rAX = DGW(0xe9d4);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x3f);
	SET_DGW(0xe9d6, rAX);
	push16(sDS);
	push16(0x5778);
	IC(9);
	CALLF(0x4699, 0x0b87, 0x09bf);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = rAX;
	rAX = DGW(0xe9d6);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x3f);
	SET_DGW(0xe9d8, rAX);
	push16(DGW(0x2212));
	push16(DGW(0x2210));
	IC(8);
	CALLF(0x4699, 0x0b87, 0x09d9);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x8, 0, 2, 0x0);
	rSI = rAX;
	rAX = DGW(0xe9d8);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x3f);
	SET_DGW(0xe9da, rAX);
	push16(sDS);
	push16(0x577e);
	IC(9);
	CALLF(0x4699, 0x0b87, 0x09f2);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = rAX;
	rAX = DGW(0xe9da);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x3f);
	SET_DGW(0xe9dc, rAX);
	push16(sDS);
	push16(0x5783);
	IC(8);
	CALLF(0x4699, 0x0b87, 0x0a08);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = rAX;
	rAX = DGW(0xe9dc);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x0);
	SET_DGW(0xe9de, rAX);
	rAX = DGW(0xe9de);
	rAX = (uint16_t)alu_add(rAX, 0xf, 0, 2, 0x3f);
	SET_DGW(0xe9e0, rAX);
	rAX = DGW(0xe9d4);
	SET_DGW(0xe9e8, rAX);
	push16(DGW(0x2366));
	push16(DGW(0x2364));
	IC(14);
	CALLF(0x4699, 0x0b87, 0x0a34);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(rAX);
	push16(sDS);
	push16(0x5793);
	IC(5);
	CALLF(0x4699, 0x0b87, 0x0a41);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDX = pop16();
	rDX = (uint16_t)alu_add(rDX, rAX, 0, 2, 0x0);
	rSI = rDX;
	rAX = DGW(0xe9e8);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x0);
	SET_DGW(0xe9ea, rAX);
	rAX = DGW(0xe9ea);
	{ (void)alu_sub(rAX, DGW(0xe9d6), 0, 2, 0x3f); }
	IC(10);
	if (cond(13))
		goto L_0a60;
	rAX = DGW(0xe9d6);
	SET_DGW(0xe9ea, rAX);
	IC(2);
L_0a60:;
	push16(sDS);
	push16(0x5795);
	IC(3);
	CALLF(0x4699, 0x0b87, 0x0a69);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = rAX;
	rAX = DGW(0xe9ea);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x3f);
	SET_DGW(0xe9ec, rAX);
	push16(sDS);
	push16(0x579b);
	IC(8);
	CALLF(0x4699, 0x0b87, 0x0a7f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = rAX;
	rAX = DGW(0xe9ec);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x0);
	SET_DGW(0xe9ee, rAX);
	rAX = DGW(0xe9ee);
	rAX = (uint16_t)alu_add(rAX, 0x19, 0, 2, 0x3f);
	SET_DGW(0xe9f0, rAX);
	push16(sDS);
	push16(0x579f);
	IC(11);
	CALLF(0x4699, 0x0b87, 0x0a9e);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = rAX;
	rAX = DGW(0xe9f0);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x0);
	SET_DGW(0xe9f2, rAX);
	rAX = DGW(0xe9f2);
	rAX = (uint16_t)alu_add(rAX, 0x19, 0, 2, 0x0);
	SET_DGW(0xe9f4, rAX);
	rAX = DGW(0xe9f4);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x0);
	SET_DGW(0xe9f6, rAX);
	rAX = DGW(0xe9f6);
	rAX = (uint16_t)alu_add(rAX, 0x14, 0, 2, 0x3f);
	SET_DGW(0xe9f8, rAX);
	push16(sDS);
	push16(0x57a3);
	IC(17);
	CALLF(0x4699, 0x0b87, 0x0ace);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = rAX;
	rAX = DGW(0xe9f8);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x3f);
	SET_DGW(0xe9fa, rAX);
	push16(sDS);
	push16(0x57a9);
	IC(8);
	CALLF(0x4699, 0x0b87, 0x0ae4);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = rAX;
	rAX = DGW(0xe9fa);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x0);
	SET_DGW(0xe9fc, rAX);
	rAX = DGW(0xe9fc);
	rAX = (uint16_t)alu_add(rAX, 0x14, 0, 2, 0x0);
	SET_DGW(0xe9fe, rAX);
	rAX = DGW(0xe9fe);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x0);
	SET_DGW(0xea00, rAX);
	(void)alu_sub(DGW(0xef3e), 0x140, 0, 2, 0x38);
	IC(13);
	if (cond(14))
		goto L_0b2c;
	rAX = DGW(0xea00);
	rAX = (uint16_t)alu_add(rAX, 0x14, 0, 2, 0x3f);
	SET_DGW(0xea02, rAX);
	push16(sDS);
	push16(0x57ad);
	IC(6);
	CALLF(0x4699, 0x0b87, 0x0b1c);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = rAX;
	rAX = DGW(0xea02);
	rAX = (uint16_t)alu_add(rAX, 0x14, 0, 2, 0x0);
	SET_DGW(0xea04, rAX);
	IC(6);
	goto L_0b32;
L_0b2c:;
	SET_DGW(0xea02, 0x0);
	IC(1);
L_0b32:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(2);
	goto L_0b52;
L_0b36:;
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0xc, 2, 0x0);
	rAX = DGW(0x518e);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x56b0)), rAX);
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0xc, 2, 0x0);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xb, 0, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x56b4)), rAX);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(10);
L_0b52:;
	{ (void)alu_sub(rDI, 0x4, 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0b36);
		goto L_0b36;
	}
	rAX = DGW(0xe9d4);
	SET_DGW(0x56ae, rAX);
	rAX = DGW(0xe9d8);
	rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x0);
	SET_DGW(0x56b2, rAX);
	rAX = DGW(0xe9d8);
	SET_DGW(0x56ba, rAX);
	rAX = DGW(0xe9dc);
	rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x0);
	SET_DGW(0x56be, rAX);
	rAX = DGW(0xe9dc);
	SET_DGW(0x56c6, rAX);
	rAX = DGW(0xe9de);
	rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x0);
	SET_DGW(0x56ca, rAX);
	rAX = DGW(0xe9de);
	SET_DGW(0x56d2, rAX);
	rAX = DGW(0xef3c);
	SET_DGW(0x56d6, rAX);
	IC(20);
	goto L_0bb1;
L_0b92:;
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0xc, 2, 0x0);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x56b0)), rAX);
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0xc, 2, 0x0);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0x17, 0, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x56b4)), rAX);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(11);
L_0bb1:;
	{ (void)alu_sub(rDI, 0xb, 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0b92);
		goto L_0b92;
	}
	rAX = DGW(0xe9ec);
	SET_DGW(0x56de, rAX);
	rAX = DGW(0xe9f0);
	rAX = (uint16_t)alu_add(rAX, 0xfffb, 0, 2, 0x0);
	SET_DGW(0x56e2, rAX);
	rAX = 0x30;
	SET_DGW(0x56e8, rAX);
	SET_DGW(0x56e6, rAX);
	rAX = DGW(0xe9f0);
	SET_DGW(0x56ea, rAX);
	rAX = DGW(0xe9f4);
	rAX = (uint16_t)alu_add(rAX, 0xfffb, 0, 2, 0x0);
	SET_DGW(0x56ee, rAX);
	rAX = 0x19;
	SET_DGW(0x56f4, rAX);
	SET_DGW(0x56f2, rAX);
	rAX = DGW(0xe9f4);
	SET_DGW(0x56f6, rAX);
	rAX = DGW(0xe9f8);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	SET_DGW(0x56fa, rAX);
	rAX = 0x1f;
	SET_DGW(0x5700, rAX);
	SET_DGW(0x56fe, rAX);
	rAX = DGW(0xe9f8);
	SET_DGW(0x5702, rAX);
	rAX = DGW(0xe9fa);
	rAX = (uint16_t)alu_add(rAX, 0xfffb, 0, 2, 0x0);
	SET_DGW(0x5706, rAX);
	rAX = 0x12;
	SET_DGW(0x570c, rAX);
	SET_DGW(0x570a, rAX);
	rAX = DGW(0xe9fa);
	SET_DGW(0x570e, rAX);
	rAX = DGW(0xe9fe);
	rAX = (uint16_t)alu_add(rAX, 0xfffb, 0, 2, 0x0);
	SET_DGW(0x5712, rAX);
	rAX = 0x22;
	SET_DGW(0x5718, rAX);
	SET_DGW(0x5716, rAX);
	rAX = DGW(0xea02);
	SET_DGW(0x571a, rAX);
	rAX = DGW(0xea04);
	rAX = (uint16_t)alu_add(rAX, 0x14, 0, 2, 0x0);
	SET_DGW(0x571e, rAX);
	rAX = 0x21;
	SET_DGW(0x5724, rAX);
	SET_DGW(0x5722, rAX);
	rAX = DGW(0xe9fe);
	SET_DGW(0x5726, rAX);
	rAX = DGW(0xea00);
	rAX = (uint16_t)alu_add(rAX, 0xf, 0, 2, 0x3f);
	SET_DGW(0x572a, rAX);
	rAX = 0xc;
	SET_DGW(0x5724, rAX);
	SET_DGW(0x572e, rAX);
	IC(57);
	goto L_0c5e;
L_0c5e:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 29c5:0c62: a turn routine (play.cpp) (calls 3fb1:028f, crt_5754, text_0684, 467b:0005, 2081:00c7, player_0d78 and more; calls through a pointer) */
int rw_play_0c62(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x0c71);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_DGW(0x5184, rDX);
	SET_DGW(DG_CUR_TANK, rAX);
	les_bx_ds(DG_CUR_TANK);
	rDX = ESW(0xc8);
	rAX = ESW(0xc6);
	SET_DGW(0xe1e0, rDX);
	SET_DGW(0xe1de, rAX);
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(sES);
	{ uint32_t A = DSA(DG_CUR_TANK); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rAX = (uint16_t)(rd16(LIN(sES, (uint16_t)(rSI + 0x0016))));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	sES = pop16();
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x38); }
	IC(19);
	if (cond(15))
		goto L_0cba;
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(0x16, 0x0);
	IC(2);
L_0cba:;
	les_bx(0x6);
	rAX = ESW(0x16);
	SET_DGW(0xe344, rAX);
	push16(DGW(0xef28));
	IC(4);
	if (unlikely(hal_on) && hal_run(HAL_big_status_top))
		goto L_0ccb;
	rAX = DGW(0xef40);
	IC(1);
L_0ccb:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_status_top);
	rAX = (uint16_t)alu_add(rAX, 0xfff8, 0, 2, 0x0);
	push16(rAX);
	IC(2);
	if (unlikely(hal_on) && hal_run(HAL_big_status_w))
		goto L_0cd2;
	rAX = DGW(0xef3e);
	IC(1);
L_0cd2:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_status_w);
	rAX = (uint16_t)alu_add(rAX, 0xfffb, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0x518e));
	push16(0x5);
	IC(5);
	CALLF_PTR(0xef14, 0x0ce0);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(DGW(0xef22));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x0cec);
	rCX = pop16();
	push16(DGW(0x220e));
	push16(DGW(0x220c));
	push16(sDS);
	push16(0x57b2);
	push16(sDS);
	push16(0xe05e);
	IC(8);
	CALLF(0x0110, 0x5754, 0x0d02);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(sDS);
	push16(0xe05e);
	push16(DGW(0x518e));
	push16(DGW(0xe9d4));
	IC(6);
	CALLF(0x4699, 0x0684, 0x0d16);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	les_bx(0x6);
	push16(ESW(TANK_POWER));
	push16(sDS);
	push16(0x57b6);
	push16(sDS);
	push16(0xe05e);
	IC(8);
	CALLF(0x0110, 0x5754, 0x0d2e);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(sDS);
	push16(0xe05e);
	push16(DGW(0x518e));
	push16(DGW(0xe9d6));
	IC(6);
	CALLF(0x4699, 0x0684, 0x0d42);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0x2212));
	push16(DGW(0x2210));
	push16(sDS);
	push16(0x57ba);
	push16(sDS);
	push16(0xe05e);
	IC(8);
	CALLF(0x0110, 0x5754, 0x0d5a);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(sDS);
	push16(0xe05e);
	push16(DGW(0x518e));
	push16(DGW(0xe9d8));
	IC(6);
	CALLF(0x4699, 0x0684, 0x0d6e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	les_bx(0x6);
	push16(ESW(TANK_ANGLE));
	push16(sDS);
	push16(0x57be);
	push16(sDS);
	push16(0xe05e);
	IC(8);
	CALLF(0x0110, 0x5754, 0x0d86);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(sDS);
	push16(0xe05e);
	push16(DGW(0x518e));
	push16(DGW(0xe9da));
	IC(6);
	CALLF(0x4699, 0x0684, 0x0d9a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0xa3);
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x0da5);
	rCX = pop16();
	les_bx(0x6);
	push16(ESW(TANK_BLUE));
	les_bx(0x6);
	push16(ESW(TANK_GREEN));
	les_bx(0x6);
	push16(ESW(TANK_RED));
	push16(0xa3);
	IC(9);
	CALLF(0x467b, 0x0005, 0x0dc3);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	les_bx(0x6);
	push16(ESW(0xb8));
	push16(ESW(TANK_NAME));
	push16(DGW(0x518e));
	push16(DGW(0xe9dc));
	IC(7);
	CALLF(0x4699, 0x0684, 0x0de0);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xef22));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x0dec);
	rCX = pop16();
	push16(DGW(0xef22));
	push16(DGW(0xe344));
	push16(DGW(0x518e));
	push16(DGW(0xe9de));
	IC(6);
	CALLF(0x2081, 0x00c7, 0x0e02);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	(void)alu_sub(DGW(0xe344), 0x0, 0, 2, 0x1e);
	IC(3);
	if (cond(5))
		goto L_0e2d;
	rBX = DGW(0xe344);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x21);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x11f8)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x11f6)))));
	push16(sDS);
	push16(0x57c2);
	push16(sDS);
	push16(0xe05e);
	IC(9);
	CALLF(0x0110, 0x5754, 0x0e28);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	IC(2);
	goto L_0e5e;
L_0e2d:;
	rBX = DGW(0xe344);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x11f8)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x11f6)))));
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xe344);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	push16(sDS);
	push16(0x57c5);
	push16(sDS);
	push16(0xe05e);
	IC(15);
	CALLF(0x0110, 0x5754, 0x0e5b);
	rSP = (uint16_t)alu_add(rSP, 0xe, 0, 2, 0x3f);
	IC(1);
L_0e5e:;
	push16(sDS);
	push16(0xe05e);
	push16(DGW(0x518e));
	push16(DGW(0xe9e0));
	IC(5);
	CALLF(0x4699, 0x0684, 0x0e6f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_STATUS_BAR), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0e7c;
	IC(1);
	goto L_0fd5;
L_0e7c:;
	push16(DGW(0xef22));
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x0e85);
	rCX = pop16();
	push16(DGW(0x2366));
	push16(DGW(0x2364));
	push16(sDS);
	push16(0x57cc);
	push16(sDS);
	push16(0xe05e);
	IC(8);
	CALLF(0x0110, 0x5754, 0x0e9b);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	push16(sDS);
	push16(0xe05e);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xe9e8));
	IC(8);
	CALLF(0x4699, 0x0684, 0x0eb2);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALLF(0x2b26, 0x0d78, 0x0ec0);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALLF(0x3823, 0x036b, 0x0ece);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd554);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	push16(sDS);
	push16(0x57d0);
	push16(sDS);
	push16(0xe05e);
	IC(12);
	CALLF(0x0110, 0x5754, 0x0ef0);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd554);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(8);
	if (cond(14))
		goto L_0f0e;
	push16(DGW(0xef22));
	IC(2);
	goto L_0f12;
L_0f0e:;
	push16(DGW(0xef24));
	IC(1);
L_0f12:;
	IC(1);
	CALLF(0x3fb1, 0x028f, 0x0f17);
	rCX = pop16();
	push16(sDS);
	push16(0xe05e);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xe9f0));
	IC(8);
	CALLF(0x4699, 0x0684, 0x0f2c);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALLF(0x3823, 0x032e, 0x0f3a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALLF(0x3823, 0x0000, 0x0f48);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALLF(0x3823, 0x0164, 0x0f56);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd566);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(8);
	if (cond(14))
		goto L_0f74;
	push16(DGW(0xef22));
	IC(2);
	goto L_0f78;
L_0f74:;
	push16(DGW(0xef24));
	IC(1);
L_0f78:;
	IC(1);
	CALLF(0x3fb1, 0x028f, 0x0f7d);
	rCX = pop16();
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd566);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	push16(sDS);
	push16(0x57d4);
	push16(sDS);
	push16(0xe05e);
	IC(12);
	CALLF(0x0110, 0x5754, 0x0f9d);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	push16(sDS);
	push16(0xe05e);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xe9fe));
	IC(8);
	CALLF(0x4699, 0x0684, 0x0fb4);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALLF(0x3823, 0x0229, 0x0fc2);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(0);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALLF(0x3823, 0x0265, 0x0fd2);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_0fd5:;
	(void)alu_sub(DGW(0x5144), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0fdc;
L_0fdc:;
	IC(1);
	goto L_0fde;
L_0fde:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 29c5:1102: a turn routine (play.cpp) (calls comment_0361, player_14e9, round_02f2, wind_draw, sfx_0078, sfx_0238 and more) */
int rw_play_1102(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x1111);
	(void)alu_sub(DGW(DG_CFG_TALKING_TANKS), 0x1, 0, 2, 0x3f);
	IC(2);
	if (cond(15))
		goto L_1123;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0022)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_1133;
L_1123:;
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(3);
	CALLF(0x1254, 0x0361, 0x1130);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_1133:;
	(void)alu_sub(DGW(0xe344), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_114d;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xe344);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_dec(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(6);
L_114d:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x002a)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(3);
	if (cond(4))
		goto L_1193;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd566);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_dec(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd566);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x38); }
	IC(13);
	if (cond(15))
		goto L_118b;
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(0x2a, 0x0);
	IC(2);
L_118b:;
	SET_DGW(0x1c76, 0x1);
	IC(2);
	goto L_1199;
L_1193:;
	SET_DGW(0x1c76, 0x0);
	IC(1);
L_1199:;
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(0x9a);
	SET_DGW(0xe4ee, rAX);
	rAX = DGW(0xe4ee);
	{ (void)alu_sub(rAX, DGW(0xd548), 0, 2, 0x3f); }
	IC(6);
	if (cond(4))
		goto L_11c8;
	(void)alu_sub(DGW(DG_CFG_DIE_COMMENTS), 0x2, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_11b9;
	IC(2);
	CALL_OWN(0x0fe1, 0x11b9);
L_11b9:;
	rAX = DGW(0xe4ee);
	{ (void)alu_sub(rAX, DGW(0xd54c), 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_11c8;
	rAX = DGW(0xd548);
	SET_DGW(0xe4ee, rAX);
	IC(2);
L_11c8:;
	push16(DGW(0xd548));
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(4);
	CALLF(0x2b26, 0x14e9, 0x11d9);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0094)); (void)alu_sub(rd16(A), 0x1, 0, 2, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_11f3;
	les_bx_ds(DG_CUR_TANK);
	push16(ESW(TANK_ANGLE));
	IC(3);
	goto L_1200;
L_11f3:;
	les_bx_ds(DG_CUR_TANK);
	rAX = 0xb4;
	rAX = (uint16_t)alu_sub(rAX, ESW(TANK_ANGLE), 0, 2, 0x3f);
	push16(rAX);
	IC(4);
L_1200:;
	les_bx_ds(DG_CUR_TANK);
	push16(ESW(TANK_POWER));
	les_bx_ds(DG_CUR_TANK);
	push16(ESW(0x14));
	les_bx_ds(DG_CUR_TANK);
	push16(ESW(0x12));
	IC(7);
	CALLF(0x1b5a, 0x02f2, 0x121e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(sES);
	{ uint32_t A = DSA(DG_CUR_TANK); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rAX = (uint16_t)(rd16(LIN(sES, (uint16_t)(rSI + 0x0016))));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	sES = pop16();
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x38); }
	IC(11);
	if (cond(15))
		goto L_1262;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(sES);
	{ uint32_t A = DSA(DG_CUR_TANK); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rAX = (uint16_t)(rd16(LIN(sES, (uint16_t)(rSI + 0x0016))));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	sES = pop16();
	wr16(LIN(sES, rBX), 0x0);
	push16(0);
	IC(13);
	CALL_OWN(0x145b, 0x1261);
	rCX = pop16();
	IC(1);
L_1262:;
	(void)alu_sub(DGW(DG_CFG_DIE_COMMENTS), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_126e;
	IC(1);
	CALLF(0x234a, 0x017d, 0x126e);
L_126e:;
	(void)alu_sub(DGW(DG_CFG_DIE_COMMENTS), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_1293;
	(void)alu_sub(DGW(DG_CFG_SUSPEND_DIRT), 0x64, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_1293;
	push16(0x10);
	les_bx_ds(DG_CUR_TANK);
	push16(ESW(0xe));
	IC(4);
	CALLF(0x173c, 0x0078, 0x128b);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	CALLF(0x173c, 0x0238, 0x1293);
L_1293:;
	IC(1);
	goto L_1295;
L_1295:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 29c5:1298: a turn routine (play.cpp) (calls 3fb1:028f, crt_5754, text_0684, 2081:00c7; calls through a pointer) */
int rw_play_1298(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x12a6);
	(void)alu_sub(DGW(DG_CFG_DIE_COMMENTS), 0x1, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_12b0;
	IC(1);
	goto L_135b;
L_12b0:;
	push16(DGW(0xef28));
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xb, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xef3e);
	rAX = (uint16_t)alu_add(rAX, 0xfffb, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0x518e));
	push16(DGW(0xe9de));
	IC(10);
	CALLF_PTR(0xef14, 0x12ce);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(DGW(0xef22));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x12da);
	rCX = pop16();
	(void)alu_sub(DGW(0xe344), 0x0, 0, 2, 0x1e);
	IC(3);
	if (cond(5))
		goto L_1303;
	rBX = DGW(0xe344);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x21);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x11f8)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x11f6)))));
	push16(sDS);
	push16(0x57d8);
	push16(sDS);
	push16(0xe05e);
	IC(9);
	CALLF(0x0110, 0x5754, 0x12fe);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	IC(2);
	goto L_1335;
L_1303:;
	rBX = DGW(0xe344);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x11f8)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x11f6)))));
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xe344);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	push16(sDS);
	push16(0x57db);
	push16(sDS);
	push16(0xe05e);
	IC(15);
	CALLF(0x0110, 0x5754, 0x1332);
	rSP = (uint16_t)alu_add(rSP, 0xe, 0, 2, 0x3f);
	IC(1);
L_1335:;
	push16(sDS);
	push16(0xe05e);
	push16(DGW(0x518e));
	push16(DGW(0xe9e0));
	IC(5);
	CALLF(0x4699, 0x0684, 0x1346);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xef22));
	push16(DGW(0xe344));
	push16(DGW(0x518e));
	push16(DGW(0xe9de));
	IC(6);
	goto L_13b6;
L_135b:;
	push16(DGW(0xef28));
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xb, 0, 2, 0x0);
	push16(rAX);
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(0xa0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rAX = (uint16_t)alu_imul(rAX, 0xb, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xe9da), 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	push16(rAX);
	push16(DGW(0x518e));
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(0xa0);
	rAX = (uint16_t)alu_imul(rAX, 0xb, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xe9da), 0, 2, 0x3f);
	push16(rAX);
	IC(18);
	CALLF_PTR(0xef14, 0x1392);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	les_bx_ds(DG_CUR_TANK);
	push16(ESW(0x1a));
	push16(DGW(0xe344));
	push16(DGW(0x518e));
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(0xa0);
	rAX = (uint16_t)alu_imul(rAX, 0xb, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xe9da), 0, 2, 0x3f);
	push16(rAX);
	IC(10);
L_13b6:;
	IC(1);
	CALLF(0x2081, 0x00c7, 0x13bb);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 29c5:13c0: a turn routine (play.cpp) (calls 4681:0007, play_1298) */
int rw_play_13c0(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x13cf);
L_13cf:;
	les_bx_ds(DG_CUR_TANK);
	rAX = BPW(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0016)); uint32_t r = alu_add(rd16(A), rAX, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(0x16);
	{ (void)alu_sub(rAX, DGW(0xe4f0), 0, 2, 0x8); }
	IC(7);
	if (cond(5))
		goto L_13f4;
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(0x16, 0x0);
	IC(3);
	goto L_140b;
L_13f4:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0016)); (void)alu_sub(rd16(A), 0xffff, 0, 2, 0x8); }
	IC(3);
	if (cond(5))
		goto L_140b;
	les_bx_ds(DG_CUR_TANK);
	rAX = DGW(0xe4f0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	SET_ESW(0x16, rAX);
	IC(4);
L_140b:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(sES);
	{ uint32_t A = DSA(DG_CUR_TANK); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rAX = (uint16_t)(rd16(LIN(sES, (uint16_t)(rSI + 0x0016))));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	sES = pop16();
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(10);
	if (cond(4)) {
		LOOP(0x13cf);
		goto L_13cf;
	}
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(0x16);
	{ (void)alu_sub(rAX, DGW(0xe344), 0, 2, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_1458;
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(0x16);
	SET_DGW(0xe344, rAX);
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x1, 0, 2, 0x3f);
	IC(5);
	if (cond(5))
		goto L_1454;
	push16(0x64);
	push16(0x14);
	IC(3);
	CALLF(0x4681, 0x0007, 0x1451);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_1454:;
	IC(2);
	CALL_OWN(0x1298, 0x1458);
L_1458:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 29c5:145b: a turn routine (play.cpp) (calls 4681:0007, play_145b, play_1298) */
int rw_play_145b(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	rSI = BPW(0x6);
	STACK_CHECK(6, 0x146d);
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(7);
	if (cond(15))
		goto L_14ca;
	push16(0x28);
	push16(0xc8);
	IC(3);
	CALLF(0x4681, 0x0007, 0x148c);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xe344);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(8);
	if (cond(15))
		goto L_14c8;
	(void)alu_sub(DGW(0xe344), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_14c1;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xe344);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	wr16(LIN(sES, rBX), 0x63);
	IC(6);
L_14c1:;
	push16(0);
	IC(3);
	CALL_OWN(0x145b, 0x14c7);
	rCX = pop16();
	IC(1);
L_14c8:;
	IC(1);
	goto L_1502;
L_14ca:;
	SET_DGW(0xe344, rSI);
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(0x16);
	{ (void)alu_sub(rAX, DGW(0xe344), 0, 2, 0x3f); }
	IC(5);
	if (cond(5))
		goto L_14de;
	IC(1);
	goto L_1502;
L_14de:;
	les_bx_ds(DG_CUR_TANK);
	rAX = DGW(0xe344);
	SET_ESW(0x16, rAX);
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x1, 0, 2, 0x3f);
	IC(5);
	if (cond(5))
		goto L_14fc;
	push16(0x64);
	push16(0x14);
	IC(3);
	CALLF(0x4681, 0x0007, 0x14f9);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_14fc:;
	IC(2);
	CALL_OWN(0x1298, 0x1500);
	IC(1);
	goto L_1502;
L_1502:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 32a1:0004: a shields routine (shields.cpp) (no calls) */
int rw_shield_0004(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0012);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0096)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x38); }
	IC(3);
	if (cond(14))
		goto L_002e;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00c6)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xc);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) & (uint32_t)(0x6), 2, 0x3f);
	rBP = pop16();
	IC(6);
	return retf();
L_002e:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 32a1:0034: a shields routine (shields.cpp) (calls set_colour, 31a8:0308, 4681:0007, 467b:0005, tank_091b, sfx_0078 and more) */
int rw_shield_0034(void)
{
	enter(0x4);
	push16(rSI);
	push16(rDI);
	rSI = BPW(0xa);
	STACK_CHECK(6, 0x0048);
	SET_BPW(-0x2, 0x0);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0096)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_005c;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0061;
L_005c:;
	rAX = rSI;
	IC(2);
	goto L_025e;
L_0061:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0096)); (void)alu_sub(rd16(A), rSI, 0, 2, 0x38); }
	IC(3);
	if (cond(15))
		goto L_006e;
	IC(1);
	goto L_0111;
L_006e:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0096)); uint32_t r = alu_sub(rd16(A), rSI, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	push16(0x1);
	les_bx(0x6);
	rAX = ESW(0x96);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00c6)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	alu_mul1(1, ESW(0xa), 2, 0x0);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00c6)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, ESW(0x2), 2))) { IC(11); BAIL_RW(0x0095); }
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x96);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00c6)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	alu_mul1(1, ESW(0x8), 2, 0x0);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00c6)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, ESW(0x2), 2))) { IC(21); BAIL_RW(0x00b7); }
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x96);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00c6)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	alu_mul1(1, ESW(0x6), 2, 0x0);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00c6)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, ESW(0x2), 2))) { IC(31); BAIL_RW(0x00d9); }
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x1a);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	IC(38);
	CALLF(0x33d2, 0x0a26, 0x00ee);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(0x1);
	rAX = rSI;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	push16(rDX);
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(11);
	CALLF(0x31a8, 0x0308, 0x010b);
	rSP = (uint16_t)alu_add(rSP, 0xe, 0, 2, 0x0);
	IC(2);
	goto L_023d;
L_0111:;
	les_bx(0x6);
	rAX = rSI;
	rAX = (uint16_t)alu_sub(rAX, ESW(0x96), 0, 2, 0x3f);
	SET_BPW(-0x2, rAX);
	push16(0x1);
	les_bx(0x6);
	rAX = ESW(0x96);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	push16(rDX);
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(15);
	CALLF(0x31a8, 0x0308, 0x013e);
	rSP = (uint16_t)alu_add(rSP, 0xe, 0, 2, 0x0);
	push16(0x1);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00c6)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0xa));
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00c6)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x8));
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00c6)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x6));
	les_bx(0x6);
	rAX = ESW(0x1a);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	IC(16);
	CALLF(0x33d2, 0x0a26, 0x0177);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	SET_BPW(-0x4, 0x1770);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(4);
	goto L_01f6;
L_0183:;
	push16(0x14);
	push16(BPW(-0x4));
	IC(3);
	CALLF(0x4681, 0x0007, 0x018d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_sub(rds16(A), 0x64, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00c6)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xa);
	rDX = 0x3c;
	rDX = (uint16_t)alu_sub(rDX, rDI, 0, 2, 0x0);
	alu_mul1(1, rDX, 2, 0x0);
	rBX = 0x3c;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(10); BAIL_RW(0x01ab); }
	push16(rAX);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00c6)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x8);
	rDX = 0x3c;
	rDX = (uint16_t)alu_sub(rDX, rDI, 0, 2, 0x0);
	alu_mul1(1, rDX, 2, 0x0);
	rBX = 0x3c;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(20); BAIL_RW(0x01c5); }
	push16(rAX);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00c6)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x6);
	rDX = 0x3c;
	rDX = (uint16_t)alu_sub(rDX, rDI, 0, 2, 0x0);
	alu_mul1(1, rDX, 2, 0x0);
	rBX = 0x3c;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(30); BAIL_RW(0x01df); }
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x1a);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	IC(37);
	CALLF(0x467b, 0x0005, 0x01f2);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(2);
L_01f6:;
	{ (void)alu_sub(rDI, 0x32, 0, 2, 0x3f); }
	IC(2);
	if (cond(14)) {
		LOOP(0x0183);
		goto L_0183;
	}
	push16(0xa);
	push16(0x3e8);
	IC(3);
	CALLF(0x4681, 0x0007, 0x0205);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(0x1);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALLF(0x3a22, 0x091b, 0x0215);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	les_bx(0x6);
	SET_ESW(0x96, 0x0);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00c6)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x4));
	les_bx(0x6);
	push16(ESW(0xe));
	IC(9);
	CALLF(0x173c, 0x0078, 0x023a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_023d:;
	(void)alu_sub(DGW(DG_CFG_DIE_COMMENTS), 0x1, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0259;
	(void)alu_sub(DGW(DG_CFG_STATUS_BAR), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0259;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x3359, 0x06b4, 0x0256);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_0259:;
	rAX = BPW(-0x2);
	IC(2);
	goto L_025e;
L_025e:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 32a1:0339: a shields routine (shields.cpp) (calls through a pointer) */
int rw_shield_0339(void)
{
	enter(0x2);
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(7, 0x0350);
	{ (void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x3f); }
	IC(2);
	if (cond(12))
		goto L_0368;
	{ (void)alu_sub(rSI, DGW(0xef3c), 0, 2, 0x3f); }
	IC(2);
	if (cond(15))
		goto L_0368;
	{ (void)alu_sub(rDI, DGW(0xef40), 0, 2, 0x3f); }
	IC(2);
	if (cond(12))
		goto L_0368;
	{ (void)alu_sub(rDI, DGW(0xef38), 0, 2, 0x3f); }
	IC(2);
	if (cond(14))
		goto L_036a;
L_0368:;
	IC(1);
	goto L_03d0;
L_036a:;
	rAX = DGW(0xec7c);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0xec7e)), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_039c;
	les_bx_ds(0xec7c);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), rSI, 0, 2, 0x3f); }
	IC(3);
	if (cond(15))
		goto L_039c;
	les_bx_ds(0xec7c);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0004)); (void)alu_sub(rd16(A), rSI, 0, 2, 0x3f); }
	IC(3);
	if (cond(12))
		goto L_039c;
	les_bx_ds(0xec7c);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); (void)alu_sub(rd16(A), rDI, 0, 2, 0x3f); }
	IC(3);
	if (cond(15))
		goto L_039c;
	les_bx_ds(0xec7c);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0006)); (void)alu_sub(rd16(A), rDI, 0, 2, 0x3f); }
	IC(3);
	if (cond(12))
		goto L_039c;
	IC(1);
	goto L_03d0;
L_039c:;
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF_PTR(0xeef8, 0x03a2);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	(void)alu_sub(BPW(-0x2), 0x50, 0, 2, 0x30);
	IC(4);
	if (cond(12))
		goto L_03b9;
	(void)alu_sub(BPW(-0x2), 0x68, 0, 2, 0x38);
	IC(2);
	if (cond(15))
		goto L_03b9;
	rAX = 0x1;
	IC(2);
	goto L_03bb;
L_03b9:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_03bb:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_03c1;
	IC(1);
	goto L_03d0;
L_03c1:;
	push16(DGW(0xec80));
	push16(rDI);
	push16(rSI);
	IC(4);
	CALLF_PTR(0xeef4, 0x03cb);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(2);
	goto L_03d0;
L_03d0:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 32a1:0455: a shields routine (shields.cpp) (calls 1e1b:00da, 3f70:000d, tank_09a9, 18b8:1131, 467b:0005, 4681:0007 and more) */
int rw_shield_0455(void)
{
	enter(0x4);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0466);
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0xc)), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0470;
	IC(1);
	goto L_0481;
L_0470:;
	push16(0);
	push16(0x89);
	push16(sDS);
	push16(0x61e6);
	IC(5);
	CALLF(0x1e1b, 0x00da, 0x047e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_0481:;
	rAX = BPW(0xe);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x10)), 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_04ac;
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	{ (void)alu_sub(rDX, DGW(0x5184), 0, 2, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_049b;
	{ (void)alu_sub(rAX, DGW(DG_CUR_TANK), 0, 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_04ac;
L_049b:;
	push16(0);
	push16(0x8c);
	push16(sDS);
	push16(0x61f2);
	IC(5);
	CALLF(0x1e1b, 0x00da, 0x04a9);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_04ac:;
	rDX = BPW(0x10);
	rAX = BPW(0xe);
	SET_DGW(0xec7e, rDX);
	SET_DGW(0xec7c, rAX);
	les_bx(0x6);
	rAX = ESW(0x1a);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x0);
	SET_DGW(0xec80, rAX);
	les_bx(0xa);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x000e)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x30); }
	IC(11);
	if (cond(12))
		goto L_0531;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(sES);
	{ uint32_t A = SSA(rBP + 0xa); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rAX = (uint16_t)(rd16(LIN(sES, (uint16_t)(rSI + 0x000e))));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	sES = pop16();
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x1, 0, 2, 0x3f); }
	IC(10);
	if (cond(13))
		goto L_04ee;
	IC(1);
	goto L_0688;
L_04ee:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(sES);
	{ uint32_t A = SSA(rBP + 0xa); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rAX = (uint16_t)(rd16(LIN(sES, (uint16_t)(rSI + 0x000e))));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	sES = pop16();
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_dec(rd16(A), 2, 0x1e); wr16(A, (uint16_t)(r)); }
	les_bx(0xa);
	rBX = ESW(0xe);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x21);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x11f8)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x11f6)))));
	les_bx(0x6);
	push16(ESW(0xb8));
	push16(ESW(0xb6));
	push16(sDS);
	push16(0x61fe);
	IC(20);
	CALLF(0x3f70, 0x000d, 0x052e);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	IC(1);
L_0531:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0096)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x38); }
	IC(3);
	if (cond(14))
		goto L_0579;
	les_bx(0x6);
	rDX = ESW(0xc8);
	rAX = ESW(0xc6);
	{ (void)alu_sub(rDX, BPW(0xc), 0, 2, 0x3f); }
	IC(5);
	if (cond(5))
		goto L_0553;
	{ (void)alu_sub(rAX, BPW(0xa), 0, 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_0579;
L_0553:;
	push16(0x32a1);
	push16(0x3d4);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALLF(0x3a22, 0x09a9, 0x0564);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0);
	IC(3);
	CALLF(0x18b8, 0x1131, 0x056e);
	rCX = pop16();
	les_bx(0x6);
	SET_ESW(0x96, 0x0);
	IC(3);
L_0579:;
	les_bx(0x6);
	rDX = BPW(0xc);
	rAX = BPW(0xa);
	SET_ESW(0xc8, rDX);
	SET_ESW(0xc6, rAX);
	les_bx(0xa);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x000e)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x30); }
	IC(8);
	if (cond(13))
		goto L_0599;
	IC(1);
	goto L_066a;
L_0599:;
	les_bx(0xa);
	rAX = ESW(0x2);
	les_bx(0x6);
	SET_ESW(0x96, rAX);
	SET_BPW(-0x4, 0x3e8);
	push16(0);
	push16(0);
	push16(0);
	les_bx(0x6);
	rAX = ESW(0x1a);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	IC(13);
	CALLF(0x467b, 0x0005, 0x05c3);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x32a1);
	push16(0x339);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(6);
	CALLF(0x3a22, 0x09a9, 0x05d7);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	SET_BPW(-0x2, 0x0);
	IC(3);
	goto L_0661;
L_05e2:;
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	push16(rAX);
	IC(4);
	CALLF(0x18b8, 0x1131, 0x05ed);
	rCX = pop16();
	push16(0x14);
	push16(BPW(-0x4));
	IC(4);
	CALLF(0x4681, 0x0007, 0x05f8);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_add(rds16(A), 0x64, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_imul(rAX, 0x3f, 2, 0x0);
	rBX = 0x32;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(6); BAIL_RW(0x0609); }
	rDI = rAX;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x30);
	IC(10);
	if (cond(13))
		goto L_0613;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(1);
L_0613:;
	{ (void)alu_sub(rDI, 0x3f, 0, 2, 0x38); }
	IC(2);
	if (cond(14))
		goto L_061b;
	rDI = 0x3f;
	IC(1);
L_061b:;
	les_bx(0xa);
	rAX = ESW(0xa);
	alu_mul1(1, rDI, 2, 0x0);
	rBX = 0x3f;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(5); BAIL_RW(0x0628); }
	push16(rAX);
	les_bx(0xa);
	rAX = ESW(0x8);
	alu_mul1(1, rDI, 2, 0x0);
	rBX = 0x3f;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(12); BAIL_RW(0x0638); }
	push16(rAX);
	les_bx(0xa);
	rAX = ESW(0x6);
	alu_mul1(1, rDI, 2, 0x0);
	rBX = 0x3f;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(19); BAIL_RW(0x0648); }
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x1a);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	IC(26);
	CALLF(0x467b, 0x0005, 0x065b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(2);
L_0661:;
	(void)alu_sub(BPW(-0x2), 0x32, 0, 2, 0x38);
	IC(2);
	if (cond(15))
		goto L_066a;
	IC(1);
	LOOP(0x05e2);
	goto L_05e2;
L_066a:;
	(void)alu_sub(DGW(0x5108), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0686;
	(void)alu_sub(DGW(DG_CFG_STATUS_BAR), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0686;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x3823, 0x0000, 0x0683);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_0686:;
	IC(1);
	goto L_0688;
L_0688:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 32a1:068c: a shields routine (shields.cpp) (calls through a pointer) */
int rw_shield_068c(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rDI = BPW(0x6);
	rSI = BPW(0x8);
	STACK_CHECK(8, 0x06a2);
	{ (void)alu_sub(rSI, DGW(0xec82), 0, 2, 0x3f); }
	IC(2);
	if (cond(14))
		goto L_06c4;
	push16(rSI);
	push16(rDI);
	IC(3);
	CALLF_PTR(0xeef8, 0x06ae);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, DGW(0xec84), 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_06c4;
	push16(DGW(0xec86));
	push16(rSI);
	push16(rDI);
	IC(4);
	CALLF_PTR(0xeef4, 0x06c1);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(1);
L_06c4:;
	IC(1);
	goto L_06c6;
L_06c6:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 32a1:06ca: a shields routine (shields.cpp) (calls 467b:0005, tank_09a9) */
int rw_shield_06ca(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x06d8);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0096)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_06e5;
	rBP = pop16();
	IC(2);
	return retf();
L_06e5:;
	les_bx(0x6);
	rAX = ESW(0x10);
	SET_DGW(0xec82, rAX);
	les_bx(0x6);
	rAX = ESW(0x1a);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x0);
	SET_DGW(0xec84, rAX);
	les_bx(0x6);
	rAX = ESW(0xa0);
	rAX = (uint16_t)alu_add(rAX, 0xc8, 0, 2, 0x0);
	SET_DGW(0xec86, rAX);
	les_bx(0x6);
	rAX = ESW(0x96);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00c6)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	alu_mul1(1, ESW(0xa), 2, 0x0);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00c6)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, ESW(0x2), 2))) { IC(19); BAIL_RW(0x0727); }
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x96);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00c6)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	alu_mul1(1, ESW(0x8), 2, 0x0);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00c6)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, ESW(0x2), 2))) { IC(29); BAIL_RW(0x0749); }
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x96);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00c6)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	alu_mul1(1, ESW(0x6), 2, 0x0);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00c6)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, ESW(0x2), 2))) { IC(39); BAIL_RW(0x076b); }
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0xa0);
	rAX = (uint16_t)alu_add(rAX, 0xc8, 0, 2, 0x3f);
	push16(rAX);
	IC(46);
	CALLF(0x467b, 0x0005, 0x0781);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x32a1);
	push16(0x68c);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(6);
	CALLF(0x3a22, 0x09a9, 0x0795);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 1386:000d: a small tank helper (calls through a pointer) */
int rw_tankui_000d(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(8, 0x0023);
	{ (void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x30); }
	IC(2);
	if (cond(12))
		goto L_002f;
	{ (void)alu_sub(rSI, DGW(0xef3c), 0, 2, 0x38); }
	IC(2);
	if (cond(14))
		goto L_0031;
L_002f:;
	IC(1);
	goto L_004d;
L_0031:;
	{ (void)alu_sub(rDI, DGW(0xef40), 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_0039;
	IC(1);
	goto L_004d;
L_0039:;
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF_PTR(0xeef8, 0x003f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x69, 0, 2, 0x1); }
	IC(3);
	if (cond(3))
		goto L_0051;
	SET_DGW(0xcc9a, 0x1);
	IC(1);
L_004d:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_005a;
L_0051:;
	{ uint32_t A = DSA(0xcc9c); uint32_t r = alu_inc(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	rAX = 0x1;
	IC(3);
	goto L_005a;
L_005a:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 1386:005e: a small tank helper (calls path_follow) */
int rw_tankui_005e(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x006c);
	SET_DGW(0xcc9a, 0xffff);
	SET_DGW(0xcc9c, 0x0);
	push16(0x1386);
	push16(0xd);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(9);
	CALLF(0x182b, 0x0733, 0x008f);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	(void)alu_sub(DGW(0xcc9a), 0xffff, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_009e;
	rAX = 0xffff;
	IC(2);
	goto L_00a1;
L_009e:;
	rAX = DGW(0xcc9c);
	IC(1);
L_00a1:;
	rBP = pop16();
	IC(2);
	return retf();
}

/* 1386:00a5: a small tank helper (calls tank_0ad4, sin, ftol, cos, tankui_005e; floating point) */
int rw_tankui_00a5(void)
{
	enter(0x12);
	STACK_CHECK(3, 0x00b4);
	IC(1);
	CALLF(0x3a22, 0x0ad4, 0x00b9);
	SET_BPW(-0xa, rAX);
	x87_fild_m16(SSA(rBP - 0xa));
	x87_fst_m64(SSA(rBP - 0x12), 1);
	x87_fld_m64(SSA(rBP - 0x12));
	x87_op_m64(X87_MUL, DSA(0x0314));
	x87_fst_m64(SSA(rBP - 0x8), 1);
	x87_fld_m64(SSA(rBP - 0x8));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x1a), 1);
	IC(12);
	CALLF(0x0110, 0x1204, 0x00e5);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	x87_op_m32(X87_MUL, DSA(0x031c));
	les_bx(0x6);
	rAX = ESW(0x14);
	SET_BPW(-0xa, rAX);
	x87_fild_m16(SSA(rBP - 0xa));
	x87_reg(6, 0xc1);
	IC(8);
	GAME_STACK_PUSHED(0x0103); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	x87_fld_m64(SSA(rBP - 0x8));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x1c), 1);
	IC(6);
	CALLF(0x0110, 0x13d1, 0x0116);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	x87_op_m32(X87_MUL, DSA(0x031c));
	les_bx(0x6);
	rAX = ESW(0x12);
	SET_BPW(-0xa, rAX);
	x87_fild_m16(SSA(rBP - 0xa));
	x87_reg(6, 0xc1);
	IC(8);
	GAME_STACK_PUSHED(0x0134); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	les_bx(0x6);
	push16(ESW(0x14));
	les_bx(0x6);
	push16(ESW(0x12));
	IC(7);
	CALL_OWN(0x005e, 0x0147);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	leave();
	IC(3);
	return retf();
}

/* 1386:014e: a small tank helper (calls random) */
int rw_tankui_014e(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x015d);
	les_bx(0xa);
	wr16(LIN(sES, rBX), 0x0);
	les_bx(0xe);
	wr16(LIN(sES, rBX), 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(6);
	goto L_01a7;
L_0171:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00a0)); (void)alu_sub(rd16(A), rSI, 0, 2, 0x8); }
	IC(3);
	if (cond(4))
		goto L_01a6;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xd580)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(4);
	if (cond(4))
		goto L_01a6;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd576))));
	les_bx(0x6);
	{ (void)alu_sub(rAX, ESW(0xe), 0, 2, 0x30); }
	IC(6);
	if (cond(13))
		goto L_01a0;
	les_bx(0xa);
	IC(2);
	goto L_01a3;
L_01a0:;
	les_bx(0xe);
	IC(1);
L_01a3:;
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(1);
L_01a6:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_01a7:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0171);
		goto L_0171;
	}
	les_bx(0xa);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	les_bx(0xe);
	{ (void)alu_sub(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x3f); }
	IC(5);
	if (cond(14))
		goto L_01bd;
	IC(1);
	goto L_01df;
L_01bd:;
	les_bx(0xe);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	les_bx(0xa);
	{ (void)alu_sub(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x3f); }
	IC(5);
	if (cond(14))
		goto L_01cd;
	IC(1);
	goto L_01da;
L_01cd:;
	a_[0] = 0x2;
	IC(2);
	GAME_STACK(1, 0x01d4); rAX = game_random(a_[0]);
	rCX = a_[0];
	{ (void)alu_sub(rAX, 0x1, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_01df;
L_01da:;
	rAX = 0x1;
	IC(2);
	goto L_01e4;
L_01df:;
	rAX = 0xffff;
	IC(2);
	goto L_01e4;
L_01e4:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 1386:01e7: a small tank helper (calls random) */
int rw_tankui_01e7(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x01f6);
	les_bx(0xa);
	wr16(LIN(sES, rBX), 0x0);
	les_bx(0xe);
	wr16(LIN(sES, rBX), 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(6);
	goto L_0246;
L_020a:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xd580)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(4);
	if (cond(4))
		goto L_0245;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x007a)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(6);
	if (cond(5))
		goto L_0245;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd576))));
	les_bx(0x6);
	{ (void)alu_sub(rAX, ESW(0xe), 0, 2, 0x30); }
	IC(6);
	if (cond(13))
		goto L_023f;
	les_bx(0xa);
	IC(2);
	goto L_0242;
L_023f:;
	les_bx(0xe);
	IC(1);
L_0242:;
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(1);
L_0245:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0246:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x020a);
		goto L_020a;
	}
	les_bx(0xa);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	les_bx(0xe);
	{ (void)alu_sub(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x3f); }
	IC(5);
	if (cond(14))
		goto L_025c;
	IC(1);
	goto L_027e;
L_025c:;
	les_bx(0xe);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	les_bx(0xa);
	{ (void)alu_sub(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x3f); }
	IC(5);
	if (cond(14))
		goto L_026c;
	IC(1);
	goto L_0279;
L_026c:;
	a_[0] = 0x2;
	IC(2);
	GAME_STACK(1, 0x0273); rAX = game_random(a_[0]);
	rCX = a_[0];
	{ (void)alu_sub(rAX, 0x1, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_027e;
L_0279:;
	rAX = 0x1;
	IC(2);
	goto L_0283;
L_027e:;
	rAX = 0xffff;
	IC(2);
	goto L_0283;
L_0283:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 1386:0286: a small tank helper (calls tankui_00a5) */
int rw_tankui_0286(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	STACK_CHECK(6, 0x0296);
	rSI = 0x1;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0092)); (void)alu_sub(rd16(A), 0x55, 0, 2, 0x38); }
	IC(4);
	if (cond(15))
		goto L_02b0;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x009e)); (void)alu_sub(rd16(A), 0x96, 0, 2, 0x30); }
	IC(3);
	if (cond(13))
		goto L_02b2;
L_02b0:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(1);
L_02b2:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_02ed;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALL_OWN(0x00a5, 0x02c0);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDI = rAX;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x30);
	IC(4);
	if (cond(12))
		goto L_02d0;
	{ (void)alu_sub(rDI, 0x1e, 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_02d0;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(1);
L_02d0:;
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0xc)), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_02ed;
	{ (void)alu_sub(rDI, 0xffff, 0, 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_02e5;
	les_bx(0xa);
	wr16(LIN(sES, rBX), rDI);
	IC(3);
	goto L_02ed;
L_02e5:;
	les_bx(0xa);
	wr16(LIN(sES, rBX), 0x64);
	IC(2);
L_02ed:;
	rAX = rSI;
	IC(2);
	goto L_02f1;
L_02f1:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 12c5:0003: a computer players' talk routine (calls player_198d, 4681:0007, player_0fe8, lxmul, shield_0455, key_check and more) */
int rw_aicom_0003(void)
{
	enter(0x6);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0014);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(2);
	goto L_005a;
L_0018:;
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x3f);
	push16(sDS);
	push16(rAX);
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(8);
	CALLF(0x2b26, 0x198d, 0x0030);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_0049;
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx_ds(DG_CUR_TANK);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	SET_ESW(0x7a, 0x0);
	IC(6);
	goto L_0059;
L_0049:;
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx_ds(DG_CUR_TANK);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	SET_ESW(0x7a, 0x1);
	IC(5);
L_0059:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(1);
L_005a:;
	{ (void)alu_sub(rDI, 0xa, 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0018);
		goto L_0018;
	}
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(0xae);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(ESW(0xb0)), 2, 0x8);
	IC(4);
	if (cond(4))
		goto L_0091;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00ae)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0018)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_0091;
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(0xb0, 0x0);
	SET_ESW(0xae, 0x0);
	IC(3);
L_0091:;
	IC(1);
	goto L_00c7;
L_0093:;
	push16(0x28);
	push16(0x7d0);
	IC(3);
	CALLF(0x4681, 0x0007, 0x009d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd556);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x1);
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_dec(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	push16(0x1);
	push16(0xfff6);
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(12);
	CALLF(0x2b26, 0x0fe8, 0x00c4);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_00c7:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd556);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x38); }
	IC(7);
	if (cond(14))
		goto L_00f3;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00a4)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(12)) {
		LOOP(0x0093);
		goto L_0093;
	}
	IC(1);
	if (cond(5))
		goto L_00f3;
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00a2)); (void)alu_sub(rd16(A), 0x55, 0, 2, 0x3f); }
	IC(2);
	if (cond(2)) {
		LOOP(0x0093);
		goto L_0093;
	}
L_00f3:;
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	les_bx_ds(DG_CUR_TANK);
	rBX = ESW(0x22);
	rBX = (uint16_t)alu_shift(23, rBX, 4, 2, 0x3f);
	IC(6);
	{ uint32_t a_ = LIN(sDS, (uint16_t)(rBX + 0x26a)); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x010a); }
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0018)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_011b;
	IC(1);
	goto L_04db;
L_011b:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0034)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x30); }
	IC(3);
	if (cond(13))
		goto L_0130;
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(0x34, 0x0);
	IC(2);
L_0130:;
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(0x34);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	les_bx_ds(DG_CUR_TANK);
	rCX = ESW(0xa4);
	rBX = ESW(0xa2);
	push16(rAX);
	push16(rDX);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x3f);
	rAX = 0xa;
	IC(11);
	GAME_STACK_PUSHED(0x0153); { uint32_t p_ = game_lxmul((uint32_t)rDX << 16 | rAX, (uint32_t)rCX << 16 | rBX); rAX = (uint16_t)p_; rDX = (uint16_t)(p_ >> 16); }
	rBX = pop16();
	{ (void)alu_sub(rBX, rDX, 0, 2, 0x38); }
	rDX = pop16();
	IC(4);
	if (cond(12))
		goto L_017f;
	IC(1);
	if (cond(15))
		goto L_015f;
	{ (void)alu_sub(rDX, rAX, 0, 2, 0x9); }
	IC(2);
	if (cond(6))
		goto L_017f;
L_015f:;
	les_bx_ds(DG_CUR_TANK);
	rCX = ESW(0xa4);
	rBX = ESW(0xa2);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x3f);
	rAX = 0xa;
	IC(6);
	CALLF(0x0110, 0x17a6, 0x0177);
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(0x34, rAX);
	IC(2);
L_017f:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0032)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x30); }
	IC(3);
	if (cond(13))
		goto L_0194;
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(0x32, 0x0);
	IC(2);
L_0194:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0032)); (void)alu_sub(rd16(A), 0xb4, 0, 2, 0x38); }
	IC(3);
	if (cond(14))
		goto L_01aa;
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(0x32, 0xb4);
	IC(2);
L_01aa:;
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
		goto L_01d1;
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(0x36, 0x0);
	IC(2);
L_01d1:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0096)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(3);
	if (cond(4))
		goto L_01e0;
	IC(1);
	goto L_02bb;
L_01e0:;
	SET_BPW(-0x4, 0x0);
	SET_BPW(-0x6, 0x0);
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd558);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x38); }
	IC(9);
	if (cond(14))
		goto L_020d;
	rDX = DGW(0x61d2);
	rAX = DGW(0x61d0);
	SET_BPW(-0x4, rDX);
	SET_BPW(-0x6, rAX);
	IC(4);
L_020d:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd55a);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x38); }
	IC(7);
	if (cond(14))
		goto L_0230;
	rDX = DGW(0x61d6);
	rAX = DGW(0x61d4);
	SET_BPW(-0x4, rDX);
	SET_BPW(-0x6, rAX);
	IC(4);
L_0230:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd55c);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x38); }
	IC(7);
	if (cond(14))
		goto L_0253;
	rDX = DGW(0x61da);
	rAX = DGW(0x61d8);
	SET_BPW(-0x4, rDX);
	SET_BPW(-0x6, rAX);
	IC(4);
L_0253:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd55e);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x38); }
	IC(7);
	if (cond(14))
		goto L_0276;
	rDX = DGW(0x61de);
	rAX = DGW(0x61dc);
	SET_BPW(-0x4, rDX);
	SET_BPW(-0x6, rAX);
	IC(4);
L_0276:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd560);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x38); }
	IC(7);
	if (cond(14))
		goto L_0299;
	rDX = DGW(0x61e2);
	rAX = DGW(0x61e0);
	SET_BPW(-0x4, rDX);
	SET_BPW(-0x6, rAX);
	IC(4);
L_0299:;
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0x4)), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_02bb;
	push16(0);
	push16(0);
	push16(BPW(-0x4));
	push16(BPW(-0x6));
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(7);
	CALLF(0x32a1, 0x0455, 0x02b8);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	IC(1);
L_02bb:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd554);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(7);
	if (cond(14))
		goto L_0328;
	les_bx_ds(DG_CUR_TANK);
	rAX = DGW(0xef38);
	rAX = (uint16_t)alu_sub(rAX, ESW(0x10), 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0xa, 0, 2, 0x38); }
	IC(5);
	if (cond(14))
		goto L_02ed;
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(0x28, 0x1);
	IC(3);
	goto L_02f7;
L_02ed:;
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(0x28, 0x0);
	IC(2);
L_02f7:;
	(void)alu_sub(DGW(0x5100), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0328;
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(0x2c, 0x5);
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd556);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(9);
	if (cond(14))
		goto L_0328;
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(0x2c, 0xa);
	IC(2);
L_0328:;
	IC(1);
	CALLF(0x22f6, 0x0220, 0x032d);
	(void)alu_sub(DGW(0xe1e2), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_033b;
	(void)alu_sub(DGW(0x50f6), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_033e;
L_033b:;
	IC(1);
	goto L_04db;
L_033e:;
	IC(1);
	goto L_03aa;
L_0340:;
	(void)alu_sub(DGW(0x50f0), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_035e;
	les_bx_ds(DG_CUR_TANK);
	push16(ESW(0x34));
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(5);
	CALLF(0x2b26, 0x0b6e, 0x035c);
	IC(1);
	goto L_0391;
L_035e:;
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(0x34);
	les_bx_ds(DG_CUR_TANK);
	rAX = (uint16_t)alu_sub(rAX, ESW(TANK_POWER), 0, 2, 0x0);
	rSI = rAX;
	{ (void)alu_sub(rSI, 0xfff1, 0, 2, 0x3f); }
	IC(7);
	if (cond(13))
		goto L_037b;
	rSI = 0xfff1;
	IC(2);
	goto L_0383;
L_037b:;
	{ (void)alu_sub(rSI, 0xf, 0, 2, 0x3f); }
	IC(2);
	if (cond(14))
		goto L_0383;
	rSI = 0xf;
	IC(1);
L_0383:;
	push16(rSI);
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(4);
	CALLF(0x2b26, 0x0abe, 0x0391);
L_0391:;
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(2);
	CALLF(0x22f6, 0x0220, 0x0399);
	(void)alu_sub(DGW(0xe1e2), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_03a7;
	(void)alu_sub(DGW(0x50f6), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_03aa;
L_03a7:;
	IC(1);
	goto L_04db;
L_03aa:;
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(TANK_POWER);
	les_bx_ds(DG_CUR_TANK);
	{ (void)alu_sub(rAX, ESW(0x34), 0, 2, 0x3f); }
	IC(5);
	if (cond(5)) {
		LOOP(0x0340);
		goto L_0340;
	}
	IC(1);
	goto L_0409;
L_03bf:;
	IC(1);
	CALLF(0x22f6, 0x0220, 0x03c4);
	(void)alu_sub(DGW(0xe1e2), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_03d2;
	(void)alu_sub(DGW(0x50f6), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_03d5;
L_03d2:;
	IC(1);
	goto L_04db;
L_03d5:;
	(void)alu_sub(DGW(0x50f0), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_03e4;
	push16(0xa);
	IC(2);
	CALLF(0x0110, 0x9af6, 0x03e3);
	rCX = pop16();
	IC(1);
L_03e4:;
	IC(1);
	CALLF(0x3a22, 0x0ad4, 0x03e9);
	les_bx_ds(DG_CUR_TANK);
	{ (void)alu_sub(rAX, ESW(0x32), 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_03f7;
	push16(0xffff);
	IC(2);
	goto L_03f9;
L_03f7:;
	push16(0x1);
	IC(1);
L_03f9:;
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(3);
	CALLF(0x2b26, 0x12e0, 0x0406);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(1);
L_0409:;
	IC(1);
	CALLF(0x3a22, 0x0ad4, 0x040e);
	les_bx_ds(DG_CUR_TANK);
	{ (void)alu_sub(rAX, ESW(0x32), 0, 2, 0x3f); }
	IC(3);
	if (cond(5)) {
		LOOP(0x03bf);
		goto L_03bf;
	}
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(0x36);
	les_bx_ds(DG_CUR_TANK);
	{ (void)alu_sub(rAX, ESW(0x16), 0, 2, 0x30); }
	IC(5);
	if (cond(13))
		goto L_0431;
	SET_BPW(-0x2, 0x1);
	IC(2);
	goto L_0436;
L_0431:;
	SET_BPW(-0x2, 0xffff);
	IC(1);
L_0436:;
	IC(1);
	goto L_0441;
L_0438:;
	push16(BPW(-0x2));
	IC(2);
	CALLF(0x29c5, 0x13c0, 0x0440);
	rCX = pop16();
	IC(1);
L_0441:;
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(0x16);
	les_bx_ds(DG_CUR_TANK);
	{ (void)alu_sub(rAX, ESW(0x36), 0, 2, 0x3f); }
	IC(5);
	if (cond(5)) {
		LOOP(0x0438);
		goto L_0438;
	}
	IC(1);
	CALLF(0x22f6, 0x0220, 0x0458);
	(void)alu_sub(DGW(0xe1e2), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0466;
	(void)alu_sub(DGW(0x50f6), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0468;
L_0466:;
	IC(1);
	goto L_04db;
L_0468:;
	(void)alu_sub(DGW(DG_CFG_DIE_COMMENTS), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0471;
	IC(1);
	goto L_04db;
L_0471:;
	IC(3);
	CALL_OWN(0x0b3b, 0x0476);
	IC(1);
	CALLF(0x29c5, 0x1102, 0x047b);
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0018)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_0488;
	IC(1);
	goto L_04db;
L_0488:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0022)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_0495;
	IC(1);
	goto L_04db;
L_0495:;
	IC(1);
	CALLF(0x22f6, 0x0220, 0x049a);
	(void)alu_sub(DGW(0xe1e2), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_04a8;
	(void)alu_sub(DGW(0x50f6), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_04aa;
L_04a8:;
	IC(1);
	goto L_04db;
L_04aa:;
	les_bx_ds(DG_CUR_TANK);
	rBX = ESW(0x22);
	rBX = (uint16_t)alu_shift(23, rBX, 4, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x026e))));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x0270)))), 2, 0x3f);
	IC(6);
	if (cond(4))
		goto L_04d9;
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	les_bx_ds(DG_CUR_TANK);
	rBX = ESW(0x22);
	rBX = (uint16_t)alu_shift(23, rBX, 4, 2, 0x3f);
	IC(6);
	{ uint32_t a_ = LIN(sDS, (uint16_t)(rBX + 0x26e)); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x04d6); }
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_04d9:;
	IC(1);
	goto L_04db;
L_04db:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 12c5:04df: a computer players' talk routine (no calls) */
int rw_aicom_04df(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x04ed);
	(void)alu_sub(DGW(DG_CFG_COMPUTERS_BUY), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_04f6;
	rBP = pop16();
	IC(2);
	return retf();
L_04f6:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	les_bx(0x6);
	rBX = ESW(0x22);
	rBX = (uint16_t)alu_shift(23, rBX, 4, 2, 0x3f);
	IC(6);
	{ uint32_t a_ = LIN(sDS, (uint16_t)(rBX + 0x266)); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x050a); }
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 12c5:05f7: a computer players' talk routine (calls crt_2d25, bigint_01bc, listh_0038, bigint_26d0, bigint_00e3, list_0364) */
int rw_aicom_05f7(void)
{
	enter(0x56);
	push16(rSI);
	STACK_CHECK(4, 0x0607);
	rAX = 0x12c5;
	rBX = 0x5b9;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x0612);
	SET_BPW(-0x4a, 0x6);
	push16(0);
	push16(0xc350);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x01bc, 0x0626);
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
	CALLF(0x1199, 0x0038, 0x0643);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(4);
	CALLF(0x0c07, 0x26d0, 0x064f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x00e3, 0x065f);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x066e);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rAX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(4);
	if (cond(5))
		goto L_0679;
	IC(1);
	goto L_07db;
L_0679:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd55e);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x1e); }
	IC(7);
	if (cond(4))
		goto L_0691;
	IC(1);
	goto L_072a;
L_0691:;
	SET_BPW(-0x4a, 0xe);
	rBX = DGW(0xd55e);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x21);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1212)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1210)))));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(9);
	CALLF(0x0c07, 0x01bc, 0x06af);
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
	CALLF(0x1199, 0x0038, 0x06cc);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	IC(4);
	CALLF(0x0c07, 0x26d0, 0x06d8);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_06e4;
	rAX = 0x1;
	IC(2);
	goto L_06e6;
L_06e4:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_06e6:;
	push16(rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x06f3);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x0702);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rAX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(4);
	if (cond(4))
		goto L_072a;
	rBX = DGW(0xd55e);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1216)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_072a;
	push16(DGW(0xd55e));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALLF(0x0ecc, 0x0364, 0x0727);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_072a:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd55c);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x1e); }
	IC(7);
	if (cond(4))
		goto L_0742;
	IC(1);
	goto L_07db;
L_0742:;
	SET_BPW(-0x4a, 0x16);
	rBX = DGW(0xd55c);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x21);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1212)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1210)))));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffec));
	push16(rAX);
	IC(9);
	CALLF(0x0c07, 0x01bc, 0x0760);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBX = rAX;
	sES = rDX;
	rAX = (uint16_t)((uint16_t)(rBP + 0xffec));
	push16(sSS);
	push16(rAX);
	push16(sSS);
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe8));
	push16(rAX);
	IC(13);
	CALLF(0x1199, 0x0038, 0x077d);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe8));
	push16(rAX);
	IC(4);
	CALLF(0x0c07, 0x26d0, 0x0789);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0795;
	rAX = 0x1;
	IC(2);
	goto L_0797;
L_0795:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_0797:;
	push16(rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffec));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x07a4);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe8));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x07b3);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rAX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(4);
	if (cond(4))
		goto L_07db;
	rBX = DGW(0xd55c);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1216)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_07db;
	push16(DGW(0xd55c));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALLF(0x0ecc, 0x0364, 0x07d8);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_07db:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd55a);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x1e); }
	IC(7);
	if (cond(4))
		goto L_07f3;
	IC(1);
	goto L_088c;
L_07f3:;
	SET_BPW(-0x4a, 0x1e);
	rBX = DGW(0xd55a);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x21);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1212)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1210)))));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe4));
	push16(rAX);
	IC(9);
	CALLF(0x0c07, 0x01bc, 0x0811);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBX = rAX;
	sES = rDX;
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe4));
	push16(sSS);
	push16(rAX);
	push16(sSS);
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe0));
	push16(rAX);
	IC(13);
	CALLF(0x1199, 0x0038, 0x082e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe0));
	push16(rAX);
	IC(4);
	CALLF(0x0c07, 0x26d0, 0x083a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0846;
	rAX = 0x1;
	IC(2);
	goto L_0848;
L_0846:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_0848:;
	push16(rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe4));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x0855);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe0));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x0864);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rAX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(4);
	if (cond(4))
		goto L_088c;
	rBX = DGW(0xd55a);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1216)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_088c;
	push16(DGW(0xd55a));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALLF(0x0ecc, 0x0364, 0x0889);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_088c:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd554);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x1e); }
	IC(7);
	if (cond(4))
		goto L_08a4;
	IC(1);
	goto L_0946;
L_08a4:;
	SET_BPW(-0x4a, 0x26);
	rBX = DGW(0xd554);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x21);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1212)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1210)))));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffdc));
	push16(rAX);
	IC(9);
	CALLF(0x0c07, 0x01bc, 0x08c2);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBX = rAX;
	sES = rDX;
	rAX = (uint16_t)((uint16_t)(rBP + 0xffdc));
	push16(sSS);
	push16(rAX);
	push16(sSS);
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd8));
	push16(rAX);
	IC(13);
	CALLF(0x1199, 0x0038, 0x08df);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd8));
	push16(rAX);
	IC(4);
	CALLF(0x0c07, 0x26d0, 0x08eb);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_08f7;
	rAX = 0x1;
	IC(2);
	goto L_08f9;
L_08f7:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_08f9:;
	push16(rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffdc));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x0906);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd8));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x0915);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rAX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(4);
	if (cond(4))
		goto L_0946;
	rBX = DGW(0xd554);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1216)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_0946;
	les_bx(0x6);
	SET_ESW(0x28, 0x1);
	push16(DGW(0xd554));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(6);
	CALLF(0x0ecc, 0x0364, 0x0943);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_0946:;
	rSI = 0x2;
	IC(2);
	goto L_09f8;
L_094c:;
	IC(1);
	goto L_095d;
L_094e:;
	push16(rSI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALLF(0x0ecc, 0x0364, 0x095a);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x1e);
	IC(1);
L_095d:;
	SET_BPW(-0x4a, 0x2e);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x21);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1212)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1210)))));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd4));
	push16(rAX);
	IC(9);
	CALLF(0x0c07, 0x01bc, 0x0979);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBX = rAX;
	sES = rDX;
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd4));
	push16(sSS);
	push16(rAX);
	push16(sSS);
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd0));
	push16(rAX);
	IC(13);
	CALLF(0x1199, 0x0038, 0x0996);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd0));
	push16(rAX);
	IC(4);
	CALLF(0x0c07, 0x26d0, 0x09a2);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_09ce;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1216)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(4);
	if (cond(4))
		goto L_09ce;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x5, 0, 2, 0x3f); }
	IC(7);
	if (cond(13))
		goto L_09ce;
	rAX = 0x1;
	IC(2);
	goto L_09d0;
L_09ce:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_09d0:;
	push16(rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd4));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x09dd);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd0));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x09ec);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rAX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_09f7;
	IC(1);
	LOOP(0x094e);
	goto L_094e;
L_09f7:;
	rSI = (uint16_t)alu_dec(rSI, 2, 0x0);
	IC(1);
L_09f8:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x3e);
	IC(2);
	if (cond(14))
		goto L_09ff;
	IC(1);
	LOOP(0x094c);
	goto L_094c;
L_09ff:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd556);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x8, 0, 2, 0x3f); }
	IC(7);
	if (cond(12))
		goto L_0a17;
	IC(1);
	goto L_0ab0;
L_0a17:;
	SET_BPW(-0x4a, 0x36);
	rBX = DGW(0xd556);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x21);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1212)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1210)))));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffcc));
	push16(rAX);
	IC(9);
	CALLF(0x0c07, 0x01bc, 0x0a35);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBX = rAX;
	sES = rDX;
	rAX = (uint16_t)((uint16_t)(rBP + 0xffcc));
	push16(sSS);
	push16(rAX);
	push16(sSS);
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffc8));
	push16(rAX);
	IC(13);
	CALLF(0x1199, 0x0038, 0x0a52);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffc8));
	push16(rAX);
	IC(4);
	CALLF(0x0c07, 0x26d0, 0x0a5e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0a6a;
	rAX = 0x1;
	IC(2);
	goto L_0a6c;
L_0a6a:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_0a6c:;
	push16(rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffcc));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x0a79);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffc8));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x0a88);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rAX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_0ab0;
	rBX = DGW(0xd556);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1216)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_0ab0;
	push16(DGW(0xd556));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALLF(0x0ecc, 0x0364, 0x0aad);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(1);
L_0ab0:;
	rAX = BPW(-0x56);
	wrs16(LIN(sSS, 0x0014), rAX);
	IC(3);
	goto L_0ab9;
L_0ab9:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* 12c5:0abc: a computer players' talk routine (calls tankui_0286) */
int rw_aicom_0abc(void)
{
	enter(0x4);
	push16(rSI);
	STACK_CHECK(4, 0x0acc);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(6);
	CALLF(0x1386, 0x0286, 0x0adc);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x3f);
	IC(4);
	if (cond(5))
		goto L_0af3;
	les_bx(0x6);
	SET_ESW(0x36, 0x0);
	IC(3);
	goto L_0b38;
L_0af3:;
	rSI = 0x3;
	IC(2);
	goto L_0b24;
L_0af8:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x38); }
	IC(7);
	if (cond(14))
		goto L_0b23;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x120e))));
	{ (void)alu_sub(rAX, BPW(-0x4), 0, 2, 0x3f); }
	IC(5);
	if (cond(13))
		goto L_0b23;
	les_bx(0x6);
	SET_ESW(0x36, rSI);
	IC(3);
	goto L_0b38;
L_0b23:;
	rSI = (uint16_t)alu_dec(rSI, 2, 0x0);
	IC(1);
L_0b24:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x3f);
	IC(2);
	if (cond(15)) {
		LOOP(0x0af8);
		goto L_0af8;
	}
	les_bx(0x6);
	rAX = ESW(0x16);
	les_bx(0x6);
	SET_ESW(0x36, rAX);
	IC(5);
	goto L_0b38;
L_0b38:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* 12c5:0b3b: a computer players' talk routine (calls tankui_014e, 3f70:000d) */
int rw_aicom_0b3b(void)
{
	enter(0x4);
	STACK_CHECK(3, 0x0b4a);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffe));
	push16(rAX);
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(9);
	CALLF(0x1386, 0x014e, 0x0b61);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0094)); (void)alu_sub(rd16(A), 0x1, 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_0b76;
	(void)alu_sub(BPW(-0x4), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_0b88;
L_0b76:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0094)); (void)alu_sub(rd16(A), 0xffff, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_0ba7;
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0ba7;
L_0b88:;
	les_bx_ds(DG_CUR_TANK);
	rBX = ESW(0x22);
	rBX = (uint16_t)alu_shift(23, rBX, 4, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x0264)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x0262)))));
	push16(sDS);
	push16(0x300);
	IC(8);
	CALLF(0x3f70, 0x000d, 0x0ba4);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(1);
L_0ba7:;
	leave();
	IC(2);
	return retf();
}

/* 12c5:0bab: a computer players' talk routine (no calls) */
int rw_aicom_0bab(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0bb9);
	rDX = DGW(0x2076);
	rAX = DGW(DG_AI_KIND_NAMES);
	SET_DGW(0x0274, rDX);
	SET_DGW(0x0272, rAX);
	rDX = DGW(0x207a);
	rAX = DGW(0x2078);
	SET_DGW(0x0284, rDX);
	SET_DGW(0x0282, rAX);
	rDX = DGW(0x207e);
	rAX = DGW(0x207c);
	SET_DGW(0x0294, rDX);
	SET_DGW(0x0292, rAX);
	rDX = DGW(0x2082);
	rAX = DGW(0x2080);
	SET_DGW(0x02a4, rDX);
	SET_DGW(0x02a2, rAX);
	rDX = DGW(0x2086);
	rAX = DGW(0x2084);
	SET_DGW(0x02b4, rDX);
	SET_DGW(0x02b2, rAX);
	rDX = DGW(0x208a);
	rAX = DGW(0x2088);
	SET_DGW(0x02c4, rDX);
	SET_DGW(0x02c2, rAX);
	rDX = DGW(0x208e);
	rAX = DGW(0x208c);
	SET_DGW(0x02d4, rDX);
	SET_DGW(0x02d2, rAX);
	rBP = pop16();
	IC(30);
	return retf();
}

/* 1254:0009: a tank talk routine (comments.cpp) (calls crt_1c5a) */
int rw_comment_0009(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0017);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x8)), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0031;
	push16(0x6);
	IC(2);
	CALLF(0x0110, 0x1c5a, 0x0026);
	rCX = pop16();
	SET_BPW(0x8, rDX);
	SET_BPW(0x6, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rDX), 2, 0x8);
	IC(5);
	if (cond(4))
		goto L_0039;
L_0031:;
	les_bx(0x6);
	wr16(LIN(sES, rBX), 0x0);
	IC(2);
L_0039:;
	{ uint32_t A = LIN(sSS, 0x0010); uint32_t r = alu_add(rds16(A), 0x1, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = LIN(sSS, 0x0012); uint32_t r = alu_add(rds16(A), 0x0, cpu.cf, 2, 0x3f); wrs16(A, (uint16_t)(r)); }
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	rBP = pop16();
	IC(6);
	return retf();
}

/* 1254:00c9: a tank talk routine (comments.cpp) (calls random) */
int rw_comment_00c9(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x00d7);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_00e7;
	rDX = sDS;
	rAX = 0x152;
	rBP = pop16();
	IC(4);
	return retf();
L_00e7:;
	les_bx(0x6);
	a_[0] = (uint16_t)(rd16(LIN(sES, rBX)));
	IC(3);
	GAME_STACK(1, 0x00f2); rAX = game_random(a_[0]);
	rCX = a_[0];
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rDX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, ESW(0x2), 0, 2, 0x3f);
	rBX = rAX;
	sES = rDX;
	rDX = ESW(0x2);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rBP = pop16();
	IC(11);
	return retf();
}

/* 1254:0110: a tank talk routine (comments.cpp) (calls crt_5902, crt_45a2, crt_4261, crt_488e, crt_1e97, crt_40d0 and more) */
int rw_comment_0110(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x58);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0121);
	les_bx(0x6);
	wr16(LIN(sES, rBX), 0x0);
	a_[1] = BPW(0xc);
	a_[0] = BPW(0xa);
	IC(5);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x0134), 0x0134, lib_strlen(FP(a_[1], a_[0])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_013e;
	IC(1);
	goto L_029c;
L_013e:;
	push16(sDS);
	push16(0x153);
	push16(BPW(0xc));
	push16(BPW(0xa));
	IC(5);
	CALLF(0x0110, 0x45a2, 0x014d);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0x2)), 2, 0x3f);
	IC(6);
	if (cond(5))
		goto L_0161;
	IC(1);
	goto L_029c;
L_0161:;
	IC(1);
	goto L_0169;
L_0163:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_inc(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	IC(2);
L_0169:;
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(0x50);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffa8));
	push16(rAX);
	IC(7);
	CALLF(0x0110, 0x4261, 0x017b);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rDX), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x0163);
		goto L_0163;
	}
	push16(0);
	push16(0);
	push16(0);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(6);
	CALLF(0x0110, 0x488e, 0x0193);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x3f);
	push16(rAX);
	IC(6);
	CALLF(0x0110, 0x1e97, 0x01a5);
	rCX = pop16();
	les_bx(0x6);
	SET_ESW(0x4, rDX);
	SET_ESW(0x2, rAX);
	les_bx(0x6);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(ESW(0x4)), 2, 0x3f);
	IC(8);
	if (cond(5))
		goto L_01da;
	les_bx(0x6);
	wr16(LIN(sES, rBX), 0x0);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(5);
	CALLF(0x0110, 0x40d0, 0x01d1);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_029c;
L_01da:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(2);
	goto L_02a2;
L_01df:;
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(0x50);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffa8));
	push16(rAX);
	IC(7);
	CALLF(0x0110, 0x4261, 0x01f1);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	a_[2] = 0xa;
	a_[1] = sSS;
	rAX = (uint16_t)((uint16_t)(rBP + 0xffa8));
	a_[0] = rAX;
	IC(6);
	LIB_CALL(3, L_STRCHR, CALLF(0x0110, 0x57de, 0x0200), 0x0200, lib_strchr(FP(a_[1], a_[0]), a_[2]));
	SET_BPW(-0x6, rDX);
	SET_BPW(-0x8, rAX);
	rAX = BPW(-0x8);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0x6)), 2, 0x3f);
	IC(6);
	if (cond(4))
		goto L_0218;
	les_bx(-0x8);
	wr8(LIN(sES, rBX), (uint8_t)(0x0));
	IC(2);
L_0218:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffa8));
	push16(rAX);
	IC(4);
	CALLF(0x4025, 0x000e, 0x0222);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rSI = rDI;
	rSI = (uint16_t)alu_shift(23, rSI, 2, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rSI, 0, 2, 0x0);
	SET_ESW(0x2, rDX);
	wr16(LIN(sES, rBX), rAX);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(ESW(0x2)), 2, 0x9);
	IC(16);
	if (cond(5))
		goto L_02a1;
	IC(1);
	goto L_0270;
L_0253:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	IC(8);
	CALLF(0x0110, 0x1639, 0x026d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x1);
	IC(1);
L_0270:;
	rDI = (uint16_t)alu_dec(rDI, 2, 0x3e);
	IC(2);
	if (cond(13)) {
		LOOP(0x0253);
		goto L_0253;
	}
	les_bx(0x6);
	push16(ESW(0x4));
	push16(ESW(0x2));
	IC(4);
	CALLF(0x0110, 0x1639, 0x0283);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	les_bx(0x6);
	wr16(LIN(sES, rBX), 0x0);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(6);
	CALLF(0x0110, 0x40d0, 0x0299);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_029c:;
	rAX = 0xffff;
	IC(2);
	goto L_02c3;
L_02a1:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(1);
L_02a2:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), rDI, 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_02ad;
	IC(1);
	LOOP(0x01df);
	goto L_01df;
L_02ad:;
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(3);
	CALLF(0x0110, 0x40d0, 0x02b8);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	IC(4);
	goto L_02c3;
L_02c3:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 1254:02c7: a tank talk routine (comments.cpp) (calls crt_1c2c, comment_0110) */
int rw_comment_02c7(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x02d5);
	SET_DGW(0x0128, 0x0);
	push16(0);
	push16(0);
	IC(4);
	CALLF(0x0110, 0x1c2c, 0x02e4);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(sDS);
	push16(0xecd8);
	push16(sDS);
	push16(0xcc8e);
	IC(7);
	CALL_OWN(0x0110, 0x02f3);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(sDS);
	push16(0xed18);
	push16(sDS);
	push16(0xcc94);
	IC(7);
	CALL_OWN(0x0110, 0x0302);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x4025);
	push16(0x4);
	IC(4);
	CALLF(0x0110, 0x1c2c, 0x0310);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 1254:0315: a tank talk routine (comments.cpp) (calls comment_02c7, comment_00c9, comment_04bd) */
int rw_comment_0315(void)
{
	enter(0x4);
	STACK_CHECK(3, 0x0324);
	(void)alu_sub(DGW(0x0128), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_032f;
	IC(2);
	CALL_OWN(0x02c7, 0x032f);
L_032f:;
	push16(sDS);
	push16(0xcc94);
	IC(4);
	CALL_OWN(0x00c9, 0x0337);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd8(A), 0x0, 0, 1, 0x3f); }
	IC(6);
	if (cond(4))
		goto L_035d;
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(7);
	CALL_OWN(0x04bd, 0x035a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(1);
L_035d:;
	leave();
	IC(2);
	return retf();
}

/* 1254:0361: a tank talk routine (comments.cpp) (calls 1e1b:00da, random, comment_02c7, comment_04bd, comment_00c9) */
int rw_comment_0361(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x6);
	STACK_CHECK(3, 0x0370);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x8)), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_038b;
	push16(0);
	push16(0x8f);
	push16(sDS);
	push16(0x265);
	IC(5);
	CALLF(0x1e1b, 0x00da, 0x0386);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	leave();
	IC(3);
	return retf();
L_038b:;
	(void)alu_sub(DGW(0x0128), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0396;
	IC(2);
	CALL_OWN(0x02c7, 0x0396);
L_0396:;
	(void)alu_sub(DGW(0x5198), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_03fa;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0022)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_03fa;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00ae)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0022)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_03fa;
	a_[0] = 0x64;
	IC(2);
	GAME_STACK(1, 0x03bd); rAX = game_random(a_[0]);
	rCX = a_[0];
	{ (void)alu_sub(rAX, 0x2, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_03fa;
	rAX = DGW(DG_CFG_TALKING_TANKS);
	SET_BPW(-0x6, rAX);
	SET_DGW(DG_CFG_TALKING_TANKS, 0x1);
	a_[0] = 0xa;
	IC(5);
	GAME_STACK(1, 0x03d6); rAX = game_random(a_[0]);
	rCX = a_[0];
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x3f);
	rBX = rAX;
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x012c)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x012a)))));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(10);
	CALL_OWN(0x04bd, 0x03ef);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = BPW(-0x6);
	SET_DGW(DG_CFG_TALKING_TANKS, rAX);
	leave();
	IC(5);
	return retf();
L_03fa:;
	push16(sDS);
	push16(0xcc8e);
	IC(4);
	CALL_OWN(0x00c9, 0x0402);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd8(A), 0x0, 0, 1, 0x3f); }
	IC(6);
	if (cond(4))
		goto L_0428;
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(7);
	CALL_OWN(0x04bd, 0x0425);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(1);
L_0428:;
	leave();
	IC(2);
	return retf();
}

/* 1254:042c: a tank talk routine (comments.cpp) (calls through a pointer) */
int rw_comment_042c(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(8, 0x0442);
	push16(DGW(0xef2c));
	rAX = BPW(0xc);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	push16(rAX);
	push16(rSI);
	IC(8);
	CALLF_PTR(0xef10, 0x0454);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x1);
	push16(DGW(0xef2c));
	rAX = BPW(0xc);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	push16(rAX);
	push16(BPW(0xa));
	IC(9);
	CALLF_PTR(0xef10, 0x046b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x1);
	push16(DGW(0xef2c));
	push16(rDI);
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	push16(rAX);
	IC(9);
	CALLF_PTR(0xef0c, 0x0480);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x1);
	push16(DGW(0xef2c));
	push16(BPW(0xc));
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	push16(rAX);
	IC(9);
	CALLF_PTR(0xef0c, 0x0497);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x1);
	push16(DGW(0xef26));
	rAX = BPW(0xc);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	push16(rAX);
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	push16(rAX);
	IC(13);
	CALLF_PTR(0xef14, 0x04b4);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	IC(2);
	goto L_04b9;
L_04b9:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 1254:04bd: a tank talk routine (comments.cpp) (calls random, crt_5902, text_0b87, mouse_01c5, 3fe0:000d, 3fb1:028f and more) */
int rw_comment_04bd(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x6);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x04ce);
	(void)alu_sub(DGW(DG_CFG_TALKING_TANKS), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_04e3;
	(void)alu_sub(DGW(DG_CFG_TALK_PROBABILITY), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_04e3;
	(void)alu_sub(DGW(0x50f0), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_04e6;
L_04e3:;
	IC(1);
	goto L_05ef;
L_04e6:;
	a_[0] = 0x64;
	IC(2);
	GAME_STACK(1, 0x04ed); rAX = game_random(a_[0]);
	rCX = a_[0];
	{ (void)alu_sub(rAX, DGW(DG_CFG_TALK_PROBABILITY), 0, 2, 0x3f); }
	IC(3);
	if (cond(12))
		goto L_04f7;
	IC(1);
	goto L_05ef;
L_04f7:;
	a_[1] = BPW(0xc);
	a_[0] = BPW(0xa);
	IC(3);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x0502), 0x0502, lib_strlen(FP(a_[1], a_[0])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_050c;
	IC(1);
	goto L_05ef;
L_050c:;
	push16(BPW(0xc));
	push16(BPW(0xa));
	IC(3);
	CALLF(0x4699, 0x0b87, 0x0517);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDI = rAX;
	les_bx(0x6);
	rAX = ESW(0xe);
	push16(rAX);
	rAX = rDI;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	rDX = pop16();
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x0);
	rSI = rDX;
	les_bx(0x6);
	rAX = ESW(0x10);
	rAX = (uint16_t)alu_add(rAX, 0xffed, 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	rAX = DGW(0xef42);
	rAX = (uint16_t)alu_add(rAX, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, rSI, 0, 2, 0x30); }
	IC(20);
	if (cond(12))
		goto L_0551;
	rAX = DGW(0xef42);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	rSI = rAX;
	IC(4);
	goto L_056a;
L_0551:;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
	rDX = DGW(0xef3c);
	rDX = (uint16_t)alu_add(rDX, 0xfff6, 0, 2, 0x0);
	{ (void)alu_sub(rAX, rDX, 0, 2, 0x3f); }
	IC(6);
	if (cond(14))
		goto L_056a;
	rAX = DGW(0xef3c);
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfff5, 0, 2, 0x3f);
	rSI = rAX;
	IC(4);
L_056a:;
	IC(1);
	CALLF(0x45f7, 0x01c5, 0x056f);
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x1);
	push16(rAX);
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0xfffd));
	push16(rAX);
	IC(13);
	CALLF(0x3fe0, 0x000d, 0x058c);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	SET_BPW(-0x4, rDX);
	SET_BPW(-0x6, rAX);
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x1);
	push16(rAX);
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0xfffd));
	push16(rAX);
	IC(17);
	CALL_OWN(0x042c, 0x05b1);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xef2c));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x05bd);
	rCX = pop16();
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(BPW(-0x2));
	push16(rSI);
	IC(6);
	CALLF(0x4699, 0x0684, 0x05cd);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(DG_CFG_TALK_DELAY));
	IC(5);
	CALL_OWN(0x05f3, 0x05d9);
	rCX = pop16();
	push16(BPW(-0x4));
	push16(BPW(-0x6));
	IC(4);
	CALLF(0x3fe0, 0x01f4, 0x05e5);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	CALLF(0x45f7, 0x0147, 0x05ed);
	IC(1);
	goto L_05ef;
L_05ef:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 1254:05f3: a tank talk routine (comments.cpp) (calls crt_15b6) */
int rw_comment_05f3(void)
{
	enter(0x4);
	STACK_CHECK(3, 0x0602);
	push16(0);
	push16(0);
	push16(0);
	IC(4);
	CALLF(0x0110, 0x15b6, 0x060d);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(0x6);
	push16(rDX);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rBX = pop16();
	rCX = pop16();
	rCX = (uint16_t)alu_add(rCX, rAX, 0, 2, 0x1);
	rBX = (uint16_t)alu_add(rBX, rDX, cpu.cf, 2, 0x3f);
	SET_BPW(-0x2, rBX);
	SET_BPW(-0x4, rCX);
	IC(12);
	goto L_0624;
L_0624:;
	push16(0);
	push16(0);
	push16(0);
	IC(4);
	CALLF(0x0110, 0x15b6, 0x062f);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	{ (void)alu_sub(rDX, BPW(-0x2), 0, 2, 0x3f); }
	IC(3);
	if (cond(12)) {
		LOOP(0x0624);
		goto L_0624;
	}
	IC(1);
	if (cond(5))
		goto L_063e;
	{ (void)alu_sub(rAX, BPW(-0x4), 0, 2, 0x3f); }
	IC(2);
	if (cond(2)) {
		LOOP(0x0624);
		goto L_0624;
	}
L_063e:;
	leave();
	IC(2);
	return retf();
}

/* 1254:0667: a tank talk routine (comments.cpp) (calls crt_2d25, comment_0009) */
int rw_comment_0667(void)
{
	enter(0x1e);
	STACK_CHECK(3, 0x0676);
	rAX = 0x1254;
	rBX = 0x659;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x0681);
	SET_BPW(-0x12, 0x6);
	push16(sDS);
	push16(0xcc8e);
	IC(5);
	CALL_OWN(0x0009, 0x068e);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(sDS);
	push16(0xcc94);
	IC(5);
	CALL_OWN(0x0009, 0x0699);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rAX = BPW(-0x1e);
	wrs16(LIN(sSS, 0x0014), rAX);
	leave();
	IC(5);
	return retf();
}
