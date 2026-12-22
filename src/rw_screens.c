/*
 * Rewritten functions that the sessions added in stage 20 reach (tests/screens.txt and
 * tests/items.txt: the settings dialogs, the shop, buying and selling, the inventory,
 * the extras, the score screens and more). See rewrite_impl.h for how they still work on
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

/* ---- 0110 (crt): Borland C++ runtime: startup, heap, files, strings, printf, maths, the stack check ---- */

/* 0110:2212: a crt routine (calls crt_1983; DOS int 21h) */
int rw_crt_2212(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	push16(sDS);
	rAH = (uint8_t)(0x41);
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rDX = o_; sDS = s_; }
	IC(8);
	compiled_int(0x21, 0x221f);
	sDS = pop16();
	IC(2);
	if (cond(2))
		goto L_2226;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_222a;
L_2226:;
	push16(rAX);
	IC(2);
	CALL_NEAR(0x1983, 0x222a);
L_222a:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 0110:45db: a crt routine (calls crt_279a) */
int rw_crt_45db(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rAX = 0x5294;
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(BPW(0xc));
	push16(BPW(0xa));
	rAX = (uint16_t)((uint16_t)(rBP + 0x000e));
	push16(rAX);
	IC(13);
	CALL_NEAR(0x279a, 0x45f7);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 0110:4cdf: a crt routine (no calls) */
int rw_crt_4cdf(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	push16(sDS);
	rAX = BPW(0xe);
	rCX = rAX;
	IC(8);
	if (rCX == 0)
		goto L_4d00;
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sDS = s_; }
	{ uint32_t A = SSA(rBP + 0xa); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rDI = o_; sES = s_; }
	cpu.df = 0;
	str_cmps(1, 3, 0xf3);
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rSI + 0xffff))));
	{ uint32_t r = alu_logic((uint32_t)(rAH) ^ (uint32_t)(rAH), 1, 0x0); rAH = (uint8_t)(r); }
	rCL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rDI + 0xffff))));
	{ uint32_t r = alu_logic((uint32_t)(rCH) ^ (uint32_t)(rCH), 1, 0x0); rCH = (uint8_t)(r); }
	IC(8);
L_4d00:;
	sDS = pop16();
	rAX = (uint16_t)alu_sub(rAX, rCX, 0, 2, 0x3f);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(6);
	return retf();
}

/* 0110:4dea: a crt routine (calls crt_1983; DOS int 21h) */
int rw_crt_4dea(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	push16(sDS);
	rCX = BPW(0x4);
	rAH = (uint8_t)(0x3c);
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rDX = o_; sDS = s_; }
	IC(9);
	compiled_int(0x21, 0x4dfa);
	sDS = pop16();
	IC(2);
	if (cond(2))
		goto L_4dff;
	IC(1);
	goto L_4e03;
L_4dff:;
	push16(rAX);
	IC(2);
	CALL_NEAR(0x1983, 0x4e03);
L_4e03:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	cpu.ip = pop16(); rSP += 0x6; return 1;
}

/* 0110:50d1: a crt routine (calls 50f1) */
int rw_crt_50d1(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	les_bx(0x8);
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_dec(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	push16(BPW(0xa));
	push16(rBX);
	rAL = (uint8_t)(rds8(SSA(rBP + 0x6)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	push16(rAX);
	IC(14);
	CALL_OWN(0x50f1, 0x50ea);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(5);
	return retf();
}

/* 0110:50f1: a crt routine (calls crt_4190, crt_1abc, crt_5f94) */
int rw_crt_50f1(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rAL = (uint8_t)(rds8(SSA(rBP + 0x6)));
	wr8(DSA(0xf7fe), (uint8_t)(rAL));
	les_bx(0x8);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0xffff, 0, 2, 0x30); }
	IC(9);
	if (cond(13))
		goto L_514e;
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	rDX = ESW(0xe);
	rSI = ESW(0xc);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x000c)); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	sES = rDX;
	wr8(LIN(sES, rSI), (uint8_t)(rAL));
	sES = BPW(0xa);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x8), 1, 0x3f); }
	IC(9);
	if (cond(5))
		goto L_5126;
	IC(1);
	goto L_5273;
L_5126:;
	{ uint32_t A = DSA(0xf7fe); (void)alu_sub(rd8(A), 0xa, 0, 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_5137;
	{ uint32_t A = DSA(0xf7fe); (void)alu_sub(rd8(A), 0xd, 0, 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_5137;
	IC(1);
	goto L_5273;
L_5137:;
	push16(BPW(0xa));
	push16(BPW(0x8));
	IC(5);
	CALL_OWN(0x4190, 0x5142);
	rCX = pop16();
	rCX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(4);
	if (cond(5))
		goto L_514b;
	IC(1);
	goto L_5273;
L_514b:;
	IC(1);
	goto L_526e;
L_514e:;
	les_bx(0x8);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x90), 1, 0x8); }
	IC(3);
	if (cond(5))
		goto L_515f;
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x2), 1, 0x8); }
	IC(2);
	if (cond(5))
		goto L_516a;
L_515f:;
	les_bx(0x8);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); uint32_t r = alu_logic((uint32_t)(rd16(A)) | (uint32_t)(0x10), 2, 0x3f); wr16(A, (uint16_t)(r)); }
	IC(3);
	goto L_526e;
L_516a:;
	les_bx(0x8);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); uint32_t r = alu_logic((uint32_t)(rd16(A)) | (uint32_t)(0x100), 2, 0x0); wr16(A, (uint16_t)(r)); }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0006)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(4);
	if (cond(4))
		goto L_51e7;
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_5192;
	push16(BPW(0xa));
	push16(rBX);
	IC(5);
	CALL_OWN(0x4190, 0x5189);
	rCX = pop16();
	rCX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_5192;
	IC(1);
	goto L_526e;
L_5192:;
	les_bx(0x8);
	rAX = ESW(0x6);
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x0);
	wr16(LIN(sES, rBX), rAX);
	rDX = ESW(0xe);
	rSI = ESW(0xc);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x000c)); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAL = (uint8_t)(rd8(DSA(0xf7fe)));
	sES = rDX;
	wr8(LIN(sES, rSI), (uint8_t)(rAL));
	sES = BPW(0xa);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x8), 1, 0x3f); }
	IC(13);
	if (cond(5))
		goto L_51bf;
	IC(1);
	goto L_5273;
L_51bf:;
	{ uint32_t A = DSA(0xf7fe); (void)alu_sub(rd8(A), 0xa, 0, 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_51d0;
	{ uint32_t A = DSA(0xf7fe); (void)alu_sub(rd8(A), 0xd, 0, 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_51d0;
	IC(1);
	goto L_5273;
L_51d0:;
	push16(BPW(0xa));
	push16(BPW(0x8));
	IC(5);
	CALL_OWN(0x4190, 0x51db);
	rCX = pop16();
	rCX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(4);
	if (cond(5))
		goto L_51e4;
	IC(1);
	goto L_5273;
L_51e4:;
	IC(1);
	goto L_526e;
L_51e7:;
	les_bx(0x8);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0004))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = rAX;
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xc201)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x8), 1, 0x8); }
	IC(7);
	if (cond(4))
		goto L_5213;
	rAX = 0x2;
	push16(rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	push16(rAX);
	push16(rAX);
	rBX = BPW(0x8);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0004))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	push16(rAX);
	IC(12);
	CALL_OWN(0x1abc, 0x5210);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_5213:;
	{ uint32_t A = DSA(0xf7fe); (void)alu_sub(rd8(A), 0xa, 0, 1, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_5240;
	les_bx(0x8);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x40), 1, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_5240;
	rAX = 0x1;
	push16(rAX);
	push16(sDS);
	rAX = 0xc8c2;
	push16(rAX);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0004))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	push16(rAX);
	IC(11);
	CALL_OWN(0x5f94, 0x5238);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x1, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_525f;
L_5240:;
	rAX = 0x1;
	push16(rAX);
	push16(sDS);
	rAX = 0xf7fe;
	push16(rAX);
	les_bx(0x8);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0004))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	push16(rAX);
	IC(12);
	CALL_OWN(0x5f94, 0x5257);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x1, 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_5273;
L_525f:;
	les_bx(0x8);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0003)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x2), 1, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_5273;
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); uint32_t r = alu_logic((uint32_t)(rd16(A)) | (uint32_t)(0x10), 2, 0x3f); wr16(A, (uint16_t)(r)); }
	IC(1);
L_526e:;
	rAX = 0xffff;
	IC(2);
	goto L_5278;
L_5273:;
	rAL = (uint8_t)(rd8(DSA(0xf7fe)));
	rAH = (uint8_t)(0x0);
	IC(2);
L_5278:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 0110:55cf: a crt routine (calls crt_1983; DOS int 21h) */
int rw_crt_55cf(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	push16(sDS);
	rAH = (uint8_t)(0x56);
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rDX = o_; sDS = s_; }
	{ uint32_t A = SSA(rBP + 0xa); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rDI = o_; sES = s_; }
	IC(9);
	compiled_int(0x21, 0x55df);
	sDS = pop16();
	IC(2);
	if (cond(2))
		goto L_55e6;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_55ea;
L_55e6:;
	push16(rAX);
	IC(2);
	CALL_NEAR(0x1983, 0x55ea);
L_55ea:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 0110:598c: a crt routine (calls crt_5902) */
int rw_crt_598c(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x4, 0, 2, 0x3f);
	push16(rSI);
	push16(rDI);
	a_[1] = BPW(0x8);
	a_[0] = BPW(0x6);
	IC(10);
	LIB_CALL(2, L_STRLEN, CALL_OWN(0x5902, 0x599f), 0x599f, lib_strlen(FP(a_[1], a_[0])));
	rCX = a_[0];
	rCX = a_[1];
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rCX = rAX;
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, rCX, 0, 2, 0x0);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	IC(10);
	goto L_59cb;
L_59b4:;
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	les_bx(-0x4);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	{ (void)alu_sub(rAL, rds8(SSA(rBP + 0xa)), 0, 1, 0x3f); }
	IC(5);
	if (cond(5))
		goto L_59ca;
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	IC(3);
	goto L_59d3;
L_59ca:;
	rCX = (uint16_t)alu_dec(rCX, 2, 0x0);
	IC(1);
L_59cb:;
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) | (uint32_t)(rCX), 2, 0x8);
	IC(2);
	if (cond(5)) {
		LOOP(0x59b4);
		goto L_59b4;
	}
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
L_59d3:;
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(5);
	return retf();
}

/* ---- 0b79 (ui_play): two dialogs opened during play (uses the dialog code and the mouse) ---- */

/* 0b79:0002: a ui_play routine (calls dlg_00e2, dlg_2577, dlg_36db, dlg_2c62, dlg_019c, dlg_17da and more; calls through a pointer) */
int rw_ui_play_0002(void)
{
	enter(0x12);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0013);
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(0xb0, 0x0);
	SET_ESW(0xae, 0x0);
	push16(0);
	push16(0);
	push16(0);
	push16(0);
	IC(8);
	CALLF(0x4029, 0x00e2, 0x0032);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x22a2));
	push16(DGW(0x22a0));
	push16(0x8);
	push16(0);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(12);
	CALLF(0x4029, 0x2577, 0x0058);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	SET_BPW(-0x6, rAX);
	push16(0x8);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(6);
	CALLF(0x4029, 0x36db, 0x006b);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(BPW(-0x6));
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(5);
	CALLF(0x4029, 0x2c62, 0x007c);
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
	CALLF(0x4029, 0x019c, 0x00a2);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	les_bx(-0x4);
	rAX = ESW(0x6);
	les_bx(-0x4);
	rAX = (uint16_t)alu_sub(rAX, ESW(0x2), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xef40), 0, 2, 0x3f);
	les_bx(-0x4);
	SET_ESW(0x6, rAX);
	les_bx(-0x4);
	rAX = DGW(0xef40);
	SET_ESW(0x2, rAX);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(14);
	CALLF(0x4029, 0x17da, 0x00d3);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	CALLF(0x45f7, 0x0147, 0x00db);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x3f);
	IC(2);
	goto L_00df;
L_00df:;
	IC(1);
	CALLF(0x22f6, 0x0220, 0x00e4);
	{ (void)alu_sub(rAX, 0x80, 0, 2, 0x3f); }
	IC(2);
	if (cond(5)) {
		LOOP(0x00df);
		goto L_00df;
	}
	IC(1);
	goto L_00eb;
L_00eb:;
	push16(0);
	push16(0);
	push16(0);
	push16(0);
	IC(5);
	CALLF(0x45f7, 0x0533, 0x00f8);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x00eb);
		goto L_00eb;
	}
	IC(1);
	goto L_0243;
L_0102:;
	IC(1);
	CALLF(0x45f7, 0x0213, 0x0107);
	IC(1);
	CALLF(0x22f6, 0x0220, 0x010c);
	rSI = rAX;
	{ (void)alu_sub(rSI, 0x80, 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_015c;
	push16(DGW(DG_KEY_BUF_HEAD));
	push16(rSI);
	IC(3);
	CALLF(0x476a, 0x0013, 0x011e);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = rAX;
	{ (void)alu_sub(rSI, 0x30, 0, 2, 0x3f); }
	IC(4);
	if (cond(12))
		goto L_014d;
	{ (void)alu_sub(rSI, 0x39, 0, 2, 0x3f); }
	IC(2);
	if (cond(15))
		goto L_014d;
	rAX = (uint16_t)((uint16_t)(rSI + 0xffcf));
	push16(rAX);
	IC(5);
	CALL_OWN(0x02b1, 0x0136);
	rCX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rDX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_014a;
	push16(0x28);
	push16(0xc8);
	IC(3);
	CALLF(0x4681, 0x0007, 0x0145);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_014d;
L_014a:;
	rDI = 0x1;
	IC(1);
L_014d:;
	IC(1);
	goto L_014f;
L_014f:;
	IC(1);
	CALLF(0x22f6, 0x0220, 0x0154);
	{ (void)alu_sub(rAX, 0x80, 0, 2, 0x3f); }
	IC(2);
	if (cond(5)) {
		LOOP(0x014f);
		goto L_014f;
	}
	IC(1);
	goto L_0243;
L_015c:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff6));
	push16(rAX);
	IC(7);
	CALLF(0x45f7, 0x0533, 0x016b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	SET_BPW(-0xe, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(4);
	if (cond(5))
		goto L_0178;
	IC(1);
	goto L_0243;
L_0178:;
	rAX = DGW(0xef42);
	{ (void)alu_sub(rAX, BPW(-0xa), 0, 2, 0x38); }
	IC(3);
	if (cond(14))
		goto L_0183;
	IC(1);
	goto L_0243;
L_0183:;
	rAX = BPW(-0xa);
	{ (void)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x38); }
	IC(3);
	if (cond(14))
		goto L_018f;
	IC(1);
	goto L_0243;
L_018f:;
	rAX = DGW(0xef40);
	{ (void)alu_sub(rAX, BPW(-0xc), 0, 2, 0x38); }
	IC(3);
	if (cond(14))
		goto L_019a;
	IC(1);
	goto L_0243;
L_019a:;
	rAX = BPW(-0xc);
	{ (void)alu_sub(rAX, DGW(0xef38), 0, 2, 0x38); }
	IC(3);
	if (cond(14))
		goto L_01a6;
	IC(1);
	goto L_0243;
L_01a6:;
	{ uint32_t A = SSA(rBP - 0xe); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x1), 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_01d9;
	les_bx_ds(DG_CUR_TANK);
	rAX = BPW(-0xa);
	SET_ESW(0x3a, rAX);
	les_bx_ds(DG_CUR_TANK);
	rAX = BPW(-0xc);
	SET_ESW(0x3c, rAX);
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(0xb0, 0x0);
	SET_ESW(0xae, 0x0);
	rDI = 0x1;
	IC(11);
	goto L_0243;
L_01d9:;
	push16(0x64);
	push16(BPW(-0xc));
	push16(BPW(-0xa));
	IC(4);
	CALLF(0x20b0, 0x0091, 0x01e6);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(0xb0, rDX);
	SET_ESW(0xae, rAX);
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(0xae);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(ESW(0xb0)), 2, 0x3f);
	IC(8);
	if (cond(4))
		goto L_0236;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00ae)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(0x3a, rAX);
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00ae)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x10);
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(0x3c, rAX);
	rDI = 0x1;
	IC(12);
	goto L_0243;
L_0236:;
	push16(0x28);
	push16(0xc8);
	IC(3);
	CALLF(0x4681, 0x0007, 0x0240);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_0243:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_024a;
	IC(1);
	LOOP(0x0102);
	goto L_0102;
L_024a:;
	IC(1);
	CALLF(0x45f7, 0x01c5, 0x024f);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(3);
	CALLF(0x4029, 0x033b, 0x025a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(4);
	CALLF(0x4029, 0x024c, 0x0268);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(0xae);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(ESW(0xb0)), 2, 0x3f);
	IC(5);
	if (cond(5))
		goto L_02ab;
	les_bx_ds(DG_CUR_TANK);
	push16(ESW(0x3c));
	les_bx_ds(DG_CUR_TANK);
	push16(ESW(0x3a));
	IC(5);
	CALLF_PTR(0xeef8, 0x028f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x8, rAX);
	(void)alu_sub(BPW(-0x8), 0x50, 0, 2, 0x3f);
	IC(4);
	if (cond(13))
		goto L_02ab;
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(0xb0, sDS);
	SET_ESW(0xae, 0xdd4c);
	IC(3);
L_02ab:;
	IC(1);
	goto L_02ad;
L_02ad:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 0b79:02b1: a ui_play routine (calls player_1606) */
int rw_ui_play_02b1(void)
{
	enter(0x1c);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x02c2);
	SET_BPW(-0x6, 0x0);
	IC(2);
	goto L_02fd;
L_02c9:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0018)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(3);
	if (cond(5))
		goto L_02e9;
	les_bx(-0x4);
	rBX = ESW(0xa0);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe4));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	wrs16(LIN(sSS, rBX), 0x1);
	IC(7);
	goto L_02fd;
L_02e9:;
	les_bx(-0x4);
	rBX = ESW(0xa0);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe4));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	wrs16(LIN(sSS, rBX), 0x0);
	IC(6);
L_02fd:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	IC(7);
	CALLF(0x2b26, 0x1606, 0x030c);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(5)) {
		LOOP(0x02c9);
		goto L_02c9;
	}
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(2);
	goto L_03e6;
L_0318:;
	rAX = DGW(0xef3c);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	SET_BPW(-0x8, rAX);
	SET_BPW(-0x2, 0x0);
	SET_BPW(-0x4, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(7);
	goto L_0368;
L_032d:;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe4));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sSS, rBX); (void)alu_sub(rds16(A), 0x0, 0, 2, 0x8); }
	IC(6);
	if (cond(5))
		goto L_0367;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd576))));
	{ (void)alu_sub(rAX, BPW(-0x8), 0, 2, 0x30); }
	IC(5);
	if (cond(13))
		goto L_0367;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd576))));
	SET_BPW(-0x8, rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x0);
	SET_BPW(-0x2, sDS);
	SET_BPW(-0x4, rAX);
	IC(9);
L_0367:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0368:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x032d);
		goto L_032d;
	}
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0x2)), 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_0378;
	IC(1);
	goto L_03ef;
L_0378:;
	les_bx(-0x4);
	rBX = ESW(0xa0);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe4));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	wrs16(LIN(sSS, rBX), 0x1);
	{ uint32_t A = SSA(rBP + 0x6); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = BPW(0x6);
	{ (void)alu_sub(rAX, 0xffff, 0, 2, 0x8); }
	IC(10);
	if (cond(5))
		goto L_03e5;
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	{ (void)alu_sub(rDX, DGW(0x5184), 0, 2, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_03ab;
	{ (void)alu_sub(rAX, DGW(DG_CUR_TANK), 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_03ab;
	IC(1);
	goto L_03ef;
L_03ab:;
	les_bx_ds(DG_CUR_TANK);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_ESW(0xb0, rDX);
	SET_ESW(0xae, rAX);
	les_bx(-0x4);
	rAX = ESW(0xe);
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(0x3a, rAX);
	les_bx(-0x4);
	rAX = ESW(0x10);
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(0x3c, rAX);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	IC(16);
	goto L_03f5;
L_03e5:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(1);
L_03e6:;
	{ (void)alu_sub(rDI, DGW(0xe340), 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_03ef;
	IC(1);
	LOOP(0x0318);
	goto L_0318;
L_03ef:;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	goto L_03f5;
L_03f5:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* ---- 0ecc (lists): lists for the shop and inventory screens ("$%ld/%d", "%s:") ---- */

/* 0ecc:05f0: a lists routine (calls crt_2d25, gfx_state_028f, listh_0038, fmt_003b, crt_5754, bigint_00e3 and more; calls through a pointer) */
int rw_list_05f0(void)
{
	enter(0x22);
	STACK_CHECK(3, 0x05ff);
	rAX = 0xecc;
	rBX = 0x5e2;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x060a);
	push16(DGW(0xef28));
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xb, 0, 2, 0x1);
	push16(rAX);
	rAX = DGW(0xcc8c);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	push16(DGW(0x518e));
	push16(DGW(0xcc8a));
	IC(10);
	CALLF_PTR(0xef14, 0x0626);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(DGW(0xef22));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x0632);
	rCX = pop16();
	push16(sSS);
	SET_BPW(-0x16, 0x6);
	push16(DGW(0xcaba));
	push16(DGW(0xcab8));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(9);
	CALLF(0x1199, 0x0038, 0x064b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(4);
	CALLF(0x0bb8, 0x003b, 0x0657);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(rDX);
	push16(rAX);
	push16(DGW(0x20be));
	push16(DGW(0x20bc));
	push16(sDS);
	push16(0xe05e);
	IC(8);
	CALLF(0x0110, 0x5754, 0x066d);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x067c);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(sDS);
	push16(0xe05e);
	push16(DGW(0x518e));
	push16(DGW(0xcc8a));
	IC(6);
	CALLF(0x4699, 0x0684, 0x0690);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = BPW(-0x22);
	wrs16(LIN(sSS, 0x0014), rAX);
	leave();
	IC(5);
	return retf();
}

/* 0ecc:0a38: a lists routine (calls dialogs_5260, 3d3f:0230) */
int rw_list_0a38(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	rSI = BPW(0xa);
	STACK_CHECK(6, 0x0a4a);
	push16(0x1);
	push16(rSI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALLF(0x4029, 0x5260, 0x0a58);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x1);
	IC(3);
	CALLF(0x3d3f, 0x0230, 0x0a62);
	rCX = pop16();
	push16(0);
	push16(rSI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(6);
	CALLF(0x4029, 0x5260, 0x0a71);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	goto L_0a78;
L_0a78:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 0ecc:0a7b: a lists routine (calls speaker_0007, mouse_01c5, crt_5754, text_0684, mouse_0147, list_0364 and more; calls through a pointer) */
int rw_list_0a7b(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	STACK_CHECK(6, 0x0a8b);
	(void)alu_sub(DGW(0xcac0), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0aa2;
	push16(0x28);
	push16(0xc8);
	IC(3);
	CALLF(0x4681, 0x0007, 0x0a9c);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_0b7a;
L_0aa2:;
	IC(1);
	CALLF(0x45f7, 0x01c5, 0x0aa7);
	rBX = DGW(0xcab6);
	rBX = (uint16_t)alu_add(rBX, DGW(0xcac2), 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcbae)))));
	push16(DGW(0xcaba));
	push16(DGW(0xcab8));
	IC(8);
	CALL_OWN(0x0364, 0x0ac1);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xef28));
	rBX = DGW(0xcab6);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac8))));
	rAX = (uint16_t)alu_add(rAX, 0xb, 0, 2, 0x0);
	push16(rAX);
	rBX = DGW(0xcab6);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac6))));
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x0);
	push16(rAX);
	rBX = DGW(0xcab6);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac8)))));
	rBX = DGW(0xcab6);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac6)))));
	IC(19);
	CALLF_PTR(0xef14, 0x0b00);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rSI = DGW(0xcab6);
	rSI = (uint16_t)alu_add(rSI, DGW(0xcac2), 0, 2, 0x0);
	rSI = (uint16_t)alu_add(rSI, rSI, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rSI + 0xcbae))));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	push16(sDS);
	push16(0xfa);
	push16(sDS);
	push16(0xe05e);
	IC(15);
	CALLF(0x0110, 0x5754, 0x0b2e);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	push16(sDS);
	push16(0xe05e);
	rBX = DGW(0xcab6);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac8)))));
	rBX = DGW(0xcab6);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac6)))));
	IC(10);
	CALLF(0x4699, 0x0684, 0x0b50);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xcab6));
	IC(5);
	CALL_OWN(0x20d0, 0x0b5c);
	rCX = pop16();
	rDI = rAX;
	{ (void)alu_sub(rDI, DGW(0xcab6), 0, 2, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_0b75;
	push16(rDI);
	push16(DGW(0xcab6));
	IC(4);
	CALL_OWN(0x069c, 0x0b6e);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_DGW(0xcab6, rDI);
	IC(2);
L_0b75:;
	IC(1);
	CALLF(0x45f7, 0x0147, 0x0b7a);
L_0b7a:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_0b7e;
L_0b7e:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 0ecc:0bca: a lists routine (calls crt_2d25, bigint_0000, dialogs_5260, listh_0038, bigint_0153, bigint_00e3 and more) */
int rw_list_0bca(void)
{
	enter(0x2e);
	push16(rSI);
	rSI = BPW(0xa);
	STACK_CHECK(5, 0x0bdd);
	rAX = 0xecc;
	rBX = 0xbac;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x0be8);
	SET_BPW(-0x1e, 0x6);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(5);
	CALLF(0x0c07, 0x0000, 0x0bf7);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(0x1);
	push16(rSI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(6);
	CALLF(0x4029, 0x5260, 0x0c08);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(sSS);
	SET_BPW(-0x1e, 0xe);
	push16(DGW(0xcaba));
	push16(DGW(0xcab8));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(9);
	CALLF(0x1199, 0x0038, 0x0c23);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x0153, 0x0c34);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x0c43);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x1);
	push16(DGW(0xcaba));
	push16(DGW(0xcab8));
	IC(5);
	CALLF(0x3865, 0x0395, 0x0c55);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0);
	push16(rSI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(6);
	CALLF(0x4029, 0x5260, 0x0c66);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	SET_BPW(-0x1e, 0x16);
	push16(DGW(0xcaba));
	push16(DGW(0xcab8));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(8);
	CALLF(0x1199, 0x0038, 0x0c80);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	SET_BPW(-0x2c, sSS);
	SET_BPW(-0x2e, rAX);
	les_bx(-0x4);
	rAX = ESW(0x4);
	les_bx(-0x2e);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ (void)alu_sub(rAX, ESW(0x4), 0, 2, 0x3f); }
	IC(10);
	if (cond(5))
		goto L_0ccc;
	les_bx(-0x4);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	push16(rAX);
	les_bx(-0x2e);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	les_bx(-0x4);
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	IC(12);
	CALLF(0x0110, 0x4cdf, 0x0cc5);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0cd1;
L_0ccc:;
	rAX = 0x1;
	IC(2);
	goto L_0cd3;
L_0cd1:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_0cd3:;
	push16(rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x0ce0);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rAX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_0cf6;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALL_OWN(0x1f3d, 0x0cf3);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_0cf6:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	push16(rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x00e3, 0x0d05);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rAX = BPW(-0x2a);
	wrs16(LIN(sSS, 0x0014), rAX);
	rAX = pop16();
	IC(5);
	goto L_0d12;
L_0d12:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* 0ecc:1f9e: a lists routine (calls crt_2d25, bigint_01bc, listh_0038, bigint_25c9, bigint_00e3) */
int rw_list_1f9e(void)
{
	enter(0x28);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x1faf);
	rAX = 0xecc;
	rBX = 0x1f90;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x1fba);
	les_bx(0xc);
	wr16(LIN(sES, rBX), 0x0);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	SET_BPW(-0x28, 0x0);
	IC(6);
	goto L_2090;
L_1fce:;
	SET_BPW(-0x1a, 0x6);
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x1e);
	rBX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcbae))));
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x21);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1212)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1210)))));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(11);
	CALLF(0x0c07, 0x01bc, 0x1ff0);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBX = rAX;
	sES = rDX;
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(sSS);
	push16(rAX);
	push16(sSS);
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(13);
	CALLF(0x1199, 0x0038, 0x200f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(4);
	CALLF(0x0c07, 0x25c9, 0x201b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_2046;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcbae))));
	{ (void)alu_sub(rAX, DGW(0xd562), 0, 2, 0x8); }
	IC(5);
	if (cond(5))
		goto L_204b;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd562);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(7);
	if (cond(4))
		goto L_204b;
L_2046:;
	rAX = 0x1;
	IC(2);
	goto L_204d;
L_204b:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_204d:;
	push16(rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x205a);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x2069);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rAX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(4);
	if (cond(4))
		goto L_207e;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_207b;
	les_bx(0x8);
	wr16(LIN(sES, rBX), rSI);
	IC(2);
L_207b:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(2);
	goto L_208f;
L_207e:;
	{ (void)alu_sub(rSI, BPW(0x6), 0, 2, 0x38); }
	IC(2);
	if (cond(15))
		goto L_208f;
	les_bx(0xc);
	rAX = BPW(-0x28);
	wr16(LIN(sES, rBX), rAX);
	{ uint32_t A = SSA(rBP - 0x28); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(4);
L_208f:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_2090:;
	{ (void)alu_sub(rSI, DGW(0xcac0), 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_2099;
	IC(1);
	LOOP(0x1fce);
	goto L_1fce;
L_2099:;
	rAX = rDI;
	rDX = BPW(-0x26);
	wrs16(LIN(sSS, 0x0014), rDX);
	IC(4);
	goto L_20a5;
L_20a5:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 0ecc:20d0: a lists routine (calls crt_2d25, gfx_state_028f, bigint_01bc, listh_0038, bigint_25c9, bigint_00e3 and more) */
int rw_list_20d0(void)
{
	enter(0x2a);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x20e1);
	rAX = 0xecc;
	rBX = 0x20c2;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x20ec);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd8));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd6));
	push16(rAX);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, DGW(0xcac2), 0, 2, 0x3f);
	push16(rAX);
	IC(11);
	CALL_OWN(0x1f9e, 0x2102);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_210f;
	rAX = BPW(0x6);
	IC(2);
	goto L_2258;
L_210f:;
	push16(DGW(0xef28));
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x2118);
	rCX = pop16();
	rAX = BPW(-0x2a);
	{ (void)alu_sub(rAX, DGW(0xcac2), 0, 2, 0x3f); }
	IC(4);
	if (cond(13))
		goto L_2128;
	push16(DGW(0xcac2));
	IC(2);
	goto L_212b;
L_2128:;
	push16(BPW(-0x2a));
	IC(1);
L_212b:;
	IC(3);
	CALL_OWN(0x2266, 0x2130);
	rCX = pop16();
	rSI = BPW(-0x2a);
	IC(3);
	goto L_21fb;
L_2137:;
	SET_BPW(-0x1a, 0x6);
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x1e);
	rBX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcbae))));
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x21);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1212)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1210)))));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(11);
	CALLF(0x0c07, 0x01bc, 0x2159);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBX = rAX;
	sES = rDX;
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(sSS);
	push16(rAX);
	push16(sSS);
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(13);
	CALLF(0x1199, 0x0038, 0x2178);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(4);
	CALLF(0x0c07, 0x25c9, 0x2184);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_21af;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcbae))));
	{ (void)alu_sub(rAX, DGW(0xd562), 0, 2, 0x8); }
	IC(5);
	if (cond(5))
		goto L_21b4;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd562);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(7);
	if (cond(4))
		goto L_21b4;
L_21af:;
	rAX = 0x1;
	IC(2);
	goto L_21b6;
L_21b4:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_21b6:;
	push16(rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x21c3);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x21d2);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rAX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(4);
	if (cond(4))
		goto L_21fa;
	{ uint32_t A = DSA(0xcac0); uint32_t r = alu_dec(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	rDI = rSI;
	IC(3);
	goto L_21f3;
L_21e2:;
	rBX = rDI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcbb0))));
	rBX = rDI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xcbae)), rAX);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(7);
L_21f3:;
	{ (void)alu_sub(rDI, DGW(0xcac0), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x21e2);
		goto L_21e2;
	}
	rSI = (uint16_t)alu_dec(rSI, 2, 0x0);
	IC(1);
L_21fa:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_21fb:;
	{ (void)alu_sub(rSI, DGW(0xcac0), 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_2204;
	IC(1);
	LOOP(0x2137);
	goto L_2137;
L_2204:;
	rAX = DGW(0xcac0);
	{ (void)alu_sub(rAX, DGW(0xcabe), 0, 2, 0x30); }
	IC(3);
	if (cond(13))
		goto L_2226;
	SET_DGW(0xcac2, 0x0);
	(void)alu_sub(DGW(0xcabc), 0x0, 0, 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_2226;
	SET_DGW(0x00e2, 0x1);
	SET_DGW(0xcabc, 0x0);
	IC(2);
L_2226:;
	rAX = DGW(0xcac2);
	{ uint32_t A = SSA(rBP - 0x28); uint32_t r = alu_sub(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(3);
	goto L_223b;
L_222e:;
	rAX = DGW(0xcabe);
	{ uint32_t A = SSA(rBP - 0x28); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = DGW(0xcabe);
	{ uint32_t A = DSA(0xcac2); uint32_t r = alu_sub(rd16(A), rAX, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(4);
L_223b:;
	(void)alu_sub(BPW(-0x28), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(12)) {
		LOOP(0x222e);
		goto L_222e;
	}
	push16(DGW(0xef22));
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x224a);
	rCX = pop16();
	push16(DGW(0xcac2));
	IC(5);
	CALL_OWN(0x2266, 0x2254);
	rCX = pop16();
	rAX = BPW(-0x28);
	IC(2);
L_2258:;
	rDX = BPW(-0x26);
	wrs16(LIN(sSS, 0x0014), rDX);
	IC(3);
	goto L_2262;
L_2262:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 0ecc:277a: a lists routine (calls crt_2d25, bigint_01bc, 0110:4cdf, bigint_00e3, listh_0038, bigint_13cc and more) */
int rw_list_277a(void)
{
	enter(0x32);
	push16(rSI);
	STACK_CHECK(4, 0x278a);
	rAX = 0xecc;
	rBX = 0x2764;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x2795);
	(void)alu_sub(DGW(DG_CFG_STATUS_BAR), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_279f;
	IC(1);
	goto L_28db;
L_279f:;
	SET_BPW(-0x26, 0x6);
	push16(0);
	push16(0);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x01bc, 0x27b2);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	les_bx_ds(0xcc76);
	rAX = ESW(0x4);
	les_bx(-0x4);
	{ (void)alu_sub(rAX, ESW(0x4), 0, 2, 0x8); }
	IC(6);
	if (cond(5))
		goto L_27f7;
	les_bx_ds(0xcc76);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	push16(rAX);
	les_bx(-0x4);
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	les_bx_ds(0xcc76);
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	IC(11);
	CALLF(0x0110, 0x4cdf, 0x27eb);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_27f7;
	rAX = 0x1;
	IC(2);
	goto L_27f9;
L_27f7:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_27f9:;
	push16(rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x2806);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rAX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_2813;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_28b4;
L_2813:;
	push16(sSS);
	SET_BPW(-0x26, 0xe);
	push16(sDS);
	push16(0xcc76);
	push16(sSS);
	push16(sSS);
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(12);
	CALLF(0x1199, 0x0038, 0x282f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	push16(0);
	push16(0xa);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(9);
	CALLF(0x0c07, 0x01bc, 0x2844);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(sSS);
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	IC(8);
	CALLF(0x0c07, 0x13cc, 0x2856);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffec));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x2526, 0x2867);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffec));
	push16(rAX);
	IC(4);
	CALLF(0x0c07, 0x27d8, 0x2873);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rSI = rAX;
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffec));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x00e3, 0x2884);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x2893);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x28a2);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x28b1);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_28b4:;
	les_bx(0x6);
	push16(ESW(0x1a));
	push16(rSI);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xd, 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0xa0);
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xcc80), 0, 2, 0x3f);
	push16(rAX);
	IC(12);
	CALLF(0x3359, 0x05f2, 0x28d8);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(1);
L_28db:;
	rAX = BPW(-0x32);
	wrs16(LIN(sSS, 0x0014), rAX);
	IC(3);
	goto L_28e4;
L_28e4:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* 0ecc:2938: a lists routine (calls crt_2d25, bigint_01bc, 0110:4cdf, bigint_00e3, 1199:00de, bigint_13cc and more) */
int rw_list_2938(void)
{
	enter(0x32);
	push16(rSI);
	STACK_CHECK(4, 0x2948);
	rAX = 0xecc;
	rBX = 0x2922;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x2953);
	(void)alu_sub(DGW(DG_CFG_STATUS_BAR), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_295d;
	IC(1);
	goto L_2a99;
L_295d:;
	SET_BPW(-0x26, 0x6);
	push16(0);
	push16(0);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x01bc, 0x2970);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	les_bx_ds(0xcc7a);
	rAX = ESW(0x4);
	les_bx(-0x4);
	{ (void)alu_sub(rAX, ESW(0x4), 0, 2, 0x8); }
	IC(6);
	if (cond(5))
		goto L_29b5;
	les_bx_ds(0xcc7a);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	push16(rAX);
	les_bx(-0x4);
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	les_bx_ds(0xcc7a);
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	IC(11);
	CALLF(0x0110, 0x4cdf, 0x29a9);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_29b5;
	rAX = 0x1;
	IC(2);
	goto L_29b7;
L_29b5:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_29b7:;
	push16(rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x29c4);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rAX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_29d1;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_2a72;
L_29d1:;
	push16(sSS);
	SET_BPW(-0x26, 0xe);
	push16(sDS);
	push16(0xcc7a);
	push16(sSS);
	push16(0);
	push16(0xa);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(11);
	CALLF(0x0c07, 0x01bc, 0x29ea);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(sSS);
	push16(rAX);
	push16(sSS);
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(11);
	CALLF(0x1199, 0x00de, 0x2a03);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x13cc, 0x2a14);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffec));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x2526, 0x2a25);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffec));
	push16(rAX);
	IC(4);
	CALLF(0x0c07, 0x27d8, 0x2a31);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rSI = rAX;
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffec));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x00e3, 0x2a42);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x2a51);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x2a60);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x2a6f);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_2a72:;
	les_bx(0x6);
	push16(ESW(0x1a));
	push16(rSI);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xd, 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0xa0);
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xcc84), 0, 2, 0x3f);
	push16(rAX);
	IC(12);
	CALLF(0x3359, 0x05f2, 0x2a96);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(1);
L_2a99:;
	rAX = BPW(-0x32);
	wrs16(LIN(sSS, 0x0014), rAX);
	IC(3);
	goto L_2aa2;
L_2aa2:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* 0ecc:2aee: a lists routine (calls crt_2d25, bigint_01bc, listh_0038, bigint_26d0, bigint_00e3, bigint_0153 and more) */
int rw_list_2aee(void)
{
	enter(0x2a);
	push16(rSI);
	STACK_CHECK(4, 0x2afe);
	rAX = 0xecc;
	rBX = 0x2ad0;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x2b09);
	SET_BPW(-0x1e, 0x6);
	push16(0);
	push16(0);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x01bc, 0x2b1c);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_STATUS_BAR), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_2b29;
	IC(1);
	goto L_2c0c;
L_2b29:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_2bb1;
L_2b2e:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(sSS);
	SET_BPW(-0x1e, 0xe);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x3f);
	push16(sDS);
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(14);
	CALLF(0x1199, 0x0038, 0x2b4e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(4);
	CALLF(0x0c07, 0x26d0, 0x2b5a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x00e3, 0x2b6a);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rAX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(4);
	if (cond(4))
		goto L_2bb0;
	push16(sSS);
	SET_BPW(-0x1e, 0x16);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x3f);
	push16(sDS);
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(11);
	CALLF(0x1199, 0x0038, 0x2b8d);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x0153, 0x2b9e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x2bad);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_2bb0:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_2bb1:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_2bba;
	IC(1);
	LOOP(0x2b2e);
	goto L_2b2e;
L_2bba:;
	push16(sDS);
	push16(0xcc76);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x26d0, 0x2bc8);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_2bff;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(sDS);
	push16(0xcc76);
	IC(6);
	CALLF(0x0c07, 0x0153, 0x2bdd);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(3);
	goto L_2bf7;
L_2be4:;
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x3f);
	push16(sDS);
	push16(rAX);
	IC(7);
	CALL_OWN(0x277a, 0x2bf3);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_2bf7:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x2be4);
		goto L_2be4;
	}
	IC(1);
	goto L_2c0c;
L_2bff:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALL_OWN(0x277a, 0x2c09);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_2c0c:;
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(5);
	CALLF(0x0c07, 0x00e3, 0x2c18);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rDX = BPW(-0x2a);
	wrs16(LIN(sSS, 0x0014), rDX);
	IC(4);
	goto L_2c25;
L_2c25:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* ---- 1199 (list_help): list helpers that 0ecc, the score and the player code share ---- */

/* 1199:00de: a list_help routine (calls crt_2d25, bigint_0089) */
int rw_listh_00de(void)
{
	enter(0x1e);
	STACK_CHECK(3, 0x00ed);
	rAX = 0x1199;
	rBX = 0xd0;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x00f8);
	SET_BPW(-0x12, 0x6);
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_add(rAX, 0xc2, 0, 2, 0x3f);
	push16(BPW(0xc));
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(8);
	CALLF(0x0c07, 0x0089, 0x0112);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBX = rAX;
	sES = rDX;
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	rBX = BPW(-0x1e);
	wrs16(LIN(sSS, 0x0014), rBX);
	leave();
	IC(9);
	return retf();
}

/* ---- 13b5 (config): reads and writes scorch.cfg (MAXROUNDS, SOUND, GRAPHICS_MODE ...) ---- */

/* 13b5:141a: a config routine (calls mouse_01c5, text_0b87, 157a:049d, gfx_save_000d, gfx_util_000b, gfx_state_028f and more; floating point) */
int rw_config_141a(void)
{
	enter(0xe);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x142b);
	IC(1);
	CALLF(0x45f7, 0x01c5, 0x1430);
	SET_BPW(-0x6, 0x41);
	push16(DGW(0x2382));
	push16(DGW(0x2380));
	IC(4);
	CALLF(0x4699, 0x0b87, 0x1442);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x8, rAX);
	rAX = BPW(-0x8);
	rAX = (uint16_t)alu_add(rAX, 0x28, 0, 2, 0x0);
	rSI = rAX;
	rAX = DGW(0xef3e);
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	rDI = rAX;
	rAX = DGW(0xef3a);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x6), 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x3f);
	SET_BPW(-0xa, rAX);
	IC(14);
	CALLF(0x157a, 0x049d, 0x1469);
	SET_BPW(-0xc, rDX);
	SET_BPW(-0xe, rAX);
	rAX = BPW(-0xe);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0xc)), 2, 0x3f);
	IC(5);
	if (cond(5))
		goto L_147a;
	IC(1);
	goto L_1c57;
L_147a:;
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x6), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(-0xa));
	push16(rDI);
	IC(9);
	CALLF(0x3fe0, 0x000d, 0x148f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	push16(DGW(0xef28));
	push16(BPW(-0x6));
	push16(rSI);
	push16(BPW(-0xa));
	push16(rDI);
	IC(9);
	CALLF(0x3ebb, 0x000b, 0x14a9);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(DGW(0xef22));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x14b5);
	rCX = pop16();
	push16(DGW(0x2382));
	push16(DGW(0x2380));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x8), 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x3f);
	push16(rAX);
	IC(12);
	CALLF(0x4699, 0x0684, 0x14d4);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(DGW(0x2386));
	push16(DGW(0x2384));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_add(rAX, 0x1d, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0x2386));
	push16(DGW(0x2384));
	IC(9);
	CALLF(0x4699, 0x0b87, 0x14f3);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDX = rSI;
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x0);
	rDX = (uint16_t)alu_shift(26, rDX, 1, 2, 0x0);
	rDX = (uint16_t)alu_add(rDX, rDI, 0, 2, 0x3f);
	push16(rDX);
	IC(7);
	CALLF(0x4699, 0x0684, 0x1504);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(sDS);
	push16(0x5b6);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(6);
	CALLF(0x0110, 0x45db, 0x1516);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(sDS);
	push16(0x5b9);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(6);
	CALLF(0x0110, 0x45db, 0x1528);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(sDS);
	push16(0x5fb);
	push16(sDS);
	push16(0x5c7);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(8);
	CALLF(0x0110, 0x45db, 0x153e);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(sDS);
	push16(0x600);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(6);
	CALLF(0x0110, 0x45db, 0x1550);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(sDS);
	push16(0x62a);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(6);
	CALLF(0x0110, 0x45db, 0x1562);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(sDS);
	push16(0x666);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(6);
	CALLF(0x0110, 0x45db, 0x1574);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(sDS);
	push16(0x669);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(6);
	CALLF(0x0110, 0x45db, 0x1586);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(sDS);
	push16(0x6ab);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(6);
	CALLF(0x0110, 0x45db, 0x1598);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(sDS);
	push16(0x6f3);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(6);
	CALLF(0x0110, 0x45db, 0x15aa);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(sDS);
	push16(0x741);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(6);
	CALLF(0x0110, 0x45db, 0x15bc);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(sDS);
	push16(0x78c);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(6);
	CALLF(0x0110, 0x45db, 0x15ce);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(DG_CFG_MAXPLAYERS));
	push16(sDS);
	push16(0x78f);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(7);
	CALLF(0x0110, 0x45db, 0x15e4);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(DGW(DG_CFG_MAXROUNDS));
	push16(sDS);
	push16(0x79e);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(7);
	CALLF(0x0110, 0x45db, 0x15fa);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x1, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_160d;
	rDX = DGW(0x20ce);
	rAX = DGW(0x20cc);
	IC(3);
	goto L_1614;
L_160d:;
	rDX = DGW(0x20ca);
	rAX = DGW(0x20c8);
	IC(2);
L_1614:;
	push16(rDX);
	push16(rAX);
	push16(sDS);
	push16(0x7ac);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(7);
	CALLF(0x0110, 0x45db, 0x1625);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rBX = DGW(DG_CFG_FLY_SOUND);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x62b6)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x62b4)))));
	push16(sDS);
	push16(0x7b6);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(10);
	CALLF(0x0110, 0x45db, 0x1646);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x1e);
	rBX = DGW(0x6312);
	rBX = (uint16_t)alu_imul(rBX, 0x44, 2, 0x21);
	IC(3);
	if (unlikely(hal_on) && hal_run(HAL_modes_names_save))
		goto L_1658;
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6b68)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6b66)))));
	IC(2);
L_1658:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_modes_names_save);
	push16(sDS);
	push16(0x7c4);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(5);
	CALLF(0x0110, 0x45db, 0x1667);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_BIOS_KEYBOARD), 0x1, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_167a;
	rDX = DGW(0x20ce);
	rAX = DGW(0x20cc);
	IC(3);
	goto L_1681;
L_167a:;
	rDX = DGW(0x20ca);
	rAX = DGW(0x20c8);
	IC(2);
L_1681:;
	push16(rDX);
	push16(rAX);
	push16(sDS);
	push16(0x7d6);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(7);
	CALLF(0x0110, 0x45db, 0x1692);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_LOWMEM), 0x1, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_16a5;
	rDX = DGW(0x20ce);
	rAX = DGW(0x20cc);
	IC(3);
	goto L_16ac;
L_16a5:;
	rDX = DGW(0x20ca);
	rAX = DGW(0x20c8);
	IC(2);
L_16ac:;
	push16(rDX);
	push16(rAX);
	push16(sDS);
	push16(0x7e8);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(7);
	CALLF(0x0110, 0x45db, 0x16bd);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_POINTER), 0x1, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_16ce;
	rDX = sDS;
	rAX = 0x7ff;
	IC(3);
	goto L_16e1;
L_16ce:;
	(void)alu_sub(DGW(0x6e42), 0x1, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_16dc;
	rDX = sDS;
	rAX = 0x805;
	IC(3);
	goto L_16e1;
L_16dc:;
	rDX = sDS;
	rAX = 0x80e;
	IC(2);
L_16e1:;
	push16(rDX);
	push16(rAX);
	push16(sDS);
	push16(0x7f3);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(7);
	CALLF(0x0110, 0x45db, 0x16f2);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	x87_fld_m64(DSA(0x6e2e));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x1a), 1);
	push16(sDS);
	push16(0x813);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(10);
	CALLF(0x0110, 0x45db, 0x1712);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(DGW(DG_CFG_FIRE_DELAY));
	push16(sDS);
	push16(0x825);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(7);
	CALLF(0x0110, 0x45db, 0x1728);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(DGW(DG_CFG_FALLING_DELAY));
	push16(sDS);
	push16(0x834);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(7);
	CALLF(0x0110, 0x45db, 0x173e);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	x87_fld_m64(DSA(0x5190));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x1a), 1);
	push16(sDS);
	push16(0x846);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(10);
	CALLF(0x0110, 0x45db, 0x175e);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(DGW(DG_CFG_INITIAL_CASH + 2));
	push16(DGW(DG_CFG_INITIAL_CASH));
	push16(sDS);
	push16(0x859);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(8);
	CALLF(0x0110, 0x45db, 0x1778);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_COMPUTERS_BUY), 0x1, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_178b;
	rDX = DGW(0x20ce);
	rAX = DGW(0x20cc);
	IC(3);
	goto L_1792;
L_178b:;
	rDX = DGW(0x20ca);
	rAX = DGW(0x20c8);
	IC(2);
L_1792:;
	push16(rDX);
	push16(rAX);
	push16(sDS);
	push16(0x86b);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(7);
	CALLF(0x0110, 0x45db, 0x17a3);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_FREE_MARKET), 0x1, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_17b6;
	rDX = DGW(0x20ce);
	rAX = DGW(0x20cc);
	IC(3);
	goto L_17bd;
L_17b6:;
	rDX = DGW(0x20ca);
	rAX = DGW(0x20c8);
	IC(2);
L_17bd:;
	push16(rDX);
	push16(rAX);
	push16(sDS);
	push16(0x87d);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(7);
	CALLF(0x0110, 0x45db, 0x17ce);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rBX = DGW(DG_CFG_SCORING);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x628a)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6288)))));
	push16(sDS);
	push16(0x88d);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(10);
	CALLF(0x0110, 0x45db, 0x17ef);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(DGW(DG_CFG_AIR_VISCOSITY));
	push16(sDS);
	push16(0x899);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(7);
	CALLF(0x0110, 0x45db, 0x1805);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	x87_fld_m64(DSA(0x512a));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x1a), 1);
	push16(sDS);
	push16(0x8ab);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(10);
	CALLF(0x0110, 0x45db, 0x1825);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x0);
	rAX = 0x64;
	rAX = (uint16_t)alu_sub(rAX, DGW(DG_CFG_SUSPEND_DIRT), 0, 2, 0x3f);
	push16(rAX);
	push16(sDS);
	push16(0x8b8);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(9);
	CALLF(0x0110, 0x45db, 0x183f);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_FALLING_TANKS), 0x1, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_1852;
	rDX = DGW(0x20ce);
	rAX = DGW(0x20cc);
	IC(3);
	goto L_1859;
L_1852:;
	rDX = DGW(0x20ca);
	rAX = DGW(0x20c8);
	IC(2);
L_1859:;
	push16(rDX);
	push16(rAX);
	push16(sDS);
	push16(0x8c9);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(7);
	CALLF(0x0110, 0x45db, 0x186a);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(DGW(DG_CFG_EDGES_EXTEND));
	push16(sDS);
	push16(0x8db);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(7);
	CALLF(0x0110, 0x45db, 0x1880);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	rBX = DGW(DG_CFG_ELASTIC);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6296)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6294)))));
	push16(sDS);
	push16(0x8ec);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(10);
	CALLF(0x0110, 0x45db, 0x18a1);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rBX = DGW(DG_CFG_SKY);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x621e)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x621c)))));
	push16(sDS);
	push16(0x8f8);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(10);
	CALLF(0x0110, 0x45db, 0x18c2);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(DGW(DG_CFG_MAX_WIND));
	push16(sDS);
	push16(0x900);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(7);
	CALLF(0x0110, 0x45db, 0x18d8);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_CHANGING_WIND), 0x1, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_18eb;
	rDX = DGW(0x20ce);
	rAX = DGW(0x20cc);
	IC(3);
	goto L_18f2;
L_18eb:;
	rDX = DGW(0x20ca);
	rAX = DGW(0x20c8);
	IC(2);
L_18f2:;
	push16(rDX);
	push16(rAX);
	push16(sDS);
	push16(0x90d);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(7);
	CALLF(0x0110, 0x45db, 0x1903);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_HOSTILE_ENVIRONMENT), 0x1, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_1916;
	rDX = DGW(0x20ce);
	rAX = DGW(0x20cc);
	IC(3);
	goto L_191d;
L_1916:;
	rDX = DGW(0x20ca);
	rAX = DGW(0x20c8);
	IC(2);
L_191d:;
	push16(rDX);
	push16(rAX);
	push16(sDS);
	push16(0x91f);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(7);
	CALLF(0x0110, 0x45db, 0x192e);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(DGW(DG_CFG_LAND1));
	push16(sDS);
	push16(0x937);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(7);
	CALLF(0x0110, 0x45db, 0x1944);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(DGW(DG_CFG_LAND2));
	push16(sDS);
	push16(0x941);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(7);
	CALLF(0x0110, 0x45db, 0x195a);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_FLATLAND), 0x1, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_196d;
	rDX = DGW(0x20ce);
	rAX = DGW(0x20cc);
	IC(3);
	goto L_1974;
L_196d:;
	rDX = DGW(0x20ca);
	rAX = DGW(0x20c8);
	IC(2);
L_1974:;
	push16(rDX);
	push16(rAX);
	push16(sDS);
	push16(0x94b);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(7);
	CALLF(0x0110, 0x45db, 0x1985);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_RANDOM_LAND), 0x1, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_1998;
	rDX = DGW(0x20ce);
	rAX = DGW(0x20cc);
	IC(3);
	goto L_199f;
L_1998:;
	rDX = DGW(0x20ca);
	rAX = DGW(0x20c8);
	IC(2);
L_199f:;
	push16(rDX);
	push16(rAX);
	push16(sDS);
	push16(0x958);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(7);
	CALLF(0x0110, 0x45db, 0x19b0);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	x87_fld_m64(DSA(0x5132));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x1a), 1);
	push16(sDS);
	push16(0x968);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(10);
	CALLF(0x0110, 0x45db, 0x19d0);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_FAST_COMPUTERS), 0x1, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_19e3;
	rDX = DGW(0x20ce);
	rAX = DGW(0x20cc);
	IC(3);
	goto L_19ea;
L_19e3:;
	rDX = DGW(0x20ca);
	rAX = DGW(0x20c8);
	IC(2);
L_19ea:;
	push16(rDX);
	push16(rAX);
	push16(sDS);
	push16(0x978);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(7);
	CALLF(0x0110, 0x45db, 0x19fb);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rBX = DGW(DG_CFG_TALKING_TANKS);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x62da)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x62d8)))));
	push16(sDS);
	push16(0x98b);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(10);
	CALLF(0x0110, 0x45db, 0x1a1c);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(DGW(DG_CFG_TALK_PROBABILITY));
	push16(sDS);
	push16(0x99d);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(7);
	CALLF(0x0110, 0x45db, 0x1a32);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(DGW(DG_CFG_TALK_DELAY));
	push16(sDS);
	push16(0x9b2);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(7);
	CALLF(0x0110, 0x45db, 0x1a48);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(sDS);
	push16(0xecd8);
	push16(sDS);
	push16(0x9c1);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(8);
	CALLF(0x0110, 0x45db, 0x1a5e);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(sDS);
	push16(0xed18);
	push16(sDS);
	push16(0x9d5);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(8);
	CALLF(0x0110, 0x45db, 0x1a74);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rBX = DGW(DG_CFG_DIE_COMMENTS);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x62f6)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x62f4)))));
	push16(sDS);
	push16(0x9e6);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(10);
	CALLF(0x0110, 0x45db, 0x1a95);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_STATUS_BAR), 0x1, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_1aa8;
	rDX = DGW(0x20ce);
	rAX = DGW(0x20cc);
	IC(3);
	goto L_1aaf;
L_1aa8:;
	rDX = DGW(0x20ca);
	rAX = DGW(0x20c8);
	IC(2);
L_1aaf:;
	push16(rDX);
	push16(rAX);
	push16(sDS);
	push16(0x9f4);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(7);
	CALLF(0x0110, 0x45db, 0x1ac0);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rBX = DGW(DG_CFG_PLAY_ORDER);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x62e6)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x62e4)))));
	push16(sDS);
	push16(0xa03);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(10);
	CALLF(0x0110, 0x45db, 0x1ae1);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rBX = DGW(DG_CFG_TEAM_MODE);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6302)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6300)))));
	push16(sDS);
	push16(0xa12);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(10);
	CALLF(0x0110, 0x45db, 0x1b02);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(DGW(DG_CFG_ARMS));
	push16(sDS);
	push16(0xa20);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(7);
	CALLF(0x0110, 0x45db, 0x1b18);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	rBX = DGW(DG_CFG_BOMB_ICON);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x62c2)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x62c0)))));
	push16(sDS);
	push16(0xa29);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(10);
	CALLF(0x0110, 0x45db, 0x1b39);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_TUNNELLING), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_1b4c;
	rDX = DGW(0x20ca);
	rAX = DGW(0x20c8);
	IC(3);
	goto L_1b53;
L_1b4c:;
	rDX = DGW(0x20ce);
	rAX = DGW(0x20cc);
	IC(2);
L_1b53:;
	push16(rDX);
	push16(rAX);
	push16(sDS);
	push16(0xa37);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(7);
	CALLF(0x0110, 0x45db, 0x1b64);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rBX = DGW(DG_CFG_EXPLOSION_SCALE);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x62ce)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x62cc)))));
	push16(sDS);
	push16(0xa46);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(10);
	CALLF(0x0110, 0x45db, 0x1b85);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_TRACE), 0x1, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_1b98;
	rDX = DGW(0x20ce);
	rAX = DGW(0x20cc);
	IC(3);
	goto L_1b9f;
L_1b98:;
	rDX = DGW(0x20ca);
	rAX = DGW(0x20c8);
	IC(2);
L_1b9f:;
	push16(rDX);
	push16(rAX);
	push16(sDS);
	push16(0xa5a);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(7);
	CALLF(0x0110, 0x45db, 0x1bb0);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_EXTRA_DIRT), 0x1, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_1bc3;
	rDX = DGW(0x20ce);
	rAX = DGW(0x20cc);
	IC(3);
	goto L_1bca;
L_1bc3:;
	rDX = DGW(0x20ca);
	rAX = DGW(0x20c8);
	IC(2);
L_1bca:;
	push16(rDX);
	push16(rAX);
	push16(sDS);
	push16(0xa64);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(7);
	CALLF(0x0110, 0x45db, 0x1bdb);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_USELESS_ITEMS), 0x1, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_1bee;
	rDX = DGW(0x20ce);
	rAX = DGW(0x20cc);
	IC(3);
	goto L_1bf5;
L_1bee:;
	rDX = DGW(0x20ca);
	rAX = DGW(0x20c8);
	IC(2);
L_1bf5:;
	push16(rDX);
	push16(rAX);
	push16(sDS);
	push16(0xa73);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(7);
	CALLF(0x0110, 0x45db, 0x1c06);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_DAMAGE_TANKS_ON_IMPACT), 0x1, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_1c19;
	rDX = DGW(0x20ce);
	rAX = DGW(0x20cc);
	IC(3);
	goto L_1c20;
L_1c19:;
	rDX = DGW(0x20ca);
	rAX = DGW(0x20c8);
	IC(2);
L_1c20:;
	push16(rDX);
	push16(rAX);
	push16(sDS);
	push16(0xa85);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(7);
	CALLF(0x0110, 0x45db, 0x1c31);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(4);
	CALLF(0x0110, 0x40d0, 0x1c3f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(4);
	CALLF(0x3fe0, 0x01f4, 0x1c4d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	CALLF(0x45f7, 0x0147, 0x1c55);
	IC(1);
	goto L_1c57;
L_1c57:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* ---- 157a (cfg_file): writes the settings file safely (".bak", "w+t") ---- */

/* 157a:049d: a cfg_file routine (calls crt_584d, 0110:598c, crt_579f, 0110:2212, 0110:55cf, mouse_0147 and more) */
int rw_cfg_049d(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x8);
	STACK_CHECK(3, 0x04ac);
	IC(2);
	CALL_OWN(0x009f, 0x04b0);
	push16(DGW(0x0aa2));
	push16(DGW(0x0aa0));
	IC(4);
	CALL_OWN(0x0470, 0x04bc);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_04c6;
	IC(1);
	goto L_0563;
L_04c6:;
	a_[3] = DGW(0x0aa2);
	a_[2] = DGW(0x0aa0);
	a_[1] = sDS;
	a_[0] = 0xcc9e;
	IC(5);
	LIB_CALL(4, L_STRCPY, CALLF(0x0110, 0x584d, 0x04d7), 0x04d7, lib_strcpy(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	(void)alu_add((uint16_t)(rSP - 0x8), 0x8, 0, 2, 0x3f);
	push16(0x2e);
	push16(sDS);
	push16(0xcc9e);
	IC(5);
	CALLF(0x0110, 0x598c, 0x04e5);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0x2)), 2, 0x3f);
	IC(6);
	if (cond(5))
		goto L_0505;
	push16(sDS);
	push16(0xac7);
	push16(sDS);
	push16(0xcc9e);
	IC(5);
	CALLF(0x0110, 0x579f, 0x0503);
	IC(1);
	goto L_0514;
L_0505:;
	push16(sDS);
	push16(0xacc);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(5);
	CALLF(0x0110, 0x584d, 0x0514);
L_0514:;
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(sDS);
	push16(0xcc9e);
	IC(4);
	CALLF(0x0110, 0x2212, 0x0520);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(sDS);
	push16(0xcc9e);
	push16(DGW(0x0aa2));
	push16(DGW(0x0aa0));
	IC(6);
	CALLF(0x0110, 0x55cf, 0x0534);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0xffff, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_0563;
	IC(1);
	CALLF(0x45f7, 0x0147, 0x0541);
	push16(sDS);
	push16(0xcc9e);
	push16(DGW(0x0aa2));
	push16(DGW(0x0aa0));
	push16(DGW(0x23d2));
	push16(DGW(0x23d0));
	IC(7);
	CALLF(0x311b, 0x033a, 0x055a);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	leave();
	IC(5);
	return retf();
L_0563:;
	push16(sDS);
	push16(0xad1);
	push16(DGW(0x0aa2));
	push16(DGW(0x0aa0));
	IC(5);
	CALLF(0x0110, 0x45a2, 0x0574);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	SET_BPW(-0x6, rDX);
	SET_BPW(-0x8, rAX);
	rAX = BPW(-0x8);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0x6)), 2, 0x3f);
	IC(6);
	if (cond(5))
		goto L_05a4;
	IC(1);
	CALLF(0x45f7, 0x0147, 0x058a);
	push16(DGW(0x0aa2));
	push16(DGW(0x0aa0));
	push16(DGW(0x239e));
	push16(DGW(0x239c));
	IC(5);
	CALLF(0x311b, 0x033a, 0x059f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_05aa;
L_05a4:;
	SET_DGW(0x0aa8, 0x1);
	IC(1);
L_05aa:;
	rDX = BPW(-0x6);
	rAX = BPW(-0x8);
	leave();
	IC(4);
	return retf();
}

/* ---- 18b8 (extras): source file extras.cpp: the extra items and their dialog ---- */

/* 18b8:000d: a extras routine (no calls) */
int rw_extras_000d(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x001b);
	(void)alu_sub(DGW(0x5108), 0x1, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_0024;
	IC(1);
	goto L_0049;
L_0024:;
	rAX = DGW(0x1be4);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x0);
	rDX = rAX;
	IC(4);
	goto L_003f;
L_002e:;
	rBX = rDX;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1be6)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_003e;
	rAX = 0x1;
	rBP = pop16();
	IC(3);
	return retf();
L_003e:;
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	IC(1);
L_003f:;
	rAX = DGW(0x1be4);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	{ (void)alu_sub(rAX, rDX, 0, 2, 0x38); }
	IC(5);
	if (cond(15)) {
		LOOP(0x002e);
		goto L_002e;
	}
L_0049:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 18b8:004f: a extras routine (no calls) */
int rw_extras_004f(void)
{
	enter(0x4);
	STACK_CHECK(3, 0x005e);
	les_bx_ds(0xe1de);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x000e)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x30); }
	IC(3);
	if (cond(13))
		goto L_0079;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0096)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_0077;
	IC(1);
	goto L_00b1;
L_0077:;
	IC(1);
	goto L_00b6;
L_0079:;
	les_bx_ds(DG_CUR_TANK);
	rDX = ESW(0xc8);
	rAX = ESW(0xc6);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	{ (void)alu_sub(rDX, DGW(0xe1e0), 0, 2, 0x3f); }
	IC(9);
	if (cond(5))
		goto L_00b1;
	{ (void)alu_sub(rAX, DGW(0xe1de), 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_00b1;
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(0x96);
	les_bx(-0x4);
	{ (void)alu_sub(rAX, ESW(0x2), 0, 2, 0x3f); }
	IC(5);
	if (cond(4))
		goto L_00b6;
L_00b1:;
	rAX = 0x1;
	leave();
	IC(3);
	return retf();
L_00b6:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	leave();
	IC(3);
	return retf();
}

/* 18b8:00f2: a extras routine (calls 2b26:06be, player_06e9) */
int rw_extras_00f2(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0100);
	(void)alu_sub(DGW(0x5108), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0134;
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(3);
	CALLF(0x2b26, 0x06be, 0x0114);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0134;
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(3);
	CALLF(0x2b26, 0x06e9, 0x0128);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(14))
		goto L_0134;
	rAX = 0x1;
	rBP = pop16();
	IC(3);
	return retf();
L_0134:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 18b8:013a: a extras routine (no calls) */
int rw_extras_013a(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0148);
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd554);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(7);
	if (cond(14))
		goto L_0163;
	rAX = 0x1;
	rBP = pop16();
	IC(3);
	return retf();
L_0163:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 18b8:0169: a extras routine (no calls) */
int rw_extras_0169(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0177);
	(void)alu_sub(DGW(0x5108), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_0199;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd566);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(7);
	if (cond(14))
		goto L_0199;
	rAX = 0x1;
	rBP = pop16();
	IC(3);
	return retf();
L_0199:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 18b8:01c5: a extras routine (no calls) */
int rw_extras_01c5(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x01d3);
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0028)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_01e3;
	rAX = 0x1;
	rBP = pop16();
	IC(3);
	return retf();
L_01e3:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 18b8:01e9: a extras routine (no calls) */
int rw_extras_01e9(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x01f7);
	rDX = 0x1;
	IC(2);
	goto L_0234;
L_01fc:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rDX;
	rAX = (uint16_t)alu_add(rAX, DGW(0xd548), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(8);
	if (cond(4))
		goto L_0225;
	rBX = DGW(0x1be4);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x1be8)), 0x1);
	IC(5);
	goto L_0233;
L_0225:;
	rBX = DGW(0x1be4);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x1be8)), 0x0);
	IC(4);
L_0233:;
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	IC(1);
L_0234:;
	{ (void)alu_sub(rDX, DGW(0x1be4), 0, 2, 0x3f); }
	IC(2);
	if (cond(14)) {
		LOOP(0x01fc);
		goto L_01fc;
	}
	rBP = pop16();
	IC(2);
	return retf();
}

/* 18b8:023e: a extras routine (calls text_0b87, gfx_util_0180, gfx_state_028f, text_0684, icons_0210, player_06e9 and more; calls through a pointer) */
int rw_extras_023e(void)
{
	enter(0x2);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x024f);
	les_bx_ds(DG_CUR_TANK);
	push16(ESW(0x1a));
	les_bx_ds(0xce4c);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_add(rAX, 0x20, 0, 2, 0x0);
	push16(rAX);
	les_bx_ds(0xce4c);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, 0xfffc, 0, 2, 0x0);
	push16(rAX);
	les_bx_ds(0xce4c);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, 0x4, 0, 2, 0x3f);
	push16(rAX);
	IC(15);
	CALLF_PTR(0xef0c, 0x027e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	les_bx_ds(DG_CUR_TANK);
	push16(ESW(0x1a));
	les_bx_ds(0xce4c);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_add(rAX, 0x57, 0, 2, 0x0);
	push16(rAX);
	les_bx_ds(0xce4c);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, 0xfffc, 0, 2, 0x0);
	push16(rAX);
	les_bx_ds(0xce4c);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, 0x4, 0, 2, 0x3f);
	push16(rAX);
	IC(16);
	CALLF_PTR(0xef0c, 0x02b0);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	les_bx_ds(DG_CUR_TANK);
	push16(ESW(0x1a));
	les_bx_ds(0xce4c);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_add(rAX, 0x7c, 0, 2, 0x0);
	push16(rAX);
	les_bx_ds(0xce4c);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, 0xfffc, 0, 2, 0x0);
	push16(rAX);
	les_bx_ds(0xce4c);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, 0x4, 0, 2, 0x3f);
	push16(rAX);
	IC(16);
	CALLF_PTR(0xef0c, 0x02e2);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	(void)alu_sub(DGW(0x5108), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_02ef;
	IC(1);
	goto L_03c9;
L_02ef:;
	les_bx(0x6);
	rDI = ESW(0x2);
	les_bx_ds(DG_CUR_TANK);
	push16(ESW(0xb8));
	push16(ESW(TANK_NAME));
	IC(6);
	CALLF(0x4699, 0x0b87, 0x0309);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx(0x6);
	rDX = ESW(0x4);
	les_bx(0x6);
	rDX = (uint16_t)alu_sub(rDX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rDX = (uint16_t)alu_add(rDX, 0xfff8, 0, 2, 0x0);
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x0);
	SET_BPW(-0x2, rDX);
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_shift(26, rds16(A), 1, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	les_bx_ds(DG_CUR_TANK);
	push16(ESW(0x1a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0010));
	push16(rAX);
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, BPW(-0x2), 0, 2, 0x0);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0x0005));
	push16(rAX);
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, 0x4, 0, 2, 0x3f);
	push16(rAX);
	IC(24);
	CALLF_PTR(0xef14, 0x034c);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	les_bx_ds(DG_CUR_TANK);
	push16(ESW(0x1a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0010));
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, 0xfffc, 0, 2, 0x0);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0x0005));
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x2), 0, 2, 0x3f);
	push16(rAX);
	IC(16);
	CALLF_PTR(0xef14, 0x0379);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rDI + 0x0010));
	push16(rAX);
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, BPW(-0x2), 0, 2, 0x0);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0x0005));
	push16(rAX);
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, 0x4, 0, 2, 0x3f);
	push16(rAX);
	IC(14);
	CALLF(0x3ebb, 0x0180, 0x039d);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rDI + 0x0010));
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, 0xfffc, 0, 2, 0x0);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0x0005));
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x2), 0, 2, 0x3f);
	push16(rAX);
	IC(14);
	CALLF(0x3ebb, 0x0180, 0x03c3);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(2);
	goto L_0498;
L_03c9:;
	push16(DGW(0xef22));
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x03d2);
	rCX = pop16();
	les_bx_ds(DG_CUR_TANK);
	push16(ESW(0xa4));
	push16(ESW(0xa2));
	push16(sDS);
	push16(0x1c1c);
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = DGW(0xce40);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4a), 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xce40);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x50);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x3f);
	push16(rAX);
	IC(25);
	CALLF(0x4699, 0x0684, 0x0420);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd556);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(8);
	if (cond(5))
		goto L_0443;
	push16(DGW(0xef24));
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x0442);
	rCX = pop16();
	IC(1);
L_0443:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd556);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	push16(sDS);
	push16(0x1c1f);
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = DGW(0xce4a);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4a), 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xce4a);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x50);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x3f);
	push16(rAX);
	IC(27);
	CALLF(0x4699, 0x0684, 0x0495);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	IC(1);
L_0498:;
	(void)alu_sub(DGW(0x5100), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_050d;
	rAX = DGW(0xce44);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(7);
	if (cond(4))
		goto L_04bb;
	push16(DGW(0xef22));
	IC(2);
	goto L_04bf;
L_04bb:;
	push16(DGW(0xef24));
	IC(1);
L_04bf:;
	IC(1);
	CALLF(0x3fb1, 0x028f, 0x04c4);
	rCX = pop16();
	push16(DGW(0x6e2a));
	push16(0x8);
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = DGW(0xce44);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4a), 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xce44);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x48);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfff3, 0, 2, 0x3f);
	push16(rAX);
	IC(24);
	CALLF(0x2081, 0x0210, 0x050a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_050d:;
	rAX = DGW(0xce48);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(7);
	if (cond(4))
		goto L_0529;
	push16(DGW(0xef22));
	IC(2);
	goto L_052d;
L_0529:;
	push16(DGW(0xef24));
	IC(1);
L_052d:;
	IC(1);
	CALLF(0x3fb1, 0x028f, 0x0532);
	rCX = pop16();
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(4);
	CALLF(0x2b26, 0x06e9, 0x0540);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	push16(rAX);
	push16(sDS);
	push16(0x1c22);
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = DGW(0xce48);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4a), 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xce48);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4c);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x3f);
	push16(rAX);
	IC(23);
	CALLF(0x4699, 0x0684, 0x0583);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	IC(3);
	CALL_OWN(0x01e9, 0x058a);
	rAX = 0xd;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(0x18b8), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0598;
	push16(DGW(0xef22));
	IC(2);
	goto L_059c;
L_0598:;
	push16(DGW(0xef24));
	IC(1);
L_059c:;
	IC(1);
	CALLF(0x3fb1, 0x028f, 0x05a1);
	rCX = pop16();
	push16(DGW(0x2286));
	push16(DGW(0x2284));
	les_bx_ds(0xce4c);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_add(rAX, 0x67, 0, 2, 0x0);
	push16(rAX);
	les_bx_ds(0xce4c);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, 0x8, 0, 2, 0x3f);
	push16(rAX);
	IC(12);
	CALLF(0x4699, 0x0684, 0x05c6);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = 0x1;
	IC(3);
	goto L_0663;
L_05cf:;
	rBX = DGW(0x1be4);
	rBX = (uint16_t)alu_add(rBX, rSI, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1be8)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(5);
	if (cond(5))
		goto L_05e1;
	IC(1);
	goto L_0662;
L_05e1:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd548);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	push16(sDS);
	push16(0x1c25);
	push16(sDS);
	push16(0xe05e);
	IC(12);
	CALLF(0x0110, 0x5754, 0x0603);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	push16(sDS);
	push16(0xe05e);
	les_bx_ds(0xce4c);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_add(rAX, 0x67, 0, 2, 0x0);
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1be6))));
	les_bx_ds(0xce4c);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xffef, 0, 2, 0x3f);
	push16(rAX);
	IC(15);
	CALLF(0x4699, 0x0684, 0x062e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(DGW(0xef22));
	rAX = DGW(0xd548);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x0);
	push16(rAX);
	les_bx_ds(0xce4c);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_add(rAX, 0x67, 0, 2, 0x0);
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1be6))));
	les_bx_ds(0xce4c);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfffb, 0, 2, 0x3f);
	push16(rAX);
	IC(17);
	CALLF(0x2081, 0x00c7, 0x065f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_0662:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0663:;
	{ (void)alu_sub(rSI, DGW(0x1be4), 0, 2, 0x3f); }
	IC(2);
	if (cond(15))
		goto L_066c;
	IC(1);
	LOOP(0x05cf);
	goto L_05cf;
L_066c:;
	push16(0);
	IC(4);
	CALL_OWN(0x11d5, 0x0673);
	rCX = pop16();
	IC(4);
	CALL_OWN(0x0eb7, 0x0679);
	IC(1);
	goto L_067b;
L_067b:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 18b8:0930: a extras routine (calls text_0b87, gfx_467b_0005, dlg_00e2, dlg_2577, 4029:26c2, crt_5754 and more) */
int rw_extras_0930(void)
{
	enter(0x18);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0941);
	SET_DGW(0x1c18, 0x1);
	(void)alu_sub(DGW(0x1c1a), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0991;
	push16(DGW(0x2286));
	push16(DGW(0x2284));
	IC(3);
	CALLF(0x4699, 0x0b87, 0x095b);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xffe9, 0, 2, 0x0);
	rDI = rAX;
	SET_DGW(0x1c1a, 0x0);
	rSI = 0x1;
	IC(6);
	goto L_0977;
L_096e:;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1be6)); uint32_t r = alu_add(rd16(A), rDI, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(4);
L_0977:;
	{ (void)alu_sub(rSI, DGW(0x1be4), 0, 2, 0x38); }
	IC(2);
	if (cond(14)) {
		LOOP(0x096e);
		goto L_096e;
	}
	rSI = 0x1;
	IC(2);
	goto L_098b;
L_0982:;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1bfe)); uint32_t r = alu_add(rd16(A), rDI, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(4);
L_098b:;
	{ (void)alu_sub(rSI, DGW(0x61e4), 0, 2, 0x3f); }
	IC(2);
	if (cond(14)) {
		LOOP(0x0982);
		goto L_0982;
	}
L_0991:;
	SET_DGW(0x1c16, 0x1);
	push16(0x14);
	push16(0x3c);
	push16(0x14);
	push16(0xa0);
	IC(6);
	CALLF(0x467b, 0x0005, 0x09a5);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x8e);
	push16(0xb4);
	push16(0x32);
	push16(0x1e);
	IC(6);
	CALLF(0x4029, 0x00e2, 0x09b7);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_DGW(0xce4e, rDX);
	SET_DGW(0xce4c, rAX);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_BPW(-0xa, rDX);
	SET_BPW(-0xc, rAX);
	les_bx(-0xc);
	SET_ESW(0x16, 0x18b8);
	SET_ESW(0x14, 0x23e);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_BPW(-0xe, rDX);
	SET_BPW(-0x10, rAX);
	les_bx(-0x10);
	SET_ESW(0xc, 0x1);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_BPW(-0x12, rDX);
	SET_BPW(-0x14, rAX);
	les_bx(-0x14);
	SET_ESW(0x1a, 0x18b8);
	SET_ESW(0x18, 0x67f);
	IC(29);
	CALL_OWN(0x01e9, 0x0a1c);
	(void)alu_sub(DGW(0x5108), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0a72;
	push16(0x4029);
	push16(0x17d0);
	les_bx_ds(DG_CUR_TANK);
	push16(ESW(0xb8));
	push16(ESW(TANK_NAME));
	push16(0x5);
	push16(0);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(10);
	CALLF(0x4029, 0x2577, 0x0a46);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	SET_BPW(-0x6, rAX);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x2392));
	push16(DGW(0x2390));
	push16(0x13);
	push16(0);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(11);
	CALLF(0x4029, 0x2577, 0x0a69);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x0);
	SET_BPW(-0x8, rAX);
	IC(3);
	goto L_0b21;
L_0a72:;
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x227e));
	push16(DGW(0x227c));
	push16(0x5);
	push16(0x6);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(9);
	CALLF(0x4029, 0x2577, 0x0a8f);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x0);
	SET_DGW(0xce40, rAX);
	rAX = DGW(0xce40);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-0x4);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4c);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x0);
	rDX = DGW(0xce40);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(-0x4);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x50, rAX);
	push16(0x18b8);
	push16(0x76e);
	push16(0x1);
	push16(0x18b8);
	push16(0xbc);
	push16(DGW(0x203a));
	push16(DGW(0x2038));
	push16(0x13);
	push16(0x6);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(27);
	CALLF(0x4029, 0x26c2, 0x0ae4);
	rSP = (uint16_t)alu_add(rSP, 0x16, 0, 2, 0x0);
	SET_DGW(0xce4a, rAX);
	rAX = DGW(0xce4a);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-0x4);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0050)); uint32_t r = alu_add(rd16(A), 0x5, 0, 2, 0x3f); wr16(A, (uint16_t)(r)); }
	push16(sDS);
	push16(0x1c29);
	IC(11);
	CALLF(0x4699, 0x0b87, 0x0b07);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x0);
	rDX = DGW(0xce4a);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(-0x4);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x004c)); uint32_t r = alu_add(rd16(A), rAX, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(8);
L_0b21:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd554);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	push16(DGW(0x2332));
	push16(DGW(0x2330));
	push16(sDS);
	push16(0x1c2c);
	push16(sDS);
	push16(0xe05e);
	IC(13);
	CALLF(0x0110, 0x5754, 0x0b49);
	rSP = (uint16_t)alu_add(rSP, 0xe, 0, 2, 0x3f);
	push16(0x18b8);
	push16(0x76e);
	push16(0x2);
	push16(0x18b8);
	push16(0x13a);
	push16(sDS);
	push16(0xe05e);
	push16(0x22);
	push16(0x6);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(13);
	CALLF(0x4029, 0x26c2, 0x0b6d);
	rSP = (uint16_t)alu_add(rSP, 0x16, 0, 2, 0x0);
	SET_DGW(0xce46, rAX);
	rAX = DGW(0xce46);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-0x4);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0050)); uint32_t r = alu_add(rd16(A), 0x5, 0, 2, 0x3f); wr16(A, (uint16_t)(r)); }
	push16(sDS);
	push16(0x1c33);
	IC(11);
	CALLF(0x4699, 0x0b87, 0x0b90);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0x2222));
	push16(DGW(0x2220));
	IC(6);
	CALLF(0x4699, 0x0b87, 0x0ba3);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDX = pop16();
	rDX = (uint16_t)alu_add(rDX, rAX, 0, 2, 0x0);
	rDX = (uint16_t)alu_add(rDX, 0x5, 0, 2, 0x0);
	rAX = DGW(0xce46);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-0x4);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x004c)); uint32_t r = alu_add(rd16(A), rDX, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd566);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	push16(DGW(0x2336));
	push16(DGW(0x2334));
	push16(sDS);
	push16(0x1c35);
	push16(sDS);
	push16(0xe05e);
	IC(23);
	CALLF(0x0110, 0x5754, 0x0be7);
	rSP = (uint16_t)alu_add(rSP, 0xe, 0, 2, 0x3f);
	les_bx_ds(DG_CUR_TANK);
	push16(ESW(0x2a));
	push16(0x18b8);
	push16(0x169);
	push16(sDS);
	push16(0xe05e);
	push16(0x59);
	push16(0x5f);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(12);
	CALLF(0x4029, 0x2f39, 0x0c0b);
	rSP = (uint16_t)alu_add(rSP, 0x12, 0, 2, 0x3f);
	SET_DGW(0xce42, rAX);
	les_bx_ds(DG_CUR_TANK);
	push16(ESW(0x2c));
	push16(sDS);
	push16(0x1c3c);
	push16(sDS);
	push16(0xe05e);
	IC(9);
	CALLF(0x0110, 0x5754, 0x0c26);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(0x3);
	push16(0x18b8);
	push16(0x19f);
	push16(sDS);
	push16(0xe05e);
	push16(0x18b8);
	push16(0x1c5);
	push16(0);
	push16(0);
	push16(0x22);
	push16(0xb5);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(15);
	CALLF(0x4029, 0x30be, 0x0c4f);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x0);
	SET_DGW(0xce44, rAX);
	rAX = DGW(0xce44);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-0x4);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0xc, 0x76);
	push16(0x18b8);
	push16(0xd);
	push16(DGW(0x233a));
	push16(DGW(0x2338));
	push16(0x59);
	push16(0x6);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(17);
	CALLF(0x4029, 0x2577, 0x0c87);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x0);
	push16(DGW(0x233a));
	push16(DGW(0x2338));
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(0x9a);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xd548), 0, 2, 0x1);
	push16(rAX);
	push16(0x18b8);
	push16(0xd);
	push16(0x72);
	push16(sDS);
	push16(0x1be6);
	rAX = DGW(0x1be4);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	push16(rAX);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(18);
	CALLF(0x4029, 0x3dfa, 0x0cbc);
	rSP = (uint16_t)alu_add(rSP, 0x16, 0, 2, 0x0);
	SET_DGW(0xce3c, rAX);
	rAX = DGW(0xce3c);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-0x4);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x004a)); uint32_t r = alu_sub(rd16(A), 0x11, 0, 2, 0x1); wr16(A, (uint16_t)(r)); }
	push16(sDS);
	push16(0x1c3f);
	les_bx_ds(0xe1de);
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	push16(0x4029);
	push16(0x17d0);
	push16(0x4c);
	push16(sDS);
	push16(0x1bfe);
	rAX = DGW(0x61e4);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	push16(rAX);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(23);
	CALLF(0x4029, 0x3dfa, 0x0cfd);
	rSP = (uint16_t)alu_add(rSP, 0x16, 0, 2, 0x0);
	SET_DGW(0xce3e, rAX);
	rAX = DGW(0xce3e);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-0x4);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x004a)); uint32_t r = alu_sub(rd16(A), 0x11, 0, 2, 0x3f); wr16(A, (uint16_t)(r)); }
	push16(0x18b8);
	push16(0x76e);
	push16(0x4);
	push16(0x18b8);
	push16(0x4f);
	push16(DGW(0x2396));
	push16(DGW(0x2394));
	push16(0x30);
	push16(0x6);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(20);
	CALLF(0x4029, 0x26c2, 0x0d3c);
	rSP = (uint16_t)alu_add(rSP, 0x16, 0, 2, 0x3f);
	SET_DGW(0xce3a, rAX);
	push16(0x18b8);
	push16(0x76e);
	push16(0x3);
	push16(0x18b8);
	push16(0xf2);
	push16(DGW(0x228e));
	push16(DGW(0x228c));
	push16(0x7f);
	push16(0x6);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(14);
	CALLF(0x4029, 0x26c2, 0x0d67);
	rSP = (uint16_t)alu_add(rSP, 0x16, 0, 2, 0x0);
	SET_DGW(0xce48, rAX);
	rAX = DGW(0xce48);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-0x4);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0050)); uint32_t r = alu_add(rd16(A), 0x5, 0, 2, 0x3f); wr16(A, (uint16_t)(r)); }
	push16(sDS);
	push16(0x1c42);
	IC(11);
	CALLF(0x4699, 0x0b87, 0x0d8a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x0);
	rDX = DGW(0xce48);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(-0x4);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x004c)); uint32_t r = alu_add(rd16(A), rAX, 0, 2, 0x3f); wr16(A, (uint16_t)(r)); }
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(12);
	CALLF(0x4029, 0x36db, 0x0db1);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	(void)alu_sub(DGW(0x5108), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0ddd;
	push16(BPW(-0x6));
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(4);
	CALLF(0x4029, 0x2c62, 0x0dc9);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(BPW(-0x8));
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(5);
	CALLF(0x4029, 0x2c62, 0x0dda);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(1);
L_0ddd:;
	push16(0x1);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(4);
	CALLF(0x4029, 0x045d, 0x0dea);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rAX = DGW(0xce44);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-0x4);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rDX = ESW(0x18);
	rAX = ESW(0x16);
	SET_BPW(-0x16, rDX);
	SET_BPW(-0x18, rAX);
	push16(BPW(-0x16));
	push16(BPW(-0x18));
	IC(13);
	CALLF(0x0110, 0x3f49, 0x0e15);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(0x2c, rAX);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(6);
	CALLF(0x4029, 0x024c, 0x0e2b);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	CALLF(0x3a22, 0x0465, 0x0e33);
	SET_DGW(0x1c16, 0x0);
	SET_DGW(0x1c18, 0x0);
	IC(3);
	goto L_0e41;
L_0e41:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 18b8:0e45: a extras routine (calls speaker_0007, mouse_01c5, gauges_0229, mouse_0147) */
int rw_extras_0e45(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0e53);
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd566);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(7);
	if (cond(15))
		goto L_0e78;
	push16(0x28);
	push16(0xc8);
	IC(3);
	CALLF(0x4681, 0x0007, 0x0e73);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
L_0e78:;
	push16(0x5);
	push16(0x14);
	IC(3);
	CALLF(0x4681, 0x0007, 0x0e81);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x002a)); uint32_t r = alu_logic((uint32_t)(rd16(A)) ^ (uint32_t)(0x1), 2, 0x0); wr16(A, (uint16_t)(r)); }
	(void)alu_sub(DGW(0x5108), 0x0, 0, 2, 0x3f);
	IC(5);
	if (cond(5))
		goto L_0eb5;
	(void)alu_sub(DGW(DG_CFG_STATUS_BAR), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0eb5;
	IC(1);
	CALLF(0x45f7, 0x01c5, 0x0ea0);
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(3);
	CALLF(0x3823, 0x0229, 0x0ead);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	CALLF(0x45f7, 0x0147, 0x0eb5);
L_0eb5:;
	rBP = pop16();
	IC(2);
	return retf();
}

/* 18b8:0eb7: a extras routine (calls 1e1b:00da, gfx_state_028f, text_0684, crt_5754, icons_00c7, gfx_util_0180 and more; calls through a pointer) */
int rw_extras_0eb7(void)
{
	enter(0x6);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0ec8);
	(void)alu_sub(DGW(0x1c18), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0ed1;
	IC(1);
	goto L_0ee2;
L_0ed1:;
	push16(0);
	push16(0x168);
	push16(sDS);
	push16(0x1c47);
	IC(5);
	CALLF(0x1e1b, 0x00da, 0x0edf);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_0ee2:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0096)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x38); }
	IC(3);
	if (cond(14))
		goto L_0f04;
	les_bx_ds(DG_CUR_TANK);
	rDX = ESW(0xc8);
	rAX = ESW(0xc6);
	SET_BPW(-0x4, rDX);
	SET_BPW(-0x6, rAX);
	IC(6);
	goto L_0f0e;
L_0f04:;
	SET_BPW(-0x4, 0x0);
	SET_BPW(-0x6, 0x0);
	IC(2);
L_0f0e:;
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0x4)), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0f1b;
	push16(0xa0);
	IC(2);
	goto L_0f1f;
L_0f1b:;
	push16(DGW(0xef22));
	IC(1);
L_0f1f:;
	IC(1);
	CALLF(0x3fb1, 0x028f, 0x0f24);
	rCX = pop16();
	push16(DGW(0x2286));
	push16(DGW(0x2284));
	les_bx_ds(0xce4c);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_add(rAX, 0x3e, 0, 2, 0x0);
	push16(rAX);
	les_bx_ds(0xce4c);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, 0x8, 0, 2, 0x3f);
	push16(rAX);
	IC(12);
	CALLF(0x4699, 0x0684, 0x0f49);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rDI = 0x1;
	IC(3);
	goto L_1070;
L_0f52:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rSI = rDI;
	rSI = (uint16_t)alu_shift(23, rSI, 4, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rSI + 0x617a))));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(9);
	if (cond(4))
		goto L_0f7e;
	rBX = DGW(0x61e4);
	rBX = (uint16_t)alu_add(rBX, rDI, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x1c00)), 0x1);
	IC(5);
	goto L_0f8c;
L_0f7e:;
	rBX = DGW(0x61e4);
	rBX = (uint16_t)alu_add(rBX, rDI, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x1c00)), 0x0);
	IC(4);
L_0f8c:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rSI = rDI;
	rSI = (uint16_t)alu_shift(23, rSI, 4, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rSI + 0x617a))));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x38); }
	IC(9);
	if (cond(15))
		goto L_0fab;
	IC(1);
	goto L_106f;
L_0fab:;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 4, 2, 0x0);
	rDX = sDS;
	rAX = (uint16_t)alu_add(rAX, 0x616c, 0, 2, 0x0);
	{ (void)alu_sub(rDX, BPW(-0x4), 0, 2, 0x3f); }
	IC(6);
	if (cond(5))
		goto L_0fc4;
	{ (void)alu_sub(rAX, BPW(-0x6), 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_0fc4;
	push16(0xa0);
	IC(2);
	goto L_0fc8;
L_0fc4:;
	push16(DGW(0xef22));
	IC(1);
L_0fc8:;
	IC(1);
	CALLF(0x3fb1, 0x028f, 0x0fcd);
	rCX = pop16();
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rSI = rDI;
	rSI = (uint16_t)alu_shift(23, rSI, 4, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rSI + 0x617a))));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	push16(sDS);
	push16(0x1c52);
	push16(sDS);
	push16(0xe05e);
	IC(14);
	CALLF(0x0110, 0x5754, 0x0ff4);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	push16(sDS);
	push16(0xe05e);
	les_bx_ds(0xce4c);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_add(rAX, 0x3e, 0, 2, 0x0);
	push16(rAX);
	rBX = rDI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1bfe))));
	les_bx_ds(0xce4c);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xffef, 0, 2, 0x3f);
	push16(rAX);
	IC(15);
	CALLF(0x4699, 0x0684, 0x101f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 4, 2, 0x0);
	rDX = sDS;
	rAX = (uint16_t)alu_add(rAX, 0x616c, 0, 2, 0x0);
	{ (void)alu_sub(rDX, BPW(-0x4), 0, 2, 0x8); }
	IC(7);
	if (cond(5))
		goto L_103b;
	{ (void)alu_sub(rAX, BPW(-0x6), 0, 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_103b;
	rAX = 0xa0;
	IC(2);
	goto L_103e;
L_103b:;
	rAX = DGW(0xef22);
	IC(1);
L_103e:;
	push16(rAX);
	rBX = rDI;
	rBX = (uint16_t)alu_shift(23, rBX, 4, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x617a)))));
	les_bx_ds(0xce4c);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_add(rAX, 0x3e, 0, 2, 0x0);
	push16(rAX);
	rBX = rDI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1bfe))));
	les_bx_ds(0xce4c);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfffb, 0, 2, 0x3f);
	push16(rAX);
	IC(16);
	CALLF(0x2081, 0x00c7, 0x106c);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_106f:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(1);
L_1070:;
	{ (void)alu_sub(rDI, DGW(0x61e4), 0, 2, 0x38); }
	IC(2);
	if (cond(15))
		goto L_1079;
	IC(1);
	LOOP(0x0f52);
	goto L_0f52;
L_1079:;
	les_bx_ds(0xce4c);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_add(rAX, 0x3b, 0, 2, 0x0);
	push16(rAX);
	les_bx_ds(0xce4c);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, 0xfffb, 0, 2, 0x0);
	push16(rAX);
	les_bx_ds(0xce4c);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_add(rAX, 0x30, 0, 2, 0x0);
	push16(rAX);
	les_bx_ds(0xce4c);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, 0xff96, 0, 2, 0x3f);
	push16(rAX);
	IC(17);
	CALLF(0x3ebb, 0x0180, 0x10ae);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0x4)), 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_112b;
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(3);
	CALLF(0x2b26, 0x121f, 0x10c6);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx_ds(0xce4c);
	rAX = (uint16_t)alu_add(rAX, ESW(0x4), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xff96, 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	les_bx_ds(0xce4c);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, 0xff96, 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(-0x2), 0, 2, 0x8); }
	IC(10);
	if (cond(5))
		goto L_10f5;
	les_bx_ds(0xce4c);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, 0xff97, 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	IC(4);
L_10f5:;
	les_bx_ds(DG_CUR_TANK);
	push16(ESW(0x1a));
	les_bx_ds(0xce4c);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_add(rAX, 0x3a, 0, 2, 0x0);
	push16(rAX);
	push16(BPW(-0x2));
	les_bx_ds(0xce4c);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_add(rAX, 0x31, 0, 2, 0x0);
	push16(rAX);
	les_bx_ds(0xce4c);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, 0xff97, 0, 2, 0x3f);
	push16(rAX);
	IC(16);
	CALLF_PTR(0xef14, 0x1128);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	IC(1);
L_112b:;
	IC(1);
	goto L_112d;
L_112d:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 18b8:11d5: a extras routine (calls gfx_state_028f, crt_5754, text_0684, icons_0210, dlg_37bc, gauges_032e; calls through a pointer) */
int rw_extras_11d5(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	rSI = BPW(0x6);
	STACK_CHECK(6, 0x11e7);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_120d;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd554);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(7);
	if (cond(5))
		goto L_1204;
	IC(1);
	goto L_13da;
L_1204:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0028)); uint32_t r = alu_logic((uint32_t)(rd16(A)) ^ (uint32_t)(0x1), 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(2);
L_120d:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd554);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(7);
	if (cond(5))
		goto L_122d;
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(0x28, 0x0);
	IC(2);
L_122d:;
	(void)alu_sub(DGW(0x1c18), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_1237;
	IC(1);
	goto L_13ba;
L_1237:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_12aa;
	push16(DGW(0xef28));
	les_bx_ds(0xce4c);
	rAX = ESW(0x2);
	rDX = DGW(0xce46);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx_ds(0xce4c);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4e), 0, 2, 0x0);
	push16(rAX);
	les_bx_ds(0xce4c);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, 0xffd3, 0, 2, 0x0);
	push16(rAX);
	les_bx_ds(0xce4c);
	rAX = ESW(0x2);
	rDX = DGW(0xce46);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx_ds(0xce4c);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4a), 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xce46);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx_ds(0xce4c);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x50);
	les_bx_ds(0xce4c);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x3f);
	push16(rAX);
	IC(33);
	CALLF_PTR(0xef14, 0x12a7);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	IC(1);
L_12aa:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd554);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(7);
	if (cond(5))
		goto L_12c6;
	push16(DGW(0xef24));
	IC(2);
	goto L_12ca;
L_12c6:;
	push16(DGW(0xef22));
	IC(1);
L_12ca:;
	IC(1);
	CALLF(0x3fb1, 0x028f, 0x12cf);
	rCX = pop16();
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0028)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_12e4;
	rDX = DGW(0x221e);
	rAX = DGW(0x221c);
	IC(3);
	goto L_12eb;
L_12e4:;
	rDX = DGW(0x2222);
	rAX = DGW(0x2220);
	IC(2);
L_12eb:;
	push16(rDX);
	push16(rAX);
	push16(sDS);
	push16(0x1c56);
	push16(sDS);
	push16(0xe05e);
	IC(7);
	CALLF(0x0110, 0x5754, 0x12fa);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	push16(sDS);
	push16(0xe05e);
	les_bx_ds(0xce4c);
	rAX = ESW(0x2);
	rDX = DGW(0xce46);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx_ds(0xce4c);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4a), 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xce46);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx_ds(0xce4c);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x50);
	les_bx_ds(0xce4c);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x3f);
	push16(rAX);
	IC(22);
	CALLF(0x4699, 0x0684, 0x1340);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0028)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_1354;
	push16(DGW(0xef22));
	IC(2);
	goto L_1358;
L_1354:;
	push16(DGW(0xef24));
	IC(1);
L_1358:;
	IC(1);
	CALLF(0x3fb1, 0x028f, 0x135d);
	rCX = pop16();
	push16(DGW(0x6e2a));
	push16(0x8);
	les_bx_ds(0xce4c);
	rAX = ESW(0x2);
	rDX = DGW(0xce44);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx_ds(0xce4c);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4a), 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xce44);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx_ds(0xce4c);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x48);
	les_bx_ds(0xce4c);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfff3, 0, 2, 0x3f);
	push16(rAX);
	IC(24);
	CALLF(0x2081, 0x0210, 0x13a7);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xce4e));
	push16(DGW(0xce4c));
	IC(4);
	CALLF(0x4029, 0x37bc, 0x13b7);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_13ba:;
	(void)alu_sub(DGW(0x5108), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_13d8;
	(void)alu_sub(DGW(DG_CFG_STATUS_BAR), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_13d8;
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(3);
	CALLF(0x3823, 0x032e, 0x13d5);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_13d8:;
	IC(1);
	goto L_13da;
L_13da:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 18b8:13dd: a extras routine (calls speaker_0007, player_0fe8, gfx_state_028f, text_0684, mouse_01c5, lxmul and more; calls through a pointer) */
int rw_extras_13dd(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x13eb);
	(void)alu_sub(BPW(0x6), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_13f4;
	IC(1);
	goto L_15eb;
L_13f4:;
	(void)alu_sub(DGW(0x5108), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_1411;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd556);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(7);
	if (cond(5))
		goto L_1420;
L_1411:;
	push16(0x28);
	push16(0xc8);
	IC(3);
	CALLF(0x4681, 0x0007, 0x141b);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
L_1420:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00a4)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(12))
		goto L_1445;
	IC(1);
	if (cond(5))
		goto L_1436;
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00a2)); (void)alu_sub(rd16(A), 0x64, 0, 2, 0x3f); }
	IC(2);
	if (cond(2))
		goto L_1445;
L_1436:;
	push16(0x28);
	push16(0xc8);
	IC(3);
	CALLF(0x4681, 0x0007, 0x1440);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
L_1445:;
	push16(0x28);
	push16(0x7d0);
	IC(3);
	CALLF(0x4681, 0x0007, 0x144f);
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
	CALLF(0x2b26, 0x0fe8, 0x1476);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	(void)alu_sub(DGW(0x1c18), 0x0, 0, 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_1483;
	IC(1);
	goto L_1550;
L_1483:;
	push16(DGW(0xef28));
	les_bx_ds(0xce4c);
	rAX = ESW(0x2);
	rDX = DGW(0xce40);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx_ds(0xce4c);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4e), 0, 2, 0x0);
	push16(rAX);
	les_bx_ds(0xce4c);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, 0xfffd, 0, 2, 0x0);
	push16(rAX);
	les_bx_ds(0xce4c);
	rAX = ESW(0x2);
	rDX = DGW(0xce40);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx_ds(0xce4c);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4a), 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xce40);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx_ds(0xce4c);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x50);
	les_bx_ds(0xce4c);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x3f);
	push16(rAX);
	IC(33);
	CALLF_PTR(0xef14, 0x14ef);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(DGW(0xef22));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x14fb);
	rCX = pop16();
	les_bx_ds(DG_CUR_TANK);
	push16(ESW(0xa4));
	push16(ESW(0xa2));
	push16(sDS);
	push16(0x1c5b);
	les_bx_ds(0xce4c);
	rAX = ESW(0x2);
	rDX = DGW(0xce40);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx_ds(0xce4c);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4a), 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xce40);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx_ds(0xce4c);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x50);
	les_bx_ds(0xce4c);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x3f);
	push16(rAX);
	IC(25);
	CALLF(0x4699, 0x0684, 0x154d);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	IC(1);
L_1550:;
	(void)alu_sub(DGW(0x5108), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_155a;
	IC(1);
	goto L_15eb;
L_155a:;
	(void)alu_sub(DGW(DG_CFG_STATUS_BAR), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_1564;
	IC(1);
	goto L_15eb;
L_1564:;
	IC(1);
	CALLF(0x45f7, 0x01c5, 0x1569);
	push16(DGW(0xef28));
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0x17, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xe9ec);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	push16(rAX);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xe9ea));
	IC(12);
	CALLF_PTR(0xef14, 0x1588);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(DGW(0xef22));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x1594);
	rCX = pop16();
	les_bx_ds(DG_CUR_TANK);
	rCX = ESW(0xa4);
	rBX = ESW(0xa2);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x3f);
	rAX = 0xa;
	IC(7);
	GAME_STACK_PUSHED(0x15ad); { uint32_t p_ = game_lxmul((uint32_t)rDX << 16 | rAX, (uint32_t)rCX << 16 | rBX); rAX = (uint16_t)p_; rDX = (uint16_t)(p_ >> 16); }
	push16(rDX);
	push16(rAX);
	push16(sDS);
	push16(0x1c5e);
	push16(sDS);
	push16(0xe05e);
	IC(7);
	CALLF(0x0110, 0x5754, 0x15bc);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	push16(sDS);
	push16(0xe05e);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xe9ea));
	IC(8);
	CALLF(0x4699, 0x0684, 0x15d3);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(4);
	CALLF(0x3823, 0x036b, 0x15e3);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	CALLF(0x45f7, 0x0147, 0x15eb);
L_15eb:;
	(void)alu_sub(DGW(0x1c18), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_15f5;
	IC(1);
	goto L_16f2;
L_15f5:;
	push16(DGW(0xef28));
	les_bx_ds(0xce4c);
	rAX = ESW(0x2);
	rDX = DGW(0xce4a);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx_ds(0xce4c);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4e), 0, 2, 0x0);
	push16(rAX);
	les_bx_ds(0xce4c);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, 0xfffd, 0, 2, 0x0);
	push16(rAX);
	les_bx_ds(0xce4c);
	rAX = ESW(0x2);
	rDX = DGW(0xce4a);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx_ds(0xce4c);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4a), 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xce4a);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx_ds(0xce4c);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x50);
	les_bx_ds(0xce4c);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x3f);
	push16(rAX);
	IC(33);
	CALLF_PTR(0xef14, 0x1661);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd556);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(8);
	if (cond(4))
		goto L_167f;
	rAX = DGW(0xef22);
	IC(2);
	goto L_1682;
L_167f:;
	rAX = DGW(0xef24);
	IC(1);
L_1682:;
	push16(rAX);
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x1688);
	rCX = pop16();
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd556);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	push16(sDS);
	push16(0x1c62);
	les_bx_ds(0xce4c);
	rAX = ESW(0x2);
	rDX = DGW(0xce4a);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx_ds(0xce4c);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4a), 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xce4a);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx_ds(0xce4c);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x50);
	les_bx_ds(0xce4c);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x3f);
	push16(rAX);
	IC(28);
	CALLF(0x4699, 0x0684, 0x16df);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(DGW(0xce4e));
	push16(DGW(0xce4c));
	IC(4);
	CALLF(0x4029, 0x37bc, 0x16ef);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_16f2:;
	IC(1);
	CALLF(0x45f7, 0x0147, 0x16f7);
	rBP = pop16();
	IC(2);
	return retf();
}

/* ---- 2081 (icons): source file icons.cpp: weapon icons ---- */

/* 2081:01a3: a icons routine (calls 1e1b:00da, icons_0000) */
int rw_icons_01a3(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	rSI = BPW(0xa);
	STACK_CHECK(6, 0x01b5);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x3f);
	IC(2);
	if (cond(12))
		goto L_01c0;
	{ (void)alu_sub(rSI, 0x30, 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_01c0;
	IC(1);
	goto L_01d1;
L_01c0:;
	push16(0);
	push16(0x26c);
	push16(sDS);
	push16(0x4faa);
	IC(5);
	CALLF(0x1e1b, 0x00da, 0x01ce);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_01d1:;
	push16(0);
	push16(0xffff);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x7d, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x3829, 0, 2, 0x1e);
	push16(sDS);
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x7d, 2, 0x0);
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + 0x3828))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x7d, 2, 0x0);
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + 0x3827))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x7d, 2, 0x21);
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + 0x3826))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(26);
	CALL_OWN(0x0000, 0x020a);
	rSP = (uint16_t)alu_add(rSP, 0x12, 0, 2, 0x3f);
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* ---- 20b0 (teams_ui): team and score lines ("Team %d", "%s: %d") ---- */

/* 20b0:000f: a teams_ui routine (calls crt_0fc8, ftol; floating point) */
int rw_teams_ui_000f(void)
{
	enter(0x12);
	STACK_CHECK(3, 0x001e);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_sub(rAX, BPW(0xa), 0, 2, 0x0);
	SET_BPW(-0x12, rAX);
	x87_fild_m16(SSA(rBP - 0x12));
	x87_fst_m64(SSA(rBP - 0x8), 1);
	rAX = BPW(0x8);
	rAX = (uint16_t)alu_sub(rAX, BPW(0xc), 0, 2, 0x0);
	SET_BPW(-0x12, rAX);
	x87_fild_m16(SSA(rBP - 0x12));
	x87_fst_m64(SSA(rBP - 0x10), 1);
	x87_fld_m64(SSA(rBP - 0x8));
	x87_op_m64(X87_MUL, SSA(rBP - 0x8));
	x87_fld_m64(SSA(rBP - 0x10));
	x87_op_m64(X87_MUL, SSA(rBP - 0x10));
	x87_reg(6, 0xc1);
	x87_fst_m64(SSA(rBP - 0x8), 1);
	x87_fld_m64(SSA(rBP - 0x8));
	x87_reg(1, 0xee);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x12));
	rAX = BPW(-0x12);
	exec_sahf();
	IC(25);
	if (cond(5))
		goto L_0073;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	leave();
	IC(3);
	return retf();
L_0073:;
	x87_fld_m64(SSA(rBP - 0x8));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x1a), 1);
	IC(5);
	CALLF(0x0110, 0x0fc8, 0x0085);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	GAME_STACK_PUSHED(0x008d); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	leave();
	IC(2);
	return retf();
}

/* 20b0:0091: a teams_ui routine (calls player_1648, 000f) */
int rw_teams_ui_0091(void)
{
	enter(0xa);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x00a2);
	SET_BPW(-0x2, 0x0);
	rSI = BPW(0xa);
	SET_BPW(-0x4, 0x0);
	SET_BPW(-0x6, 0x0);
	IC(5);
	goto L_00e5;
L_00b6:;
	les_bx(-0xa);
	push16(ESW(0x10));
	les_bx(-0xa);
	push16(ESW(0xe));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(8);
	CALL_OWN(0x000f, 0x00ce);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rDI = rAX;
	{ (void)alu_sub(rDI, rSI, 0, 2, 0x3f); }
	IC(4);
	if (cond(13))
		goto L_00e5;
	rSI = rDI;
	rDX = BPW(-0x8);
	rAX = BPW(-0xa);
	SET_BPW(-0x4, rDX);
	SET_BPW(-0x6, rAX);
	IC(5);
L_00e5:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff6));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffe));
	push16(rAX);
	IC(7);
	CALLF(0x2b26, 0x1648, 0x00f4);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x00b6);
		goto L_00b6;
	}
	rDX = BPW(-0x4);
	rAX = BPW(-0x6);
	IC(3);
	goto L_0103;
L_0103:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 20b0:0123: a teams_ui routine (calls crt_2d25, tshape_0007, text_0b87, gfx_util_0180, gfx_state_028f, text_0684 and more; calls through a pointer) */
int rw_teams_ui_0123(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x66);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0134);
	rAX = 0x20b0;
	rBX = 0x115;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x013f);
	les_bx(0x6);
	rAX = ESW(0x2);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4e), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x3, 0, 2, 0x0);
	rSI = rAX;
	rDX = DGW(0xd082);
	rAX = DGW(0xd080);
	SET_BPW(-0x24, rDX);
	SET_BPW(-0x26, rAX);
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
	IC(28);
	CALLF_PTR(0xef0c, 0x0196);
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
	CALLF_PTR(0xef0c, 0x01cc);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(DGW(0xef2c));
	les_bx(0x6);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_add(rAX, 0x11, 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, 0xfff6, 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(-0x24));
	push16(BPW(-0x26));
	IC(13);
	CALLF(0x3ae4, 0x0007, 0x01f4);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	les_bx(-0x26);
	push16(ESW(0xb8));
	push16(ESW(0xb6));
	IC(5);
	CALLF(0x4699, 0x0b87, 0x0209);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx(0x6);
	rDX = ESW(0x4);
	les_bx(0x6);
	rDX = (uint16_t)alu_sub(rDX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rDX = (uint16_t)alu_add(rDX, 0xfff8, 0, 2, 0x0);
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x0);
	rDI = rDX;
	rDI = (uint16_t)alu_shift(26, rDI, 1, 2, 0x0);
	les_bx(-0x26);
	push16(ESW(0x1a));
	rAX = (uint16_t)((uint16_t)(rSI + 0x0010));
	push16(rAX);
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0005));
	push16(rAX);
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, 0x4, 0, 2, 0x3f);
	push16(rAX);
	IC(24);
	CALLF_PTR(0xef14, 0x0248);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	les_bx(-0x26);
	push16(ESW(0x1a));
	rAX = (uint16_t)((uint16_t)(rSI + 0x0010));
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, 0xfffc, 0, 2, 0x0);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0005));
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x3f);
	push16(rAX);
	IC(16);
	CALLF_PTR(0xef14, 0x0273);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0010));
	push16(rAX);
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0005));
	push16(rAX);
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, 0x4, 0, 2, 0x3f);
	push16(rAX);
	IC(14);
	CALLF(0x3ebb, 0x0180, 0x0296);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0010));
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, 0xfffc, 0, 2, 0x0);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0005));
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x3f);
	push16(rAX);
	IC(14);
	CALLF(0x3ebb, 0x0180, 0x02bb);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xef22));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x02c7);
	rCX = pop16();
	les_bx(-0x26);
	push16(ESW(0xb8));
	push16(ESW(0xb6));
	rAX = (uint16_t)((uint16_t)(rSI + 0x0005));
	push16(rAX);
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x4, 0, 2, 0x3f);
	push16(rAX);
	IC(12);
	CALLF(0x4699, 0x0684, 0x02ea);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	les_bx(-0x26);
	push16(ESW(0xa4));
	push16(ESW(0xa2));
	push16(DGW(0x220e));
	push16(DGW(0x220c));
	push16(sDS);
	push16(0x4fca);
	push16(sDS);
	push16(0xe05e);
	IC(11);
	CALLF(0x0110, 0x5754, 0x030f);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x0);
	push16(sDS);
	push16(0xe05e);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0011));
	push16(rAX);
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, 0x6, 0, 2, 0x3f);
	push16(rAX);
	IC(10);
	CALLF(0x4699, 0x0684, 0x0329);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(sSS);
	SET_BPW(-0x16, 0x6);
	push16(BPW(-0x24));
	push16(BPW(-0x26));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(9);
	CALLF(0x2b26, 0x0819, 0x0342);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(4);
	CALLF(0x0bb8, 0x003b, 0x034e);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	a_[3] = rDX;
	a_[2] = rAX;
	a_[1] = sSS;
	rAX = (uint16_t)((uint16_t)(rBP + 0xff9a));
	a_[0] = rAX;
	IC(7);
	LIB_CALL(4, L_STRCPY, CALLF(0x0110, 0x584d, 0x035d), 0x035d, lib_strcpy(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	(void)alu_add((uint16_t)(rSP - 0x8), 0x8, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x036c);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xff9a));
	push16(rAX);
	push16(DGW(0x20be));
	push16(DGW(0x20bc));
	push16(sDS);
	push16(0xe05e);
	IC(9);
	CALLF(0x0110, 0x5754, 0x0385);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	push16(sDS);
	push16(0xe05e);
	push16(DGW(0x226e));
	push16(DGW(0x226c));
	push16(sDS);
	push16(0x4fd1);
	rAX = (uint16_t)((uint16_t)(rSI + 0x001d));
	push16(rAX);
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, 0x6, 0, 2, 0x3f);
	push16(rAX);
	IC(14);
	CALLF(0x4699, 0x0684, 0x03ab);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(0);
	push16(BPW(-0x24));
	push16(BPW(-0x26));
	IC(5);
	CALLF(0x2b26, 0x1715, 0x03bb);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(rDX);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0029));
	push16(rAX);
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, 0x6, 0, 2, 0x3f);
	push16(rAX);
	IC(10);
	CALLF(0x4699, 0x0684, 0x03d3);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_TEAM_MODE), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0410;
	les_bx(-0x26);
	rAX = ESW(0x30);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	push16(rAX);
	push16(sDS);
	push16(0x4fd8);
	push16(sDS);
	push16(0xe05e);
	IC(9);
	CALLF(0x0110, 0x5754, 0x03f3);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	push16(sDS);
	push16(0xe05e);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0035));
	push16(rAX);
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, 0x6, 0, 2, 0x3f);
	push16(rAX);
	IC(10);
	CALLF(0x4699, 0x0684, 0x040d);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(1);
L_0410:;
	rAX = BPW(-0x22);
	wrs16(LIN(sSS, 0x0014), rAX);
	IC(3);
	goto L_0419;
L_0419:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 20b0:041d: a teams_ui routine (calls dlg_00e2, dlg_019c, dlg_2577, dlg_2c62, dlg_045d, dlg_024c and more) */
int rw_teams_ui_041d(void)
{
	enter(0xe);
	push16(rSI);
	STACK_CHECK(4, 0x042d);
	push16(0xa);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALL_OWN(0x0091, 0x0439);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	SET_DGW(0xd082, rDX);
	SET_DGW(0xd080, rAX);
	rAX = DGW(0xd080);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0xd082)), 2, 0x3f);
	IC(6);
	if (cond(5))
		goto L_044f;
	IC(1);
	goto L_0545;
L_044f:;
	rSI = 0x4b;
	(void)alu_sub(DGW(DG_CFG_TEAM_MODE), 0x0, 0, 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_045c;
	rSI = (uint16_t)alu_add(rSI, 0xf, 0, 2, 0x0);
	IC(1);
L_045c:;
	(void)alu_sub(DGW(0x4fc8), 0xffff, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_04a0;
	push16(rSI);
	push16(0x64);
	push16(0);
	push16(0);
	IC(5);
	CALLF(0x4029, 0x00e2, 0x046f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_BPW(-0x8, rDX);
	SET_BPW(-0xa, rAX);
	push16(DGW(0xef3a));
	push16(DGW(0xef3e));
	push16(0);
	push16(0);
	push16(BPW(-0x8));
	push16(BPW(-0xa));
	IC(14);
	CALLF(0x4029, 0x019c, 0x049b);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	IC(2);
	goto L_04c3;
L_04a0:;
	rAX = DGW(0xd084);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0x4fc8);
	rAX = (uint16_t)alu_add(rAX, 0x64, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xd084));
	push16(DGW(0x4fc8));
	IC(9);
	CALLF(0x4029, 0x00e2, 0x04ba);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	IC(3);
L_04c3:;
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x232e));
	push16(DGW(0x232c));
	push16(0x5);
	push16(0);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(9);
	CALLF(0x4029, 0x2577, 0x04e0);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	SET_BPW(-0x6, rAX);
	push16(BPW(-0x6));
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(6);
	CALLF(0x4029, 0x2c62, 0x04f4);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_BPW(-0xc, rDX);
	SET_BPW(-0xe, rAX);
	les_bx(-0xe);
	SET_ESW(0x16, 0x20b0);
	SET_ESW(0x14, 0x123);
	push16(0x1);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(12);
	CALLF(0x4029, 0x045d, 0x051f);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	les_bx(-0x4);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	SET_DGW(0x4fc8, rAX);
	les_bx(-0x4);
	rAX = ESW(0x2);
	SET_DGW(0xd084, rAX);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(10);
	CALLF(0x4029, 0x024c, 0x0540);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_0545;
L_0545:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* ---- 2492 (unused2492): one function nothing calls ---- */

/* 2492:0006: a unused2492 routine (calls ftol, speaker_0007, tank_04b2, player_0fe8, snd_015a, tank_0465 and more; floating point) */
int rw_unused2492_0006(void)
{
	enter(0x18);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0017);
	rAX = DGW(0xe4da);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rDI = ESW(0x54);
	rBX = rDI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x50ca))));
	SET_BPW(-0x14, rAX);
	x87_fild_m16(SSA(rBP - 0x14));
	x87_op_m64(X87_MUL, DSA(0x50da));
	IC(12);
	GAME_STACK_PUSHED(0x0040); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	SET_BPW(-0x12, rAX);
	rBX = DGW(0xe4da);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = BPW(0x6);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xe34a)), rAX);
	rBX = DGW(0xe4da);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = BPW(0x8);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xe412)), rAX);
	rAX = DGW(0xe1e4);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0xe1e6)), 2, 0x3f);
	IC(12);
	if (cond(4))
		goto L_00b6;
	(void)alu_sub(DGW(0xe1e8), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_009b;
	push16(0xa);
	push16(0x3e8);
	IC(3);
	CALLF(0x4681, 0x0007, 0x0077);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rDX = DGW(0xe1e6);
	rAX = DGW(0xe1e4);
	SET_BPW(-0x16, rDX);
	SET_BPW(-0x18, rAX);
	push16(0);
	push16(0xa);
	push16(BPW(-0x16));
	push16(BPW(-0x18));
	IC(10);
	CALLF(0x3a22, 0x04b2, 0x0096);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(2);
	goto L_00c9;
L_009b:;
	push16(0x1);
	les_bx_ds(0xe1e4);
	push16(ESW(0xa2));
	push16(DGW(0xe1e6));
	push16(DGW(0xe1e4));
	IC(6);
	CALLF(0x2b26, 0x0fe8, 0x00b3);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(1);
L_00b6:;
	push16(0);
	push16(BPW(-0x12));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALLF(0x3e2e, 0x015a, 0x00c6);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_00c9:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_00d0;
	IC(1);
	goto L_01f0;
L_00d0:;
	IC(1);
	CALLF(0x3a22, 0x0465, 0x00d5);
	rAX = DGW(0xe4da);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x56)));
	x87_op_m32(X87_DIV, DSA(0x50d0));
	x87_fst_m64(SSA(rBP - 0x8), 1);
	rAX = DGW(0xe4da);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x5e)));
	x87_fst_m64(SSA(rBP - 0x10), 1);
	x87_fld_m64(SSA(rBP - 0x10));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x24), 1);
	IC(19);
	CALLF(0x0110, 0x1204, 0x0118);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	x87_op_m64(X87_MUL, SSA(rBP - 0x8));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x24), 1);
	x87_fld_m64(SSA(rBP - 0x10));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x2c), 1);
	IC(9);
	CALLF(0x0110, 0x13d1, 0x0138);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	x87_op_m64(X87_MUL, SSA(rBP - 0x8));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x2c), 1);
	rBX = DGW(0xe4da);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe412)))));
	rBX = DGW(0xe4da);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe34a)))));
	push16(0);
	rAX = DGW(0xe4da);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	push16(ESW(0x24));
	rAX = DGW(0xe4da);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	push16(ESW(0x2e));
	rAX = DGW(0xe4da);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	push16(ESW(0x26));
	rAX = DGW(0xe4da);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	push16(ESW(0x2c));
	push16(ESW(0x2a));
	IC(34);
	CALLF(0x1b5a, 0x0763, 0x01a7);
	rSP = (uint16_t)alu_add(rSP, 0x20, 0, 2, 0x0);
	rSI = rAX;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x3f);
	IC(4);
	if (cond(12))
		goto L_01ee;
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rDI + 0xffff));
	SET_ESW(0x54, rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fld_m64(SSA(rBP - 0x8));
	x87_fst_m64(LIN(sES, (uint16_t)(rBX + 0x56)), 1);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	x87_fld_m64(SSA(rBP - 0x10));
	x87_fst_m64(LIN(sES, (uint16_t)(rBX + 0x5e)), 1);
	IC(20);
L_01ee:;
	IC(1);
	goto L_01f0;
L_01f0:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* ---- 2777 (msgbox): message boxes ("%s: %d") ---- */

/* 2777:0004: a msgbox routine (calls 2b26:06be, player_06e9, gfx_save_000d, gfx_util_000b, gfx_state_028f, crt_5754 and more; calls through a pointer) */
int rw_msgbox_0004(void)
{
	enter(0x6);
	push16(rSI);
	STACK_CHECK(4, 0x0014);
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(3);
	CALLF(0x2b26, 0x06be, 0x0021);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_003c;
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(3);
	CALLF(0x2b26, 0x06e9, 0x0035);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_003f;
L_003c:;
	IC(1);
	goto L_02c8;
L_003f:;
	rAX = DGW(0xef3e);
	rAX = (uint16_t)alu_add(rAX, 0xff9c, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	SET_DGW(0xe6fc, rAX);
	SET_DGW(0x539e, 0x0);
	rAX = DGW(0xef40);
	rAX = (uint16_t)alu_add(rAX, 0x14, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xe6fc);
	rAX = (uint16_t)alu_add(rAX, 0x70, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xef40));
	push16(DGW(0xe6fc));
	IC(14);
	CALLF(0x3fe0, 0x000d, 0x006b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	SET_DGW(0xe700, rDX);
	SET_DGW(0xe6fe, rAX);
	push16(DGW(0xef28));
	push16(0x14);
	push16(0x12);
	push16(DGW(0xef40));
	push16(DGW(0xe6fc));
	IC(9);
	CALLF(0x3ebb, 0x000b, 0x008a);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	push16(DGW(0xef28));
	push16(0x14);
	push16(0x12);
	push16(DGW(0xef40));
	rAX = DGW(0xe6fc);
	rAX = (uint16_t)alu_add(rAX, 0x5c, 0, 2, 0x3f);
	push16(rAX);
	IC(9);
	CALLF(0x3ebb, 0x000b, 0x00a5);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	push16(DGW(0xef28));
	push16(0x14);
	push16(0x48);
	push16(DGW(0xef40));
	rAX = DGW(0xe6fc);
	rAX = (uint16_t)alu_add(rAX, 0x13, 0, 2, 0x3f);
	push16(rAX);
	IC(9);
	CALLF(0x3ebb, 0x000b, 0x00c0);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(DGW(0xef22));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x00cc);
	rCX = pop16();
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(4);
	CALLF(0x2b26, 0x06e9, 0x00da);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0x232a));
	push16(DGW(0x2328));
	push16(sDS);
	push16(0x53a0);
	push16(sDS);
	push16(0xe05e);
	IC(9);
	CALLF(0x0110, 0x5754, 0x00f3);
	rSP = (uint16_t)alu_add(rSP, 0xe, 0, 2, 0x0);
	push16(sDS);
	push16(0xe05e);
	rAX = DGW(0xef40);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xe6fc);
	rAX = (uint16_t)alu_add(rAX, 0x18, 0, 2, 0x3f);
	push16(rAX);
	IC(10);
	CALLF(0x4699, 0x0684, 0x010d);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(0xffff);
	rAX = DGW(0xef40);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xe6fc);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	IC(11);
	CALL_OWN(0x02dc, 0x0125);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(0x1);
	rAX = DGW(0xef40);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xe6fc);
	rAX = (uint16_t)alu_add(rAX, 0x69, 0, 2, 0x3f);
	push16(rAX);
	IC(11);
	CALL_OWN(0x02dc, 0x013d);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(2);
	CALLF(0x45f7, 0x0147, 0x0145);
L_0145:;
	IC(1);
	goto L_0147;
L_0147:;
	IC(1);
	CALLF(0x22f6, 0x0220, 0x014c);
	{ (void)alu_sub(rAX, 0x80, 0, 2, 0x3f); }
	IC(2);
	if (cond(5)) {
		LOOP(0x0147);
		goto L_0147;
	}
	IC(1);
	goto L_0153;
L_0153:;
	push16(0);
	push16(0);
	push16(0);
	push16(0);
	IC(5);
	CALLF(0x45f7, 0x0533, 0x0160);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x0153);
		goto L_0153;
	}
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x3f);
	IC(1);
L_0169:;
	IC(1);
	CALLF(0x45f7, 0x0213, 0x016e);
	IC(1);
	CALLF(0x22f6, 0x0220, 0x0173);
	rSI = rAX;
	{ (void)alu_sub(rSI, 0x80, 0, 2, 0x8); }
	IC(3);
	if (cond(5))
		goto L_017d;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(1);
L_017d:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_01f2;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffe));
	push16(rAX);
	IC(7);
	CALLF(0x45f7, 0x0533, 0x0190);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_01f2;
	rAX = DGW(0xef40);
	{ (void)alu_sub(rAX, BPW(-0x4), 0, 2, 0x38); }
	IC(3);
	if (cond(15))
		goto L_01f2;
	rAX = DGW(0xef40);
	rAX = (uint16_t)alu_add(rAX, 0x14, 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(-0x4), 0, 2, 0x30); }
	IC(4);
	if (cond(12))
		goto L_01f2;
	rAX = DGW(0xe6fc);
	rAX = (uint16_t)alu_add(rAX, 0x14, 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(-0x2), 0, 2, 0x38); }
	IC(4);
	if (cond(15))
		goto L_01c3;
	rAX = DGW(0xe6fc);
	rAX = (uint16_t)alu_add(rAX, 0x50, 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(-0x2), 0, 2, 0x30); }
	IC(4);
	if (cond(12))
		goto L_01c3;
	rSI = 0x1;
	IC(1);
L_01c3:;
	rAX = DGW(0xe6fc);
	{ (void)alu_sub(rAX, BPW(-0x2), 0, 2, 0x38); }
	IC(3);
	if (cond(15))
		goto L_01d9;
	rAX = DGW(0xe6fc);
	rAX = (uint16_t)alu_add(rAX, 0x14, 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(-0x2), 0, 2, 0x30); }
	IC(4);
	if (cond(12))
		goto L_01d9;
	rSI = 0x4b;
	IC(1);
L_01d9:;
	rAX = DGW(0xe6fc);
	rAX = (uint16_t)alu_add(rAX, 0x50, 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(-0x2), 0, 2, 0x38); }
	IC(4);
	if (cond(15))
		goto L_01f2;
	rAX = DGW(0xe6fc);
	rAX = (uint16_t)alu_add(rAX, 0x64, 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(-0x2), 0, 2, 0x30); }
	IC(4);
	if (cond(12))
		goto L_01f2;
	rSI = 0x4d;
	IC(1);
L_01f2:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_01f9;
	IC(1);
	LOOP(0x0169);
	goto L_0169;
L_01f9:;
	SET_BPW(-0x6, rSI);
	rCX = 0x4;
	rBX = 0x2cc;
	IC(3);
L_0202:;
	rAX = (uint16_t)(rd16(LIN(sCS, rBX)));
	{ (void)alu_sub(rAX, BPW(-0x6), 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_0212;
	rBX = (uint16_t)alu_add(rBX, 0x2, 0, 2, 0x3f);
	IC(2);
	if (--rCX != 0) {
		LOOP(0x0202);
		goto L_0202;
	}
	IC(1);
	goto L_02c5;
L_0212:;
	IC(1);
	{ uint16_t t = rd16(LIN(sCS, (uint16_t)(rBX + 0x8)));
	return jump_any(0x2777, t); }
L_02c5:;
	IC(1);
	LOOP(0x0145);
	goto L_0145;
L_02c8:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* 2777:02dc: a msgbox routine (calls through a pointer) */
int rw_msgbox_02dc(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(8, 0x02f2);
	push16(DGW(0xef22));
	push16(rDI);
	push16(rSI);
	IC(4);
	CALLF_PTR(0xeef4, 0x02fc);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rSI = (uint16_t)alu_sub(rSI, BPW(0xa), 0, 2, 0x3f);
	push16(DGW(0xef22));
	rAX = (uint16_t)((uint16_t)(rDI + 0xffff));
	push16(rAX);
	push16(rSI);
	IC(7);
	CALLF_PTR(0xeef4, 0x030f);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef22));
	push16(rDI);
	push16(rSI);
	IC(5);
	CALLF_PTR(0xeef4, 0x031c);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef22));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	push16(rAX);
	push16(rSI);
	IC(6);
	CALLF_PTR(0xeef4, 0x032c);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rSI = (uint16_t)alu_sub(rSI, BPW(0xa), 0, 2, 0x3f);
	push16(DGW(0xef22));
	rAX = (uint16_t)((uint16_t)(rDI + 0xfffe));
	push16(rAX);
	push16(rSI);
	IC(7);
	CALLF_PTR(0xeef4, 0x033f);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef22));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0002));
	push16(rAX);
	push16(rSI);
	IC(6);
	CALLF_PTR(0xeef4, 0x034f);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef22));
	rAX = (uint16_t)((uint16_t)(rDI + 0xffff));
	push16(rAX);
	push16(rSI);
	IC(6);
	CALLF_PTR(0xeef4, 0x035f);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef22));
	push16(rDI);
	push16(rSI);
	IC(5);
	CALLF_PTR(0xeef4, 0x036c);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef22));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	push16(rAX);
	push16(rSI);
	IC(6);
	CALLF_PTR(0xeef4, 0x037c);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rSI = (uint16_t)alu_sub(rSI, BPW(0xa), 0, 2, 0x3f);
	push16(DGW(0xef22));
	rAX = (uint16_t)((uint16_t)(rDI + 0xffff));
	push16(rAX);
	push16(rSI);
	IC(7);
	CALLF_PTR(0xeef4, 0x038f);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef22));
	push16(rDI);
	push16(rSI);
	IC(5);
	CALLF_PTR(0xeef4, 0x039c);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef22));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	push16(rAX);
	push16(rSI);
	IC(6);
	CALLF_PTR(0xeef4, 0x03ac);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rSI = (uint16_t)alu_sub(rSI, BPW(0xa), 0, 2, 0x3f);
	push16(DGW(0xef22));
	rAX = (uint16_t)((uint16_t)(rDI + 0xffff));
	push16(rAX);
	push16(rSI);
	IC(7);
	CALLF_PTR(0xeef4, 0x03bf);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef22));
	push16(rDI);
	push16(rSI);
	IC(5);
	CALLF_PTR(0xeef4, 0x03cc);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef22));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	push16(rAX);
	push16(rSI);
	IC(6);
	CALLF_PTR(0xeef4, 0x03dc);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rSI = (uint16_t)alu_sub(rSI, BPW(0xa), 0, 2, 0x3f);
	push16(DGW(0xef22));
	rAX = (uint16_t)((uint16_t)(rDI + 0xffff));
	push16(rAX);
	push16(rSI);
	IC(7);
	CALLF_PTR(0xeef4, 0x03ef);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef22));
	push16(rDI);
	push16(rSI);
	IC(5);
	CALLF_PTR(0xeef4, 0x03fc);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef22));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	push16(rAX);
	push16(rSI);
	IC(6);
	CALLF_PTR(0xeef4, 0x040c);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rSI = (uint16_t)alu_sub(rSI, BPW(0xa), 0, 2, 0x3f);
	push16(DGW(0xef22));
	rAX = (uint16_t)((uint16_t)(rDI + 0xffff));
	push16(rAX);
	push16(rSI);
	IC(7);
	CALLF_PTR(0xeef4, 0x041f);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef22));
	push16(rDI);
	push16(rSI);
	IC(5);
	CALLF_PTR(0xeef4, 0x042c);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef22));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	push16(rAX);
	push16(rSI);
	IC(6);
	CALLF_PTR(0xeef4, 0x043c);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(5);
	return retf();
}

/* ---- 29c5 (play): source file play.cpp: a tank's turn, the status line ---- */

/* 29c5:0fe1: a play routine (calls 2b26:1530, 0b79:0002, physics_05e9, player_0abe, crt_9af6) */
int rw_play_0fe1(void)
{
	enter(0x2);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0ff2);
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(3);
	CALLF(0x2b26, 0x1530, 0x0fff);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_DGW(0xe4ee, rAX);
	rAX = DGW(0xe4ee);
	{ (void)alu_sub(rAX, DGW(0xd548), 0, 2, 0x3f); }
	IC(5);
	if (cond(5))
		goto L_1011;
	IC(1);
	goto L_10fe;
L_1011:;
	rAX = DGW(0xe4ee);
	{ (void)alu_sub(rAX, DGW(0xd54a), 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_101d;
	IC(1);
	goto L_10ea;
L_101d:;
	(void)alu_sub(DGW(DG_CFG_DIE_COMMENTS), 0x1, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_1027;
	IC(1);
	goto L_10ea;
L_1027:;
	IC(1);
	CALLF(0x0b79, 0x0002, 0x102c);
	rAX = DGW(0xe4ee);
	{ (void)alu_sub(rAX, DGW(0xd54c), 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_1038;
	IC(1);
	goto L_10e8;
L_1038:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0094)); (void)alu_sub(rd16(A), 0xffff, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_1052;
	les_bx_ds(DG_CUR_TANK);
	rAX = 0xb4;
	rAX = (uint16_t)alu_sub(rAX, ESW(TANK_ANGLE), 0, 2, 0x3f);
	IC(4);
	goto L_105b;
L_1052:;
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(TANK_ANGLE);
	IC(2);
L_105b:;
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(0x32, rAX);
	push16(0);
	les_bx_ds(DG_CUR_TANK);
	push16(ESW(0x3c));
	les_bx_ds(DG_CUR_TANK);
	push16(ESW(0x3a));
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(10);
	CALLF(0x1f60, 0x05e9, 0x1082);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	rDI = rAX;
	IC(3);
	goto L_10d7;
L_1089:;
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(TANK_POWER);
	SET_BPW(-0x2, rAX);
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x0);
	rSI = rAX;
	{ (void)alu_sub(rSI, 0xfff1, 0, 2, 0x3f); }
	IC(8);
	if (cond(13))
		goto L_10a6;
	rSI = 0xfff1;
	IC(2);
	goto L_10ae;
L_10a6:;
	{ (void)alu_sub(rSI, 0xf, 0, 2, 0x3f); }
	IC(2);
	if (cond(14))
		goto L_10ae;
	rSI = 0xf;
	IC(1);
L_10ae:;
	push16(rSI);
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(4);
	CALLF(0x2b26, 0x0abe, 0x10bc);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(TANK_POWER);
	{ (void)alu_sub(rAX, BPW(-0x2), 0, 2, 0x3f); }
	IC(5);
	if (cond(5))
		goto L_10cf;
	IC(1);
	goto L_10e2;
L_10cf:;
	push16(0xf);
	IC(2);
	CALLF(0x0110, 0x9af6, 0x10d6);
	rCX = pop16();
	IC(1);
L_10d7:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + TANK_POWER)); (void)alu_sub(rd16(A), rDI, 0, 2, 0x3f); }
	IC(3);
	if (cond(5)) {
		LOOP(0x1089);
		goto L_1089;
	}
L_10e2:;
	rAX = DGW(0xd548);
	SET_DGW(0xe4ee, rAX);
	IC(2);
L_10e8:;
	IC(1);
	goto L_10fc;
L_10ea:;
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(0xb0, 0x0);
	SET_ESW(0xae, 0x0);
	IC(3);
L_10fc:;
	IC(1);
	goto L_10fe;
L_10fe:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 29c5:1505: a play routine (calls gauges_0000, speaker_0007) */
int rw_play_1505(void)
{
	enter(0x2);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x1516);
	les_bx_ds(0xe1de);
	rDI = (uint16_t)(rd16(LIN(sES, rBX)));
	IC(2);
L_151d:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	{ (void)alu_sub(rDI, DGW(0x61e4), 0, 2, 0x38); }
	IC(3);
	if (cond(14))
		goto L_1526;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(1);
L_1526:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_1531;
	SET_BPW(-0x2, 0x1);
	IC(2);
	goto L_1557;
L_1531:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rSI = rDI;
	rSI = (uint16_t)alu_shift(23, rSI, 4, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rSI + 0x617a))));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x38); }
	IC(9);
	if (cond(14))
		goto L_1552;
	rAX = 0x1;
	IC(2);
	goto L_1554;
L_1552:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_1554:;
	SET_BPW(-0x2, rAX);
	IC(1);
L_1557:;
	les_bx_ds(0xe1de);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), rDI, 0, 2, 0x8); }
	IC(3);
	if (cond(4))
		goto L_1566;
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4)) {
		LOOP(0x151d);
		goto L_151d;
	}
L_1566:;
	les_bx_ds(0xe1de);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), rDI, 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_158d;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 4, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x616c, 0, 2, 0x3f);
	SET_DGW(0xe1e0, sDS);
	SET_DGW(0xe1de, rAX);
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(8);
	CALLF(0x3823, 0x0000, 0x158b);
	IC(1);
	goto L_1597;
L_158d:;
	push16(0x28);
	push16(0xc8);
	IC(3);
	CALLF(0x4681, 0x0007, 0x1597);
L_1597:;
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_159c;
L_159c:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 29c5:15a0: a play routine (calls player_14e9) */
int rw_play_15a0(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	STACK_CHECK(6, 0x15b0);
	les_bx_ds(DG_CUR_TANK);
	rSI = ESW(0x9a);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(3);
L_15bb:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	{ (void)alu_sub(rSI, DGW(0xd552), 0, 2, 0x38); }
	IC(3);
	if (cond(14))
		goto L_15c6;
	rSI = DGW(0xd548);
	IC(1);
L_15c6:;
	{ (void)alu_sub(rSI, DGW(0xd548), 0, 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_15d1;
	rDI = 0x1;
	IC(2);
	goto L_15ef;
L_15d1:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x38); }
	IC(7);
	if (cond(14))
		goto L_15eb;
	rAX = 0x1;
	IC(2);
	goto L_15ed;
L_15eb:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_15ed:;
	rDI = rAX;
	IC(1);
L_15ef:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x009a)); (void)alu_sub(rd16(A), rSI, 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_15fe;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x3f);
	IC(2);
	if (cond(4)) {
		LOOP(0x15bb);
		goto L_15bb;
	}
L_15fe:;
	push16(rSI);
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(4);
	CALLF(0x2b26, 0x14e9, 0x160c);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(2);
	goto L_1611;
L_1611:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* ---- 2b26 (player): source file player.cpp: the players ---- */

/* 2b26:06be: a player routine (no calls) */
int rw_player_06be(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x06cc);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(3);
	if (cond(4))
		goto L_06de;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x1, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_06e2;
L_06de:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_06e5;
L_06e2:;
	rAX = 0x1;
	IC(1);
L_06e5:;
	rBP = pop16();
	IC(2);
	return retf();
}

/* 2b26:0718: a player routine (no calls) */
int rw_player_0718(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0726);
	les_bx(0x6);
	rAX = BPW(0xa);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00aa)); uint32_t r = alu_sub(rd16(A), rAX, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(4);
	goto L_074e;
L_0733:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00aa)); uint32_t r = alu_add(rd16(A), 0xa, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd564);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_dec(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(8);
L_074e:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00aa)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x30); }
	IC(3);
	if (cond(13))
		goto L_076e;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd564);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x38); }
	IC(7);
	if (cond(15)) {
		LOOP(0x0733);
		goto L_0733;
	}
L_076e:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00aa)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(13))
		goto L_0783;
	les_bx(0x6);
	SET_ESW(0xaa, 0x0);
	IC(2);
L_0783:;
	rBP = pop16();
	IC(2);
	return retf();
}

/* 2b26:1530: a player routine (calls player_14e9) */
int rw_player_1530(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x153f);
	les_bx(0x6);
	rAX = ESW(0x9a);
	{ (void)alu_sub(rAX, DGW(0xd548), 0, 2, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_154f;
	IC(1);
	goto L_1599;
L_154f:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(sES);
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rAX = (uint16_t)(rd16(LIN(sES, (uint16_t)(rSI + 0x009a))));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	sES = pop16();
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(10);
	if (cond(15))
		goto L_1580;
	push16(DGW(0xd548));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALL_OWN(0x14e9, 0x1579);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(2);
	goto L_1599;
L_1580:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(sES);
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rAX = (uint16_t)(rd16(LIN(sES, (uint16_t)(rSI + 0x009a))));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x1);
	sES = pop16();
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_dec(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	IC(9);
L_1599:;
	les_bx(0x6);
	rAX = ESW(0x9a);
	IC(3);
	goto L_15a3;
L_15a3:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* ---- 3205 (score_ui): the score screens ("(of 4)", "%s: %d") ---- */

/* 3205:0005: a score_ui routine (calls lxmul, ftol; floating point) */
int rw_score_ui_0005(void)
{
	enter(0x4);
	STACK_CHECK(3, 0x0014);
	(void)alu_sub(DGW(DG_CFG_FREE_MARKET), 0x0, 0, 2, 0x1e);
	IC(2);
	if (cond(4))
		goto L_0027;
	x87_fld_m64(DSA(0x6144));
	x87_fst_m64(DSA(0x613c), 1);
	IC(3);
L_0027:;
	rAX = DGW(0xec6e);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rBX = DGW(0xec76);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x21);
	push16(rAX);
	push16(rDX);
	rDX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1212))));
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1210))));
	rCX = pop16();
	rBX = pop16();
	IC(11);
	GAME_STACK_PUSHED(0x0043); { uint32_t p_ = game_lxmul((uint32_t)rDX << 16 | rAX, (uint32_t)rCX << 16 | rBX); rAX = (uint16_t)p_; rDX = (uint16_t)(p_ >> 16); }
	SET_BPW(-0x4, rAX);
	SET_BPW(-0x2, rDX);
	x87_fild_m32(SSA(rBP - 0x4));
	x87_op_m64(X87_MUL, DSA(0x613c));
	rBX = DGW(0xec76);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x21);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x11fc))));
	SET_BPW(-0x4, rAX);
	x87_fild_m16(SSA(rBP - 0x4));
	x87_reg(6, 0xf9);
	IC(11);
	GAME_STACK_PUSHED(0x006c); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	leave();
	IC(2);
	return retf();
}

/* 3205:0070: a score_ui routine (calls gfx_3f60_00f0, crt_5754, text_0b87, text_0684, 0005) */
int rw_score_ui_0070(void)
{
	enter(0x8);
	STACK_CHECK(3, 0x007f);
	IC(2);
	CALL_OWN(0x0005, 0x0083);
	SET_BPW(-0x6, rDX);
	SET_BPW(-0x8, rAX);
	push16(BPW(-0x6));
	push16(BPW(-0x8));
	IC(5);
	CALLF(0x3f60, 0x00f0, 0x0094);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(rDX);
	push16(rAX);
	push16(DGW(0x20be));
	push16(DGW(0x20bc));
	push16(sDS);
	push16(0xe15e);
	IC(8);
	CALLF(0x0110, 0x5754, 0x00aa);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(sDS);
	push16(0xe15e);
	push16(DGW(0x234a));
	push16(DGW(0x2348));
	push16(sDS);
	push16(0x614c);
	push16(sDS);
	push16(0xe05e);
	IC(10);
	CALLF(0x0110, 0x5754, 0x00c6);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(sDS);
	push16(0xe05e);
	IC(4);
	CALLF(0x4699, 0x0b87, 0x00d2);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x4, rAX);
	les_bx(0x6);
	rAX = ESW(0x4);
	les_bx(0x6);
	rAX = (uint16_t)alu_sub(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x4), 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	SET_BPW(-0x2, rAX);
	push16(sDS);
	push16(0xe05e);
	les_bx(0x6);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_add(rAX, 0x44, 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, BPW(-0x2), 0, 2, 0x3f);
	push16(rAX);
	IC(20);
	CALLF(0x4699, 0x0684, 0x010b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	leave();
	IC(3);
	return retf();
}

/* 3205:0110: a score_ui routine (calls icons_0135, gfx_state_028f, 0070; calls through a pointer) */
int rw_score_ui_0110(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x011e);
	push16(DGW(0xef2e));
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = DGW(0xec72);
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
	CALLF_PTR(0xef0c, 0x015a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(DGW(0xef30));
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = DGW(0xec72);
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
	CALLF_PTR(0xef0c, 0x0199);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(DGW(0xec76));
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = DGW(0xec74);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4a), 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xec74);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x48);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfff3, 0, 2, 0x3f);
	push16(rAX);
	IC(22);
	CALLF(0x2081, 0x0135, 0x01de);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xec76));
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = DGW(0xec74);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4a), 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xec74);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4c);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x3f);
	push16(rAX);
	IC(22);
	CALLF(0x2081, 0x0135, 0x0223);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef22));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x022f);
	rCX = pop16();
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALL_OWN(0x0070, 0x023a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 3205:02bc: a score_ui routine (calls listh_0166, 0005) */
int rw_score_ui_02bc(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x02ca);
	les_bx_ds(0xec78);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xec76);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = DGW(0xec6e);
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_sub(rd16(A), rAX, 0, 2, 0x3f); wr16(A, (uint16_t)(r)); }
	IC(9);
	CALL_OWN(0x0005, 0x02e4);
	push16(rDX);
	push16(rAX);
	push16(DGW(0xec7a));
	push16(DGW(0xec78));
	IC(5);
	CALLF(0x1199, 0x0166, 0x02f3);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	SET_DGW(0xec70, 0x1);
	rAX = 0x1;
	rBP = pop16();
	IC(5);
	return retf();
}

/* 3205:0350: a score_ui routine (calls dlg_00e2, dlg_2577, crt_5754, dlg_2cd1, dlg_2a9b, dlg_2862 and more; floating point) */
int rw_score_ui_0350(void)
{
	enter(0x1c);
	push16(rSI);
	rSI = BPW(0xa);
	STACK_CHECK(5, 0x0363);
	SET_DGW(0xec76, rSI);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_DGW(0xec7a, rDX);
	SET_DGW(0xec78, rAX);
	SET_DGW(0xec70, 0x0);
	SET_DGW(0xec6e, 0x1);
	push16(0);
	push16(0);
	push16(0);
	push16(0);
	IC(12);
	CALLF(0x4029, 0x00e2, 0x038d);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_BPW(-0xc, rDX);
	SET_BPW(-0xe, rAX);
	les_bx(-0xe);
	SET_ESW(0x1e, 0xecc);
	SET_ESW(0x1c, 0x874);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_BPW(-0x10, rDX);
	SET_BPW(-0x12, rAX);
	les_bx(-0x12);
	SET_ESW(0x1a, 0x3205);
	SET_ESW(0x18, 0x23f);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_BPW(-0x14, rDX);
	SET_BPW(-0x16, rAX);
	les_bx(-0x16);
	SET_ESW(0x16, 0x3205);
	SET_ESW(0x14, 0x110);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x234e));
	push16(DGW(0x234c));
	push16(0x5);
	push16(0x14);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(33);
	CALLF(0x4029, 0x2577, 0x0404);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x1e);
	SET_DGW(0xec72, rAX);
	push16(0x4029);
	push16(0x17d0);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x21);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x11f8)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x11f6)))));
	push16(0x17);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(13);
	CALLF(0x4029, 0x2577, 0x042c);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x0);
	SET_DGW(0xec74, rAX);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	push16(DGW(0x2342));
	push16(DGW(0x2340));
	push16(sDS);
	push16(0x6153);
	push16(sDS);
	push16(0xe05e);
	IC(15);
	CALLF(0x0110, 0x5754, 0x0458);
	rSP = (uint16_t)alu_add(rSP, 0xe, 0, 2, 0x3f);
	push16(0x4029);
	push16(0x17d0);
	push16(sDS);
	push16(0xe05e);
	push16(0x26);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(10);
	CALLF(0x4029, 0x2577, 0x0474);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x0);
	SET_BPW(-0xa, rAX);
	push16(0);
	x87_reg(1, 0xe8);
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x28), 1);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	SET_BPW(-0x18, rAX);
	x87_fild_m16(SSA(rBP - 0x18));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x30), 1);
	x87_reg(1, 0xe8);
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x38), 1);
	x87_reg(1, 0xe8);
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x40), 1);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x2346));
	push16(DGW(0x2344));
	push16(0x35);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(35);
	CALLF(0x4029, 0x2cd1, 0x04de);
	rSP = (uint16_t)alu_add(rSP, 0x32, 0, 2, 0x3f);
	SET_DGW(0xec6c, rAX);
	push16(0x3205);
	push16(0x2bc);
	push16(0);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x2352));
	push16(DGW(0x2350));
	push16(0xffff);
	push16(0xffff);
	push16(0x55);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(16);
	CALLF(0x4029, 0x2a9b, 0x050d);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x0);
	SET_BPW(-0x8, rAX);
	push16(0x4029);
	push16(0x5c8d);
	push16(0);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x2356));
	push16(DGW(0x2354));
	push16(0xffff);
	push16(0xffff);
	push16(0x55);
	rAX = BPW(-0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-0x4);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x48);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(23);
	CALLF(0x4029, 0x2a9b, 0x0551);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x3f);
	SET_BPW(-0x6, rAX);
	push16(0x3205);
	push16(0x303);
	push16(0xffb8);
	push16(0x4029);
	push16(0x17d0);
	push16(0x48);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(11);
	CALLF(0x4029, 0x2862, 0x0572);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(0x3205);
	push16(0x303);
	push16(0xffb0);
	push16(0x4029);
	push16(0x17d0);
	push16(0x50);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(10);
	CALLF(0x4029, 0x2862, 0x0590);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(5);
	CALLF(0x4029, 0x36db, 0x05a0);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_BPW(-0x1a, rDX);
	SET_BPW(-0x1c, rAX);
	push16(DGW(0xef3a));
	push16(DGW(0xef3e));
	push16(0);
	push16(0);
	push16(BPW(-0x1a));
	push16(BPW(-0x1c));
	IC(12);
	CALLF(0x4029, 0x019c, 0x05c6);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(DGW(0xec72));
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(5);
	CALLF(0x4029, 0x2c62, 0x05d8);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(BPW(-0xa));
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(5);
	CALLF(0x4029, 0x2c62, 0x05e9);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xec74));
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(5);
	CALLF(0x4029, 0x2c62, 0x05fb);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xec6c));
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(5);
	CALLF(0x4029, 0x2c62, 0x060d);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(8);
	CALLF(0x4029, 0x4808, 0x0622);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(0x1);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(5);
	CALLF(0x4029, 0x045d, 0x0632);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(4);
	CALLF(0x4029, 0x024c, 0x0640);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	(void)alu_sub(DGW(0xec70), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0687;
	IC(1);
	CALLF(0x0ecc, 0x05f0, 0x064f);
	push16(DGW(0xec7a));
	push16(DGW(0xec78));
	IC(3);
	CALLF(0x0ecc, 0x2aee, 0x065c);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd554);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(8);
	if (cond(15))
		goto L_0687;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0028)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_0687;
	les_bx(0x6);
	SET_ESW(0x28, 0x0);
	IC(2);
L_0687:;
	IC(1);
	goto L_0689;
L_0689:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* ---- 35fd (title): the title screen and its menus ("** Shareware Version **") ---- */

/* 35fd:0161: a title routine (calls 13b5:141a, dlg_37bc) */
int rw_title_0161(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x016f);
	IC(1);
	CALLF(0x13b5, 0x141a, 0x0174);
	SET_DGW(0x6314, 0x0);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALLF(0x4029, 0x37bc, 0x0185);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rBP = pop16();
	IC(4);
	return retf();
}

/* ---- 3865 (inventory): the inventory screen ---- */

/* 3865:0001: a inventory routine (calls gfx_state_028f, crt_5754, text_0684, icons_00c7, 01c6; calls through a pointer) */
int rw_inventory_0001(void)
{
	enter(0x4);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0012);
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
	CALLF_PTR(0xef0c, 0x0045);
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
	CALLF_PTR(0xef0c, 0x007b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rDI = 0x1;
	IC(3);
	goto L_00b8;
L_0083:;
	les_bx_ds(0xee2e);
	push16(ESW(0x1a));
	les_bx(0x6);
	rAX = ESW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0xfffd, 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_add(rAX, 0x18, 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x1e, 2, 0x0);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x3, 0, 2, 0x3f);
	push16(rAX);
	IC(17);
	CALLF_PTR(0xef10, 0x00b4);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(2);
L_00b8:;
	{ (void)alu_sub(rDI, DGW(0x6482), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0083);
		goto L_0083;
	}
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(2);
	goto L_00f9;
L_00c2:;
	les_bx_ds(0xee2e);
	push16(ESW(0x1a));
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = rDI;
	rDX = (uint16_t)alu_imul(rDX, 0xf, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x26, 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, 0xfffc, 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, 0x4, 0, 2, 0x3f);
	push16(rAX);
	IC(18);
	CALLF_PTR(0xef0c, 0x00f5);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(2);
L_00f9:;
	rAX = DGW(0xee2c);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, DGW(0x6482), 2))) { IC(3); BAIL_RW(0x00fe); }
	{ (void)alu_sub(rAX, rDI, 0, 2, 0x3f); }
	IC(6);
	if (cond(15)) {
		LOOP(0x00c2);
		goto L_00c2;
	}
	push16(DGW(0xef22));
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x010f);
	rCX = pop16();
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(3);
	goto L_019f;
L_0115:;
	rAX = rDI;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, DGW(0x6482), 2))) { IC(2); BAIL_RW(0x0118); }
	rDX = (uint16_t)alu_imul(rDX, 0x1e, 2, 0x0);
	les_bx(0x6);
	rDX = (uint16_t)alu_add(rDX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rDX = (uint16_t)alu_add(rDX, 0x6, 0, 2, 0x0);
	SET_BPW(-0x2, rDX);
	les_bx(0x6);
	rAX = ESW(0x2);
	push16(rAX);
	rAX = rDI;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, DGW(0x6482), 2))) { IC(13); BAIL_RW(0x0136); }
	rAX = (uint16_t)alu_imul(rAX, 0xf, 2, 0x0);
	rDX = pop16();
	rDX = (uint16_t)alu_add(rDX, rAX, 0, 2, 0x0);
	rDX = (uint16_t)alu_add(rDX, 0x19, 0, 2, 0x0);
	SET_BPW(-0x4, rDX);
	les_bx_ds(0xee2e);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rSI = rDI;
	rSI = (uint16_t)alu_add(rSI, rSI, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rSI + 0xed60))));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	push16(sDS);
	push16(0x6484);
	push16(sDS);
	push16(0xe05e);
	IC(32);
	CALLF(0x0110, 0x5754, 0x016b);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(sDS);
	push16(0xe05e);
	push16(BPW(-0x4));
	push16(BPW(-0x2));
	IC(6);
	CALLF(0x4699, 0x0684, 0x017d);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(DGW(0xef22));
	rBX = rDI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xed60)))));
	push16(BPW(-0x4));
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_add(rAX, 0xd, 0, 2, 0x3f);
	push16(rAX);
	IC(10);
	CALLF(0x2081, 0x00c7, 0x019b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(2);
L_019f:;
	{ (void)alu_sub(rDI, DGW(0xee2c), 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_01a8;
	IC(1);
	LOOP(0x0115);
	goto L_0115;
L_01a8:;
	push16(0);
	push16(DGW(0xee2a));
	push16(DGW(0xee28));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(8);
	CALL_OWN(0x01c6, 0x01bd);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	IC(2);
	goto L_01c2;
L_01c2:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 3865:01c6: a inventory routine (calls gfx_state_028f, gfx_util_0180; calls through a pointer) */
int rw_inventory_01c6(void)
{
	enter(0x8);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x01d7);
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_imul(rAX, 0x1e, 2, 0x0);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x4, 0, 2, 0x0);
	rSI = rAX;
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = BPW(0xc);
	rDX = (uint16_t)alu_imul(rDX, 0xf, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x18, 0, 2, 0x0);
	rDI = rAX;
	(void)alu_sub(BPW(0xe), 0x0, 0, 2, 0x3f);
	IC(15);
	if (cond(4))
		goto L_026d;
	push16(DGW(0xef28));
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x020b);
	rCX = pop16();
	rAX = (uint16_t)((uint16_t)(rDI + 0x000d));
	SET_BPW(-0x2, rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x001c));
	SET_BPW(-0x4, rAX);
	SET_BPW(-0x6, rDI);
	SET_BPW(-0x8, rSI);
	push16(DGW(0x6e2a));
	push16(BPW(-0x6));
	push16(BPW(-0x4));
	push16(BPW(-0x8));
	IC(12);
	CALLF_PTR(0xef0c, 0x022f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	push16(BPW(-0x2));
	push16(BPW(-0x6));
	push16(BPW(-0x8));
	IC(6);
	CALLF_PTR(0xef10, 0x0243);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(BPW(-0x8));
	IC(6);
	CALLF_PTR(0xef0c, 0x0257);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	push16(BPW(-0x2));
	push16(BPW(-0x6));
	push16(BPW(-0x4));
	IC(6);
	CALLF_PTR(0xef10, 0x026b);
	IC(1);
	goto L_027c;
L_026d:;
	rAX = (uint16_t)((uint16_t)(rDI + 0x000d));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x001c));
	push16(rAX);
	push16(rDI);
	push16(rSI);
	IC(7);
	CALLF(0x3ebb, 0x0180, 0x027c);
L_027c:;
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(5);
	return retf();
}

/* 3865:0395: a inventory routine (calls player_06e9, dlg_00e2, dlg_2577, dlg_2862, dlg_2c62, dlg_019c and more) */
int rw_inventory_0395(void)
{
	enter(0xc);
	push16(rSI);
	push16(rDI);
	rDI = BPW(0xa);
	STACK_CHECK(6, 0x03a9);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_DGW(0xee30, rDX);
	SET_DGW(0xee2e, rAX);
	SET_DGW(0xee32, rDI);
	SET_DGW(0xee2c, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(8);
	goto L_03ff;
L_03c4:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x38); }
	IC(7);
	if (cond(15))
		goto L_03f0;
	{ (void)alu_sub(rSI, DGW(0xd564), 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_03fe;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x2b26, 0x06e9, 0x03e9);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x38);
	IC(3);
	if (cond(14))
		goto L_03fe;
L_03f0:;
	rBX = DGW(0xee2c);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xed60)), rSI);
	{ uint32_t A = DSA(0xee2c); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(4);
L_03fe:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_03ff:;
	{ (void)alu_sub(rSI, DGW(0x1bb6), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x03c4);
		goto L_03c4;
	}
	(void)alu_sub(DGW(0xee2c), 0x24, 0, 2, 0x38);
	IC(2);
	if (cond(14))
		goto L_0414;
	SET_DGW(0x6482, 0x7);
	IC(2);
	goto L_0438;
L_0414:;
	(void)alu_sub(DGW(0xee2c), 0x19, 0, 2, 0x38);
	IC(2);
	if (cond(14))
		goto L_0423;
	SET_DGW(0x6482, 0x6);
	IC(2);
	goto L_0438;
L_0423:;
	(void)alu_sub(DGW(0xee2c), 0x10, 0, 2, 0x38);
	IC(2);
	if (cond(14))
		goto L_0432;
	SET_DGW(0x6482, 0x5);
	IC(2);
	goto L_0438;
L_0432:;
	SET_DGW(0x6482, 0x4);
	IC(1);
L_0438:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	SET_DGW(0xee2a, rAX);
	SET_DGW(0xee28, rAX);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x8);
	IC(5);
	if (cond(5))
		goto L_0477;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0471;
L_0448:;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xed60))));
	les_bx(0x6);
	{ (void)alu_sub(rAX, ESW(0x16), 0, 2, 0x8); }
	IC(6);
	if (cond(5))
		goto L_0470;
	rAX = rSI;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, DGW(0x6482), 2))) { IC(2); BAIL_RW(0x045c); }
	SET_DGW(0xee28, rDX);
	rAX = rSI;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, DGW(0x6482), 2))) { IC(6); BAIL_RW(0x0467); }
	SET_DGW(0xee2a, rAX);
	IC(9);
	goto L_0477;
L_0470:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0471:;
	{ (void)alu_sub(rSI, DGW(0xee2c), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0448);
		goto L_0448;
	}
L_0477:;
	rAX = DGW(0xee2c);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, DGW(0x6482), 2))) { IC(3); BAIL_RW(0x047c); }
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rAX = (uint16_t)alu_imul(rAX, 0xf, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x19, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0x6482);
	rAX = (uint16_t)alu_imul(rAX, 0x1e, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x6, 0, 2, 0x3f);
	push16(rAX);
	push16(0);
	push16(0);
	IC(15);
	CALLF(0x4029, 0x00e2, 0x049b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_BPW(-0x6, rDX);
	SET_BPW(-0x8, rAX);
	les_bx(-0x8);
	SET_ESW(0x16, 0x3865);
	SET_ESW(0x14, 0x1);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_BPW(-0xa, rDX);
	SET_BPW(-0xc, rAX);
	les_bx(-0xc);
	SET_ESW(0xc, 0x1);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x22ae));
	push16(DGW(0x22ac));
	push16(0x5);
	push16(0);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(25);
	CALLF(0x4029, 0x2577, 0x04f1);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(0x3865);
	push16(0x283);
	push16(0xfeb8);
	push16(0x4029);
	push16(0x17d0);
	push16(0x148);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(10);
	CALLF(0x4029, 0x2862, 0x0511);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(0x3865);
	push16(0x283);
	push16(0xfeb0);
	push16(0x4029);
	push16(0x17d0);
	push16(0x150);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(10);
	CALLF(0x4029, 0x2862, 0x0531);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(0x3865);
	push16(0x283);
	push16(0xfeb5);
	push16(0x4029);
	push16(0x17d0);
	push16(0x14b);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(10);
	CALLF(0x4029, 0x2862, 0x0551);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(0x3865);
	push16(0x283);
	push16(0xfeb3);
	push16(0x4029);
	push16(0x17d0);
	push16(0x14d);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(10);
	CALLF(0x4029, 0x2862, 0x0571);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(0x3865);
	push16(0x283);
	push16(0xfeb9);
	push16(0x4029);
	push16(0x17d0);
	push16(0x147);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(10);
	CALLF(0x4029, 0x2862, 0x0591);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(0x3865);
	push16(0x283);
	push16(0xfeb1);
	push16(0x4029);
	push16(0x17d0);
	push16(0x14f);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(10);
	CALLF(0x4029, 0x2862, 0x05b1);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(0x3865);
	push16(0x283);
	push16(0xfeb7);
	push16(0x4029);
	push16(0x17d0);
	push16(0x149);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(10);
	CALLF(0x4029, 0x2862, 0x05d1);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(0x3865);
	push16(0x283);
	push16(0xfeaf);
	push16(0x4029);
	push16(0x17d0);
	push16(0x151);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(10);
	CALLF(0x4029, 0x2862, 0x05f1);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(0x3865);
	push16(0x283);
	push16(0xffe0);
	push16(0x4029);
	push16(0x17d0);
	push16(0x20);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(10);
	CALLF(0x4029, 0x2862, 0x060f);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(0x3865);
	push16(0x283);
	push16(0xfff3);
	push16(0x4029);
	push16(0x17d0);
	push16(0xd);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(10);
	CALLF(0x4029, 0x2862, 0x062d);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(0);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(5);
	CALLF(0x4029, 0x2c62, 0x063d);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef38));
	push16(DGW(0xef3c));
	push16(DGW(0xef40));
	push16(DGW(0xef42));
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(8);
	CALLF(0x4029, 0x019c, 0x065b);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	push16(0x3865);
	push16(0x6b5);
	rAX = DGW(0xee2c);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, DGW(0x6482), 2))) { IC(6); BAIL_RW(0x0669); }
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rAX = (uint16_t)alu_imul(rAX, 0xf, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x19, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0x6482);
	rAX = (uint16_t)alu_imul(rAX, 0x1e, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x3, 0, 2, 0x3f);
	push16(rAX);
	push16(0x17);
	push16(0x3);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(20);
	CALLF(0x4029, 0x298b, 0x068e);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(0x1);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(5);
	CALLF(0x4029, 0x045d, 0x069e);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(4);
	CALLF(0x4029, 0x024c, 0x06ac);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_06b1;
L_06b1:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 3865:06b5: a inventory routine (calls mouse_0533, speaker_0007, 2104:00ad, 01c6, 07db) */
int rw_inventory_06b5(void)
{
	enter(0x6);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x06c6);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	IC(7);
	CALLF(0x45f7, 0x0533, 0x06d5);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	SET_BPW(-0x4, rAX);
	(void)alu_sub(BPW(-0x4), 0x1, 0, 2, 0x8);
	IC(4);
	if (cond(4))
		goto L_06e6;
	SET_BPW(-0x4, 0x2);
	IC(1);
L_06e6:;
	rAX = DGW(0x6482);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	push16(rAX);
	rAX = BPW(0xa);
	rDX = pop16();
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rBX = 0x1e;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(8); BAIL_RW(0x06f5); }
	rSI = rAX;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x30);
	IC(12);
	if (cond(13))
		goto L_06ff;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(1);
L_06ff:;
	rAX = DGW(0x6482);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	{ (void)alu_sub(rAX, rSI, 0, 2, 0x30); }
	IC(4);
	if (cond(13))
		goto L_070d;
	rAX = DGW(0x6482);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rSI = rAX;
	IC(3);
L_070d:;
	rAX = BPW(0xc);
	rAX = (uint16_t)alu_add(rAX, 0xffe8, 0, 2, 0x0);
	rBX = 0xf;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(4); BAIL_RW(0x0717); }
	rDI = rAX;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x30);
	IC(8);
	if (cond(13))
		goto L_0721;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(1);
L_0721:;
	rAX = DGW(0xee2c);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, DGW(0x6482), 2))) { IC(3); BAIL_RW(0x0726); }
	{ (void)alu_sub(rAX, rDI, 0, 2, 0x30); }
	IC(6);
	if (cond(13))
		goto L_0739;
	rAX = DGW(0xee2c);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, DGW(0x6482), 2))) { IC(3); BAIL_RW(0x0733); }
	rDI = rAX;
	IC(5);
L_0739:;
	rAX = DGW(0x6482);
	alu_mul1(1, rDI, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	{ (void)alu_sub(rSI, DGW(0xee28), 0, 2, 0x3f); }
	IC(6);
	if (cond(5))
		goto L_074f;
	{ (void)alu_sub(rDI, DGW(0xee2a), 0, 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_0785;
L_074f:;
	push16(0x1);
	push16(DGW(0xee2a));
	push16(DGW(0xee28));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(7);
	CALL_OWN(0x01c6, 0x0763);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	SET_DGW(0xee28, rSI);
	SET_DGW(0xee2a, rDI);
	push16(0);
	push16(DGW(0xee2a));
	push16(DGW(0xee28));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(10);
	CALL_OWN(0x01c6, 0x0782);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	IC(1);
L_0785:;
	rAX = BPW(-0x2);
	{ (void)alu_sub(rAX, DGW(0xee2c), 0, 2, 0x3f); }
	IC(3);
	if (cond(12))
		goto L_079f;
	push16(0x28);
	push16(0xc8);
	IC(3);
	CALLF(0x4681, 0x0007, 0x0798);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_07c0;
L_079f:;
	(void)alu_sub(BPW(-0x4), 0x2, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_07c4;
	push16(0);
	rBX = BPW(-0x2);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xed60)))));
	push16(DGW(0xee30));
	push16(DGW(0xee2e));
	IC(7);
	CALLF(0x2104, 0x00ad, 0x07bd);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_07c0:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_07d7;
L_07c4:;
	push16(BPW(-0x2));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(6);
	CALL_OWN(0x07db, 0x07d2);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(2);
	goto L_07d7;
L_07d7:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 3865:07db: a inventory routine (calls speaker_0007, 3205:0350, gfx_state_028f, crt_5754, text_0684, icons_00c7 and more) */
int rw_inventory_07db(void)
{
	enter(0x8);
	push16(rSI);
	push16(rDI);
	rDI = BPW(0xa);
	STACK_CHECK(6, 0x07ef);
	{ (void)alu_sub(rDI, DGW(0xee2c), 0, 2, 0x3f); }
	IC(2);
	if (cond(12))
		goto L_0805;
	push16(0x28);
	push16(0xc8);
	IC(3);
	CALLF(0x4681, 0x0007, 0x07ff);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_0ba4;
L_0805:;
	(void)alu_sub(DGW(0xee32), 0x1, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_080f;
	IC(1);
	goto L_0977;
L_080f:;
	rBX = rDI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xed60)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_0835;
	les_bx_ds(0xee2e);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rSI = rDI;
	rSI = (uint16_t)alu_add(rSI, rSI, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rSI + 0xed60))));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(9);
	if (cond(5))
		goto L_0845;
L_0835:;
	push16(0x28);
	push16(0xc8);
	IC(3);
	CALLF(0x4681, 0x0007, 0x083f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_0974;
L_0845:;
	les_bx_ds(0xee2e);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rSI = rDI;
	rSI = (uint16_t)alu_add(rSI, rSI, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rSI + 0xed60))));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	SET_BPW(-0x2, rAX);
	rBX = rDI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xed60)))));
	push16(DGW(0xee30));
	push16(DGW(0xee2e));
	IC(15);
	CALLF(0x3205, 0x0350, 0x0875);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	les_bx_ds(0xee2e);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rSI = rDI;
	rSI = (uint16_t)alu_add(rSI, rSI, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rSI + 0xed60))));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	{ (void)alu_sub(rAX, BPW(-0x2), 0, 2, 0x8); }
	IC(11);
	if (cond(5))
		goto L_0898;
	IC(1);
	goto L_0974;
L_0898:;
	rAX = rDI;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, DGW(0x6482), 2))) { IC(2); BAIL_RW(0x089b); }
	rDX = (uint16_t)alu_imul(rDX, 0x1e, 2, 0x0);
	les_bx(0x6);
	rDX = (uint16_t)alu_add(rDX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rDX = (uint16_t)alu_add(rDX, 0x6, 0, 2, 0x0);
	SET_BPW(-0x4, rDX);
	les_bx(0x6);
	rAX = ESW(0x2);
	push16(rAX);
	rAX = rDI;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, DGW(0x6482), 2))) { IC(13); BAIL_RW(0x08b9); }
	rAX = (uint16_t)alu_imul(rAX, 0xf, 2, 0x0);
	rDX = pop16();
	rDX = (uint16_t)alu_add(rDX, rAX, 0, 2, 0x0);
	rDX = (uint16_t)alu_add(rDX, 0x19, 0, 2, 0x3f);
	SET_BPW(-0x6, rDX);
	push16(DGW(0xef28));
	IC(21);
	CALLF(0x3fb1, 0x028f, 0x08d2);
	rCX = pop16();
	push16(BPW(-0x2));
	push16(sDS);
	push16(0x6487);
	push16(sDS);
	push16(0xe05e);
	IC(7);
	CALLF(0x0110, 0x5754, 0x08e3);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(sDS);
	push16(0xe05e);
	push16(BPW(-0x6));
	push16(BPW(-0x4));
	IC(6);
	CALLF(0x4699, 0x0684, 0x08f5);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	les_bx_ds(0xee2e);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rSI = rDI;
	rSI = (uint16_t)alu_add(rSI, rSI, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rSI + 0xed60))));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(10);
	if (cond(4))
		goto L_0956;
	push16(DGW(0xef22));
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x091c);
	rCX = pop16();
	les_bx_ds(0xee2e);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rSI = rDI;
	rSI = (uint16_t)alu_add(rSI, rSI, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rSI + 0xed60))));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	push16(sDS);
	push16(0x648a);
	push16(sDS);
	push16(0xe05e);
	IC(14);
	CALLF(0x0110, 0x5754, 0x0942);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(sDS);
	push16(0xe05e);
	push16(BPW(-0x6));
	push16(BPW(-0x4));
	IC(6);
	CALLF(0x4699, 0x0684, 0x0954);
	IC(1);
	goto L_0971;
L_0956:;
	push16(DGW(0xef28));
	rBX = rDI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xed60)))));
	push16(BPW(-0x6));
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_add(rAX, 0xd, 0, 2, 0x3f);
	push16(rAX);
	IC(9);
	CALLF(0x2081, 0x00c7, 0x0971);
L_0971:;
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_0974:;
	IC(1);
	goto L_0ba4;
L_0977:;
	les_bx_ds(0xee2e);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rSI = rDI;
	rSI = (uint16_t)alu_add(rSI, rSI, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rSI + 0xed60))));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(9);
	if (cond(5))
		goto L_09b3;
	rBX = rDI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xed60))));
	{ (void)alu_sub(rAX, DGW(0xd564), 0, 2, 0x3f); }
	IC(5);
	if (cond(4))
		goto L_09b3;
	push16(0x28);
	push16(0xc8);
	IC(3);
	CALLF(0x4681, 0x0007, 0x09aa);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_0ba4;
L_09b3:;
	rBX = rDI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xed60))));
	{ (void)alu_sub(rAX, DGW(0xe4f0), 0, 2, 0x30); }
	IC(5);
	if (cond(13))
		goto L_09d2;
	rBX = rDI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xed60)))));
	IC(4);
	CALLF(0x29c5, 0x145b, 0x09ce);
	rCX = pop16();
	IC(2);
	goto L_0ba4;
L_09d2:;
	rBX = rDI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xed60))));
	{ (void)alu_sub(rAX, DGW(0xd556), 0, 2, 0x8); }
	IC(5);
	if (cond(5))
		goto L_0a0e;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00a4)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_09f4;
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00a2)); (void)alu_sub(rd16(A), 0x64, 0, 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_09fe;
L_09f4:;
	push16(0x1);
	IC(2);
	CALLF(0x18b8, 0x13dd, 0x09fb);
	rCX = pop16();
	IC(2);
	goto L_0a0b;
L_09fe:;
	push16(0x28);
	push16(0xc8);
	IC(3);
	CALLF(0x4681, 0x0007, 0x0a08);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_0a0b:;
	IC(1);
	goto L_0ba4;
L_0a0e:;
	rBX = rDI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xed60))));
	{ (void)alu_sub(rAX, DGW(0xd554), 0, 2, 0x3f); }
	IC(5);
	if (cond(5))
		goto L_0a27;
	push16(0x1);
	IC(2);
	CALLF(0x18b8, 0x11d5, 0x0a23);
	rCX = pop16();
	IC(2);
	goto L_0ba4;
L_0a27:;
	rBX = rDI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xed60))));
	{ (void)alu_sub(rAX, DGW(0xd564), 0, 2, 0x3f); }
	IC(5);
	if (cond(5))
		goto L_0a65;
	push16(DGW(0xee30));
	push16(DGW(0xee2e));
	IC(3);
	CALLF(0x2b26, 0x06e9, 0x0a42);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(14))
		goto L_0a65;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x4029, 0x033b, 0x0a54);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	CALLF(0x2777, 0x0004, 0x0a5c);
	rAX = 0x2;
	IC(2);
	goto L_0ba8;
L_0a65:;
	rBX = rDI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xed60)))));
	IC(4);
	CALLF(0x32a1, 0x079c, 0x0a72);
	rCX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_0a7a;
	IC(1);
	goto L_0b30;
L_0a7a:;
	rBX = rDI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xed60))));
	rAX = (uint16_t)alu_shift(23, rAX, 4, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x616c, 0, 2, 0x0);
	rDX = DGW(0xd558);
	rDX = (uint16_t)alu_shift(23, rDX, 4, 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x10, 0, 2, 0x3f);
	SET_BPW(-0x6, sDS);
	SET_BPW(-0x8, rAX);
	les_bx_ds(DG_CUR_TANK);
	rDX = ESW(0xc8);
	rAX = ESW(0xc6);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(19);
	CALLF(0x2b26, 0x121f, 0x0abb);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x64, 0, 2, 0x8); }
	IC(3);
	if (cond(5))
		goto L_0ad3;
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	{ (void)alu_sub(rDX, BPW(-0x6), 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_0ad3;
	{ (void)alu_sub(rAX, BPW(-0x8), 0, 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_0b21;
L_0ad3:;
	(void)alu_sub(DGW(DG_CFG_STATUS_BAR), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0af4;
	IC(1);
	goto L_0ae1;
L_0adc:;
	IC(1);
	CALLF(0x29c5, 0x1505, 0x0ae1);
L_0ae1:;
	rDX = DGW(0xe1e0);
	rAX = DGW(0xe1de);
	{ (void)alu_sub(rDX, BPW(-0x6), 0, 2, 0x3f); }
	IC(4);
	if (cond(5)) {
		LOOP(0x0adc);
		goto L_0adc;
	}
	{ (void)alu_sub(rAX, BPW(-0x8), 0, 2, 0x3f); }
	IC(2);
	if (cond(5)) {
		LOOP(0x0adc);
		goto L_0adc;
	}
	IC(1);
	goto L_0b01;
L_0af4:;
	rDX = BPW(-0x6);
	rAX = BPW(-0x8);
	SET_DGW(0xe1e0, rDX);
	SET_DGW(0xe1de, rAX);
	IC(4);
L_0b01:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(DGW(0xe1e0));
	push16(DGW(0xe1de));
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(7);
	CALLF(0x32a1, 0x0455, 0x0b1c);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	IC(2);
	goto L_0b2e;
L_0b21:;
	push16(0x28);
	push16(0xc8);
	IC(3);
	CALLF(0x4681, 0x0007, 0x0b2b);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_0b2e:;
	IC(1);
	goto L_0ba4;
L_0b30:;
	rBX = rDI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xed60)))));
	IC(4);
	CALLF(0x1f60, 0x0ec1, 0x0b3d);
	rCX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_0b7f;
	(void)alu_sub(DGW(DG_CFG_STATUS_BAR), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_0b65;
	IC(1);
	goto L_0b50;
L_0b4b:;
	IC(1);
	CALLF(0x29c5, 0x15a0, 0x0b50);
L_0b50:;
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(0x9a);
	rBX = rDI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	{ (void)alu_sub(rAX, rd16(LIN(sDS, (uint16_t)(rBX + 0xed60))), 0, 2, 0x3f); }
	IC(6);
	if (cond(5)) {
		LOOP(0x0b4b);
		goto L_0b4b;
	}
	IC(1);
	goto L_0b7d;
L_0b65:;
	rBX = rDI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xed60)))));
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(6);
	CALLF(0x2b26, 0x14e9, 0x0b7a);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_0b7d:;
	IC(1);
	goto L_0ba4;
L_0b7f:;
	rBX = rDI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xed60))));
	{ (void)alu_sub(rAX, DGW(0xd566), 0, 2, 0x3f); }
	IC(5);
	if (cond(5))
		goto L_0b97;
	push16(0x1);
	IC(2);
	CALLF(0x18b8, 0x0e45, 0x0b94);
	rCX = pop16();
	IC(2);
	goto L_0ba4;
L_0b97:;
	push16(0x28);
	push16(0xc8);
	IC(3);
	CALLF(0x4681, 0x0007, 0x0ba1);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_0ba4:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_0ba8;
L_0ba8:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* ---- 3d3f (land_dlg): the landscape dialog ("Mountains: %s") ---- */

/* 3d3f:0025: a land_dlg routine (calls crt_2d25, gfx_state_028f, crt_5754, text_0684, 1199:00de, fmt_003b and more; calls through a pointer) */
int rw_land_dlg_0025(void)
{
	enter(0x26);
	push16(rSI);
	STACK_CHECK(4, 0x0035);
	rAX = 0x3d3f;
	rBX = 0x17;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x0040);
	les_bx(0x6);
	rAX = ESW(0x2);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4e), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x3, 0, 2, 0x0);
	rSI = rAX;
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
	CALLF_PTR(0xef0c, 0x008a);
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
	CALLF_PTR(0xef0c, 0x00c0);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xef22));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x00cc);
	rCX = pop16();
	push16(DGW(DG_CFG_MAXROUNDS));
	push16(DGW(0xe342));
	push16(DGW(0x23aa));
	push16(DGW(0x23a8));
	push16(sDS);
	push16(0xe05e);
	IC(8);
	CALLF(0x0110, 0x5754, 0x00e6);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	push16(sDS);
	push16(0xe05e);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0005));
	push16(rAX);
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	IC(10);
	CALLF(0x4699, 0x0684, 0x0100);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	(void)alu_sub(DGW(0xee7a), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_010d;
	IC(1);
	goto L_01a4;
L_010d:;
	rBX = DGW(0x5154);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6296)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6294)))));
	push16(DGW(0x23a6));
	push16(DGW(0x23a4));
	push16(sDS);
	push16(0x681e);
	push16(sDS);
	push16(0xe05e);
	IC(11);
	CALLF(0x0110, 0x5754, 0x0131);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x0);
	push16(sDS);
	push16(0xe05e);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0011));
	push16(rAX);
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	IC(10);
	CALLF(0x4699, 0x0684, 0x014b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xd4de));
	push16(DGW(0xd4dc));
	les_bx_ds(0xd4dc);
	rBX = (uint16_t)(rd16(LIN(sES, rBX)));
	IC(6);
	{ uint32_t a_ = LIN(sDS, (uint16_t)(rBX + 0x8)); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x0160); }
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x24, rDX);
	SET_BPW(-0x26, rAX);
	rAX = BPW(-0x26);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0x24)), 2, 0x3f);
	IC(6);
	if (cond(4))
		goto L_01a1;
	push16(BPW(-0x24));
	push16(BPW(-0x26));
	push16(sDS);
	push16(0x6825);
	push16(sDS);
	push16(0xe05e);
	IC(7);
	CALLF(0x0110, 0x5754, 0x0184);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	push16(sDS);
	push16(0xe05e);
	rAX = (uint16_t)((uint16_t)(rSI + 0x001d));
	push16(rAX);
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	IC(10);
	CALLF(0x4699, 0x0684, 0x019e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(1);
L_01a1:;
	IC(1);
	goto L_0226;
L_01a4:;
	push16(sSS);
	SET_BPW(-0x16, 0x6);
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(8);
	CALLF(0x1199, 0x00de, 0x01bc);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(4);
	CALLF(0x0bb8, 0x003b, 0x01c8);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(rDX);
	push16(rAX);
	push16(DGW(0x20be));
	push16(DGW(0x20bc));
	push16(sDS);
	push16(0xe15e);
	IC(8);
	CALLF(0x0110, 0x5754, 0x01de);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x01ed);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(sDS);
	push16(0xe15e);
	push16(DGW(0x235e));
	push16(DGW(0x235c));
	push16(sDS);
	push16(0x6833);
	push16(sDS);
	push16(0xe05e);
	IC(10);
	CALLF(0x0110, 0x5754, 0x0209);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x0);
	push16(sDS);
	push16(0xe05e);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0011));
	push16(rAX);
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	IC(10);
	CALLF(0x4699, 0x0684, 0x0223);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(1);
L_0226:;
	rAX = BPW(-0x22);
	wrs16(LIN(sSS, 0x0014), rAX);
	rSI = pop16();
	leave();
	IC(5);
	return retf();
}

/* 3d3f:0230: a land_dlg routine (calls dlg_00e2, dlg_019c, dlg_2577, dlg_2c62, dlg_045d, dlg_024c) */
int rw_land_dlg_0230(void)
{
	enter(0xe);
	push16(rSI);
	push16(rDI);
	rDI = BPW(0x6);
	STACK_CHECK(6, 0x0244);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0266;
	push16(DGW(0xd4de));
	push16(DGW(0xd4dc));
	les_bx_ds(0xd4dc);
	rBX = (uint16_t)(rd16(LIN(sES, rBX)));
	IC(5);
	{ uint32_t a_ = LIN(sDS, (uint16_t)(rBX + 0x8)); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x025a); }
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rDX), 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_0266;
	rSI = 0x48;
	IC(2);
	goto L_0269;
L_0266:;
	rSI = 0x37;
	IC(1);
L_0269:;
	SET_DGW(0xee7a, rDI);
	(void)alu_sub(DGW(0x681c), 0xffff, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_02b2;
	push16(rSI);
	push16(0x96);
	push16(0);
	push16(0);
	IC(5);
	CALLF(0x4029, 0x00e2, 0x0281);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_BPW(-0x8, rDX);
	SET_BPW(-0xa, rAX);
	push16(DGW(0xef3a));
	push16(DGW(0xef3e));
	push16(0);
	push16(0);
	push16(BPW(-0x8));
	push16(BPW(-0xa));
	IC(14);
	CALLF(0x4029, 0x019c, 0x02ad);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	IC(2);
	goto L_02d5;
L_02b2:;
	rAX = DGW(0xee7c);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0x681c);
	rAX = (uint16_t)alu_add(rAX, 0x96, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xee7c));
	push16(DGW(0x681c));
	IC(9);
	CALLF(0x4029, 0x00e2, 0x02cc);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	IC(3);
L_02d5:;
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x2326));
	push16(DGW(0x2324));
	push16(0x5);
	push16(0);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(9);
	CALLF(0x4029, 0x2577, 0x02f2);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	SET_BPW(-0x6, rAX);
	push16(BPW(-0x6));
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(6);
	CALLF(0x4029, 0x2c62, 0x0306);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_BPW(-0xc, rDX);
	SET_BPW(-0xe, rAX);
	les_bx(-0xe);
	SET_ESW(0x16, 0x3d3f);
	SET_ESW(0x14, 0x25);
	push16(0x1);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(12);
	CALLF(0x4029, 0x045d, 0x0331);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	les_bx(-0x4);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	SET_DGW(0x681c, rAX);
	les_bx(-0x4);
	rAX = ESW(0x2);
	SET_DGW(0xee7c, rAX);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(10);
	CALLF(0x4029, 0x024c, 0x0352);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_0357;
L_0357:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 3d3f:035b: a land_dlg routine (calls text_0c6d) */
int rw_land_dlg_035b(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0369);
	push16(DGW(0x231e));
	push16(DGW(0x231c));
	les_bx(0x6);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_add(rAX, 0x46, 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, 0x1e, 0, 2, 0x3f);
	push16(rAX);
	IC(11);
	CALLF(0x4699, 0x0c6d, 0x038b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 3d3f:0390: a land_dlg routine (calls dlg_00e2, dlg_019c, dlg_045d, dlg_024c) */
int rw_land_dlg_0390(void)
{
	enter(0xc);
	STACK_CHECK(3, 0x039f);
	push16(0x9b);
	push16(0xc8);
	push16(0);
	push16(0);
	IC(5);
	CALLF(0x4029, 0x00e2, 0x03ae);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_BPW(-0x6, rDX);
	SET_BPW(-0x8, rAX);
	push16(DGW(0xef3a));
	push16(DGW(0xef3e));
	push16(0);
	push16(0);
	push16(BPW(-0x6));
	push16(BPW(-0x8));
	IC(14);
	CALLF(0x4029, 0x019c, 0x03da);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_BPW(-0xa, rDX);
	SET_BPW(-0xc, rAX);
	les_bx(-0xc);
	SET_ESW(0x16, 0x3d3f);
	SET_ESW(0x14, 0x35b);
	push16(0x1);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(12);
	CALLF(0x4029, 0x045d, 0x0405);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(4);
	CALLF(0x4029, 0x024c, 0x0413);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	leave();
	IC(3);
	return retf();
}

/* ---- 4029 (dialogs): the dialog and menu system ("Bad arg to MenuSlider") ---- */

/* 4029:26c2: a dialogs routine (calls crt_1c5a, text_0b87, gfx_4025_000e, dlg_2535) */
int rw_dlg_26c2(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rDI = BPW(0xa);
	push16(0x5a);
	IC(7);
	CALLF(0x0110, 0x1c5a, 0x26d1);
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
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	wr16(LIN(sES, rBX), 0x0);
	push16(BPW(0x10));
	push16(BPW(0xe));
	IC(19);
	CALL_OWN(0x2535, 0x270b);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx(0x6);
	rDX = ESW(0x8);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0xc, rAX);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rDX = BPW(0x14);
	rAX = BPW(0x12);
	SET_ESW(0x6, rDX);
	SET_ESW(0x4, rAX);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = BPW(0x16);
	SET_ESW(0xe, rAX);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x48, rDI);
	push16(BPW(0x10));
	push16(BPW(0xe));
	IC(36);
	CALLF(0x4699, 0x0b87, 0x2782);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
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
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4c);
	les_bx(0x6);
	rDX = ESW(0x8);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x50, rAX);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = BPW(0xc);
	SET_ESW(0x4a, rAX);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = BPW(0xc);
	rAX = (uint16_t)alu_add(rAX, 0xb, 0, 2, 0x3f);
	SET_ESW(0x4e, rAX);
	push16(BPW(0x10));
	push16(BPW(0xe));
	IC(43);
	CALLF(0x4025, 0x000e, 0x280e);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx(0x6);
	rBX = ESW(0x8);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rSI = (uint16_t)alu_add(rSI, rBX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rSI + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x14, rDX);
	SET_ESW(0x12, rAX);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x1);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rDX = BPW(0x1a);
	rAX = BPW(0x18);
	SET_ESW(0x54, rDX);
	SET_ESW(0x52, rAX);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0008)); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	IC(25);
	goto L_285e;
L_285e:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}
