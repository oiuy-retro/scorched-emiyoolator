/*
 * Rewritten functions of helpers: the arithmetic for menus and scores (0c07), list helpers (1199),
 * runtime helpers with malloc and free (4f83) and the settings file writer (157a): every function of these parts that the recordings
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
#include "tank.h"
#include "dg_names.h"
#include "hal.h"
#include "x87.h"

/* 0c07:0000: an arithmetic helper for menus and scores (calls crt_1c5a, crt_1e97) */
int rw_bigint_0000(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x000e);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x8)), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0028;
	push16(0x4);
	IC(2);
	CALLF(0x0110, 0x1c5a, 0x001d);
	rCX = pop16();
	SET_BPW(0x8, rDX);
	SET_BPW(0x6, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rDX), 2, 0x3f);
	IC(5);
	if (cond(4))
		goto L_0075;
L_0028:;
	push16(0x8);
	IC(2);
	CALLF(0x0110, 0x1c5a, 0x002f);
	rCX = pop16();
	les_bx(0x6);
	SET_ESW(0x2, rDX);
	wr16(LIN(sES, rBX), rAX);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x4, 0x1);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x6, 0x1);
	push16(0x2);
	IC(12);
	CALLF(0x0110, 0x1e97, 0x0059);
	rCX = pop16();
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x2, rDX);
	wr16(LIN(sES, rBX), rAX);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	wr16(LIN(sES, rBX), 0x0);
	IC(9);
L_0075:;
	{ uint32_t A = LIN(sSS, 0x0010); uint32_t r = alu_add(rds16(A), 0x1, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = LIN(sSS, 0x0012); uint32_t r = alu_add(rds16(A), 0x0, cpu.cf, 2, 0x3f); wrs16(A, (uint16_t)(r)); }
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	rBP = pop16();
	IC(6);
	return retf();
}

/* 0c07:0089: an arithmetic helper for menus and scores (calls crt_1c5a) */
int rw_bigint_0089(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0097);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x8)), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_00b1;
	push16(0x4);
	IC(2);
	CALLF(0x0110, 0x1c5a, 0x00a6);
	rCX = pop16();
	SET_BPW(0x8, rDX);
	SET_BPW(0x6, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rDX), 2, 0x8);
	IC(5);
	if (cond(4))
		goto L_00cf;
L_00b1:;
	les_bx(0xa);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0006)); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	les_bx(0xa);
	rDX = ESW(0x2);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	les_bx(0x6);
	SET_ESW(0x2, rDX);
	wr16(LIN(sES, rBX), rAX);
	IC(9);
L_00cf:;
	{ uint32_t A = LIN(sSS, 0x0010); uint32_t r = alu_add(rds16(A), 0x1, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = LIN(sSS, 0x0012); uint32_t r = alu_add(rds16(A), 0x0, cpu.cf, 2, 0x3f); wrs16(A, (uint16_t)(r)); }
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	rBP = pop16();
	IC(6);
	return retf();
}

/* 0c07:00e3: an arithmetic helper for menus and scores (calls crt_1639) */
int rw_bigint_00e3(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	rSI = BPW(0xa);
	STACK_CHECK(6, 0x00f5);
	{ uint32_t A = LIN(sSS, 0x0010); uint32_t r = alu_sub(rds16(A), 0x1, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = LIN(sSS, 0x0012); uint32_t r = alu_sub(rds16(A), 0x0, cpu.cf, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x8)), 2, 0x3f);
	IC(5);
	if (cond(4))
		goto L_0150;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0006)); uint32_t r = alu_dec(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	IC(4);
	if (cond(5))
		goto L_013c;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	IC(5);
	CALLF(0x0110, 0x1639, 0x0127);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	les_bx(0x6);
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	IC(5);
	CALLF(0x0110, 0x1639, 0x0139);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_013c:;
	{ (void)alu_logic((uint32_t)(rSI) & (uint32_t)(0x1), 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_0150;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x0110, 0x1639, 0x014d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_0150:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 0c07:0153: an arithmetic helper for menus and scores (calls crt_1639) */
int rw_bigint_0153(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0161);
	les_bx(0xa);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0006)); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0006)); uint32_t r = alu_dec(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	IC(7);
	if (cond(5))
		goto L_019e;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	IC(5);
	CALLF(0x0110, 0x1639, 0x0189);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	les_bx(0x6);
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	IC(5);
	CALLF(0x0110, 0x1639, 0x019b);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_019e:;
	les_bx(0xa);
	rDX = ESW(0x2);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	les_bx(0x6);
	SET_ESW(0x2, rDX);
	wr16(LIN(sES, rBX), rAX);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	rBP = pop16();
	IC(10);
	return retf();
}

/* 0c07:01bc: an arithmetic helper for menus and scores (calls crt_1c5a, crt_1e97, crt_4d07) */
int rw_bigint_01bc(void)
{
	enter(0x4);
	push16(rSI);
	STACK_CHECK(4, 0x01cc);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x8)), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_01e9;
	push16(0x4);
	IC(2);
	CALLF(0x0110, 0x1c5a, 0x01db);
	rCX = pop16();
	SET_BPW(0x8, rDX);
	SET_BPW(0x6, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rDX), 2, 0x8);
	IC(5);
	if (cond(5))
		goto L_01e9;
	IC(1);
	goto L_02ad;
L_01e9:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	rSI = 0x1;
	IC(3);
	goto L_020b;
L_01f0:;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(0xa);
	wrs16(LIN(sSS, rBX), rAX);
	rDX = BPW(0xc);
	SET_BPW(0xc, 0x0);
	SET_BPW(0xa, rDX);
	rSI = (uint16_t)alu_dec(rSI, 2, 0x0);
	IC(10);
L_020b:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x30);
	IC(2);
	if (cond(13)) {
		LOOP(0x01f0);
		goto L_01f0;
	}
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x3); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x80), 1, 0x8); }
	IC(3);
	if (cond(4))
		goto L_0226;
	(void)alu_sub(BPW(-0x4), 0xffff, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0224;
	{ uint32_t A = SSA(rBP - 0x1); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x80), 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_0224;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x3e);
	IC(1);
L_0224:;
	IC(1);
	goto L_0233;
L_0226:;
	(void)alu_sub(BPW(-0x4), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0233;
	{ uint32_t A = SSA(rBP - 0x1); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x80), 1, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_0233;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x3e);
	IC(1);
L_0233:;
	push16(0x8);
	IC(2);
	CALLF(0x0110, 0x1c5a, 0x023a);
	rCX = pop16();
	les_bx(0x6);
	SET_ESW(0x2, rDX);
	wr16(LIN(sES, rBX), rAX);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x6, 0x1);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = 0x2;
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x0);
	SET_ESW(0x4, rAX);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	push16(rAX);
	IC(18);
	CALLF(0x0110, 0x1e97, 0x0272);
	rCX = pop16();
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x2, rDX);
	wr16(LIN(sES, rBX), rAX);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	push16(rAX);
	push16(sSS);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rDX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	rAX = (uint16_t)alu_add(rAX, rDX, 0, 2, 0x3f);
	push16(rAX);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	IC(21);
	CALLF(0x0110, 0x4d07, 0x02aa);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	IC(1);
L_02ad:;
	{ uint32_t A = LIN(sSS, 0x0010); uint32_t r = alu_add(rds16(A), 0x1, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = LIN(sSS, 0x0012); uint32_t r = alu_add(rds16(A), 0x0, cpu.cf, 2, 0x3f); wrs16(A, (uint16_t)(r)); }
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	IC(5);
	goto L_02c1;
L_02c1:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* 0c07:02c4: an arithmetic helper for menus and scores (calls crt_1c5a, crt_1e97, crt_1639, crt_4d07) */
int rw_bigint_02c4(void)
{
	enter(0x4);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x02d5);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	rSI = 0x1;
	IC(3);
	goto L_02f7;
L_02dc:;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(0xa);
	wrs16(LIN(sSS, rBX), rAX);
	rDX = BPW(0xc);
	SET_BPW(0xc, 0x0);
	SET_BPW(0xa, rDX);
	rSI = (uint16_t)alu_dec(rSI, 2, 0x0);
	IC(10);
L_02f7:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x30);
	IC(2);
	if (cond(13)) {
		LOOP(0x02dc);
		goto L_02dc;
	}
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x3); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x80), 1, 0x8); }
	IC(3);
	if (cond(4))
		goto L_0312;
	(void)alu_sub(BPW(-0x4), 0xffff, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_0310;
	{ uint32_t A = SSA(rBP - 0x1); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x80), 1, 0x8); }
	IC(2);
	if (cond(4))
		goto L_0310;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0310:;
	IC(1);
	goto L_031f;
L_0312:;
	(void)alu_sub(BPW(-0x4), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_031f;
	{ uint32_t A = SSA(rBP - 0x1); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x80), 1, 0x8); }
	IC(2);
	if (cond(5))
		goto L_031f;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_031f:;
	rAX = 0x2;
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x0);
	rDI = rAX;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0006)); (void)alu_sub(rd16(A), 0x1, 0, 2, 0x39); }
	IC(7);
	if (cond(14))
		goto L_0387;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0006)); uint32_t r = alu_dec(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	push16(0x8);
	IC(5);
	CALLF(0x0110, 0x1c5a, 0x0344);
	rCX = pop16();
	les_bx(0x6);
	SET_ESW(0x2, rDX);
	wr16(LIN(sES, rBX), rAX);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x6, 0x1);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x4, rDI);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	push16(rAX);
	IC(16);
	CALLF(0x0110, 0x1e97, 0x0377);
	rCX = pop16();
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x2, rDX);
	wr16(LIN(sES, rBX), rAX);
	IC(6);
	goto L_03ca;
L_0387:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0004)); (void)alu_sub(rd16(A), rDI, 0, 2, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_03ca;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	IC(5);
	CALLF(0x0110, 0x1639, 0x03a5);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x4, rDI);
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	push16(rAX);
	IC(8);
	CALLF(0x0110, 0x1e97, 0x03bc);
	rCX = pop16();
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x2, rDX);
	wr16(LIN(sES, rBX), rAX);
	IC(5);
L_03ca:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	push16(rAX);
	push16(sSS);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rDX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	rAX = (uint16_t)alu_add(rAX, rDX, 0, 2, 0x3f);
	push16(rAX);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	IC(16);
	CALLF(0x0110, 0x4d07, 0x03f4);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	IC(4);
	goto L_03ff;
L_03ff:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 0c07:0652: an arithmetic helper for menus and scores (calls crt_2d25, crt_1e97, crt_4d07, bigint_0705, bigint_0089, bigint_00e3) */
int rw_bigint_0652(void)
{
	enter(0x26);
	push16(rSI);
	STACK_CHECK(4, 0x0662);
	rAX = 0xc07;
	rBX = 0x634;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x066d);
	les_bx(0xa);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rSI = ESW(0x4);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	push16(rAX);
	IC(7);
	CALLF(0x0110, 0x1e97, 0x0681);
	rCX = pop16();
	SET_BPW(-0x24, rDX);
	SET_BPW(-0x26, rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	push16(rAX);
	les_bx(0xa);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	push16(BPW(-0x24));
	push16(BPW(-0x26));
	IC(13);
	CALLF(0x0110, 0x4d07, 0x06a5);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	SET_BPW(-0x16, 0x6);
	push16(rSI);
	push16(BPW(-0x24));
	push16(BPW(-0x26));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(11);
	CALL_OWN(0x0705, 0x06be);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	SET_BPW(-0x16, 0xe);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(9);
	CALL_OWN(0x0089, 0x06d5);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBX = rAX;
	sES = rDX;
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_BPW(-0x16, 0x16);
	push16(rDX);
	push16(rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(14);
	CALL_OWN(0x00e3, 0x06f4);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rAX = BPW(-0x22);
	wrs16(LIN(sSS, 0x0014), rAX);
	rAX = pop16();
	rDX = pop16();
	IC(6);
	goto L_0702;
L_0702:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* 0c07:0705: an arithmetic helper for menus and scores (calls crt_1c5a, crt_1e97, crt_4d07, crt_1639) */
int rw_bigint_0705(void)
{
	enter(0x4);
	push16(rSI);
	push16(rDI);
	rDI = BPW(0xe);
	STACK_CHECK(6, 0x0719);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x8)), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0736;
	push16(0x4);
	IC(2);
	CALLF(0x0110, 0x1c5a, 0x0728);
	rCX = pop16();
	SET_BPW(0x8, rDX);
	SET_BPW(0x6, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rDX), 2, 0x3f);
	IC(5);
	if (cond(5))
		goto L_0736;
	IC(1);
	goto L_0893;
L_0736:;
	push16(0x8);
	IC(2);
	CALLF(0x0110, 0x1c5a, 0x073d);
	rCX = pop16();
	les_bx(0x6);
	SET_ESW(0x2, rDX);
	wr16(LIN(sES, rBX), rAX);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	SET_BPW(-0x2, 0x1);
	les_bx(0xa);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0001)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x80), 1, 0x8); }
	IC(9);
	if (cond(4))
		goto L_07b0;
	rAX = (uint16_t)((uint16_t)(rDI + 0xffff));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0xa);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	SET_BPW(-0x4, rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0xffff));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0xa);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	wr16(LIN(sES, rBX), 0x8000);
	IC(12);
	goto L_077e;
L_077a:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(2);
L_077e:;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0xa);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0xffff, 0, 2, 0x8); }
	IC(6);
	if (cond(5))
		goto L_079e;
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0xa);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0001)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x80), 1, 0x8); }
	IC(6);
	if (cond(5)) {
		LOOP(0x077a);
		goto L_077a;
	}
L_079e:;
	rAX = (uint16_t)((uint16_t)(rDI + 0xffff));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0xa);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(-0x4);
	wr16(LIN(sES, rBX), rAX);
	IC(7);
	goto L_0803;
L_07b0:;
	rAX = (uint16_t)((uint16_t)(rDI + 0xffff));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0xa);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rDX = (uint16_t)(rd16(LIN(sES, rBX)));
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(rDX), 2, 0x8);
	IC(7);
	if (cond(5))
		goto L_07d0;
	rAX = (uint16_t)((uint16_t)(rDI + 0xffff));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0xa);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	wr16(LIN(sES, rBX), 0x1);
	IC(5);
L_07d0:;
	IC(1);
	goto L_07d6;
L_07d2:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(2);
L_07d6:;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0xa);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(6);
	if (cond(5))
		goto L_07f6;
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0xa);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0001)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x80), 1, 0x8); }
	IC(6);
	if (cond(4)) {
		LOOP(0x07d2);
		goto L_07d2;
	}
L_07f6:;
	rAX = (uint16_t)((uint16_t)(rDI + 0xffff));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0xa);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	wr16(LIN(sES, rBX), rDX);
	IC(5);
L_0803:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rDI;
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x0);
	SET_ESW(0x4, rAX);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x6, 0x1);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x8);
	IC(10);
	if (cond(5))
		goto L_0836;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rDX = BPW(0xc);
	rAX = BPW(0xa);
	SET_ESW(0x2, rDX);
	wr16(LIN(sES, rBX), rAX);
	IC(7);
	goto L_0893;
L_0836:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	push16(rAX);
	IC(6);
	CALLF(0x0110, 0x1e97, 0x0848);
	rCX = pop16();
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x2, rDX);
	wr16(LIN(sES, rBX), rAX);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rDX = BPW(0xa);
	rDX = (uint16_t)alu_add(rDX, rAX, 0, 2, 0x3f);
	push16(BPW(0xc));
	push16(rDX);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	IC(21);
	CALLF(0x0110, 0x4d07, 0x0882);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(BPW(0xc));
	push16(BPW(0xa));
	IC(4);
	CALLF(0x0110, 0x1639, 0x0890);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_0893:;
	{ uint32_t A = LIN(sSS, 0x0010); uint32_t r = alu_add(rds16(A), 0x1, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = LIN(sSS, 0x0012); uint32_t r = alu_add(rds16(A), 0x0, cpu.cf, 2, 0x3f); wrs16(A, (uint16_t)(r)); }
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	IC(5);
	goto L_08a7;
L_08a7:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 0c07:08f4: an arithmetic helper for menus and scores (calls crt_2d25, crt_1e97, bigint_0705, bigint_0089, bigint_00e3) */
int rw_bigint_08f4(void)
{
	enter(0x38);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0905);
	rAX = 0xc07;
	rBX = 0x8d6;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x0910);
	les_bx(0xa);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4);
	SET_BPW(-0x24, rAX);
	les_bx(0xa);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0001)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x80), 1, 0x8); }
	IC(9);
	if (cond(4))
		goto L_0932;
	rAX = 0x1;
	IC(2);
	goto L_0934;
L_0932:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_0934:;
	rAX = (uint16_t)alu_add(rAX, BPW(-0x24), 0, 2, 0x0);
	SET_BPW(-0x26, rAX);
	rAX = BPW(-0x26);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	push16(rAX);
	IC(6);
	CALLF(0x0110, 0x1e97, 0x0945);
	rCX = pop16();
	SET_BPW(-0x28, rDX);
	SET_BPW(-0x2a, rAX);
	les_bx(0xa);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rDX = ESW(0x2);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	SET_BPW(-0x2c, rDX);
	SET_BPW(-0x2e, rAX);
	SET_BPW(-0x30, 0x0);
	SET_BPW(-0x32, 0x1);
	rAX = BPW(-0x24);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rSI = rAX;
	rAX = BPW(-0x26);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rDI = rAX;
	IC(18);
	goto L_09c0;
L_0977:;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x2e);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	{ uint32_t r = ~(uint32_t)(rAX); rAX = (uint16_t)(r); }
	SET_BPW(-0x34, rAX);
	rAX = BPW(-0x34);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x32), 0, 2, 0x1);
	rDX = (uint16_t)alu_add(rDX, BPW(-0x30), cpu.cf, 2, 0x0);
	SET_BPW(-0x36, rDX);
	SET_BPW(-0x38, rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x2a);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(-0x38);
	wr16(LIN(sES, rBX), rAX);
	rDX = BPW(-0x36);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(0x0), 2, 0x8);
	IC(22);
	if (cond(4))
		goto L_09b5;
	rAX = 0x1;
	IC(2);
	goto L_09b7;
L_09b5:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_09b7:;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	SET_BPW(-0x30, rDX);
	SET_BPW(-0x32, rAX);
	rSI = (uint16_t)alu_dec(rSI, 2, 0x0);
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	IC(5);
L_09c0:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x30);
	IC(2);
	if (cond(13)) {
		LOOP(0x0977);
		goto L_0977;
	}
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_09dd;
	rAX = BPW(-0x32);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0x30)), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_09d5;
	rAX = 0xffff;
	IC(2);
	goto L_09d7;
L_09d5:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_09d7:;
	les_bx(-0x2a);
	wr16(LIN(sES, rBX), rAX);
	IC(2);
L_09dd:;
	SET_BPW(-0x16, 0x6);
	push16(BPW(-0x26));
	push16(BPW(-0x28));
	push16(BPW(-0x2a));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(9);
	CALL_OWN(0x0705, 0x09f4);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	SET_BPW(-0x16, 0xe);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(9);
	CALL_OWN(0x0089, 0x0a0b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBX = rAX;
	sES = rDX;
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_BPW(-0x16, 0x16);
	push16(rDX);
	push16(rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(14);
	CALL_OWN(0x00e3, 0x0a2a);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rAX = BPW(-0x22);
	wrs16(LIN(sSS, 0x0014), rAX);
	rAX = pop16();
	rDX = pop16();
	IC(6);
	goto L_0a38;
L_0a38:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 0c07:0b3a: an arithmetic helper for menus and scores (calls crt_2d25, crt_1e97, bigint_08f4, bigint_0b3a, bigint_00e3, bigint_1008 and more) */
int rw_bigint_0b3a(void)
{
	enter(0x54);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0b4b);
	rAX = 0xc07;
	rBX = 0xaec;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x0b56);
	les_bx(0xa);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0001)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x80), 1, 0x8); }
	IC(5);
	if (cond(4))
		goto L_0b6a;
	rAL = (uint8_t)(0x1);
	IC(2);
	goto L_0b6c;
L_0b6a:;
	rAL = (uint8_t)(0x0);
	IC(1);
L_0b6c:;
	{ uint32_t r = alu_logic((uint32_t)(rAL) | (uint32_t)(rAL), 1, 0x8); rAL = (uint8_t)(r); }
	IC(2);
	if (cond(5))
		goto L_0b73;
	IC(1);
	goto L_0c69;
L_0b73:;
	les_bx(0xe);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0001)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x80), 1, 0x8); }
	IC(5);
	if (cond(4))
		goto L_0b87;
	rAL = (uint8_t)(0x1);
	IC(2);
	goto L_0b89;
L_0b87:;
	rAL = (uint8_t)(0x0);
	IC(1);
L_0b89:;
	{ uint32_t r = alu_logic((uint32_t)(rAL) | (uint32_t)(rAL), 1, 0x3f); rAL = (uint8_t)(r); }
	IC(2);
	if (cond(5))
		goto L_0b90;
	IC(1);
	goto L_0c24;
L_0b90:;
	SET_BPW(-0x2a, 0x6);
	push16(sSS);
	push16(sSS);
	push16(BPW(0x10));
	push16(BPW(0xe));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(10);
	CALL_OWN(0x08f4, 0x0ba6);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	push16(sSS);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(11);
	CALL_OWN(0x08f4, 0x0bbd);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	IC(8);
	CALL_OWN(0x0b3a, 0x0bcd);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(7);
	CALL_OWN(0x08f4, 0x0bde);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_BPW(-0x2a, 0xe);
	push16(rDX);
	push16(rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	IC(12);
	CALL_OWN(0x00e3, 0x0bf9);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(7);
	CALL_OWN(0x00e3, 0x0c07);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	IC(4);
L_0c10:;
	push16(rAX);
	IC(3);
	CALL_OWN(0x00e3, 0x0c15);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rAX = BPW(-0x36);
	wrs16(LIN(sSS, 0x0014), rAX);
	rAX = pop16();
	rDX = pop16();
	IC(6);
	goto L_0fbc;
L_0c24:;
	SET_BPW(-0x2a, 0x16);
	push16(sSS);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffec));
	push16(rAX);
	IC(9);
	CALL_OWN(0x08f4, 0x0c39);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffec));
	push16(rAX);
	push16(BPW(0x10));
	push16(BPW(0xe));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(10);
	CALL_OWN(0x1008, 0x0c51);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_BPW(-0x2a, 0x1e);
	push16(rDX);
	push16(rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffec));
	IC(10);
	LOOP(0x0c10);
	goto L_0c10;
L_0c69:;
	les_bx(0xe);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0001)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x80), 1, 0x8); }
	IC(5);
	if (cond(4))
		goto L_0c7d;
	rAL = (uint8_t)(0x1);
	IC(2);
	goto L_0c7f;
L_0c7d:;
	rAL = (uint8_t)(0x0);
	IC(1);
L_0c7f:;
	{ uint32_t r = alu_logic((uint32_t)(rAL) | (uint32_t)(rAL), 1, 0x3f); rAL = (uint8_t)(r); }
	IC(2);
	if (cond(4))
		goto L_0cc9;
	SET_BPW(-0x2a, 0x26);
	push16(sSS);
	push16(BPW(0x10));
	push16(BPW(0xe));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe8));
	push16(rAX);
	IC(9);
	CALL_OWN(0x08f4, 0x0c98);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe8));
	push16(rAX);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(10);
	CALL_OWN(0x1008, 0x0cb0);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_BPW(-0x2a, 0x2e);
	push16(rDX);
	push16(rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe8));
	IC(10);
	LOOP(0x0c10);
	goto L_0c10;
L_0cc9:;
	les_bx(0xa);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4);
	SET_BPW(-0x38, rAX);
	les_bx(0xe);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4);
	SET_BPW(-0x3a, rAX);
	rAX = BPW(-0x38);
	{ (void)alu_sub(rAX, BPW(-0x3a), 0, 2, 0x38); }
	IC(11);
	if (cond(14))
		goto L_0cf2;
	rDX = sSS;
	rAX = (uint16_t)((uint16_t)(rBP + 0xffc8));
	IC(3);
	goto L_0cf7;
L_0cf2:;
	rDX = sSS;
	rAX = (uint16_t)((uint16_t)(rBP + 0xffc6));
	IC(2);
L_0cf7:;
	rBX = rAX;
	sES = rDX;
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	SET_BPW(-0x3c, rAX);
	rAX = BPW(-0x3c);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	push16(rAX);
	IC(9);
	CALLF(0x0110, 0x1e97, 0x0d0d);
	rCX = pop16();
	SET_BPW(-0x3e, rDX);
	SET_BPW(-0x40, rAX);
	les_bx(0xa);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rDX = ESW(0x2);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	SET_BPW(-0x42, rDX);
	SET_BPW(-0x44, rAX);
	les_bx(0xe);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rDX = ESW(0x2);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	SET_BPW(-0x46, rDX);
	SET_BPW(-0x48, rAX);
	SET_BPW(-0x4a, 0x0);
	SET_BPW(-0x4c, 0x0);
	rAX = BPW(-0x38);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	SET_BPW(-0x4e, rAX);
	rAX = BPW(-0x3a);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	SET_BPW(-0x50, rAX);
	rAX = BPW(-0x3c);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rDI = rAX;
	IC(27);
	goto L_0db1;
L_0d5a:;
	rAX = BPW(-0x4e);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x44);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rBX = BPW(-0x50);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x48); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rSI = (uint16_t)alu_add(rSI, rBX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rSI)), 0, 2, 0x1);
	rDX = (uint16_t)alu_add(rDX, 0x0, cpu.cf, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x4c), 0, 2, 0x1);
	rDX = (uint16_t)alu_add(rDX, BPW(-0x4a), cpu.cf, 2, 0x0);
	SET_BPW(-0x52, rDX);
	SET_BPW(-0x54, rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x40);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(-0x54);
	wr16(LIN(sES, rBX), rAX);
	rDX = BPW(-0x52);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(0x0), 2, 0x8);
	IC(25);
	if (cond(4))
		goto L_0da1;
	rAX = 0x1;
	IC(2);
	goto L_0da3;
L_0da1:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_0da3:;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	SET_BPW(-0x4a, rDX);
	SET_BPW(-0x4c, rAX);
	{ uint32_t A = SSA(rBP - 0x4e); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x50); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	IC(6);
L_0db1:;
	(void)alu_sub(BPW(-0x4e), 0x0, 0, 2, 0x30);
	IC(2);
	if (cond(12))
		goto L_0dbd;
	(void)alu_sub(BPW(-0x50), 0x0, 0, 2, 0x30);
	IC(2);
	if (cond(13)) {
		LOOP(0x0d5a);
		goto L_0d5a;
	}
L_0dbd:;
	(void)alu_sub(BPW(-0x4e), 0x0, 0, 2, 0x30);
	IC(2);
	if (cond(13))
		goto L_0dc6;
	IC(1);
	goto L_0e7b;
L_0dc6:;
	IC(1);
	goto L_0e12;
L_0dc8:;
	rAX = BPW(-0x4e);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x44);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	SET_BPW(-0x52, 0x0);
	SET_BPW(-0x54, rAX);
	rDX = BPW(-0x4a);
	rAX = BPW(-0x4c);
	{ uint32_t A = SSA(rBP - 0x54); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x52); uint32_t r = alu_add(rds16(A), rDX, cpu.cf, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x40);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(-0x54);
	wr16(LIN(sES, rBX), rAX);
	rDX = BPW(-0x52);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(0x0), 2, 0x8);
	IC(20);
	if (cond(4))
		goto L_0e05;
	rAX = 0x1;
	IC(2);
	goto L_0e07;
L_0e05:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_0e07:;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	SET_BPW(-0x4a, rDX);
	SET_BPW(-0x4c, rAX);
	{ uint32_t A = SSA(rBP - 0x4e); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	IC(5);
L_0e12:;
	rAX = BPW(-0x4c);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0x4a)), 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_0e20;
	(void)alu_sub(BPW(-0x4e), 0x0, 0, 2, 0x30);
	IC(2);
	if (cond(13)) {
		LOOP(0x0dc8);
		goto L_0dc8;
	}
L_0e20:;
	IC(1);
	goto L_0e3f;
L_0e22:;
	rAX = BPW(-0x4e);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x44);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rDX = rDI;
	rDX = (uint16_t)alu_add(rDX, rDX, 0, 2, 0x0);
	les_bx(-0x40);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	wr16(LIN(sES, rBX), rAX);
	{ uint32_t A = SSA(rBP - 0x4e); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	IC(12);
L_0e3f:;
	(void)alu_sub(BPW(-0x4e), 0x0, 0, 2, 0x30);
	IC(2);
	if (cond(13)) {
		LOOP(0x0e22);
		goto L_0e22;
	}
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x3f);
	IC(2);
	if (cond(12))
		goto L_0e78;
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x40);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0001)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x80), 1, 0x8); }
	IC(6);
	if (cond(4))
		goto L_0e5f;
	rAX = 0xffff;
	IC(2);
	goto L_0e61;
L_0e5f:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_0e61:;
	SET_BPW(-0x52, rAX);
	IC(1);
L_0e64:;
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x40);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(-0x52);
	wr16(LIN(sES, rBX), rAX);
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x3f);
	IC(9);
	if (cond(13)) {
		LOOP(0x0e64);
		goto L_0e64;
	}
L_0e78:;
	IC(1);
	goto L_0f71;
L_0e7b:;
	(void)alu_sub(BPW(-0x50), 0x0, 0, 2, 0x30);
	IC(2);
	if (cond(13))
		goto L_0e84;
	IC(1);
	goto L_0f38;
L_0e84:;
	IC(1);
	goto L_0ed0;
L_0e86:;
	rAX = BPW(-0x50);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x48);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	SET_BPW(-0x52, 0x0);
	SET_BPW(-0x54, rAX);
	rDX = BPW(-0x4a);
	rAX = BPW(-0x4c);
	{ uint32_t A = SSA(rBP - 0x54); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x52); uint32_t r = alu_add(rds16(A), rDX, cpu.cf, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x40);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(-0x54);
	wr16(LIN(sES, rBX), rAX);
	rDX = BPW(-0x52);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(0x0), 2, 0x8);
	IC(20);
	if (cond(4))
		goto L_0ec3;
	rAX = 0x1;
	IC(2);
	goto L_0ec5;
L_0ec3:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_0ec5:;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	SET_BPW(-0x4a, rDX);
	SET_BPW(-0x4c, rAX);
	{ uint32_t A = SSA(rBP - 0x50); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	IC(5);
L_0ed0:;
	rAX = BPW(-0x4c);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0x4a)), 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_0ede;
	(void)alu_sub(BPW(-0x50), 0x0, 0, 2, 0x30);
	IC(2);
	if (cond(13)) {
		LOOP(0x0e86);
		goto L_0e86;
	}
L_0ede:;
	IC(1);
	goto L_0efd;
L_0ee0:;
	rAX = BPW(-0x50);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x48);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rDX = rDI;
	rDX = (uint16_t)alu_add(rDX, rDX, 0, 2, 0x0);
	les_bx(-0x40);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	wr16(LIN(sES, rBX), rAX);
	{ uint32_t A = SSA(rBP - 0x50); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	IC(12);
L_0efd:;
	(void)alu_sub(BPW(-0x50), 0x0, 0, 2, 0x30);
	IC(2);
	if (cond(13)) {
		LOOP(0x0ee0);
		goto L_0ee0;
	}
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x3f);
	IC(2);
	if (cond(12))
		goto L_0f36;
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x40);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0001)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x80), 1, 0x8); }
	IC(6);
	if (cond(4))
		goto L_0f1d;
	rAX = 0xffff;
	IC(2);
	goto L_0f1f;
L_0f1d:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_0f1f:;
	SET_BPW(-0x52, rAX);
	IC(1);
L_0f22:;
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x40);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(-0x52);
	wr16(LIN(sES, rBX), rAX);
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x3f);
	IC(9);
	if (cond(13)) {
		LOOP(0x0f22);
		goto L_0f22;
	}
L_0f36:;
	IC(1);
	goto L_0f71;
L_0f38:;
	rAX = BPW(-0x4c);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0x4a)), 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_0f56;
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x40);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0001)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x80), 1, 0x8); }
	IC(6);
	if (cond(4))
		goto L_0f56;
	rAX = 0xffff;
	IC(2);
	goto L_0f58;
L_0f56:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_0f58:;
	SET_BPW(-0x52, rAX);
	IC(2);
	goto L_0f6d;
L_0f5d:;
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x40);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(-0x52);
	wr16(LIN(sES, rBX), rAX);
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	IC(7);
L_0f6d:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x3f);
	IC(2);
	if (cond(13)) {
		LOOP(0x0f5d);
		goto L_0f5d;
	}
L_0f71:;
	SET_BPW(-0x2a, 0x36);
	push16(BPW(-0x3c));
	push16(BPW(-0x3e));
	push16(BPW(-0x40));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(9);
	CALL_OWN(0x0705, 0x0f88);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	SET_BPW(-0x2a, 0x3e);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(9);
	CALL_OWN(0x0089, 0x0f9f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBX = rAX;
	sES = rDX;
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_BPW(-0x2a, 0x46);
	push16(rDX);
	push16(rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	IC(12);
	LOOP(0x0c10);
	goto L_0c10;
L_0fbc:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 0c07:1008: an arithmetic helper for menus and scores (calls crt_2d25, crt_1e97, bigint_0705, bigint_0089, bigint_00e3) */
int rw_bigint_1008(void)
{
	enter(0x40);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x1019);
	rAX = 0xc07;
	rBX = 0xfea;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x1024);
	les_bx(0xa);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4);
	SET_BPW(-0x24, rAX);
	les_bx(0xe);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4);
	SET_BPW(-0x26, rAX);
	rAX = BPW(-0x24);
	{ (void)alu_sub(rAX, BPW(-0x26), 0, 2, 0x38); }
	IC(11);
	if (cond(14))
		goto L_104d;
	rDX = sSS;
	rAX = (uint16_t)((uint16_t)(rBP + 0xffdc));
	IC(3);
	goto L_1052;
L_104d:;
	rDX = sSS;
	rAX = (uint16_t)((uint16_t)(rBP + 0xffda));
	IC(2);
L_1052:;
	rBX = rAX;
	sES = rDX;
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	SET_BPW(-0x28, rAX);
	rAX = BPW(-0x28);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	push16(rAX);
	IC(9);
	CALLF(0x0110, 0x1e97, 0x1068);
	rCX = pop16();
	SET_BPW(-0x2a, rDX);
	SET_BPW(-0x2c, rAX);
	les_bx(0xa);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rDX = ESW(0x2);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	SET_BPW(-0x2e, rDX);
	SET_BPW(-0x30, rAX);
	les_bx(0xe);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rDX = ESW(0x2);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	SET_BPW(-0x32, rDX);
	SET_BPW(-0x34, rAX);
	SET_BPW(-0x36, 0x0);
	SET_BPW(-0x38, 0x1);
	rAX = BPW(-0x24);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	SET_BPW(-0x3a, rAX);
	rAX = BPW(-0x26);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rDI = rAX;
	rAX = BPW(-0x28);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rSI = rAX;
	IC(27);
	goto L_111a;
L_10b4:;
	rAX = BPW(-0x3a);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x30);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	SET_BPW(-0x3c, 0x0);
	SET_BPW(-0x3e, rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x34);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	{ uint32_t r = ~(uint32_t)(rAX); rAX = (uint16_t)(r); }
	SET_BPW(-0x40, rAX);
	rAX = BPW(-0x40);
	{ uint32_t A = SSA(rBP - 0x3e); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x3c); uint32_t r = alu_add(rds16(A), 0x0, cpu.cf, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rDX = BPW(-0x36);
	rAX = BPW(-0x38);
	{ uint32_t A = SSA(rBP - 0x3e); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x3c); uint32_t r = alu_add(rds16(A), rDX, cpu.cf, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x2c);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(-0x3e);
	wr16(LIN(sES, rBX), rAX);
	rDX = BPW(-0x3c);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(0x0), 2, 0x8);
	IC(30);
	if (cond(4))
		goto L_110c;
	rAX = 0x1;
	IC(2);
	goto L_110e;
L_110c:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_110e:;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	SET_BPW(-0x36, rDX);
	SET_BPW(-0x38, rAX);
	{ uint32_t A = SSA(rBP - 0x3a); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	rSI = (uint16_t)alu_dec(rSI, 2, 0x0);
	IC(6);
L_111a:;
	(void)alu_sub(BPW(-0x3a), 0x0, 0, 2, 0x30);
	IC(2);
	if (cond(12))
		goto L_1124;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x30);
	IC(2);
	if (cond(13)) {
		LOOP(0x10b4);
		goto L_10b4;
	}
L_1124:;
	(void)alu_sub(BPW(-0x3a), 0x0, 0, 2, 0x30);
	IC(2);
	if (cond(13))
		goto L_112d;
	IC(1);
	goto L_11ba;
L_112d:;
	IC(1);
	goto L_117e;
L_112f:;
	SET_BPW(-0x3c, 0xffff);
	rAX = BPW(-0x3a);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x30);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x3c), 0, 2, 0x1);
	rDX = (uint16_t)alu_add(rDX, 0x0, cpu.cf, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x38), 0, 2, 0x1);
	rDX = (uint16_t)alu_add(rDX, BPW(-0x36), cpu.cf, 2, 0x0);
	SET_BPW(-0x3e, rDX);
	SET_BPW(-0x40, rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x2c);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(-0x40);
	wr16(LIN(sES, rBX), rAX);
	rDX = BPW(-0x3e);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(0x0), 2, 0x8);
	IC(22);
	if (cond(4))
		goto L_1171;
	rAX = 0x1;
	IC(2);
	goto L_1173;
L_1171:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_1173:;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	SET_BPW(-0x36, rDX);
	SET_BPW(-0x38, rAX);
	{ uint32_t A = SSA(rBP - 0x3a); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rSI = (uint16_t)alu_dec(rSI, 2, 0x0);
	IC(5);
L_117e:;
	(void)alu_sub(BPW(-0x3a), 0x0, 0, 2, 0x30);
	IC(2);
	if (cond(13)) {
		LOOP(0x112f);
		goto L_112f;
	}
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x3f);
	IC(2);
	if (cond(12))
		goto L_11b7;
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x2c);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0001)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x80), 1, 0x8); }
	IC(6);
	if (cond(4))
		goto L_119e;
	rAX = 0xffff;
	IC(2);
	goto L_11a0;
L_119e:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_11a0:;
	SET_BPW(-0x3c, rAX);
	IC(1);
L_11a3:;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x2c);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(-0x3c);
	wr16(LIN(sES, rBX), rAX);
	rSI = (uint16_t)alu_dec(rSI, 2, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x3f);
	IC(9);
	if (cond(13)) {
		LOOP(0x11a3);
		goto L_11a3;
	}
L_11b7:;
	IC(1);
	goto L_12a5;
L_11ba:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x30);
	IC(2);
	if (cond(13))
		goto L_11c1;
	IC(1);
	goto L_1274;
L_11c1:;
	IC(1);
	goto L_1211;
L_11c3:;
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x34);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	{ uint32_t r = ~(uint32_t)(rAX); rAX = (uint16_t)(r); }
	SET_BPW(-0x3c, rAX);
	rDX = BPW(-0x36);
	rAX = BPW(-0x38);
	SET_BPW(-0x3e, rDX);
	SET_BPW(-0x40, rAX);
	rAX = BPW(-0x3c);
	{ uint32_t A = SSA(rBP - 0x40); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x3e); uint32_t r = alu_add(rds16(A), 0x0, cpu.cf, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x2c);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(-0x40);
	wr16(LIN(sES, rBX), rAX);
	rDX = BPW(-0x3e);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(0x0), 2, 0x8);
	IC(23);
	if (cond(4))
		goto L_1206;
	rAX = 0x1;
	IC(2);
	goto L_1208;
L_1206:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_1208:;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	SET_BPW(-0x36, rDX);
	SET_BPW(-0x38, rAX);
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	rSI = (uint16_t)alu_dec(rSI, 2, 0x0);
	IC(5);
L_1211:;
	rAX = BPW(-0x38);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0x36)), 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_121d;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x30);
	IC(2);
	if (cond(13)) {
		LOOP(0x11c3);
		goto L_11c3;
	}
L_121d:;
	IC(1);
	goto L_123b;
L_121f:;
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x34);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	{ uint32_t r = ~(uint32_t)(rAX); rAX = (uint16_t)(r); }
	rDX = rSI;
	rDX = (uint16_t)alu_add(rDX, rDX, 0, 2, 0x0);
	les_bx(-0x2c);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	wr16(LIN(sES, rBX), rAX);
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	rSI = (uint16_t)alu_dec(rSI, 2, 0x0);
	IC(13);
L_123b:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x30);
	IC(2);
	if (cond(13)) {
		LOOP(0x121f);
		goto L_121f;
	}
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x3f);
	IC(2);
	if (cond(12))
		goto L_1272;
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x2c);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0001)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x80), 1, 0x8); }
	IC(6);
	if (cond(4))
		goto L_1259;
	rAX = 0xffff;
	IC(2);
	goto L_125b;
L_1259:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_125b:;
	SET_BPW(-0x3c, rAX);
	IC(1);
L_125e:;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x2c);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(-0x3c);
	wr16(LIN(sES, rBX), rAX);
	rSI = (uint16_t)alu_dec(rSI, 2, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x3f);
	IC(9);
	if (cond(13)) {
		LOOP(0x125e);
		goto L_125e;
	}
L_1272:;
	IC(1);
	goto L_12a5;
L_1274:;
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x2c);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0001)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x80), 1, 0x8); }
	IC(6);
	if (cond(4))
		goto L_128a;
	rAX = 0xffff;
	IC(2);
	goto L_128c;
L_128a:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_128c:;
	SET_BPW(-0x3c, rAX);
	IC(2);
	goto L_12a1;
L_1291:;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x2c);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(-0x3c);
	wr16(LIN(sES, rBX), rAX);
	rSI = (uint16_t)alu_dec(rSI, 2, 0x0);
	IC(7);
L_12a1:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x3f);
	IC(2);
	if (cond(13)) {
		LOOP(0x1291);
		goto L_1291;
	}
L_12a5:;
	SET_BPW(-0x16, 0x6);
	push16(BPW(-0x28));
	push16(BPW(-0x2a));
	push16(BPW(-0x2c));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(9);
	CALL_OWN(0x0705, 0x12bc);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	SET_BPW(-0x16, 0xe);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(9);
	CALL_OWN(0x0089, 0x12d3);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBX = rAX;
	sES = rDX;
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_BPW(-0x16, 0x16);
	push16(rDX);
	push16(rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(14);
	CALL_OWN(0x00e3, 0x12f2);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rAX = BPW(-0x22);
	wrs16(LIN(sSS, 0x0014), rAX);
	rAX = pop16();
	rDX = pop16();
	IC(6);
	goto L_1300;
L_1300:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 0c07:13cc: an arithmetic helper for menus and scores (calls crt_2d25, crt_1e97, crt_4d51, lxmul, bigint_0652, bigint_0089 and more) */
int rw_bigint_13cc(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x62);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x13dd);
	rAX = 0xc07;
	rBX = 0x138e;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x13e8);
	les_bx(0xa);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0001)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x80), 1, 0x8); }
	IC(5);
	if (cond(4))
		goto L_13fd;
	rAX = 0x1;
	IC(2);
	goto L_13ff;
L_13fd:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_13ff:;
	SET_BPW(-0x3c, rAX);
	les_bx(0xe);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0001)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x80), 1, 0x3f); }
	IC(6);
	if (cond(4))
		goto L_1417;
	rAX = 0x1;
	IC(2);
	goto L_1419;
L_1417:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_1419:;
	SET_BPW(-0x3e, rAX);
	SET_BPW(-0x2e, 0x6);
	push16(sSS);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(10);
	CALL_OWN(0x0652, 0x1431);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(8);
	CALL_OWN(0x0089, 0x1441);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	(void)alu_sub(BPW(-0x3c), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_1480;
	push16(sSS);
	SET_BPW(-0x2e, 0xe);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe8));
	push16(rAX);
	IC(9);
	CALL_OWN(0x08f4, 0x145f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe8));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(8);
	CALL_OWN(0x0153, 0x146f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe8));
	push16(rAX);
	IC(7);
	CALL_OWN(0x00e3, 0x147d);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(1);
L_1480:;
	SET_BPW(-0x2e, 0x6);
	push16(sSS);
	push16(BPW(0x10));
	push16(BPW(0xe));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(9);
	CALL_OWN(0x0652, 0x1495);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	IC(8);
	CALL_OWN(0x0089, 0x14a5);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	(void)alu_sub(BPW(-0x3e), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_14e4;
	push16(sSS);
	SET_BPW(-0x2e, 0x16);
	push16(BPW(0x10));
	push16(BPW(0xe));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe4));
	push16(rAX);
	IC(9);
	CALL_OWN(0x08f4, 0x14c3);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe4));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	IC(8);
	CALL_OWN(0x0153, 0x14d3);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe4));
	push16(rAX);
	IC(7);
	CALL_OWN(0x00e3, 0x14e1);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_14e4:;
	rAX = BPW(-0x3c);
	{ (void)alu_sub(rAX, BPW(-0x3e), 0, 2, 0x8); }
	IC(3);
	if (cond(4))
		goto L_14f1;
	rAX = 0x1;
	IC(2);
	goto L_14f3;
L_14f1:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_14f3:;
	SET_BPW(-0x40, rAX);
	les_bx(-0x8);
	rAX = ESW(0x4);
	SET_BPW(-0x42, rAX);
	les_bx(-0x10);
	rAX = ESW(0x4);
	SET_BPW(-0x44, rAX);
	rAX = BPW(-0x42);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x44), 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	SET_BPW(-0x46, rAX);
	rAX = BPW(-0x46);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	push16(rAX);
	IC(15);
	CALLF(0x0110, 0x1e97, 0x151f);
	rCX = pop16();
	SET_BPW(-0x48, rDX);
	SET_BPW(-0x4a, rAX);
	les_bx(-0x8);
	rDX = ESW(0x2);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	SET_BPW(-0x4c, rDX);
	SET_BPW(-0x4e, rAX);
	les_bx(-0x10);
	rDX = ESW(0x2);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	SET_BPW(-0x50, rDX);
	SET_BPW(-0x52, rAX);
	rAX = BPW(-0x46);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	a_[3] = rAX;
	a_[2] = 0;
	a_[1] = BPW(-0x48);
	a_[0] = BPW(-0x4a);
	IC(20);
	LIB_CALL(4, L_MEMSET, CALLF(0x0110, 0x4d51, 0x1559), 0x1559, lib_memset(FP(a_[1], a_[0]), a_[2], a_[3]));
	rAX = BPW(-0x44);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rDI = rAX;
	IC(5);
	goto L_1625;
L_1565:;
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x52);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(6);
	if (cond(5))
		goto L_1585;
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x4a);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	wr16(LIN(sES, rBX), 0x0);
	IC(6);
	goto L_1624;
L_1585:;
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x52);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	SET_BPW(-0x54, 0x0);
	SET_BPW(-0x56, rAX);
	SET_BPW(-0x58, 0x0);
	SET_BPW(-0x5a, 0x0);
	rAX = BPW(-0x42);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	SET_BPW(-0x5c, rAX);
	rAX = BPW(-0x5c);
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x0);
	SET_BPW(-0x5e, rAX);
	IC(17);
	goto L_160e;
L_15b7:;
	rAX = BPW(-0x5c);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x4e);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)(rd16(LIN(sES, rBX)));
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) ^ (uint32_t)(rCX), 2, 0x3f);
	rDX = BPW(-0x54);
	rAX = BPW(-0x56);
	IC(9);
	GAME_STACK_PUSHED(0x15d1); { uint32_t p_ = game_lxmul((uint32_t)rDX << 16 | rAX, (uint32_t)rCX << 16 | rBX); rAX = (uint16_t)p_; rDX = (uint16_t)(p_ >> 16); }
	rBX = BPW(-0x5e);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x4a); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rSI = (uint16_t)alu_add(rSI, rBX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rSI)), 0, 2, 0x1);
	rDX = (uint16_t)alu_add(rDX, 0x0, cpu.cf, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x5a), 0, 2, 0x1);
	rDX = (uint16_t)alu_add(rDX, BPW(-0x58), cpu.cf, 2, 0x0);
	SET_BPW(-0x60, rDX);
	SET_BPW(-0x62, rAX);
	rAX = BPW(-0x5e);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x4a);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(-0x62);
	wr16(LIN(sES, rBX), rAX);
	rDX = BPW(-0x60);
	SET_BPW(-0x58, 0x0);
	SET_BPW(-0x5a, rDX);
	{ uint32_t A = SSA(rBP - 0x5c); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x5e); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(21);
L_160e:;
	(void)alu_sub(BPW(-0x5c), 0x0, 0, 2, 0x30);
	IC(2);
	if (cond(13)) {
		LOOP(0x15b7);
		goto L_15b7;
	}
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x4a);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(-0x5a);
	wr16(LIN(sES, rBX), rAX);
	IC(6);
L_1624:;
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	IC(1);
L_1625:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x3f);
	IC(2);
	if (cond(12))
		goto L_162c;
	IC(1);
	LOOP(0x1565);
	goto L_1565;
L_162c:;
	SET_BPW(-0x2e, 0x6);
	push16(BPW(-0x46));
	push16(BPW(-0x48));
	push16(BPW(-0x4a));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffec));
	push16(rAX);
	IC(9);
	CALL_OWN(0x0705, 0x1643);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	(void)alu_sub(BPW(-0x40), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_1670;
	SET_BPW(-0x2e, 0x1e);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffec));
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(8);
	CALL_OWN(0x08f4, 0x1660);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_BPW(-0x2e, 0x26);
	IC(5);
	goto L_1696;
L_1670:;
	SET_BPW(-0x2e, 0x2e);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffec));
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(8);
	CALL_OWN(0x0089, 0x1684);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBX = rAX;
	sES = rDX;
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_BPW(-0x2e, 0x36);
	IC(6);
L_1696:;
	push16(rDX);
	push16(rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffec));
	push16(rAX);
	IC(8);
	CALL_OWN(0x00e3, 0x16a3);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	IC(7);
	CALL_OWN(0x00e3, 0x16b1);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(7);
	CALL_OWN(0x00e3, 0x16bf);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(7);
	CALL_OWN(0x00e3, 0x16cd);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(7);
	CALL_OWN(0x00e3, 0x16db);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rAX = BPW(-0x3a);
	wrs16(LIN(sSS, 0x0014), rAX);
	rAX = pop16();
	rDX = pop16();
	IC(6);
	goto L_16e9;
L_16e9:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 0c07:16ed: an arithmetic helper for menus and scores (no calls) */
int rw_bigint_16ed(void)
{
	push16(rBP);
	rBP = rSP;
	rCX = BPW(0xe);
	STACK_CHECK(5, 0x16fe);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	{ (void)alu_sub(rDX, BPW(0xc), 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_170e;
	{ (void)alu_sub(rAX, BPW(0xa), 0, 2, 0x8); }
	IC(2);
	if (cond(4))
		goto L_1743;
L_170e:;
	IC(1);
	goto L_1740;
L_1710:;
	les_bx(0x6);
	{ uint32_t A = SSA(rBP + 0x6); uint32_t r = alu_add(rds16(A), 0x2, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	les_bx(0xa);
	{ uint32_t A = SSA(rBP + 0xa); uint32_t r = alu_add(rds16(A), 0x2, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	{ (void)alu_sub(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x8); }
	IC(7);
	if (cond(4))
		goto L_1740;
	les_bx(0x6);
	rAX = ESW(0xfffe);
	les_bx(0xa);
	{ (void)alu_sub(rAX, ESW(0xfffe), 0, 2, 0x3f); }
	IC(5);
	if (cond(6))
		goto L_173b;
	rAX = 0x1;
	IC(2);
	goto L_173e;
L_173b:;
	rAX = 0xffff;
	IC(1);
L_173e:;
	rBP = pop16();
	IC(2);
	return retf();
L_1740:;
	rCX = (uint16_t)alu_dec(rCX, 2, 0x30);
	IC(2);
	if (cond(13)) {
		LOOP(0x1710);
		goto L_1710;
	}
L_1743:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 0c07:1874: an arithmetic helper for menus and scores (calls crt_2d25, crt_1e97, crt_181d, lxmul, crt_4d07, crt_1639 and more) */
int rw_bigint_1874(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0xac);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x1885);
	rAX = 0xc07;
	rBX = 0x1816;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x1890);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0001)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x80), 1, 0x8); }
	IC(5);
	if (cond(4))
		goto L_18a5;
	rAX = 0x1;
	IC(2);
	goto L_18a7;
L_18a5:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_18a7:;
	SET_BPW(-0x60, rAX);
	les_bx(0xa);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0001)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x80), 1, 0x3f); }
	IC(6);
	if (cond(4))
		goto L_18bf;
	rAX = 0x1;
	IC(2);
	goto L_18c1;
L_18bf:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_18c1:;
	SET_BPW(-0x62, rAX);
	SET_BPW(-0x52, 0x6);
	push16(sSS);
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(10);
	CALL_OWN(0x0652, 0x18d9);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(8);
	CALL_OWN(0x0089, 0x18e9);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	(void)alu_sub(BPW(-0x60), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_1928;
	push16(sSS);
	SET_BPW(-0x52, 0xe);
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe4));
	push16(rAX);
	IC(9);
	CALL_OWN(0x08f4, 0x1907);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe4));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(8);
	CALL_OWN(0x0153, 0x1917);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe4));
	push16(rAX);
	IC(7);
	CALL_OWN(0x00e3, 0x1925);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(1);
L_1928:;
	SET_BPW(-0x52, 0x6);
	push16(sSS);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(9);
	CALL_OWN(0x0652, 0x193d);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	IC(8);
	CALL_OWN(0x0089, 0x194d);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	(void)alu_sub(BPW(-0x62), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_198c;
	push16(sSS);
	SET_BPW(-0x52, 0x16);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe0));
	push16(rAX);
	IC(9);
	CALL_OWN(0x08f4, 0x196b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe0));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	IC(8);
	CALL_OWN(0x0153, 0x197b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe0));
	push16(rAX);
	IC(7);
	CALL_OWN(0x00e3, 0x1989);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_198c:;
	rAX = BPW(-0x60);
	SET_BPW(-0x64, rAX);
	rAX = BPW(-0x60);
	{ (void)alu_sub(rAX, BPW(-0x62), 0, 2, 0x8); }
	IC(5);
	if (cond(4))
		goto L_199f;
	rAX = 0x1;
	IC(2);
	goto L_19a1;
L_199f:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_19a1:;
	SET_BPW(-0x66, rAX);
	les_bx(-0x8);
	rDX = ESW(0x2);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	SET_BPW(-0x68, rDX);
	SET_BPW(-0x6a, rAX);
	les_bx(-0x10);
	rDX = ESW(0x2);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	SET_BPW(-0x6c, rDX);
	SET_BPW(-0x6e, rAX);
	les_bx(-0x8);
	rAX = ESW(0x4);
	SET_BPW(-0x70, rAX);
	les_bx(-0x10);
	rDI = ESW(0x4);
	rAX = BPW(-0x70);
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x0);
	SET_BPW(-0x72, rAX);
	{ (void)alu_sub(rDI, 0x1, 0, 2, 0x8); }
	IC(21);
	if (cond(4))
		goto L_19e5;
	IC(1);
	goto L_1b74;
L_19e5:;
	les_bx(-0x6e);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_1a2e;
	push16(sSS);
	SET_BPW(-0x52, 0x1e);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffdc));
	push16(rAX);
	IC(10);
	CALL_OWN(0x0652, 0x1a02);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffdc));
	push16(rAX);
	push16(BPW(0x14));
	push16(BPW(0x12));
	IC(7);
	CALL_OWN(0x0153, 0x1a13);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(rDX);
	push16(rAX);
	push16(BPW(0x10));
	push16(BPW(0xe));
	IC(7);
	CALL_OWN(0x0153, 0x1a22);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffdc));
	IC(5);
	goto L_1b69;
L_1a2e:;
	rAX = BPW(-0x70);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	push16(rAX);
	IC(4);
	CALLF(0x0110, 0x1e97, 0x1a39);
	rCX = pop16();
	SET_BPW(-0x92, rDX);
	SET_BPW(-0x94, rAX);
	SET_BPW(-0x96, 0x0);
	SET_BPW(-0x98, 0x0);
	les_bx(-0x6e);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	SET_BPW(-0x9a, rAX);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(10);
	goto L_1ac4;
L_1a5c:;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x6a);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rDX = (uint16_t)alu_add(rDX, BPW(-0x98), 0, 2, 0x3f);
	SET_BPW(-0x9c, rDX);
	SET_BPW(-0x9e, rAX);
	a_[3] = 0;
	a_[2] = BPW(-0x9a);
	a_[1] = BPW(-0x9c);
	a_[0] = BPW(-0x9e);
	IC(14);
	if (unlikely(!(a_[2] | a_[3])) || lib_due()) { push16(a_[3]); push16(a_[2]); push16(a_[1]); push16(a_[0]); CALLF(0x0110, 0x181d, 0x1a89); } else { GAME_STACK(4, 0x1a89); { uint32_t a_l = (uint32_t)a_[1] << 16 | a_[0], b_l = (uint32_t)a_[3] << 16 | a_[2], v_; game_ldiv_stack((uint16_t)(rSP - 12), GAME_LUNSIGNED, a_l, b_l); v_ = game_ldiv(a_l, b_l, GAME_LUNSIGNED); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); } }
	SET_BPW(-0xa0, rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x94);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(-0xa0);
	wr16(LIN(sES, rBX), rAX);
	rBX = BPW(-0x9a);
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) ^ (uint32_t)(rCX), 2, 0x0);
	rAX = BPW(-0xa0);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x3f);
	IC(12);
	GAME_STACK_PUSHED(0x1aaf); { uint32_t p_ = game_lxmul((uint32_t)rDX << 16 | rAX, (uint32_t)rCX << 16 | rBX); rAX = (uint16_t)p_; rDX = (uint16_t)(p_ >> 16); }
	rBX = BPW(-0x9c);
	rCX = BPW(-0x9e);
	rCX = (uint16_t)alu_sub(rCX, rAX, 0, 2, 0x1);
	rBX = (uint16_t)alu_sub(rBX, rDX, cpu.cf, 2, 0x0);
	SET_BPW(-0x96, rBX);
	SET_BPW(-0x98, rCX);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(7);
L_1ac4:;
	{ (void)alu_sub(rSI, BPW(-0x70), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x1a5c);
		goto L_1a5c;
	}
	SET_BPW(-0x52, 0x26);
	push16(BPW(-0x70));
	push16(BPW(-0x92));
	push16(BPW(-0x94));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd8));
	push16(rAX);
	IC(9);
	CALL_OWN(0x0705, 0x1ae2);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	(void)alu_sub(BPW(-0x66), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_1b23;
	push16(sSS);
	SET_BPW(-0x52, 0x2e);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd8));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd4));
	push16(rAX);
	IC(10);
	CALL_OWN(0x08f4, 0x1aff);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd4));
	push16(rAX);
	push16(BPW(0x10));
	push16(BPW(0xe));
	IC(7);
	CALL_OWN(0x0153, 0x1b10);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd4));
	push16(rAX);
	IC(7);
	CALL_OWN(0x00e3, 0x1b1e);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(2);
	goto L_1b35;
L_1b23:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd8));
	push16(rAX);
	push16(BPW(0x10));
	push16(BPW(0xe));
	IC(7);
	CALL_OWN(0x0153, 0x1b32);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_1b35:;
	(void)alu_sub(BPW(-0x64), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_1b4e;
	rDX = BPW(-0x96);
	rAX = BPW(-0x98);
	rDX = (uint16_t)alu_sub(0, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x1);
	rDX = (uint16_t)alu_sub(rDX, 0x0, cpu.cf, 2, 0x3f);
	push16(rDX);
	push16(rAX);
	IC(8);
	goto L_1b56;
L_1b4e:;
	push16(BPW(-0x96));
	push16(BPW(-0x98));
	IC(2);
L_1b56:;
	push16(BPW(0x14));
	push16(BPW(0x12));
	IC(4);
	CALL_OWN(0x02c4, 0x1b60);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd8));
	IC(4);
L_1b69:;
	push16(rAX);
	IC(3);
	CALL_OWN(0x00e3, 0x1b6e);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(2);
	goto L_1ca4;
L_1b74:;
	(void)alu_sub(BPW(-0x70), rDI, 0, 2, 0x3f);
	IC(2);
	if (cond(13))
		goto L_1bdd;
	push16(0);
	push16(0);
	push16(BPW(0x10));
	push16(BPW(0xe));
	IC(6);
	CALL_OWN(0x02c4, 0x1b87);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	(void)alu_sub(BPW(-0x64), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_1bc8;
	push16(sSS);
	SET_BPW(-0x52, 0x36);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd0));
	push16(rAX);
	IC(10);
	CALL_OWN(0x08f4, 0x1ba4);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd0));
	push16(rAX);
	push16(BPW(0x14));
	push16(BPW(0x12));
	IC(7);
	CALL_OWN(0x0153, 0x1bb5);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd0));
	push16(rAX);
	IC(7);
	CALL_OWN(0x00e3, 0x1bc3);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(2);
	goto L_1bda;
L_1bc8:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	push16(BPW(0x14));
	push16(BPW(0x12));
	IC(7);
	CALL_OWN(0x0153, 0x1bd7);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(1);
L_1bda:;
	IC(1);
	goto L_1ca4;
L_1bdd:;
	(void)alu_sub(BPW(-0x70), rDI, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_1be5;
	IC(1);
	goto L_1ce7;
L_1be5:;
	push16(BPW(-0x70));
	push16(BPW(-0x6c));
	push16(BPW(-0x6e));
	push16(BPW(-0x68));
	push16(BPW(-0x6a));
	IC(7);
	CALL_OWN(0x16ed, 0x1bf8);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	rSI = rAX;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x3f);
	IC(4);
	if (cond(12))
		goto L_1c04;
	IC(1);
	goto L_1c83;
L_1c04:;
	push16(0);
	push16(0);
	push16(BPW(0x10));
	push16(BPW(0xe));
	IC(6);
	CALL_OWN(0x02c4, 0x1c12);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	(void)alu_sub(BPW(-0x64), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_1c4b;
	push16(sSS);
	SET_BPW(-0x52, 0x3e);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffcc));
	push16(rAX);
	IC(10);
	CALL_OWN(0x08f4, 0x1c2f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffcc));
	push16(rAX);
	push16(BPW(0x14));
	push16(BPW(0x12));
	IC(7);
	CALL_OWN(0x0153, 0x1c40);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffcc));
	IC(5);
	goto L_1c79;
L_1c4b:;
	push16(sSS);
	SET_BPW(-0x52, 0x46);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffc8));
	push16(rAX);
	IC(10);
	CALL_OWN(0x0652, 0x1c5f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffc8));
	push16(rAX);
	push16(BPW(0x14));
	push16(BPW(0x12));
	IC(7);
	CALL_OWN(0x0153, 0x1c70);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffc8));
	IC(4);
L_1c79:;
	push16(rAX);
	IC(3);
	CALL_OWN(0x00e3, 0x1c7e);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(2);
	goto L_1ca4;
L_1c83:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_1ce7;
	(void)alu_sub(BPW(-0x66), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_1c93;
	push16(0xffff);
	push16(0xffff);
	IC(3);
	goto L_1c97;
L_1c93:;
	push16(0);
	push16(0x1);
	IC(2);
L_1c97:;
	push16(BPW(0x10));
	push16(BPW(0xe));
	IC(4);
	CALL_OWN(0x02c4, 0x1ca1);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(1);
L_1ca4:;
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	IC(6);
	CALL_OWN(0x00e3, 0x1caf);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(7);
	CALL_OWN(0x00e3, 0x1cbd);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(7);
	CALL_OWN(0x00e3, 0x1ccb);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(7);
	CALL_OWN(0x00e3, 0x1cd9);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rDX = BPW(-0x5e);
	wrs16(LIN(sSS, 0x0014), rDX);
	IC(4);
	goto L_23d9;
L_1ce7:;
	IC(1);
	goto L_1cf0;
L_1ce9:;
	{ uint32_t A = SSA(rBP - 0x6a); uint32_t r = alu_add(rds16(A), 0x2, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x70); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(2);
L_1cf0:;
	les_bx(-0x6a);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(3);
	if (cond(5))
		goto L_1cff;
	(void)alu_sub(BPW(-0x70), 0x1, 0, 2, 0x38);
	IC(2);
	if (cond(15)) {
		LOOP(0x1ce9);
		goto L_1ce9;
	}
L_1cff:;
	IC(1);
	goto L_1d06;
L_1d01:;
	{ uint32_t A = SSA(rBP - 0x6e); uint32_t r = alu_add(rds16(A), 0x2, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	IC(2);
L_1d06:;
	les_bx(-0x6e);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(3);
	if (cond(5))
		goto L_1d14;
	{ (void)alu_sub(rDI, 0x1, 0, 2, 0x38); }
	IC(2);
	if (cond(15)) {
		LOOP(0x1d01);
		goto L_1d01;
	}
L_1d14:;
	rAX = BPW(-0x70);
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x1);
	SET_BPW(-0x72, rAX);
	les_bx(-0x6e);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	a_[3] = 0;
	a_[2] = rAX;
	a_[1] = 0x1;
	a_[0] = 0;
	IC(11);
	if (unlikely(!(a_[2] | a_[3])) || lib_due()) { push16(a_[3]); push16(a_[2]); push16(a_[1]); push16(a_[0]); CALLF(0x0110, 0x181d, 0x1d2f); } else { GAME_STACK(4, 0x1d2f); { uint32_t a_l = (uint32_t)a_[1] << 16 | a_[0], b_l = (uint32_t)a_[3] << 16 | a_[2], v_; game_ldiv_stack((uint16_t)(rSP - 12), GAME_LUNSIGNED, a_l, b_l); v_ = game_ldiv(a_l, b_l, GAME_LUNSIGNED); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); } }
	SET_BPW(-0x74, rAX);
	rDX = BPW(-0x68);
	rAX = BPW(-0x6a);
	SET_BPW(-0x76, rDX);
	SET_BPW(-0x78, rAX);
	rAX = BPW(-0x70);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	push16(rAX);
	IC(10);
	CALLF(0x0110, 0x1e97, 0x1d4a);
	rCX = pop16();
	SET_BPW(-0x68, rDX);
	SET_BPW(-0x6a, rAX);
	(void)alu_sub(BPW(-0x74), 0x1, 0, 2, 0x8);
	IC(5);
	if (cond(5))
		goto L_1d81;
	les_bx(-0x6a);
	wr16(LIN(sES, rBX), 0x0);
	rAX = BPW(-0x72);
	alu_mul1(1, rDI, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	a_[4] = rAX;
	a_[3] = BPW(-0x76);
	a_[2] = BPW(-0x78);
	rAX = BPW(-0x6a);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x3f);
	a_[1] = BPW(-0x68);
	a_[0] = rAX;
	IC(13);
	LIB_CALL(5, L_MEMCPY, CALLF(0x0110, 0x4d07, 0x1d7c), 0x1d7c, lib_memcpy(FP(a_[1], a_[0]), FP(a_[3], a_[2]), a_[4]));
	IC(2);
	goto L_1dea;
L_1d81:;
	SET_BPW(-0x7a, 0x0);
	rAX = BPW(-0x70);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	SET_BPW(-0x92, rAX);
	rSI = BPW(-0x70);
	IC(6);
	goto L_1dd7;
L_1d93:;
	rAX = BPW(-0x92);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x78);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)(rd16(LIN(sES, rBX)));
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) ^ (uint32_t)(rCX), 2, 0x0);
	rAX = BPW(-0x74);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x3f);
	IC(9);
	GAME_STACK_PUSHED(0x1dad); { uint32_t p_ = game_lxmul((uint32_t)rDX << 16 | rAX, (uint32_t)rCX << 16 | rBX); rAX = (uint16_t)p_; rDX = (uint16_t)(p_ >> 16); }
	rAX = (uint16_t)alu_add(rAX, BPW(-0x7a), 0, 2, 0x1);
	rDX = (uint16_t)alu_add(rDX, 0x0, cpu.cf, 2, 0x0);
	SET_BPW(-0x94, rDX);
	SET_BPW(-0x96, rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x6a);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(-0x96);
	wr16(LIN(sES, rBX), rAX);
	rDX = BPW(-0x94);
	SET_BPW(-0x7a, rDX);
	{ uint32_t A = SSA(rBP - 0x92); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rSI = (uint16_t)alu_dec(rSI, 2, 0x0);
	IC(14);
L_1dd7:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x38);
	IC(2);
	if (cond(15)) {
		LOOP(0x1d93);
		goto L_1d93;
	}
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x6a);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(-0x7a);
	wr16(LIN(sES, rBX), rAX);
	IC(6);
L_1dea:;
	rDX = BPW(-0x6c);
	rAX = BPW(-0x6e);
	SET_BPW(-0x7c, rDX);
	SET_BPW(-0x7e, rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	push16(rAX);
	IC(8);
	CALLF(0x0110, 0x1e97, 0x1e00);
	rCX = pop16();
	SET_BPW(-0x6c, rDX);
	SET_BPW(-0x6e, rAX);
	(void)alu_sub(BPW(-0x74), 0x1, 0, 2, 0x8);
	IC(5);
	if (cond(5))
		goto L_1e28;
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	a_[4] = rAX;
	a_[3] = BPW(-0x7c);
	a_[2] = BPW(-0x7e);
	a_[1] = BPW(-0x6c);
	a_[0] = BPW(-0x6e);
	IC(8);
	LIB_CALL(5, L_MEMCPY, CALLF(0x0110, 0x4d07, 0x1e23), 0x1e23, lib_memcpy(FP(a_[1], a_[0]), FP(a_[3], a_[2]), a_[4]));
	IC(2);
	goto L_1e83;
L_1e28:;
	SET_BPW(-0x7a, 0x0);
	rAX = (uint16_t)((uint16_t)(rDI + 0xffff));
	SET_BPW(-0x92, rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0xffff));
	rSI = rAX;
	IC(6);
	goto L_1e7f;
L_1e3b:;
	rAX = BPW(-0x92);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x7e);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)(rd16(LIN(sES, rBX)));
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) ^ (uint32_t)(rCX), 2, 0x0);
	rAX = BPW(-0x74);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x3f);
	IC(9);
	GAME_STACK_PUSHED(0x1e55); { uint32_t p_ = game_lxmul((uint32_t)rDX << 16 | rAX, (uint32_t)rCX << 16 | rBX); rAX = (uint16_t)p_; rDX = (uint16_t)(p_ >> 16); }
	rAX = (uint16_t)alu_add(rAX, BPW(-0x7a), 0, 2, 0x1);
	rDX = (uint16_t)alu_add(rDX, 0x0, cpu.cf, 2, 0x0);
	SET_BPW(-0x94, rDX);
	SET_BPW(-0x96, rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x6e);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(-0x96);
	wr16(LIN(sES, rBX), rAX);
	rDX = BPW(-0x94);
	SET_BPW(-0x7a, rDX);
	{ uint32_t A = SSA(rBP - 0x92); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rSI = (uint16_t)alu_dec(rSI, 2, 0x0);
	IC(14);
L_1e7f:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x30);
	IC(2);
	if (cond(13)) {
		LOOP(0x1e3b);
		goto L_1e3b;
	}
L_1e83:;
	les_bx(-0x6e);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	SET_BPW(-0x80, rAX);
	les_bx(-0x6e);
	rAX = ESW(0x2);
	SET_BPW(-0x82, rAX);
	rAX = BPW(-0x72);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	push16(rAX);
	IC(11);
	CALLF(0x0110, 0x1e97, 0x1ea3);
	rCX = pop16();
	SET_BPW(-0x84, rDX);
	SET_BPW(-0x86, rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	push16(rAX);
	IC(7);
	CALLF(0x0110, 0x1e97, 0x1eb7);
	rCX = pop16();
	SET_BPW(-0x88, rDX);
	SET_BPW(-0x8a, rAX);
	SET_BPW(-0x8c, 0x0);
	IC(5);
	goto L_21a3;
L_1ec9:;
	rAX = BPW(-0x8c);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x6a);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	{ (void)alu_sub(rAX, BPW(-0x80), 0, 2, 0x8); }
	IC(7);
	if (cond(5))
		goto L_1eea;
	SET_BPW(-0x92, 0x0);
	SET_BPW(-0x94, 0xffff);
	IC(3);
	goto L_1f20;
L_1eea:;
	push16(0);
	push16(BPW(-0x80));
	rAX = BPW(-0x8c);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x6a);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rBX = BPW(-0x8c);
	rBX = (uint16_t)alu_inc(rBX, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x6a); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rSI = (uint16_t)alu_add(rSI, rBX, 0, 2, 0x0);
	rDX = (uint16_t)alu_add(rDX, rd16(LIN(sES, rSI)), 0, 2, 0x1);
	rAX = (uint16_t)alu_add(rAX, 0x0, cpu.cf, 2, 0x3f);
	push16(rAX);
	push16(rDX);
	IC(18);
	CALLF(0x0110, 0x181d, 0x1f18);
	SET_BPW(-0x92, rDX);
	SET_BPW(-0x94, rAX);
	IC(2);
L_1f20:;
	rAX = BPW(-0x8c);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x6a);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	SET_BPW(-0x96, 0x0);
	SET_BPW(-0x98, rAX);
	rAX = BPW(-0x8c);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x6a);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	SET_BPW(-0x9a, 0x0);
	SET_BPW(-0x9c, rAX);
	rAX = BPW(-0x8c);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x6a);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	SET_BPW(-0x9e, 0x0);
	SET_BPW(-0xa0, rAX);
	IC(23);
L_1f6c:;
	rAX = BPW(-0x98);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rDX = (uint16_t)alu_add(rDX, BPW(-0x9c), 0, 2, 0x1);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x9a), cpu.cf, 2, 0x0);
	SET_BPW(-0xaa, rAX);
	SET_BPW(-0xac, rDX);
	rBX = BPW(-0x80);
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) ^ (uint32_t)(rCX), 2, 0x3f);
	rDX = BPW(-0x92);
	rAX = BPW(-0x94);
	IC(11);
	GAME_STACK_PUSHED(0x1f94); { uint32_t p_ = game_lxmul((uint32_t)rDX << 16 | rAX, (uint32_t)rCX << 16 | rBX); rAX = (uint16_t)p_; rDX = (uint16_t)(p_ >> 16); }
	{ uint32_t A = SSA(rBP - 0xac); uint32_t r = alu_sub(rds16(A), rAX, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0xaa); uint32_t r = alu_sub(rds16(A), rDX, cpu.cf, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rDX = BPW(-0xaa);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(0x0), 2, 0x8);
	IC(5);
	if (cond(4))
		goto L_1fa7;
	IC(1);
	goto L_2001;
L_1fa7:;
	rCX = 0x1;
	rBX = (uint16_t)alu_logic((uint32_t)(rBX) ^ (uint32_t)(rBX), 2, 0x3f);
	rDX = BPW(-0xaa);
	rAX = BPW(-0xac);
	IC(5);
	GAME_STACK_PUSHED(0x1fb9); { uint32_t p_ = game_lxmul((uint32_t)rDX << 16 | rAX, (uint32_t)rCX << 16 | rBX); rAX = (uint16_t)p_; rDX = (uint16_t)(p_ >> 16); }
	SET_BPW(-0xaa, rDX);
	SET_BPW(-0xac, rAX);
	rDX = BPW(-0x9e);
	rAX = BPW(-0xa0);
	{ uint32_t A = SSA(rBP - 0xac); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0xaa); uint32_t r = alu_add(rds16(A), rDX, cpu.cf, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rBX = BPW(-0x82);
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) ^ (uint32_t)(rCX), 2, 0x3f);
	rDX = BPW(-0x92);
	rAX = BPW(-0x94);
	IC(11);
	GAME_STACK_PUSHED(0x1fe4); { uint32_t p_ = game_lxmul((uint32_t)rDX << 16 | rAX, (uint32_t)rCX << 16 | rBX); rAX = (uint16_t)p_; rDX = (uint16_t)(p_ >> 16); }
	{ (void)alu_sub(rDX, BPW(-0xaa), 0, 2, 0x9); }
	IC(2);
	if (cond(7))
		goto L_1ff4;
	IC(1);
	if (cond(5))
		goto L_1ff2;
	{ (void)alu_sub(rAX, BPW(-0xac), 0, 2, 0x9); }
	IC(2);
	if (cond(7))
		goto L_1ff4;
L_1ff2:;
	IC(1);
	goto L_2001;
L_1ff4:;
	{ uint32_t A = SSA(rBP - 0x94); uint32_t r = alu_sub(rds16(A), 0x1, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x92); uint32_t r = alu_sub(rds16(A), 0x0, cpu.cf, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(3);
	LOOP(0x1f6c);
	goto L_1f6c;
L_2001:;
	SET_BPW(-0x7a, 0x0);
	SET_BPW(-0xa2, rDI);
	rAX = (uint16_t)((uint16_t)(rDI + 0xffff));
	SET_BPW(-0xa4, rAX);
	IC(5);
	goto L_2060;
L_2013:;
	rAX = BPW(-0xa4);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x6e);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)(rd16(LIN(sES, rBX)));
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) ^ (uint32_t)(rCX), 2, 0x3f);
	rDX = BPW(-0x92);
	rAX = BPW(-0x94);
	IC(9);
	GAME_STACK_PUSHED(0x2030); { uint32_t p_ = game_lxmul((uint32_t)rDX << 16 | rAX, (uint32_t)rCX << 16 | rBX); rAX = (uint16_t)p_; rDX = (uint16_t)(p_ >> 16); }
	rAX = (uint16_t)alu_add(rAX, BPW(-0x7a), 0, 2, 0x1);
	rDX = (uint16_t)alu_add(rDX, 0x0, cpu.cf, 2, 0x0);
	SET_BPW(-0xaa, rDX);
	SET_BPW(-0xac, rAX);
	rAX = BPW(-0xa2);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x8a);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(-0xac);
	wr16(LIN(sES, rBX), rAX);
	rDX = BPW(-0xaa);
	SET_BPW(-0x7a, rDX);
	{ uint32_t A = SSA(rBP - 0xa4); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0xa2); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(14);
L_2060:;
	(void)alu_sub(BPW(-0xa4), 0x0, 0, 2, 0x30);
	IC(2);
	if (cond(13)) {
		LOOP(0x2013);
		goto L_2013;
	}
	les_bx(-0x8a);
	rAX = BPW(-0x7a);
	wr16(LIN(sES, rBX), rAX);
	SET_BPW(-0xa6, 0x0);
	rAX = BPW(-0x8c);
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
	SET_BPW(-0xa8, rAX);
	SET_BPW(-0xa2, rDI);
	IC(9);
	goto L_20ec;
L_2087:;
	rAX = BPW(-0xa8);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x6a);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rBX = BPW(-0xa2);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x8a); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rSI = (uint16_t)alu_add(rSI, rBX, 0, 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, rd16(LIN(sES, rSI)), 0, 2, 0x1);
	rDX = (uint16_t)alu_sub(rDX, 0x0, cpu.cf, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0xa6);
	push16(rDX);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rBX = pop16();
	rCX = pop16();
	rCX = (uint16_t)alu_sub(rCX, rAX, 0, 2, 0x1);
	rBX = (uint16_t)alu_sub(rBX, rDX, cpu.cf, 2, 0x0);
	SET_BPW(-0xaa, rBX);
	SET_BPW(-0xac, rCX);
	rAX = BPW(-0xa8);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x6a);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(-0xac);
	wr16(LIN(sES, rBX), rAX);
	rDX = BPW(-0xaa);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(0x0), 2, 0x8);
	IC(31);
	if (cond(4))
		goto L_20de;
	rAX = 0x1;
	IC(2);
	goto L_20e0;
L_20de:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_20e0:;
	SET_BPW(-0xa6, rAX);
	{ uint32_t A = SSA(rBP - 0xa2); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0xa8); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(3);
L_20ec:;
	(void)alu_sub(BPW(-0xa2), 0x0, 0, 2, 0x30);
	IC(2);
	if (cond(13)) {
		LOOP(0x2087);
		goto L_2087;
	}
	rAX = BPW(-0x8c);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x86);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(-0x94);
	wr16(LIN(sES, rBX), rAX);
	(void)alu_sub(BPW(-0xa6), 0x0, 0, 2, 0x8);
	IC(8);
	if (cond(5))
		goto L_2110;
	IC(1);
	goto L_219f;
L_2110:;
	SET_BPW(-0x7a, 0x0);
	rAX = BPW(-0x8c);
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
	SET_BPW(-0xa8, rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0xffff));
	SET_BPW(-0xa4, rAX);
	IC(7);
	goto L_2178;
L_2128:;
	rAX = BPW(-0xa8);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x6a);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rBX = BPW(-0xa4);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x6e); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rSI = (uint16_t)alu_add(rSI, rBX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rSI)), 0, 2, 0x1);
	rDX = (uint16_t)alu_add(rDX, 0x0, cpu.cf, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x7a), 0, 2, 0x1);
	rDX = (uint16_t)alu_add(rDX, 0x0, cpu.cf, 2, 0x0);
	SET_BPW(-0xaa, rDX);
	SET_BPW(-0xac, rAX);
	rAX = BPW(-0xa8);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x6a);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(-0xac);
	wr16(LIN(sES, rBX), rAX);
	rDX = BPW(-0xaa);
	SET_BPW(-0x7a, rDX);
	{ uint32_t A = SSA(rBP - 0xa4); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0xa8); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(26);
L_2178:;
	(void)alu_sub(BPW(-0xa4), 0x0, 0, 2, 0x30);
	IC(2);
	if (cond(13)) {
		LOOP(0x2128);
		goto L_2128;
	}
	rAX = BPW(-0x8c);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x6a);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(-0x7a);
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_add(rd16(A), rAX, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = BPW(-0x8c);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x86);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_dec(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(11);
L_219f:;
	{ uint32_t A = SSA(rBP - 0x8c); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(1);
L_21a3:;
	rAX = BPW(-0x8c);
	{ (void)alu_sub(rAX, BPW(-0x72), 0, 2, 0x39); }
	IC(3);
	if (cond(15))
		goto L_21af;
	IC(1);
	LOOP(0x1ec9);
	goto L_1ec9;
L_21af:;
	SET_BPW(-0x52, 0x6);
	rAX = BPW(-0x72);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	push16(rAX);
	push16(BPW(-0x84));
	push16(BPW(-0x86));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffec));
	push16(rAX);
	IC(11);
	CALL_OWN(0x0705, 0x21ca);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	(void)alu_sub(BPW(-0x66), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_220b;
	push16(sSS);
	SET_BPW(-0x52, 0x4e);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffec));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffc4));
	push16(rAX);
	IC(10);
	CALL_OWN(0x08f4, 0x21e7);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffc4));
	push16(rAX);
	push16(BPW(0x10));
	push16(BPW(0xe));
	IC(7);
	CALL_OWN(0x0153, 0x21f8);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffc4));
	push16(rAX);
	IC(7);
	CALL_OWN(0x00e3, 0x2206);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(2);
	goto L_221d;
L_220b:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffec));
	push16(rAX);
	push16(BPW(0x10));
	push16(BPW(0xe));
	IC(7);
	CALL_OWN(0x0153, 0x221a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_221d:;
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	push16(rAX);
	IC(4);
	CALLF(0x0110, 0x1e97, 0x2227);
	rCX = pop16();
	SET_BPW(-0x8e, rDX);
	SET_BPW(-0x90, rAX);
	(void)alu_sub(BPW(-0x74), 0x1, 0, 2, 0x8);
	IC(5);
	if (cond(5))
		goto L_225d;
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	a_[4] = rAX;
	rAX = BPW(-0x72);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rDX = BPW(-0x6a);
	rDX = (uint16_t)alu_add(rDX, rAX, 0, 2, 0x3f);
	a_[3] = BPW(-0x68);
	a_[2] = rDX;
	a_[1] = BPW(-0x8e);
	a_[0] = BPW(-0x90);
	IC(13);
	LIB_CALL(5, L_MEMCPY, CALLF(0x0110, 0x4d07, 0x2257), 0x2257, lib_memcpy(FP(a_[1], a_[0]), FP(a_[3], a_[2]), a_[4]));
	(void)alu_add((uint16_t)(rSP - 0xa), 0xa, 0, 2, 0x3f);
	IC(2);
	goto L_22e8;
L_225d:;
	SET_BPW(-0x92, 0x0);
	SET_BPW(-0x94, 0x0);
	SET_BPW(-0x96, 0x0);
	rAX = BPW(-0x72);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rSI = rAX;
	IC(7);
	goto L_22e3;
L_2277:;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x6a);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rDX = (uint16_t)alu_add(rDX, BPW(-0x94), 0, 2, 0x3f);
	SET_BPW(-0x98, rDX);
	SET_BPW(-0x9a, rAX);
	a_[3] = 0;
	a_[2] = BPW(-0x74);
	a_[1] = BPW(-0x98);
	a_[0] = BPW(-0x9a);
	IC(14);
	if (unlikely(!(a_[2] | a_[3])) || lib_due()) { push16(a_[3]); push16(a_[2]); push16(a_[1]); push16(a_[0]); CALLF(0x0110, 0x181d, 0x22a3); } else { GAME_STACK(4, 0x22a3); { uint32_t a_l = (uint32_t)a_[1] << 16 | a_[0], b_l = (uint32_t)a_[3] << 16 | a_[2], v_; game_ldiv_stack((uint16_t)(rSP - 12), GAME_LUNSIGNED, a_l, b_l); v_ = game_ldiv(a_l, b_l, GAME_LUNSIGNED); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); } }
	SET_BPW(-0x9c, rAX);
	rAX = BPW(-0x96);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x90);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(-0x9c);
	wr16(LIN(sES, rBX), rAX);
	rBX = BPW(-0x74);
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) ^ (uint32_t)(rCX), 2, 0x0);
	rAX = BPW(-0x9c);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x3f);
	IC(12);
	GAME_STACK_PUSHED(0x22ca); { uint32_t p_ = game_lxmul((uint32_t)rDX << 16 | rAX, (uint32_t)rCX << 16 | rBX); rAX = (uint16_t)p_; rDX = (uint16_t)(p_ >> 16); }
	rBX = BPW(-0x98);
	rCX = BPW(-0x9a);
	rCX = (uint16_t)alu_sub(rCX, rAX, 0, 2, 0x1);
	rBX = (uint16_t)alu_sub(rBX, rDX, cpu.cf, 2, 0x0);
	SET_BPW(-0x92, rBX);
	SET_BPW(-0x94, rCX);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x96); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(8);
L_22e3:;
	{ (void)alu_sub(rSI, BPW(-0x70), 0, 2, 0x3f); }
	IC(2);
	if (cond(14)) {
		LOOP(0x2277);
		goto L_2277;
	}
L_22e8:;
	SET_BPW(-0x52, 0x6);
	push16(rDI);
	push16(BPW(-0x8e));
	push16(BPW(-0x90));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe8));
	push16(rAX);
	IC(9);
	CALL_OWN(0x0705, 0x22ff);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	(void)alu_sub(BPW(-0x64), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_2340;
	push16(sSS);
	SET_BPW(-0x52, 0x56);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe8));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffc0));
	push16(rAX);
	IC(10);
	CALL_OWN(0x08f4, 0x231c);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffc0));
	push16(rAX);
	push16(BPW(0x14));
	push16(BPW(0x12));
	IC(7);
	CALL_OWN(0x0153, 0x232d);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffc0));
	push16(rAX);
	IC(7);
	CALL_OWN(0x00e3, 0x233b);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(2);
	goto L_2352;
L_2340:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe8));
	push16(rAX);
	push16(BPW(0x14));
	push16(BPW(0x12));
	IC(7);
	CALL_OWN(0x0153, 0x234f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(1);
L_2352:;
	push16(BPW(-0x68));
	push16(BPW(-0x6a));
	IC(3);
	CALLF(0x0110, 0x1639, 0x235d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(BPW(-0x6c));
	push16(BPW(-0x6e));
	IC(4);
	CALLF(0x0110, 0x1639, 0x236b);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(BPW(-0x88));
	push16(BPW(-0x8a));
	IC(4);
	CALLF(0x0110, 0x1639, 0x237b);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe8));
	push16(rAX);
	IC(7);
	CALL_OWN(0x00e3, 0x2389);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffec));
	push16(rAX);
	IC(7);
	CALL_OWN(0x00e3, 0x2397);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	IC(7);
	CALL_OWN(0x00e3, 0x23a5);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(7);
	CALL_OWN(0x00e3, 0x23b3);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(7);
	CALL_OWN(0x00e3, 0x23c1);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(7);
	CALL_OWN(0x00e3, 0x23cf);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rAX = BPW(-0x5e);
	wrs16(LIN(sSS, 0x0014), rAX);
	IC(3);
L_23d9:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 0c07:2526: an arithmetic helper for menus and scores (calls crt_2d25, bigint_0000, bigint_1874, bigint_0089, bigint_00e3) */
int rw_bigint_2526(void)
{
	enter(0x26);
	STACK_CHECK(3, 0x2535);
	rAX = 0xc07;
	rBX = 0x2508;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x2540);
	SET_BPW(-0x1a, 0x6);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(6);
	CALL_OWN(0x0000, 0x254e);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(6);
	CALL_OWN(0x0000, 0x255a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(BPW(0x10));
	push16(BPW(0xe));
	push16(BPW(0xc));
	push16(BPW(0xa));
	IC(13);
	CALL_OWN(0x1874, 0x2577);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	SET_BPW(-0x1a, 0xe);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(9);
	CALL_OWN(0x0089, 0x258e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBX = rAX;
	sES = rDX;
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_BPW(-0x1a, 0x16);
	push16(rDX);
	push16(rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(14);
	CALL_OWN(0x00e3, 0x25ad);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(7);
	CALL_OWN(0x00e3, 0x25bb);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rAX = BPW(-0x26);
	wrs16(LIN(sSS, 0x0014), rAX);
	rAX = pop16();
	rDX = pop16();
	leave();
	IC(7);
	return retf();
}

/* 0c07:25c9: an arithmetic helper for menus and scores (calls bigint_16ed) */
int rw_bigint_25c9(void)
{
	enter(0x4);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x25da);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0001)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x80), 1, 0x8); }
	IC(5);
	if (cond(4))
		goto L_25ef;
	rAX = 0x1;
	IC(2);
	goto L_25f1;
L_25ef:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_25f1:;
	SET_BPW(-0x2, rAX);
	les_bx(0xa);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0001)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x80), 1, 0x8); }
	IC(6);
	if (cond(4))
		goto L_2609;
	rAX = 0x1;
	IC(2);
	goto L_260b;
L_2609:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_260b:;
	SET_BPW(-0x4, rAX);
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_261d;
	(void)alu_sub(BPW(-0x4), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_261d;
	IC(1);
	goto L_26c3;
L_261d:;
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_262c;
	(void)alu_sub(BPW(-0x4), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_262c;
	IC(1);
	goto L_26c8;
L_262c:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rSI = ESW(0x4);
	les_bx(0xa);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rDI = ESW(0x4);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0001)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x80), 1, 0x8); }
	IC(11);
	if (cond(4))
		goto L_2655;
	rAX = 0x1;
	IC(2);
	goto L_2657;
L_2655:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_2657:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_2691;
	{ (void)alu_sub(rSI, rDI, 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_2661;
	IC(1);
	goto L_26c3;
L_2661:;
	{ (void)alu_sub(rSI, rDI, 0, 2, 0x3f); }
	IC(2);
	if (cond(14))
		goto L_2667;
	IC(1);
	goto L_26c8;
L_2667:;
	push16(rSI);
	les_bx(0xa);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	IC(11);
	CALL_OWN(0x16ed, 0x2686);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(13))
		goto L_268f;
	IC(1);
	goto L_26c3;
L_268f:;
	IC(1);
	goto L_26c8;
L_2691:;
	{ (void)alu_sub(rSI, rDI, 0, 2, 0x3f); }
	IC(2);
	if (cond(14))
		goto L_2697;
	IC(1);
	goto L_26c3;
L_2697:;
	{ (void)alu_sub(rSI, rDI, 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_269d;
	IC(1);
	goto L_26c8;
L_269d:;
	push16(rSI);
	les_bx(0xa);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	IC(11);
	CALL_OWN(0x16ed, 0x26bc);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(14))
		goto L_26c8;
L_26c3:;
	rAX = 0x1;
	IC(2);
	goto L_26cc;
L_26c8:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_26cc;
L_26cc:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 0c07:26d0: an arithmetic helper for menus and scores (calls bigint_16ed) */
int rw_bigint_26d0(void)
{
	enter(0x4);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x26e1);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0001)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x80), 1, 0x8); }
	IC(5);
	if (cond(4))
		goto L_26f6;
	rAX = 0x1;
	IC(2);
	goto L_26f8;
L_26f6:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_26f8:;
	SET_BPW(-0x2, rAX);
	les_bx(0xa);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0001)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x80), 1, 0x8); }
	IC(6);
	if (cond(4))
		goto L_2710;
	rAX = 0x1;
	IC(2);
	goto L_2712;
L_2710:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_2712:;
	SET_BPW(-0x4, rAX);
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_2724;
	(void)alu_sub(BPW(-0x4), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_2724;
	IC(1);
	goto L_27d0;
L_2724:;
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_2732;
	(void)alu_sub(BPW(-0x4), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_2732;
	IC(1);
	goto L_2793;
L_2732:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rSI = ESW(0x4);
	les_bx(0xa);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rDI = ESW(0x4);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0001)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x80), 1, 0x8); }
	IC(11);
	if (cond(4))
		goto L_275b;
	rAX = 0x1;
	IC(2);
	goto L_275d;
L_275b:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_275d:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_279a;
	{ (void)alu_sub(rSI, rDI, 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_2767;
	IC(1);
	goto L_27d0;
L_2767:;
	{ (void)alu_sub(rSI, rDI, 0, 2, 0x3f); }
	IC(2);
	if (cond(14))
		goto L_276d;
	IC(1);
	goto L_2793;
L_276d:;
	push16(rSI);
	les_bx(0xa);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	IC(11);
	CALL_OWN(0x16ed, 0x278c);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(14))
		goto L_2798;
L_2793:;
	rAX = 0x1;
	IC(2);
	goto L_27d4;
L_2798:;
	IC(1);
	goto L_27d0;
L_279a:;
	{ (void)alu_sub(rSI, rDI, 0, 2, 0x38); }
	IC(2);
	if (cond(14))
		goto L_27a0;
	IC(1);
	goto L_27d0;
L_27a0:;
	{ (void)alu_sub(rSI, rDI, 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_27a6;
	IC(1);
	goto L_27ce;
L_27a6:;
	push16(rSI);
	les_bx(0xa);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	IC(11);
	CALL_OWN(0x16ed, 0x27c5);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(13))
		goto L_27d0;
	IC(1);
	LOOP(0x2793);
	goto L_2793;
L_27ce:;
	IC(1);
	LOOP(0x2793);
	goto L_2793;
L_27d0:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_27d4;
L_27d4:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 0c07:27d8: an arithmetic helper for menus and scores (no calls) */
int rw_bigint_27d8(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x27e6);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0004)); (void)alu_sub(rd16(A), 0x1, 0, 2, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_2801;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rBP = pop16();
	IC(6);
	return retf();
L_2801:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0001)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x80), 1, 0x8); }
	IC(5);
	if (cond(4))
		goto L_2815;
	rAL = (uint8_t)(0x1);
	IC(2);
	goto L_2817;
L_2815:;
	rAL = (uint8_t)(0x0);
	IC(1);
L_2817:;
	{ uint32_t r = alu_logic((uint32_t)(rAL) | (uint32_t)(rAL), 1, 0x3f); rAL = (uint8_t)(r); }
	IC(2);
	if (cond(4))
		goto L_2820;
	rAX = 0x8000;
	rBP = pop16();
	IC(3);
	return retf();
L_2820:;
	rAX = 0x7fff;
	rBP = pop16();
	IC(3);
	return retf();
}

/* 1199:0038: a list helper (calls crt_2d25, bigint_0089, 028c) */
int rw_listh_0038(void)
{
	enter(0x1e);
	STACK_CHECK(3, 0x0047);
	rAX = 0x1199;
	rBX = 0x22;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x0052);
	(void)alu_sub(DGW(DG_CFG_TEAM_MODE), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_009c;
	les_bx(0xa);
	rBX = TANK_ES->team;
	rBX = (uint16_t)alu_imul(rBX, 0x16, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xe1ee)); (void)alu_sub(rd16(A), 0x2, 0, 2, 0x8); }
	IC(5);
	if (cond(5))
		goto L_009c;
	SET_BPW(-0x12, 0x6);
	les_bx(0xa);
	rAX = TANK_ES->team;
	rAX = (uint16_t)alu_imul(rAX, 0x16, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xe1ec, 0, 2, 0x3f);
	push16(sDS);
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(12);
	CALL_OWN(0x028c, 0x0089);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(1);
L_008c:;
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	rBX = BPW(-0x1e);
	wrs16(LIN(sSS, 0x0014), rBX);
	leave();
	IC(6);
	return retf();
L_009c:;
	SET_BPW(-0x12, 0xe);
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_add(rAX, TANK_CASH, 0, 2, 0x3f);
	push16(BPW(0xc));
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(8);
	CALLF(0x0c07, 0x0089, 0x00b6);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBX = rAX;
	sES = rDX;
	IC(4);
	LOOP(0x008c);
	goto L_008c;
}

/* 1199:0166: a list helper (calls crt_2d25, bigint_01bc, bigint_00e3, bigint_25c9, bigint_02c4, 037c and more) */
int rw_listh_0166(void)
{
	enter(0x2a);
	STACK_CHECK(3, 0x0175);
	rAX = 0x1199;
	rBX = 0x150;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x0180);
	(void)alu_sub(DGW(DG_CFG_TEAM_MODE), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_01b8;
	les_bx(0x6);
	rBX = ESW(0x30);
	rBX = (uint16_t)alu_imul(rBX, 0x16, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xe1ee)); (void)alu_sub(rd16(A), 0x2, 0, 2, 0x3f); }
	IC(5);
	if (cond(5))
		goto L_01b8;
	push16(BPW(0xc));
	push16(BPW(0xa));
	les_bx(0x6);
	rAX = ESW(0x30);
	rAX = (uint16_t)alu_imul(rAX, 0x16, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xe1ec, 0, 2, 0x3f);
	push16(sDS);
	push16(rAX);
	IC(11);
	CALL_OWN(0x037c, 0x01b2);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_0266;
L_01b8:;
	SET_BPW(-0x1e, 0x6);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x01bc, 0x01cd);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(sSS);
	push16(rAX);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0xbe, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(14);
	CALL_OWN(0x090a, 0x01e9);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x01f8);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x0207);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	SET_BPW(-0x1e, 0xe);
	push16(0);
	push16(0);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(8);
	CALLF(0x0c07, 0x01bc, 0x021d);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rBX = rAX;
	sES = rDX;
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(sSS);
	push16(rAX);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0xbe, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(rAX);
	IC(11);
	CALLF(0x0c07, 0x25c9, 0x0238);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x00e3, 0x0248);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rAX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_0266;
	push16(0);
	push16(0);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0xbe, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x02c4, 0x0263);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(1);
L_0266:;
	rAX = BPW(-0x2a);
	wrs16(LIN(sSS, 0x0014), rAX);
	leave();
	IC(4);
	return retf();
}

/* 1199:044d: a list helper (calls 0714, listh_052c) */
int rw_listh_044d(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x045c);
	(void)alu_sub(DGW(DG_CFG_TEAM_MODE), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_0480;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_047a;
L_0467:;
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x16, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xe1ec, 0, 2, 0x3f);
	push16(sDS);
	push16(rAX);
	IC(8);
	CALL_OWN(0x0714, 0x0476);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_047a:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0467);
		goto L_0467;
	}
L_0480:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0498;
L_0484:;
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x3f);
	push16(sDS);
	push16(rAX);
	IC(8);
	CALL_OWN(0x052c, 0x0494);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_0498:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0484);
		goto L_0484;
	}
	IC(1);
	goto L_04a0;
L_04a0:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 1199:052c: a list helper (calls crt_2d25, bigint_0000, bigint_0153, ftol, bigint_01bc, bigint_00e3 and more; floating point) */
int rw_listh_052c(void)
{
	enter(0x3a);
	STACK_CHECK(3, 0x053b);
	rAX = 0x1199;
	rBX = 0x4fe;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x0546);
	SET_BPW(-0x2e, 0x6);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(5);
	CALLF(0x0c07, 0x0000, 0x0555);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0xbe, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(9);
	CALLF(0x0c07, 0x0153, 0x056c);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	SET_BPW(-0x2e, 0xe);
	x87_fld_m64(DSA(0x5190));
	x87_op_m32(X87_MUL, DSA(0x0124));
	IC(5);
	GAME_STACK_PUSHED(0x0583); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rDX);
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x01bc, 0x058f);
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
	CALL_OWN(0x0991, 0x05a6);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x05b5);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x05c4);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	SET_BPW(-0x2e, 0x16);
	push16(0);
	push16(0x2710);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	IC(8);
	CALLF(0x0c07, 0x01bc, 0x05db);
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
	CALL_OWN(0x0a18, 0x05f2);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffec));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x0601);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x0610);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	SET_BPW(-0x2e, 0x1e);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0xc2, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe8));
	push16(rAX);
	IC(15);
	CALL_OWN(0x090a, 0x0631);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe8));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x0640);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	SET_BPW(-0x2e, 0x26);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0xbe, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe4));
	push16(rAX);
	IC(15);
	CALL_OWN(0x090a, 0x0661);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe4));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x0670);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x067f);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rAX = BPW(-0x3a);
	wrs16(LIN(sSS, 0x0014), rAX);
	leave();
	IC(5);
	return retf();
}

/* 1199:090a: a list helper (calls crt_2d25, bigint_0b3a, bigint_0153, bigint_00e3, bigint_0089) */
int rw_listh_090a(void)
{
	enter(0x22);
	STACK_CHECK(3, 0x0919);
	rAX = 0x1199;
	rBX = 0x890;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x0924);
	push16(sSS);
	SET_BPW(-0x16, 0x6);
	push16(BPW(0x10));
	push16(BPW(0xe));
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(10);
	CALLF(0x0c07, 0x0b3a, 0x0940);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(BPW(0xc));
	push16(BPW(0xa));
	IC(6);
	CALLF(0x0c07, 0x0153, 0x0952);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x0961);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	SET_BPW(-0x16, 0xe);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(7);
	CALLF(0x0c07, 0x0089, 0x097a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBX = rAX;
	sES = rDX;
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	rBX = BPW(-0x22);
	wrs16(LIN(sSS, 0x0014), rBX);
	leave();
	IC(9);
	return retf();
}

/* 1199:0991: a list helper (calls crt_2d25, bigint_13cc, bigint_0153, bigint_00e3, bigint_0089) */
int rw_listh_0991(void)
{
	enter(0x22);
	STACK_CHECK(3, 0x09a0);
	rAX = 0x1199;
	rBX = 0x8c2;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x09ab);
	push16(sSS);
	SET_BPW(-0x16, 0x6);
	push16(BPW(0x10));
	push16(BPW(0xe));
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(10);
	CALLF(0x0c07, 0x13cc, 0x09c7);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(BPW(0xc));
	push16(BPW(0xa));
	IC(6);
	CALLF(0x0c07, 0x0153, 0x09d9);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x09e8);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	SET_BPW(-0x16, 0xe);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(7);
	CALLF(0x0c07, 0x0089, 0x0a01);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBX = rAX;
	sES = rDX;
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	rBX = BPW(-0x22);
	wrs16(LIN(sSS, 0x0014), rBX);
	leave();
	IC(9);
	return retf();
}

/* 1199:0a18: a list helper (calls crt_2d25, bigint_2526, bigint_0153, bigint_00e3, bigint_0089) */
int rw_listh_0a18(void)
{
	enter(0x22);
	STACK_CHECK(3, 0x0a27);
	rAX = 0x1199;
	rBX = 0x8f4;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x0a32);
	push16(sSS);
	SET_BPW(-0x16, 0x6);
	push16(BPW(0x10));
	push16(BPW(0xe));
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(10);
	CALLF(0x0c07, 0x2526, 0x0a4e);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(BPW(0xc));
	push16(BPW(0xa));
	IC(6);
	CALLF(0x0c07, 0x0153, 0x0a60);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x0a6f);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	SET_BPW(-0x16, 0xe);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(7);
	CALLF(0x0c07, 0x0089, 0x0a88);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBX = rAX;
	sES = rDX;
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	rBX = BPW(-0x22);
	wrs16(LIN(sSS, 0x0014), rBX);
	leave();
	IC(9);
	return retf();
}

/* 4f83:0000: a runtime helper with malloc and free (calls crt_2d8e, crt_1c5a, crt_2d82, crt_2dfd) */
int rw_ovl_0000(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x1e, 0, 2, 0x3f);
	push16(rSI);
	push16(rDI);
	rAX = 0x110;
	rBX = 0xa325;
	IC(8);
	CALLF(0x0110, 0x2d8e, 0x0013);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x8)), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_002f;
	rAX = 0x4;
	push16(rAX);
	IC(3);
	CALLF(0x0110, 0x1c5a, 0x0024);
	rCX = pop16();
	SET_BPW(0x8, rDX);
	SET_BPW(0x6, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rDX), 2, 0x3f);
	IC(5);
	if (cond(4))
		goto L_0049;
L_002f:;
	les_bx(0xa);
	rDX = ESW(0x2);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	les_bx(0x6);
	SET_ESW(0x2, rDX);
	wr16(LIN(sES, rBX), rAX);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_inc(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	IC(8);
L_0049:;
	IC(1);
	CALLF(0x0110, 0x2d82, 0x004e);
	rBX = rAX;
	sES = rDX;
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_add(rd16(A), 0x1, 0, 2, 0x1); wr16(A, (uint16_t)(r)); }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); uint32_t r = alu_add(rd16(A), 0x0, cpu.cf, 2, 0x3f); wr16(A, (uint16_t)(r)); }
	push16(BPW(-0x1e));
	IC(6);
	CALLF(0x0110, 0x2dfd, 0x0063);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(7);
	return retf();
}

/* 4f83:00e9: a runtime helper with malloc and free (calls crt_2d8e, crt_1c5a, crt_5902, crt_2d82, crt_2dfd, ovl_05c2) */
int rw_ovl_00e9(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x22, 0, 2, 0x3f);
	push16(rSI);
	push16(rDI);
	rAX = 0x110;
	rBX = 0xa397;
	IC(8);
	CALLF(0x0110, 0x2d8e, 0x00fc);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x8)), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0118;
	rAX = 0x4;
	push16(rAX);
	IC(3);
	CALLF(0x0110, 0x1c5a, 0x010d);
	rCX = pop16();
	SET_BPW(0x8, rDX);
	SET_BPW(0x6, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rDX), 2, 0x3f);
	IC(5);
	if (cond(4))
		goto L_018c;
L_0118:;
	rAX = 0xc;
	push16(rAX);
	IC(3);
	CALLF(0x0110, 0x1c5a, 0x0121);
	rCX = pop16();
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rDX), 2, 0x3f);
	IC(5);
	if (cond(4))
		goto L_017c;
	SET_BPW(-0x16, 0xe);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	push16(rAX);
	push16(rAX);
	push16(rAX);
	push16(rAX);
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0xc)), 2, 0x3f);
	IC(9);
	if (cond(4))
		goto L_014e;
	push16(BPW(0xc));
	push16(BPW(0xa));
	IC(3);
	CALLF(0x0110, 0x5902, 0x014a);
	rCX = pop16();
	rCX = pop16();
	IC(3);
	goto L_0150;
L_014e:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_0150:;
	push16(rAX);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(8);
	CALL_OWN(0x05c2, 0x0162);
	rSP = (uint16_t)alu_add(rSP, 0x12, 0, 2, 0x3f);
	IC(2);
	CALLF(0x0110, 0x2d82, 0x016a);
	rBX = rAX;
	sES = rDX;
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_sub(rd16(A), 0x1, 0, 2, 0x1); wr16(A, (uint16_t)(r)); }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); uint32_t r = alu_sub(rd16(A), 0x0, cpu.cf, 2, 0x3f); wr16(A, (uint16_t)(r)); }
	SET_BPW(-0x16, 0x6);
	IC(5);
L_017c:;
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	les_bx(0x6);
	SET_ESW(0x2, rDX);
	wr16(LIN(sES, rBX), rAX);
	IC(5);
L_018c:;
	IC(1);
	CALLF(0x0110, 0x2d82, 0x0191);
	rBX = rAX;
	sES = rDX;
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_add(rd16(A), 0x1, 0, 2, 0x1); wr16(A, (uint16_t)(r)); }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); uint32_t r = alu_add(rd16(A), 0x0, cpu.cf, 2, 0x3f); wr16(A, (uint16_t)(r)); }
	push16(BPW(-0x22));
	IC(6);
	CALLF(0x0110, 0x2dfd, 0x01a6);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(7);
	return retf();
}

/* 4f83:0305: a runtime helper with malloc and free (calls crt_2d8e, crt_2d82, crt_1639, crt_2dfd, 06a8) */
int rw_ovl_0305(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x1e, 0, 2, 0x3f);
	push16(rSI);
	push16(rDI);
	rAX = 0x110;
	rBX = 0xa450;
	IC(8);
	CALLF(0x0110, 0x2d8e, 0x0318);
	IC(1);
	CALLF(0x0110, 0x2d82, 0x031d);
	rBX = rAX;
	sES = rDX;
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_sub(rd16(A), 0x1, 0, 2, 0x1); wr16(A, (uint16_t)(r)); }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); uint32_t r = alu_sub(rd16(A), 0x0, cpu.cf, 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x8)), 2, 0x3f);
	IC(7);
	if (cond(4))
		goto L_037d;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_dec(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(6);
	if (cond(5))
		goto L_036a;
	IC(1);
	CALLF(0x0110, 0x2d82, 0x0347);
	rBX = rAX;
	sES = rDX;
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_add(rd16(A), 0x1, 0, 2, 0x1); wr16(A, (uint16_t)(r)); }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); uint32_t r = alu_add(rd16(A), 0x0, cpu.cf, 2, 0x3f); wr16(A, (uint16_t)(r)); }
	rAX = 0x3;
	push16(rAX);
	les_bx(0x6);
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	IC(12);
	CALL_OWN(0x06a8, 0x0367);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_036a:;
	{ uint32_t A = SSA(rBP + 0xa); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x1), 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_037d;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x0110, 0x1639, 0x037b);
	rCX = pop16();
	rCX = pop16();
	IC(2);
L_037d:;
	push16(BPW(-0x1e));
	IC(2);
	CALLF(0x0110, 0x2dfd, 0x0385);
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(5);
	return retf();
}

/* 4f83:05c2: a runtime helper with malloc and free (calls crt_1c5a, 0110:3340, 0110:60ef, crt_4d07, crt_2d82, ovl_0840) */
int rw_ovl_05c2(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x8)), 2, 0x3f);
	IC(7);
	if (cond(5))
		goto L_05e6;
	rAX = 0xc;
	push16(rAX);
	IC(3);
	CALLF(0x0110, 0x1c5a, 0x05d8);
	rCX = pop16();
	SET_BPW(0x8, rDX);
	SET_BPW(0x6, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rDX), 2, 0x3f);
	IC(5);
	if (cond(5))
		goto L_05e6;
	IC(1);
	goto L_068c;
L_05e6:;
	les_bx(0x6);
	wr16(LIN(sES, rBX), 0x1);
	SET_ESW(0xa, 0x0);
	rAX = BPW(0xe);
	rAX = (uint16_t)alu_add(rAX, BPW(0x14), 0, 2, 0x0);
	SET_ESW(0x6, rAX);
	rAX = ESW(0x6);
	rAX = (uint16_t)alu_add(rAX, BPW(0x16), 0, 2, 0x3f);
	push16(rAX);
	IC(12);
	CALL_OWN(0x0840, 0x060b);
	rCX = pop16();
	les_bx(0x6);
	SET_ESW(0x8, rAX);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	push16(rAX);
	IC(7);
	CALLF(0x0110, 0x3340, 0x061e);
	rCX = pop16();
	les_bx(0x6);
	SET_ESW(0x4, rDX);
	SET_ESW(0x2, rAX);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(ESW(0x4)), 2, 0x3f);
	IC(7);
	if (cond(5))
		goto L_0640;
	push16(sDS);
	rAX = 0xc294;
	push16(rAX);
	IC(4);
	CALLF(0x0110, 0x60ef, 0x063e);
	rCX = pop16();
	rCX = pop16();
	IC(2);
L_0640:;
	push16(a_[4] = BPW(0xe));
	push16(a_[3] = BPW(0xc));
	push16(a_[2] = BPW(0xa));
	les_bx(0x6);
	push16(a_[1] = ESW(0x4));
	push16(a_[0] = ESW(0x2));
	IC(7);
	LIB_CALL_PUSHED(L_MEMCPY, CALLF(0x0110, 0x4d07, 0x0659), 0x0659, lib_memcpy(FP(a_[1], a_[0]), FP(a_[3], a_[2]), a_[4]));
	push16(a_[4] = BPW(0x14));
	push16(a_[3] = BPW(0x12));
	push16(a_[2] = BPW(0x10));
	les_bx(0x6);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_add(rAX, BPW(0xe), 0, 2, 0x3f);
	push16(a_[1] = ESW(0x4));
	push16(a_[0] = rAX);
	IC(9);
	LIB_CALL_PUSHED(L_MEMCPY, CALLF(0x0110, 0x4d07, 0x0676), 0x0676, lib_memcpy(FP(a_[1], a_[0]), FP(a_[3], a_[2]), a_[4]));
	rSP = (uint16_t)alu_add(rSP, 0x14, 0, 2, 0x0);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = BPW(0xe);
	rAX = (uint16_t)alu_add(rAX, BPW(0x14), 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	wr8(LIN(sES, rBX), (uint8_t)(0x0));
	IC(7);
L_068c:;
	IC(1);
	CALLF(0x0110, 0x2d82, 0x0691);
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

/* 4f83:0840: a runtime helper with malloc and free (calls crt_2d8e, crt_2dfd) */
int rw_ovl_0840(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x20, 0, 2, 0x3f);
	push16(rSI);
	push16(rDI);
	rAX = 0x110;
	rBX = 0xa55e;
	IC(8);
	CALLF(0x0110, 0x2d8e, 0x0853);
	rAX = DGW(0xc97c);
	SET_BPW(-0x20, rAX);
	rCX = DGW(0xc97e);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x20), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rCX, 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	if (unlikely(alu_div(0, rCX, 2))) { IC(8); BAIL_RW(0x0868); }
	alu_mul1(1, rCX, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x20), 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(-0x1e));
	IC(14);
	CALLF(0x0110, 0x2dfd, 0x0878);
	rAX = pop16();
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(6);
	return retf();
}

/* 157a:000b: a settings file routine (calls crt_164f, 4025:000e, cfg_0470) */
int rw_cfg_000b(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0019);
	push16(DGW(0x0aa2));
	push16(DGW(0x0aa0));
	IC(3);
	CALLF(0x0110, 0x164f, 0x0026);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALLF(0x4025, 0x000e, 0x0034);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_DGW(0x0aa2, rDX);
	SET_DGW(0x0aa0, rAX);
	push16(DGW(0x0aa2));
	push16(DGW(0x0aa0));
	IC(8);
	CALL_OWN(0x0470, 0x004b);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_DGW(0x0aa8, rAX);
	rBP = pop16();
	IC(4);
	return retf();
}

/* 157a:0055: a settings file routine (calls crt_45a2) */
int rw_cfg_0055(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0063);
	rAX = DGW(0x0aa0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0x0aa2)), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0075;
	rAX = DGW(0x0aa4);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0x0aa6)), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0077;
L_0075:;
	rBP = pop16();
	IC(2);
	return retf();
L_0077:;
	(void)alu_sub(DGW(0x0aa8), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0080;
	rBP = pop16();
	IC(2);
	return retf();
L_0080:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(DGW(0x0aa2));
	push16(DGW(0x0aa0));
	IC(5);
	CALLF(0x0110, 0x45a2, 0x0093);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	SET_DGW(0x0aa6, rDX);
	SET_DGW(0x0aa4, rAX);
	rBP = pop16();
	IC(5);
	return retf();
}

/* 157a:009f: a settings file routine (calls crt_40d0) */
int rw_cfg_009f(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x00ad);
	rAX = DGW(0x0aa4);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0x0aa6)), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_00d2;
	push16(DGW(0x0aa6));
	push16(DGW(0x0aa4));
	IC(3);
	CALLF(0x0110, 0x40d0, 0x00c3);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_DGW(0x0aa6, 0x0);
	SET_DGW(0x0aa4, 0x0);
	IC(3);
L_00d2:;
	rBP = pop16();
	IC(2);
	return retf();
}

/* 157a:00d4: a settings file routine (calls crt_57de, crt_581d, crt_4261, cfg_0055, cfg_009f) */
int rw_cfg_00d4(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x8);
	STACK_CHECK(3, 0x00e3);
	wr8(DSA(0xcc9e), (uint8_t)(0x0));
	rAX = DGW(0x0aa4);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0x0aa6)), 2, 0x3f);
	IC(4);
	if (cond(5))
		goto L_00fc;
	push16(sDS);
	push16(0xaaa);
	IC(4);
	CALL_OWN(0x0055, 0x00f9);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_00fc:;
	rAX = DGW(0x0aa4);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0x0aa6)), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0108;
	IC(1);
	goto L_019f;
L_0108:;
	IC(1);
	goto L_0178;
L_010a:;
	rAL = (uint8_t)(rd8(DSA(0xcc9e)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	{ (void)alu_sub(rAX, 0x3b, 0, 2, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_0178;
	a_[2] = 0x3d;
	a_[1] = sDS;
	a_[0] = 0xcc9e;
	IC(4);
	LIB_CALL(3, L_STRCHR, CALLF(0x0110, 0x57de, 0x011e), 0x011e, lib_strchr(FP(a_[1], a_[0]), a_[2]));
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rDX), 2, 0x3f);
	IC(5);
	if (cond(4))
		goto L_0178;
	les_bx(-0x4);
	wr8(LIN(sES, rBX), (uint8_t)(0x0));
	a_[3] = sDS;
	a_[2] = 0xcc9e;
	a_[1] = BPW(0x8);
	a_[0] = BPW(0x6);
	IC(7);
	LIB_CALL(4, L_STRCMP, CALLF(0x0110, 0x581d, 0x0141), 0x0141, lib_strcmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0178;
	a_[2] = 0xa;
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	a_[1] = BPW(-0x2);
	a_[0] = rAX;
	IC(6);
	LIB_CALL(3, L_STRCHR, CALLF(0x0110, 0x57de, 0x0157), 0x0157, lib_strchr(FP(a_[1], a_[0]), a_[2]));
	SET_BPW(-0x6, rDX);
	SET_BPW(-0x8, rAX);
	rAX = BPW(-0x8);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0x6)), 2, 0x9);
	IC(6);
	if (cond(4))
		goto L_016f;
	les_bx(-0x8);
	wr8(LIN(sES, rBX), (uint8_t)(0x0));
	IC(2);
L_016f:;
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	leave();
	IC(5);
	return retf();
L_0178:;
	push16(DGW(0x0aa6));
	push16(DGW(0x0aa4));
	push16(0x80);
	push16(sDS);
	push16(0xcc9e);
	IC(6);
	CALLF(0x0110, 0x4261, 0x018c);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rDX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0196;
	IC(1);
	LOOP(0x010a);
	goto L_010a;
L_0196:;
	IC(2);
	CALL_OWN(0x009f, 0x019a);
	wr8(DSA(0xcc9e), (uint8_t)(0x0));
	IC(1);
L_019f:;
	rDX = sDS;
	rAX = 0xcc9e;
	leave();
	IC(4);
	return retf();
}

/* 157a:0470: a settings file routine (calls 0110:3f2f) */
int rw_cfg_0470(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x047e);
	push16(0);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALLF(0x0110, 0x3f2f, 0x048b);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0497;
	rAX = 0x1;
	IC(2);
	goto L_0499;
L_0497:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_0499:;
	rBP = pop16();
	IC(2);
	return retf();
}
