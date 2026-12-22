/*
 * Rewritten functions of the menu screens (2124, tools/names.txt "menus"): every one of its
 * functions that the recordings reach. See rewrite_impl.h for how they still work on
 * the simulated machine.
 *
 * The functions were drafted from the translated code by
 * tools/rw_from_gen.py (the same instructions, with the game's variables by
 * name and the original's jumps kept as labels named by its addresses) and
 * then read over. The original's names are unknown, so they keep their
 * addresses; "probably" marks a guess at the C library routine it is.
 */
#include "rewrite_impl.h"
#include "dg_names.h"
#include "hal.h"
#include "x87.h"

/* 2124:000e: menu helper (one call) */
int rw_menu_000e(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x001c);
	push16(BPW(0x6));
	IC(2);
	CALLF(0x4699, 0x0a1f, 0x0024);
	rCX = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 2124:0029: menu routine */
int rw_menu_0029(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	STACK_CHECK(6, 0x0039);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_007b;
L_003d:;
	rAX = (uint16_t)((uint16_t)(rSI + 0x0005));
	rDI = rAX;
	les_bx(0x6);
	rAX = ESW(0x20);
	alu_mul1(1, rDI, 2, 0x0);
	rBX = 0x18;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(7); BAIL_RW(0x004f); }
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x1e);
	alu_mul1(1, rDI, 2, 0x0);
	rBX = 0x18;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(14); BAIL_RW(0x005f); }
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x1c);
	alu_mul1(1, rDI, 2, 0x21);
	rBX = 0x18;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(21); BAIL_RW(0x006f); }
	push16(rAX);
	push16(rSI);
	IC(25);
	CALLF_PTR(0xef08, 0x0077);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_007b:;
	{ (void)alu_sub(rSI, 0x14, 0, 2, 0x3e); }
	IC(2);
	if (cond(12)) {
		LOOP(0x003d);
		goto L_003d;
	}
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_00c7;
L_0084:;
	rAX = 0x18;
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x1e);
	rDI = rAX;
	les_bx(0x6);
	rAX = ESW(0x20);
	alu_mul1(1, rDI, 2, 0x0);
	rBX = 0x18;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(8); BAIL_RW(0x0098); }
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x1e);
	alu_mul1(1, rDI, 2, 0x0);
	rBX = 0x18;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(15); BAIL_RW(0x00a8); }
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x1c);
	alu_mul1(1, rDI, 2, 0x21);
	rBX = 0x18;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(22); BAIL_RW(0x00b8); }
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0014));
	push16(rAX);
	IC(27);
	CALLF_PTR(0xef08, 0x00c3);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_00c7:;
	{ (void)alu_sub(rSI, 0x14, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0084);
		goto L_0084;
	}
	IC(1);
	goto L_00ce;
L_00ce:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 2124:00d2: menu screen */
int rw_menu_00d2(void)
{
	enter(0x8);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x00e3);
	SET_BPW(-0x2, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(3);
	goto L_010b;
L_00ec:;
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x3f);
	SET_BPW(-0x4, sDS);
	SET_BPW(-0x6, rAX);
	push16(rSI);
	push16(BPW(-0x4));
	push16(BPW(-0x6));
	IC(9);
	CALLF(0x2b26, 0x0320, 0x0107);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_010b:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x00ec);
		goto L_00ec;
	}
	IC(3);
	CALL_OWN(0x1a52, 0x0116);
	push16(sDS);
	push16(0xd568);
	IC(4);
	CALL_OWN(0x0029, 0x011e);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(0x28);
	push16(0xb4);
	IC(4);
	CALLF_PTR(0xef04, 0x012a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDI = 0xb4;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(4);
	goto L_0164;
L_0134:;
	rAX = rDI;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	push16(rAX);
	push16(DGW(0xef3a));
	rAX = (uint16_t)((uint16_t)(rSI + 0x0008));
	{ (void)alu_sub(rAX, DGW(0xef3e), 0, 2, 0x3f); }
	IC(7);
	if (cond(13))
		goto L_014a;
	rAX = (uint16_t)((uint16_t)(rSI + 0x0008));
	IC(2);
	goto L_014d;
L_014a:;
	rAX = DGW(0xef3e);
	IC(1);
L_014d:;
	push16(rAX);
	push16(0);
	push16(rSI);
	IC(4);
	CALLF_PTR(0xef14, 0x0155);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	{ (void)alu_sub(rDI, 0xdc, 0, 2, 0x30); }
	IC(3);
	if (cond(12))
		goto L_0161;
	rDI = 0xb4;
	IC(1);
L_0161:;
	rSI = (uint16_t)alu_add(rSI, 0x9, 0, 2, 0x0);
	IC(1);
L_0164:;
	{ (void)alu_sub(rSI, DGW(0xef3e), 0, 2, 0x3f); }
	IC(2);
	if (cond(14)) {
		LOOP(0x0134);
		goto L_0134;
	}
	SET_BPW(-0x2, 0x0);
	IC(2);
	goto L_018b;
L_0171:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(2);
	goto L_0186;
L_0175:;
	les_bx(-0x6);
	rBX = ESW(0xa0);
	rBX = (uint16_t)alu_imul(rBX, 0xc, 2, 0x0);
	wr8(LIN(sDS, (uint16_t)(rBX + rDI + 0xe2c8)), (uint8_t)(0x0));
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(5);
L_0186:;
	{ (void)alu_sub(rDI, 0x6, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0175);
		goto L_0175;
	}
L_018b:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffe));
	push16(rAX);
	IC(7);
	CALLF(0x2b26, 0x1606, 0x019a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x0171);
		goto L_0171;
	}
	SET_BPW(-0x2, 0x0);
	IC(2);
	goto L_0269;
L_01a9:;
	les_bx(-0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00a0)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_01c1;
	push16(BPW(-0x4));
	push16(BPW(-0x6));
	IC(4);
	CALL_OWN(0x0029, 0x01be);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_01c1:;
	rDX = BPW(-0x4);
	rAX = BPW(-0x6);
	SET_DGW(0x5184, rDX);
	SET_DGW(DG_CUR_TANK, rAX);
	les_bx(-0x6);
	rAX = DGW(0x67ae);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), rAX, 0, 2, 0x3f); }
	IC(9);
	if (cond(5))
		goto L_01e2;
	les_bx(-0x6);
	wr16(LIN(sES, rBX), 0x3);
	IC(2);
L_01e2:;
	IC(3);
	CALL_OWN(0x0cee, 0x01e7);
	(void)alu_sub(DGW(0x50f6), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_01f1;
	IC(1);
	goto L_02fa;
L_01f1:;
	IC(3);
	CALL_OWN(0x1bb4, 0x01f6);
	les_bx(-0x6);
	rBX = (uint16_t)(rd16(LIN(sES, rBX)));
	rBX = (uint16_t)alu_imul(rBX, 0x12, 2, 0x21);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6734))));
	SET_BPW(-0x8, rAX);
	x87_fild_m16(SSA(rBP - 0x8));
	x87_reg(6, 0xc9);
	IC(8);
	CALLF(0x0110, 0x14df, 0x0212);
	les_bx(-0x6);
	SET_ESW(0x2, rAX);
	les_bx(-0x6);
	rBX = (uint16_t)(rd16(LIN(sES, rBX)));
	rBX = (uint16_t)alu_imul(rBX, 0x12, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6736))));
	les_bx(-0x6);
	SET_ESW(0x4, rAX);
	les_bx(-0x6);
	rBX = (uint16_t)(rd16(LIN(sES, rBX)));
	rBX = (uint16_t)alu_imul(rBX, 0x12, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6738))));
	les_bx(-0x6);
	SET_ESW(0x6, rAX);
	les_bx(-0x6);
	rBX = (uint16_t)(rd16(LIN(sES, rBX)));
	rBX = (uint16_t)alu_imul(rBX, 0x12, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x673a))));
	les_bx(-0x6);
	SET_ESW(0x8, rAX);
	les_bx(-0x6);
	rBX = (uint16_t)(rd16(LIN(sES, rBX)));
	rBX = (uint16_t)alu_imul(rBX, 0x12, 2, 0x21);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x673c))));
	les_bx(-0x6);
	SET_ESW(0xa, rAX);
	IC(26);
L_0269:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffe));
	push16(rAX);
	IC(7);
	CALLF(0x2b26, 0x1606, 0x0278);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0282;
	IC(1);
	LOOP(0x01a9);
	goto L_01a9;
L_0282:;
	SET_BPW(-0x2, 0x0);
	IC(2);
	goto L_02bc;
L_0289:;
	IC(1);
	goto L_02a0;
L_028b:;
	IC(1);
	CALLF(0x27f4, 0x0004, 0x0290);
	push16(rDX);
	push16(rAX);
	push16(BPW(-0x4));
	push16(BPW(-0x6));
	IC(5);
	CALLF(0x2b26, 0x09bf, 0x029d);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_02a0:;
	les_bx(-0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0022)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_02bc;
	push16(BPW(-0x4));
	push16(BPW(-0x6));
	IC(5);
	CALL_OWN(0x1b47, 0x02b5);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x028b);
		goto L_028b;
	}
L_02bc:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffe));
	push16(rAX);
	IC(7);
	CALLF(0x2b26, 0x1606, 0x02cb);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(5)) {
		LOOP(0x0289);
		goto L_0289;
	}
	(void)alu_sub(DGW(DG_CFG_TEAM_MODE), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_02fa;
	push16(DGW(0xef24));
	push16(DGW(0xef3a));
	push16(DGW(0xef3e));
	push16(0);
	push16(0);
	IC(6);
	CALLF_PTR(0xef14, 0x02ed);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	IC(2);
	CALLF(0x3b5c, 0x0152, 0x02f5);
	IC(1);
	CALLF(0x3b5c, 0x0646, 0x02fa);
L_02fa:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 2124:02fe: menu helper with no calls */
int rw_menu_02fe(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x030c);
	rAX = DGW(0x5006);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 2124:0330: menu screen */
int rw_menu_0330(void)
{
	enter(0xf6);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0341);
	rAX = 0x2124;
	rBX = 0x322;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x034c);
	SET_BPW(-0xdc, 0x6);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xff36));
	push16(rAX);
	IC(5);
	CALLF(0x2b26, 0x0005, 0x035d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(DGW(0xef22));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x0369);
	rCX = pop16();
	push16(DGW(DG_CFG_MAXPLAYERS));
	push16(DGW(0x2402));
	push16(DGW(0x2400));
	push16(sDS);
	push16(0xe15e);
	IC(7);
	CALLF(0x0110, 0x5754, 0x037f);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x1);
	push16(sDS);
	push16(0xe15e);
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(0xa0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	push16(rAX);
	push16(DGW(0x21f6));
	push16(DGW(0x21f4));
	push16(sDS);
	push16(0x500e);
	push16(sDS);
	push16(0xe05e);
	IC(14);
	CALLF(0x0110, 0x5754, 0x03a6);
	rSP = (uint16_t)alu_add(rSP, 0x12, 0, 2, 0x3f);
	push16(sDS);
	push16(0xe05e);
	IC(4);
	CALLF(0x4699, 0x0b87, 0x03b2);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = rAX;
	push16(sDS);
	push16(0xe05e);
	les_bx(0x6);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x4);
	les_bx(0x6);
	rAX = (uint16_t)alu_sub(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x3f);
	push16(rAX);
	IC(18);
	CALLF(0x4699, 0x0684, 0x03e3);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	les_bx(0x6);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_add(rAX, DGW(0xd08a), 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, 0xfff6, 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_add(rAX, 0xf, 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x3f);
	push16(rAX);
	IC(18);
	CALLF(0x3ebb, 0x0180, 0x0417);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = DGW(0xd0ac);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_0431;
	{ (void)alu_sub(rAX, 0x1, 0, 2, 0x8); }
	IC(2);
	if (cond(4))
		goto L_0434;
	{ (void)alu_sub(rAX, 0x2, 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_042e;
	IC(1);
	goto L_053f;
L_042e:;
	IC(1);
	goto L_0541;
L_0431:;
	IC(1);
	goto L_0541;
L_0434:;
	(void)alu_sub(DGW(DG_CFG_DIE_COMMENTS), 0x1, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_043e;
	IC(1);
	goto L_053d;
L_043e:;
	push16(sDS);
	push16(0x5017);
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = DGW(0xd08e);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4a), 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xd08e);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x48);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfff8, 0, 2, 0x3f);
	push16(rAX);
	IC(23);
	CALLF(0x4699, 0x0684, 0x0481);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(3);
	goto L_0535;
L_0489:;
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = DGW(0xd08e);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4a), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfff2, 0, 2, 0x0);
	SET_BPW(-0xec, rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd08e))));
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x48);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x0);
	SET_BPW(-0xea, rAX);
	rAX = BPW(-0xec);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0xea);
	rAX = (uint16_t)alu_add(rAX, 0xd, 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(-0xec));
	push16(BPW(-0xea));
	IC(31);
	CALLF(0x3ebb, 0x0180, 0x04ed);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(DGW(0xef2c));
	rAX = BPW(-0xec);
	rAX = (uint16_t)alu_add(rAX, 0xb, 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0xea);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x1);
	push16(rAX);
	rAX = BPW(-0xec);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0xea);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	push16(rAX);
	IC(15);
	CALLF_PTR(0xef14, 0x0514);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	push16(DGW(0xef26));
	push16(rSI);
	rAX = BPW(-0xec);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0xea);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x3f);
	push16(rAX);
	IC(10);
	CALLF(0x2081, 0x0210, 0x0531);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_0535:;
	{ (void)alu_sub(rSI, 0x6, 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_053d;
	IC(1);
	LOOP(0x0489);
	goto L_0489;
L_053d:;
	IC(1);
	goto L_0541;
L_053f:;
	IC(1);
	goto L_0541;
L_0541:;
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xff36));
	push16(rAX);
	IC(6);
	CALLF(0x2b26, 0x0146, 0x0554);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = DGW(0x50e2);
	SET_BPW(-0xee, rAX);
	SET_DGW(0x50e2, 0x0);
	push16(0x2d);
	push16(0x1);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xff36));
	push16(rAX);
	IC(10);
	CALLF(0x2b26, 0x135d, 0x0573);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = BPW(-0xee);
	SET_DGW(0x50e2, rAX);
	push16(sDS);
	push16(0x501a);
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = DGW(0xd09a);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4a), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xf, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xd09a);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x48);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfff8, 0, 2, 0x3f);
	push16(rAX);
	IC(26);
	CALLF(0x4699, 0x0684, 0x05c2);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	les_bx_ds(DG_CUR_TANK);
	push16(ESW(TANK_BLUE));
	les_bx_ds(DG_CUR_TANK);
	push16(ESW(TANK_GREEN));
	les_bx_ds(DG_CUR_TANK);
	push16(ESW(TANK_RED));
	push16(0xa4);
	IC(9);
	CALLF(0x467b, 0x0005, 0x05e5);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(3);
	goto L_0725;
L_05ed:;
	rAX = DGW(0xd09a);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001e)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rDI = rAX;
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = DGW(0xd09a);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4a), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xb, 0, 2, 0x0);
	SET_BPW(-0xf2, rAX);
	rAX = BPW(-0xf2);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x0);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0x0007));
	push16(rAX);
	rAX = BPW(-0xf2);
	rAX = (uint16_t)alu_add(rAX, 0xfff4, 0, 2, 0x3f);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0xfffa));
	push16(rAX);
	IC(34);
	CALLF(0x3ebb, 0x0180, 0x0650);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = DGW(0xd09a);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001e)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0x67ae);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x1, 0, 2, 0x8); }
	IC(13);
	if (cond(5))
		goto L_067b;
	push16(DGW(0xef2c));
	IC(2);
	goto L_067f;
L_067b:;
	push16(DGW(0xef24));
	IC(1);
L_067f:;
	rAX = BPW(-0xf2);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0x0006));
	push16(rAX);
	rAX = BPW(-0xf2);
	rAX = (uint16_t)alu_add(rAX, 0xfff5, 0, 2, 0x3f);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0xfffb));
	push16(rAX);
	IC(11);
	CALLF_PTR(0xef14, 0x0699);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	SET_BPW(-0xbc, rDI);
	rAX = BPW(-0xf2);
	SET_BPW(-0xba, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	SET_BPW(-0xb6, rAX);
	SET_BPW(-0xb8, rAX);
	SET_BPW(-0xca, rSI);
	IC(11);
	CALL_OWN(0x1bb4, 0x06bb);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x12, 2, 0x21);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6734))));
	SET_BPW(-0xf0, rAX);
	x87_fild_m16(SSA(rBP - 0xf0));
	x87_reg(6, 0xc9);
	IC(7);
	GAME_STACK_PUSHED(0x06d5); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	SET_BPW(-0xc8, rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x12, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6736))));
	SET_BPW(-0xc6, rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x12, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6738))));
	SET_BPW(-0xc4, rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x12, 2, 0x21);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x673a))));
	SET_BPW(-0xc2, rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xff36));
	push16(rAX);
	IC(17);
	CALLF(0x3a22, 0x021f, 0x070b);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(0xa4);
	push16(BPW(-0xf2));
	push16(rDI);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xff36));
	push16(rAX);
	IC(8);
	CALLF(0x3ae4, 0x0007, 0x0721);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_0725:;
	{ (void)alu_sub(rSI, DGW(0x67ae), 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_072e;
	IC(1);
	LOOP(0x05ed);
	goto L_05ed;
L_072e:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0839;
L_0733:;
	rAX = DGW(0xd09c);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001e)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rDI = rAX;
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = DGW(0xd09c);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4a), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x0);
	SET_BPW(-0xf2, rAX);
	rAX = BPW(-0xf2);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x0);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0x0007));
	push16(rAX);
	rAX = BPW(-0xf2);
	rAX = (uint16_t)alu_add(rAX, 0xfff4, 0, 2, 0x3f);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0xfff9));
	push16(rAX);
	IC(34);
	CALLF(0x3ebb, 0x0180, 0x0796);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = DGW(0xd09c);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001e)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)((uint16_t)(rSI + 0x0002));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	SET_BPW(-0xf4, rAX);
	(void)alu_sub(BPW(-0xf4), 0x0, 0, 2, 0x8);
	IC(14);
	if (cond(4))
		goto L_07c6;
	rAX = DGW(0xef2c);
	IC(2);
	goto L_07c9;
L_07c6:;
	rAX = DGW(0xef24);
	IC(1);
L_07c9:;
	push16(rAX);
	rAX = BPW(-0xf2);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0x0006));
	push16(rAX);
	rAX = BPW(-0xf2);
	rAX = (uint16_t)alu_add(rAX, 0xfff5, 0, 2, 0x3f);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0xfffa));
	push16(rAX);
	IC(12);
	CALLF_PTR(0xef14, 0x07e4);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	(void)alu_sub(BPW(-0xf4), 0x0, 0, 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_07f3;
	rAX = DGW(0xef26);
	IC(2);
	goto L_07f6;
L_07f3:;
	rAX = DGW(0xef2c);
	IC(1);
L_07f6:;
	SET_BPW(-0xf6, rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(4);
	if (cond(4))
		goto L_080c;
	{ (void)alu_sub(rAX, 0x1, 0, 2, 0x8); }
	IC(2);
	if (cond(4))
		goto L_0814;
	{ (void)alu_sub(rAX, 0x2, 0, 2, 0x8); }
	IC(2);
	if (cond(4))
		goto L_081c;
	IC(1);
	goto L_0838;
L_080c:;
	push16(BPW(-0xf6));
	push16(0xb);
	IC(3);
	goto L_0822;
L_0814:;
	push16(BPW(-0xf6));
	push16(0xa);
	IC(3);
	goto L_0822;
L_081c:;
	push16(BPW(-0xf6));
	push16(0x9);
	IC(2);
L_0822:;
	rAX = BPW(-0xf2);
	rAX = (uint16_t)alu_add(rAX, 0xfff6, 0, 2, 0x3f);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0xfffb));
	push16(rAX);
	IC(6);
	CALLF(0x2081, 0x0210, 0x0833);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(2);
	goto L_0838;
L_0838:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0839:;
	{ (void)alu_sub(rSI, 0x2, 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_0841;
	IC(1);
	LOOP(0x0733);
	goto L_0733;
L_0841:;
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xff36));
	push16(rAX);
	IC(5);
	CALLF(0x2b26, 0x00a3, 0x084e);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rDX = BPW(-0xe8);
	wrs16(LIN(sSS, 0x0014), rDX);
	IC(4);
	goto L_085c;
L_085c:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 2124:0860: menu helper (one call) */
int rw_menu_0860(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x086e);
	{ uint32_t A = DSA(0x5008); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = DGW(0x5008);
	{ (void)alu_sub(rAX, 0x64, 0, 2, 0x3f); }
	IC(4);
	if (cond(15))
		goto L_0881;
	(void)alu_sub(DGW(0x6e42), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0893;
L_0881:;
	push16(0x28);
	push16(0xb4);
	IC(3);
	CALLF_PTR(0xef04, 0x088a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_DGW(0x5008, 0x0);
	IC(2);
L_0893:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 2124:08d8: menu helper with no calls */
int rw_menu_08d8(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x08e6);
	(void)alu_sub(DGW(0x5198), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_08f2;
	rAX = 0x1;
	rBP = pop16();
	IC(3);
	return retf();
L_08f2:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 2124:08f8: menu routine */
int rw_menu_08f8(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x2);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0909);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	rAX = DGW(0xd09c);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	{ (void)alu_sub(rAX, DGW(0xd0ac), 0, 2, 0x8); }
	IC(9);
	if (cond(5))
		goto L_0927;
	IC(1);
	goto L_0ba0;
L_0927:;
	rAX = DGW(0xd0ac);
	SET_BPW(-0x2, rAX);
	rAX = DGW(0xd09c);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	SET_DGW(0xd0ac, rAX);
	rBX = DGW(0xd0ac);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rDX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd0a2))));
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd0a0))));
	SET_BPW(0x8, rDX);
	SET_BPW(0x6, rAX);
	rBX = BPW(-0x2);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xd0a0)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	les_bx(0x6);
	wr16(LIN(sES, rBX), rAX);
	rBX = BPW(-0x2);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xd0a0)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4);
	les_bx(0x6);
	SET_ESW(0x4, rAX);
	rBX = BPW(-0x2);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xd0a0)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x2);
	les_bx(0x6);
	SET_ESW(0x2, rAX);
	rBX = BPW(-0x2);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x3f);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xd0a0)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x6);
	les_bx(0x6);
	SET_ESW(0x6, rAX);
	IC(41);
	CALL_OWN(0x08d8, 0x09ae);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_09b5;
	IC(1);
	goto L_0b0c;
L_09b5:;
	(void)alu_sub(DGW(0xd0ac), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_0a08;
	rAX = DGW(0xd09a);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001e)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0x67ae);
	rAX = (uint16_t)alu_add(rAX, DGW(0x67ae), 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(13);
	if (cond(5))
		goto L_0a05;
	rAX = DGW(0xd09a);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001e)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0x67ae);
	rAX = (uint16_t)alu_add(rAX, DGW(0x67ae), 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	wr16(LIN(sES, rBX), 0x1);
	IC(12);
L_0a05:;
	IC(1);
	goto L_0b0c;
L_0a08:;
	(void)alu_sub(DGW(0xd0ac), 0x1, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_0a12;
	IC(1);
	goto L_0b0c;
L_0a12:;
	rAX = DGW(0xd09a);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001e)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0x67ae);
	rAX = (uint16_t)alu_add(rAX, DGW(0x67ae), 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x1, 0, 2, 0x8); }
	IC(13);
	if (cond(4))
		goto L_0a3a;
	IC(1);
	goto L_0b0c;
L_0a3a:;
	rAX = DGW(0xd09a);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001e)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0x67ae);
	rAX = (uint16_t)alu_add(rAX, DGW(0x67ae), 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	wr16(LIN(sES, rBX), 0x0);
	rAX = DGW(0xd09a);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0x67ae);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x000e)); (void)alu_sub(rd16(A), rAX, 0, 2, 0x8); }
	IC(21);
	if (cond(4))
		goto L_0a7a;
	IC(1);
	goto L_0b0c;
L_0a7a:;
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_0af3;
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = DGW(0xd09a);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4e), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfff9, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xd09a);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001e)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0x67ae);
	rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xd09a);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001e)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0x67ae);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x3f);
	push16(rAX);
	IC(39);
	CALLF(0x4029, 0x3fb1, 0x0af0);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_0af3:;
	rAX = DGW(0xd09a);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0x67ae);
	rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x0);
	SET_ESW(0xe, rAX);
	IC(8);
L_0b0c:;
	push16(DGW(0xef28));
	les_bx(0x6);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_add(rAX, DGW(0xd08a), 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, 0xfff5, 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_add(rAX, 0xe, 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, 0xb, 0, 2, 0x3f);
	push16(rAX);
	IC(19);
	CALLF_PTR(0xef14, 0x0b41);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALLF(0x4029, 0x466b, 0x0b4f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALL_OWN(0x0330, 0x0b5c);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(3);
	goto L_0b97;
L_0b63:;
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	IC(6);
	{ uint32_t a_ = LIN(sES, (uint16_t)(rBX + 0x4)); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x0b75); }
	rDX = rSI;
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x2, rAX);
	push16(rSI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(10);
	CALLF(0x4029, 0x1951, 0x0b93);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_0b97:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0008)); (void)alu_sub(rd16(A), rSI, 0, 2, 0x38); }
	IC(3);
	if (cond(15)) {
		LOOP(0x0b63);
		goto L_0b63;
	}
L_0ba0:;
	rAX = DGW(0xd0ac);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_0bb3;
	{ (void)alu_sub(rAX, 0x1, 0, 2, 0x8); }
	IC(2);
	if (cond(4))
		goto L_0bb5;
	{ (void)alu_sub(rAX, 0x2, 0, 2, 0x8); }
	IC(2);
	if (cond(4))
		goto L_0bec;
	IC(1);
	goto L_0bf1;
L_0bb3:;
	IC(1);
	goto L_0bec;
L_0bb5:;
	rAX = DGW(0xd09e);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	a_[1] = ESW(0x18);
	a_[0] = ESW(0x16);
	IC(8);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x0bd1), 0x0bd1, lib_strlen(FP(a_[1], a_[0])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x9);
	IC(3);
	if (cond(6))
		goto L_0bea;
	(void)alu_sub(DGW(DG_CFG_DIE_COMMENTS), 0x1, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0be7;
	IC(2);
	CALL_OWN(0x0899, 0x0be3);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_0bea;
L_0be7:;
	rDI = 0x1;
	IC(1);
L_0bea:;
	IC(1);
	goto L_0bf1;
L_0bec:;
	rDI = 0x1;
	IC(2);
	goto L_0bf1;
L_0bf1:;
	{ (void)alu_sub(rDI, DGW(0x5006), 0, 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_0c09;
	SET_DGW(0x5006, rDI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALLF(0x4029, 0x37bc, 0x0c06);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_0c09:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_0c0d;
L_0c0d:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 2124:0ca5: menu routine */
int rw_menu_0ca5(void)
{
	enter(0x2);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0cb6);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(3);
	goto L_0ce1;
L_0cbc:;
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	IC(7);
	CALLF(0x4699, 0x0b87, 0x0cd2);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	(void)alu_sub(BPW(-0x2), rDI, 0, 2, 0x38);
	IC(4);
	if (cond(14))
		goto L_0ce0;
	rDI = BPW(-0x2);
	IC(1);
L_0ce0:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0ce1:;
	{ (void)alu_sub(rSI, BPW(0xa), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0cbc);
		goto L_0cbc;
	}
	rAX = rDI;
	IC(2);
	goto L_0cea;
L_0cea:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 2124:0cee: menu screen with a background (hal.c for the bigger pieces) */
int rw_menu_0cee(void)
{
	enter(0xc);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0cff);
	SET_DGW(0xd08a, 0x49);
	(void)alu_sub(DGW(0x500a), 0x0, 0, 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_0d14;
	SET_DGW(0x5006, 0x1);
	IC(2);
	goto L_0d1a;
L_0d14:;
	SET_DGW(0x5006, 0x0);
	IC(1);
L_0d1a:;
	rAX = DGW(0x500a);
	SET_DGW(0xd0ac, rAX);
	SET_BPW(-0x2, 0x0);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(6);
	goto L_0d98;
L_0d2b:;
	push16(rSI);
	IC(4);
	CALL_OWN(0x14cb, 0x0d31);
	rCX = pop16();
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xd0a2)), rDX);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xd0a0)), rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rDX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd0a2))));
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd0a0))));
	SET_BPW(-0xa, rDX);
	SET_BPW(-0xc, rAX);
	les_bx(-0xc);
	SET_ESW(0xc, 0x1);
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xd0a0)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4);
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xd0a0)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_sub(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(-0x2), 0, 2, 0x38); }
	IC(23);
	if (cond(14))
		goto L_0d97;
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xd0a0)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4);
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xd0a0)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_sub(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	rDI = rSI;
	IC(10);
L_0d97:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0d98:;
	{ (void)alu_sub(rSI, 0x2, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0d2b);
		goto L_0d2b;
	}
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0dc4;
L_0da1:;
	rBX = rDI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd0a2)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd0a0)))));
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd0a2)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd0a0)))));
	IC(9);
	CALLF(0x4029, 0x3781, 0x0dc0);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_0dc4:;
	{ (void)alu_sub(rSI, 0x2, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0da1);
		goto L_0da1;
	}
	push16(DGW(0xd09a));
	push16(DGW(0xd0a2));
	push16(DGW(0xd0a0));
	IC(4);
	CALLF(0x4029, 0x3d91, 0x0dda);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rAX = DGW(0xd09c);
	SET_BPW(-0x6, rAX);
	rAX = DGW(0xd088);
	SET_BPW(-0x4, rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	push16(DGW(0xd0a2));
	push16(DGW(0xd0a0));
	IC(12);
	CALLF(0x4029, 0x4808, 0x0dfd);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_DIE_COMMENTS), 0x1, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0e1d;
	push16(0x6);
	push16(sDS);
	push16(0xd08e);
	push16(DGW(0xd0a6));
	push16(DGW(0xd0a4));
	IC(6);
	CALLF(0x4029, 0x4808, 0x0e1a);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	IC(1);
L_0e1d:;
	(void)alu_sub(DGW(0xd0ac), 0x1, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0e3e;
	rAX = DGW(0xd09e);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx_ds(0xd0a4);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0xc));
	IC(7);
	CALLF(0x4029, 0x4d6a, 0x0e3d);
	rCX = pop16();
	IC(1);
L_0e3e:;
	push16(0x1);
	IC(2);
	CALLF(0x22f6, 0x0039, 0x0e45);
	rCX = pop16();
	SET_BPW(-0x8, rAX);
	push16(0);
	rBX = DGW(0xd0ac);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd0a2)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd0a0)))));
	IC(8);
	CALLF(0x4029, 0x045d, 0x0e5f);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(BPW(-0x8));
	IC(3);
	CALLF(0x22f6, 0x0039, 0x0e6a);
	rCX = pop16();
	les_bx_ds(0xd0a0);
	rAX = ESW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0xfffd, 0, 2, 0x0);
	push16(rAX);
	les_bx_ds(0xd0a0);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, 0xfffd, 0, 2, 0x0);
	push16(rAX);
	les_bx_ds(0xd0a0);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_add(rAX, 0x3, 0, 2, 0x0);
	push16(rAX);
	les_bx_ds(0xd0a0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, 0x3, 0, 2, 0x3f);
	push16(rAX);
	IC(17);
	if (unlikely(hal_on) && hal_run(HAL_big_setup_bg))
		return 1;
	IC(1);
	CALLF(0x1a27, 0x000b, 0x0e9f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = DGW(0xd0ac);
	SET_DGW(0x500a, rAX);
	(void)alu_sub(DGW(0xd0ac), 0x0, 0, 2, 0x8);
	IC(5);
	if (cond(4))
		goto L_0eb2;
	IC(1);
	goto L_0f65;
L_0eb2:;
	rAX = DGW(0xd08c);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx_ds(0xd0a0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(0x22, rAX);
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0022)); (void)alu_sub(rd16(A), 0x8, 0, 2, 0x3f); }
	IC(12);
	if (cond(5))
		goto L_0ef7;
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(0x24, 0xfffe);
	push16(0x7);
	IC(4);
	CALLF(0x2d09, 0x048b, 0x0eeb);
	rCX = pop16();
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(0x22, rAX);
	IC(5);
	goto L_0f08;
L_0ef7:;
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(0x22);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(0x24, rAX);
	IC(5);
L_0f08:;
	rAX = DGW(0xd09e);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx_ds(0xd0a4);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0016)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd8(A), 0x0, 0, 1, 0x3f); }
	IC(8);
	if (cond(4))
		goto L_0f3c;
	rAX = DGW(0xd09e);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx_ds(0xd0a4);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x18));
	push16(ESW(0x16));
	IC(8);
	goto L_0f43;
L_0f3c:;
	IC(1);
	CALLF(0x27f4, 0x0004, 0x0f41);
	push16(rDX);
	push16(rAX);
	IC(2);
L_0f43:;
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(3);
	CALLF(0x2b26, 0x09bf, 0x0f50);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(0xb0, 0x0);
	SET_ESW(0xae, 0x0);
	IC(4);
L_0f65:;
	(void)alu_sub(DGW(0xd0ac), 0x1, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_0fd8;
	rAX = DGW(0xd09e);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx_ds(0xd0a4);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x18));
	push16(ESW(0x16));
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(10);
	CALLF(0x2b26, 0x09bf, 0x0f91);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	les_bx_ds(DG_CUR_TANK);
	SET_ESW(0x22, 0x0);
	(void)alu_sub(DGW(DG_CFG_DIE_COMMENTS), 0x1, 0, 2, 0x8);
	IC(5);
	if (cond(5))
		goto L_0fd8;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0fd3;
L_0fa9:;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd08e))));
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx_ds(0xd0a4);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x000e))));
	les_bx_ds(DG_CUR_TANK);
	rBX = ESW(0xa0);
	rBX = (uint16_t)alu_imul(rBX, 0xc, 2, 0x0);
	wr8(LIN(sDS, (uint16_t)(rBX + rSI + 0xe2c8)), (uint8_t)(rAL));
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(13);
L_0fd3:;
	{ (void)alu_sub(rSI, 0x6, 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0fa9);
		goto L_0fa9;
	}
L_0fd8:;
	(void)alu_sub(DGW(0xd0ac), 0x2, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_1004;
	rAX = DGW(0xd09a);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx_ds(0xd0a0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	les_bx_ds(DG_CUR_TANK);
	wr16(LIN(sES, rBX), rAX);
	les_bx_ds(DG_CUR_TANK);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	SET_DGW(0x4fe0, rAX);
	IC(11);
L_1004:;
	rAX = DGW(0xd09c);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx_ds(0xd0a0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	SET_DGW(0x4fe2, rAX);
	(void)alu_sub(DGW(0xd0ac), 0x0, 0, 2, 0x8);
	IC(9);
	if (cond(5))
		goto L_1039;
	rAX = DGW(0xd08c);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx_ds(0xd0a0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	SET_DGW(0x4fe4, rAX);
	IC(7);
L_1039:;
	rAX = DGW(0xd09c);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx_ds(0xd0a0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x20));
	push16(ESW(0x1e));
	IC(8);
	CALLF(0x0110, 0x164f, 0x1056);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = DGW(0xd09a);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx_ds(0xd0a0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x20));
	push16(ESW(0x1e));
	IC(9);
	CALLF(0x0110, 0x164f, 0x1076);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = DGW(0xd08c);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx_ds(0xd0a0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x20));
	push16(ESW(0x1e));
	IC(9);
	CALLF(0x0110, 0x164f, 0x1096);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(DGW(0xd0a2));
	push16(DGW(0xd0a0));
	IC(4);
	CALLF(0x4029, 0x024c, 0x10a6);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(DGW(0xd0a6));
	push16(DGW(0xd0a4));
	IC(4);
	CALLF(0x4029, 0x024c, 0x10b6);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(5);
	return retf();
}

/* 2124:14cb: menu screen */
int rw_menu_14cb(void)
{
	enter(0x1e);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x14dc);
	push16(0);
	push16(0);
	push16(0);
	push16(0);
	IC(5);
	CALLF(0x4029, 0x00e2, 0x14e9);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_BPW(-0xc, rDX);
	SET_BPW(-0xe, rAX);
	les_bx(-0xe);
	SET_ESW(0x1a, 0x2124);
	SET_ESW(0x18, 0x8f8);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_BPW(-0x10, rDX);
	SET_BPW(-0x12, rAX);
	les_bx(-0x12);
	SET_ESW(0xa, 0x1);
	(void)alu_sub(BPW(0x6), 0x0, 0, 2, 0x3f);
	IC(18);
	if (cond(4))
		goto L_152b;
	IC(1);
	goto L_15c7;
L_152b:;
	push16(0xc);
	IC(2);
	CALLF(0x0110, 0x1e97, 0x1532);
	rCX = pop16();
	SET_BPW(-0x6, rDX);
	SET_BPW(-0x8, rAX);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(5);
	goto L_1561;
L_153d:;
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x19, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x0);
	rDX = rDI;
	rDX = (uint16_t)alu_add(rDX, rDX, 0, 2, 0x0);
	les_bx(-0x8);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	wr16(LIN(sES, rBX), rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0x0002));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	wr16(LIN(sES, rBX), 0x1);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(14);
L_1561:;
	{ (void)alu_sub(rDI, 0x2, 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x153d);
		goto L_153d;
	}
	push16(sDS);
	push16(0x501d);
	push16(DGW(0x4fe2));
	push16(0x4029);
	push16(0x17d0);
	rAX = DGW(0xd08a);
	rAX = (uint16_t)alu_add(rAX, 0x37, 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(-0x6));
	push16(BPW(-0x8));
	push16(0x2);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(14);
	CALLF(0x4029, 0x3dfa, 0x158e);
	rSP = (uint16_t)alu_add(rSP, 0x16, 0, 2, 0x0);
	SET_DGW(0xd09c, rAX);
	rAX = DGW(0xd09c);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-0x4);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x004a)); uint32_t r = alu_sub(rd16(A), 0x11, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	(void)alu_sub(DGW(0x500c), 0x0, 0, 2, 0x8);
	IC(10);
	if (cond(4))
		goto L_15c5;
	rAX = DGW(0xd09c);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-0x4);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd0ac);
	SET_ESW(0xe, rAX);
	IC(7);
L_15c5:;
	IC(1);
	goto L_15e1;
L_15c7:;
	push16(DGW(0xd09c));
	push16(DGW(0xd0a2));
	push16(DGW(0xd0a0));
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(6);
	CALLF(0x4029, 0x4695, 0x15de);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	IC(1);
L_15e1:;
	(void)alu_sub(BPW(0x6), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_161d;
	push16(0x4029);
	push16(0x5c8d);
	push16(0x1);
	push16(0x2124);
	push16(0x2fe);
	push16(DGW(0x227a));
	push16(DGW(0x2278));
	push16(0xffff);
	push16(0xffff);
	rAX = DGW(0xd08a);
	rAX = (uint16_t)alu_add(rAX, 0x2f, 0, 2, 0x3f);
	push16(rAX);
	push16(0x64);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(16);
	CALLF(0x4029, 0x2a9b, 0x1615);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x3f);
	SET_DGW(0xd088, rAX);
	IC(3);
	goto L_1637;
L_161d:;
	push16(DGW(0xd088));
	push16(DGW(0xd0a2));
	push16(DGW(0xd0a0));
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(6);
	CALLF(0x4029, 0x4695, 0x1634);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	IC(1);
L_1637:;
	push16(0x4029);
	push16(0x5c8d);
	push16(DGW(0xd088));
	push16(0x2124);
	push16(0x2fe);
	push16(0xd);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(9);
	CALLF(0x4029, 0x2862, 0x1654);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(0x4029);
	push16(0x5c8d);
	push16(DGW(0xd09c));
	push16(0x4029);
	push16(0x17d0);
	push16(0x9);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(10);
	CALLF(0x4029, 0x2862, 0x1674);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x0);
	(void)alu_sub(BPW(0x6), 0x2, 0, 2, 0x30);
	IC(3);
	if (cond(12))
		goto L_1680;
	IC(1);
	goto L_177a;
L_1680:;
	(void)alu_sub(BPW(0x6), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_1689;
	IC(1);
	goto L_1760;
L_1689:;
	rAX = DGW(0x67ae);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	push16(rAX);
	IC(5);
	CALLF(0x0110, 0x1e97, 0x1696);
	rCX = pop16();
	SET_BPW(-0x6, rDX);
	SET_BPW(-0x8, rAX);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(5);
	goto L_16f1;
L_16a1:;
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x19, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x0);
	rDX = rDI;
	rDX = (uint16_t)alu_add(rDX, rDX, 0, 2, 0x0);
	les_bx(-0x8);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	wr16(LIN(sES, rBX), rAX);
	rAX = DGW(0x67ae);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	{ (void)alu_sub(rAX, rDI, 0, 2, 0x8); }
	IC(12);
	if (cond(5))
		goto L_16df;
	(void)alu_sub(DGW(0xd0ac), 0x1, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_16df;
	IC(2);
	CALL_OWN(0x08d8, 0x16c8);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_16df;
	rAX = DGW(0x67ae);
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	wr16(LIN(sES, rBX), 0x0);
	IC(7);
	goto L_16f0;
L_16df:;
	rAX = DGW(0x67ae);
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	wr16(LIN(sES, rBX), 0x1);
	IC(6);
L_16f0:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(1);
L_16f1:;
	{ (void)alu_sub(rDI, DGW(0x67ae), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x16a1);
		goto L_16a1;
	}
	push16(sDS);
	push16(0x501e);
	push16(DGW(0x4fe0));
	push16(0x4029);
	push16(0x17d0);
	rAX = DGW(0xd08a);
	rAX = (uint16_t)alu_add(rAX, 0x1b, 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(-0x6));
	push16(BPW(-0x8));
	push16(DGW(0x67ae));
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(14);
	CALLF(0x4029, 0x3dfa, 0x1721);
	rSP = (uint16_t)alu_add(rSP, 0x16, 0, 2, 0x0);
	SET_DGW(0xd09a, rAX);
	rAX = DGW(0xd09a);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-0x4);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x004a)); uint32_t r = alu_sub(rd16(A), 0x10, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	(void)alu_sub(DGW(0x500c), 0x0, 0, 2, 0x8);
	IC(10);
	if (cond(4))
		goto L_175e;
	rAX = DGW(0xd09a);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-0x4);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(sES);
	{ uint32_t A = DSA(DG_CUR_TANK); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rAX = (uint16_t)(rd16(LIN(sES, rSI)));
	sES = pop16();
	SET_ESW(0xe, rAX);
	IC(10);
L_175e:;
	IC(1);
	goto L_177a;
L_1760:;
	push16(DGW(0xd09a));
	push16(DGW(0xd0a2));
	push16(DGW(0xd0a0));
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(6);
	CALLF(0x4029, 0x4695, 0x1777);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	IC(1);
L_177a:;
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_1794;
	{ (void)alu_sub(rAX, 0x1, 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_1789;
	IC(1);
	goto L_188a;
L_1789:;
	{ (void)alu_sub(rAX, 0x2, 0, 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_1791;
	IC(1);
	goto L_1964;
L_1791:;
	IC(1);
	goto L_1966;
L_1794:;
	push16(0x8);
	push16(sDS);
	push16(0x4fe6);
	IC(5);
	CALL_OWN(0x0ca5, 0x179e);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x3f);
	SET_BPW(-0xa, rAX);
	push16(0x20);
	IC(5);
	CALLF(0x0110, 0x1e97, 0x17ae);
	rCX = pop16();
	SET_BPW(-0x6, rDX);
	SET_BPW(-0x8, rAX);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(5);
	goto L_17f3;
L_17b9:;
	rAX = rDI;
	rBX = 0x3;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(3); BAIL_RW(0x17bf); }
	alu_mul1(1, BPW(-0xa), 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x14, 0, 2, 0x0);
	rDX = rDI;
	rDX = (uint16_t)alu_add(rDX, rDX, 0, 2, 0x0);
	rDX = (uint16_t)alu_add(rDX, rDX, 0, 2, 0x0);
	les_bx(-0x8);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	wr16(LIN(sES, rBX), rAX);
	rAX = rDI;
	rBX = 0x3;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(15); BAIL_RW(0x17db); }
	rDX = (uint16_t)alu_imul(rDX, 0xf, 2, 0x0);
	rDX = (uint16_t)alu_add(rDX, 0x14, 0, 2, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	wr16(LIN(sES, rBX), rDX);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(26);
L_17f3:;
	{ (void)alu_sub(rDI, 0x8, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x17b9);
		goto L_17b9;
	}
	push16(DGW(0x4fe4));
	push16(0x4029);
	push16(0x17d0);
	push16(sDS);
	push16(0x4fe6);
	push16(BPW(-0x6));
	push16(BPW(-0x8));
	push16(0x8);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(11);
	CALLF(0x4029, 0x3a81, 0x1819);
	rSP = (uint16_t)alu_add(rSP, 0x14, 0, 2, 0x0);
	SET_DGW(0xd08c, rAX);
	(void)alu_sub(DGW(0x500c), 0x0, 0, 2, 0x8);
	IC(4);
	if (cond(4))
		goto L_1887;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0022)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(3);
	if (cond(4))
		goto L_1871;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0024)); (void)alu_sub(rd16(A), 0xfffe, 0, 2, 0x8); }
	IC(3);
	if (cond(5))
		goto L_1853;
	rAX = DGW(0xd08c);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-0x4);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0xe, 0x7);
	IC(7);
	goto L_186f;
L_1853:;
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(0x24);
	rDX = DGW(0xd08c);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(-0x4);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0xe, rAX);
	IC(8);
L_186f:;
	IC(1);
	goto L_1887;
L_1871:;
	rAX = DGW(0xd08c);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-0x4);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0x4fe4);
	SET_ESW(0xe, rAX);
	IC(7);
L_1887:;
	IC(1);
	goto L_1966;
L_188a:;
	push16(DGW(0x2206));
	push16(DGW(0x2204));
	push16(sDS);
	push16(0x5021);
	push16(sDS);
	push16(0xe05e);
	IC(7);
	CALLF(0x0110, 0x5754, 0x189f);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	(void)alu_sub(DGW(0x500c), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_18c1;
	push16(0xf);
	push16(0x2124);
	push16(0xe);
	les_bx_ds(DG_CUR_TANK);
	push16(ESW(0xb8));
	push16(ESW(TANK_NAME));
	IC(7);
	goto L_18cd;
L_18c1:;
	push16(0xf);
	push16(0x2124);
	push16(0xe);
	push16(0);
	push16(0);
	IC(5);
L_18cd:;
	push16(0x4029);
	push16(0x17d0);
	push16(sDS);
	push16(0xe05e);
	push16(0x14);
	push16(0xf);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(9);
	CALLF(0x4029, 0x30be, 0x18e6);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x0);
	SET_DGW(0xd09e, rAX);
	(void)alu_sub(DGW(DG_CFG_DIE_COMMENTS), 0x1, 0, 2, 0x8);
	IC(4);
	if (cond(5))
		goto L_1962;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(2);
	goto L_1948;
L_18f7:;
	(void)alu_sub(DGW(0x500c), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_1918;
	push16(0x2124);
	push16(0xc11);
	les_bx_ds(DG_CUR_TANK);
	rBX = ESW(0xa0);
	rBX = (uint16_t)alu_imul(rBX, 0xc, 2, 0x0);
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + rDI + 0xe2c8))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	push16(rAX);
	IC(9);
	goto L_1920;
L_1918:;
	push16(0x2124);
	push16(0xc11);
	push16(0);
	IC(3);
L_1920:;
	push16(0x4029);
	push16(0x17d0);
	push16(0x37);
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x13, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xf, 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(10);
	CALLF(0x4029, 0x333b, 0x193c);
	rSP = (uint16_t)alu_add(rSP, 0x12, 0, 2, 0x0);
	rBX = rDI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xd08e)), rAX);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(5);
L_1948:;
	{ (void)alu_sub(rDI, 0x6, 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x18f7);
		goto L_18f7;
	}
	rAX = DGW(0xd08e);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-0x4);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0xc, 0x73);
	IC(6);
L_1962:;
	IC(1);
	goto L_1966;
L_1964:;
	IC(1);
	goto L_1966;
L_1966:;
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_BPW(-0x14, rDX);
	SET_BPW(-0x16, rAX);
	les_bx(-0x16);
	SET_ESW(0x16, 0x2124);
	SET_ESW(0x14, 0x330);
	(void)alu_sub(DGW(0x500c), 0x0, 0, 2, 0x3f);
	IC(9);
	if (cond(5))
		goto L_19a3;
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_BPW(-0x18, rDX);
	SET_BPW(-0x1a, rAX);
	les_bx(-0x1a);
	SET_ESW(0x1e, 0x2124);
	SET_ESW(0x1c, 0x860);
	IC(7);
L_19a3:;
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(4);
	CALLF(0x4029, 0x36db, 0x19b0);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_BPW(-0x1c, rDX);
	SET_BPW(-0x1e, rAX);
	push16(DGW(0xef3a));
	push16(DGW(0xef3e));
	push16(0);
	push16(0);
	push16(BPW(-0x1c));
	push16(BPW(-0x1e));
	IC(12);
	CALLF(0x4029, 0x019c, 0x19d6);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	IC(4);
	goto L_19e1;
L_19e1:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 2124:19e5: menu routine (used by death_drop) */
int rw_menu_19e5(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x19f4);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_1a38;
L_19f8:;
	{ (void)alu_sub(rSI, 0x5, 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_1a0d;
	push16(0x3f);
	push16(0x3f);
	push16(0x3f);
	push16(rSI);
	IC(5);
	CALLF_PTR(0xef08, 0x1a08);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(2);
	goto L_1a37;
L_1a0d:;
	{ (void)alu_sub(rSI, 0x7, 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_1a1a;
	push16(0x1e);
	push16(0x1e);
	push16(0x1e);
	IC(4);
	goto L_1a2f;
L_1a1a:;
	les_bx(0x6);
	push16(ESW(0x20));
	les_bx(0x6);
	push16(ESW(0x1e));
	les_bx(0x6);
	push16(ESW(0x1c));
	IC(6);
L_1a2f:;
	push16(rSI);
	IC(2);
	CALLF_PTR(0xef08, 0x1a34);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_1a37:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_1a38:;
	{ (void)alu_sub(rSI, 0x8, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x19f8);
		goto L_19f8;
	}
	push16(0x8);
	les_bx(0x6);
	push16(ESW(0x1a));
	IC(4);
	CALLF_PTR(0xeefc, 0x1a4a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_1a4f;
L_1a4f:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 2124:1a52: menu routine */
int rw_menu_1a52(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	STACK_CHECK(6, 0x1a62);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_1b2e;
L_1a67:;
	(void)alu_sub(DGW(DG_CFG_SKY), 0x6, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_1a7f;
	push16(0);
	push16(0);
	push16(0);
	push16(rSI);
	IC(5);
	CALLF_PTR(0xef08, 0x1a79);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(2);
	goto L_1b2d;
L_1a7f:;
	rAX = rSI;
	rBX = 0x8;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(3); BAIL_RW(0x1a85); }
	{ (void)alu_sub(rDX, 0x5, 0, 2, 0x3f); }
	IC(6);
	if (cond(5))
		goto L_1aae;
	push16(0);
	push16(0x3f);
	push16(0x3f);
	push16(0x3f);
	push16(rSI);
	IC(6);
	CALLF(0x33d2, 0x0a26, 0x1a9a);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(0x3f);
	push16(0x3f);
	push16(0x3f);
	push16(rSI);
	IC(6);
	CALLF_PTR(0xef08, 0x1aa8);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(2);
	goto L_1b2d;
L_1aae:;
	rAX = rSI;
	rBX = 0x8;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(3); BAIL_RW(0x1ab4); }
	{ (void)alu_sub(rDX, 0x7, 0, 2, 0x3f); }
	IC(6);
	if (cond(5))
		goto L_1ad4;
	push16(0);
	push16(0x1e);
	push16(0x1e);
	push16(0x1e);
	push16(rSI);
	IC(6);
	CALLF(0x33d2, 0x0a26, 0x1ac9);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(0x1e);
	push16(0x1e);
	push16(0x1e);
	IC(5);
	goto L_1b25;
L_1ad4:;
	rAX = rSI;
	rBX = 0x8;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(3); BAIL_RW(0x1ada); }
	rDI = rAX;
	push16(0);
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd588)))));
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd586)))));
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x21);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd584)))));
	push16(rSI);
	IC(17);
	CALLF(0x33d2, 0x0a26, 0x1b04);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x1e);
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd588)))));
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd586)))));
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x21);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd584)))));
	IC(10);
L_1b25:;
	push16(rSI);
	IC(2);
	CALLF_PTR(0xef08, 0x1b2a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_1b2d:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_1b2e:;
	{ (void)alu_sub(rSI, 0x50, 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_1b36;
	IC(1);
	LOOP(0x1a67);
	goto L_1a67;
L_1b36:;
	push16(0x50);
	push16(0);
	IC(3);
	CALLF_PTR(0xeefc, 0x1b3e);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_1b43;
L_1b43:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 2124:1b47: menu routine */
int rw_menu_1b47(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x6);
	STACK_CHECK(3, 0x1b56);
	SET_BPW(-0x2, 0x0);
	IC(2);
	goto L_1b98;
L_1b5d:;
	rDX = BPW(-0x4);
	rAX = BPW(-0x6);
	{ (void)alu_sub(rDX, BPW(0x8), 0, 2, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_1b6d;
	{ (void)alu_sub(rAX, BPW(0x6), 0, 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_1b98;
L_1b6d:;
	les_bx(0x6);
	a_[3] = ESW(0xb8);
	a_[2] = ESW(0xb6);
	les_bx(-0x6);
	a_[1] = ESW(0xb8);
	a_[0] = ESW(0xb6);
	IC(7);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x1b8c), 0x1b8c, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_1b98;
	rAX = 0x1;
	leave();
	IC(3);
	return retf();
L_1b98:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffe));
	push16(rAX);
	IC(7);
	CALLF(0x2b26, 0x1606, 0x1ba7);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(5)) {
		LOOP(0x1b5d);
		goto L_1b5d;
	}
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	leave();
	IC(3);
	return retf();
}

/* 2124:1bb4: menu helper with no calls */
int rw_menu_1bb4(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x1bc2);
	x87_reg(1, 0xe8);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 2124:1bc9: menu helper with no calls */
int rw_menu_1bc9(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x1bd7);
	rDX = DGW(0x209e);
	rAX = DGW(0x209c);
	SET_DGW(0x4fe8, rDX);
	SET_DGW(0x4fe6, rAX);
	rDX = DGW(0x20a2);
	rAX = DGW(0x20a0);
	SET_DGW(0x4fec, rDX);
	SET_DGW(0x4fea, rAX);
	rDX = DGW(0x20a6);
	rAX = DGW(0x20a4);
	SET_DGW(0x4ff0, rDX);
	SET_DGW(0x4fee, rAX);
	rDX = DGW(0x20aa);
	rAX = DGW(0x20a8);
	SET_DGW(0x4ff4, rDX);
	SET_DGW(0x4ff2, rAX);
	rDX = DGW(0x20ae);
	rAX = DGW(0x20ac);
	SET_DGW(0x4ff8, rDX);
	SET_DGW(0x4ff6, rAX);
	rDX = DGW(0x20b2);
	rAX = DGW(0x20b0);
	SET_DGW(0x4ffc, rDX);
	SET_DGW(0x4ffa, rAX);
	rDX = DGW(0x20b6);
	rAX = DGW(0x20b4);
	SET_DGW(0x5000, rDX);
	SET_DGW(0x4ffe, rAX);
	rDX = DGW(0x20ba);
	rAX = DGW(0x20b8);
	SET_DGW(0x5004, rDX);
	SET_DGW(0x5002, rAX);
	rBP = pop16();
	IC(34);
	return retf();
}
