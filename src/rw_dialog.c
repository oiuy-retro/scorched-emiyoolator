/*
 * Rewritten functions of the dialog and menu system (4029, tools/names.txt "dialogs"): every one of its
 * functions that the recordings reach. The hooks of the bigger pieces (hal.c) stay
 * where the translated code has them. See rewrite_impl.h for how they still work on
 * the simulated machine.
 *
 * The functions were drafted from the translated code by
 * tools/rw_from_gen.py (the same instructions, with the game's variables by
 * name and the original's jumps kept as labels named by its addresses) and
 * then read over. The original's names are unknown, so they keep their
 * addresses.
 */
#include "rewrite_impl.h"
#include "dg_names.h"
#include "hal.h"
#include "x87.h"

/* 4029:004c: a dialog and menu system routine (calls ftol, 3f60:00f0, crt_584d, crt_5754; floating point) */
int rw_dlg_004c(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	rSI = BPW(0xa);
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0046)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(11);
	if (cond(5))
		goto L_009a;
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	IC(7);
	GAME_STACK_PUSHED(0x0080); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rDX);
	push16(rAX);
	IC(3);
	CALLF(0x3f60, 0x00f0, 0x0087);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	a_[3] = rDX;
	a_[2] = rAX;
	a_[1] = sDS;
	a_[0] = 0xf05a;
	IC(6);
	LIB_CALL(4, L_STRCPY, CALLF(0x0110, 0x584d, 0x0095), 0x0095, lib_strcpy(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	(void)alu_add((uint16_t)(rSP - 0x8), 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_00d8;
L_009a:;
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0xa), 1);
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x46));
	push16(sDS);
	push16(0x6ffa);
	push16(sDS);
	push16(0xf05a);
	IC(20);
	CALLF(0x0110, 0x5754, 0x00d5);
	rSP = (uint16_t)alu_add(rSP, 0x12, 0, 2, 0x3f);
	IC(1);
L_00d8:;
	rDX = sDS;
	rAX = 0xf05a;
	IC(3);
	goto L_00df;
L_00df:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 4029:00e2: a dialog and menu system routine (calls crt_1c5a, crt_4d51) */
int rw_dlg_00e2(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x4);
	push16(0x14c);
	IC(3);
	CALLF(0x0110, 0x1c5a, 0x00ee);
	rCX = pop16();
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	les_bx(-0x4);
	rAX = BPW(0x6);
	wr16(LIN(sES, rBX), rAX);
	les_bx(-0x4);
	rAX = BPW(0xa);
	SET_ESW(0x4, rAX);
	les_bx(-0x4);
	rAX = BPW(0x8);
	SET_ESW(0x2, rAX);
	les_bx(-0x4);
	rAX = BPW(0xc);
	SET_ESW(0x6, rAX);
	les_bx(-0x4);
	SET_ESW(0x8, 0x0);
	les_bx(-0x4);
	SET_ESW(0x12, 0x0);
	SET_ESW(0x10, 0x0);
	les_bx(-0x4);
	SET_ESW(0x1a, 0x0);
	SET_ESW(0x18, 0x0);
	les_bx(-0x4);
	SET_ESW(0x16, 0x0);
	SET_ESW(0x14, 0x0);
	les_bx(-0x4);
	SET_ESW(0x1e, 0x0);
	SET_ESW(0x1c, 0x0);
	les_bx(-0x4);
	SET_ESW(0xa, 0x0);
	les_bx(-0x4);
	SET_ESW(0xc, 0x0);
	les_bx(-0x4);
	SET_ESW(0xe, 0x1);
	a_[3] = 0x64;
	a_[2] = 0;
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_add(rAX, 0xe8, 0, 2, 0x3f);
	a_[1] = BPW(-0x2);
	a_[0] = rAX;
	IC(42);
	LIB_CALL(4, L_MEMSET, CALLF(0x0110, 0x4d51, 0x018f), 0x018f, lib_memset(FP(a_[1], a_[0]), a_[2], a_[3]));
	(void)alu_add((uint16_t)(rSP - 0x8), 0x8, 0, 2, 0x3f);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	leave();
	IC(5);
	return retf();
}

/* 4029:019c: a dialog and menu system routine (no calls) */
int rw_dlg_019c(void)
{
	if (unlikely(hal_on) && hal_run(HAL_big_show))
		return 1;
	enter(0x2);
	push16(rSI);
	push16(rDI);
	rSI = BPW(0xa);
	rDI = BPW(0xc);
	les_bx(0x6);
	rAX = ESW(0x4);
	les_bx(0x6);
	rAX = (uint16_t)alu_sub(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rDX = BPW(0xe);
	rDX = (uint16_t)alu_sub(rDX, rSI, 0, 2, 0x0);
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x0);
	rCX = rDX;
	les_bx(0x6);
	rAX = ESW(0x6);
	les_bx(0x6);
	rAX = (uint16_t)alu_sub(rAX, ESW(0x2), 0, 2, 0x0);
	rDX = BPW(0x10);
	rDX = (uint16_t)alu_sub(rDX, rDI, 0, 2, 0x0);
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x0);
	SET_BPW(-0x2, rDX);
	rCX = (uint16_t)alu_shift(26, rCX, 1, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_shift(26, rds16(A), 1, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(24);
	goto L_01de;
L_01dd:;
	rCX = (uint16_t)alu_dec(rCX, 2, 0x0);
	IC(1);
L_01de:;
	les_bx(0x6);
	rAX = ESW(0x4);
	les_bx(0x6);
	rAX = (uint16_t)alu_sub(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rDX = rSI;
	rDX = (uint16_t)alu_add(rDX, rCX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rDX, 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(0xe), 0, 2, 0x30); }
	IC(9);
	if (cond(12))
		goto L_01fc;
	rAX = rCX;
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x38);
	IC(3);
	if (cond(15)) {
		LOOP(0x01dd);
		goto L_01dd;
	}
L_01fc:;
	les_bx(0x6);
	rAX = ESW(0x4);
	les_bx(0x6);
	rAX = (uint16_t)alu_sub(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rDX = rSI;
	rDX = (uint16_t)alu_add(rDX, rCX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rDX, 0, 2, 0x0);
	les_bx(0x6);
	SET_ESW(0x4, rAX);
	les_bx(0x6);
	rAX = ESW(0x6);
	les_bx(0x6);
	rAX = (uint16_t)alu_sub(rAX, ESW(0x2), 0, 2, 0x0);
	rDX = rDI;
	rDX = (uint16_t)alu_add(rDX, BPW(-0x2), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rDX, 0, 2, 0x0);
	les_bx(0x6);
	SET_ESW(0x6, rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rCX, 0, 2, 0x0);
	les_bx(0x6);
	wr16(LIN(sES, rBX), rAX);
	les_bx(0x6);
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, BPW(-0x2), 0, 2, 0x3f);
	SET_ESW(0x2, rAX);
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(30);
	return retf();
}

/* 4029:024c: a dialog and menu system routine (calls crt_1639, crt_164f; calls through a pointer) */
int rw_dlg_024c(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	les_bx(0x6);
	push16(ESW(0x12));
	push16(ESW(0x10));
	IC(7);
	CALLF(0x0110, 0x1639, 0x0260);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(3);
	goto L_030c;
L_0268:;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00e8)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(6);
	if (cond(4))
		goto L_027c;
	IC(1);
	goto L_030b;
L_027c:;
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rBX = (uint16_t)(rd16(LIN(sES, rBX)));
	{ (void)alu_sub(rBX, 0x8, 0, 2, 0x9); }
	IC(8);
	if (cond(7))
		goto L_02f1;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	IC(2);
	{ uint16_t t = rd16(LIN(sCS, (uint16_t)(rBX + 0x329)));
	switch (t) {
	case 0x02ef:
		goto L_02ef;
	case 0x0299:
		goto L_0299;
	case 0x02f1:
		goto L_02f1;
	case 0x02d7:
		goto L_02d7;
	default: break;
	}
	return jump_any(0x4029, t); }
L_0299:;
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x18));
	push16(ESW(0x16));
	IC(8);
	CALLF(0x0110, 0x164f, 0x02b4);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_02b7:;
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x14));
	push16(ESW(0x12));
	IC(7);
L_02cd:;
	IC(1);
	CALLF(0x0110, 0x164f, 0x02d2);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_02f1;
L_02d7:;
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x24));
	push16(ESW(0x22));
	IC(8);
	LOOP(0x02cd);
	goto L_02cd;
L_02ef:;
	IC(1);
	LOOP(0x02b7);
	goto L_02b7;
L_02f1:;
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	push16(ESW(0x22));
	push16(ESW(0x20));
	IC(7);
	CALLF(0x0110, 0x1639, 0x0308);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_030b:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_030c:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0008)); (void)alu_sub(rd16(A), rSI, 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_0318;
	IC(1);
	LOOP(0x0268);
	goto L_0268;
L_0318:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x0110, 0x1639, 0x0323);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 4029:045d: a dialog and menu system routine (calls mouse_0117, mouse_01c5, mouse_0147, mouse_0533, mouse_0213, crt_21b2 and more; floating point; calls through a pointer) */
int rw_dlg_045d(void)
{
	enter(0x1c);
	push16(rSI);
	push16(rDI);
	IC(4);
	CALLF(0x45f7, 0x0117, 0x0468);
	SET_BPW(-0x12, rAX);
	IC(2);
	CALLF_PTR(0x6ff6, 0x046f);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_047a;
	SET_BPW(-0x10, 0x1);
	IC(2);
	goto L_047f;
L_047a:;
	SET_BPW(-0x10, 0x0);
	IC(1);
L_047f:;
	(void)alu_sub(BPW(-0x12), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_048a;
	IC(1);
	CALLF(0x45f7, 0x01c5, 0x048a);
L_048a:;
	(void)alu_sub(BPW(0xa), 0x1, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0498;
	SET_DGW(0x6fe8, 0x0);
	IC(2);
	goto L_049e;
L_0498:;
	SET_DGW(0x6fe8, 0x1);
	IC(1);
L_049e:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALL_OWN(0x17da, 0x04a9);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	CALLF_PTR(0x6ff6, 0x04b0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_04b9;
	SET_BPW(-0x10, 0x0);
	IC(1);
L_04b9:;
	SET_DGW(0x6fe8, 0x0);
	IC(2);
	CALLF(0x45f7, 0x0147, 0x04c4);
	IC(1);
	goto L_04c6;
L_04c6:;
	push16(0);
	push16(0);
	push16(0);
	push16(0);
	IC(5);
	CALLF(0x45f7, 0x0533, 0x04d3);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x04c6);
		goto L_04c6;
	}
	(void)alu_sub(BPW(-0x10), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_04ea;
	IC(1);
	goto L_04e2;
L_04e2:;
	IC(1);
	CALLF_PTR(0x6ff6, 0x04e6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(5)) {
		LOOP(0x04e2);
		goto L_04e2;
	}
L_04ea:;
	SET_BPW(-0x2, 0x0);
	SET_BPW(-0xc, 0xffff);
	IC(2);
L_04f4:;
	les_bx(0x6);
	rAX = ESW(0x1c);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(ESW(0x1e)), 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_050f;
	les_bx(0x6);
	IC(2);
	{ uint32_t a_ = LIN(sES, (uint16_t)(rBX + 0x1c)); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x0508); }
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_050f;
	IC(1);
	goto L_1793;
L_050f:;
	(void)alu_sub(DGW(0x50f6), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0519;
	IC(1);
	goto L_1793;
L_0519:;
	IC(1);
	CALLF(0x45f7, 0x0213, 0x051e);
	(void)alu_sub(DGW(0x6ff0), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0533;
	rAX = DGW(0x6ff0);
	SET_BPW(-0x2, rAX);
	SET_DGW(0x6ff0, 0x0);
	IC(4);
	goto L_0557;
L_0533:;
	IC(1);
	CALLF_PTR(0x6ff6, 0x0537);
	SET_BPW(-0x2, rAX);
	(void)alu_sub(BPW(-0x2), 0x80, 0, 2, 0x30);
	IC(3);
	if (cond(13))
		goto L_0557;
	rBX = BPW(-0x2);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xc2eb)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x4), 1, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_0557;
	push16(BPW(-0x2));
	IC(2);
	CALLF(0x0110, 0x21b2, 0x0553);
	rCX = pop16();
	SET_BPW(-0x2, rAX);
	IC(2);
L_0557:;
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_0563;
	SET_DGW(0xf054, 0x0);
	IC(1);
L_0563:;
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_056c;
	IC(1);
	goto L_06d6;
L_056c:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(7);
	CALLF(0x45f7, 0x0533, 0x057b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	SET_BPW(-0xa, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(4);
	if (cond(5))
		goto L_0588;
	IC(1);
	goto L_06d6;
L_0588:;
	SET_DGW(0xf054, 0x1);
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	{ (void)alu_sub(rAX, BPW(-0x4), 0, 2, 0x38); }
	IC(5);
	if (cond(15))
		goto L_05bd;
	les_bx(0x6);
	rAX = ESW(0x4);
	{ (void)alu_sub(rAX, BPW(-0x4), 0, 2, 0x30); }
	IC(4);
	if (cond(12))
		goto L_05bd;
	les_bx(0x6);
	rAX = ESW(0x2);
	{ (void)alu_sub(rAX, BPW(-0x6), 0, 2, 0x38); }
	IC(4);
	if (cond(15))
		goto L_05bd;
	les_bx(0x6);
	rAX = ESW(0x6);
	{ (void)alu_sub(rAX, BPW(-0x6), 0, 2, 0x30); }
	IC(4);
	if (cond(13))
		goto L_05cc;
L_05bd:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x000a)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(3);
	if (cond(5))
		goto L_05cc;
	SET_BPW(-0xc, 0xfffe);
	IC(1);
L_05cc:;
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_sub(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	les_bx(0x6);
	rAX = ESW(0x2);
	{ uint32_t A = SSA(rBP - 0x6); uint32_t r = alu_sub(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	(void)alu_sub(BPW(-0x4), 0x0, 0, 2, 0x30);
	IC(8);
	if (cond(12))
		goto L_05f9;
	(void)alu_sub(BPW(-0x4), 0xb, 0, 2, 0x3f);
	IC(2);
	if (cond(15))
		goto L_05f9;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALL_OWN(0x4c20, 0x05f6);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_05f9:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(2);
	goto L_0687;
L_05fe:;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(7);
	if (cond(4))
		goto L_0686;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x48);
	{ (void)alu_sub(rAX, BPW(-0x4), 0, 2, 0x38); }
	IC(8);
	if (cond(15))
		goto L_0686;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4c);
	{ (void)alu_sub(rAX, BPW(-0x4), 0, 2, 0x30); }
	IC(8);
	if (cond(12))
		goto L_0686;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4a);
	{ (void)alu_sub(rAX, BPW(-0x6), 0, 2, 0x38); }
	IC(8);
	if (cond(15))
		goto L_0686;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4e);
	{ (void)alu_sub(rAX, BPW(-0x6), 0, 2, 0x30); }
	IC(8);
	if (cond(12))
		goto L_0686;
	SET_BPW(-0xc, rDI);
	{ uint32_t A = SSA(rBP - 0xa); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x1), 1, 0x8); }
	IC(3);
	if (cond(4))
		goto L_067f;
	SET_BPW(-0xe, 0xffff);
	IC(2);
	goto L_0684;
L_067f:;
	SET_BPW(-0xe, 0x1);
	IC(1);
L_0684:;
	IC(1);
	goto L_0693;
L_0686:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(1);
L_0687:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0008)); (void)alu_sub(rd16(A), rDI, 0, 2, 0x38); }
	IC(3);
	if (cond(14))
		goto L_0693;
	IC(1);
	LOOP(0x05fe);
	goto L_05fe;
L_0693:;
	(void)alu_sub(BPW(-0xc), 0x0, 0, 2, 0x30);
	IC(2);
	if (cond(12))
		goto L_06d3;
	rAX = BPW(-0xc);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x8, 0, 2, 0x3f); }
	IC(7);
	if (cond(5))
		goto L_06d3;
	push16(BPW(-0x6));
	push16(BPW(-0x4));
	push16(BPW(-0xc));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(8);
	CALL_OWN(0x490e, 0x06c2);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	(void)alu_sub(BPW(-0x2), 0xffff, 0, 2, 0x8);
	IC(4);
	if (cond(5))
		goto L_06d3;
	SET_BPW(-0xc, 0xffff);
	IC(1);
L_06d3:;
	IC(1);
	goto L_0832;
L_06d6:;
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_06df;
	IC(1);
	goto L_0832;
L_06df:;
	IC(3);
	CALL_OWN(0x5cc4, 0x06e4);
	{ (void)alu_logic((uint32_t)(rAL) & (uint32_t)(0x8), 1, 0x8); }
	IC(2);
	if (cond(4))
		goto L_06ef;
	SET_BPW(-0xe, 0xffff);
	IC(2);
	goto L_06f4;
L_06ef:;
	SET_BPW(-0xe, 0x1);
	IC(1);
L_06f4:;
	(void)alu_sub(BPW(-0x2), 0x1b, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_0709;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x000a)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(3);
	if (cond(5))
		goto L_0709;
	SET_BPW(-0xc, 0xfffe);
	IC(1);
L_0709:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(2);
	goto L_07f7;
L_070e:;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(7);
	if (cond(5))
		goto L_0726;
	IC(1);
	goto L_07f6;
L_0726:;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xc);
	{ (void)alu_sub(rAX, BPW(-0x2), 0, 2, 0x8); }
	IC(8);
	if (cond(5))
		goto L_0787;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x9, 0, 2, 0x8); }
	IC(7);
	if (cond(5))
		goto L_0782;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x000e)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x30); }
	IC(7);
	if (cond(12))
		goto L_077d;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	SET_BPW(-0xc, rAX);
	IC(8);
	goto L_0780;
L_077d:;
	SET_BPW(-0xc, rDI);
	IC(1);
L_0780:;
	IC(1);
	goto L_0785;
L_0782:;
	SET_BPW(-0xc, rDI);
	IC(1);
L_0785:;
	IC(1);
	goto L_0803;
L_0787:;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x8, 0, 2, 0x8); }
	IC(7);
	if (cond(5))
		goto L_07f6;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	IC(2);
	goto L_07c5;
L_079f:;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0022)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rDX;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	{ (void)alu_sub(rAX, BPW(-0x2), 0, 2, 0x8); }
	IC(12);
	if (cond(5))
		goto L_07c4;
	SET_BPW(-0xc, rDI);
	IC(2);
	goto L_07ee;
L_07c4:;
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	IC(1);
L_07c5:;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x36)));
	SET_BPW(-0x18, rDX);
	x87_fild_m16(SSA(rBP - 0x18));
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x18));
	rAX = BPW(-0x18);
	exec_sahf();
	IC(14);
	if (cond(2)) {
		LOOP(0x079f);
		goto L_079f;
	}
L_07ee:;
	(void)alu_sub(BPW(-0xc), 0xffff, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_07f6;
	IC(1);
	goto L_0803;
L_07f6:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(1);
L_07f7:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0008)); (void)alu_sub(rd16(A), rDI, 0, 2, 0x38); }
	IC(3);
	if (cond(14))
		goto L_0803;
	IC(1);
	LOOP(0x070e);
	goto L_070e;
L_0803:;
	(void)alu_sub(BPW(-0xc), 0x0, 0, 2, 0x30);
	IC(2);
	if (cond(12))
		goto L_0832;
	rAX = BPW(-0xc);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x6, 0, 2, 0x3f); }
	IC(7);
	if (cond(5))
		goto L_0832;
	push16(BPW(-0xc));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(6);
	CALL_OWN(0x42c9, 0x082c);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	SET_BPW(-0x4, rAX);
	IC(2);
L_0832:;
	(void)alu_sub(BPW(-0xc), 0xffff, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_083b;
	IC(1);
	LOOP(0x04f4);
	goto L_04f4;
L_083b:;
	(void)alu_sub(BPW(-0xc), 0xfffe, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0844;
	IC(1);
	goto L_1793;
L_0844:;
	rDI = BPW(-0xc);
	SET_BPW(-0x8, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rBX = (uint16_t)(rd16(LIN(sES, rBX)));
	{ (void)alu_sub(rBX, 0xa, 0, 2, 0x9); }
	IC(10);
	if (cond(6))
		goto L_0865;
	IC(1);
	goto L_16b8;
L_0865:;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	IC(2);
	{ uint16_t t = rd16(LIN(sCS, (uint16_t)(rBX + 0x17ba)));
	switch (t) {
	case 0x086c:
		goto L_086c;
	case 0x08d0:
		goto L_08d0;
	case 0x0ac3:
		goto L_0ac3;
	case 0x0f19:
		goto L_0f19;
	case 0x1366:
		goto L_1366;
	case 0x12c7:
		goto L_12c7;
	case 0x1608:
		goto L_1608;
	case 0x0e7c:
		goto L_0e7c;
	case 0x1646:
		goto L_1646;
	case 0x0ecd:
		goto L_0ecd;
	case 0x14c7:
		goto L_14c7;
	default: break;
	}
	return jump_any(0x4029, t); }
L_086c:;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x52);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(ESW(0x54)), 2, 0x3f);
	IC(8);
	if (cond(4))
		goto L_08cd;
	IC(1);
	CALLF(0x45f7, 0x01c5, 0x0889);
	push16(rDI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	IC(9);
	{ uint32_t a_ = LIN(sES, (uint16_t)(rBX + 0x52)); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x08a2); }
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	SET_BPW(-0x8, rAX);
	IC(3);
	CALLF(0x45f7, 0x0147, 0x08ad);
	IC(1);
	goto L_08af;
L_08af:;
	IC(1);
	CALLF_PTR(0x6ff6, 0x08b3);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(5)) {
		LOOP(0x08af);
		goto L_08af;
	}
	IC(1);
	goto L_08b9;
L_08b9:;
	push16(0);
	push16(0);
	push16(0);
	push16(0);
	IC(5);
	CALLF(0x45f7, 0x0533, 0x08c6);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x08b9);
		goto L_08b9;
	}
L_08cd:;
	IC(1);
	goto L_16b8;
L_08d0:;
	IC(1);
	CALLF(0x45f7, 0x01c5, 0x08d5);
	rDX = DGW(0xee7a);
	rAX = DGW(DG_TIMER_TICKS);
	SET_BPW(-0x14, rDX);
	SET_BPW(-0x16, rAX);
	push16(DGW(0xef28));
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = rDI;
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4e), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4c);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = rDI;
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4a), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x48);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x3f);
	push16(rAX);
	IC(42);
	CALLF_PTR(0xef14, 0x0950);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = rDI;
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4e), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4c);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = rDI;
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4a), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x48);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x3f);
	push16(rAX);
	IC(38);
	CALLF(0x3ebb, 0x0180, 0x09be);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xef2c));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x09ca);
	rCX = pop16();
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x12);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(ESW(0x14)), 2, 0x3f);
	IC(9);
	if (cond(4))
		goto L_0a54;
	SET_DGW(0x70e2, 0x0);
	push16(DGW(0xef22));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x09f2);
	rCX = pop16();
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x14));
	push16(ESW(0x12));
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4a);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x2), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0x6e28), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x48);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x7, 0, 2, 0x3f);
	push16(rAX);
	IC(30);
	CALLF(0x4699, 0x0684, 0x0a4b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	SET_DGW(0x70e2, 0x1);
	IC(2);
L_0a54:;
	push16(rDI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	IC(9);
	{ uint32_t a_ = LIN(sES, (uint16_t)(rBX + 0x52)); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x0a6d); }
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	SET_BPW(-0x8, rAX);
	IC(3);
	CALLF(0x45f7, 0x0147, 0x0a78);
	IC(1);
	goto L_0a7a;
L_0a7a:;
	IC(1);
	CALLF_PTR(0x6ff6, 0x0a7e);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(5)) {
		LOOP(0x0a7a);
		goto L_0a7a;
	}
	IC(1);
	goto L_0a84;
L_0a84:;
	push16(0);
	push16(0);
	push16(0);
	push16(0);
	IC(5);
	CALLF(0x45f7, 0x0533, 0x0a91);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x0a84);
		goto L_0a84;
	}
	(void)alu_sub(BPW(-0x8), 0x2, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_0ac0;
	rAX = DGW(0x6fea);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0x6fec)), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0ac0;
	IC(1);
	CALLF(0x45f7, 0x01c5, 0x0aac);
	push16(rDI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(6);
	CALL_OWN(0x1951, 0x0ab8);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(2);
	CALLF(0x45f7, 0x0147, 0x0ac0);
L_0ac0:;
	IC(1);
	goto L_16b8;
L_0ac3:;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x48);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rSI = rAX;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4a);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x2), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xb, 0, 2, 0x3f);
	SET_BPW(-0x1a, rAX);
	IC(20);
	CALLF(0x45f7, 0x01c5, 0x0b01);
	(void)alu_sub(BPW(-0xe), 0x1, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_0b0a;
	IC(1);
	goto L_0c50;
L_0b0a:;
	push16(DGW(0xef2e));
	rAX = BPW(-0x1a);
	rAX = (uint16_t)alu_add(rAX, 0xfffa, 0, 2, 0x3f);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0006));
	push16(rAX);
	push16(rSI);
	IC(8);
	CALLF_PTR(0xef0c, 0x0b1e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(DGW(0xef30));
	rAX = BPW(-0x1a);
	rAX = (uint16_t)alu_add(rAX, 0xfff9, 0, 2, 0x3f);
	push16(rAX);
	push16(rSI);
	IC(7);
	CALLF_PTR(0xeef4, 0x0b31);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xef30));
	rAX = BPW(-0x1a);
	rAX = (uint16_t)alu_add(rAX, 0xfff8, 0, 2, 0x3f);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	push16(rAX);
	IC(8);
	CALLF_PTR(0xeef4, 0x0b47);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xef30));
	rAX = BPW(-0x1a);
	rAX = (uint16_t)alu_add(rAX, 0xfff7, 0, 2, 0x3f);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0002));
	push16(rAX);
	IC(8);
	CALLF_PTR(0xeef4, 0x0b5d);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xef30));
	rAX = BPW(-0x1a);
	rAX = (uint16_t)alu_add(rAX, 0xfff6, 0, 2, 0x3f);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0003));
	push16(rAX);
	IC(8);
	CALLF_PTR(0xeef4, 0x0b73);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xef26));
	rAX = BPW(-0x1a);
	rAX = (uint16_t)alu_add(rAX, 0xfff7, 0, 2, 0x3f);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0004));
	push16(rAX);
	IC(8);
	CALLF_PTR(0xeef4, 0x0b89);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xef26));
	rAX = BPW(-0x1a);
	rAX = (uint16_t)alu_add(rAX, 0xfff8, 0, 2, 0x3f);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0005));
	push16(rAX);
	IC(8);
	CALLF_PTR(0xeef4, 0x0b9f);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xef26));
	rAX = BPW(-0x1a);
	rAX = (uint16_t)alu_add(rAX, 0xfff9, 0, 2, 0x3f);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0006));
	push16(rAX);
	IC(8);
	CALLF_PTR(0xeef4, 0x0bb5);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x3e)));
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_op_m64(X87_ADD, LIN(sES, (uint16_t)(rBX + 0x26)));
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fst_m64(LIN(sES, (uint16_t)(rBX + 0x26)), 1);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_op_m64(X87_COMP, LIN(sES, (uint16_t)(rBX + 0x36)));
	x87_fstsw_m(SSA(rBP - 0x18));
	rAX = BPW(-0x18);
	exec_sahf();
	IC(37);
	if (cond(6))
		goto L_0c4d;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x2e)));
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fst_m64(LIN(sES, (uint16_t)(rBX + 0x26)), 1);
	IC(13);
L_0c4d:;
	IC(1);
	goto L_0d8b;
L_0c50:;
	push16(DGW(0xef32));
	rAX = BPW(-0x1a);
	rAX = (uint16_t)alu_add(rAX, 0xfffc, 0, 2, 0x3f);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0006));
	push16(rAX);
	push16(rSI);
	IC(8);
	CALLF_PTR(0xef0c, 0x0c64);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(DGW(0xef30));
	rAX = BPW(-0x1a);
	rAX = (uint16_t)alu_add(rAX, 0xfffd, 0, 2, 0x3f);
	push16(rAX);
	push16(rSI);
	IC(7);
	CALLF_PTR(0xeef4, 0x0c77);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xef30));
	rAX = BPW(-0x1a);
	rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x3f);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	push16(rAX);
	IC(8);
	CALLF_PTR(0xeef4, 0x0c8d);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x1);
	push16(DGW(0xef30));
	rAX = BPW(-0x1a);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0002));
	push16(rAX);
	IC(8);
	CALLF_PTR(0xeef4, 0x0ca1);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef26));
	push16(BPW(-0x1a));
	rAX = (uint16_t)((uint16_t)(rSI + 0x0003));
	push16(rAX);
	IC(6);
	CALLF_PTR(0xeef4, 0x0cb3);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x1);
	push16(DGW(0xef26));
	rAX = BPW(-0x1a);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0004));
	push16(rAX);
	IC(8);
	CALLF_PTR(0xeef4, 0x0cc7);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xef26));
	rAX = BPW(-0x1a);
	rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x3f);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0005));
	push16(rAX);
	IC(8);
	CALLF_PTR(0xeef4, 0x0cdd);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xef26));
	rAX = BPW(-0x1a);
	rAX = (uint16_t)alu_add(rAX, 0xfffd, 0, 2, 0x3f);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0006));
	push16(rAX);
	IC(8);
	CALLF_PTR(0xeef4, 0x0cf3);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x3e)));
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_op_m64(X87_SUBR, LIN(sES, (uint16_t)(rBX + 0x26)));
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fst_m64(LIN(sES, (uint16_t)(rBX + 0x26)), 1);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_op_m64(X87_COMP, LIN(sES, (uint16_t)(rBX + 0x2e)));
	x87_fstsw_m(SSA(rBP - 0x18));
	rAX = BPW(-0x18);
	exec_sahf();
	IC(37);
	if (cond(3))
		goto L_0d8b;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x36)));
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fst_m64(LIN(sES, (uint16_t)(rBX + 0x26)), 1);
	IC(13);
L_0d8b:;
	push16(DGW(0xef28));
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4a);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x2), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xb, 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4c);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4a);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x2), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x50);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x3f);
	push16(rAX);
	IC(39);
	CALLF_PTR(0xef14, 0x0dfc);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(DGW(0xef22));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x0e08);
	rCX = pop16();
	push16(rDI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(6);
	CALL_OWN(0x004c, 0x0e14);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(rDX);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4a);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x2), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x50);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x3f);
	push16(rAX);
	IC(22);
	CALLF(0x4699, 0x0684, 0x0e51);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	CALLF(0x45f7, 0x0147, 0x0e59);
	IC(1);
	goto L_0e5b;
L_0e5b:;
	IC(1);
	CALLF_PTR(0x6ff6, 0x0e5f);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(5)) {
		LOOP(0x0e5b);
		goto L_0e5b;
	}
	IC(1);
	goto L_0e65;
L_0e65:;
	push16(0);
	push16(0);
	push16(0);
	push16(0);
	IC(5);
	CALLF(0x45f7, 0x0533, 0x0e72);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x0e65);
		goto L_0e65;
	}
	IC(1);
	goto L_12ab;
L_0e7c:;
	IC(1);
	CALLF(0x45f7, 0x01c5, 0x0e81);
	push16(BPW(-0x6));
	push16(BPW(-0x4));
	push16(BPW(0x8));
	push16(BPW(0x6));
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	IC(10);
	{ uint32_t a_ = LIN(sES, (uint16_t)(rBX + 0x56)); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x0e9f); }
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	SET_BPW(-0x8, rAX);
	IC(3);
	CALLF(0x45f7, 0x0147, 0x0eaa);
	IC(1);
	goto L_0eac;
L_0eac:;
	IC(1);
	CALLF_PTR(0x6ff6, 0x0eb0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(5)) {
		LOOP(0x0eac);
		goto L_0eac;
	}
	IC(1);
	goto L_0eb6;
L_0eb6:;
	push16(0);
	push16(0);
	push16(0);
	push16(0);
	IC(5);
	CALLF(0x45f7, 0x0533, 0x0ec3);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x0eb6);
		goto L_0eb6;
	}
	IC(1);
	goto L_16b8;
L_0ecd:;
	IC(1);
	CALLF(0x45f7, 0x01c5, 0x0ed2);
	push16(rDI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	IC(9);
	{ uint32_t a_ = LIN(sES, (uint16_t)(rBX + 0x52)); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x0eeb); }
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	SET_BPW(-0x8, rAX);
	IC(3);
	CALLF(0x45f7, 0x0147, 0x0ef6);
	IC(1);
	goto L_0ef8;
L_0ef8:;
	IC(1);
	CALLF_PTR(0x6ff6, 0x0efc);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(5)) {
		LOOP(0x0ef8);
		goto L_0ef8;
	}
	IC(1);
	goto L_0f02;
L_0f02:;
	push16(0);
	push16(0);
	push16(0);
	push16(0);
	IC(5);
	CALLF(0x45f7, 0x0533, 0x0f0f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x0f02);
		goto L_0f02;
	}
	IC(1);
	goto L_16b8;
L_0f19:;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x48);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	SET_BPW(-0x1a, rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4a);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x2), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xb, 0, 2, 0x3f);
	SET_BPW(-0x1c, rAX);
	IC(20);
	CALLF(0x45f7, 0x01c5, 0x0f58);
	(void)alu_sub(BPW(-0xe), 0x1, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_0f61;
	IC(1);
	goto L_1087;
L_0f61:;
	push16(DGW(0xef2e));
	rAX = BPW(-0x1c);
	rAX = (uint16_t)alu_add(rAX, 0xfffa, 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0x1a);
	rAX = (uint16_t)alu_add(rAX, 0x6, 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(-0x1a));
	IC(9);
	CALLF_PTR(0xef0c, 0x0f7a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(DGW(0xef30));
	rAX = BPW(-0x1c);
	rAX = (uint16_t)alu_add(rAX, 0xfff9, 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(-0x1a));
	IC(7);
	CALLF_PTR(0xeef4, 0x0f8f);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xef30));
	rAX = BPW(-0x1c);
	rAX = (uint16_t)alu_add(rAX, 0xfff8, 0, 2, 0x1);
	push16(rAX);
	rAX = BPW(-0x1a);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	push16(rAX);
	IC(9);
	CALLF_PTR(0xeef4, 0x0fa6);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xef30));
	rAX = BPW(-0x1c);
	rAX = (uint16_t)alu_add(rAX, 0xfff7, 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0x1a);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x3f);
	push16(rAX);
	IC(9);
	CALLF_PTR(0xeef4, 0x0fbf);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xef30));
	rAX = BPW(-0x1c);
	rAX = (uint16_t)alu_add(rAX, 0xfff6, 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0x1a);
	rAX = (uint16_t)alu_add(rAX, 0x3, 0, 2, 0x3f);
	push16(rAX);
	IC(9);
	CALLF_PTR(0xeef4, 0x0fd8);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xef26));
	rAX = BPW(-0x1c);
	rAX = (uint16_t)alu_add(rAX, 0xfff7, 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0x1a);
	rAX = (uint16_t)alu_add(rAX, 0x4, 0, 2, 0x3f);
	push16(rAX);
	IC(9);
	CALLF_PTR(0xeef4, 0x0ff1);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xef26));
	rAX = BPW(-0x1c);
	rAX = (uint16_t)alu_add(rAX, 0xfff8, 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0x1a);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	IC(9);
	CALLF_PTR(0xeef4, 0x100a);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xef26));
	rAX = BPW(-0x1c);
	rAX = (uint16_t)alu_add(rAX, 0xfff9, 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0x1a);
	rAX = (uint16_t)alu_add(rAX, 0x6, 0, 2, 0x3f);
	push16(rAX);
	IC(9);
	CALLF_PTR(0xeef4, 0x1023);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x000e)); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	SET_BPW(-0x18, rAX);
	x87_fild_m16(SSA(rBP - 0x18));
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_op_m64(X87_COMP, LIN(sES, (uint16_t)(rBX + 0x36)));
	x87_fstsw_m(SSA(rBP - 0x18));
	rAX = BPW(-0x18);
	exec_sahf();
	IC(26);
	if (cond(2))
		goto L_1084;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0xe, 0x0);
	IC(6);
L_1084:;
	IC(1);
	goto L_119b;
L_1087:;
	push16(DGW(0xef32));
	rAX = BPW(-0x1c);
	rAX = (uint16_t)alu_add(rAX, 0xfffc, 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0x1a);
	rAX = (uint16_t)alu_add(rAX, 0x6, 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(-0x1a));
	IC(9);
	CALLF_PTR(0xef0c, 0x10a0);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(DGW(0xef30));
	rAX = BPW(-0x1c);
	rAX = (uint16_t)alu_add(rAX, 0xfffd, 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(-0x1a));
	IC(7);
	CALLF_PTR(0xeef4, 0x10b5);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xef30));
	rAX = BPW(-0x1c);
	rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x1);
	push16(rAX);
	rAX = BPW(-0x1a);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	push16(rAX);
	IC(9);
	CALLF_PTR(0xeef4, 0x10cc);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xef30));
	rAX = BPW(-0x1c);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0x1a);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x3f);
	push16(rAX);
	IC(9);
	CALLF_PTR(0xeef4, 0x10e3);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xef26));
	push16(BPW(-0x1c));
	rAX = BPW(-0x1a);
	rAX = (uint16_t)alu_add(rAX, 0x3, 0, 2, 0x3f);
	push16(rAX);
	IC(7);
	CALLF_PTR(0xeef4, 0x10f8);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xef26));
	rAX = BPW(-0x1c);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0x1a);
	rAX = (uint16_t)alu_add(rAX, 0x4, 0, 2, 0x3f);
	push16(rAX);
	IC(9);
	CALLF_PTR(0xeef4, 0x110f);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xef26));
	rAX = BPW(-0x1c);
	rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0x1a);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	IC(9);
	CALLF_PTR(0xeef4, 0x1128);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xef26));
	rAX = BPW(-0x1c);
	rAX = (uint16_t)alu_add(rAX, 0xfffd, 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0x1a);
	rAX = (uint16_t)alu_add(rAX, 0x6, 0, 2, 0x3f);
	push16(rAX);
	IC(9);
	CALLF_PTR(0xeef4, 0x1141);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x000e)); uint32_t r = alu_dec(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x000e)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x30); }
	IC(14);
	if (cond(13))
		goto L_119b;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x36)));
	x87_reg(1, 0xe8);
	x87_reg(6, 0xe9);
	IC(9);
	GAME_STACK_PUSHED(0x1189); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	rDX = rDI;
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0xe, rAX);
	IC(6);
L_119b:;
	push16(DGW(0xef28));
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4a);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x2), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xb, 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4c);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4a);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x2), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x50);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x3f);
	push16(rAX);
	IC(39);
	CALLF_PTR(0xef14, 0x120c);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(DGW(0xef22));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x1218);
	rCX = pop16();
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001a)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	push16(sES);
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rSI = (uint16_t)alu_add(rSI, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rSI + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rAX = (uint16_t)(rd16(LIN(sES, (uint16_t)(rSI + 0x000e))));
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	sES = pop16();
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4a);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x2), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x50);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x3f);
	push16(rAX);
	IC(38);
	CALLF(0x4699, 0x0684, 0x1283);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	CALLF(0x45f7, 0x0147, 0x128b);
	IC(1);
	goto L_128d;
L_128d:;
	IC(1);
	CALLF_PTR(0x6ff6, 0x1291);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(5)) {
		LOOP(0x128d);
		goto L_128d;
	}
	IC(1);
	goto L_1297;
L_1297:;
	push16(0);
	push16(0);
	push16(0);
	push16(0);
	IC(5);
	CALLF(0x45f7, 0x0533, 0x12a4);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x1297);
		goto L_1297;
	}
L_12ab:;
	IC(1);
	CALLF(0x45f7, 0x01c5, 0x12b0);
	push16(rDI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(6);
	CALL_OWN(0x1951, 0x12bc);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(1);
L_12bf:;
	IC(1);
	CALLF(0x45f7, 0x0147, 0x12c4);
	IC(1);
	goto L_16b8;
L_12c7:;
	IC(1);
	CALLF(0x45f7, 0x01c5, 0x12cc);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x000e)); uint32_t r = alu_logic((uint32_t)(rd16(A)) ^ (uint32_t)(0x1), 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x000e)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(13);
	if (cond(4))
		goto L_12f9;
	rAX = DGW(0xef2c);
	IC(2);
	goto L_12fc;
L_12f9:;
	rAX = DGW(0xef28);
	IC(1);
L_12fc:;
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = rDI;
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4a), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x50);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	IC(24);
	CALL_OWN(0x18c5, 0x133b);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(2);
	CALLF(0x45f7, 0x0147, 0x1343);
	IC(1);
	goto L_1345;
L_1345:;
	IC(1);
	CALLF_PTR(0x6ff6, 0x1349);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(5)) {
		LOOP(0x1345);
		goto L_1345;
	}
	IC(1);
	goto L_134f;
L_134f:;
	push16(0);
	push16(0);
	push16(0);
	push16(0);
	IC(5);
	CALLF(0x45f7, 0x0533, 0x135c);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x134f);
		goto L_134f;
	}
	IC(1);
	goto L_16b8;
L_1366:;
	IC(1);
	CALLF(0x45f7, 0x01c5, 0x136b);
	push16(DGW(0xef28));
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x1374);
	rCX = pop16();
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x18));
	push16(ESW(0x16));
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4a);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x2), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x50);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x3f);
	push16(rAX);
	IC(28);
	CALLF(0x4699, 0x0684, 0x13c6);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0xa));
	push16(ESW(0x8));
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0xe));
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = rDI;
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4a), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x50);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(38);
	CALL_OWN(0x43c2, 0x1432);
	rSP = (uint16_t)alu_add(rSP, 0xe, 0, 2, 0x0);
	SET_BPW(-0x1a, rDX);
	SET_BPW(-0x1c, rAX);
	rAX = BPW(-0x1c);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0x1a)), 2, 0x3f);
	IC(6);
	if (cond(4))
		goto L_1466;
	push16(BPW(-0x1a));
	push16(BPW(-0x1c));
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x18));
	push16(ESW(0x16));
	IC(10);
	CALLF(0x0110, 0x584d, 0x1464);
	IC(1);
	goto L_14c1;
L_1466:;
	push16(DGW(0xef22));
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x146f);
	rCX = pop16();
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x18));
	push16(ESW(0x16));
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4a);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x2), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x50);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x3f);
	push16(rAX);
	IC(28);
	CALLF(0x4699, 0x0684, 0x14c1);
L_14c1:;
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	LOOP(0x12bf);
	goto L_12bf;
L_14c7:;
	SET_BPW(-0x1a, 0x1);
	IC(2);
	CALLF(0x45f7, 0x01c5, 0x14d1);
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	IC(1);
L_14d2:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x3e);
	push16(DGW(0xef28));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x14dc);
	rCX = pop16();
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0xe));
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4a);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x2), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x48);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x3f);
	push16(rAX);
	IC(29);
	CALL_OWN(0x4d75, 0x152a);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(rDI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(7);
	CALL_OWN(0x4fcb, 0x1539);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rSI = rAX;
	{ (void)alu_sub(rSI, 0xffff, 0, 2, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_1557;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0xe, rSI);
	IC(7);
	goto L_155c;
L_1557:;
	SET_BPW(-0x1a, 0x0);
	IC(1);
L_155c:;
	push16(DGW(0xef22));
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x1565);
	rCX = pop16();
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0xe));
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4a);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x2), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x48);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x3f);
	push16(rAX);
	IC(29);
	CALL_OWN(0x4d75, 0x15b3);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	(void)alu_sub(BPW(-0x1a), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_15e0;
	les_bx(0x6);
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0008)); (void)alu_sub(rd16(A), rAX, 0, 2, 0x3f); }
	IC(4);
	if (cond(14))
		goto L_15e0;
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0xa, 0, 2, 0x3f); }
	IC(7);
	if (cond(5))
		goto L_15e0;
	IC(1);
	LOOP(0x14d2);
	goto L_14d2;
L_15e0:;
	IC(1);
	CALLF(0x45f7, 0x0147, 0x15e5);
	IC(1);
	goto L_15e7;
L_15e7:;
	IC(1);
	CALLF_PTR(0x6ff6, 0x15eb);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(5)) {
		LOOP(0x15e7);
		goto L_15e7;
	}
	IC(1);
	goto L_15f1;
L_15f1:;
	push16(0);
	push16(0);
	push16(0);
	push16(0);
	IC(5);
	CALLF(0x45f7, 0x0533, 0x15fe);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x15f1);
		goto L_15f1;
	}
	IC(1);
	goto L_16b8;
L_1608:;
	IC(1);
	CALLF(0x45f7, 0x01c5, 0x160d);
	push16(BPW(-0x4));
	push16(rDI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(7);
	CALL_OWN(0x3ffd, 0x161c);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	CALLF(0x45f7, 0x0147, 0x1624);
	IC(1);
	goto L_1626;
L_1626:;
	IC(1);
	CALLF_PTR(0x6ff6, 0x162a);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(5)) {
		LOOP(0x1626);
		goto L_1626;
	}
	IC(1);
	goto L_1630;
L_1630:;
	push16(0);
	push16(0);
	push16(0);
	push16(0);
	IC(5);
	CALLF(0x45f7, 0x0533, 0x163d);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x1630);
		goto L_1630;
	}
	IC(1);
	goto L_16b8;
L_1646:;
	IC(1);
	CALLF(0x45f7, 0x01c5, 0x164b);
	push16(0);
	push16(rDI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(7);
	CALL_OWN(0x24a1, 0x1659);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(BPW(-0x2));
	push16(rDI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(8);
	CALL_OWN(0x4a2a, 0x166b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rDX = rDI;
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0xe, rAX);
	push16(0x1);
	push16(rDI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(14);
	CALL_OWN(0x24a1, 0x168e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	CALLF(0x45f7, 0x0147, 0x1696);
	IC(1);
	goto L_1698;
L_1698:;
	IC(1);
	CALLF_PTR(0x6ff6, 0x169c);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(5)) {
		LOOP(0x1698);
		goto L_1698;
	}
	IC(1);
	goto L_16a2;
L_16a2:;
	push16(0);
	push16(0);
	push16(0);
	push16(0);
	IC(5);
	CALLF(0x45f7, 0x0533, 0x16af);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x16a2);
		goto L_16a2;
	}
	IC(1);
	goto L_16b8;
L_16b8:;
	(void)alu_sub(BPW(-0x8), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_16c1;
	IC(1);
	goto L_1793;
L_16c1:;
	les_bx(0x6);
	rAX = ESW(0x18);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(ESW(0x1a)), 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_16ea;
	push16(BPW(0x8));
	push16(BPW(0x6));
	les_bx(0x6);
	IC(4);
	{ uint32_t a_ = LIN(sES, (uint16_t)(rBX + 0x18)); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x16db); }
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x8, rAX);
	(void)alu_sub(BPW(-0x8), 0x0, 0, 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_16ea;
	IC(1);
	goto L_1793;
L_16ea:;
	rAX = DGW(0x6fea);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0x6fec)), 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_16f6;
	IC(1);
	goto L_1790;
L_16f6:;
	(void)alu_sub(DGW(0x6fee), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_174b;
	les_bx(0x6);
	rDX = ESW(0x12);
	rAX = ESW(0x10);
	les_bx_ds(0x6fea);
	SET_ESW(0x12, rDX);
	SET_ESW(0x10, rAX);
	les_bx(0x6);
	SET_ESW(0x12, 0x0);
	SET_ESW(0x10, 0x0);
	rDX = DGW(0x6fec);
	rAX = DGW(0x6fea);
	SET_BPW(0x8, rDX);
	SET_BPW(0x6, rAX);
	IC(14);
	CALLF(0x45f7, 0x01c5, 0x1735);
	push16(0x7);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALL_OWN(0x039f, 0x1741);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(2);
	CALLF(0x45f7, 0x0147, 0x1749);
	IC(1);
	goto L_177e;
L_174b:;
	les_bx(0x6);
	rDX = ESW(0x12);
	rAX = ESW(0x10);
	les_bx_ds(0x6fea);
	SET_ESW(0x12, rDX);
	SET_ESW(0x10, rAX);
	les_bx(0x6);
	SET_ESW(0x12, 0x0);
	SET_ESW(0x10, 0x0);
	rDX = DGW(0x6fec);
	rAX = DGW(0x6fea);
	SET_BPW(0x8, rDX);
	SET_BPW(0x6, rAX);
	IC(13);
L_177e:;
	SET_DGW(0x6fec, 0x0);
	SET_DGW(0x6fea, 0x0);
	SET_DGW(0x6fee, 0x0);
	IC(3);
L_1790:;
	IC(1);
	LOOP(0x04ea);
	goto L_04ea;
L_1793:;
	IC(1);
	CALLF(0x45f7, 0x01c5, 0x1798);
	(void)alu_sub(BPW(0xa), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_17ab;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALL_OWN(0x033b, 0x17a8);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_17ab:;
	(void)alu_sub(BPW(-0x12), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_17b6;
	IC(1);
	CALLF(0x45f7, 0x0147, 0x17b6);
L_17b6:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 4029:17d0: a dialog and menu system routine (no calls) */
int rw_dlg_17d0(void)
{
	push16(rBP);
	rBP = rSP;
	rAX = 0x1;
	rBP = pop16();
	IC(5);
	return retf();
}

/* 4029:17da: a dialog and menu system routine (calls 3fe0:000d, 3ebb:000b, 1951) */
int rw_dlg_17da(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	(void)alu_sub(DGW(0x6fe8), 0x0, 0, 2, 0x3f);
	IC(5);
	if (cond(5))
		goto L_1815;
	les_bx(0x6);
	push16(ESW(0x6));
	les_bx(0x6);
	push16(ESW(0x4));
	les_bx(0x6);
	push16(ESW(0x2));
	les_bx(0x6);
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	IC(9);
	CALLF(0x3fe0, 0x000d, 0x1805);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	les_bx(0x6);
	SET_ESW(0x12, rDX);
	SET_ESW(0x10, rAX);
	IC(5);
	goto L_1824;
L_1815:;
	les_bx(0x6);
	SET_ESW(0x12, 0x0);
	SET_ESW(0x10, 0x0);
	IC(3);
L_1824:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x000e)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(3);
	if (cond(4))
		goto L_1864;
	push16(DGW(0xef28));
	les_bx(0x6);
	rAX = ESW(0x6);
	les_bx(0x6);
	rAX = (uint16_t)alu_sub(rAX, ESW(0x2), 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x4);
	les_bx(0x6);
	rAX = (uint16_t)alu_sub(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x3f);
	push16(rAX);
	les_bx(0x6);
	push16(ESW(0x2));
	les_bx(0x6);
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	IC(16);
	CALLF(0x3ebb, 0x000b, 0x1861);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	IC(1);
L_1864:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_189c;
L_1868:;
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	IC(6);
	{ uint32_t a_ = LIN(sES, (uint16_t)(rBX + 0x4)); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x187a); }
	rDX = rSI;
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x2, rAX);
	push16(rSI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(12);
	CALL_OWN(0x1951, 0x1898);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_189c:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0008)); (void)alu_sub(rd16(A), rSI, 0, 2, 0x38); }
	IC(3);
	if (cond(15)) {
		LOOP(0x1868);
		goto L_1868;
	}
	les_bx(0x6);
	rAX = ESW(0x14);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(ESW(0x16)), 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_18c2;
	push16(BPW(0x8));
	push16(BPW(0x6));
	les_bx(0x6);
	IC(4);
	{ uint32_t a_ = LIN(sES, (uint16_t)(rBX + 0x14)); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x18bf); }
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_18c2:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 4029:1951: a dialog and menu system routine (calls 3fb1:028f, 4699:0684, 3ebb:000b, 3ebb:0180, 3edc:036b, 004c and more; floating point; calls through a pointer) */
int rw_dlg_1951(void)
{
	enter(0x8);
	push16(rSI);
	push16(rDI);
	rDI = BPW(0xa);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rBX = (uint16_t)(rd16(LIN(sES, rBX)));
	{ (void)alu_sub(rBX, 0xa, 0, 2, 0x3f); }
	IC(12);
	if (cond(6))
		goto L_1973;
	IC(1);
	goto L_2485;
L_1973:;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	IC(2);
	{ uint16_t t = rd16(LIN(sCS, (uint16_t)(rBX + 0x248b)));
	switch (t) {
	case 0x197a:
		goto L_197a;
	case 0x19f3:
		goto L_19f3;
	case 0x1b79:
		goto L_1b79;
	case 0x1c3f:
		goto L_1c3f;
	case 0x202d:
		goto L_202d;
	case 0x1ee4:
		goto L_1ee4;
	case 0x2267:
		goto L_2267;
	case 0x2485:
		goto L_2485;
	case 0x2334:
		goto L_2334;
	case 0x2184:
		goto L_2184;
	default: break;
	}
	return jump_any(0x4029, t); }
L_197a:;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(7);
	if (cond(4))
		goto L_1995;
	push16(DGW(0xef22));
	IC(2);
	goto L_1999;
L_1995:;
	push16(DGW(0xef24));
	IC(1);
L_1999:;
	IC(1);
	CALLF(0x3fb1, 0x028f, 0x199e);
	rCX = pop16();
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x14));
	push16(ESW(0x12));
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4a);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x2), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x48);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x3f);
	push16(rAX);
	IC(27);
	CALLF(0x4699, 0x0684, 0x19ed);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_2487;
L_19f3:;
	push16(DGW(0xef28));
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4e);
	rDX = rDI;
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_sub(rAX, ESW(0x4a), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4c);
	rDX = rDI;
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_sub(rAX, ESW(0x48), 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = rDI;
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4a), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x48);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x3f);
	push16(rAX);
	IC(46);
	CALLF(0x3ebb, 0x000b, 0x1a79);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x12);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(ESW(0x14)), 2, 0x3f);
	IC(9);
	if (cond(5))
		goto L_1a97;
	IC(1);
	goto L_1b76;
L_1a97:;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(7);
	if (cond(4))
		goto L_1ab2;
	push16(DGW(0xef22));
	IC(2);
	goto L_1b18;
L_1ab2:;
	push16(DGW(0xef2e));
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x1abb);
	rCX = pop16();
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x14));
	push16(ESW(0x12));
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4a);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x2), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0x6e28), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x48);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x6, 0, 2, 0x3f);
	push16(rAX);
	IC(29);
	CALLF(0x4699, 0x0684, 0x1b11);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xef24));
	IC(2);
L_1b18:;
	IC(1);
	CALLF(0x3fb1, 0x028f, 0x1b1d);
	rCX = pop16();
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x14));
	push16(ESW(0x12));
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4a);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x2), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0x6e28), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x48);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	IC(29);
	CALLF(0x4699, 0x0684, 0x1b73);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(1);
L_1b76:;
	IC(1);
	goto L_2487;
L_1b79:;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x48);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	SET_BPW(-0x4, rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4a);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x2), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xb, 0, 2, 0x0);
	SET_BPW(-0x6, rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(26);
	if (cond(4))
		goto L_1bce;
	push16(DGW(0xef22));
	IC(2);
	goto L_1bd2;
L_1bce:;
	push16(DGW(0xef24));
	IC(1);
L_1bd2:;
	IC(1);
	CALLF(0x3fb1, 0x028f, 0x1bd7);
	rCX = pop16();
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x14));
	push16(ESW(0x12));
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4a);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x2), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x48);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x8, 0, 2, 0x3f);
	push16(rAX);
	IC(28);
	CALLF(0x4699, 0x0684, 0x1c29);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(rDI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(6);
	CALL_OWN(0x004c, 0x1c37);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(rDX);
	push16(rAX);
	IC(4);
	goto L_1d24;
L_1c3f:;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x48);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	SET_BPW(-0x4, rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4a);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x2), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xb, 0, 2, 0x0);
	SET_BPW(-0x6, rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(26);
	if (cond(4))
		goto L_1c94;
	push16(DGW(0xef22));
	IC(2);
	goto L_1c98;
L_1c94:;
	push16(DGW(0xef24));
	IC(1);
L_1c98:;
	IC(1);
	CALLF(0x3fb1, 0x028f, 0x1c9d);
	rCX = pop16();
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x14));
	push16(ESW(0x12));
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4a);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x2), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x48);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x8, 0, 2, 0x3f);
	push16(rAX);
	IC(28);
	CALLF(0x4699, 0x0684, 0x1cef);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001a)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	push16(sES);
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rSI = (uint16_t)alu_add(rSI, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rSI + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rAX = (uint16_t)(rd16(LIN(sES, (uint16_t)(rSI + 0x000e))));
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	sES = pop16();
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	IC(19);
L_1d24:;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4a);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x2), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x50);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x3f);
	push16(rAX);
	IC(19);
	CALLF(0x4699, 0x0684, 0x1d5c);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(DGW(0xef32));
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_add(rAX, 0xfffa, 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_add(rAX, 0x6, 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(-0x4));
	IC(10);
	CALLF_PTR(0xef0c, 0x1d78);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(DGW(0xef26));
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_add(rAX, 0xfff9, 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(-0x4));
	IC(7);
	CALLF_PTR(0xeef4, 0x1d8d);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xef26));
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_add(rAX, 0xfff8, 0, 2, 0x1);
	push16(rAX);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	push16(rAX);
	IC(9);
	CALLF_PTR(0xeef4, 0x1da4);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xef26));
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_add(rAX, 0xfff7, 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x3f);
	push16(rAX);
	IC(9);
	CALLF_PTR(0xeef4, 0x1dbd);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xef26));
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_add(rAX, 0xfff6, 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_add(rAX, 0x3, 0, 2, 0x3f);
	push16(rAX);
	IC(9);
	CALLF_PTR(0xeef4, 0x1dd6);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xef30));
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_add(rAX, 0xfff7, 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_add(rAX, 0x4, 0, 2, 0x3f);
	push16(rAX);
	IC(9);
	CALLF_PTR(0xeef4, 0x1def);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xef30));
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_add(rAX, 0xfff8, 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	IC(9);
	CALLF_PTR(0xeef4, 0x1e08);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xef30));
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_add(rAX, 0xfff9, 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_add(rAX, 0x6, 0, 2, 0x3f);
	push16(rAX);
	IC(9);
	CALLF_PTR(0xeef4, 0x1e21);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xef2e));
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_add(rAX, 0xfffc, 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_add(rAX, 0x6, 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(-0x4));
	IC(10);
	CALLF_PTR(0xef0c, 0x1e3d);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(DGW(0xef26));
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_add(rAX, 0xfffd, 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(-0x4));
	IC(7);
	CALLF_PTR(0xeef4, 0x1e52);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xef26));
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x1);
	push16(rAX);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	push16(rAX);
	IC(9);
	CALLF_PTR(0xeef4, 0x1e69);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xef26));
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x3f);
	push16(rAX);
	IC(9);
	CALLF_PTR(0xeef4, 0x1e80);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xef30));
	push16(BPW(-0x6));
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_add(rAX, 0x3, 0, 2, 0x3f);
	push16(rAX);
	IC(7);
	CALLF_PTR(0xeef4, 0x1e95);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xef30));
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_add(rAX, 0x4, 0, 2, 0x3f);
	push16(rAX);
	IC(9);
	CALLF_PTR(0xeef4, 0x1eac);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xef30));
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	IC(9);
	CALLF_PTR(0xeef4, 0x1ec5);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xef30));
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_add(rAX, 0xfffd, 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_add(rAX, 0x6, 0, 2, 0x3f);
	push16(rAX);
	IC(9);
	CALLF_PTR(0xeef4, 0x1ede);
L_1ede:;
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(2);
	goto L_2487;
L_1ee4:;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(7);
	if (cond(4))
		goto L_1eff;
	push16(DGW(0xef22));
	IC(2);
	goto L_1f03;
L_1eff:;
	push16(DGW(0xef24));
	IC(1);
L_1f03:;
	IC(1);
	CALLF(0x3fb1, 0x028f, 0x1f08);
	rCX = pop16();
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x14));
	push16(ESW(0x12));
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4a);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x2), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x48);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x8, 0, 2, 0x3f);
	push16(rAX);
	IC(28);
	CALLF(0x4699, 0x0684, 0x1f5a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = rDI;
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4a), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xb, 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x50);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xb, 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = rDI;
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4a), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x50);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x3f);
	push16(rAX);
	IC(40);
	CALLF(0x3ebb, 0x0180, 0x1fce);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x000e)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(8);
	if (cond(4))
		goto L_202a;
	push16(DGW(0xef2c));
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = rDI;
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4a), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x50);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	IC(23);
	CALL_OWN(0x18c5, 0x2027);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(1);
L_202a:;
	IC(1);
	goto L_2487;
L_202d:;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(7);
	if (cond(4))
		goto L_2048;
	push16(DGW(0xef22));
	IC(2);
	goto L_204c;
L_2048:;
	push16(DGW(0xef24));
	IC(1);
L_204c:;
	IC(1);
	CALLF(0x3fb1, 0x028f, 0x2051);
	rCX = pop16();
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x12);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(ESW(0x14)), 2, 0x8);
	IC(9);
	if (cond(4))
		goto L_20be;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x14));
	push16(ESW(0x12));
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4a);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x2), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x48);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x8, 0, 2, 0x3f);
	push16(rAX);
	IC(27);
	CALLF(0x4699, 0x0684, 0x20bb);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_20be:;
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = rDI;
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4e), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4c);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = rDI;
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4a), 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x50);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x3f);
	push16(rAX);
	IC(38);
	CALLF(0x3ebb, 0x0180, 0x212a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x18));
	push16(ESW(0x16));
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4a);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x2), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x50);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x3f);
	push16(rAX);
	IC(28);
	CALLF(0x4699, 0x0684, 0x217e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_2487;
L_2184:;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(7);
	if (cond(4))
		goto L_219f;
	push16(DGW(0xef22));
	IC(2);
	goto L_21a3;
L_219f:;
	push16(DGW(0xef24));
	IC(1);
L_21a3:;
	IC(1);
	CALLF(0x3fb1, 0x028f, 0x21a8);
	rCX = pop16();
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = rDI;
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4e), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4c);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = rDI;
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4a), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x48);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x3f);
	push16(rAX);
	IC(38);
	CALLF(0x3ebb, 0x0180, 0x2214);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0xe));
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4a);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x2), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x48);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x3f);
	push16(rAX);
	IC(29);
	CALL_OWN(0x4d75, 0x2264);
	IC(1);
	LOOP(0x1ede);
	goto L_1ede;
L_2267:;
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = rDI;
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4e), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4c);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = rDI;
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4e), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfffc, 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x48);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x3f);
	push16(rAX);
	IC(38);
	CALLF(0x3ebb, 0x0180, 0x22d5);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = rDI;
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4e), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfff9, 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001e)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	push16(sES);
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rSI = (uint16_t)alu_add(rSI, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rSI + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rAX = (uint16_t)(rd16(LIN(sES, (uint16_t)(rSI + 0x000e))));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	sES = pop16();
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x3f);
	push16(rAX);
	IC(34);
	CALL_OWN(0x5524, 0x232e);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_2487;
L_2334:;
	push16(DGW(0xef22));
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x233d);
	rCX = pop16();
	SET_BPW(-0x2, 0x0);
	IC(3);
	goto L_2443;
L_2346:;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001a)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001e)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x2), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001e)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x3f);
	push16(rAX);
	IC(42);
	CALLF(0x4699, 0x0684, 0x23bb);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001e)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x0);
	SET_BPW(-0x4, rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001e)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x2), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	SET_BPW(-0x6, rAX);
	push16(DGW(0xef2c));
	push16(DGW(0x6ff2));
	push16(BPW(-0x6));
	push16(BPW(-0x4));
	IC(37);
	CALLF(0x3edc, 0x036b, 0x2427);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xef24));
	push16(DGW(0x6ff4));
	push16(BPW(-0x6));
	push16(BPW(-0x4));
	IC(6);
	CALLF(0x3edc, 0x036b, 0x243d);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(2);
L_2443:;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x20);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x36)));
	rAX = BPW(-0x2);
	SET_BPW(-0x8, rAX);
	x87_fild_m16(SSA(rBP - 0x8));
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x8));
	rAX = BPW(-0x8);
	exec_sahf();
	IC(15);
	if (cond(3))
		goto L_2472;
	IC(1);
	LOOP(0x2346);
	goto L_2346;
L_2472:;
	push16(0x1);
	push16(rDI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(7);
	CALL_OWN(0x24a1, 0x2480);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_2487;
L_2485:;
	IC(1);
	goto L_2487;
L_2487:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 4029:24a1: a dialog and menu system routine (calls 3edc:036b) */
int rw_dlg_24a1(void)
{
	enter(0x4);
	push16(rSI);
	push16(rDI);
	rSI = BPW(0xa);
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rDI = ESW(0xe);
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001e)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001e)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x2), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x0);
	SET_BPW(-0x4, rAX);
	(void)alu_sub(BPW(0xc), 0x0, 0, 2, 0x3f);
	IC(43);
	if (cond(4))
		goto L_251b;
	rAX = DGW(0xef26);
	IC(2);
	goto L_251e;
L_251b:;
	rAX = DGW(0xef24);
	IC(1);
L_251e:;
	push16(rAX);
	push16(DGW(0x6ff4));
	push16(BPW(-0x4));
	push16(BPW(-0x2));
	IC(5);
	CALLF(0x3edc, 0x036b, 0x252e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(5);
	return retf();
}

/* 4029:2535: a dialog and menu system routine (calls crt_57de) */
int rw_dlg_2535(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x4);
	push16(rSI);
	a_[2] = 0x7e;
	a_[1] = BPW(0x8);
	a_[0] = BPW(0x6);
	IC(6);
	LIB_CALL(3, L_STRCHR, CALLF(0x0110, 0x57de, 0x2547), 0x2547, lib_strchr(FP(a_[1], a_[0]), a_[2]));
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0x2)), 2, 0x3f);
	IC(6);
	if (cond(4))
		goto L_256d;
	les_bx(-0x4);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0001))));
	rAH = (uint8_t)(0x0);
	rSI = rAX;
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rSI + 0x6ee8))));
	rAH = (uint8_t)(0x0);
	rSI = rAX;
	IC(8);
	goto L_2570;
L_256d:;
	rSI = 0x20;
	IC(1);
L_2570:;
	rAX = rSI;
	IC(2);
	goto L_2574;
L_2574:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* 4029:2577: a dialog and menu system routine (calls crt_1c5a, 4699:0b87, 4025:000e) */
int rw_dlg_2577(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rDI = BPW(0xa);
	push16(0x5a);
	IC(7);
	CALLF(0x0110, 0x1c5a, 0x2586);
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
	wr16(LIN(sES, rBX), 0x0);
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
	rDX = BPW(0x14);
	rAX = BPW(0x12);
	SET_ESW(0x6, rDX);
	SET_ESW(0x4, rAX);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x48, rDI);
	push16(BPW(0x10));
	push16(BPW(0xe));
	IC(42);
	CALLF(0x4699, 0x0b87, 0x2612);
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
	IC(29);
	CALLF(0x4025, 0x000e, 0x2670);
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
	SET_ESW(0x54, 0x0);
	SET_ESW(0x52, 0x0);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0008)); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	IC(23);
	goto L_26be;
L_26be:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 4029:2862: a dialog and menu system routine (calls crt_1c5a) */
int rw_dlg_2862(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(0x5a);
	IC(5);
	CALLF(0x0110, 0x1c5a, 0x286d);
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
	wr16(LIN(sES, rBX), 0x9);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = BPW(0xa);
	SET_ESW(0xc, rAX);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rDX = BPW(0xe);
	rAX = BPW(0xc);
	SET_ESW(0x6, rDX);
	SET_ESW(0x4, rAX);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = BPW(0x10);
	SET_ESW(0xe, rAX);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x48, 0x1);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x4a, 0x1);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x4c, 0x0);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x4e, 0x0);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x1);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rDX = BPW(0x14);
	rAX = BPW(0x12);
	SET_ESW(0x54, rDX);
	SET_ESW(0x52, rAX);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0008)); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	IC(85);
	goto L_2988;
L_2988:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 4029:2a9b: a dialog and menu system routine (calls crt_1c5a, 4699:0b87, 4025:000e, 2535) */
int rw_dlg_2a9b(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rDI = BPW(0xc);
	rDI = (uint16_t)alu_sub(rDI, DGW(0x6e28), 0, 2, 0x3f);
	push16(0x5a);
	IC(8);
	CALLF(0x0110, 0x1c5a, 0x2aae);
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
	wr16(LIN(sES, rBX), 0x1);
	push16(BPW(0x14));
	push16(BPW(0x12));
	IC(19);
	CALL_OWN(0x2535, 0x2ae8);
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
	rDX = BPW(0x18);
	rAX = BPW(0x16);
	SET_ESW(0x6, rDX);
	SET_ESW(0x4, rAX);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x10, 0x0);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = BPW(0x1a);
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
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x4a, rDI);
	(void)alu_sub(BPW(0xe), 0xffff, 0, 2, 0x3f);
	IC(50);
	if (cond(5))
		goto L_2ba1;
	push16(BPW(0x14));
	push16(BPW(0x12));
	IC(3);
	CALLF(0x4699, 0x0b87, 0x2b98);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x0);
	SET_BPW(0xe, rAX);
	IC(3);
L_2ba1:;
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_add(rAX, BPW(0xe), 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	SET_ESW(0x4c, rAX);
	(void)alu_sub(BPW(0x10), 0xffff, 0, 2, 0x8);
	IC(12);
	if (cond(5))
		goto L_2bd8;
	if (unlikely(hal_on) && hal_run(HAL_big_scr1))
		goto L_2bcb;
	(void)alu_sub(DGW(0xef3a), 0x12c, 0, 2, 0x30);
	IC(1);
L_2bcb:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_scr1);
	IC(1);
	if (cond(13))
		goto L_2bd2;
	rAX = 0x11;
	IC(2);
	goto L_2bd5;
L_2bd2:;
	rAX = 0x13;
	IC(1);
L_2bd5:;
	SET_BPW(0x10, rAX);
	IC(1);
L_2bd8:;
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, BPW(0x10), 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	SET_ESW(0x4e, rAX);
	rAX = BPW(0x12);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x14)), 2, 0x3f);
	IC(13);
	if (cond(4))
		goto L_2c0d;
	push16(BPW(0x14));
	push16(BPW(0x12));
	IC(3);
	CALLF(0x4025, 0x000e, 0x2c08);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_2c11;
L_2c0d:;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(2);
L_2c11:;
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
	rDX = BPW(0x1e);
	rAX = BPW(0x1c);
	SET_ESW(0x54, rDX);
	SET_ESW(0x52, rAX);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0008)); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	IC(24);
	goto L_2c5e;
L_2c5e:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 4029:2c62: a dialog and menu system routine (calls 46f1) */
int rw_dlg_2c62(void)
{
	enter(0x4);
	push16(rSI);
	rSI = BPW(0xa);
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4c);
	rDX = rSI;
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_sub(rAX, ESW(0x48), 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	les_bx(0x6);
	rAX = ESW(0x4);
	les_bx(0x6);
	rAX = (uint16_t)alu_sub(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x2), 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	SET_BPW(-0x4, rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_sub(rAX, ESW(0x48), 0, 2, 0x3f);
	push16(rAX);
	push16(rSI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(38);
	CALL_OWN(0x46f1, 0x2cc9);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_2cce;
L_2cce:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* 4029:2cd1: a dialog and menu system routine (calls crt_1c5a, 4699:0b87, ftol, 3f60:00f0, crt_584d, crt_5754 and more; floating point) */
int rw_dlg_2cd1(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rDI = BPW(0x36);
	push16(0x5a);
	IC(7);
	CALLF(0x0110, 0x1c5a, 0x2ce0);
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
	wr16(LIN(sES, rBX), 0x2);
	push16(BPW(0x10));
	push16(BPW(0xe));
	IC(19);
	CALL_OWN(0x2535, 0x2d1a);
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
	SET_ESW(0x10, 0x0);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(SSA(rBP + 0x16));
	x87_fst_m64(LIN(sES, (uint16_t)(rBX + 0x26)), 1);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(SSA(rBP + 0x26));
	x87_fst_m64(LIN(sES, (uint16_t)(rBX + 0x36)), 1);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(SSA(rBP + 0x1e));
	x87_fst_m64(LIN(sES, (uint16_t)(rBX + 0x2e)), 1);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(SSA(rBP + 0x2e));
	x87_fst_m64(LIN(sES, (uint16_t)(rBX + 0x3e)), 1);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x46, rDI);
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
	rAX = BPW(0xc);
	SET_ESW(0x4a, rAX);
	push16(BPW(0x10));
	push16(BPW(0xe));
	IC(87);
	CALLF(0x4699, 0x0b87, 0x2e3c);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(0xa), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x0);
	les_bx(0x6);
	rDX = ESW(0x8);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x50, rAX);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x3f);
	IC(12);
	if (cond(5))
		goto L_2e83;
	x87_fld_m64(SSA(rBP + 0x26));
	IC(2);
	GAME_STACK_PUSHED(0x2e69); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rDX);
	push16(rAX);
	IC(3);
	CALLF(0x3f60, 0x00f0, 0x2e70);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	a_[3] = rDX;
	a_[2] = rAX;
	a_[1] = sDS;
	a_[0] = 0xf05a;
	IC(6);
	LIB_CALL(4, L_STRCPY, CALLF(0x0110, 0x584d, 0x2e7e), 0x2e7e, lib_strcpy(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	(void)alu_add((uint16_t)(rSP - 0x8), 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_2ea1;
L_2e83:;
	x87_fld_m64(SSA(rBP + 0x26));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0xc), 1);
	push16(rDI);
	push16(sDS);
	push16(0x7000);
	push16(sDS);
	push16(0xf05a);
	IC(10);
	CALLF(0x0110, 0x5754, 0x2e9e);
	rSP = (uint16_t)alu_add(rSP, 0x12, 0, 2, 0x3f);
	IC(1);
L_2ea1:;
	push16(sDS);
	push16(0xf05a);
	IC(3);
	CALLF(0x4699, 0x0b87, 0x2eaa);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx(0x6);
	rDX = ESW(0x8);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x50), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x0);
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
	rAX = BPW(0xc);
	rAX = (uint16_t)alu_add(rAX, 0xb, 0, 2, 0x3f);
	SET_ESW(0x4e, rAX);
	push16(BPW(0x10));
	push16(BPW(0xe));
	IC(28);
	CALLF(0x4025, 0x000e, 0x2f06);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx(0x6);
	rBX = ESW(0x8);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rSI = (uint16_t)alu_add(rSI, rBX, 0, 2, 0x1);
	{ uint32_t A = LIN(sES, (uint16_t)(rSI + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x14, rDX);
	SET_ESW(0x12, rAX);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0008)); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	IC(15);
	goto L_2f35;
L_2f35:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 4029:30be: a dialog and menu system routine (calls crt_5902, 0110:175b, crt_1c5a, 4699:0b87, crt_1e97, crt_584d and more) */
int rw_dlg_30be(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rDI = BPW(0x1e);
	rAX = BPW(0xe);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x10)), 2, 0x3f);
	IC(8);
	if (cond(5))
		goto L_30d6;
	SET_BPW(0x10, sDS);
	SET_BPW(0xe, 0x7006);
	IC(2);
L_30d6:;
	a_[1] = BPW(0x18);
	a_[0] = BPW(0x16);
	IC(3);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x30e1), 0x30e1, lib_strlen(FP(a_[1], a_[0])));
	{ (void)alu_sub(rAX, rDI, 0, 2, 0x3f); }
	IC(3);
	if (cond(6))
		goto L_30f0;
	push16(0x1);
	IC(2);
	CALLF(0x0110, 0x175b, 0x30ef);
	rCX = pop16();
	IC(1);
L_30f0:;
	push16(0x5a);
	IC(2);
	CALLF(0x0110, 0x1c5a, 0x30f7);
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
	wr16(LIN(sES, rBX), 0x4);
	push16(BPW(0x10));
	push16(BPW(0xe));
	IC(19);
	CALL_OWN(0x2535, 0x3131);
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
	rDX = BPW(0x1c);
	rAX = BPW(0x1a);
	SET_ESW(0xa, rDX);
	SET_ESW(0x8, rAX);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0xe, rDI);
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
	rAX = BPW(0xc);
	SET_ESW(0x4a, rAX);
	a_[1] = BPW(0x10);
	a_[0] = BPW(0xe);
	IC(54);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x31e3), 0x31e3, lib_strlen(FP(a_[1], a_[0])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_3202;
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = BPW(0xa);
	IC(8);
	goto L_3229;
L_3202:;
	push16(BPW(0x10));
	push16(BPW(0xe));
	IC(3);
	CALLF(0x4699, 0x0b87, 0x320d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(0xa), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x0);
	les_bx(0x6);
	rDX = ESW(0x8);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	IC(9);
L_3229:;
	SET_ESW(0x50, rAX);
	push16(sDS);
	push16(0x7007);
	IC(4);
	CALLF(0x4699, 0x0b87, 0x3236);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	alu_mul1(1, rDI, 2, 0x0);
	les_bx(0x6);
	rDX = ESW(0x8);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x50), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x3, 0, 2, 0x0);
	les_bx(0x6);
	rDX = ESW(0x8);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x4c, rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	push16(rAX);
	IC(21);
	CALLF(0x0110, 0x1e97, 0x3276);
	rCX = pop16();
	les_bx(0x6);
	rBX = ESW(0x8);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rSI = (uint16_t)alu_add(rSI, rBX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rSI + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x18, rDX);
	SET_ESW(0x16, rAX);
	rAX = BPW(0x16);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x18)), 2, 0x8);
	IC(12);
	if (cond(5))
		goto L_32b7;
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0016)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	wr8(LIN(sES, rBX), (uint8_t)(0x0));
	IC(9);
	goto L_32e0;
L_32b7:;
	push16(BPW(0x18));
	push16(BPW(0x16));
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x18));
	push16(ESW(0x16));
	IC(11);
	CALLF(0x0110, 0x584d, 0x32dd);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_32e0:;
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = BPW(0xc);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x3f);
	SET_ESW(0x4e, rAX);
	push16(BPW(0x10));
	push16(BPW(0xe));
	IC(12);
	CALLF(0x4025, 0x000e, 0x3308);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx(0x6);
	rBX = ESW(0x8);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rSI = (uint16_t)alu_add(rSI, rBX, 0, 2, 0x1);
	{ uint32_t A = LIN(sES, (uint16_t)(rSI + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x14, rDX);
	SET_ESW(0x12, rAX);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0008)); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	IC(15);
	goto L_3337;
L_3337:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 4029:36db: a dialog and menu system routine (no calls) */
int rw_dlg_36db(void)
{
	if (unlikely(hal_on) && hal_run(HAL_dlg_layout))
		return 1;
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	rDI = rAX;
	rCX = rAX;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	IC(9);
	goto L_374d;
L_36ea:;
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x9, 0, 2, 0x8); }
	IC(7);
	if (cond(5))
		goto L_3700;
	IC(1);
	goto L_374c;
L_3700:;
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x004c)); (void)alu_sub(rd16(A), rCX, 0, 2, 0x38); }
	IC(7);
	if (cond(14))
		goto L_3726;
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rCX = ESW(0x4c);
	IC(6);
L_3726:;
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x004e)); (void)alu_sub(rd16(A), rDI, 0, 2, 0x38); }
	IC(7);
	if (cond(14))
		goto L_374c;
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rDI = ESW(0x4e);
	IC(6);
L_374c:;
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	IC(1);
L_374d:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0008)); (void)alu_sub(rd16(A), rDX, 0, 2, 0x38); }
	IC(3);
	if (cond(15)) {
		LOOP(0x36ea);
		goto L_36ea;
	}
	les_bx(0x6);
	push16(sES);
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rAX = (uint16_t)(rd16(LIN(sES, rSI)));
	rAX = (uint16_t)alu_add(rAX, rCX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(0xa), 0, 2, 0x0);
	sES = pop16();
	SET_ESW(0x4, rAX);
	les_bx(0x6);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(0xa), 0, 2, 0x3f);
	les_bx(0x6);
	SET_ESW(0x6, rAX);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(18);
	return retf();
}

/* 4029:3781: a dialog and menu system routine (no calls) */
int rw_dlg_3781(void)
{
	push16(rBP);
	rBP = rSP;
	les_bx(0xa);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	les_bx(0x6);
	wr16(LIN(sES, rBX), rAX);
	les_bx(0xa);
	rAX = ESW(0x4);
	les_bx(0x6);
	SET_ESW(0x4, rAX);
	les_bx(0xa);
	rAX = ESW(0x2);
	les_bx(0x6);
	SET_ESW(0x2, rAX);
	les_bx(0xa);
	rAX = ESW(0x6);
	les_bx(0x6);
	SET_ESW(0x6, rAX);
	rBP = pop16();
	IC(20);
	return retf();
}

/* 4029:37bc: a dialog and menu system routine (calls 1951) */
int rw_dlg_37bc(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(6);
	goto L_380e;
L_37c5:;
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	IC(6);
	{ uint32_t a_ = LIN(sES, (uint16_t)(rBX + 0x4)); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x37d7); }
	rDI = rAX;
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); (void)alu_sub(rd16(A), rDI, 0, 2, 0x8); }
	IC(8);
	if (cond(4))
		goto L_380d;
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x2, rDI);
	push16(rSI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(11);
	CALL_OWN(0x1951, 0x380a);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_380d:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_380e:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0008)); (void)alu_sub(rd16(A), rSI, 0, 2, 0x3f); }
	IC(3);
	if (cond(15)) {
		LOOP(0x37c5);
		goto L_37c5;
	}
	IC(1);
	goto L_3819;
L_3819:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 4029:3a81: a dialog and menu system routine (calls crt_1c5a, crt_1e97, 4699:0b87, 2535; floating point) */
int rw_dlg_3a81(void)
{
	enter(0xa);
	push16(rSI);
	push16(rDI);
	IC(3);
	if (unlikely(hal_on) && hal_run(HAL_big_scr2))
		goto L_3a8d;
	(void)alu_sub(DGW(0xef3a), 0xd2, 0, 2, 0x3f);
	IC(1);
L_3a8d:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_scr2);
	IC(1);
	if (cond(13))
		goto L_3a9b;
	SET_DGW(0x6ff2, 0x3);
	SET_DGW(0x6ff4, 0x2);
	IC(2);
L_3a9b:;
	push16(0x5a);
	IC(2);
	CALLF(0x0110, 0x1c5a, 0x3aa2);
	rCX = pop16();
	les_bx(0x6);
	rBX = ESW(0x8);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rSI = (uint16_t)alu_add(rSI, rBX, 0, 2, 0x0);
	wr16(LIN(sES, (uint16_t)(rSI + 0x0022)), rDX);
	wr16(LIN(sES, (uint16_t)(rSI + 0x0020)), rAX);
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	push16(rAX);
	IC(12);
	CALLF(0x0110, 0x1e97, 0x3ac5);
	rCX = pop16();
	les_bx(0x6);
	rBX = ESW(0x8);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rSI = (uint16_t)alu_add(rSI, rBX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rSI + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x24, rDX);
	SET_ESW(0x22, rAX);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(11);
	goto L_3b1e;
L_3ae5:;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x10);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	IC(8);
	CALL_OWN(0x2535, 0x3afa);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx(0x6);
	rDX = ESW(0x8);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0022)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rDX = rDI;
	rDX = (uint16_t)alu_add(rDX, rDX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	wr16(LIN(sES, rBX), rAX);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(13);
L_3b1e:;
	{ (void)alu_sub(rDI, BPW(0xa), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x3ae5);
		goto L_3ae5;
	}
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	wr16(LIN(sES, rBX), 0x8);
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
	rDX = BPW(0x16);
	rAX = BPW(0x14);
	SET_ESW(0x6, rDX);
	SET_ESW(0x4, rAX);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = BPW(0x18);
	SET_ESW(0xe, rAX);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = BPW(0xa);
	SET_BPW(-0xa, rAX);
	x87_fild_m16(SSA(rBP - 0xa));
	x87_fst_m64(LIN(sES, (uint16_t)(rBX + 0x36)), 1);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rDX = BPW(0xe);
	rAX = BPW(0xc);
	SET_ESW(0x20, rDX);
	SET_ESW(0x1e, rAX);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rDX = BPW(0x12);
	rAX = BPW(0x10);
	SET_ESW(0x1c, rDX);
	SET_ESW(0x1a, rAX);
	les_bx(0xc);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	SET_BPW(-0x2, rAX);
	les_bx(0xc);
	rAX = ESW(0x2);
	SET_BPW(-0x4, rAX);
	les_bx(0x10);
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	IC(73);
	CALLF(0x4699, 0x0b87, 0x3c17);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx(0xc);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x0);
	SET_BPW(-0x6, rAX);
	les_bx(0xc);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_add(rAX, 0xb, 0, 2, 0x0);
	SET_BPW(-0x8, rAX);
	rDI = 0x1;
	IC(11);
	goto L_3d0c;
L_3c39:;
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0xc);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	{ (void)alu_sub(rAX, BPW(-0x2), 0, 2, 0x30); }
	IC(8);
	if (cond(13))
		goto L_3c5d;
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0xc);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	SET_BPW(-0x2, rAX);
	IC(7);
L_3c5d:;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x10);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	IC(7);
	CALLF(0x4699, 0x0b87, 0x3c73);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDX = rDI;
	rDX = (uint16_t)alu_add(rDX, rDX, 0, 2, 0x0);
	rDX = (uint16_t)alu_add(rDX, rDX, 0, 2, 0x0);
	les_bx(0xc);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(-0x6), 0, 2, 0x38); }
	IC(10);
	if (cond(14))
		goto L_3cb9;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x10);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	IC(7);
	CALLF(0x4699, 0x0b87, 0x3ca2);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDX = rDI;
	rDX = (uint16_t)alu_add(rDX, rDX, 0, 2, 0x0);
	rDX = (uint16_t)alu_add(rDX, rDX, 0, 2, 0x0);
	les_bx(0xc);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x0);
	SET_BPW(-0x6, rAX);
	IC(9);
L_3cb9:;
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0xc);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	{ (void)alu_sub(rAX, BPW(-0x4), 0, 2, 0x30); }
	IC(9);
	if (cond(13))
		goto L_3cdf;
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0xc);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	SET_BPW(-0x4, rAX);
	IC(8);
L_3cdf:;
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0xc);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, 0xb, 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(-0x8), 0, 2, 0x38); }
	IC(10);
	if (cond(14))
		goto L_3d0b;
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0xc);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, 0xb, 0, 2, 0x0);
	SET_BPW(-0x8, rAX);
	IC(9);
L_3d0b:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(1);
L_3d0c:;
	{ (void)alu_sub(rDI, BPW(0xa), 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_3d14;
	IC(1);
	LOOP(0x3c39);
	goto L_3c39;
L_3d14:;
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = BPW(-0x2);
	SET_ESW(0x48, rAX);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = BPW(-0x4);
	SET_ESW(0x4a, rAX);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = BPW(-0x6);
	SET_ESW(0x4c, rAX);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x1);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = BPW(-0x8);
	SET_ESW(0x4e, rAX);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0008)); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	IC(38);
	goto L_3d8d;
L_3d8d:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 4029:3d91: a dialog and menu system routine (calls 46f1) */
int rw_dlg_3d91(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0xa);
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4c);
	rDX = rSI;
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_sub(rAX, ESW(0x48), 0, 2, 0x0);
	les_bx(0x6);
	rDX = ESW(0x4);
	les_bx(0x6);
	rDX = (uint16_t)alu_sub(rDX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x0);
	rDI = rDX;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	rDX = rSI;
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_sub(rAX, ESW(0x48), 0, 2, 0x3f);
	rDI = rAX;
	push16(rDI);
	push16(rSI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(39);
	CALL_OWN(0x46f1, 0x3df3);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(5);
	return retf();
}

/* 4029:3dfa: a dialog and menu system routine (calls 3f70:000d, crt_1c5a, 2535; floating point) */
int rw_dlg_3dfa(void)
{
	enter(0x2);
	push16(rSI);
	push16(rDI);
	rDI = BPW(0xa);
	(void)alu_sub(BPW(0x16), 0x0, 0, 2, 0x3f);
	IC(6);
	if (cond(12))
		goto L_3e0e;
	(void)alu_sub(BPW(0x16), rDI, 0, 2, 0x3f);
	IC(2);
	if (cond(12))
		goto L_3e21;
L_3e0e:;
	rAX = (uint16_t)((uint16_t)(rDI + 0xffff));
	push16(rAX);
	push16(BPW(0x16));
	push16(sDS);
	push16(0x700b);
	IC(6);
	CALLF(0x3f70, 0x000d, 0x3e1e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(1);
L_3e21:;
	push16(0x5a);
	IC(2);
	CALLF(0x0110, 0x1c5a, 0x3e28);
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
	wr16(LIN(sES, rBX), 0x6);
	rAX = BPW(0x18);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x1a)), 2, 0x3f);
	IC(18);
	if (cond(4))
		goto L_3e86;
	push16(BPW(0x1a));
	push16(BPW(0x18));
	IC(4);
	CALL_OWN(0x2535, 0x3e6a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx(0x6);
	rDX = ESW(0x8);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0xc, rAX);
	IC(9);
	goto L_3e9f;
L_3e86:;
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0xc, 0x0);
	IC(7);
L_3e9f:;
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
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_BPW(-0x2, rDI);
	x87_fild_m16(SSA(rBP - 0x2));
	x87_fst_m64(LIN(sES, (uint16_t)(rBX + 0x36)), 1);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rDX = BPW(0xe);
	rAX = BPW(0xc);
	SET_ESW(0x20, rDX);
	SET_ESW(0x1e, rAX);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(sES);
	{ uint32_t A = SSA(rBP + 0xc); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rAX = (uint16_t)(rd16(LIN(sES, rSI)));
	rAX = (uint16_t)alu_add(rAX, 0xfffb, 0, 2, 0x0);
	sES = pop16();
	SET_ESW(0x48, rAX);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = BPW(0x10);
	SET_ESW(0x4a, rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0xffff));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0xc);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x0);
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
	rAX = BPW(0x10);
	rAX = (uint16_t)alu_add(rAX, 0x7, 0, 2, 0x1);
	SET_ESW(0x4e, rAX);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0008)); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	IC(86);
	goto L_3fad;
L_3fad:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 4029:3fb1: a dialog and menu system routine (calls 5524, 5824) */
int rw_dlg_3fb1(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	{ (void)alu_sub(rSI, BPW(0x8), 0, 2, 0x3f); }
	IC(7);
	if (cond(5))
		goto L_3fc0;
	IC(1);
	goto L_3ff9;
L_3fc0:;
	{ (void)alu_sub(rSI, BPW(0x8), 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_3fca;
	rDI = 0x1;
	IC(2);
	goto L_3fcd;
L_3fca:;
	rDI = 0xffff;
	IC(1);
L_3fcd:;
	IC(1);
	goto L_3ff2;
L_3fcf:;
	rSI = (uint16_t)alu_add(rSI, rDI, 0, 2, 0x3f);
	push16(BPW(0xa));
	push16(rSI);
	IC(6);
	CALL_OWN(0x5524, 0x3fda);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x0);
	push16(rAX);
	push16(BPW(0xa));
	rAX = rSI;
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x3f);
	push16(rAX);
	IC(11);
	CALL_OWN(0x5824, 0x3fef);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_3ff2:;
	{ (void)alu_sub(rSI, BPW(0x8), 0, 2, 0x3f); }
	IC(2);
	if (cond(5)) {
		LOOP(0x3fcf);
		goto L_3fcf;
	}
	IC(1);
	goto L_3ff9;
L_3ff9:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 4029:3ffd: a dialog and menu system routine (calls mouse_03f9, mouse_0533, ftol, mouse_0575, 3fb1; floating point) */
int rw_dlg_3ffd(void)
{
	enter(0xc);
	push16(rSI);
	push16(rDI);
	rDI = BPW(0xa);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001e)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	push16(sES);
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rSI = (uint16_t)alu_add(rSI, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rSI + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rAX = (uint16_t)(rd16(LIN(sES, (uint16_t)(rSI + 0x000e))));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	sES = pop16();
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	{ uint32_t A = SSA(rBP + 0xc); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(27);
L_4045:;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x48);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x3, 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(0xc), 0, 2, 0x38); }
	IC(11);
	if (cond(14))
		goto L_4085;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x48);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x3, 0, 2, 0x0);
	SET_BPW(0xc, rAX);
	IC(11);
	goto L_40c3;
L_4085:;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4c);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfffd, 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(0xc), 0, 2, 0x30); }
	IC(11);
	if (cond(13))
		goto L_40c3;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4c);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfffd, 0, 2, 0x0);
	SET_BPW(0xc, rAX);
	IC(10);
L_40c3:;
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = rDI;
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4e), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfff9, 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(0xc));
	push16(BPW(-0x2));
	IC(14);
	CALL_OWN(0x3fb1, 0x40ea);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rAX = BPW(0xc);
	SET_BPW(-0x2, rAX);
	IC(4);
	CALLF(0x45f7, 0x03f9, 0x40f8);
	les_bx(0x6);
	rAX = ESW(0x1c);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(ESW(0x1e)), 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_410c;
	les_bx(0x6);
	IC(2);
	{ uint32_t a_ = LIN(sES, (uint16_t)(rBX + 0x1c)); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x410c); }
L_410c:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0x000c));
	push16(rAX);
	IC(7);
	CALLF(0x45f7, 0x0533, 0x411b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_4125;
	IC(1);
	LOOP(0x4045);
	goto L_4045;
L_4125:;
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_sub(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	SET_BPW(-0x6, rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001e)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x2), 0, 2, 0x0);
	SET_BPW(-0x8, rAX);
	(void)alu_sub(BPW(-0x8), 0x0, 0, 2, 0x30);
	IC(24);
	if (cond(13))
		goto L_4173;
	rAX = BPW(-0x8);
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x0);
	SET_BPW(-0x8, rAX);
	IC(3);
L_4173:;
	SET_BPW(-0x4, 0x0);
	IC(2);
	goto L_4207;
L_417b:;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001e)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	push16(sES);
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rSI = (uint16_t)alu_add(rSI, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rSI + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rSI + 0x36)));
	rAX = BPW(-0x4);
	SET_BPW(-0xa, rAX);
	x87_fild_m16(SSA(rBP - 0xa));
	x87_reg(6, 0xc1);
	push16(rBX);
	IC(19);
	GAME_STACK_PUSHED(0x41b4); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = pop16();
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	sES = pop16();
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x1, 0, 2, 0x8); }
	IC(6);
	if (cond(5))
		goto L_4204;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001e)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x2), 0, 2, 0x0);
	SET_BPW(-0xc, rAX);
	(void)alu_sub(BPW(-0xc), 0x0, 0, 2, 0x30);
	IC(14);
	if (cond(13))
		goto L_41f0;
	rAX = BPW(-0xc);
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x0);
	SET_BPW(-0xc, rAX);
	IC(3);
L_41f0:;
	rAX = BPW(-0xc);
	{ (void)alu_sub(rAX, BPW(-0x8), 0, 2, 0x30); }
	IC(3);
	if (cond(13))
		goto L_4204;
	rAX = BPW(-0xc);
	SET_BPW(-0x8, rAX);
	rAX = BPW(-0x4);
	SET_BPW(-0x6, rAX);
	IC(4);
L_4204:;
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(1);
L_4207:;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x36)));
	IC(7);
	GAME_STACK_PUSHED(0x421f); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	{ (void)alu_sub(rAX, BPW(-0x4), 0, 2, 0x38); }
	IC(2);
	if (cond(14))
		goto L_4227;
	IC(1);
	LOOP(0x417b);
	goto L_417b;
L_4227:;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = BPW(-0x6);
	SET_ESW(0xe, rAX);
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = rDI;
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4e), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfff9, 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001e)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, BPW(-0x2), 0, 2, 0x3f);
	push16(rAX);
	IC(36);
	CALL_OWN(0x3fb1, 0x428a);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	(void)alu_sub(DGW(0xf054), 0x1, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_42c3;
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = rDI;
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4e), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfff9, 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, BPW(-0x2), 0, 2, 0x3f);
	push16(rAX);
	IC(15);
	CALLF(0x45f7, 0x0575, 0x42c0);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_42c3:;
	IC(1);
	goto L_42c5;
L_42c5:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 4029:43c2: a dialog and menu system routine (calls 3fb1:028f, 467b:0005, mouse_0147, mouse_0213, mouse_0533, mouse_01c5 and more; calls through a pointer) */
int rw_dlg_43c2(void)
{
	enter(0xa);
	push16(rSI);
	push16(rDI);
	rDI = BPW(0xc);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	SET_BPW(-0x8, 0x0);
	(void)alu_sub(DGW(0x6e42), 0x0, 0, 2, 0x8);
	IC(8);
	if (cond(4))
		goto L_43e0;
	SET_BPW(-0xa, 0x19);
	IC(2);
	goto L_43e5;
L_43e0:;
	SET_BPW(-0xa, 0xfa);
	IC(1);
L_43e5:;
	(void)alu_sub(BPW(0xe), 0x63, 0, 2, 0x3f);
	IC(2);
	if (cond(14))
		goto L_43f0;
	SET_BPW(0xe, 0x63);
	IC(1);
L_43f0:;
	rAX = BPW(0xa);
	SET_BPW(-0x6, rAX);
	push16(DGW(0xef22));
	IC(4);
	CALLF(0x3fb1, 0x028f, 0x43ff);
	rCX = pop16();
	push16(0xa);
	push16(0xa);
	push16(0xa);
	push16(DGW(0xef20));
	IC(6);
	CALLF(0x467b, 0x0005, 0x440f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_4414;
L_4414:;
	IC(1);
	CALLF_PTR(0x6ff6, 0x4418);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(5)) {
		LOOP(0x4414);
		goto L_4414;
	}
L_441c:;
	push16(DGW(0xef20));
	rAX = (uint16_t)((uint16_t)(rDI + 0x000a));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	push16(rAX);
	push16(BPW(-0x6));
	IC(7);
	CALLF_PTR(0xef10, 0x442f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	CALLF(0x45f7, 0x0147, 0x4437);
	IC(1);
	goto L_450f;
L_443a:;
	IC(1);
	CALLF(0x45f7, 0x0213, 0x443f);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(7);
	CALLF(0x45f7, 0x0533, 0x444e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_44a2;
	IC(1);
	CALLF(0x45f7, 0x01c5, 0x445f);
	push16(DGW(0xef28));
	rAX = (uint16_t)((uint16_t)(rDI + 0x000a));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	push16(rAX);
	push16(BPW(-0x6));
	IC(7);
	CALLF_PTR(0xef10, 0x4472);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x2); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x2), 1, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_4498;
	push16(DGW(0xef28));
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x4484);
	rCX = pop16();
	push16(sDS);
	push16(0xf15a);
	push16(rDI);
	push16(BPW(0xa));
	IC(6);
	CALLF(0x4699, 0x0684, 0x4492);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(2);
	goto L_4645;
L_4498:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_449f;
	IC(1);
	goto L_4645;
L_449f:;
	IC(1);
	goto L_4551;
L_44a2:;
	les_bx(0x6);
	rAX = ESW(0x1c);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(ESW(0x1e)), 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_44b6;
	les_bx(0x6);
	IC(2);
	{ uint32_t a_ = LIN(sES, (uint16_t)(rBX + 0x1c)); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x44b6); }
L_44b6:;
	{ uint32_t A = SSA(rBP - 0x8); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = BPW(-0x8);
	{ (void)alu_sub(rAX, 0x1, 0, 2, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_44d5;
	push16(0xa);
	push16(0xa);
	push16(0xa);
	push16(DGW(0xef20));
	IC(5);
	CALLF(0x467b, 0x0005, 0x44d0);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(2);
	goto L_4500;
L_44d5:;
	rAX = BPW(-0x8);
	{ (void)alu_sub(rAX, BPW(-0xa), 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_44f1;
	push16(0x2d);
	push16(0x2d);
	push16(0x2d);
	push16(DGW(0xef20));
	IC(5);
	CALLF(0x467b, 0x0005, 0x44ec);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(2);
	goto L_4500;
L_44f1:;
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(-0x8), 0, 2, 0x38); }
	IC(4);
	if (cond(15))
		goto L_4500;
	SET_BPW(-0x8, 0x0);
	IC(1);
L_4500:;
	(void)alu_sub(DGW(0x50f6), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_450f;
	IC(1);
	CALLF(0x45f7, 0x01c5, 0x450c);
	IC(1);
	goto L_4645;
L_450f:;
	IC(1);
	CALLF_PTR(0x6ff6, 0x4513);
	SET_BPW(-0x2, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_451d;
	IC(1);
	LOOP(0x443a);
	goto L_443a;
L_451d:;
	IC(1);
	CALLF(0x45f7, 0x01c5, 0x4522);
	push16(DGW(0xef28));
	rAX = (uint16_t)((uint16_t)(rDI + 0x000a));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	push16(rAX);
	push16(BPW(-0x6));
	IC(7);
	CALLF_PTR(0xef10, 0x4535);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	(void)alu_sub(BPW(-0x2), 0xd, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_455c;
	IC(1);
	goto L_4540;
L_4540:;
	IC(1);
	CALLF_PTR(0x6ff6, 0x4544);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(5)) {
		LOOP(0x4540);
		goto L_4540;
	}
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_4551;
	IC(1);
	goto L_4645;
L_4551:;
	rDX = sDS;
	rAX = 0xf15a;
	IC(3);
	goto L_4667;
L_455c:;
	push16(BPW(-0x2));
	IC(2);
	{ uint32_t a_ = SSA(rBP + 0x10); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x4562); }
	rCX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_45b8;
	{ (void)alu_sub(rSI, BPW(0xe), 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_459e;
	rAL = (uint8_t)(rds8(SSA(rBP - 0x2)));
	wr8(LIN(sDS, (uint16_t)(rSI + 0xf15a)), (uint8_t)(rAL));
	rSI = (uint16_t)alu_inc(rSI, 2, 0x3e);
	wr8(LIN(sDS, (uint16_t)(rSI + 0xf15a)), (uint8_t)(0x0));
	push16(sDS);
	push16(0xf15a);
	push16(rDI);
	push16(BPW(0xa));
	IC(9);
	CALLF(0x4699, 0x0684, 0x4586);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(sDS);
	push16(0xf15a);
	IC(4);
	CALLF(0x4699, 0x0b87, 0x4592);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(0xa), 0, 2, 0x1);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	SET_BPW(-0x6, rAX);
	IC(5);
	goto L_45ab;
L_459e:;
	push16(0x28);
	push16(0xc8);
	IC(3);
	CALLF(0x4681, 0x0007, 0x45a8);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_45ab:;
	IC(1);
	goto L_45ad;
L_45ad:;
	IC(1);
	CALLF_PTR(0x6ff6, 0x45b1);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(5)) {
		LOOP(0x45ad);
		goto L_45ad;
	}
	IC(1);
	goto L_4664;
L_45b8:;
	(void)alu_sub(BPW(-0x2), 0x8, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_461b;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x3f);
	IC(2);
	if (cond(14))
		goto L_460f;
	push16(DGW(0xef28));
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x45cb);
	rCX = pop16();
	push16(sDS);
	push16(0xf15a);
	push16(rDI);
	push16(BPW(0xa));
	IC(6);
	CALLF(0x4699, 0x0684, 0x45d9);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xef22));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x45e5);
	rCX = pop16();
	rSI = (uint16_t)alu_dec(rSI, 2, 0x3e);
	wr8(LIN(sDS, (uint16_t)(rSI + 0xf15a)), (uint8_t)(0x0));
	push16(sDS);
	push16(0xf15a);
	push16(rDI);
	push16(BPW(0xa));
	IC(8);
	CALLF(0x4699, 0x0684, 0x45f9);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(sDS);
	push16(0xf15a);
	IC(4);
	CALLF(0x4699, 0x0b87, 0x4605);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(0xa), 0, 2, 0x1);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	SET_BPW(-0x6, rAX);
	IC(4);
L_460f:;
	IC(1);
	goto L_4611;
L_4611:;
	IC(1);
	CALLF_PTR(0x6ff6, 0x4615);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(5)) {
		LOOP(0x4611);
		goto L_4611;
	}
	IC(1);
	goto L_4664;
L_461b:;
	(void)alu_sub(BPW(-0x2), 0x1b, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_464d;
	push16(DGW(0xef28));
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x462a);
	rCX = pop16();
	push16(sDS);
	push16(0xf15a);
	push16(rDI);
	push16(BPW(0xa));
	IC(6);
	CALLF(0x4699, 0x0684, 0x4638);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_463d;
L_463d:;
	IC(1);
	CALLF_PTR(0x6ff6, 0x4641);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(5)) {
		LOOP(0x463d);
		goto L_463d;
	}
L_4645:;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	goto L_4667;
L_464d:;
	push16(0x28);
	push16(0xc8);
	IC(3);
	CALLF(0x4681, 0x0007, 0x4657);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_465c;
L_465c:;
	IC(1);
	CALLF_PTR(0x6ff6, 0x4660);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(5)) {
		LOOP(0x465c);
		goto L_465c;
	}
L_4664:;
	IC(1);
	LOOP(0x441c);
	goto L_441c;
L_4667:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 4029:466b: a dialog and menu system routine (no calls) */
int rw_dlg_466b(void)
{
	push16(rBP);
	rBP = rSP;
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_DGW(0x6fec, rDX);
	SET_DGW(0x6fea, rAX);
	rBP = pop16();
	IC(8);
	return retf();
}

/* 4029:4695: a dialog and menu system routine (calls 0110:175b) */
int rw_dlg_4695(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rDI = BPW(0xe);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0008)); (void)alu_sub(rd16(A), rDI, 0, 2, 0x3f); }
	IC(8);
	if (cond(4))
		goto L_46ae;
	push16(0x1);
	IC(2);
	CALLF(0x0110, 0x175b, 0x46ad);
	rCX = pop16();
	IC(1);
L_46ae:;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0xa);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rDX = ESW(0x22);
	rAX = ESW(0x20);
	rBX = rDI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rSI = (uint16_t)alu_add(rSI, rBX, 0, 2, 0x0);
	wr16(LIN(sES, (uint16_t)(rSI + 0x0022)), rDX);
	wr16(LIN(sES, (uint16_t)(rSI + 0x0020)), rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x1);
	SET_ESW(0xe8, 0x1);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0008)); uint32_t r = alu_inc(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	rAX = rDI;
	IC(21);
	goto L_46ed;
L_46ed:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 4029:46f1: a dialog and menu system routine (no calls; floating point) */
int rw_dlg_46f1(void)
{
	enter(0x2);
	push16(rSI);
	rDX = BPW(0xa);
	rSI = BPW(0xc);
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x9, 0, 2, 0x3f); }
	IC(11);
	if (cond(5))
		goto L_4713;
	IC(1);
	goto L_4805;
L_4713:;
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0048)); uint32_t r = alu_add(rd16(A), rSI, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x004c)); uint32_t r = alu_add(rd16(A), rSI, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0050)); uint32_t r = alu_add(rd16(A), rSI, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x6, 0, 2, 0x8); }
	IC(25);
	if (cond(5))
		goto L_47a6;
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) ^ (uint32_t)(rCX), 2, 0x0);
	IC(2);
	goto L_477d;
L_4761:;
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001e)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rCX;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_add(rd16(A), rSI, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	rCX = (uint16_t)alu_inc(rCX, 2, 0x0);
	IC(11);
L_477d:;
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x36)));
	SET_BPW(-0x2, rCX);
	x87_fild_m16(SSA(rBP - 0x2));
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x2));
	rAX = BPW(-0x2);
	exec_sahf();
	IC(14);
	if (cond(2)) {
		LOOP(0x4761);
		goto L_4761;
	}
L_47a6:;
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x8, 0, 2, 0x3f); }
	IC(7);
	if (cond(5))
		goto L_4805;
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) ^ (uint32_t)(rCX), 2, 0x0);
	IC(2);
	goto L_47dc;
L_47be:;
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001e)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rCX;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_add(rd16(A), rSI, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	rCX = (uint16_t)alu_inc(rCX, 2, 0x0);
	IC(12);
L_47dc:;
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x20);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x36)));
	SET_BPW(-0x2, rCX);
	x87_fild_m16(SSA(rBP - 0x2));
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x2));
	rAX = BPW(-0x2);
	exec_sahf();
	IC(14);
	if (cond(2)) {
		LOOP(0x47be);
		goto L_47be;
	}
L_4805:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* 4029:4808: a dialog and menu system routine (calls 46f1) */
int rw_dlg_4808(void)
{
	enter(0x6);
	push16(rSI);
	push16(rDI);
	les_bx(0x6);
	rAX = ESW(0x4);
	les_bx(0x6);
	rAX = (uint16_t)alu_sub(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rDI = rAX;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(10);
	goto L_485c;
L_4821:;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0xa);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4c);
	rDX = rSI;
	rDX = (uint16_t)alu_add(rDX, rDX, 0, 2, 0x0);
	les_bx(0xa);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	rDX = (uint16_t)(rd16(LIN(sES, rBX)));
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_sub(rAX, ESW(0x48), 0, 2, 0x0);
	rDI = (uint16_t)alu_sub(rDI, rAX, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(22);
L_485c:;
	{ (void)alu_sub(rSI, BPW(0xe), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x4821);
		goto L_4821;
	}
	rBX = BPW(0xe);
	rBX = (uint16_t)alu_inc(rBX, 2, 0x0);
	rAX = rDI;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(4); BAIL_RW(0x4868); }
	SET_BPW(-0x4, rAX);
	rAX = BPW(0xe);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	alu_mul1(1, BPW(-0x4), 2, 0x0);
	rDX = rDI;
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x0);
	SET_BPW(-0x6, rDX);
	{ uint32_t A = SSA(rBP - 0x6); uint32_t r = alu_shift(26, rds16(A), 1, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x6), 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(18);
	goto L_4905;
L_488b:;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0xa);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_sub(rAX, ESW(0x48), 0, 2, 0x0);
	rDI = rAX;
	push16(rDI);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0xa);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(22);
	CALL_OWN(0x46f1, 0x48c3);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0xa);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4c);
	rDX = rSI;
	rDX = (uint16_t)alu_add(rDX, rDX, 0, 2, 0x0);
	les_bx(0xa);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	rDX = (uint16_t)(rd16(LIN(sES, rBX)));
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_sub(rAX, ESW(0x48), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x4), 0, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(24);
L_4905:;
	{ (void)alu_sub(rSI, BPW(0xe), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x488b);
		goto L_488b;
	}
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 4029:490e: a dialog and menu system routine (calls 4699:0b87; floating point) */
int rw_dlg_490e(void)
{
	enter(0x2);
	push16(rSI);
	push16(rDI);
	rDI = BPW(0xa);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(6);
	goto L_49f5;
L_491c:;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001e)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	{ (void)alu_sub(rAX, BPW(0xc), 0, 2, 0x38); }
	IC(13);
	if (cond(14))
		goto L_4941;
	IC(1);
	goto L_49f4;
L_4941:;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001a)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	IC(12);
	CALLF(0x4699, 0x0b87, 0x4966);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDX = rDI;
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001e)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rDX = rSI;
	rDX = (uint16_t)alu_add(rDX, rDX, 0, 2, 0x0);
	rDX = (uint16_t)alu_add(rDX, rDX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(0xc), 0, 2, 0x30); }
	IC(15);
	if (cond(12))
		goto L_49f4;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001e)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	{ (void)alu_sub(rAX, BPW(0xe), 0, 2, 0x38); }
	IC(14);
	if (cond(15))
		goto L_49f4;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001e)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, 0xb, 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(0xe), 0, 2, 0x30); }
	IC(15);
	if (cond(12))
		goto L_49f4;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0022)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	IC(11);
	goto L_4a26;
L_49f4:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_49f5:;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x20);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x36)));
	SET_BPW(-0x2, rSI);
	x87_fild_m16(SSA(rBP - 0x2));
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x2));
	rAX = BPW(-0x2);
	exec_sahf();
	IC(14);
	if (cond(3))
		goto L_4a21;
	IC(1);
	LOOP(0x491c);
	goto L_491c;
L_4a21:;
	rAX = 0xffff;
	IC(2);
	goto L_4a26;
L_4a26:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 4029:4a2a: a dialog and menu system routine (no calls; floating point) */
int rw_dlg_4a2a(void)
{
	enter(0x2);
	rCX = BPW(0xa);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	IC(4);
	goto L_4a5a;
L_4a35:;
	rAX = rCX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0022)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rDX;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	{ (void)alu_sub(rAX, BPW(0xc), 0, 2, 0x3f); }
	IC(12);
	if (cond(5))
		goto L_4a59;
	rAX = rDX;
	leave();
	IC(3);
	return retf();
L_4a59:;
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	IC(1);
L_4a5a:;
	rAX = rCX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x36)));
	SET_BPW(-0x2, rDX);
	x87_fild_m16(SSA(rBP - 0x2));
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x2));
	rAX = BPW(-0x2);
	exec_sahf();
	IC(14);
	if (cond(2)) {
		LOOP(0x4a35);
		goto L_4a35;
	}
	rAX = rCX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	leave();
	IC(8);
	return retf();
}

/* 4029:4d6a: a dialog and menu system routine (no calls) */
int rw_dlg_4d6a(void)
{
	push16(rBP);
	rBP = rSP;
	rAX = BPW(0x6);
	SET_DGW(0x6ff0, rAX);
	rBP = pop16();
	IC(6);
	return retf();
}

/* 4029:5524: a dialog and menu system routine (calls 3fb1:028f; calls through a pointer) */
int rw_dlg_5524(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	push16(DGW(0xef28));
	IC(8);
	CALLF(0x3fb1, 0x028f, 0x5538);
	rCX = pop16();
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	push16(rAX);
	push16(rSI);
	IC(6);
	CALLF_PTR(0xeef4, 0x5546);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0002));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0xffff));
	push16(rAX);
	IC(7);
	CALLF_PTR(0xeef4, 0x5559);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0002));
	push16(rAX);
	push16(rSI);
	IC(6);
	CALLF_PTR(0xeef4, 0x5569);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0002));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	push16(rAX);
	IC(7);
	CALLF_PTR(0xeef4, 0x557c);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0003));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0xffff));
	push16(rAX);
	IC(7);
	CALLF_PTR(0xeef4, 0x558f);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0003));
	push16(rAX);
	push16(rSI);
	IC(6);
	CALLF_PTR(0xeef4, 0x559f);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0003));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	push16(rAX);
	IC(7);
	CALLF_PTR(0xeef4, 0x55b2);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0004));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0xffff));
	push16(rAX);
	IC(7);
	CALLF_PTR(0xeef4, 0x55c5);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0004));
	push16(rAX);
	push16(rSI);
	IC(6);
	CALLF_PTR(0xeef4, 0x55d5);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0004));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	push16(rAX);
	IC(7);
	CALLF_PTR(0xeef4, 0x55e8);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0005));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0xffff));
	push16(rAX);
	IC(7);
	CALLF_PTR(0xeef4, 0x55fb);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0005));
	push16(rAX);
	push16(rSI);
	IC(6);
	CALLF_PTR(0xeef4, 0x560b);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0005));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	push16(rAX);
	IC(7);
	CALLF_PTR(0xeef4, 0x561e);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0006));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0xffff));
	push16(rAX);
	IC(7);
	CALLF_PTR(0xeef4, 0x5631);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0006));
	push16(rAX);
	push16(rSI);
	IC(6);
	CALLF_PTR(0xeef4, 0x5641);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0006));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	push16(rAX);
	IC(7);
	CALLF_PTR(0xeef4, 0x5654);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0007));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0xffff));
	push16(rAX);
	IC(7);
	CALLF_PTR(0xeef4, 0x5667);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0007));
	push16(rAX);
	push16(rSI);
	IC(6);
	CALLF_PTR(0xeef4, 0x5677);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0007));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	push16(rAX);
	IC(7);
	CALLF_PTR(0xeef4, 0x568a);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef26));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x5696);
	rCX = pop16();
	push16(DGW(0x6e2a));
	push16(rDI);
	push16(rSI);
	IC(5);
	CALLF_PTR(0xeef4, 0x56a1);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0xffff));
	push16(rAX);
	IC(7);
	CALLF_PTR(0xeef4, 0x56b4);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0002));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0xfffe));
	push16(rAX);
	IC(7);
	CALLF_PTR(0xeef4, 0x56c7);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0003));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0xfffe));
	push16(rAX);
	IC(7);
	CALLF_PTR(0xeef4, 0x56da);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0004));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0xfffe));
	push16(rAX);
	IC(7);
	CALLF_PTR(0xeef4, 0x56ed);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0005));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0xfffe));
	push16(rAX);
	IC(7);
	CALLF_PTR(0xeef4, 0x5700);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0006));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0xfffe));
	push16(rAX);
	IC(7);
	CALLF_PTR(0xeef4, 0x5713);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0007));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0xfffe));
	push16(rAX);
	IC(7);
	CALLF_PTR(0xeef4, 0x5726);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0008));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0xfffe));
	push16(rAX);
	IC(7);
	CALLF_PTR(0xeef4, 0x5739);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef32));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x5745);
	rCX = pop16();
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0008));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0xffff));
	push16(rAX);
	IC(7);
	CALLF_PTR(0xeef4, 0x5756);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0008));
	push16(rAX);
	push16(rSI);
	IC(6);
	CALLF_PTR(0xeef4, 0x5766);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0008));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	push16(rAX);
	IC(7);
	CALLF_PTR(0xeef4, 0x5779);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0008));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0002));
	push16(rAX);
	IC(7);
	CALLF_PTR(0xeef4, 0x578c);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef30));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x5798);
	rCX = pop16();
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	push16(rAX);
	IC(7);
	CALLF_PTR(0xeef4, 0x57a9);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0002));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0002));
	push16(rAX);
	IC(7);
	CALLF_PTR(0xeef4, 0x57bc);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0003));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0002));
	push16(rAX);
	IC(7);
	CALLF_PTR(0xeef4, 0x57cf);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0004));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0002));
	push16(rAX);
	IC(7);
	CALLF_PTR(0xeef4, 0x57e2);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0005));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0002));
	push16(rAX);
	IC(7);
	CALLF_PTR(0xeef4, 0x57f5);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0006));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0002));
	push16(rAX);
	IC(7);
	CALLF_PTR(0xeef4, 0x5808);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0007));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0002));
	push16(rAX);
	IC(7);
	CALLF_PTR(0xeef4, 0x581b);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(2);
	goto L_5820;
L_5820:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 4029:5824: a dialog and menu system routine (calls 3fb1:028f; calls through a pointer) */
int rw_dlg_5824(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	push16(DGW(0xef28));
	IC(8);
	CALLF(0x3fb1, 0x028f, 0x5838);
	rCX = pop16();
	push16(DGW(0x6e2a));
	push16(rDI);
	push16(rSI);
	IC(5);
	CALLF_PTR(0xeef4, 0x5843);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rSI = (uint16_t)alu_add(rSI, BPW(0xa), 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	push16(rAX);
	push16(rSI);
	IC(7);
	CALLF_PTR(0xeef4, 0x5856);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rSI = (uint16_t)alu_add(rSI, BPW(0xa), 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0002));
	push16(rAX);
	push16(rSI);
	IC(7);
	CALLF_PTR(0xeef4, 0x5869);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0004));
	push16(rAX);
	push16(rSI);
	IC(6);
	CALLF_PTR(0xeef4, 0x5879);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0005));
	push16(rAX);
	push16(rSI);
	IC(6);
	CALLF_PTR(0xeef4, 0x5889);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0006));
	push16(rAX);
	push16(rSI);
	IC(6);
	CALLF_PTR(0xeef4, 0x5899);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0008));
	push16(rAX);
	push16(rSI);
	IC(6);
	CALLF_PTR(0xeef4, 0x58a9);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef2e));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x58b5);
	rCX = pop16();
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0007));
	push16(rAX);
	push16(rSI);
	IC(6);
	CALLF_PTR(0xeef4, 0x58c3);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef32));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x58cf);
	rCX = pop16();
	push16(DGW(0x6e2a));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0003));
	push16(rAX);
	push16(rSI);
	IC(6);
	CALLF_PTR(0xeef4, 0x58dd);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(2);
	goto L_58e2;
L_58e2:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 4029:5c8d: a dialog and menu system routine (no calls) */
int rw_dlg_5c8d(void)
{
	push16(rBP);
	rBP = rSP;
	rAX = 0x1;
	rBP = pop16();
	IC(5);
	return retf();
}

/* 4029:5cc4: a dialog and menu system routine (calls crt_3688) */
int rw_dlg_5cc4(void)
{
	enter(0x10);
	wrs8(SSA(rBP - 0xf), (uint8_t)(0x2));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	push16(0x16);
	IC(10);
	CALLF(0x0110, 0x3688, 0x5cdd);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	rAL = (uint8_t)(rds8(SSA(rBP - 0x10)));
	rAH = (uint8_t)(0x0);
	leave();
	IC(5);
	return retf();
}
