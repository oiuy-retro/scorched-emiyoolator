/*
 * Rewritten functions of the rest of the game that the recordings reach: every function, after the
 * earlier rw_*.c files, of the parts listed below (tools/names.txt names each part). See rewrite_impl.h for how they still work on the simulated
 * machine.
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

/* ---- 0bb8 (fmt): number formatting ("%4.4u", "%c.%ce%d"), used by many parts ---- */

/* 0bb8:003b: a fmt routine (calls crt_2d25, bigint_0652, bigint_08f4, bigint_0153, bigint_00e3, crt_579f and more) */
int rw_fmt_003b(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x78);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x004c);
	rAX = 0xbb8;
	rBX = 0x25;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x0057);
	SET_BPW(-0x1a, 0x6);
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x0652, 0x006c);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAL = (uint8_t)(0x0);
	wrs8(SSA(rBP - 0x78), (uint8_t)(rAL));
	wr8(DSA(0xca82), (uint8_t)(rAL));
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0001)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x80), 1, 0x8); }
	IC(9);
	if (cond(4))
		goto L_008b;
	rAL = (uint8_t)(0x1);
	IC(2);
	goto L_008d;
L_008b:;
	rAL = (uint8_t)(0x0);
	IC(1);
L_008d:;
	{ uint32_t r = alu_logic((uint32_t)(rAL) | (uint32_t)(rAL), 1, 0x3f); rAL = (uint8_t)(r); }
	IC(2);
	if (cond(4))
		goto L_00da;
	push16(sSS);
	SET_BPW(-0x1a, 0xe);
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(8);
	CALLF(0x0c07, 0x08f4, 0x00a7);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x0153, 0x00b8);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x00c7);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	a_[3] = sDS;
	a_[2] = 0x90;
	a_[1] = sDS;
	a_[0] = 0xca82;
	IC(6);
	LIB_CALL(4, L_STRCAT, CALLF(0x0110, 0x579f, 0x00d7), 0x00d7, lib_strcat(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	(void)alu_add((uint16_t)(rSP - 0x8), 0x8, 0, 2, 0x3f);
	IC(1);
L_00da:;
	SET_BPW(-0x36, 0x2710);
	a_[3] = 0;
	a_[2] = 0x2710;
	les_bx(-0x4);
	a_[1] = ESW(0x4);
	a_[0] = 0;
	IC(7);
	if (unlikely(!(a_[2] | a_[3])) || lib_due()) { push16(a_[3]); push16(a_[2]); push16(a_[1]); push16(a_[0]); CALLF(0x0110, 0x181d, 0x00f2); } else { GAME_STACK(4, 0x00f2); { uint32_t a_l = (uint32_t)a_[1] << 16 | a_[0], b_l = (uint32_t)a_[3] << 16 | a_[2], v_; game_ldiv_stack((uint16_t)(rSP - 12), GAME_LUNSIGNED, a_l, b_l); v_ = game_ldiv(a_l, b_l, GAME_LUNSIGNED); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); } }
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	push16(rAX);
	IC(3);
	CALLF(0x0110, 0x1e97, 0x00fa);
	rCX = pop16();
	SET_BPW(-0x38, rDX);
	SET_BPW(-0x3a, rAX);
	rDX = BPW(-0x38);
	rAX = BPW(-0x3a);
	SET_BPW(-0x3c, rDX);
	SET_BPW(-0x3e, rAX);
	les_bx(-0x4);
	rDX = ESW(0x2);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	SET_BPW(-0x40, rDX);
	SET_BPW(-0x42, rAX);
	les_bx(-0x4);
	rAX = ESW(0x4);
	SET_BPW(-0x44, rAX);
	IC(15);
L_0127:;
	SET_BPW(-0x46, 0x0);
	SET_BPW(-0x48, 0x0);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(4);
	goto L_0187;
L_0135:;
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x42);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rDX = (uint16_t)alu_add(rDX, BPW(-0x48), 0, 2, 0x3f);
	SET_BPW(-0x4c, rDX);
	SET_BPW(-0x4e, rAX);
	a_[3] = 0;
	a_[2] = 0x2710;
	a_[1] = BPW(-0x4c);
	a_[0] = BPW(-0x4e);
	IC(14);
	if (unlikely(!(a_[2] | a_[3])) || lib_due()) { push16(a_[3]); push16(a_[2]); push16(a_[1]); push16(a_[0]); CALLF(0x0110, 0x181d, 0x015c); } else { GAME_STACK(4, 0x015c); { uint32_t a_l = (uint32_t)a_[1] << 16 | a_[0], b_l = (uint32_t)a_[3] << 16 | a_[2], v_; game_ldiv_stack((uint16_t)(rSP - 12), GAME_LUNSIGNED, a_l, b_l); v_ = game_ldiv(a_l, b_l, GAME_LUNSIGNED); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); } }
	SET_BPW(-0x50, rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x42);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(-0x50);
	wr16(LIN(sES, rBX), rAX);
	rAX = BPW(-0x50);
	rAX = (uint16_t)alu_imul(rAX, 0x2710, 2, 0x0);
	rDX = BPW(-0x4c);
	rBX = BPW(-0x4e);
	rBX = (uint16_t)alu_sub(rBX, rAX, 0, 2, 0x1);
	rDX = (uint16_t)alu_sub(rDX, 0x0, cpu.cf, 2, 0x0);
	SET_BPW(-0x46, rDX);
	SET_BPW(-0x48, rBX);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(16);
L_0187:;
	{ (void)alu_sub(rDI, BPW(-0x44), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0135);
		goto L_0135;
	}
	les_bx(-0x3a);
	rAX = BPW(-0x48);
	wr16(LIN(sES, rBX), rAX);
	{ uint32_t A = SSA(rBP - 0x3a); uint32_t r = alu_add(rds16(A), 0x2, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	SET_BPW(-0x4a, 0x1);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(7);
	goto L_01b9;
L_01a2:;
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(-0x42);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(6);
	if (cond(4))
		goto L_01b8;
	SET_BPW(-0x4a, 0x0);
	IC(2);
	goto L_01be;
L_01b8:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(1);
L_01b9:;
	{ (void)alu_sub(rDI, BPW(-0x44), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x01a2);
		goto L_01a2;
	}
L_01be:;
	(void)alu_sub(BPW(-0x4a), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_01c6;
	IC(1);
	goto L_01c9;
L_01c6:;
	IC(1);
	LOOP(0x0127);
	goto L_0127;
L_01c9:;
	{ uint32_t A = SSA(rBP - 0x3a); uint32_t r = alu_sub(rds16(A), 0x2, 0, 2, 0x3f); wrs16(A, (uint16_t)(r)); }
	les_bx(-0x3a);
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	push16(sDS);
	push16(0x92);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd0));
	push16(rAX);
	IC(9);
	CALLF(0x0110, 0x5754, 0x01e1);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	a_[3] = sSS;
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd0));
	a_[2] = rAX;
	a_[1] = sSS;
	rAX = (uint16_t)((uint16_t)(rBP + 0xff88));
	a_[0] = rAX;
	IC(8);
	LIB_CALL(4, L_STRCAT, CALLF(0x0110, 0x579f, 0x01f3), 0x01f3, lib_strcat(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	a_[3] = 0;
	a_[2] = 0x2;
	rAX = BPW(-0x3a);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x3e), 0, 2, 0x1);
	rDX = (uint16_t)alu_sub(rDX, 0x0, cpu.cf, 2, 0x3f);
	a_[1] = rDX;
	a_[0] = rAX;
	IC(10);
	if (unlikely(!(a_[2] | a_[3])) || lib_due()) { push16(a_[3]); push16(a_[2]); push16(a_[1]); push16(a_[0]); CALLF(0x0110, 0x1816, 0x020c); } else { GAME_STACK(4, 0x020c); { uint32_t a_l = (uint32_t)a_[1] << 16 | a_[0], b_l = (uint32_t)a_[3] << 16 | a_[2], v_; game_ldiv_stack((uint16_t)(rSP - 12), 0, a_l, b_l); v_ = game_ldiv(a_l, b_l, 0); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); } }
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(rDX), 2, 0x38);
	IC(2);
	if (cond(13))
		goto L_0213;
	IC(1);
	goto L_02da;
L_0213:;
	IC(1);
	if (cond(15))
		goto L_021d;
	{ (void)alu_sub(rAX, 0x1, 0, 2, 0x9); }
	IC(2);
	if (cond(7))
		goto L_021d;
	IC(1);
	goto L_02da;
L_021d:;
	a_[3] = 0;
	a_[2] = 0x2;
	rAX = BPW(-0x3a);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x3e), 0, 2, 0x1);
	rDX = (uint16_t)alu_sub(rDX, 0x0, cpu.cf, 2, 0x3f);
	a_[1] = rDX;
	a_[0] = rAX;
	IC(9);
	if (unlikely(!(a_[2] | a_[3])) || lib_due()) { push16(a_[3]); push16(a_[2]); push16(a_[1]); push16(a_[0]); CALLF(0x0110, 0x1816, 0x0233); } else { GAME_STACK(4, 0x0233); { uint32_t a_l = (uint32_t)a_[1] << 16 | a_[0], b_l = (uint32_t)a_[3] << 16 | a_[2], v_; game_ldiv_stack((uint16_t)(rSP - 12), 0, a_l, b_l); v_ = game_ldiv(a_l, b_l, 0); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); } }
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x3f);
	push16(rAX);
	a_[1] = sSS;
	rAX = (uint16_t)((uint16_t)(rBP + 0xff88));
	a_[0] = rAX;
	IC(6);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x0241), 0x0241, lib_strlen(FP(a_[1], a_[0])));
	rDX = pop16();
	rDX = (uint16_t)alu_add(rDX, rAX, 0, 2, 0x0);
	rDX = (uint16_t)alu_dec(rDX, 2, 0x0);
	SET_BPW(-0x46, rDX);
	rAX = BPW(-0x3a);
	{ (void)alu_sub(rAX, BPW(-0x3e), 0, 2, 0x3f); }
	IC(8);
	if (cond(6))
		goto L_027c;
	les_bx(-0x3a);
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	push16(sDS);
	push16(0x95);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd0));
	push16(rAX);
	IC(8);
	CALLF(0x0110, 0x5754, 0x0267);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	a_[3] = sSS;
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd0));
	a_[2] = rAX;
	a_[1] = sSS;
	rAX = (uint16_t)((uint16_t)(rBP + 0xff88));
	a_[0] = rAX;
	IC(8);
	LIB_CALL(4, L_STRCAT, CALLF(0x0110, 0x579f, 0x0279), 0x0279, lib_strcat(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	(void)alu_add((uint16_t)(rSP - 0x8), 0x8, 0, 2, 0x3f);
	IC(1);
L_027c:;
	push16(BPW(-0x3c));
	push16(BPW(-0x3e));
	IC(3);
	CALLF(0x0110, 0x1639, 0x0287);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	a_[1] = sDS;
	a_[0] = 0xca82;
	IC(4);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x0293), 0x0293, lib_strlen(FP(a_[1], a_[0])));
	rSI = rAX;
	push16(BPW(-0x46));
	rAL = (uint8_t)(rds8(SSA(rBP - 0x77)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	push16(rAX);
	rAL = (uint8_t)(rds8(SSA(rBP - 0x78)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	push16(rAX);
	push16(sDS);
	push16(0x9b);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, 0xca82, 0, 2, 0x3f);
	push16(sDS);
	push16(rAX);
	IC(16);
	CALLF(0x0110, 0x5754, 0x02b5);
	rSP = (uint16_t)alu_add(rSP, 0xe, 0, 2, 0x3f);
	IC(1);
L_02b8:;
	rDX = sDS;
	rAX = 0xca82;
	push16(rDX);
	push16(rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(9);
	CALLF(0x0c07, 0x00e3, 0x02cb);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rAX = BPW(-0x26);
	wrs16(LIN(sSS, 0x0014), rAX);
	rAX = pop16();
	rDX = pop16();
	IC(6);
	goto L_0399;
L_02da:;
	IC(1);
	goto L_0305;
L_02dc:;
	les_bx(-0x3a);
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	push16(sDS);
	push16(0xa4);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd0));
	push16(rAX);
	IC(8);
	CALLF(0x0110, 0x5754, 0x02f0);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	a_[3] = sSS;
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd0));
	a_[2] = rAX;
	a_[1] = sSS;
	rAX = (uint16_t)((uint16_t)(rBP + 0xff88));
	a_[0] = rAX;
	IC(8);
	LIB_CALL(4, L_STRCAT, CALLF(0x0110, 0x579f, 0x0302), 0x0302, lib_strcat(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	IC(1);
L_0305:;
	rAX = BPW(-0x3a);
	{ uint32_t A = SSA(rBP - 0x3a); uint32_t r = alu_sub(rds16(A), 0x2, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	{ (void)alu_sub(rAX, BPW(-0x3e), 0, 2, 0x3f); }
	IC(4);
	if (cond(7)) {
		LOOP(0x02dc);
		goto L_02dc;
	}
	a_[1] = sSS;
	rAX = (uint16_t)((uint16_t)(rBP + 0xff88));
	a_[0] = rAX;
	IC(4);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x031b), 0x031b, lib_strlen(FP(a_[1], a_[0])));
	rBX = 0x3;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x3f);
	if (unlikely(alu_div(0, rBX, 2))) { IC(3); BAIL_RW(0x0323); }
	SET_BPW(-0x34, rDX);
	a_[1] = sDS;
	a_[0] = 0xca82;
	IC(8);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x0331), 0x0331, lib_strlen(FP(a_[1], a_[0])));
	rSI = rAX;
	SET_BPW(-0x32, 0x0);
	IC(4);
	goto L_0377;
L_033d:;
	rBX = (uint16_t)((uint16_t)(rBP + 0xff88));
	rBX = (uint16_t)alu_add(rBX, BPW(-0x32), 0, 2, 0x0);
	rAL = (uint8_t)(rds8(LIN(sSS, rBX)));
	wr8(LIN(sDS, (uint16_t)(rSI + 0xca82)), (uint8_t)(rAL));
	{ uint32_t A = SSA(rBP - 0x34); uint32_t r = alu_dec(rds16(A), 2, 0x8); wrs16(A, (uint16_t)(r)); }
	IC(6);
	if (cond(5))
		goto L_0368;
	rBX = (uint16_t)((uint16_t)(rBP + 0xff89));
	rBX = (uint16_t)alu_add(rBX, BPW(-0x32), 0, 2, 0x0);
	{ uint32_t A = LIN(sSS, rBX); (void)alu_sub(rds8(A), 0x0, 0, 1, 0x8); }
	IC(4);
	if (cond(4))
		goto L_0368;
	SET_BPW(-0x34, 0x3);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	wr8(LIN(sDS, (uint16_t)(rSI + 0xca82)), (uint8_t)(0x2c));
	IC(4);
	goto L_0373;
L_0368:;
	(void)alu_sub(BPW(-0x34), 0x0, 0, 2, 0x30);
	IC(2);
	if (cond(13))
		goto L_0373;
	SET_BPW(-0x34, 0x2);
	IC(1);
L_0373:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x32); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(2);
L_0377:;
	rBX = (uint16_t)((uint16_t)(rBP + 0xff88));
	rBX = (uint16_t)alu_add(rBX, BPW(-0x32), 0, 2, 0x0);
	{ uint32_t A = LIN(sSS, rBX); (void)alu_sub(rds8(A), 0x0, 0, 1, 0x3f); }
	IC(4);
	if (cond(5)) {
		LOOP(0x033d);
		goto L_033d;
	}
	wr8(LIN(sDS, (uint16_t)(rSI + 0xca82)), (uint8_t)(0x0));
	push16(BPW(-0x3c));
	push16(BPW(-0x3e));
	IC(4);
	CALLF(0x0110, 0x1639, 0x0393);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	LOOP(0x02b8);
	goto L_02b8;
L_0399:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* ---- 0ecc (lists): lists for the shop and inventory screens ("$%ld/%d", "%s:") ---- */

/* 0ecc:0002: a lists routine (calls gfx_state_01b3) */
int rw_list_0002(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	rSI = BPW(0x6);
	STACK_CHECK(6, 0x0014);
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac8))));
	rAX = (uint16_t)alu_add(rAX, 0x6, 0, 2, 0x0);
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac6))));
	rAX = (uint16_t)alu_add(rAX, 0xfffc, 0, 2, 0x0);
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac8))));
	rAX = (uint16_t)alu_add(rAX, 0x6, 0, 2, 0x0);
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac6))));
	rAX = (uint16_t)alu_add(rAX, 0xfffc, 0, 2, 0x3f);
	push16(rAX);
	IC(21);
	CALLF(0x3fb1, 0x01b3, 0x004d);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac8))));
	rAX = (uint16_t)alu_add(rAX, 0x7, 0, 2, 0x0);
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac6))));
	rAX = (uint16_t)alu_add(rAX, 0xfffb, 0, 2, 0x0);
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac8))));
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x0);
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac6))));
	rAX = (uint16_t)alu_add(rAX, 0xfffb, 0, 2, 0x3f);
	push16(rAX);
	IC(22);
	CALLF(0x3fb1, 0x01b3, 0x0089);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac8))));
	rAX = (uint16_t)alu_add(rAX, 0x8, 0, 2, 0x0);
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac6))));
	rAX = (uint16_t)alu_add(rAX, 0xfffa, 0, 2, 0x0);
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac8))));
	rAX = (uint16_t)alu_add(rAX, 0x4, 0, 2, 0x0);
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac6))));
	rAX = (uint16_t)alu_add(rAX, 0xfffa, 0, 2, 0x3f);
	push16(rAX);
	IC(22);
	CALLF(0x3fb1, 0x01b3, 0x00c5);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_00ca;
L_00ca:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 0ecc:0306: a lists routine (calls list_01ca) */
int rw_list_0306(void)
{
	enter(0x14);
	push16(rSI);
	STACK_CHECK(4, 0x0316);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0327;
L_031a:;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffec));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	wrs16(LIN(sSS, rBX), rSI);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(6);
L_0327:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x031a);
		goto L_031a;
	}
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffec));
	push16(rAX);
	IC(5);
	CALL_OWN(0x01ca, 0x0336);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_033b;
L_033b:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* 0ecc:069c: a lists routine (calls gfx_state_028f, list_0002) */
int rw_list_069c(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(8, 0x06b2);
	{ (void)alu_sub(rSI, rDI, 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_06b8;
	IC(1);
	goto L_06da;
L_06b8:;
	push16(DGW(0xef28));
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x06c1);
	rCX = pop16();
	push16(rSI);
	IC(4);
	CALL_OWN(0x0002, 0x06c7);
	rCX = pop16();
	push16(DGW(0xef22));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x06d1);
	rCX = pop16();
	push16(rDI);
	IC(4);
	CALL_OWN(0x0002, 0x06d7);
	rCX = pop16();
	IC(2);
	goto L_06da;
L_06da:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 0ecc:0704: a lists routine (calls crt_2d25, bigint_01bc, listh_0038, bigint_25c9, bigint_00e3, 2b26:06be and more) */
int rw_list_0704(void)
{
	enter(0x2c);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0715);
	rAX = 0xecc;
	rBX = 0x6f6;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x0720);
	SET_DGW(0xcac0, 0x0);
	(void)alu_sub(BPW(0x6), 0x0, 0, 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_0733;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	rAX = DGW(0xe4f0);
	IC(3);
	goto L_073a;
L_0733:;
	rDI = DGW(0xe4f0);
	rAX = DGW(0x1bb6);
	IC(2);
L_073a:;
	SET_BPW(-0x28, rAX);
	rSI = rDI;
	IC(3);
	goto L_0811;
L_0742:;
	SET_BPW(-0x1a, 0x6);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x21);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1212)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1210)))));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(9);
	CALLF(0x0c07, 0x01bc, 0x075e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(BPW(0xa));
	push16(BPW(0x8));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(7);
	CALLF(0x1199, 0x0038, 0x0771);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	SET_BPW(-0x2a, sSS);
	SET_BPW(-0x2c, rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(BPW(-0x2a));
	push16(BPW(-0x2c));
	IC(10);
	CALLF(0x0c07, 0x25c9, 0x078d);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x1);
	rAX = (uint16_t)alu_sub(rAX, rAX, cpu.cf, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(6);
	if (cond(4))
		goto L_07aa;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1216)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_07aa;
	rAX = 0x1;
	IC(2);
	goto L_07ac;
L_07aa:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_07ac:;
	push16(rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x07b9);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x07c8);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rAX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(4);
	if (cond(4))
		goto L_0810;
	{ (void)alu_sub(rSI, DGW(0xd562), 0, 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_07ea;
	les_bx(0x8);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x38); }
	IC(7);
	if (cond(15))
		goto L_0810;
L_07ea:;
	{ (void)alu_sub(rSI, DGW(0xd564), 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_0802;
	push16(BPW(0xa));
	push16(BPW(0x8));
	IC(3);
	CALLF(0x2b26, 0x06be, 0x07fb);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_0810;
L_0802:;
	rBX = DGW(0xcac0);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xcbae)), rSI);
	{ uint32_t A = DSA(0xcac0); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(4);
L_0810:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0811:;
	{ (void)alu_sub(rSI, BPW(-0x28), 0, 2, 0x3e); }
	IC(2);
	if (cond(13))
		goto L_0819;
	IC(1);
	LOOP(0x0742);
	goto L_0742;
L_0819:;
	SET_DGW(0xcac2, 0x0);
	rAX = DGW(0xcac0);
	{ (void)alu_sub(rAX, DGW(0xcabe), 0, 2, 0x3f); }
	IC(4);
	if (cond(14))
		goto L_0830;
	SET_DGW(0xcabc, 0x1);
	IC(2);
	goto L_0836;
L_0830:;
	SET_DGW(0xcabc, 0x0);
	IC(1);
L_0836:;
	push16(DGW(0xef22));
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x083f);
	rCX = pop16();
	push16(0);
	IC(5);
	CALL_OWN(0x2266, 0x0847);
	rCX = pop16();
	SET_DGW(0xcab6, 0x0);
	push16(DGW(0xef22));
	IC(4);
	CALLF(0x3fb1, 0x028f, 0x0857);
	rCX = pop16();
	push16(DGW(0xcab6));
	IC(4);
	CALL_OWN(0x0002, 0x0860);
	rCX = pop16();
	SET_DGW(0x00e2, 0x1);
	rAX = BPW(-0x26);
	wrs16(LIN(sSS, 0x0014), rAX);
	IC(5);
	goto L_0870;
L_0870:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 0ecc:0874: a lists routine (calls through a pointer) */
int rw_list_0874(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x0883);
	{ uint32_t A = DSA(0x00ec); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = DGW(0x00ec);
	{ (void)alu_sub(rAX, 0x64, 0, 2, 0x38); }
	IC(4);
	if (cond(14))
		goto L_0895;
	SET_DGW(0x00ec, 0x0);
	IC(1);
L_0895:;
	(void)alu_sub(DGW(0x00ec), 0x32, 0, 2, 0x3e);
	IC(2);
	if (cond(13))
		goto L_08a2;
	rSI = DGW(0x00ec);
	IC(2);
	goto L_08ab;
L_08a2:;
	rAX = 0x64;
	rAX = (uint16_t)alu_sub(rAX, DGW(0x00ec), 0, 2, 0x1e);
	rSI = rAX;
	IC(3);
L_08ab:;
	push16(0);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0xa, 2, 0x0);
	rBX = 0x32;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(5); BAIL_RW(0x08b6); }
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x3f, 2, 0x21);
	rBX = 0x32;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(11); BAIL_RW(0x08c2); }
	push16(rAX);
	push16(0x2);
	IC(15);
	CALLF_PTR(0xef08, 0x08cb);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	{ uint32_t A = DSA(0x00ec); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x7), 1, 0x8); }
	IC(3);
	if (cond(4))
		goto L_08d8;
	IC(1);
	goto L_099f;
L_08d8:;
	rAX = DGW(0x00ec);
	rAX = (uint16_t)alu_shift(26, rAX, 3, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) & (uint32_t)(0x3), 2, 0x0);
	rSI = rAX;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	rAX = rSI;
	{ (void)alu_sub(rAX, 0x4, 0, 2, 0x3e); }
	IC(8);
	if (cond(14))
		goto L_08ee;
	rSI = 0x1;
	IC(1);
L_08ee:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1f66)))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1f64)))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x21);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1f62)))));
	push16(0x8);
	IC(11);
	CALLF_PTR(0xef08, 0x090f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	rAX = rSI;
	{ (void)alu_sub(rAX, 0x4, 0, 2, 0x3e); }
	IC(5);
	if (cond(14))
		goto L_091d;
	rSI = 0x1;
	IC(1);
L_091d:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1f66)))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1f64)))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x21);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1f62)))));
	push16(0x9);
	IC(11);
	CALLF_PTR(0xef08, 0x093e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	rAX = rSI;
	{ (void)alu_sub(rAX, 0x4, 0, 2, 0x3e); }
	IC(5);
	if (cond(14))
		goto L_094c;
	rSI = 0x1;
	IC(1);
L_094c:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1f66)))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1f64)))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x21);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1f62)))));
	push16(0xa);
	IC(11);
	CALLF_PTR(0xef08, 0x096d);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	rAX = rSI;
	{ (void)alu_sub(rAX, 0x4, 0, 2, 0x3e); }
	IC(5);
	if (cond(14))
		goto L_097b;
	rSI = 0x1;
	IC(1);
L_097b:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1f66)))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1f64)))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x21);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1f62)))));
	push16(0xb);
	IC(11);
	CALLF_PTR(0xef08, 0x099c);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_099f:;
	rAX = DGW(0x00ec);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	rSI = rAX;
	rAX = rSI;
	rBX = 0x5;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(6); BAIL_RW(0x09ac); }
	rDX = (uint16_t)alu_add(rDX, 0xe, 0, 2, 0x3f);
	rSI = rDX;
	push16(0);
	push16(0);
	push16(0);
	push16(rSI);
	IC(14);
	CALLF_PTR(0xef08, 0x09be);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	rAX = rSI;
	{ (void)alu_sub(rAX, 0x12, 0, 2, 0x3f); }
	IC(5);
	if (cond(14))
		goto L_09cc;
	rSI = 0xe;
	IC(1);
L_09cc:;
	push16(0xf);
	push16(0xf);
	push16(0xf);
	push16(rSI);
	IC(5);
	CALLF_PTR(0xef08, 0x09d7);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	rAX = rSI;
	{ (void)alu_sub(rAX, 0x12, 0, 2, 0x3f); }
	IC(5);
	if (cond(14))
		goto L_09e5;
	rSI = 0xe;
	IC(1);
L_09e5:;
	push16(0x1e);
	push16(0x1e);
	push16(0x1e);
	push16(rSI);
	IC(5);
	CALLF_PTR(0xef08, 0x09f0);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	rAX = rSI;
	{ (void)alu_sub(rAX, 0x12, 0, 2, 0x3f); }
	IC(5);
	if (cond(14))
		goto L_09fe;
	rSI = 0xe;
	IC(1);
L_09fe:;
	push16(0x2d);
	push16(0x2d);
	push16(0x2d);
	push16(rSI);
	IC(5);
	CALLF_PTR(0xef08, 0x0a09);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	rAX = rSI;
	{ (void)alu_sub(rAX, 0x12, 0, 2, 0x3f); }
	IC(5);
	if (cond(14))
		goto L_0a17;
	rSI = 0xe;
	IC(1);
L_0a17:;
	push16(0x3c);
	push16(0x3c);
	push16(0x3c);
	push16(rSI);
	IC(5);
	CALLF_PTR(0xef08, 0x0a22);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x14);
	push16(0xaa);
	IC(4);
	CALLF_PTR(0xeefc, 0x0a2e);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	goto L_0a35;
L_0a35:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 0ecc:0d29: a lists routine (calls mouse_01c5, mouse_0147, gfx_state_028f, speaker_0007, list_069c, list_23f0 and more; calls through a pointer) */
int rw_list_0d29(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x0d38);
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rBX = ESW(0xe);
	rBX = (uint16_t)alu_sub(rBX, 0xfffa, 0, 2, 0x0);
	{ (void)alu_sub(rBX, 0x5, 0, 2, 0x9); }
	IC(9);
	if (cond(6))
		goto L_0d56;
	IC(1);
	goto L_0eff;
L_0d56:;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	IC(2);
	{ uint16_t t = rd16(LIN(sCS, (uint16_t)(rBX + 0xf06)));
	switch (t) {
	case 0x0d72:
		goto L_0d72;
	case 0x0d5d:
		goto L_0d5d;
	case 0x0e00:
		goto L_0e00;
	case 0x0e76:
		goto L_0e76;
	case 0x0dc9:
		goto L_0dc9;
	case 0x0da2:
		goto L_0da2;
	default: break;
	}
	return jump_any(0x0ecc, t); }
L_0d5d:;
	rAX = DGW(0xcab6);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rSI = rAX;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x3f);
	IC(5);
	if (cond(13))
		goto L_0d70;
	rAX = DGW(0xcac4);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xcac2), 0, 2, 0x3f);
	rSI = rAX;
	IC(3);
L_0d70:;
	IC(1);
	goto L_0d85;
L_0d72:;
	rAX = DGW(0xcab6);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rSI = rAX;
	rAX = DGW(0xcac4);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xcac2), 0, 2, 0x0);
	{ (void)alu_sub(rAX, rSI, 0, 2, 0x3f); }
	IC(7);
	if (cond(13))
		goto L_0d85;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x3f);
	IC(1);
L_0d85:;
	IC(1);
	CALLF(0x45f7, 0x01c5, 0x0d8a);
	push16(rSI);
	push16(DGW(0xcab6));
	IC(4);
	CALL_OWN(0x069c, 0x0d93);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	CALLF(0x45f7, 0x0147, 0x0d9b);
	SET_DGW(0xcab6, rSI);
	IC(2);
	goto L_0eff;
L_0da2:;
	(void)alu_sub(DGW(0xcab6), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0dc6;
	IC(1);
	CALLF(0x45f7, 0x01c5, 0x0dae);
	push16(0);
	push16(DGW(0xcab6));
	IC(4);
	CALL_OWN(0x069c, 0x0db8);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	CALLF(0x45f7, 0x0147, 0x0dc0);
	SET_DGW(0xcab6, 0x0);
	IC(1);
L_0dc6:;
	IC(1);
	goto L_0eff;
L_0dc9:;
	rAX = DGW(0xcac4);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xcac2), 0, 2, 0x0);
	{ (void)alu_sub(rAX, DGW(0xcab6), 0, 2, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_0dfd;
	IC(1);
	CALLF(0x45f7, 0x01c5, 0x0ddb);
	rAX = DGW(0xcac4);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xcac2), 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xcab6));
	IC(6);
	CALL_OWN(0x069c, 0x0deb);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	CALLF(0x45f7, 0x0147, 0x0df3);
	rAX = DGW(0xcac4);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xcac2), 0, 2, 0x0);
	SET_DGW(0xcab6, rAX);
	IC(3);
L_0dfd:;
	IC(1);
	goto L_0eff;
L_0e00:;
	(void)alu_sub(DGW(0xcabc), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0e66;
	IC(1);
	CALLF(0x45f7, 0x01c5, 0x0e0c);
	push16(DGW(0xcab6));
	IC(4);
	CALL_OWN(0x23f0, 0x0e15);
	rCX = pop16();
	rAX = DGW(0xcabe);
	{ uint32_t A = DSA(0xcac2); uint32_t r = alu_add(rd16(A), rAX, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = DGW(0xcac2);
	{ (void)alu_sub(rAX, DGW(0xcac0), 0, 2, 0x3f); }
	IC(6);
	if (cond(12))
		goto L_0e2c;
	SET_DGW(0xcac2, 0x0);
	IC(1);
L_0e2c:;
	push16(DGW(0xef22));
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x0e35);
	rCX = pop16();
	push16(DGW(0xcac2));
	IC(5);
	CALL_OWN(0x2266, 0x0e3f);
	rCX = pop16();
	SET_DGW(0xcab6, 0x0);
	push16(DGW(0xef22));
	IC(4);
	CALLF(0x3fb1, 0x028f, 0x0e4f);
	rCX = pop16();
	push16(DGW(0xcab6));
	IC(4);
	CALL_OWN(0x0002, 0x0e58);
	rCX = pop16();
	IC(2);
	CALLF(0x45f7, 0x0147, 0x0e5e);
	SET_DGW(0x00e2, 0x1);
	IC(2);
	goto L_0e73;
L_0e66:;
	push16(0x28);
	push16(0xc8);
	IC(3);
	CALLF(0x4681, 0x0007, 0x0e70);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_0e73:;
	IC(1);
	goto L_0eff;
L_0e76:;
	(void)alu_sub(DGW(0xcabc), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0ef0;
	IC(1);
	CALLF(0x45f7, 0x01c5, 0x0e82);
	push16(DGW(0xcab6));
	IC(4);
	CALL_OWN(0x23f0, 0x0e8b);
	rCX = pop16();
	rAX = DGW(0xcabe);
	{ uint32_t A = DSA(0xcac2); uint32_t r = alu_sub(rd16(A), rAX, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	(void)alu_sub(DGW(0xcac2), 0x0, 0, 2, 0x3f);
	IC(5);
	if (cond(13))
		goto L_0eb6;
	SET_DGW(0xcac2, 0x0);
	IC(2);
	goto L_0ea9;
L_0ea2:;
	rAX = DGW(0xcabe);
	{ uint32_t A = DSA(0xcac2); uint32_t r = alu_add(rd16(A), rAX, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(2);
L_0ea9:;
	rAX = DGW(0xcac2);
	rAX = (uint16_t)alu_add(rAX, DGW(0xcabe), 0, 2, 0x0);
	{ (void)alu_sub(rAX, DGW(0xcac0), 0, 2, 0x3f); }
	IC(4);
	if (cond(12)) {
		LOOP(0x0ea2);
		goto L_0ea2;
	}
L_0eb6:;
	push16(DGW(0xef22));
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x0ebf);
	rCX = pop16();
	push16(DGW(0xcac2));
	IC(5);
	CALL_OWN(0x2266, 0x0ec9);
	rCX = pop16();
	SET_DGW(0xcab6, 0x0);
	push16(DGW(0xef22));
	IC(4);
	CALLF(0x3fb1, 0x028f, 0x0ed9);
	rCX = pop16();
	push16(DGW(0xcab6));
	IC(4);
	CALL_OWN(0x0002, 0x0ee2);
	rCX = pop16();
	IC(2);
	CALLF(0x45f7, 0x0147, 0x0ee8);
	SET_DGW(0x00e2, 0x1);
	IC(2);
	goto L_0efd;
L_0ef0:;
	push16(0x28);
	push16(0xc8);
	IC(3);
	CALLF(0x4681, 0x0007, 0x0efa);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_0efd:;
	IC(1);
	goto L_0eff;
L_0eff:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_0f03;
L_0f03:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 0ecc:0f12: a lists routine (calls through a pointer) */
int rw_list_0f12(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	STACK_CHECK(6, 0x0f22);
	(void)alu_sub(DGW(0xcabc), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_0f55;
	rAX = DGW(0xcaae);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x2, 0x1);
	rAX = DGW(0xcab0);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x2, 0x1);
	IC(13);
	goto L_0f7f;
L_0f55:;
	rAX = DGW(0xcaae);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x2, 0x0);
	rAX = DGW(0xcab0);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x2, 0x0);
	IC(12);
L_0f7f:;
	rAX = DGW(0xcaae);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x48);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x4, 0, 2, 0x0);
	rSI = rAX;
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = DGW(0xcaae);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4a), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xe, 0, 2, 0x0);
	rDI = rAX;
	(void)alu_sub(DGW(0xcabc), 0x0, 0, 2, 0x3f);
	IC(22);
	if (cond(5))
		goto L_0fc7;
	IC(1);
	goto L_1051;
L_0fc7:;
	push16(DGW(0xef32));
	rAX = (uint16_t)((uint16_t)(rDI + 0xfffa));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0006));
	push16(rAX);
	push16(rSI);
	IC(7);
	HLINE_PTR(0x0fd8);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xef26));
	rAX = (uint16_t)((uint16_t)(rDI + 0xfff9));
	push16(rAX);
	push16(rSI);
	IC(6);
	POINT_PTR(0x0fe8);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef26));
	rAX = (uint16_t)((uint16_t)(rDI + 0xfff8));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	push16(rAX);
	IC(7);
	POINT_PTR(0x0ffb);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef26));
	rAX = (uint16_t)((uint16_t)(rDI + 0xfff7));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0002));
	push16(rAX);
	IC(7);
	POINT_PTR(0x100e);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef26));
	rAX = (uint16_t)((uint16_t)(rDI + 0xfff6));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0003));
	push16(rAX);
	IC(7);
	POINT_PTR(0x1021);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef30));
	rAX = (uint16_t)((uint16_t)(rDI + 0xfff7));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0004));
	push16(rAX);
	IC(7);
	POINT_PTR(0x1034);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef30));
	rAX = (uint16_t)((uint16_t)(rDI + 0xfff8));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0005));
	push16(rAX);
	IC(7);
	POINT_PTR(0x1047);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef30));
	IC(3);
	goto L_10d8;
L_1051:;
	push16(DGW(0xef24));
	rAX = (uint16_t)((uint16_t)(rDI + 0xfffa));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0006));
	push16(rAX);
	push16(rSI);
	IC(7);
	HLINE_PTR(0x1062);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xef24));
	rAX = (uint16_t)((uint16_t)(rDI + 0xfff9));
	push16(rAX);
	push16(rSI);
	IC(6);
	POINT_PTR(0x1072);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef24));
	rAX = (uint16_t)((uint16_t)(rDI + 0xfff8));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	push16(rAX);
	IC(7);
	POINT_PTR(0x1085);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef24));
	rAX = (uint16_t)((uint16_t)(rDI + 0xfff7));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0002));
	push16(rAX);
	IC(7);
	POINT_PTR(0x1098);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef24));
	rAX = (uint16_t)((uint16_t)(rDI + 0xfff6));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0003));
	push16(rAX);
	IC(7);
	POINT_PTR(0x10ab);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef24));
	rAX = (uint16_t)((uint16_t)(rDI + 0xfff7));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0004));
	push16(rAX);
	IC(7);
	POINT_PTR(0x10be);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef24));
	rAX = (uint16_t)((uint16_t)(rDI + 0xfff8));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0005));
	push16(rAX);
	IC(7);
	POINT_PTR(0x10d1);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef24));
	IC(2);
L_10d8:;
	rAX = (uint16_t)((uint16_t)(rDI + 0xfff9));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0006));
	push16(rAX);
	IC(5);
	POINT_PTR(0x10e4);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rAX = DGW(0xcab0);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x48);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x4, 0, 2, 0x0);
	rSI = rAX;
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = DGW(0xcab0);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4a), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x9, 0, 2, 0x0);
	rDI = rAX;
	(void)alu_sub(DGW(0xcabc), 0x0, 0, 2, 0x3f);
	IC(23);
	if (cond(5))
		goto L_112f;
	IC(1);
	goto L_11b6;
L_112f:;
	push16(DGW(0xef2e));
	rAX = (uint16_t)((uint16_t)(rDI + 0xfffc));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0006));
	push16(rAX);
	push16(rSI);
	IC(7);
	HLINE_PTR(0x1140);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xef26));
	rAX = (uint16_t)((uint16_t)(rDI + 0xfffd));
	push16(rAX);
	push16(rSI);
	IC(6);
	POINT_PTR(0x1150);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef26));
	rAX = (uint16_t)((uint16_t)(rDI + 0xfffe));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	push16(rAX);
	IC(7);
	POINT_PTR(0x1163);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef26));
	rAX = (uint16_t)((uint16_t)(rDI + 0xffff));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0002));
	push16(rAX);
	IC(7);
	POINT_PTR(0x1176);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef30));
	push16(rDI);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0003));
	push16(rAX);
	IC(6);
	POINT_PTR(0x1186);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef30));
	rAX = (uint16_t)((uint16_t)(rDI + 0xffff));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0004));
	push16(rAX);
	IC(7);
	POINT_PTR(0x1199);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef30));
	rAX = (uint16_t)((uint16_t)(rDI + 0xfffe));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0005));
	push16(rAX);
	IC(7);
	POINT_PTR(0x11ac);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef30));
	IC(3);
	goto L_123a;
L_11b6:;
	push16(DGW(0xef24));
	rAX = (uint16_t)((uint16_t)(rDI + 0xfffc));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0006));
	push16(rAX);
	push16(rSI);
	IC(7);
	HLINE_PTR(0x11c7);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xef24));
	rAX = (uint16_t)((uint16_t)(rDI + 0xfffd));
	push16(rAX);
	push16(rSI);
	IC(6);
	POINT_PTR(0x11d7);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef24));
	rAX = (uint16_t)((uint16_t)(rDI + 0xfffe));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	push16(rAX);
	IC(7);
	POINT_PTR(0x11ea);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef24));
	rAX = (uint16_t)((uint16_t)(rDI + 0xffff));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0002));
	push16(rAX);
	IC(7);
	POINT_PTR(0x11fd);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef24));
	push16(rDI);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0003));
	push16(rAX);
	IC(6);
	POINT_PTR(0x120d);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef24));
	rAX = (uint16_t)((uint16_t)(rDI + 0xffff));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0004));
	push16(rAX);
	IC(7);
	POINT_PTR(0x1220);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef24));
	rAX = (uint16_t)((uint16_t)(rDI + 0xfffe));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0005));
	push16(rAX);
	IC(7);
	POINT_PTR(0x1233);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef24));
	IC(2);
L_123a:;
	rAX = (uint16_t)((uint16_t)(rDI + 0xfffd));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0006));
	push16(rAX);
	IC(5);
	POINT_PTR(0x1246);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(5);
	return retf();
}

/* 0ecc:124d: a lists routine (calls icons_0210, list_0f12) */
int rw_list_124d(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x125b);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALL_OWN(0x0f12, 0x1265);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	push16(DGW(0xef22));
	push16(0x5);
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = DGW(0xcab2);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4e), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xffee, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xcab2);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001e)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfffc, 0, 2, 0x3f);
	push16(rAX);
	IC(25);
	CALLF(0x2081, 0x0210, 0x12b2);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(DGW(0xef22));
	push16(0x7);
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = DGW(0xcab2);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4e), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xffee, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xcab2);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001e)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x2);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfffc, 0, 2, 0x3f);
	push16(rAX);
	IC(25);
	CALLF(0x2081, 0x0210, 0x1300);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 0ecc:1521: a lists routine (no calls) */
int rw_list_1521(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x152f);
	rAX = DGW(0xcabc);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 0ecc:1536: a lists routine (calls dlg_00e2, dlg_2862, dlg_3dfa, dlg_2a9b, dialogs_298b) */
int rw_list_1536(void)
{
	enter(0x20);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x1547);
	push16(DGW(0xef3a));
	push16(DGW(0xef3e));
	push16(0);
	push16(0);
	IC(5);
	CALLF(0x4029, 0x00e2, 0x1558);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_BPW(-0xe, rDX);
	SET_BPW(-0x10, rAX);
	les_bx(-0x10);
	SET_ESW(0xe, 0x0);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_BPW(-0x12, rDX);
	SET_BPW(-0x14, rAX);
	les_bx(-0x14);
	SET_ESW(0xc, 0x1);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_BPW(-0x16, rDX);
	SET_BPW(-0x18, rAX);
	les_bx(-0x18);
	SET_ESW(0x16, 0xecc);
	SET_ESW(0x14, 0x124d);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_BPW(-0x1a, rDX);
	SET_BPW(-0x1c, rAX);
	les_bx(-0x1c);
	SET_ESW(0x1e, 0xecc);
	SET_ESW(0x1c, 0x874);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_BPW(-0x1e, rDX);
	SET_BPW(-0x20, rAX);
	les_bx(-0x20);
	SET_ESW(0x1a, 0xecc);
	SET_ESW(0x18, 0x18f2);
	push16(0xecc);
	push16(0xa7b);
	push16(0xffff);
	push16(0x4029);
	push16(0x17d0);
	push16(0x20);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(45);
	CALLF(0x4029, 0x2862, 0x15f7);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x0);
	rBX = DGW(0xcabe);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac4))));
	rAX = (uint16_t)alu_add(rAX, DGW(0xcac8), 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	rSI = rAX;
	{ (void)alu_sub(rSI, 0xf0, 0, 2, 0x3f); }
	IC(9);
	if (cond(14))
		goto L_1616;
	rSI = 0xf0;
	IC(1);
L_1616:;
	push16(sDS);
	push16(0x100);
	push16(0);
	push16(0x4029);
	push16(0x17d0);
	push16(rSI);
	push16(sDS);
	push16(0xcba2);
	push16(0x2);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(12);
	CALLF(0x4029, 0x3dfa, 0x1634);
	rSP = (uint16_t)alu_add(rSP, 0x16, 0, 2, 0x0);
	SET_DGW(0xcab2, rAX);
	rAX = DGW(0xcab2);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-0x4);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x004a)); uint32_t r = alu_sub(rd16(A), 0x11, 0, 2, 0x3f); wr16(A, (uint16_t)(r)); }
	push16(0xecc);
	push16(0xd15);
	push16(DGW(0xcab2));
	push16(0x4029);
	push16(0x17d0);
	push16(0x9);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(17);
	CALLF(0x4029, 0x2862, 0x166b);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(0xecc);
	push16(0xd29);
	push16(0xfffd);
	push16(0xecc);
	push16(0x1521);
	push16(sDS);
	push16(0x101);
	push16(0xe);
	push16(0xf);
	push16(DGW(0xcac8));
	push16(0xc8);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(15);
	CALLF(0x4029, 0x2a9b, 0x1696);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x0);
	SET_DGW(0xcaae, rAX);
	push16(0xecc);
	push16(0xd29);
	push16(0xfffc);
	push16(0xecc);
	push16(0x1521);
	push16(sDS);
	push16(0x102);
	push16(0xe);
	push16(0xf);
	rBX = DGW(0xcabe);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac4)))));
	push16(0xc8);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(18);
	CALLF(0x4029, 0x2a9b, 0x16cb);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x0);
	SET_DGW(0xcab0, rAX);
	rAX = DGW(0xcaae);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-0x4);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0xc, 0x149);
	rAX = DGW(0xcab0);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-0x4);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0xc, 0x151);
	push16(0xecc);
	push16(0xd29);
	push16(0xfffe);
	push16(0x4029);
	push16(0x17d0);
	push16(0x14f);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(23);
	CALLF(0x4029, 0x2862, 0x1717);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(0xecc);
	push16(0xd29);
	push16(0xffff);
	push16(0x4029);
	push16(0x17d0);
	push16(0x147);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(10);
	CALLF(0x4029, 0x2862, 0x1736);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(0xecc);
	push16(0xd29);
	push16(0xfffb);
	push16(0x4029);
	push16(0x17d0);
	push16(0x148);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(10);
	CALLF(0x4029, 0x2862, 0x1755);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(0xecc);
	push16(0xd29);
	push16(0xfffa);
	push16(0x4029);
	push16(0x17d0);
	push16(0x150);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(10);
	CALLF(0x4029, 0x2862, 0x1774);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x0);
	(void)alu_sub(DGW(0xef3a), 0x190, 0, 2, 0x3f);
	IC(3);
	if (cond(13))
		goto L_1783;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x3f);
	IC(2);
	goto L_1786;
L_1783:;
	rDI = 0x5;
	IC(1);
L_1786:;
	push16(0xecc);
	push16(0xa38);
	push16(0);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x2322));
	push16(DGW(0x2320));
	push16(0xffff);
	push16(0xffff);
	rAX = (uint16_t)((uint16_t)(rDI + 0x0032));
	push16(rAX);
	push16(0xfa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(15);
	CALLF(0x4029, 0x2a9b, 0x17b2);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x0);
	SET_BPW(-0xa, rAX);
	push16(0xecc);
	push16(0xbca);
	push16(0);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x2362));
	push16(DGW(0x2360));
	push16(0xffff);
	push16(0xffff);
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x46, 0, 2, 0x3f);
	push16(rAX);
	push16(0xfa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(19);
	CALLF(0x4029, 0x2a9b, 0x17e8);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x0);
	SET_BPW(-0x8, rAX);
	push16(0x4029);
	push16(0x5c8d);
	push16(0);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x227a));
	push16(DGW(0x2278));
	push16(0xffff);
	push16(0xffff);
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x3, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5a, 0, 2, 0x3f);
	push16(rAX);
	push16(0xfa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(19);
	CALLF(0x4029, 0x2a9b, 0x181f);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x0);
	SET_BPW(-0x6, rAX);
	SET_BPW(-0xc, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(5);
	goto L_1871;
L_182e:;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff6));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)(rds16(LIN(sSS, rBX)));
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	sES = BPW(-0x2);
	rBX = (uint16_t)alu_add(rBX, BPW(-0x4), 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4c);
	{ (void)alu_sub(rAX, BPW(-0xc), 0, 2, 0x38); }
	IC(12);
	if (cond(14))
		goto L_1870;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff6));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)(rds16(LIN(sSS, rBX)));
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	sES = BPW(-0x2);
	rBX = (uint16_t)alu_add(rBX, BPW(-0x4), 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4c);
	SET_BPW(-0xc, rAX);
	IC(11);
L_1870:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_1871:;
	{ (void)alu_sub(rSI, 0x3, 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x182e);
		goto L_182e;
	}
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_189b;
L_187a:;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff6));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)(rds16(LIN(sSS, rBX)));
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	sES = BPW(-0x2);
	rBX = (uint16_t)alu_add(rBX, BPW(-0x4), 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = BPW(-0xc);
	SET_ESW(0x4c, rAX);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(12);
L_189b:;
	{ (void)alu_sub(rSI, 0x3, 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x187a);
		goto L_187a;
	}
	push16(0xecc);
	push16(0x132c);
	rBX = DGW(0xcabe);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = 0xcac2;
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, rBX)));
	rAX = (uint16_t)alu_add(rAX, 0xd, 0, 2, 0x0);
	push16(rAX);
	rBX = DGW(0xcabe);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac2))));
	rAX = (uint16_t)alu_add(rAX, 0xa8, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xcac8);
	rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xcac6);
	rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(24);
	CALLF(0x4029, 0x298b, 0x18e3);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	IC(4);
	goto L_18ee;
L_18ee:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 0ecc:18f2: a lists routine (calls mouse_01c5, gfx_state_028f, text_0684, mouse_0147, list_23f0, list_0704 and more) */
int rw_list_18f2(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x1900);
	rAX = DGW(0xcab2);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	{ (void)alu_sub(rAX, DGW(0xcab4), 0, 2, 0x3f); }
	IC(8);
	if (cond(5))
		goto L_191c;
	IC(1);
	goto L_19b7;
L_191c:;
	IC(1);
	CALLF(0x45f7, 0x01c5, 0x1921);
	push16(DGW(0xef28));
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x192a);
	rCX = pop16();
	rBX = DGW(0xcab4);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x00e6)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x00e4)))));
	rAX = DGW(0xef40);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xef42);
	rAX = (uint16_t)alu_add(rAX, 0x14, 0, 2, 0x3f);
	push16(rAX);
	IC(12);
	CALLF(0x4699, 0x0684, 0x194d);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xef22));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x1959);
	rCX = pop16();
	rAX = DGW(0xcab2);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	SET_DGW(0xcab4, rAX);
	rBX = DGW(0xcab4);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x00e6)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x00e4)))));
	rAX = DGW(0xef40);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xef42);
	rAX = (uint16_t)alu_add(rAX, 0x14, 0, 2, 0x3f);
	push16(rAX);
	IC(19);
	CALLF(0x4699, 0x0684, 0x1992);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xcab6));
	IC(5);
	CALL_OWN(0x23f0, 0x199e);
	rCX = pop16();
	push16(DGW(0xcaba));
	push16(DGW(0xcab8));
	push16(DGW(0xcab4));
	IC(6);
	CALL_OWN(0x0704, 0x19af);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(2);
	CALLF(0x45f7, 0x0147, 0x19b7);
L_19b7:;
	(void)alu_sub(DGW(0x00e2), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_19db;
	IC(1);
	CALLF(0x45f7, 0x01c5, 0x19c3);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALL_OWN(0x0f12, 0x19cd);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	CALLF(0x45f7, 0x0147, 0x19d5);
	SET_DGW(0x00e2, 0x0);
	IC(1);
L_19db:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 0ecc:19e1: a lists routine (calls text_0b87, gfx_3f60_00f0, crt_5754) */
int rw_list_19e1(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x19f0);
	(void)alu_sub(DGW(0x00ee), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_19fa;
	IC(1);
	goto L_1a89;
L_19fa:;
	SET_DGW(0xcc86, 0xa);
	push16(sDS);
	push16(0x103);
	IC(4);
	CALLF(0x4699, 0x0b87, 0x1a09);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = rAX;
	rAX = DGW(0xcc86);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x3f);
	SET_DGW(0xcc88, rAX);
	push16(DGW(0x20c2));
	push16(DGW(0x20c0));
	IC(9);
	CALLF(0x4699, 0x0b87, 0x1a26);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(rAX);
	push16(sDS);
	push16(0x113);
	IC(5);
	CALLF(0x4699, 0x0b87, 0x1a33);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDX = pop16();
	rDX = (uint16_t)alu_add(rDX, rAX, 0, 2, 0x0);
	rSI = rDX;
	rAX = DGW(0xcc88);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x3, 0, 2, 0x3f);
	SET_DGW(0xcc8a, rAX);
	rAX = DGW(DG_CFG_MAXROUNDS);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	push16(rDX);
	push16(rAX);
	IC(13);
	CALLF(0x3f60, 0x00f0, 0x1a51);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(rDX);
	push16(rAX);
	push16(DGW(0x2266));
	push16(DGW(0x2264));
	push16(sDS);
	push16(0xe05e);
	IC(8);
	CALLF(0x0110, 0x5754, 0x1a67);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(sDS);
	push16(0xe05e);
	IC(4);
	CALLF(0x4699, 0x0b87, 0x1a73);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = rAX;
	rAX = DGW(0xef3e);
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfff6, 0, 2, 0x3f);
	SET_DGW(0xcc8c, rAX);
	SET_DGW(0x00ee, 0x0);
	IC(7);
L_1a89:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 0ecc:1aa8: a lists routine (calls crt_2d25, gfx_util_0180, gfx_state_028f, text_0684, crt_5754, listh_0038 and more; calls through a pointer) */
int rw_list_1aa8(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x26);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x1ab9);
	rAX = 0xecc;
	rBX = 0x1a9a;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x1ac4);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_DGW(0xcaba, rDX);
	SET_DGW(0xcab8, rAX);
	push16(DGW(0xef28));
	rAX = DGW(0xef40);
	rAX = (uint16_t)alu_add(rAX, 0xfffc, 0, 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, DGW(0x6e28), 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xef3e);
	rAX = (uint16_t)alu_add(rAX, 0xfffb, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0x518e));
	push16(0x5);
	IC(15);
	BOX_PTR(0x1af1);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	IC(3);
	CALL_OWN(0x19e1, 0x1af8);
	IC(3);
	CALL_OWN(0x24ba, 0x1afd);
	(void)alu_sub(BPW(0xa), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_1b06;
	IC(1);
	goto L_1ced;
L_1b06:;
	push16(0);
	push16(0);
	push16(0);
	push16(0);
	IC(5);
	CALLF_PTR(0xef08, 0x1b12);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0);
	push16(0x3f);
	push16(0x3f);
	push16(0x1);
	IC(6);
	CALLF_PTR(0xef08, 0x1b21);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0xa);
	push16(0xa);
	push16(0x3f);
	push16(0x2);
	IC(6);
	CALLF_PTR(0xef08, 0x1b30);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x3f);
	push16(0x3f);
	push16(0x3f);
	push16(0x3);
	IC(6);
	CALLF_PTR(0xef08, 0x1b3f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x3f);
	push16(0x17);
	push16(0x3f);
	push16(0x4);
	IC(6);
	CALLF_PTR(0xef08, 0x1b4e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0xf);
	push16(0xf);
	push16(0x28);
	push16(0x5);
	IC(6);
	CALLF_PTR(0xef08, 0x1b5d);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x11);
	push16(0x19);
	push16(0x26);
	push16(0x6);
	IC(6);
	CALLF_PTR(0xef08, 0x1b6c);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0);
	push16(0);
	push16(0x3f);
	push16(0x7);
	IC(6);
	CALLF_PTR(0xef08, 0x1b7b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0xa);
	push16(0x20);
	push16(0x3f);
	push16(0x8);
	IC(6);
	CALLF_PTR(0xef08, 0x1b8a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x3f);
	push16(0);
	push16(0x3f);
	push16(0x9);
	IC(6);
	CALLF_PTR(0xef08, 0x1b99);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0xc);
	push16(0xc);
	push16(0x3f);
	push16(0xa);
	IC(6);
	CALLF_PTR(0xef08, 0x1ba8);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x1e);
	push16(0);
	push16(0x3f);
	push16(0xb);
	IC(6);
	CALLF_PTR(0xef08, 0x1bb7);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x1e);
	push16(0xa);
	push16(0xa);
	push16(0xc);
	IC(6);
	CALLF_PTR(0xef08, 0x1bc6);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0xf);
	push16(0xf);
	push16(0xf);
	push16(0xd);
	IC(6);
	CALLF_PTR(0xef08, 0x1bd5);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0);
	push16(0);
	push16(0);
	push16(0xe);
	IC(6);
	CALLF_PTR(0xef08, 0x1be4);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0xf);
	push16(0xf);
	push16(0xf);
	push16(0xf);
	IC(6);
	CALLF_PTR(0xef08, 0x1bf3);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x1e);
	push16(0x1e);
	push16(0x1e);
	push16(0x10);
	IC(6);
	CALLF_PTR(0xef08, 0x1c02);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x2d);
	push16(0x2d);
	push16(0x2d);
	push16(0x11);
	IC(6);
	CALLF_PTR(0xef08, 0x1c11);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x3c);
	push16(0x3c);
	push16(0x3c);
	push16(0x12);
	IC(6);
	CALLF_PTR(0xef08, 0x1c20);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x2d);
	push16(0x2d);
	push16(0x2d);
	push16(0x13);
	IC(6);
	CALLF_PTR(0xef08, 0x1c2f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x3c);
	push16(0x14);
	push16(0x14);
	push16(0x14);
	IC(6);
	CALLF_PTR(0xef08, 0x1c3e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x15);
	push16(0xaa);
	IC(4);
	CALLF_PTR(0xeefc, 0x1c4a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = DGW(0xef40);
	rAX = (uint16_t)alu_add(rAX, 0x11, 0, 2, 0x0);
	rSI = rAX;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(6);
	goto L_1c75;
L_1c59:;
	rBX = rDI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = DGW(0xef42);
	rAX = (uint16_t)alu_add(rAX, 0x9, 0, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xcac6)), rAX);
	rBX = rDI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xcac8)), rSI);
	rSI = (uint16_t)alu_add(rSI, 0x14, 0, 2, 0x0);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(10);
L_1c75:;
	rAX = DGW(0xef3a);
	rAX = (uint16_t)alu_add(rAX, 0xffec, 0, 2, 0x0);
	{ (void)alu_sub(rAX, rSI, 0, 2, 0x38); }
	IC(4);
	if (cond(14))
		goto L_1c84;
	{ (void)alu_sub(rDI, 0x2c, 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x1c59);
		goto L_1c59;
	}
L_1c84:;
	SET_DGW(0xcabe, rDI);
	rAX = DGW(0xef42);
	rAX = (uint16_t)alu_add(rAX, 0xc8, 0, 2, 0x0);
	SET_DGW(0xcba2, rAX);
	rAX = DGW(0xcba2);
	rAX = (uint16_t)alu_add(rAX, 0x12, 0, 2, 0x0);
	SET_DGW(0xcba4, rAX);
	SET_DGW(0xcba6, 0x1);
	SET_DGW(0xcba8, 0x1);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(11);
	goto L_1ce7;
L_1caa:;
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac8))));
	rAX = (uint16_t)alu_add(rAX, 0xd, 0, 2, 0x0);
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac6))));
	rAX = (uint16_t)alu_add(rAX, 0xa8, 0, 2, 0x0);
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac8))));
	rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x0);
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac6))));
	rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x3f);
	push16(rAX);
	IC(21);
	CALLF(0x3ebb, 0x0180, 0x1ce3);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_1ce7:;
	{ (void)alu_sub(rSI, DGW(0xcabe), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x1caa);
		goto L_1caa;
	}
L_1ced:;
	les_bx(0x6);
	push16(ESW(0x1a));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x1cf9);
	rCX = pop16();
	les_bx(0x6);
	push16(ESW(0xb8));
	push16(ESW(0xb6));
	push16(DGW(0x518e));
	push16(DGW(0xcc86));
	IC(7);
	CALLF(0x4699, 0x0684, 0x1d14);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xef22));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x1d20);
	rCX = pop16();
	push16(DGW(0x20c2));
	push16(DGW(0x20c0));
	push16(sDS);
	push16(0x115);
	push16(sDS);
	push16(0xe05e);
	IC(8);
	CALLF(0x0110, 0x5754, 0x1d36);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(sDS);
	push16(0xe05e);
	push16(DGW(0x518e));
	push16(DGW(0xcc88));
	IC(6);
	CALLF(0x4699, 0x0684, 0x1d4a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(sSS);
	SET_BPW(-0x16, 0x6);
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(9);
	CALLF(0x1199, 0x0038, 0x1d63);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(4);
	CALLF(0x0bb8, 0x003b, 0x1d6f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(rDX);
	push16(rAX);
	push16(DGW(0x20be));
	push16(DGW(0x20bc));
	push16(sDS);
	push16(0xe05e);
	IC(8);
	CALLF(0x0110, 0x5754, 0x1d85);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x1d94);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(sDS);
	push16(0xe05e);
	push16(DGW(0x518e));
	push16(DGW(0xcc8a));
	IC(6);
	CALLF(0x4699, 0x0684, 0x1da8);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = DGW(DG_CFG_MAXROUNDS);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xe342), 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x1, 0, 2, 0x3f); }
	IC(5);
	if (cond(5))
		goto L_1dcd;
	a_[3] = DGW(0x226a);
	a_[2] = DGW(0x2268);
	a_[1] = sDS;
	a_[0] = 0xe05e;
	IC(5);
	LIB_CALL(4, L_STRCPY, CALLF(0x0110, 0x584d, 0x1dc8), 0x1dc8, lib_strcpy(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	(void)alu_add((uint16_t)(rSP - 0x8), 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_1df5;
L_1dcd:;
	rAX = DGW(DG_CFG_MAXROUNDS);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xe342), 0, 2, 0x3f);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	push16(rDX);
	push16(rAX);
	IC(6);
	CALLF(0x3f60, 0x00f0, 0x1ddc);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(rDX);
	push16(rAX);
	push16(DGW(0x2266));
	push16(DGW(0x2264));
	push16(sDS);
	push16(0xe05e);
	IC(8);
	CALLF(0x0110, 0x5754, 0x1df2);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	IC(1);
L_1df5:;
	push16(sDS);
	push16(0xe05e);
	push16(DGW(0x518e));
	push16(DGW(0xcc8c));
	IC(5);
	CALLF(0x4699, 0x0684, 0x1e06);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xef22));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x1e12);
	rCX = pop16();
	SET_DGW(0xcab4, 0x0);
	rBX = DGW(0xcab4);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x00e6)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x00e4)))));
	rAX = DGW(0xef40);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xef42);
	rAX = (uint16_t)alu_add(rAX, 0x14, 0, 2, 0x3f);
	push16(rAX);
	IC(13);
	CALLF(0x4699, 0x0684, 0x1e3b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(DGW(0xcab4));
	IC(6);
	CALL_OWN(0x0704, 0x1e4c);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(3);
	CALL_OWN(0x1536, 0x1e53);
	SET_BPW(-0x24, rDX);
	SET_BPW(-0x26, rAX);
	SET_DGW(0xcab4, 0x0);
	push16(0);
	push16(BPW(-0x24));
	push16(BPW(-0x26));
	IC(7);
	CALLF(0x4029, 0x045d, 0x1e6c);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0xef28));
	les_bx(-0x26);
	rAX = ESW(0x2);
	rDX = DGW(0xcab2);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(-0x26);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4e), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xcab2);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-0x26);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4c);
	les_bx(-0x26);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	push16(rAX);
	les_bx(-0x26);
	rAX = ESW(0x2);
	rDX = DGW(0xcab2);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(-0x26);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4a), 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xcab2);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-0x26);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x48);
	les_bx(-0x26);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x1);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	IC(42);
	BOX_PTR(0x1ee8);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(BPW(-0x24));
	push16(BPW(-0x26));
	IC(4);
	CALLF(0x4029, 0x024c, 0x1ef6);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(DGW(0xcab6));
	IC(5);
	CALL_OWN(0x23f0, 0x1f02);
	rCX = pop16();
	push16(DGW(0xef28));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x1f0c);
	rCX = pop16();
	rBX = DGW(0xcab4);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x00e6)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x00e4)))));
	rAX = DGW(0xef40);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xef42);
	rAX = (uint16_t)alu_add(rAX, 0x14, 0, 2, 0x3f);
	push16(rAX);
	IC(12);
	CALLF(0x4699, 0x0684, 0x1f2f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = BPW(-0x22);
	wrs16(LIN(sSS, 0x0014), rAX);
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(7);
	return retf();
}

/* 0ecc:2266: a lists routine (calls crt_5754, text_0684, 2081:01a3, icons_0135) */
int rw_list_2266(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	STACK_CHECK(6, 0x2276);
	rAX = DGW(0xcac0);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xcac2), 0, 2, 0x0);
	{ (void)alu_sub(rAX, DGW(0xcabe), 0, 2, 0x38); }
	IC(4);
	if (cond(14))
		goto L_228c;
	rAX = DGW(0xcac2);
	rAX = (uint16_t)alu_add(rAX, DGW(0xcabe), 0, 2, 0x0);
	IC(3);
	goto L_228f;
L_228c:;
	rAX = DGW(0xcac0);
	IC(1);
L_228f:;
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	SET_DGW(0xcac4, rAX);
	rDI = BPW(0x6);
	IC(4);
	goto L_23e1;
L_2299:;
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rSI = rDI;
	rSI = (uint16_t)alu_add(rSI, rSI, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rSI + 0xcbae))));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	push16(sDS);
	push16(0x119);
	push16(sDS);
	push16(0xe05e);
	IC(13);
	CALLF(0x0110, 0x5754, 0x22be);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	push16(sDS);
	push16(0xe05e);
	rBX = rDI;
	rBX = (uint16_t)alu_sub(rBX, DGW(0xcac2), 0, 2, 0x0);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac8)))));
	rBX = rDI;
	rBX = (uint16_t)alu_sub(rBX, DGW(0xcac2), 0, 2, 0x0);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac6)))));
	IC(12);
	CALLF(0x4699, 0x0684, 0x22e4);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = DGW(0x6e2a);
	{ (void)alu_sub(rAX, DGW(0xef28), 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_231d;
	rBX = rDI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcbae)))));
	rBX = rDI;
	rBX = (uint16_t)alu_sub(rBX, DGW(0xcac2), 0, 2, 0x0);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac8)))));
	rBX = rDI;
	rBX = (uint16_t)alu_sub(rBX, DGW(0xcac2), 0, 2, 0x0);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac6))));
	rAX = (uint16_t)alu_add(rAX, 0xd, 0, 2, 0x3f);
	push16(rAX);
	IC(14);
	CALLF(0x2081, 0x01a3, 0x231b);
	IC(1);
	goto L_2348;
L_231d:;
	rBX = rDI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcbae)))));
	rBX = rDI;
	rBX = (uint16_t)alu_sub(rBX, DGW(0xcac2), 0, 2, 0x0);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac8)))));
	rBX = rDI;
	rBX = (uint16_t)alu_sub(rBX, DGW(0xcac2), 0, 2, 0x0);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac6))));
	rAX = (uint16_t)alu_add(rAX, 0xd, 0, 2, 0x3f);
	push16(rAX);
	IC(14);
	CALLF(0x2081, 0x0135, 0x2348);
L_2348:;
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rBX = rDI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rBX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcbae))));
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x11f8)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x11f6)))));
	rBX = rDI;
	rBX = (uint16_t)alu_sub(rBX, DGW(0xcac2), 0, 2, 0x0);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac8)))));
	rBX = rDI;
	rBX = (uint16_t)alu_sub(rBX, DGW(0xcac2), 0, 2, 0x0);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac6))));
	rAX = (uint16_t)alu_add(rAX, 0x1b, 0, 2, 0x3f);
	push16(rAX);
	IC(18);
	CALLF(0x4699, 0x0684, 0x2381);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rBX = rDI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rBX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcbae))));
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x11fc)))));
	rBX = rDI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x1e);
	rBX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcbae))));
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x21);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1212)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1210)))));
	push16(sDS);
	push16(0x11c);
	push16(sDS);
	push16(0xe05e);
	IC(17);
	CALLF(0x0110, 0x5754, 0x23b3);
	rSP = (uint16_t)alu_add(rSP, 0xe, 0, 2, 0x0);
	push16(sDS);
	push16(0xe05e);
	rBX = rDI;
	rBX = (uint16_t)alu_sub(rBX, DGW(0xcac2), 0, 2, 0x0);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac8)))));
	rBX = rDI;
	rBX = (uint16_t)alu_sub(rBX, DGW(0xcac2), 0, 2, 0x0);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac6))));
	rAX = (uint16_t)alu_add(rAX, 0x73, 0, 2, 0x3f);
	push16(rAX);
	IC(14);
	CALLF(0x4699, 0x0684, 0x23dd);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(2);
L_23e1:;
	{ (void)alu_sub(rDI, DGW(0xcac4), 0, 2, 0x3f); }
	IC(2);
	if (cond(15))
		goto L_23ea;
	IC(1);
	LOOP(0x2299);
	goto L_2299;
L_23ea:;
	IC(1);
	goto L_23ec;
L_23ec:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 0ecc:23f0: a lists routine (calls gfx_state_028f, list_0002; calls through a pointer) */
int rw_list_23f0(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x23ff);
	push16(DGW(0xef28));
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x2408);
	rCX = pop16();
	push16(BPW(0x6));
	IC(4);
	CALL_OWN(0x0002, 0x2410);
	rCX = pop16();
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(3);
	goto L_2451;
L_2415:;
	push16(DGW(0xef28));
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac8))));
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x0);
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac6))));
	rAX = (uint16_t)alu_add(rAX, 0xa7, 0, 2, 0x0);
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac8))));
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x1);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac6))));
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	IC(22);
	BOX_PTR(0x244d);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_2451:;
	{ (void)alu_sub(rSI, DGW(0xcabe), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x2415);
		goto L_2415;
	}
	IC(1);
	goto L_2459;
L_2459:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 0ecc:24ba: a lists routine (calls crt_2d25, text_0b87, gfx_state_028f, text_0684, gfx_util_0180, bigint_02c4 and more) */
int rw_list_24ba(void)
{
	enter(0x2e);
	push16(rSI);
	STACK_CHECK(4, 0x24ca);
	rAX = 0xecc;
	rBX = 0x2494;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x24d5);
	(void)alu_sub(DGW(DG_CFG_STATUS_BAR), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_24e6;
	rAX = BPW(-0x2e);
	wrs16(LIN(sSS, 0x0014), rAX);
	IC(3);
	goto L_2727;
L_24e6:;
	(void)alu_sub(DGW(0x00f0), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_2536;
	SET_DGW(0xcc7e, 0x5);
	push16(DGW(0x22fa));
	push16(DGW(0x22f8));
	IC(4);
	CALLF(0x4699, 0x0b87, 0x2500);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xcc7e), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x0);
	SET_DGW(0xcc80, rAX);
	rAX = DGW(0xcc80);
	rAX = (uint16_t)alu_add(rAX, 0x48, 0, 2, 0x3f);
	SET_DGW(0xcc82, rAX);
	push16(DGW(0x235e));
	push16(DGW(0x235c));
	IC(10);
	CALLF(0x4699, 0x0b87, 0x2523);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xcc82), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x3f);
	SET_DGW(0xcc84, rAX);
	SET_DGW(0x00f0, 0x0);
	IC(5);
L_2536:;
	push16(DGW(0xef22));
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x253f);
	rCX = pop16();
	push16(DGW(0x22fa));
	push16(DGW(0x22f8));
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xcc7e));
	IC(8);
	CALLF(0x4699, 0x0684, 0x2558);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(DGW(0x235e));
	push16(DGW(0x235c));
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xcc82));
	IC(8);
	CALLF(0x4699, 0x0684, 0x2573);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0x17, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(DG_CFG_MAXPLAYERS);
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xcc80), 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x1);
	push16(rAX);
	rAX = DGW(0xcc80);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	IC(15);
	CALLF(0x3ebb, 0x0180, 0x2599);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0x17, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(DG_CFG_MAXPLAYERS);
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xcc84), 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x1);
	push16(rAX);
	rAX = DGW(0xcc84);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	IC(15);
	CALLF(0x3ebb, 0x0180, 0x25bf);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0);
	push16(0);
	push16(sDS);
	push16(0xcc7a);
	IC(6);
	CALLF(0x0c07, 0x02c4, 0x25cf);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(rDX);
	push16(rAX);
	push16(sDS);
	push16(0xcc76);
	IC(6);
	CALLF(0x0c07, 0x0153, 0x25dd);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(3);
	goto L_26e6;
L_25e5:;
	push16(sDS);
	push16(0xcc76);
	push16(sSS);
	SET_BPW(-0x22, 0x6);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x3f);
	push16(sDS);
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(13);
	CALLF(0x1199, 0x0038, 0x2604);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(4);
	CALLF(0x0c07, 0x26d0, 0x2610);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x00e3, 0x2620);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rAX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(4);
	if (cond(4))
		goto L_2665;
	push16(sSS);
	SET_BPW(-0x22, 0xe);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x3f);
	push16(sDS);
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(11);
	CALLF(0x1199, 0x0038, 0x2643);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	push16(sDS);
	push16(0xcc76);
	IC(6);
	CALLF(0x0c07, 0x0153, 0x2653);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x2662);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_2665:;
	push16(sDS);
	push16(0xcc7a);
	push16(sSS);
	SET_BPW(-0x22, 0x16);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x3f);
	push16(sDS);
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(13);
	CALLF(0x1199, 0x00de, 0x2684);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(4);
	CALLF(0x0c07, 0x26d0, 0x2690);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x00e3, 0x26a0);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rAX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(4);
	if (cond(4))
		goto L_26e5;
	push16(sSS);
	SET_BPW(-0x22, 0x1e);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x3f);
	push16(sDS);
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	IC(11);
	CALLF(0x1199, 0x00de, 0x26c3);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	push16(sDS);
	push16(0xcc7a);
	IC(6);
	CALLF(0x0c07, 0x0153, 0x26d3);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x26e2);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_26e5:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_26e6:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_26ef;
	IC(1);
	LOOP(0x25e5);
	goto L_25e5;
L_26ef:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_271a;
L_26f3:;
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x3f);
	push16(sDS);
	push16(rAX);
	IC(8);
	CALL_OWN(0x277a, 0x2703);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x3f);
	push16(sDS);
	push16(rAX);
	IC(9);
	CALL_OWN(0x2938, 0x2716);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_271a:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x26f3);
		goto L_26f3;
	}
	rAX = BPW(-0x2e);
	wrs16(LIN(sSS, 0x0014), rAX);
	IC(2);
L_2727:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* 0ecc:2c4e: a lists routine (calls crt_2d25, bigint_0000) */
int rw_list_2c4e(void)
{
	enter(0x1e);
	STACK_CHECK(3, 0x2c5d);
	rAX = 0xecc;
	rBX = 0x2c40;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x2c68);
	rDX = DGW(0x2272);
	rAX = DGW(0x2270);
	SET_DGW(0x00e6, rDX);
	SET_DGW(0x00e4, rAX);
	rDX = DGW(0x2276);
	rAX = DGW(0x2274);
	SET_DGW(0x00ea, rDX);
	SET_DGW(0x00e8, rAX);
	SET_BPW(-0x12, 0x6);
	push16(sDS);
	push16(0xcc76);
	IC(12);
	CALLF(0x0c07, 0x0000, 0x2c92);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(sDS);
	push16(0xcc7a);
	IC(4);
	CALLF(0x0c07, 0x0000, 0x2c9e);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rAX = BPW(-0x1e);
	wrs16(LIN(sSS, 0x0014), rAX);
	leave();
	IC(5);
	return retf();
}

/* ---- 13b5 (config): reads and writes scorch.cfg (MAXROUNDS, SOUND, GRAPHICS_MODE ...) ---- */

/* 13b5:0005: a config routine (calls cfg_000b, cfg_00d4, crt_5902, crt_3f49, crt_58c1, crt_04e9 and more; floating point) */
int rw_config_0005(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x10c);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0016);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x157a, 0x000b, 0x0021);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(sDS);
	push16(0x320);
	IC(4);
	CALLF(0x157a, 0x00d4, 0x002d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0x6, rDX);
	SET_BPW(-0x8, rAX);
	a_[1] = BPW(-0x6);
	a_[0] = BPW(-0x8);
	IC(6);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x0041), 0x0041, lib_strlen(FP(a_[1], a_[0])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(6))
		goto L_0064;
	rDX = BPW(-0x6);
	rAX = BPW(-0x8);
	SET_BPW(-0xa, rDX);
	SET_BPW(-0xc, rAX);
	push16(BPW(-0xa));
	push16(BPW(-0xc));
	IC(7);
	CALLF(0x0110, 0x3f49, 0x005f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_0067;
L_0064:;
	rAX = 0x2;
	IC(1);
L_0067:;
	SET_DGW(DG_CFG_MAXPLAYERS, rAX);
	rDI = DGW(DG_CFG_MAXPLAYERS);
	{ (void)alu_sub(rDI, 0x2, 0, 2, 0x3f); }
	IC(4);
	if (cond(13))
		goto L_0078;
	rAX = 0x2;
	IC(2);
	goto L_0084;
L_0078:;
	{ (void)alu_sub(rDI, 0xa, 0, 2, 0x3f); }
	IC(2);
	if (cond(14))
		goto L_0082;
	rAX = 0xa;
	IC(2);
	goto L_0084;
L_0082:;
	rAX = rDI;
	IC(1);
L_0084:;
	rDI = rAX;
	push16(sDS);
	push16(0x32b);
	IC(4);
	CALLF(0x157a, 0x00d4, 0x008f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0xe, rDX);
	SET_BPW(-0x10, rAX);
	a_[1] = BPW(-0xe);
	a_[0] = BPW(-0x10);
	IC(6);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x00a3), 0x00a3, lib_strlen(FP(a_[1], a_[0])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(6))
		goto L_00c6;
	rDX = BPW(-0xe);
	rAX = BPW(-0x10);
	SET_BPW(-0x12, rDX);
	SET_BPW(-0x14, rAX);
	push16(BPW(-0x12));
	push16(BPW(-0x14));
	IC(7);
	CALLF(0x0110, 0x3f49, 0x00c1);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_00c9;
L_00c6:;
	rAX = 0xa;
	IC(1);
L_00c9:;
	SET_DGW(DG_CFG_MAXROUNDS, rAX);
	rAX = DGW(DG_CFG_MAXROUNDS);
	SET_BPW(-0x16, rAX);
	(void)alu_sub(BPW(-0x16), 0x1, 0, 2, 0x3f);
	IC(5);
	if (cond(13))
		goto L_00dd;
	rAX = 0x1;
	IC(2);
	goto L_00ec;
L_00dd:;
	(void)alu_sub(BPW(-0x16), 0x3e8, 0, 2, 0x3f);
	IC(2);
	if (cond(14))
		goto L_00e9;
	rAX = 0x3e8;
	IC(2);
	goto L_00ec;
L_00e9:;
	rAX = BPW(-0x16);
	IC(1);
L_00ec:;
	SET_BPW(-0x16, rAX);
	push16(sDS);
	push16(0x335);
	IC(4);
	CALLF(0x157a, 0x00d4, 0x00f8);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0x18, rDX);
	SET_BPW(-0x1a, rAX);
	a_[3] = DGW(0x20ce);
	a_[2] = DGW(0x20cc);
	a_[1] = BPW(-0x18);
	a_[0] = BPW(-0x1a);
	IC(8);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x0114), 0x0114, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0120;
	rAX = 0x1;
	IC(2);
	goto L_0141;
L_0120:;
	a_[3] = DGW(0x20ca);
	a_[2] = DGW(0x20c8);
	a_[1] = BPW(-0x18);
	a_[0] = BPW(-0x1a);
	IC(5);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x0133), 0x0133, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_013e;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_0141;
L_013e:;
	rAX = 0x1;
	IC(1);
L_0141:;
	SET_DGW(DG_CFG_SOUND, rAX);
	push16(sDS);
	push16(0x33b);
	IC(4);
	CALLF(0x157a, 0x00d4, 0x014d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	a_[3] = DGW(0x2116);
	a_[2] = DGW(0x2114);
	a_[1] = BPW(-0x2);
	a_[0] = BPW(-0x4);
	IC(8);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x0169), 0x0169, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0178;
	SET_DGW(DG_CFG_FLY_SOUND, 0x2);
	IC(2);
	goto L_01a0;
L_0178:;
	a_[3] = DGW(0x2112);
	a_[2] = DGW(0x2110);
	a_[1] = BPW(-0x2);
	a_[0] = BPW(-0x4);
	IC(5);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x018b), 0x018b, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_019a;
	SET_DGW(DG_CFG_FLY_SOUND, 0x1);
	IC(2);
	goto L_01a0;
L_019a:;
	SET_DGW(DG_CFG_FLY_SOUND, 0x0);
	IC(1);
L_01a0:;
	(void)alu_sub(BPW(0xa), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_01e6;
	push16(sDS);
	push16(0x345);
	IC(3);
	CALLF(0x157a, 0x00d4, 0x01af);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(5);
	goto L_01e0;
L_01bc:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x44, 2, 0x21);
	IC(2);
	if (unlikely(hal_on) && hal_run(HAL_modes_names_cfg))
		goto L_01c9;
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6b68)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6b66)))));
	IC(2);
L_01c9:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_modes_names_cfg);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(3);
	CALLF(0x0110, 0x58c1, 0x01d4);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_01df;
	SET_DGW(DG_CFG_GRAPHICS_MODE, rSI);
	IC(1);
L_01df:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_01e0:;
	{ (void)alu_sub(rSI, DGW(DG_MODE_COUNT), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x01bc);
		goto L_01bc;
	}
L_01e6:;
	push16(sDS);
	push16(0x353);
	IC(3);
	CALLF(0x157a, 0x00d4, 0x01ef);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0x1c, rDX);
	SET_BPW(-0x1e, rAX);
	a_[3] = DGW(0x20ce);
	a_[2] = DGW(0x20cc);
	a_[1] = BPW(-0x1c);
	a_[0] = BPW(-0x1e);
	IC(8);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x020b), 0x020b, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0217;
	rAX = 0x1;
	IC(2);
	goto L_0235;
L_0217:;
	a_[3] = DGW(0x20ca);
	a_[2] = DGW(0x20c8);
	a_[1] = BPW(-0x1c);
	a_[0] = BPW(-0x1e);
	IC(5);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x022a), 0x022a, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_0233;
	IC(1);
	goto L_0233;
L_0233:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_0235:;
	SET_DGW(DG_CFG_BIOS_KEYBOARD, rAX);
	push16(sDS);
	push16(0x361);
	IC(4);
	CALLF(0x157a, 0x00d4, 0x0241);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0x20, rDX);
	SET_BPW(-0x22, rAX);
	a_[3] = DGW(0x20ce);
	a_[2] = DGW(0x20cc);
	a_[1] = BPW(-0x20);
	a_[0] = BPW(-0x22);
	IC(8);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x025d), 0x025d, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0269;
	rAX = 0x1;
	IC(2);
	goto L_0287;
L_0269:;
	a_[3] = DGW(0x20ca);
	a_[2] = DGW(0x20c8);
	a_[1] = BPW(-0x20);
	a_[0] = BPW(-0x22);
	IC(5);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x027c), 0x027c, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_0285;
	IC(1);
	goto L_0285;
L_0285:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_0287:;
	SET_DGW(DG_CFG_LOWMEM, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	SET_DGW(0x6e42, rAX);
	SET_DGW(DG_CFG_POINTER, rAX);
	push16(sDS);
	push16(0x368);
	IC(7);
	CALLF(0x157a, 0x00d4, 0x029b);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd8(A), 0x0, 0, 1, 0x3f); }
	IC(6);
	if (cond(5))
		goto L_02b3;
	SET_DGW(DG_CFG_POINTER, 0x1);
	IC(1);
L_02b3:;
	a_[3] = sDS;
	a_[2] = 0x370;
	a_[1] = BPW(-0x2);
	a_[0] = BPW(-0x4);
	IC(5);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x02c2), 0x02c2, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_02d1;
	SET_DGW(DG_CFG_POINTER, 0x1);
	IC(2);
	goto L_02ed;
L_02d1:;
	a_[3] = sDS;
	a_[2] = 0x376;
	a_[1] = BPW(-0x2);
	a_[0] = BPW(-0x4);
	IC(5);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x02e0), 0x02e0, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_02ed;
	SET_DGW(0x6e42, 0x1);
	IC(1);
L_02ed:;
	(void)alu_sub(DGW(DG_CFG_POINTER), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_030e;
	(void)alu_sub(DGW(0x6e3e), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_030e;
	SET_DGW(DG_CFG_POINTER, 0x0);
	(void)alu_sub(DGW(0x6e40), 0x0, 0, 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_030e;
	SET_DGW(0x6e42, 0x1);
	IC(1);
L_030e:;
	(void)alu_sub(DGW(0x6e42), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_032f;
	(void)alu_sub(DGW(0x6e40), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_032f;
	SET_DGW(0x6e42, 0x0);
	(void)alu_sub(DGW(0x6e3e), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_032f;
	SET_DGW(DG_CFG_POINTER, 0x1);
	IC(1);
L_032f:;
	push16(sDS);
	push16(0x37f);
	IC(3);
	CALLF(0x157a, 0x00d4, 0x0338);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0x24, rDX);
	SET_BPW(-0x26, rAX);
	a_[1] = BPW(-0x24);
	a_[0] = BPW(-0x26);
	IC(6);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x034c), 0x034c, lib_strlen(FP(a_[1], a_[0])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(6))
		goto L_0363;
	push16(BPW(-0x24));
	push16(BPW(-0x26));
	IC(3);
	CALLF(0x0110, 0x04e9, 0x035e);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x20);
	IC(2);
	goto L_0368;
L_0363:;
	x87_fld_m32(DSA(0x038a));
	IC(1);
L_0368:;
	x87_fst_m64(DSA(0x6e2e), 1);
	x87_fld_m64(DSA(0x6e2e));
	x87_fst_m64(SSA(rBP - 0x2e), 1);
	x87_fld_m64(SSA(rBP - 0x2e));
	x87_op_m32(X87_COMP, DSA(0x038a));
	x87_fstsw_m(SSA(rBP - 0x30));
	rAX = BPW(-0x30);
	exec_sahf();
	IC(10);
	if (cond(3))
		goto L_0392;
	x87_fld_m32(DSA(0x038a));
	IC(2);
	goto L_03b2;
L_0392:;
	x87_fld_m64(SSA(rBP - 0x2e));
	x87_op_m32(X87_COMP, DSA(0x038e));
	x87_fstsw_m(SSA(rBP - 0x30));
	rAX = BPW(-0x30);
	exec_sahf();
	IC(7);
	if (cond(6))
		goto L_03ae;
	x87_fld_m32(DSA(0x038e));
	IC(2);
	goto L_03b2;
L_03ae:;
	x87_fld_m64(SSA(rBP - 0x2e));
	IC(1);
L_03b2:;
	x87_fst_m64(SSA(rBP - 0x2e), 1);
	x87_fld_m64(DSA(0x6e2e));
	x87_op_m64(X87_MUL, DSA(0x6e5a));
	x87_fst_m64(DSA(0x6e36), 1);
	SET_DGW(DG_CFG_MOUSE_RATE, 0x20);
	push16(sDS);
	push16(0x392);
	IC(9);
	CALLF(0x157a, 0x00d4, 0x03d6);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0x32, rDX);
	SET_BPW(-0x34, rAX);
	a_[1] = BPW(-0x32);
	a_[0] = BPW(-0x34);
	IC(6);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x03ea), 0x03ea, lib_strlen(FP(a_[1], a_[0])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(6))
		goto L_040d;
	rDX = BPW(-0x32);
	rAX = BPW(-0x34);
	SET_BPW(-0x36, rDX);
	SET_BPW(-0x38, rAX);
	push16(BPW(-0x36));
	push16(BPW(-0x38));
	IC(7);
	CALLF(0x0110, 0x3f49, 0x0408);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_0410;
L_040d:;
	rAX = 0x64;
	IC(1);
L_0410:;
	SET_DGW(DG_CFG_FIRE_DELAY, rAX);
	rAX = DGW(DG_CFG_FIRE_DELAY);
	SET_BPW(-0x3a, rAX);
	(void)alu_sub(BPW(-0x3a), 0x0, 0, 2, 0x30);
	IC(5);
	if (cond(13))
		goto L_0423;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_0432;
L_0423:;
	(void)alu_sub(BPW(-0x3a), 0x1f4, 0, 2, 0x3f);
	IC(2);
	if (cond(14))
		goto L_042f;
	rAX = 0x1f4;
	IC(2);
	goto L_0432;
L_042f:;
	rAX = BPW(-0x3a);
	IC(1);
L_0432:;
	SET_BPW(-0x3a, rAX);
	push16(sDS);
	push16(0x39d);
	IC(4);
	CALLF(0x157a, 0x00d4, 0x043e);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0x3c, rDX);
	SET_BPW(-0x3e, rAX);
	a_[1] = BPW(-0x3c);
	a_[0] = BPW(-0x3e);
	IC(6);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x0452), 0x0452, lib_strlen(FP(a_[1], a_[0])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(6))
		goto L_0475;
	rDX = BPW(-0x3c);
	rAX = BPW(-0x3e);
	SET_BPW(-0x40, rDX);
	SET_BPW(-0x42, rAX);
	push16(BPW(-0x40));
	push16(BPW(-0x42));
	IC(7);
	CALLF(0x0110, 0x3f49, 0x0470);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_0478;
L_0475:;
	rAX = 0xa;
	IC(1);
L_0478:;
	SET_DGW(DG_CFG_FALLING_DELAY, rAX);
	rAX = DGW(DG_CFG_FALLING_DELAY);
	SET_BPW(-0x44, rAX);
	(void)alu_sub(BPW(-0x44), 0x0, 0, 2, 0x30);
	IC(5);
	if (cond(13))
		goto L_048b;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_049a;
L_048b:;
	(void)alu_sub(BPW(-0x44), 0x3e8, 0, 2, 0x3f);
	IC(2);
	if (cond(14))
		goto L_0497;
	rAX = 0x3e8;
	IC(2);
	goto L_049a;
L_0497:;
	rAX = BPW(-0x44);
	IC(1);
L_049a:;
	SET_BPW(-0x44, rAX);
	push16(sDS);
	push16(0x3ab);
	IC(4);
	CALLF(0x157a, 0x00d4, 0x04a6);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0x46, rDX);
	SET_BPW(-0x48, rAX);
	a_[1] = BPW(-0x46);
	a_[0] = BPW(-0x48);
	IC(6);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x04ba), 0x04ba, lib_strlen(FP(a_[1], a_[0])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(6))
		goto L_04d1;
	push16(BPW(-0x46));
	push16(BPW(-0x48));
	IC(3);
	CALLF(0x0110, 0x04e9, 0x04cc);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x20);
	IC(2);
	goto L_04d6;
L_04d1:;
	x87_fld_m64(DSA(0x03ba));
	IC(1);
L_04d6:;
	x87_fst_m64(DSA(0x5190), 1);
	x87_fld_m64(DSA(0x5190));
	x87_fst_m64(SSA(rBP - 0x50), 1);
	x87_fld_m64(SSA(rBP - 0x50));
	x87_reg(1, 0xee);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x30));
	rAX = BPW(-0x30);
	exec_sahf();
	IC(11);
	if (cond(6))
		goto L_04ff;
	x87_reg(1, 0xee);
	IC(2);
	goto L_051f;
L_04ff:;
	x87_fld_m64(SSA(rBP - 0x50));
	x87_op_m64(X87_COMP, DSA(0x03c2));
	x87_fstsw_m(SSA(rBP - 0x30));
	rAX = BPW(-0x30);
	exec_sahf();
	IC(7);
	if (cond(6))
		goto L_051b;
	x87_fld_m64(DSA(0x03c2));
	IC(2);
	goto L_051f;
L_051b:;
	x87_fld_m64(SSA(rBP - 0x50));
	IC(1);
L_051f:;
	x87_fst_m64(SSA(rBP - 0x50), 1);
	push16(sDS);
	push16(0x3ca);
	IC(5);
	CALLF(0x157a, 0x00d4, 0x052e);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0x52, rDX);
	SET_BPW(-0x54, rAX);
	a_[1] = BPW(-0x52);
	a_[0] = BPW(-0x54);
	IC(6);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x0542), 0x0542, lib_strlen(FP(a_[1], a_[0])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(6))
		goto L_0559;
	push16(BPW(-0x52));
	push16(BPW(-0x54));
	IC(3);
	CALLF(0x0110, 0x3f49, 0x0554);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_055d;
L_0559:;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(2);
L_055d:;
	SET_DGW(DG_CFG_INITIAL_CASH + 2, rDX);
	SET_DGW(DG_CFG_INITIAL_CASH, rAX);
	rDX = DGW(DG_CFG_INITIAL_CASH + 2);
	rAX = DGW(DG_CFG_INITIAL_CASH);
	SET_BPW(-0x56, rDX);
	SET_BPW(-0x58, rAX);
	(void)alu_sub(BPW(-0x56), 0x0, 0, 2, 0x38);
	IC(8);
	if (cond(15))
		goto L_0585;
	IC(1);
	if (cond(12))
		goto L_057f;
	(void)alu_sub(BPW(-0x58), 0x0, 0, 2, 0x1);
	IC(2);
	if (cond(3))
		goto L_0585;
L_057f:;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	goto L_05a2;
L_0585:;
	(void)alu_sub(BPW(-0x56), 0xf, 0, 2, 0x3f);
	IC(2);
	if (cond(12))
		goto L_059c;
	IC(1);
	if (cond(15))
		goto L_0594;
	(void)alu_sub(BPW(-0x58), 0x4240, 0, 2, 0x3f);
	IC(2);
	if (cond(6))
		goto L_059c;
L_0594:;
	rDX = 0xf;
	rAX = 0x4240;
	IC(3);
	goto L_05a2;
L_059c:;
	rDX = BPW(-0x56);
	rAX = BPW(-0x58);
	IC(2);
L_05a2:;
	SET_BPW(-0x56, rDX);
	SET_BPW(-0x58, rAX);
	push16(sDS);
	push16(0x3d7);
	IC(5);
	CALLF(0x157a, 0x00d4, 0x05b1);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0x5a, rDX);
	SET_BPW(-0x5c, rAX);
	a_[3] = DGW(0x20ce);
	a_[2] = DGW(0x20cc);
	a_[1] = BPW(-0x5a);
	a_[0] = BPW(-0x5c);
	IC(8);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x05cd), 0x05cd, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_05d9;
	rAX = 0x1;
	IC(2);
	goto L_05fa;
L_05d9:;
	a_[3] = DGW(0x20ca);
	a_[2] = DGW(0x20c8);
	a_[1] = BPW(-0x5a);
	a_[0] = BPW(-0x5c);
	IC(5);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x05ec), 0x05ec, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_05f7;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_05fa;
L_05f7:;
	rAX = 0x1;
	IC(1);
L_05fa:;
	SET_DGW(DG_CFG_COMPUTERS_BUY, rAX);
	push16(sDS);
	push16(0x3e5);
	IC(4);
	CALLF(0x157a, 0x00d4, 0x0606);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0x5e, rDX);
	SET_BPW(-0x60, rAX);
	a_[3] = DGW(0x20ce);
	a_[2] = DGW(0x20cc);
	a_[1] = BPW(-0x5e);
	a_[0] = BPW(-0x60);
	IC(8);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x0622), 0x0622, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_062e;
	rAX = 0x1;
	IC(2);
	goto L_064c;
L_062e:;
	a_[3] = DGW(0x20ca);
	a_[2] = DGW(0x20c8);
	a_[1] = BPW(-0x5e);
	a_[0] = BPW(-0x60);
	IC(5);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x0641), 0x0641, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_064a;
	IC(1);
	goto L_064a;
L_064a:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_064c:;
	SET_DGW(DG_CFG_FREE_MARKET, rAX);
	push16(sDS);
	push16(0x3f1);
	IC(4);
	CALLF(0x157a, 0x00d4, 0x0658);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	a_[3] = DGW(0x20d2);
	a_[2] = DGW(0x20d0);
	a_[1] = BPW(-0x2);
	a_[0] = BPW(-0x4);
	IC(8);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x0674), 0x0674, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0683;
	SET_DGW(DG_CFG_SCORING, 0x0);
	IC(2);
	goto L_06ab;
L_0683:;
	a_[3] = DGW(0x20d6);
	a_[2] = DGW(0x20d4);
	a_[1] = BPW(-0x2);
	a_[0] = BPW(-0x4);
	IC(5);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x0696), 0x0696, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_06a5;
	SET_DGW(DG_CFG_SCORING, 0x2);
	IC(2);
	goto L_06ab;
L_06a5:;
	SET_DGW(DG_CFG_SCORING, 0x1);
	IC(1);
L_06ab:;
	push16(sDS);
	push16(0x3f9);
	IC(3);
	CALLF(0x157a, 0x00d4, 0x06b4);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	a_[1] = BPW(-0x2);
	a_[0] = BPW(-0x4);
	IC(6);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x06c8), 0x06c8, lib_strlen(FP(a_[1], a_[0])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(7))
		goto L_06d2;
	IC(1);
	goto L_075b;
L_06d2:;
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(3);
	CALLF(0x0110, 0x04e9, 0x06dd);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x20);
	x87_fst_m64(SSA(rBP - 0x104), 1);
	x87_fld_m64(SSA(rBP - 0x104));
	x87_fst_m64(SSA(rBP - 0x10c), 1);
	x87_fld_m64(SSA(rBP - 0x10c));
	x87_reg(1, 0xee);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x30));
	rAX = BPW(-0x30);
	exec_sahf();
	IC(12);
	if (cond(6))
		goto L_070b;
	x87_reg(1, 0xee);
	IC(2);
	goto L_072d;
L_070b:;
	x87_fld_m64(SSA(rBP - 0x10c));
	x87_op_m32(X87_COMP, DSA(0x0408));
	x87_fstsw_m(SSA(rBP - 0x30));
	rAX = BPW(-0x30);
	exec_sahf();
	IC(7);
	if (cond(6))
		goto L_0728;
	x87_fld_m32(DSA(0x0408));
	IC(2);
	goto L_072d;
L_0728:;
	x87_fld_m64(SSA(rBP - 0x10c));
	IC(1);
L_072d:;
	x87_fst_m64(SSA(rBP - 0x10c), 1);
	x87_fld_m64(SSA(rBP - 0x104));
	IC(3);
	CALLF(0x0110, 0x14df, 0x073c);
	SET_DGW(DG_CFG_AIR_VISCOSITY, rAX);
	rAX = DGW(DG_CFG_AIR_VISCOSITY);
	SET_BPW(-0x30, rAX);
	x87_fild_m16(SSA(rBP - 0x30));
	x87_op_m32(X87_DIV, DSA(0x040c));
	x87_reg(1, 0xe8);
	x87_reg(6, 0xe1);
	x87_fst_m64(DSA(0x5178), 1);
	IC(9);
L_075b:;
	push16(sDS);
	push16(0x410);
	IC(3);
	CALLF(0x157a, 0x00d4, 0x0764);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0x62, rDX);
	SET_BPW(-0x64, rAX);
	a_[1] = BPW(-0x62);
	a_[0] = BPW(-0x64);
	IC(6);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x0778), 0x0778, lib_strlen(FP(a_[1], a_[0])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(6))
		goto L_078f;
	push16(BPW(-0x62));
	push16(BPW(-0x64));
	IC(3);
	CALLF(0x0110, 0x04e9, 0x078a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x20);
	IC(2);
	goto L_0794;
L_078f:;
	x87_fld_m64(DSA(0x0418));
	IC(1);
L_0794:;
	x87_fst_m64(DSA(0x512a), 1);
	x87_fld_m64(DSA(0x512a));
	x87_fst_m64(SSA(rBP - 0x6c), 1);
	x87_fld_m64(SSA(rBP - 0x6c));
	x87_op_m64(X87_COMP, DSA(0x03ba));
	x87_fstsw_m(SSA(rBP - 0x30));
	rAX = BPW(-0x30);
	exec_sahf();
	IC(10);
	if (cond(3))
		goto L_07be;
	x87_fld_m64(DSA(0x03ba));
	IC(2);
	goto L_07de;
L_07be:;
	x87_fld_m64(SSA(rBP - 0x6c));
	x87_op_m32(X87_COMP, DSA(0x0420));
	x87_fstsw_m(SSA(rBP - 0x30));
	rAX = BPW(-0x30);
	exec_sahf();
	IC(7);
	if (cond(6))
		goto L_07da;
	x87_fld_m32(DSA(0x0420));
	IC(2);
	goto L_07de;
L_07da:;
	x87_fld_m64(SSA(rBP - 0x6c));
	IC(1);
L_07de:;
	x87_fst_m64(SSA(rBP - 0x6c), 1);
	push16(sDS);
	push16(0x424);
	IC(5);
	CALLF(0x157a, 0x00d4, 0x07ed);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0x6e, rDX);
	SET_BPW(-0x70, rAX);
	a_[1] = BPW(-0x6e);
	a_[0] = BPW(-0x70);
	IC(6);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x0801), 0x0801, lib_strlen(FP(a_[1], a_[0])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(6))
		goto L_0824;
	rDX = BPW(-0x6e);
	rAX = BPW(-0x70);
	SET_BPW(-0x72, rDX);
	SET_BPW(-0x74, rAX);
	push16(BPW(-0x72));
	push16(BPW(-0x74));
	IC(7);
	CALLF(0x0110, 0x3f49, 0x081f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_0826;
L_0824:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_0826:;
	rDX = 0x64;
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x0);
	SET_DGW(DG_CFG_SUSPEND_DIRT, rDX);
	rAX = DGW(DG_CFG_SUSPEND_DIRT);
	SET_BPW(-0x76, rAX);
	(void)alu_sub(BPW(-0x76), 0x0, 0, 2, 0x30);
	IC(7);
	if (cond(13))
		goto L_083f;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_084d;
L_083f:;
	(void)alu_sub(BPW(-0x76), 0x64, 0, 2, 0x3f);
	IC(2);
	if (cond(14))
		goto L_084a;
	rAX = 0x64;
	IC(2);
	goto L_084d;
L_084a:;
	rAX = BPW(-0x76);
	IC(1);
L_084d:;
	SET_BPW(-0x76, rAX);
	push16(sDS);
	push16(0x431);
	IC(4);
	CALLF(0x157a, 0x00d4, 0x0859);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0x78, rDX);
	SET_BPW(-0x7a, rAX);
	a_[3] = DGW(0x20ce);
	a_[2] = DGW(0x20cc);
	a_[1] = BPW(-0x78);
	a_[0] = BPW(-0x7a);
	IC(8);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x0875), 0x0875, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0881;
	rAX = 0x1;
	IC(2);
	goto L_08a2;
L_0881:;
	a_[3] = DGW(0x20ca);
	a_[2] = DGW(0x20c8);
	a_[1] = BPW(-0x78);
	a_[0] = BPW(-0x7a);
	IC(5);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x0894), 0x0894, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_089f;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_08a2;
L_089f:;
	rAX = 0x1;
	IC(1);
L_08a2:;
	SET_DGW(DG_CFG_FALLING_TANKS, rAX);
	push16(sDS);
	push16(0x43f);
	IC(4);
	CALLF(0x157a, 0x00d4, 0x08ae);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0x7c, rDX);
	SET_BPW(-0x7e, rAX);
	a_[1] = BPW(-0x7c);
	a_[0] = BPW(-0x7e);
	IC(6);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x08c2), 0x08c2, lib_strlen(FP(a_[1], a_[0])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(6))
		goto L_08e7;
	rDX = BPW(-0x7c);
	rAX = BPW(-0x7e);
	SET_BPW(-0x80, rDX);
	SET_BPW(-0x82, rAX);
	push16(BPW(-0x80));
	push16(BPW(-0x82));
	IC(7);
	CALLF(0x0110, 0x3f49, 0x08e2);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_08ea;
L_08e7:;
	rAX = 0x4b;
	IC(1);
L_08ea:;
	SET_DGW(DG_CFG_EDGES_EXTEND, rAX);
	rAX = DGW(DG_CFG_EDGES_EXTEND);
	SET_BPW(-0x84, rAX);
	(void)alu_sub(BPW(-0x84), 0x0, 0, 2, 0x30);
	IC(5);
	if (cond(13))
		goto L_08ff;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_0910;
L_08ff:;
	(void)alu_sub(BPW(-0x84), 0x2710, 0, 2, 0x3f);
	IC(2);
	if (cond(14))
		goto L_090c;
	rAX = 0x2710;
	IC(2);
	goto L_0910;
L_090c:;
	rAX = BPW(-0x84);
	IC(1);
L_0910:;
	SET_BPW(-0x84, rAX);
	push16(sDS);
	push16(0x44c);
	IC(4);
	CALLF(0x157a, 0x00d4, 0x091d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	a_[3] = DGW(0x2286);
	a_[2] = DGW(0x2284);
	a_[1] = BPW(-0x2);
	a_[0] = BPW(-0x4);
	IC(8);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x0939), 0x0939, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0949;
	SET_DGW(DG_CFG_ELASTIC, 0x0);
	IC(2);
	goto L_0a38;
L_0949:;
	a_[3] = DGW(0x20e2);
	a_[2] = DGW(0x20e0);
	a_[1] = BPW(-0x2);
	a_[0] = BPW(-0x4);
	IC(5);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x095c), 0x095c, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_096c;
	SET_DGW(DG_CFG_ELASTIC, 0x1);
	IC(2);
	goto L_0a38;
L_096c:;
	a_[3] = DGW(0x20e6);
	a_[2] = DGW(0x20e4);
	a_[1] = BPW(-0x2);
	a_[0] = BPW(-0x4);
	IC(5);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x097f), 0x097f, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_098f;
	SET_DGW(DG_CFG_ELASTIC, 0x2);
	IC(2);
	goto L_0a38;
L_098f:;
	a_[3] = DGW(0x20ea);
	a_[2] = DGW(0x20e8);
	a_[1] = BPW(-0x2);
	a_[0] = BPW(-0x4);
	IC(5);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x09a2), 0x09a2, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_09b2;
	SET_DGW(DG_CFG_ELASTIC, 0x3);
	IC(2);
	goto L_0a38;
L_09b2:;
	a_[3] = DGW(0x20ee);
	a_[2] = DGW(0x20ec);
	a_[1] = BPW(-0x2);
	a_[0] = BPW(-0x4);
	IC(5);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x09c5), 0x09c5, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_09d4;
	SET_DGW(DG_CFG_ELASTIC, 0x4);
	IC(2);
	goto L_0a38;
L_09d4:;
	a_[3] = DGW(0x20f2);
	a_[2] = DGW(0x20f0);
	a_[1] = BPW(-0x2);
	a_[0] = BPW(-0x4);
	IC(5);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x09e7), 0x09e7, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_09f6;
	SET_DGW(DG_CFG_ELASTIC, 0x5);
	IC(2);
	goto L_0a38;
L_09f6:;
	a_[3] = DGW(0x20da);
	a_[2] = DGW(0x20d8);
	a_[1] = BPW(-0x2);
	a_[0] = BPW(-0x4);
	IC(5);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x0a09), 0x0a09, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0a18;
	SET_DGW(DG_CFG_ELASTIC, 0x7);
	IC(2);
	goto L_0a38;
L_0a18:;
	a_[3] = DGW(0x20de);
	a_[2] = DGW(0x20dc);
	a_[1] = BPW(-0x2);
	a_[0] = BPW(-0x4);
	IC(5);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x0a2b), 0x0a2b, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_0a38;
	SET_DGW(DG_CFG_ELASTIC, 0x6);
	IC(1);
L_0a38:;
	(void)alu_sub(DGW(0x6e2c), 0x100, 0, 2, 0x3f);
	IC(2);
	if (cond(13))
		goto L_0a48;
	SET_DGW(DG_CFG_SKY, 0x0);
	IC(2);
	goto L_0a90;
L_0a48:;
	rAX = DGW(0x624e);
	SET_DGW(DG_CFG_SKY, rAX);
	push16(sDS);
	push16(0x454);
	IC(5);
	CALLF(0x157a, 0x00d4, 0x0a57);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(5);
	goto L_0a8a;
L_0a64:;
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x3f);
	a_[3] = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x621e))));
	a_[2] = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x621c))));
	a_[1] = BPW(-0x2);
	a_[0] = BPW(-0x4);
	IC(7);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x0a7c), 0x0a7c, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0a89;
	SET_DGW(DG_CFG_SKY, rSI);
	IC(2);
	goto L_0a90;
L_0a89:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0a8a:;
	{ (void)alu_sub(rSI, DGW(0x624e), 0, 2, 0x3f); }
	IC(2);
	if (cond(14)) {
		LOOP(0x0a64);
		goto L_0a64;
	}
L_0a90:;
	push16(sDS);
	push16(0x458);
	IC(3);
	CALLF(0x157a, 0x00d4, 0x0a99);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0x86, rDX);
	SET_BPW(-0x88, rAX);
	a_[1] = BPW(-0x86);
	a_[0] = BPW(-0x88);
	IC(6);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x0ab1), 0x0ab1, lib_strlen(FP(a_[1], a_[0])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(6))
		goto L_0ada;
	rDX = BPW(-0x86);
	rAX = BPW(-0x88);
	SET_BPW(-0x8a, rDX);
	SET_BPW(-0x8c, rAX);
	push16(BPW(-0x8a));
	push16(BPW(-0x8c));
	IC(7);
	CALLF(0x0110, 0x3f49, 0x0ad5);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_0add;
L_0ada:;
	rAX = 0xc8;
	IC(1);
L_0add:;
	SET_DGW(DG_CFG_MAX_WIND, rAX);
	rAX = DGW(DG_CFG_MAX_WIND);
	SET_BPW(-0x8e, rAX);
	(void)alu_sub(BPW(-0x8e), 0x0, 0, 2, 0x30);
	IC(5);
	if (cond(13))
		goto L_0af2;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_0b03;
L_0af2:;
	(void)alu_sub(BPW(-0x8e), 0x1f4, 0, 2, 0x3f);
	IC(2);
	if (cond(14))
		goto L_0aff;
	rAX = 0x1f4;
	IC(2);
	goto L_0b03;
L_0aff:;
	rAX = BPW(-0x8e);
	IC(1);
L_0b03:;
	SET_BPW(-0x8e, rAX);
	push16(sDS);
	push16(0x461);
	IC(4);
	CALLF(0x157a, 0x00d4, 0x0b10);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0x90, rDX);
	SET_BPW(-0x92, rAX);
	a_[3] = DGW(0x20ce);
	a_[2] = DGW(0x20cc);
	a_[1] = BPW(-0x90);
	a_[0] = BPW(-0x92);
	IC(8);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x0b30), 0x0b30, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0b3c;
	rAX = 0x1;
	IC(2);
	goto L_0b5c;
L_0b3c:;
	a_[3] = DGW(0x20ca);
	a_[2] = DGW(0x20c8);
	a_[1] = BPW(-0x90);
	a_[0] = BPW(-0x92);
	IC(5);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x0b51), 0x0b51, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_0b5a;
	IC(1);
	goto L_0b5a;
L_0b5a:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_0b5c:;
	SET_DGW(DG_CFG_CHANGING_WIND, rAX);
	push16(sDS);
	push16(0x46f);
	IC(4);
	CALLF(0x157a, 0x00d4, 0x0b68);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0x94, rDX);
	SET_BPW(-0x96, rAX);
	a_[3] = DGW(0x20ce);
	a_[2] = DGW(0x20cc);
	a_[1] = BPW(-0x94);
	a_[0] = BPW(-0x96);
	IC(8);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x0b88), 0x0b88, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0b94;
	rAX = 0x1;
	IC(2);
	goto L_0bb7;
L_0b94:;
	a_[3] = DGW(0x20ca);
	a_[2] = DGW(0x20c8);
	a_[1] = BPW(-0x94);
	a_[0] = BPW(-0x96);
	IC(5);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x0ba9), 0x0ba9, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0bb4;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_0bb7;
L_0bb4:;
	rAX = 0x1;
	IC(1);
L_0bb7:;
	SET_DGW(DG_CFG_HOSTILE_ENVIRONMENT, rAX);
	push16(sDS);
	push16(0x483);
	IC(4);
	CALLF(0x157a, 0x00d4, 0x0bc3);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0x98, rDX);
	SET_BPW(-0x9a, rAX);
	a_[1] = BPW(-0x98);
	a_[0] = BPW(-0x9a);
	IC(6);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x0bdb), 0x0bdb, lib_strlen(FP(a_[1], a_[0])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(6))
		goto L_0c04;
	rDX = BPW(-0x98);
	rAX = BPW(-0x9a);
	SET_BPW(-0x9c, rDX);
	SET_BPW(-0x9e, rAX);
	push16(BPW(-0x9c));
	push16(BPW(-0x9e));
	IC(7);
	CALLF(0x0110, 0x3f49, 0x0bff);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_0c07;
L_0c04:;
	rAX = 0x14;
	IC(1);
L_0c07:;
	SET_DGW(DG_CFG_LAND1, rAX);
	rAX = DGW(DG_CFG_LAND1);
	SET_BPW(-0xa0, rAX);
	(void)alu_sub(BPW(-0xa0), 0x0, 0, 2, 0x30);
	IC(5);
	if (cond(13))
		goto L_0c1c;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_0c2c;
L_0c1c:;
	(void)alu_sub(BPW(-0xa0), 0x64, 0, 2, 0x3f);
	IC(2);
	if (cond(14))
		goto L_0c28;
	rAX = 0x64;
	IC(2);
	goto L_0c2c;
L_0c28:;
	rAX = BPW(-0xa0);
	IC(1);
L_0c2c:;
	SET_BPW(-0xa0, rAX);
	push16(sDS);
	push16(0x489);
	IC(4);
	CALLF(0x157a, 0x00d4, 0x0c39);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0xa2, rDX);
	SET_BPW(-0xa4, rAX);
	a_[1] = BPW(-0xa2);
	a_[0] = BPW(-0xa4);
	IC(6);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x0c51), 0x0c51, lib_strlen(FP(a_[1], a_[0])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(6))
		goto L_0c7a;
	rDX = BPW(-0xa2);
	rAX = BPW(-0xa4);
	SET_BPW(-0xa6, rDX);
	SET_BPW(-0xa8, rAX);
	push16(BPW(-0xa6));
	push16(BPW(-0xa8));
	IC(7);
	CALLF(0x0110, 0x3f49, 0x0c75);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_0c7d;
L_0c7a:;
	rAX = 0x14;
	IC(1);
L_0c7d:;
	SET_DGW(DG_CFG_LAND2, rAX);
	rAX = DGW(DG_CFG_LAND2);
	SET_BPW(-0xaa, rAX);
	(void)alu_sub(BPW(-0xaa), 0x0, 0, 2, 0x30);
	IC(5);
	if (cond(13))
		goto L_0c92;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_0ca2;
L_0c92:;
	(void)alu_sub(BPW(-0xaa), 0x64, 0, 2, 0x3f);
	IC(2);
	if (cond(14))
		goto L_0c9e;
	rAX = 0x64;
	IC(2);
	goto L_0ca2;
L_0c9e:;
	rAX = BPW(-0xaa);
	IC(1);
L_0ca2:;
	SET_BPW(-0xaa, rAX);
	push16(sDS);
	push16(0x48f);
	IC(4);
	CALLF(0x157a, 0x00d4, 0x0caf);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0xac, rDX);
	SET_BPW(-0xae, rAX);
	a_[3] = DGW(0x20ce);
	a_[2] = DGW(0x20cc);
	a_[1] = BPW(-0xac);
	a_[0] = BPW(-0xae);
	IC(8);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x0ccf), 0x0ccf, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0cdb;
	rAX = 0x1;
	IC(2);
	goto L_0cfb;
L_0cdb:;
	a_[3] = DGW(0x20ca);
	a_[2] = DGW(0x20c8);
	a_[1] = BPW(-0xac);
	a_[0] = BPW(-0xae);
	IC(5);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x0cf0), 0x0cf0, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_0cf9;
	IC(1);
	goto L_0cf9;
L_0cf9:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_0cfb:;
	SET_DGW(DG_CFG_FLATLAND, rAX);
	push16(sDS);
	push16(0x498);
	IC(4);
	CALLF(0x157a, 0x00d4, 0x0d07);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0xb0, rDX);
	SET_BPW(-0xb2, rAX);
	a_[3] = DGW(0x20ce);
	a_[2] = DGW(0x20cc);
	a_[1] = BPW(-0xb0);
	a_[0] = BPW(-0xb2);
	IC(8);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x0d27), 0x0d27, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0d33;
	rAX = 0x1;
	IC(2);
	goto L_0d53;
L_0d33:;
	a_[3] = DGW(0x20ca);
	a_[2] = DGW(0x20c8);
	a_[1] = BPW(-0xb0);
	a_[0] = BPW(-0xb2);
	IC(5);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x0d48), 0x0d48, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_0d51;
	IC(1);
	goto L_0d51;
L_0d51:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_0d53:;
	SET_DGW(DG_CFG_RANDOM_LAND, rAX);
	push16(sDS);
	push16(0x4a4);
	IC(4);
	CALLF(0x157a, 0x00d4, 0x0d5f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0xb4, rDX);
	SET_BPW(-0xb6, rAX);
	a_[1] = BPW(-0xb4);
	a_[0] = BPW(-0xb6);
	IC(6);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x0d77), 0x0d77, lib_strlen(FP(a_[1], a_[0])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(6))
		goto L_0d90;
	push16(BPW(-0xb4));
	push16(BPW(-0xb6));
	IC(3);
	CALLF(0x0110, 0x04e9, 0x0d8b);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x20);
	IC(2);
	goto L_0d95;
L_0d90:;
	x87_fld_m32(DSA(0x0408));
	IC(1);
L_0d95:;
	x87_fst_m64(DSA(0x5132), 1);
	x87_fld_m64(DSA(0x5132));
	x87_fst_m64(SSA(rBP - 0xbe), 1);
	x87_fld_m64(SSA(rBP - 0xbe));
	x87_reg(1, 0xee);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x30));
	rAX = BPW(-0x30);
	exec_sahf();
	IC(11);
	if (cond(6))
		goto L_0dc0;
	x87_reg(1, 0xee);
	IC(2);
	goto L_0de2;
L_0dc0:;
	x87_fld_m64(SSA(rBP - 0xbe));
	x87_op_m32(X87_COMP, DSA(0x04b0));
	x87_fstsw_m(SSA(rBP - 0x30));
	rAX = BPW(-0x30);
	exec_sahf();
	IC(7);
	if (cond(6))
		goto L_0ddd;
	x87_fld_m32(DSA(0x04b0));
	IC(2);
	goto L_0de2;
L_0ddd:;
	x87_fld_m64(SSA(rBP - 0xbe));
	IC(1);
L_0de2:;
	x87_fst_m64(SSA(rBP - 0xbe), 1);
	push16(sDS);
	push16(0x4b4);
	IC(5);
	CALLF(0x157a, 0x00d4, 0x0df2);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0xc0, rDX);
	SET_BPW(-0xc2, rAX);
	a_[3] = DGW(0x20ce);
	a_[2] = DGW(0x20cc);
	a_[1] = BPW(-0xc0);
	a_[0] = BPW(-0xc2);
	IC(8);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x0e12), 0x0e12, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0e1e;
	rAX = 0x1;
	IC(2);
	goto L_0e3e;
L_0e1e:;
	a_[3] = DGW(0x20ca);
	a_[2] = DGW(0x20c8);
	a_[1] = BPW(-0xc0);
	a_[0] = BPW(-0xc2);
	IC(5);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x0e33), 0x0e33, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_0e3c;
	IC(1);
	goto L_0e3c;
L_0e3c:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_0e3e:;
	SET_DGW(DG_CFG_FAST_COMPUTERS, rAX);
	push16(sDS);
	push16(0x4c3);
	IC(4);
	CALLF(0x157a, 0x00d4, 0x0e4a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	a_[3] = sDS;
	a_[2] = 0x4d1;
	a_[1] = BPW(-0x2);
	a_[0] = BPW(-0x4);
	IC(8);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x0e62), 0x0e62, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0e71;
	SET_DGW(DG_CFG_TALKING_TANKS, 0x1);
	IC(2);
	goto L_0e95;
L_0e71:;
	a_[3] = sDS;
	a_[2] = 0x4db;
	a_[1] = BPW(-0x2);
	a_[0] = BPW(-0x4);
	IC(5);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x0e80), 0x0e80, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0e8f;
	SET_DGW(DG_CFG_TALKING_TANKS, 0x2);
	IC(2);
	goto L_0e95;
L_0e8f:;
	SET_DGW(DG_CFG_TALKING_TANKS, 0x0);
	IC(1);
L_0e95:;
	push16(sDS);
	push16(0x4df);
	IC(3);
	CALLF(0x157a, 0x00d4, 0x0e9e);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0xc4, rDX);
	SET_BPW(-0xc6, rAX);
	a_[1] = BPW(-0xc4);
	a_[0] = BPW(-0xc6);
	IC(6);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x0eb6), 0x0eb6, lib_strlen(FP(a_[1], a_[0])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(6))
		goto L_0edf;
	rDX = BPW(-0xc4);
	rAX = BPW(-0xc6);
	SET_BPW(-0xc8, rDX);
	SET_BPW(-0xca, rAX);
	push16(BPW(-0xc8));
	push16(BPW(-0xca));
	IC(7);
	CALLF(0x0110, 0x3f49, 0x0eda);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_0ee2;
L_0edf:;
	rAX = 0x64;
	IC(1);
L_0ee2:;
	SET_DGW(DG_CFG_TALK_PROBABILITY, rAX);
	rAX = DGW(DG_CFG_TALK_PROBABILITY);
	SET_BPW(-0xcc, rAX);
	(void)alu_sub(BPW(-0xcc), 0x0, 0, 2, 0x30);
	IC(5);
	if (cond(13))
		goto L_0ef7;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_0f07;
L_0ef7:;
	(void)alu_sub(BPW(-0xcc), 0x64, 0, 2, 0x3f);
	IC(2);
	if (cond(14))
		goto L_0f03;
	rAX = 0x64;
	IC(2);
	goto L_0f07;
L_0f03:;
	rAX = BPW(-0xcc);
	IC(1);
L_0f07:;
	SET_BPW(-0xcc, rAX);
	push16(sDS);
	push16(0x4f0);
	IC(4);
	CALLF(0x157a, 0x00d4, 0x0f14);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0xce, rDX);
	SET_BPW(-0xd0, rAX);
	a_[1] = BPW(-0xce);
	a_[0] = BPW(-0xd0);
	IC(6);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x0f2c), 0x0f2c, lib_strlen(FP(a_[1], a_[0])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(6))
		goto L_0f55;
	rDX = BPW(-0xce);
	rAX = BPW(-0xd0);
	SET_BPW(-0xd2, rDX);
	SET_BPW(-0xd4, rAX);
	push16(BPW(-0xd2));
	push16(BPW(-0xd4));
	IC(7);
	CALLF(0x0110, 0x3f49, 0x0f50);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_0f58;
L_0f55:;
	rAX = 0x12;
	IC(1);
L_0f58:;
	SET_DGW(DG_CFG_TALK_DELAY, rAX);
	rAX = DGW(DG_CFG_TALK_DELAY);
	SET_BPW(-0xd6, rAX);
	(void)alu_sub(BPW(-0xd6), 0x0, 0, 2, 0x30);
	IC(5);
	if (cond(13))
		goto L_0f6d;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_0f7d;
L_0f6d:;
	(void)alu_sub(BPW(-0xd6), 0x64, 0, 2, 0x3f);
	IC(2);
	if (cond(14))
		goto L_0f79;
	rAX = 0x64;
	IC(2);
	goto L_0f7d;
L_0f79:;
	rAX = BPW(-0xd6);
	IC(1);
L_0f7d:;
	SET_BPW(-0xd6, rAX);
	push16(sDS);
	push16(0x4fb);
	IC(4);
	CALLF(0x157a, 0x00d4, 0x0f8a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	a_[3] = rDX;
	a_[2] = rAX;
	a_[1] = sDS;
	a_[0] = 0xecd8;
	IC(6);
	LIB_CALL(4, L_STRCPY, CALLF(0x0110, 0x584d, 0x0f98), 0x0f98, lib_strcpy(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	{ uint32_t A = DSA(0xecd8); (void)alu_sub(rd8(A), 0x0, 0, 1, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_0fb2;
	a_[3] = sDS;
	a_[2] = 0x50b;
	a_[1] = sDS;
	a_[0] = 0xecd8;
	IC(5);
	LIB_CALL(4, L_STRCPY, CALLF(0x0110, 0x584d, 0x0faf), 0x0faf, lib_strcpy(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	(void)alu_add((uint16_t)(rSP - 0x8), 0x8, 0, 2, 0x3f);
	IC(1);
L_0fb2:;
	push16(sDS);
	push16(0x515);
	IC(3);
	CALLF(0x157a, 0x00d4, 0x0fbb);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	a_[3] = rDX;
	a_[2] = rAX;
	a_[1] = sDS;
	a_[0] = 0xed18;
	IC(6);
	LIB_CALL(4, L_STRCPY, CALLF(0x0110, 0x584d, 0x0fc9), 0x0fc9, lib_strcpy(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	{ uint32_t A = DSA(0xed18); (void)alu_sub(rd8(A), 0x0, 0, 1, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_0fe3;
	a_[3] = sDS;
	a_[2] = 0x522;
	a_[1] = sDS;
	a_[0] = 0xed18;
	IC(5);
	LIB_CALL(4, L_STRCPY, CALLF(0x0110, 0x584d, 0x0fe0), 0x0fe0, lib_strcpy(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	(void)alu_add((uint16_t)(rSP - 0x8), 0x8, 0, 2, 0x3f);
	IC(1);
L_0fe3:;
	SET_DGW(DG_CFG_DIE_COMMENTS, 0x0);
	push16(sDS);
	push16(0x52c);
	IC(4);
	CALLF(0x157a, 0x00d4, 0x0ff2);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(5);
	goto L_1025;
L_0fff:;
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x3f);
	a_[3] = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x62f6))));
	a_[2] = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x62f4))));
	a_[1] = BPW(-0x2);
	a_[0] = BPW(-0x4);
	IC(7);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x1017), 0x1017, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_1024;
	SET_DGW(DG_CFG_DIE_COMMENTS, rSI);
	IC(2);
	goto L_102a;
L_1024:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_1025:;
	{ (void)alu_sub(rSI, 0x3, 0, 2, 0x3f); }
	IC(2);
	if (cond(14)) {
		LOOP(0x0fff);
		goto L_0fff;
	}
L_102a:;
	push16(sDS);
	push16(0x536);
	IC(3);
	CALLF(0x157a, 0x00d4, 0x1033);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0xd8, rDX);
	SET_BPW(-0xda, rAX);
	a_[3] = DGW(0x20ce);
	a_[2] = DGW(0x20cc);
	a_[1] = BPW(-0xd8);
	a_[0] = BPW(-0xda);
	IC(8);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x1053), 0x1053, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_105f;
	rAX = 0x1;
	IC(2);
	goto L_107f;
L_105f:;
	a_[3] = DGW(0x20ca);
	a_[2] = DGW(0x20c8);
	a_[1] = BPW(-0xd8);
	a_[0] = BPW(-0xda);
	IC(5);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x1074), 0x1074, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_107d;
	IC(1);
	goto L_107d;
L_107d:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_107f:;
	SET_DGW(DG_CFG_STATUS_BAR, rAX);
	SET_DGW(DG_CFG_PLAY_ORDER, 0x0);
	push16(sDS);
	push16(0x541);
	IC(5);
	CALLF(0x157a, 0x00d4, 0x1091);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(5);
	goto L_10c4;
L_109e:;
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x3f);
	a_[3] = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x62e6))));
	a_[2] = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x62e4))));
	a_[1] = BPW(-0x2);
	a_[0] = BPW(-0x4);
	IC(7);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x10b6), 0x10b6, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_10c3;
	SET_DGW(DG_CFG_PLAY_ORDER, rSI);
	IC(2);
	goto L_10c9;
L_10c3:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_10c4:;
	{ (void)alu_sub(rSI, 0x4, 0, 2, 0x3f); }
	IC(2);
	if (cond(14)) {
		LOOP(0x109e);
		goto L_109e;
	}
L_10c9:;
	SET_DGW(DG_CFG_TEAM_MODE, 0x0);
	push16(sDS);
	push16(0x54c);
	IC(4);
	CALLF(0x157a, 0x00d4, 0x10d8);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(5);
	goto L_110b;
L_10e5:;
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x3f);
	a_[3] = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6302))));
	a_[2] = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6300))));
	a_[1] = BPW(-0x2);
	a_[0] = BPW(-0x4);
	IC(7);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x10fd), 0x10fd, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_110a;
	SET_DGW(DG_CFG_TEAM_MODE, rSI);
	IC(2);
	goto L_1110;
L_110a:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_110b:;
	{ (void)alu_sub(rSI, 0x4, 0, 2, 0x3f); }
	IC(2);
	if (cond(14)) {
		LOOP(0x10e5);
		goto L_10e5;
	}
L_1110:;
	rAX = DGW(0x518c);
	SET_BPW(-0xdc, rAX);
	push16(sDS);
	push16(0x556);
	IC(5);
	CALLF(0x157a, 0x00d4, 0x1120);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0xde, rDX);
	SET_BPW(-0xe0, rAX);
	a_[1] = BPW(-0xde);
	a_[0] = BPW(-0xe0);
	IC(6);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x1138), 0x1138, lib_strlen(FP(a_[1], a_[0])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(6))
		goto L_1161;
	rDX = BPW(-0xde);
	rAX = BPW(-0xe0);
	SET_BPW(-0xe2, rDX);
	SET_BPW(-0xe4, rAX);
	push16(BPW(-0xe2));
	push16(BPW(-0xe4));
	IC(7);
	CALLF(0x0110, 0x3f49, 0x115c);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_1165;
L_1161:;
	rAX = BPW(-0xdc);
	IC(1);
L_1165:;
	SET_DGW(DG_CFG_ARMS, rAX);
	rAX = DGW(0x518c);
	SET_BPW(-0xe6, rAX);
	rAX = DGW(DG_CFG_ARMS);
	SET_BPW(-0xe8, rAX);
	(void)alu_sub(BPW(-0xe8), 0x0, 0, 2, 0x30);
	IC(7);
	if (cond(13))
		goto L_1181;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_1195;
L_1181:;
	rAX = BPW(-0xe8);
	{ (void)alu_sub(rAX, BPW(-0xe6), 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_1191;
	rAX = BPW(-0xe6);
	IC(2);
	goto L_1195;
L_1191:;
	rAX = BPW(-0xe8);
	IC(1);
L_1195:;
	SET_BPW(-0xe8, rAX);
	push16(sDS);
	push16(0x55b);
	IC(4);
	CALLF(0x157a, 0x00d4, 0x11a2);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	a_[3] = DGW(0x20f6);
	a_[2] = DGW(0x20f4);
	a_[1] = BPW(-0x2);
	a_[0] = BPW(-0x4);
	IC(8);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x11be), 0x11be, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_11cd;
	SET_DGW(DG_CFG_BOMB_ICON, 0x0);
	IC(2);
	goto L_11f5;
L_11cd:;
	a_[3] = DGW(0x20fe);
	a_[2] = DGW(0x20fc);
	a_[1] = BPW(-0x2);
	a_[0] = BPW(-0x4);
	IC(5);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x11e0), 0x11e0, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_11ef;
	SET_DGW(DG_CFG_BOMB_ICON, 0x2);
	IC(2);
	goto L_11f5;
L_11ef:;
	SET_DGW(DG_CFG_BOMB_ICON, 0x1);
	IC(1);
L_11f5:;
	push16(sDS);
	push16(0x565);
	IC(3);
	CALLF(0x157a, 0x00d4, 0x11fe);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0xea, rDX);
	SET_BPW(-0xec, rAX);
	a_[3] = DGW(0x20ce);
	a_[2] = DGW(0x20cc);
	a_[1] = BPW(-0xea);
	a_[0] = BPW(-0xec);
	IC(8);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x121e), 0x121e, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_122a;
	rAX = 0x1;
	IC(2);
	goto L_124d;
L_122a:;
	a_[3] = DGW(0x20ca);
	a_[2] = DGW(0x20c8);
	a_[1] = BPW(-0xea);
	a_[0] = BPW(-0xec);
	IC(5);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x123f), 0x123f, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_124a;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_124d;
L_124a:;
	rAX = 0x1;
	IC(1);
L_124d:;
	SET_DGW(DG_CFG_TUNNELLING, rAX);
	push16(sDS);
	push16(0x570);
	IC(4);
	CALLF(0x157a, 0x00d4, 0x1259);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	a_[3] = DGW(0x2106);
	a_[2] = DGW(0x2104);
	a_[1] = BPW(-0x2);
	a_[0] = BPW(-0x4);
	IC(8);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x1275), 0x1275, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_1284;
	SET_DGW(DG_CFG_EXPLOSION_SCALE, 0x1);
	IC(2);
	goto L_12ac;
L_1284:;
	a_[3] = DGW(0x210a);
	a_[2] = DGW(0x2108);
	a_[1] = BPW(-0x2);
	a_[0] = BPW(-0x4);
	IC(5);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x1297), 0x1297, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_12a6;
	SET_DGW(DG_CFG_EXPLOSION_SCALE, 0x2);
	IC(2);
	goto L_12ac;
L_12a6:;
	SET_DGW(DG_CFG_EXPLOSION_SCALE, 0x0);
	IC(1);
L_12ac:;
	push16(sDS);
	push16(0x580);
	IC(3);
	CALLF(0x157a, 0x00d4, 0x12b5);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0xee, rDX);
	SET_BPW(-0xf0, rAX);
	a_[3] = DGW(0x20ce);
	a_[2] = DGW(0x20cc);
	a_[1] = BPW(-0xee);
	a_[0] = BPW(-0xf0);
	IC(8);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x12d5), 0x12d5, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_12e1;
	rAX = 0x1;
	IC(2);
	goto L_1301;
L_12e1:;
	a_[3] = DGW(0x20ca);
	a_[2] = DGW(0x20c8);
	a_[1] = BPW(-0xee);
	a_[0] = BPW(-0xf0);
	IC(5);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x12f6), 0x12f6, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_12ff;
	IC(1);
	goto L_12ff;
L_12ff:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_1301:;
	SET_DGW(DG_CFG_TRACE, rAX);
	push16(sDS);
	push16(0x586);
	IC(4);
	CALLF(0x157a, 0x00d4, 0x130d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0xf2, rDX);
	SET_BPW(-0xf4, rAX);
	a_[3] = DGW(0x20ce);
	a_[2] = DGW(0x20cc);
	a_[1] = BPW(-0xf2);
	a_[0] = BPW(-0xf4);
	IC(8);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x132d), 0x132d, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_1339;
	rAX = 0x1;
	IC(2);
	goto L_1359;
L_1339:;
	a_[3] = DGW(0x20ca);
	a_[2] = DGW(0x20c8);
	a_[1] = BPW(-0xf2);
	a_[0] = BPW(-0xf4);
	IC(5);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x134e), 0x134e, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_1357;
	IC(1);
	goto L_1357;
L_1357:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_1359:;
	SET_DGW(DG_CFG_EXTRA_DIRT, rAX);
	push16(sDS);
	push16(0x591);
	IC(4);
	CALLF(0x157a, 0x00d4, 0x1365);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0xf6, rDX);
	SET_BPW(-0xf8, rAX);
	a_[3] = DGW(0x20ce);
	a_[2] = DGW(0x20cc);
	a_[1] = BPW(-0xf6);
	a_[0] = BPW(-0xf8);
	IC(8);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x1385), 0x1385, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_1391;
	rAX = 0x1;
	IC(2);
	goto L_13b1;
L_1391:;
	a_[3] = DGW(0x20ca);
	a_[2] = DGW(0x20c8);
	a_[1] = BPW(-0xf6);
	a_[0] = BPW(-0xf8);
	IC(5);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x13a6), 0x13a6, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_13af;
	IC(1);
	goto L_13af;
L_13af:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_13b1:;
	SET_DGW(DG_CFG_USELESS_ITEMS, rAX);
	push16(sDS);
	push16(0x59f);
	IC(4);
	CALLF(0x157a, 0x00d4, 0x13bd);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0xfa, rDX);
	SET_BPW(-0xfc, rAX);
	a_[3] = DGW(0x20ce);
	a_[2] = DGW(0x20cc);
	a_[1] = BPW(-0xfa);
	a_[0] = BPW(-0xfc);
	IC(8);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x13dd), 0x13dd, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_13e9;
	rAX = 0x1;
	IC(2);
	goto L_140c;
L_13e9:;
	a_[3] = DGW(0x20ca);
	a_[2] = DGW(0x20c8);
	a_[1] = BPW(-0xfa);
	a_[0] = BPW(-0xfc);
	IC(5);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x13fe), 0x13fe, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_1409;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_140c;
L_1409:;
	rAX = 0x1;
	IC(1);
L_140c:;
	SET_DGW(DG_CFG_DAMAGE_TANKS_ON_IMPACT, rAX);
	IC(2);
	CALLF(0x157a, 0x009f, 0x1414);
	IC(1);
	goto L_1416;
L_1416:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* ---- 15d8 (player_dlg): the player setup dialog ("(of 4)", "%s %d %s") ---- */

/* 15d8:000a: a player_dlg routine (calls shield_0004) */
int rw_player_dlg_000a(void)
{
	enter(0x6);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x001b);
	SET_BPW(-0x6, 0x0);
	les_bx(0xa);
	rDI = ESW(0xe);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x000e)); (void)alu_sub(rd16(A), rDI, 0, 2, 0x30); }
	IC(6);
	if (cond(13))
		goto L_0037;
	SET_BPW(-0x4, 0x1);
	IC(2);
	goto L_003c;
L_0037:;
	SET_BPW(-0x4, 0xffff);
	IC(1);
L_003c:;
	SET_BPW(-0x2, 0xffff);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(3);
	goto L_012d;
L_0046:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00a0)); (void)alu_sub(rd16(A), rSI, 0, 2, 0x8); }
	IC(3);
	if (cond(5))
		goto L_0053;
	IC(1);
	goto L_012c;
L_0053:;
	les_bx(0xa);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00a0)); (void)alu_sub(rd16(A), rSI, 0, 2, 0x8); }
	IC(3);
	if (cond(5))
		goto L_0060;
	IC(1);
	goto L_012c;
L_0060:;
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x3f);
	push16(sDS);
	push16(rAX);
	IC(6);
	CALLF(0x32a1, 0x0004, 0x0070);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_007a;
	IC(1);
	goto L_012c;
L_007a:;
	(void)alu_sub(BPW(-0x4), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_00d7;
	les_bx(0x6);
	rAX = ESW(0xe);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ (void)alu_sub(rAX, TANK_DS(rBX)->w_0e, 0, 2, 0x30); }
	IC(6);
	if (cond(13))
		goto L_00ac;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ (void)alu_sub(TANK_DS(rBX)->w_0e, rDI, 0, 2, 0x30); }
	IC(4);
	if (cond(13))
		goto L_00ac;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	rDI = (uint16_t)(TANK_DS(rBX)->w_0e);
	SET_BPW(-0x2, rSI);
	IC(4);
L_00ac:;
	les_bx(0x6);
	rAX = ESW(0xe);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ (void)alu_sub(rAX, TANK_DS(rBX)->w_0e, 0, 2, 0x30); }
	IC(6);
	if (cond(13))
		goto L_00d5;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	rAX = (uint16_t)(TANK_DS(rBX)->w_0e);
	les_bx(0xa);
	{ (void)alu_sub(rAX, ESW(0xe), 0, 2, 0x30); }
	IC(6);
	if (cond(13))
		goto L_00d5;
	{ uint32_t A = SSA(rBP - 0x6); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(1);
L_00d5:;
	IC(1);
	goto L_012c;
L_00d7:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ (void)alu_sub(TANK_DS(rBX)->w_0e, rDI, 0, 2, 0x38); }
	IC(4);
	if (cond(14))
		goto L_0103;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	rAX = (uint16_t)(TANK_DS(rBX)->w_0e);
	les_bx(0x6);
	{ (void)alu_sub(rAX, ESW(0xe), 0, 2, 0x30); }
	IC(6);
	if (cond(13))
		goto L_0103;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	rDI = (uint16_t)(TANK_DS(rBX)->w_0e);
	SET_BPW(-0x2, rSI);
	IC(4);
L_0103:;
	les_bx(0xa);
	rAX = ESW(0xe);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ (void)alu_sub(rAX, TANK_DS(rBX)->w_0e, 0, 2, 0x30); }
	IC(6);
	if (cond(13))
		goto L_012c;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	rAX = (uint16_t)(TANK_DS(rBX)->w_0e);
	les_bx(0x6);
	{ (void)alu_sub(rAX, ESW(0xe), 0, 2, 0x30); }
	IC(6);
	if (cond(13))
		goto L_012c;
	{ uint32_t A = SSA(rBP - 0x6); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(1);
L_012c:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_012d:;
	{ (void)alu_sub(rSI, 0xa, 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_0135;
	IC(1);
	LOOP(0x0046);
	goto L_0046;
L_0135:;
	rAX = BPW(0xe);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x10)), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0151;
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x3f);
	les_bx(0xe);
	SET_ESW(0x2, sDS);
	wr16(LIN(sES, rBX), rAX);
	IC(6);
L_0151:;
	rAX = BPW(-0x6);
	IC(2);
	goto L_0156;
L_0156:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 15d8:018a: a player_dlg routine (calls crt_2d25, player_0819, bigint_1008, bigint_27d8, bigint_00e3, crt_1816 and more) */
int rw_player_dlg_018a(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x48);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x019b);
	rAX = 0x15d8;
	rBX = 0x17c;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x01a6);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_030e;
L_01ab:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ (void)alu_sub(TANK_DS(rBX)->in_play, 0x0, 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_01bb;
	IC(1);
	goto L_02ff;
L_01bb:;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x007a)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(6);
	if (cond(4))
		goto L_01ce;
	IC(1);
	goto L_02ff;
L_01ce:;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = ESW(0x52);
	rBX = DGW(0xe342);
	rBX = (uint16_t)alu_inc(rBX, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(8); BAIL_RW(0x01e1); }
	rDI = rAX;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0096)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(13);
	if (cond(4))
		goto L_0202;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = ESW(0x66);
	rAX = (uint16_t)alu_imul(rAX, 0x3, 2, 0x0);
	IC(7);
	goto L_0212;
L_0202:;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = ESW(0x66);
	rAX = (uint16_t)alu_imul(rAX, 0x5, 2, 0x0);
	IC(6);
L_0212:;
	rDI = (uint16_t)alu_add(rDI, rAX, 0, 2, 0x3f);
	push16(sSS);
	SET_BPW(-0x1e, 0x6);
	push16(sSS);
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(10);
	CALLF(0x2b26, 0x0819, 0x022b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(sSS);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x3f);
	push16(sDS);
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(13);
	CALLF(0x2b26, 0x0819, 0x0248);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x1008, 0x0259);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(4);
	CALLF(0x0c07, 0x27d8, 0x0265);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	SET_BPW(-0x32, rDX);
	SET_BPW(-0x34, rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(9);
	CALLF(0x0c07, 0x00e3, 0x027b);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x028a);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x0299);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	a_[3] = 0;
	a_[2] = 0x7d0;
	a_[1] = BPW(-0x32);
	a_[0] = BPW(-0x34);
	IC(6);
	if (unlikely(!(a_[2] | a_[3])) || lib_due()) { push16(a_[3]); push16(a_[2]); push16(a_[1]); push16(a_[0]); CALLF(0x0110, 0x1816, 0x02ac); } else { GAME_STACK(4, 0x02ac); { uint32_t a_l = (uint32_t)a_[1] << 16 | a_[0], b_l = (uint32_t)a_[3] << 16 | a_[2], v_; game_ldiv_stack((uint16_t)(rSP - 12), 0, a_l, b_l); v_ = game_ldiv(a_l, b_l, 0); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); } }
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
	rDI = rAX;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ (void)alu_sub(TANK_DS(rBX)->w_96, 0x0, 0, 2, 0x8); }
	IC(6);
	if (cond(4))
		goto L_02d0;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	rAX = (uint16_t)(TANK_DS(rBX)->w_96);
	rBX = 0xa;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(5); BAIL_RW(0x02cb); }
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rDI = (uint16_t)alu_sub(rDI, rAX, 0, 2, 0x0);
	IC(8);
L_02d0:;
	push16(0);
	push16(0);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x3f);
	push16(sDS);
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(11);
	CALL_OWN(0x000a, 0x02e9);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rAX = (uint16_t)alu_imul(rAX, 0x3, 2, 0x0);
	rDI = (uint16_t)alu_sub(rDI, rAX, 0, 2, 0x0);
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffb8));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	wrs16(LIN(sSS, rBX), rDI);
	IC(9);
	goto L_030d;
L_02ff:;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffb8));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	wrs16(LIN(sSS, rBX), 0x8300);
	IC(5);
L_030d:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_030e:;
	{ (void)alu_sub(rSI, 0xa, 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_0316;
	IC(1);
	LOOP(0x01ab);
	goto L_01ab;
L_0316:;
	rDI = 0x8300;
	les_bx(0x6);
	rAX = ESW(0xa0);
	SET_BPW(-0x2c, rAX);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(6);
	goto L_0384;
L_0328:;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffb8));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sSS, rBX); (void)alu_sub(rds16(A), rDI, 0, 2, 0x38); }
	IC(6);
	if (cond(14))
		goto L_0347;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffb8));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rDI = (uint16_t)(rds16(LIN(sSS, rBX)));
	SET_BPW(-0x2c, rSI);
	IC(7);
	goto L_0383;
L_0347:;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffb8));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sSS, rBX); (void)alu_sub(rds16(A), rDI, 0, 2, 0x8); }
	IC(6);
	if (cond(5))
		goto L_0383;
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xe4f6)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xa0);
	rBX = BPW(-0x2c);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xe4f6)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ (void)alu_sub(rAX, ESW(0xa0), 0, 2, 0x38); }
	IC(9);
	if (cond(14))
		goto L_0383;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffb8));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rDI = (uint16_t)(rds16(LIN(sSS, rBX)));
	SET_BPW(-0x2c, rSI);
	IC(6);
L_0383:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0384:;
	{ (void)alu_sub(rSI, 0xa, 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0328);
		goto L_0328;
	}
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd0));
	push16(rAX);
	rAX = BPW(-0x2c);
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x3f);
	push16(sDS);
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(12);
	CALL_OWN(0x000a, 0x03a4);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_03c9;
	les_bx(-0x30);
	rAX = ESW(0xa0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x007a)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(7);
	if (cond(5))
		goto L_03c9;
	rDX = BPW(-0x2e);
	rAX = BPW(-0x30);
	IC(3);
	goto L_03d5;
L_03c9:;
	rAX = BPW(-0x2c);
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rDX = sDS;
	rAX = (uint16_t)alu_add(rAX, 0xd568, 0, 2, 0x3f);
	IC(4);
L_03d5:;
	rBX = BPW(-0x2a);
	wrs16(LIN(sSS, 0x0014), rBX);
	IC(3);
	goto L_03df;
L_03df:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 15d8:03e3: a player_dlg routine (calls aicom_0abc, ai_35c2_000a, player_dlg_018a) */
int rw_player_dlg_03e3(void)
{
	enter(0x6);
	push16(rSI);
	STACK_CHECK(4, 0x03f3);
	push16(BPW(0x8));
	push16(BPW(0x6));
	les_bx_ds(0x02e6);
	IC(4);
	{ uint32_t a_ = LIN(sES, (uint16_t)(rBX + 0x8)); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x0401); }
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	(void)alu_sub(DGW(0xec88), 0x1, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0430;
	les_bx(0x6);
	rDX = DGW(0x02e8);
	rAX = DGW(0x02e6);
	SET_ESW(0x90, rDX);
	SET_ESW(0x8e, rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(8);
	CALLF(0x12c5, 0x0abc, 0x042a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_04fe;
L_0430:;
	les_bx(0x6);
	rDX = ESW(0xb0);
	rAX = ESW(0xae);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(9);
	CALL_OWN(0x018a, 0x044d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx(0x6);
	SET_ESW(0xb0, rDX);
	SET_ESW(0xae, rAX);
	les_bx(0x6);
	rDX = ESW(0xb0);
	rAX = ESW(0xae);
	{ (void)alu_sub(rDX, BPW(-0x2), 0, 2, 0x8); }
	IC(9);
	if (cond(5))
		goto L_0474;
	{ (void)alu_sub(rAX, BPW(-0x4), 0, 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_04da;
L_0474:;
	rAX = DGW(DG_WIND);
	rAX = (uint16_t)alu_imul(rAX, 0x3, 2, 0x0);
	rBX = 0xa;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(4); BAIL_RW(0x047e); }
	SET_BPW(-0x6, rAX);
	rAX = BPW(-0x6);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(DG_CFG_AIR_VISCOSITY);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	rDX = pop16();
	rDX = (uint16_t)alu_add(rDX, rAX, 0, 2, 0x0);
	rSI = rDX;
	{ (void)alu_sub(rSI, 0x46, 0, 2, 0x38); }
	IC(20);
	if (cond(14))
		goto L_04a1;
	rSI = 0x46;
	IC(1);
L_04a1:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00ae)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	les_bx(0x6);
	{ (void)alu_sub(rAX, ESW(0xe), 0, 2, 0x38); }
	IC(6);
	if (cond(14))
		goto L_04c0;
	les_bx(0x6);
	rAX = 0x55;
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x3f);
	IC(4);
	goto L_04c8;
L_04c0:;
	les_bx(0x6);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, 0x5f, 0, 2, 0x3f);
	IC(3);
L_04c8:;
	SET_ESW(0x32, rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALLF(0x35c2, 0x000a, 0x04d7);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_04da:;
	les_bx(0x6);
	rDX = DGW(0x02f8);
	rAX = DGW(0x02f6);
	SET_ESW(0x90, rDX);
	SET_ESW(0x8e, rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(8);
	CALLF(0x12c5, 0x0abc, 0x04f9);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_04fe;
L_04fe:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* 15d8:0501: a player_dlg routine (no calls) */
int rw_player_dlg_0501(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x050f);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x008e)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xc);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(ESW(0xe)), 2, 0x3f);
	IC(5);
	if (cond(4))
		goto L_0536;
	push16(BPW(0x8));
	push16(BPW(0x6));
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x008e)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	IC(5);
	{ uint32_t a_ = LIN(sES, (uint16_t)(rBX + 0xc)); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x0533); }
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_0536:;
	rBP = pop16();
	IC(2);
	return retf();
}

/* ---- 16b0 (fx_trail): a shot's path, with floating point (21%) ---- */

/* 16b0:0081: a fx_trail routine (calls fx_09ca, random, crt_a281, ftol, gfx_467b_0005, speaker_0168 and more; floating point; calls through a pointer) */
int rw_fx_trail_0081(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x3c);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0092);
	SET_BPW(-0x26, 0xffff);
	SET_BPW(-0x28, 0x0);
	rAX = DGW(0xdd58);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0xdd5a)), 2, 0x3f);
	IC(5);
	if (cond(5))
		goto L_00fd;
	push16(0x33d2);
	push16(0x1519);
	push16(0x3);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(6);
	CALLF(0x3d80, 0x09ca, 0x00b8);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	(void)alu_sub(DGW(0x5154), 0x5, 0, 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_00fa;
	rAX = BPW(0x8);
	{ (void)alu_sub(rAX, DGW(0xef40), 0, 2, 0x30); }
	IC(3);
	if (cond(13))
		goto L_00d2;
	SET_BPW(-0x26, 0x1);
	IC(2);
	goto L_00fa;
L_00d2:;
	rAX = BPW(0x6);
	{ (void)alu_sub(rAX, DGW(0xef42), 0, 2, 0x30); }
	IC(3);
	if (cond(13))
		goto L_00e7;
	SET_BPW(-0x28, 0x1);
	SET_BPW(-0x26, 0x1);
	IC(3);
	goto L_00fa;
L_00e7:;
	rAX = BPW(0x6);
	{ (void)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x38); }
	IC(3);
	if (cond(14))
		goto L_00fa;
	SET_BPW(-0x28, 0x1);
	SET_BPW(-0x26, 0xffff);
	IC(2);
L_00fa:;
	IC(1);
	goto L_0207;
L_00fd:;
	SET_BPW(-0x2, 0x0);
	IC(2);
	goto L_01fe;
L_0105:;
	a_[0] = 0x64;
	IC(2);
	GAME_STACK(1, 0x010c); rAX = game_random(a_[0]);
	rCX = a_[0];
	SET_BPW(-0x2c, rAX);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_op_m32(X87_DIV, DSA(0x0b22));
	x87_fst_m64(SSA(rBP - 0x3c), 1);
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x3f);
	IC(8);
	if (cond(4))
		goto L_0139;
	a_[0] = 0xc8;
	IC(2);
	GAME_STACK(1, 0x012e); rAX = game_random(a_[0]);
	rCX = a_[0];
	rAX = (uint16_t)alu_add(rAX, 0x64, 0, 2, 0x3f);
	push16(rAX);
	IC(4);
	CALLF(0x0110, 0xa281, 0x0138);
	rCX = pop16();
	IC(1);
L_0139:;
	les_bx_ds(0xdd58);
	rAX = ESW(0x20);
	SET_BPW(-0x2c, rAX);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_op_m64(X87_MUL, SSA(rBP - 0x3c));
	x87_reg(1, 0xe8);
	x87_op_m64(X87_SUB, SSA(rBP - 0x3c));
	rAX = DGW(0xdd50);
	SET_BPW(-0x2c, rAX);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_reg(6, 0xc9);
	x87_reg(6, 0xc1);
	IC(13);
	GAME_STACK_PUSHED(0x0168); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	les_bx_ds(0xdd58);
	rAX = ESW(0x1e);
	SET_BPW(-0x2c, rAX);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_op_m64(X87_MUL, SSA(rBP - 0x3c));
	x87_reg(1, 0xe8);
	x87_op_m64(X87_SUB, SSA(rBP - 0x3c));
	rAX = DGW(0xdd4e);
	SET_BPW(-0x2c, rAX);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_reg(6, 0xc9);
	x87_reg(6, 0xc1);
	IC(14);
	GAME_STACK_PUSHED(0x0198); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	les_bx_ds(0xdd58);
	rAX = ESW(0x1c);
	SET_BPW(-0x2c, rAX);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_op_m64(X87_MUL, SSA(rBP - 0x3c));
	x87_reg(1, 0xe8);
	x87_op_m64(X87_SUB, SSA(rBP - 0x3c));
	rAX = DGW(0xdd4c);
	SET_BPW(-0x2c, rAX);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_reg(6, 0xc9);
	x87_reg(6, 0xc1);
	IC(14);
	GAME_STACK_PUSHED(0x01c8); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	a_[0] = 0x5;
	IC(3);
	GAME_STACK(1, 0x01d0); rAX = game_random(a_[0]);
	rCX = a_[0];
	les_bx_ds(0xdd58);
	rAX = (uint16_t)alu_add(rAX, ESW(0x1a), 0, 2, 0x3f);
	push16(rAX);
	IC(5);
	CALLF(0x467b, 0x0005, 0x01df);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_01ee;
	IC(1);
	CALLF(0x4681, 0x0168, 0x01ee);
L_01ee:;
	push16(0x5);
	IC(2);
	CALLF(0x0110, 0x9af6, 0x01f5);
	rCX = pop16();
	IC(2);
	CALLF(0x22f6, 0x0220, 0x01fb);
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(1);
L_01fe:;
	(void)alu_sub(BPW(-0x2), 0x32, 0, 2, 0x3f);
	IC(2);
	if (cond(13))
		goto L_0207;
	IC(1);
	LOOP(0x0105);
	goto L_0105;
L_0207:;
	rAX = DGW(0xef3a);
	rBX = 0x3;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(3); BAIL_RW(0x020e); }
	SET_BPW(-0x2a, rAX);
	(void)alu_sub(BPW(-0x28), 0x0, 0, 2, 0x8);
	IC(7);
	if (cond(5))
		goto L_0253;
	x87_fld_m64(DSA(0x6e5a));
	x87_fst_m64(SSA(rBP - 0x1c), 1);
	x87_fld_m64(SSA(rBP - 0x1c));
	x87_fst_m64(SSA(rBP - 0x24), 1);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	SET_BPW(-0x2c, rAX);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_fst_m64(SSA(rBP - 0xc), 1);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	SET_BPW(-0x2c, rAX);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_fst_m64(SSA(rBP - 0x14), 1);
	rDI = BPW(0x8);
	IC(19);
	goto L_028e;
L_0253:;
	x87_reg(1, 0xe8);
	x87_op_m64(X87_DIV, DSA(0x6e5a));
	x87_fst_m64(SSA(rBP - 0x1c), 1);
	x87_fld_m64(SSA(rBP - 0x1c));
	x87_fst_m64(SSA(rBP - 0x24), 1);
	rAX = BPW(0x8);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	SET_BPW(-0x2c, rAX);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_fst_m64(SSA(rBP - 0xc), 1);
	rAX = BPW(0x8);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	SET_BPW(-0x2c, rAX);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_fst_m64(SSA(rBP - 0x14), 1);
	rDI = BPW(0x6);
	IC(19);
L_028e:;
	(void)alu_sub(DGW(DG_CFG_EXTRA_DIRT), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_029a;
	rAX = DGW(0xef3a);
	IC(2);
	goto L_02a3;
L_029a:;
	rAX = DGW(0xef3a);
	rBX = 0x3;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(3); BAIL_RW(0x02a1); }
	IC(4);
L_02a3:;
	SET_BPW(-0x2a, rAX);
	IC(2);
	goto L_088d;
L_02a9:;
	rAX = DGW(0xdd58);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0xdd5a)), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_02b5;
	IC(1);
	goto L_0378;
L_02b5:;
	a_[0] = 0x64;
	IC(2);
	GAME_STACK(1, 0x02bc); rAX = game_random(a_[0]);
	rCX = a_[0];
	SET_BPW(-0x2c, rAX);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_op_m32(X87_DIV, DSA(0x0b22));
	x87_fst_m64(SSA(rBP - 0x3c), 1);
	les_bx_ds(0xdd58);
	rAX = ESW(0x20);
	SET_BPW(-0x2c, rAX);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_op_m64(X87_MUL, SSA(rBP - 0x3c));
	x87_reg(1, 0xe8);
	x87_op_m64(X87_SUB, SSA(rBP - 0x3c));
	rAX = DGW(0xdd50);
	SET_BPW(-0x2c, rAX);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_reg(6, 0xc9);
	x87_reg(6, 0xc1);
	IC(19);
	GAME_STACK_PUSHED(0x02fe); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	les_bx_ds(0xdd58);
	rAX = ESW(0x1e);
	SET_BPW(-0x2c, rAX);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_op_m64(X87_MUL, SSA(rBP - 0x3c));
	x87_reg(1, 0xe8);
	x87_op_m64(X87_SUB, SSA(rBP - 0x3c));
	rAX = DGW(0xdd4e);
	SET_BPW(-0x2c, rAX);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_reg(6, 0xc9);
	x87_reg(6, 0xc1);
	IC(14);
	GAME_STACK_PUSHED(0x032e); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	les_bx_ds(0xdd58);
	rAX = ESW(0x1c);
	SET_BPW(-0x2c, rAX);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_op_m64(X87_MUL, SSA(rBP - 0x3c));
	x87_reg(1, 0xe8);
	x87_op_m64(X87_SUB, SSA(rBP - 0x3c));
	rAX = DGW(0xdd4c);
	SET_BPW(-0x2c, rAX);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_reg(6, 0xc9);
	x87_reg(6, 0xc1);
	IC(14);
	GAME_STACK_PUSHED(0x035e); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	a_[0] = 0x5;
	IC(3);
	GAME_STACK(1, 0x0366); rAX = game_random(a_[0]);
	rCX = a_[0];
	les_bx_ds(0xdd58);
	rAX = (uint16_t)alu_add(rAX, ESW(0x1a), 0, 2, 0x3f);
	push16(rAX);
	IC(5);
	CALLF(0x467b, 0x0005, 0x0375);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_0378:;
	(void)alu_sub(BPW(-0x28), 0x0, 0, 2, 0x28);
	IC(2);
	if (cond(4))
		goto L_0381;
	IC(1);
	goto L_0589;
L_0381:;
	rSI = BPW(0x6);
	IC(2);
	goto L_0463;
L_0387:;
	(void)alu_sub(DGW(0x510e), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_03b4;
	{ (void)alu_sub(rSI, DGW(0xef3c), 0, 2, 0x38); }
	IC(2);
	if (cond(14))
		goto L_03b4;
	rAX = rSI;
	rAX = (uint16_t)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xef42), 0, 2, 0x1);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	SET_BPW(-0x4, rAX);
	push16(DGW(0xef3c));
	push16(DGW(0xef42));
	IC(8);
	CALLF(0x173c, 0x0104, 0x03af);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_03b7;
L_03b4:;
	SET_BPW(-0x4, rSI);
	IC(1);
L_03b7:;
	rAX = DGW(0xef42);
	{ (void)alu_sub(rAX, BPW(-0x4), 0, 2, 0x38); }
	IC(3);
	if (cond(14))
		goto L_03c2;
	IC(1);
	goto L_0462;
L_03c2:;
	rAX = BPW(-0x4);
	{ (void)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_03ce;
	IC(1);
	goto L_0462;
L_03ce:;
	push16(rDI);
	push16(BPW(-0x4));
	IC(3);
	GETPIXEL_PTR(0x03d6);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x2e, rAX);
	(void)alu_sub(BPW(-0x2e), 0x50, 0, 2, 0x30);
	IC(4);
	if (cond(12))
		goto L_03ed;
	(void)alu_sub(BPW(-0x2e), 0x68, 0, 2, 0x38);
	IC(2);
	if (cond(15))
		goto L_03ed;
	rAX = 0x1;
	IC(2);
	goto L_03ef;
L_03ed:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_03ef:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_0462;
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	SET_BPW(-0x2c, rAX);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_fst_m64(SSA(rBP - 0x14), 1);
	rAX = BPW(0x6);
	SET_BPW(-0x2c, rAX);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_op_m64(X87_COMP, SSA(rBP - 0x14));
	x87_fstsw_m(SSA(rBP - 0x2c));
	rAX = BPW(-0x2c);
	exec_sahf();
	IC(15);
	if (cond(4))
		goto L_0462;
	rAX = BPW(0x6);
	SET_BPW(-0x2c, rAX);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_op_m64(X87_SUBR, SSA(rBP - 0x14));
	rAX = rDI;
	rAX = (uint16_t)alu_sub(rAX, BPW(0x8), 0, 2, 0x0);
	SET_BPW(-0x2c, rAX);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_reg(6, 0xf9);
	x87_fst_m64(SSA(rBP - 0x24), 1);
	x87_fld_m64(SSA(rBP - 0x24));
	x87_reg(1, 0xee);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x2c));
	rAX = BPW(-0x2c);
	exec_sahf();
	IC(18);
	if (cond(6))
		goto L_0462;
	x87_fld_m64(SSA(rBP - 0x24));
	x87_reg(1, 0xe0);
	x87_fst_m64(SSA(rBP - 0x24), 1);
	IC(4);
L_0462:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x20);
	IC(1);
L_0463:;
	SET_BPW(-0x2c, rSI);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_op_m64(X87_COMP, SSA(rBP - 0x14));
	x87_fstsw_m(SSA(rBP - 0x2c));
	rAX = BPW(-0x2c);
	exec_sahf();
	IC(8);
	if (cond(7))
		goto L_047d;
	IC(1);
	LOOP(0x0387);
	goto L_0387;
L_047d:;
	rSI = BPW(0x6);
	IC(2);
	goto L_0558;
L_0483:;
	(void)alu_sub(DGW(0x510e), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_04b1;
	{ (void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_04b1;
	rAX = DGW(0xef42);
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rDX = DGW(0xef3c);
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x3f);
	SET_BPW(-0x4, rDX);
	push16(DGW(0xef3c));
	push16(DGW(0xef42));
	IC(9);
	CALLF(0x173c, 0x0104, 0x04ac);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_04b4;
L_04b1:;
	SET_BPW(-0x4, rSI);
	IC(1);
L_04b4:;
	(void)alu_sub(DGW(0xef42), rSI, 0, 2, 0x38);
	IC(2);
	if (cond(14))
		goto L_04bd;
	IC(1);
	goto L_0557;
L_04bd:;
	{ (void)alu_sub(rSI, DGW(0xef3c), 0, 2, 0x3f); }
	IC(2);
	if (cond(14))
		goto L_04c6;
	IC(1);
	goto L_0557;
L_04c6:;
	push16(rDI);
	push16(rSI);
	IC(3);
	GETPIXEL_PTR(0x04cc);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x30, rAX);
	(void)alu_sub(BPW(-0x30), 0x50, 0, 2, 0x30);
	IC(4);
	if (cond(12))
		goto L_04e3;
	(void)alu_sub(BPW(-0x30), 0x68, 0, 2, 0x38);
	IC(2);
	if (cond(15))
		goto L_04e3;
	rAX = 0x1;
	IC(2);
	goto L_04e5;
L_04e3:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_04e5:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_0557;
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	SET_BPW(-0x2c, rAX);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_fst_m64(SSA(rBP - 0xc), 1);
	rAX = BPW(0x6);
	SET_BPW(-0x2c, rAX);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_op_m64(X87_COMP, SSA(rBP - 0xc));
	x87_fstsw_m(SSA(rBP - 0x2c));
	rAX = BPW(-0x2c);
	exec_sahf();
	IC(14);
	if (cond(4))
		goto L_0557;
	rAX = BPW(0x6);
	SET_BPW(-0x2c, rAX);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_op_m64(X87_SUBR, SSA(rBP - 0xc));
	rAX = rDI;
	rAX = (uint16_t)alu_sub(rAX, BPW(0x8), 0, 2, 0x0);
	SET_BPW(-0x2c, rAX);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_reg(6, 0xf9);
	x87_fst_m64(SSA(rBP - 0x1c), 1);
	x87_fld_m64(SSA(rBP - 0x1c));
	x87_reg(1, 0xee);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x2c));
	rAX = BPW(-0x2c);
	exec_sahf();
	IC(18);
	if (cond(6))
		goto L_0557;
	x87_fld_m64(SSA(rBP - 0x1c));
	x87_reg(1, 0xe0);
	x87_fst_m64(SSA(rBP - 0x1c), 1);
	IC(4);
L_0557:;
	rSI = (uint16_t)alu_dec(rSI, 2, 0x20);
	IC(1);
L_0558:;
	SET_BPW(-0x2c, rSI);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_op_m64(X87_COMP, SSA(rBP - 0xc));
	x87_fstsw_m(SSA(rBP - 0x2c));
	rAX = BPW(-0x2c);
	exec_sahf();
	IC(8);
	if (cond(2))
		goto L_0572;
	IC(1);
	LOOP(0x0483);
	goto L_0483;
L_0572:;
	x87_fld_m64(SSA(rBP - 0x14));
	IC(2);
	GAME_STACK_PUSHED(0x057b); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	x87_fld_m64(SSA(rBP - 0xc));
	IC(3);
	CALLF(0x0110, 0x14df, 0x0585);
	push16(rAX);
	IC(2);
	goto L_0713;
L_0589:;
	rSI = BPW(0x8);
	IC(2);
	goto L_0633;
L_058f:;
	(void)alu_sub(DGW(0xef40), rSI, 0, 2, 0x38);
	IC(2);
	if (cond(14))
		goto L_0598;
	IC(1);
	goto L_0632;
L_0598:;
	{ (void)alu_sub(rSI, DGW(0xef38), 0, 2, 0x3f); }
	IC(2);
	if (cond(14))
		goto L_05a1;
	IC(1);
	goto L_0632;
L_05a1:;
	push16(rSI);
	push16(rDI);
	IC(3);
	GETPIXEL_PTR(0x05a7);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x32, rAX);
	(void)alu_sub(BPW(-0x32), 0x50, 0, 2, 0x30);
	IC(4);
	if (cond(12))
		goto L_05be;
	(void)alu_sub(BPW(-0x32), 0x68, 0, 2, 0x38);
	IC(2);
	if (cond(15))
		goto L_05be;
	rAX = 0x1;
	IC(2);
	goto L_05c0;
L_05be:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_05c0:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_0632;
	rAX = (uint16_t)((uint16_t)(rSI + 0xffff));
	SET_BPW(-0x2c, rAX);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_fst_m64(SSA(rBP - 0x14), 1);
	rAX = BPW(0x8);
	SET_BPW(-0x2c, rAX);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_op_m64(X87_COMP, SSA(rBP - 0x14));
	x87_fstsw_m(SSA(rBP - 0x2c));
	rAX = BPW(-0x2c);
	exec_sahf();
	IC(14);
	if (cond(4))
		goto L_0632;
	rAX = BPW(0x8);
	SET_BPW(-0x2c, rAX);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_op_m64(X87_SUBR, SSA(rBP - 0x14));
	rAX = rDI;
	rAX = (uint16_t)alu_sub(rAX, BPW(0x6), 0, 2, 0x0);
	SET_BPW(-0x2c, rAX);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_reg(6, 0xf9);
	x87_fst_m64(SSA(rBP - 0x24), 1);
	x87_fld_m64(SSA(rBP - 0x24));
	x87_reg(1, 0xee);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x2c));
	rAX = BPW(-0x2c);
	exec_sahf();
	IC(18);
	if (cond(6))
		goto L_0632;
	x87_fld_m64(SSA(rBP - 0x24));
	x87_reg(1, 0xe0);
	x87_fst_m64(SSA(rBP - 0x24), 1);
	IC(4);
L_0632:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x20);
	IC(1);
L_0633:;
	SET_BPW(-0x2c, rSI);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_op_m64(X87_COMP, SSA(rBP - 0x14));
	x87_fstsw_m(SSA(rBP - 0x2c));
	rAX = BPW(-0x2c);
	exec_sahf();
	IC(8);
	if (cond(7))
		goto L_064d;
	IC(1);
	LOOP(0x058f);
	goto L_058f;
L_064d:;
	rSI = BPW(0x8);
	IC(2);
	goto L_06f7;
L_0653:;
	(void)alu_sub(DGW(0xef40), rSI, 0, 2, 0x38);
	IC(2);
	if (cond(14))
		goto L_065c;
	IC(1);
	goto L_06f6;
L_065c:;
	{ (void)alu_sub(rSI, DGW(0xef38), 0, 2, 0x3f); }
	IC(2);
	if (cond(14))
		goto L_0665;
	IC(1);
	goto L_06f6;
L_0665:;
	push16(rSI);
	push16(rDI);
	IC(3);
	GETPIXEL_PTR(0x066b);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x34, rAX);
	(void)alu_sub(BPW(-0x34), 0x50, 0, 2, 0x30);
	IC(4);
	if (cond(12))
		goto L_0682;
	(void)alu_sub(BPW(-0x34), 0x68, 0, 2, 0x38);
	IC(2);
	if (cond(15))
		goto L_0682;
	rAX = 0x1;
	IC(2);
	goto L_0684;
L_0682:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_0684:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_06f6;
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	SET_BPW(-0x2c, rAX);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_fst_m64(SSA(rBP - 0xc), 1);
	rAX = BPW(0x8);
	SET_BPW(-0x2c, rAX);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_op_m64(X87_COMP, SSA(rBP - 0xc));
	x87_fstsw_m(SSA(rBP - 0x2c));
	rAX = BPW(-0x2c);
	exec_sahf();
	IC(14);
	if (cond(4))
		goto L_06f6;
	rAX = BPW(0x8);
	SET_BPW(-0x2c, rAX);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_op_m64(X87_SUBR, SSA(rBP - 0xc));
	rAX = rDI;
	rAX = (uint16_t)alu_sub(rAX, BPW(0x6), 0, 2, 0x0);
	SET_BPW(-0x2c, rAX);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_reg(6, 0xf9);
	x87_fst_m64(SSA(rBP - 0x1c), 1);
	x87_fld_m64(SSA(rBP - 0x1c));
	x87_reg(1, 0xee);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x2c));
	rAX = BPW(-0x2c);
	exec_sahf();
	IC(18);
	if (cond(6))
		goto L_06f6;
	x87_fld_m64(SSA(rBP - 0x1c));
	x87_reg(1, 0xe0);
	x87_fst_m64(SSA(rBP - 0x1c), 1);
	IC(4);
L_06f6:;
	rSI = (uint16_t)alu_dec(rSI, 2, 0x20);
	IC(1);
L_06f7:;
	SET_BPW(-0x2c, rSI);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_op_m64(X87_COMP, SSA(rBP - 0xc));
	x87_fstsw_m(SSA(rBP - 0x2c));
	rAX = BPW(-0x2c);
	exec_sahf();
	IC(8);
	if (cond(2))
		goto L_0711;
	IC(1);
	LOOP(0x0653);
	goto L_0653;
L_0711:;
	push16(rDI);
	push16(rDI);
	IC(2);
L_0713:;
	IC(1);
	CALLF(0x173c, 0x0104, 0x0718);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x20);
	x87_fld_m64(SSA(rBP - 0xc));
	x87_op_m64(X87_COMP, SSA(rBP - 0x14));
	x87_fstsw_m(SSA(rBP - 0x2c));
	rAX = BPW(-0x2c);
	exec_sahf();
	IC(8);
	if (cond(5))
		goto L_0732;
	IC(1);
	goto L_0896;
L_0732:;
	x87_fld_m64(SSA(rBP - 0x14));
	x87_op_m64(X87_SUB, SSA(rBP - 0xc));
	x87_reg(1, 0xe8);
	x87_reg(6, 0xc1);
	IC(5);
	GAME_STACK_PUSHED(0x0745); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	SET_BPW(-0x2, rAX);
	rAX = BPW(-0x2);
	rBX = 0x3;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(4); BAIL_RW(0x074f); }
	SET_BPW(-0x4, rAX);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(8);
	goto L_0814;
L_0759:;
	a_[0] = BPW(-0x2);
	IC(2);
	GAME_STACK(1, 0x0761); rAX = game_random(a_[0]);
	rCX = a_[0];
	SET_BPW(-0x2c, rAX);
	x87_fild_m16(SSA(rBP - 0x2c));
	x87_op_m64(X87_ADD, SSA(rBP - 0xc));
	IC(5);
	GAME_STACK_PUSHED(0x0772); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	SET_BPW(-0x36, rAX);
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0785;
	push16(0x12c);
	IC(2);
	CALLF(0x0110, 0xa281, 0x0784);
	rCX = pop16();
	IC(1);
L_0785:;
	(void)alu_sub(BPW(-0x28), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_07e4;
	(void)alu_sub(DGW(0x510e), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_07c5;
	rAX = BPW(-0x36);
	{ (void)alu_sub(rAX, DGW(0xef42), 0, 2, 0x30); }
	IC(3);
	if (cond(13))
		goto L_07ad;
	rAX = DGW(0xef42);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x36), 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rDX = DGW(0xef3c);
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x0);
	SET_BPW(-0x36, rDX);
	IC(7);
	goto L_07c5;
L_07ad:;
	rAX = BPW(-0x36);
	{ (void)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x38); }
	IC(3);
	if (cond(14))
		goto L_07c5;
	rAX = BPW(-0x36);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xef42), 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	SET_BPW(-0x36, rAX);
	IC(5);
L_07c5:;
	rAX = DGW(0xef42);
	{ (void)alu_sub(rAX, BPW(-0x36), 0, 2, 0x38); }
	IC(3);
	if (cond(15))
		goto L_07e2;
	rAX = BPW(-0x36);
	{ (void)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x3f); }
	IC(3);
	if (cond(15))
		goto L_07e2;
	push16(rDI);
	push16(BPW(-0x36));
	IC(3);
	CALLF(0x234a, 0x0c20, 0x07df);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_07e2:;
	IC(1);
	goto L_0807;
L_07e4:;
	(void)alu_sub(BPW(-0x28), 0x1, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_0807;
	rAX = DGW(0xef40);
	{ (void)alu_sub(rAX, BPW(-0x36), 0, 2, 0x38); }
	IC(3);
	if (cond(15))
		goto L_0807;
	rAX = BPW(-0x36);
	{ (void)alu_sub(rAX, DGW(0xef38), 0, 2, 0x3f); }
	IC(3);
	if (cond(15))
		goto L_0807;
	push16(BPW(-0x36));
	push16(rDI);
	IC(3);
	CALLF(0x234a, 0x0c20, 0x0804);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_0807:;
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0813;
	IC(1);
	CALLF(0x4681, 0x0168, 0x0813);
L_0813:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0814:;
	{ (void)alu_sub(rSI, BPW(-0x4), 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_081c;
	IC(1);
	LOOP(0x0759);
	goto L_0759;
L_081c:;
	x87_fld_m64(SSA(rBP - 0x1c));
	x87_op_m64(X87_SUBR, SSA(rBP - 0xc));
	x87_fst_m64(SSA(rBP - 0xc), 1);
	x87_fld_m64(SSA(rBP - 0x24));
	x87_op_m64(X87_ADD, SSA(rBP - 0x14));
	x87_fst_m64(SSA(rBP - 0x14), 1);
	rDI = (uint16_t)alu_add(rDI, BPW(-0x26), 0, 2, 0x0);
	(void)alu_sub(BPW(-0x28), 0x0, 0, 2, 0x8);
	IC(10);
	if (cond(5))
		goto L_0863;
	(void)alu_sub(BPW(-0x26), 0x1, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_0850;
	{ (void)alu_sub(rDI, DGW(0xef38), 0, 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_0850;
	SET_BPW(-0x2a, 0x0);
	IC(1);
L_0850:;
	(void)alu_sub(BPW(-0x26), 0xffff, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0861;
	{ (void)alu_sub(rDI, DGW(0xef40), 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_0861;
	SET_BPW(-0x2a, 0x0);
	IC(1);
L_0861:;
	IC(1);
	goto L_0885;
L_0863:;
	(void)alu_sub(BPW(-0x26), 0x1, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_0874;
	{ (void)alu_sub(rDI, DGW(0xef3c), 0, 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_0874;
	SET_BPW(-0x2a, 0x0);
	IC(1);
L_0874:;
	(void)alu_sub(BPW(-0x26), 0xffff, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0885;
	{ (void)alu_sub(rDI, DGW(0xef42), 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_0885;
	SET_BPW(-0x2a, 0x0);
	IC(1);
L_0885:;
	IC(1);
	CALLF(0x22f6, 0x0220, 0x088a);
	{ uint32_t A = SSA(rBP - 0x2a); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(1);
L_088d:;
	(void)alu_sub(BPW(-0x2a), 0x0, 0, 2, 0x38);
	IC(2);
	if (cond(14))
		goto L_0896;
	IC(1);
	LOOP(0x02a9);
	goto L_02a9;
L_0896:;
	rAX = DGW(0xdd58);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0xdd5a)), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_08c1;
	push16(0x10);
	les_bx_ds(0xdd58);
	push16(ESW(0xe));
	IC(4);
	CALLF(0x173c, 0x0078, 0x08ae);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(DGW(0xdd5a));
	push16(DGW(0xdd58));
	IC(4);
	CALLF(0x3a22, 0x015d, 0x08be);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_08c1:;
	IC(1);
	CALLF(0x173c, 0x0238, 0x08c6);
	IC(1);
	goto L_08c8;
L_08c8:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* ---- 176a (misc176a): small helpers (3 functions) ---- */

/* 176a:0005: a misc176a routine (no calls) */
int rw_misc176a_0005(void)
{
	push16(rBP);
	rBP = rSP;
	rBX = BPW(0x6);
	STACK_CHECK(5, 0x0016);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	IC(2);
	goto L_001d;
L_001a:;
	rBX = (uint16_t)alu_shift(24, rBX, 1, 2, 0x0);
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	IC(2);
L_001d:;
	rBX = (uint16_t)alu_logic((uint32_t)(rBX) | (uint32_t)(rBX), 2, 0x3f);
	IC(2);
	if (cond(5)) {
		LOOP(0x001a);
		goto L_001a;
	}
	rAX = rDX;
	rBP = pop16();
	IC(3);
	return retf();
}

/* 176a:0027: a misc176a routine (calls lxursh, misc176a_0005) */
int rw_misc176a_0027(void)
{
	enter(0x16);
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(7, 0x003e);
	push16(rSI);
	IC(3);
	CALL_OWN(0x0005, 0x0043);
	rCX = pop16();
	SET_BPW(-0x2, rAX);
	push16(rDI);
	IC(5);
	CALL_OWN(0x0005, 0x004c);
	rCX = pop16();
	SET_BPW(-0x4, rAX);
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x4), 0, 2, 0x0);
	SET_BPW(-0x6, rAX);
	rBX = BPW(-0x6);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x1);
	rDX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x0b2a))));
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x0b28))));
	SET_BPW(-0x8, rDX);
	SET_BPW(-0xa, rAX);
	rAX = BPW(-0x4);
	SET_BPW(-0xc, rAX);
	rAX = 0x1;
	rCL = (uint8_t)(rds8(SSA(rBP - 0x4)));
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	rAX = (uint16_t)alu_shift(23, rAX, n, 2, 0x1); }
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	SET_BPW(-0xe, rAX);
	SET_BPW(-0x10, 0x0);
	SET_BPW(-0x12, 0x1);
	IC(20);
L_0089:;
	rDX = BPW(-0x10);
	rAX = BPW(-0x12);
	rCL = (uint8_t)(rds8(SSA(rBP - 0xc)));
	IC(4);
	GAME_STACK_PUSHED(0x0097); { uint32_t v_ = game_lshr((uint32_t)rDX << 16 | rAX, rCL); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	SET_BPW(-0x14, rAX);
	rAX = BPW(-0x12);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) & (uint32_t)(BPW(-0xe)), 2, 0x0);
	SET_BPW(-0x16, rAX);
	(void)alu_sub(BPW(-0x14), rSI, 0, 2, 0x30);
	IC(6);
	if (cond(13))
		goto L_00b9;
	(void)alu_sub(BPW(-0x16), rDI, 0, 2, 0x3f);
	IC(2);
	if (cond(13))
		goto L_00b9;
	push16(BPW(-0x16));
	push16(BPW(-0x14));
	IC(3);
	{ uint32_t a_ = SSA(rBP + 0xa); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x00b6); }
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_00b9:;
	{ uint32_t A = SSA(rBP - 0x12); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x1), 1, 0x8); }
	IC(2);
	if (cond(4))
		goto L_00d1;
	rDX = BPW(-0x10);
	rAX = BPW(-0x12);
	rDX = (uint16_t)alu_shift(24, rDX, 1, 2, 0x1);
	rAX = (uint16_t)alu_shift(22, rAX, 1, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(BPW(-0xa)), 2, 0x0);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(BPW(-0x8)), 2, 0x0);
	IC(7);
	goto L_00db;
L_00d1:;
	rDX = BPW(-0x10);
	rAX = BPW(-0x12);
	rDX = (uint16_t)alu_shift(24, rDX, 1, 2, 0x1);
	rAX = (uint16_t)alu_shift(22, rAX, 1, 2, 0x0);
	IC(4);
L_00db:;
	SET_BPW(-0x10, rDX);
	SET_BPW(-0x12, rAX);
	(void)alu_sub(BPW(-0x10), 0x0, 0, 2, 0x3f);
	IC(4);
	if (cond(5)) {
		LOOP(0x0089);
		goto L_0089;
	}
	(void)alu_sub(BPW(-0x12), 0x1, 0, 2, 0x3f);
	IC(2);
	if (cond(5)) {
		LOOP(0x0089);
		goto L_0089;
	}
	push16(0);
	push16(0);
	IC(3);
	{ uint32_t a_ = SSA(rBP + 0xa); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x00f4); }
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(5);
	return retf();
}

/* 176a:00fb: a misc176a routine (calls lxursh, misc176a_0005) */
int rw_misc176a_00fb(void)
{
	enter(0x16);
	push16(rSI);
	push16(rDI);
	rDI = BPW(0x6);
	rSI = BPW(0xa);
	STACK_CHECK(7, 0x0112);
	push16(rDI);
	IC(3);
	CALL_OWN(0x0005, 0x0117);
	rCX = pop16();
	SET_BPW(-0x2, rAX);
	push16(BPW(0x8));
	IC(5);
	CALL_OWN(0x0005, 0x0122);
	rCX = pop16();
	SET_BPW(-0x4, rAX);
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x4), 0, 2, 0x0);
	SET_BPW(-0x6, rAX);
	rBX = BPW(-0x6);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x1);
	rDX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x0b2a))));
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x0b28))));
	SET_BPW(-0x8, rDX);
	SET_BPW(-0xa, rAX);
	rAX = BPW(-0x4);
	SET_BPW(-0xc, rAX);
	rAX = 0x1;
	rCL = (uint8_t)(rds8(SSA(rBP - 0x4)));
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	rAX = (uint16_t)alu_shift(23, rAX, n, 2, 0x1); }
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	SET_BPW(-0xe, rAX);
	SET_BPW(-0x10, 0x0);
	SET_BPW(-0x12, 0x1);
	IC(20);
L_015f:;
	rDX = BPW(-0x10);
	rAX = BPW(-0x12);
	rCL = (uint8_t)(rds8(SSA(rBP - 0xc)));
	IC(4);
	GAME_STACK_PUSHED(0x016d); { uint32_t v_ = game_lshr((uint32_t)rDX << 16 | rAX, rCL); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	SET_BPW(-0x14, rAX);
	rAX = BPW(-0x12);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) & (uint32_t)(BPW(-0xe)), 2, 0x0);
	SET_BPW(-0x16, rAX);
	(void)alu_sub(BPW(-0x14), rDI, 0, 2, 0x30);
	IC(6);
	if (cond(13))
		goto L_0193;
	rAX = BPW(-0x16);
	{ (void)alu_sub(rAX, BPW(0x8), 0, 2, 0x3f); }
	IC(3);
	if (cond(13))
		goto L_0193;
	push16(BPW(-0x16));
	push16(BPW(-0x14));
	IC(3);
	{ uint32_t a_ = SSA(rBP + 0xc); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x018f); }
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = (uint16_t)alu_dec(rSI, 2, 0x0);
	IC(2);
L_0193:;
	{ uint32_t A = SSA(rBP - 0x12); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x1), 1, 0x8); }
	IC(2);
	if (cond(4))
		goto L_01ab;
	rDX = BPW(-0x10);
	rAX = BPW(-0x12);
	rDX = (uint16_t)alu_shift(24, rDX, 1, 2, 0x1);
	rAX = (uint16_t)alu_shift(22, rAX, 1, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(BPW(-0xa)), 2, 0x0);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(BPW(-0x8)), 2, 0x0);
	IC(7);
	goto L_01b5;
L_01ab:;
	rDX = BPW(-0x10);
	rAX = BPW(-0x12);
	rDX = (uint16_t)alu_shift(24, rDX, 1, 2, 0x1);
	rAX = (uint16_t)alu_shift(22, rAX, 1, 2, 0x0);
	IC(4);
L_01b5:;
	SET_BPW(-0x10, rDX);
	SET_BPW(-0x12, rAX);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x3f);
	IC(4);
	if (cond(15)) {
		LOOP(0x015f);
		goto L_015f;
	}
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* ---- 17aa (misc17aa): one helper called at start-up ---- */

/* 17aa:0001: a misc17aa routine (calls misc2d03_000b, crt_57de, crt_5902, crt_50b2, misc2d03_0044) */
int rw_misc17aa_0001(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x12);
	push16(rSI);
	STACK_CHECK(4, 0x0011);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffe));
	push16(rAX);
	IC(4);
	CALLF(0x2d03, 0x000b, 0x001b);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0x8, rDX);
	SET_BPW(-0xa, rAX);
	a_[2] = 0xa;
	a_[1] = BPW(-0x8);
	a_[0] = BPW(-0xa);
	IC(7);
	LIB_CALL(3, L_STRCHR, CALLF(0x0110, 0x57de, 0x0031), 0x0031, lib_strchr(FP(a_[1], a_[0]), a_[2]));
	SET_BPW(-0xc, rDX);
	SET_BPW(-0xe, rAX);
	rAX = BPW(-0xe);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0xc)), 2, 0x3f);
	IC(6);
	if (cond(4))
		goto L_004e;
	les_bx(-0xe);
	wr8(LIN(sES, rBX), (uint8_t)(0x0));
	{ uint32_t A = SSA(rBP - 0xe); uint32_t r = alu_inc(rds16(A), 2, 0x3e); wrs16(A, (uint16_t)(r)); }
	IC(4);
	goto L_0056;
L_004e:;
	SET_BPW(-0xc, sDS);
	SET_BPW(-0xe, 0x114d);
	IC(2);
L_0056:;
	a_[2] = 0xa;
	a_[1] = BPW(-0xc);
	a_[0] = BPW(-0xe);
	IC(4);
	LIB_CALL(3, L_STRCHR, CALLF(0x0110, 0x57de, 0x0063), 0x0063, lib_strchr(FP(a_[1], a_[0]), a_[2]));
	SET_BPW(-0x10, rDX);
	SET_BPW(-0x12, rAX);
	rAX = BPW(-0x12);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0x10)), 2, 0x8);
	IC(6);
	if (cond(4))
		goto L_0080;
	les_bx(-0x12);
	wr8(LIN(sES, rBX), (uint8_t)(0x0));
	{ uint32_t A = SSA(rBP - 0x12); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(4);
	goto L_0088;
L_0080:;
	SET_BPW(-0x10, sDS);
	SET_BPW(-0x12, 0x114e);
	IC(2);
L_0088:;
	les_bx(-0xe);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd8(A), 0x0, 0, 1, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_00ae;
	les_bx(-0x12);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd8(A), 0x0, 0, 1, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_00ae;
	rDX = BPW(-0x8);
	rAX = BPW(-0xa);
	SET_BPW(-0xc, rDX);
	SET_BPW(-0xe, rAX);
	SET_BPW(-0x8, sDS);
	SET_BPW(-0xa, 0x114f);
	IC(6);
L_00ae:;
	a_[1] = BPW(-0x8);
	a_[0] = BPW(-0xa);
	IC(3);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x00b9), 0x00b9, lib_strlen(FP(a_[1], a_[0])));
	(void)alu_add((uint16_t)(rSP - 0x4), 0x4, 0, 2, 0x3f);
	rSI = rAX;
	a_[1] = BPW(-0xc);
	a_[0] = BPW(-0xe);
	IC(5);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x00c9), 0x00c9, lib_strlen(FP(a_[1], a_[0])));
	(void)alu_add((uint16_t)(rSP - 0x4), 0x4, 0, 2, 0x3f);
	SET_BPW(-0x4, rAX);
	a_[1] = BPW(-0x10);
	a_[0] = BPW(-0x12);
	IC(5);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x00da), 0x00da, lib_strlen(FP(a_[1], a_[0])));
	(void)alu_add((uint16_t)(rSP - 0x4), 0x4, 0, 2, 0x3f);
	SET_BPW(-0x6, rAX);
	push16(sDS);
	push16(0xbac);
	push16(sDS);
	push16(0x1150);
	IC(7);
	CALLF(0x0110, 0x50b2, 0x00ed);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(sDS);
	push16(0x1166);
	rAX = 0x43;
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(-0x8));
	push16(BPW(-0xa));
	push16(sDS);
	push16(0x1153);
	IC(11);
	CALLF(0x0110, 0x50b2, 0x0109);
	rSP = (uint16_t)alu_add(rSP, 0xe, 0, 2, 0x0);
	push16(sDS);
	push16(0x117a);
	rAX = 0x43;
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x4), 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	push16(sDS);
	push16(0x1167);
	IC(11);
	CALLF(0x0110, 0x50b2, 0x0126);
	rSP = (uint16_t)alu_add(rSP, 0xe, 0, 2, 0x0);
	push16(sDS);
	push16(0x118e);
	rAX = 0x43;
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x6), 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(-0x10));
	push16(BPW(-0x12));
	push16(sDS);
	push16(0x117b);
	IC(11);
	CALLF(0x0110, 0x50b2, 0x0143);
	rSP = (uint16_t)alu_add(rSP, 0xe, 0, 2, 0x3f);
	push16(BPW(-0x2));
	IC(3);
	CALLF(0x2d03, 0x0044, 0x014e);
	rCX = pop16();
	SET_BPW(-0x8, rDX);
	SET_BPW(-0xa, rAX);
	a_[1] = BPW(-0x8);
	a_[0] = BPW(-0xa);
	IC(6);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x0160), 0x0160, lib_strlen(FP(a_[1], a_[0])));
	rSI = rAX;
	push16(BPW(-0x8));
	push16(BPW(-0xa));
	push16(sDS);
	push16(0x11a6);
	rAX = 0x3f;
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x3f);
	push16(rAX);
	push16(sDS);
	push16(0x118f);
	IC(12);
	CALLF(0x0110, 0x50b2, 0x017e);
	rSP = (uint16_t)alu_add(rSP, 0xe, 0, 2, 0x3f);
	push16(sDS);
	push16(0x11a7);
	IC(4);
	CALLF(0x0110, 0x50b2, 0x018a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_018f;
L_018f:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* ---- 17c3 (equip): source file equip.cpp: equipment ("Failed to identify item") ---- */

/* 17c3:0002: a equip routine (calls crt_581d) */
int rw_equip_0002(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x0011);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0042;
L_0015:;
	a_[3] = BPW(0x8);
	a_[2] = BPW(0x6);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x21);
	a_[1] = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x11f8))));
	a_[0] = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x11f6))));
	IC(7);
	LIB_CALL(4, L_STRCMP, CALLF(0x0110, 0x581d, 0x002d), 0x002d, lib_strcmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x1e);
	IC(3);
	if (cond(5))
		goto L_0041;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x21);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x1216)), 0x0);
	IC(4);
	goto L_0048;
L_0041:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0042:;
	{ (void)alu_sub(rSI, DGW(0x1bb6), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0015);
		goto L_0015;
	}
L_0048:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 17c3:004b: a equip routine (calls crt_581d, 1e1b:0108) */
int rw_equip_004b(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x005a);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0082;
L_005e:;
	a_[3] = BPW(0x8);
	a_[2] = BPW(0x6);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x21);
	a_[1] = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x11f8))));
	a_[0] = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x11f6))));
	IC(7);
	LIB_CALL(4, L_STRCMP, CALLF(0x0110, 0x581d, 0x0076), 0x0076, lib_strcmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0081;
	rAX = rSI;
	IC(2);
	goto L_00a1;
L_0081:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0082:;
	{ (void)alu_sub(rSI, DGW(0x1bb6), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x005e);
		goto L_005e;
	}
	push16(sDS);
	push16(0x1bc4);
	push16(0);
	push16(0x37);
	push16(sDS);
	push16(0x1bba);
	IC(7);
	CALLF(0x1e1b, 0x0108, 0x0099);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	rAX = 0xffff;
	IC(3);
	goto L_00a1;
L_00a1:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 17c3:00a4: a equip routine (calls market_0073, equip_004b, equip_0002) */
int rw_equip_00a4(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x00b3);
	(void)alu_sub(DGW(0x1bb8), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_00bd;
	IC(1);
	goto L_02b6;
L_00bd:;
	SET_DGW(0x1bb8, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(3);
	goto L_00d9;
L_00c7:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1200))));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1202)))), 2, 0x8);
	IC(5);
	if (cond(5))
		goto L_00d8;
	IC(1);
	goto L_00df;
L_00d8:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_00d9:;
	{ (void)alu_sub(rSI, DGW(0x1bb6), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x00c7);
		goto L_00c7;
	}
L_00df:;
	SET_DGW(0xe4f0, rSI);
	rAX = DGW(0x1bb6);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xe4f0), 0, 2, 0x3f);
	SET_DGW(0xe4f2, rAX);
	IC(5);
	CALLF(0x25f0, 0x0073, 0x00f2);
	push16(DGW(0x1fbe));
	push16(DGW(0x1fbc));
	IC(4);
	CALL_OWN(0x004b, 0x00fe);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x1);
	SET_DGW(0xd546, rAX);
	rAX = DGW(0xe4f0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	SET_DGW(0xd548, rAX);
	push16(DGW(0x201e));
	push16(DGW(0x201c));
	IC(9);
	CALL_OWN(0x004b, 0x0117);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_DGW(0xd54a, rAX);
	push16(DGW(0x2022));
	push16(DGW(0x2020));
	IC(6);
	CALL_OWN(0x004b, 0x0129);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_DGW(0xd54c, rAX);
	push16(DGW(0x2026));
	push16(DGW(0x2024));
	IC(6);
	CALL_OWN(0x004b, 0x013b);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_DGW(0xd54e, rAX);
	push16(DGW(0x202a));
	push16(DGW(0x2028));
	IC(6);
	CALL_OWN(0x004b, 0x014d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_DGW(0xd550, rAX);
	push16(DGW(0x202e));
	push16(DGW(0x202c));
	IC(6);
	CALL_OWN(0x004b, 0x015f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_DGW(0xd552, rAX);
	push16(DGW(0x2032));
	push16(DGW(0x2030));
	IC(6);
	CALL_OWN(0x004b, 0x0171);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_DGW(0xd554, rAX);
	push16(DGW(0x2036));
	push16(DGW(0x2034));
	IC(6);
	CALL_OWN(0x004b, 0x0183);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_DGW(0xd556, rAX);
	push16(DGW(0x203e));
	push16(DGW(0x203c));
	IC(6);
	CALL_OWN(0x004b, 0x0195);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_DGW(0xd558, rAX);
	push16(DGW(0x2042));
	push16(DGW(0x2040));
	IC(6);
	CALL_OWN(0x004b, 0x01a7);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_DGW(0xd55a, rAX);
	push16(DGW(0x2052));
	push16(DGW(0x2050));
	IC(6);
	CALL_OWN(0x004b, 0x01b9);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_DGW(0xd55c, rAX);
	push16(DGW(0x2056));
	push16(DGW(0x2054));
	IC(6);
	CALL_OWN(0x004b, 0x01cb);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_DGW(0xd55e, rAX);
	push16(DGW(0x205a));
	push16(DGW(0x2058));
	IC(6);
	CALL_OWN(0x004b, 0x01dd);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_DGW(0xd560, rAX);
	push16(DGW(0x2062));
	push16(DGW(0x2060));
	IC(6);
	CALL_OWN(0x004b, 0x01ef);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_DGW(0xd562, rAX);
	push16(DGW(0x2066));
	push16(DGW(0x2064));
	IC(6);
	CALL_OWN(0x004b, 0x0201);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_DGW(0xd564, rAX);
	push16(DGW(0x206a));
	push16(DGW(0x2068));
	IC(6);
	CALL_OWN(0x004b, 0x0213);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_DGW(0xd566, rAX);
	les_bx_ds(0x61d0);
	rAX = DGW(0xd558);
	SET_ESW(0xe, rAX);
	les_bx_ds(0x61d4);
	rAX = DGW(0xd55a);
	SET_ESW(0xe, rAX);
	les_bx_ds(0x61d8);
	rAX = DGW(0xd55c);
	SET_ESW(0xe, rAX);
	les_bx_ds(0x61dc);
	rAX = DGW(0xd55e);
	SET_ESW(0xe, rAX);
	les_bx_ds(0x61e0);
	rAX = DGW(0xd560);
	SET_ESW(0xe, rAX);
	push16(DGW(0x1faa));
	push16(DGW(0x1fa8));
	IC(21);
	CALL_OWN(0x004b, 0x025c);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x1e);
	rSI = rAX;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x1208)), 0x3cbc);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x1206)), 0x0);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x21);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x120c)), 0x26e5);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x120a)), 0x41b);
	push16(DGW(0x1fae));
	push16(DGW(0x1fac));
	IC(14);
	CALL_OWN(0x004b, 0x028f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = rAX;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x1208)), 0x3cbc);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x1206)), 0x0);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x120c)), 0x26e5);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x120a)), 0x41b);
	IC(10);
L_02b6:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_02e2;
L_02ba:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x11fe))));
	{ (void)alu_sub(rAX, DGW(DG_CFG_ARMS), 0, 2, 0x38); }
	IC(5);
	if (cond(14))
		goto L_02d6;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x1216)), 0x0);
	IC(4);
	goto L_02e1;
L_02d6:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x1216)), 0x1);
	IC(3);
L_02e1:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_02e2:;
	{ (void)alu_sub(rSI, DGW(0x1bb6), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x02ba);
		goto L_02ba;
	}
	(void)alu_sub(DGW(DG_CFG_USELESS_ITEMS), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_02f2;
	IC(1);
	goto L_03d0;
L_02f2:;
	(void)alu_sub(DGW(DG_CFG_SUSPEND_DIRT), 0x64, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0308;
	push16(DGW(0x2012));
	push16(DGW(0x2010));
	IC(4);
	CALL_OWN(0x0002, 0x0305);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_0308:;
	(void)alu_sub(DGW(DG_CFG_TUNNELLING), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_031e;
	push16(DGW(0x206a));
	push16(DGW(0x2068));
	IC(4);
	CALL_OWN(0x0002, 0x031b);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_031e:;
	(void)alu_sub(DGW(DG_CFG_TRACE), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0334;
	push16(DGW(0x1fbe));
	push16(DGW(0x1fbc));
	IC(4);
	CALL_OWN(0x0002, 0x0331);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_0334:;
	(void)alu_sub(DGW(DG_CFG_FALLING_TANKS), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_034a;
	push16(DGW(0x2032));
	push16(DGW(0x2030));
	IC(4);
	CALL_OWN(0x0002, 0x0347);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_034a:;
	(void)alu_sub(DGW(DG_CFG_DIE_COMMENTS), 0x1, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_03ba;
	push16(DGW(0x2066));
	push16(DGW(0x2064));
	IC(4);
	CALL_OWN(0x0002, 0x035d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(DGW(0x206a));
	push16(DGW(0x2068));
	IC(5);
	CALL_OWN(0x0002, 0x036c);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(DGW(0x201e));
	push16(DGW(0x201c));
	IC(5);
	CALL_OWN(0x0002, 0x037b);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(DGW(0x2022));
	push16(DGW(0x2020));
	IC(5);
	CALL_OWN(0x0002, 0x038a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(DGW(0x2026));
	push16(DGW(0x2024));
	IC(5);
	CALL_OWN(0x0002, 0x0399);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(DGW(0x202a));
	push16(DGW(0x2028));
	IC(5);
	CALL_OWN(0x0002, 0x03a8);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(DGW(0x202e));
	push16(DGW(0x202c));
	IC(5);
	CALL_OWN(0x0002, 0x03b7);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_03ba:;
	(void)alu_sub(DGW(DG_CFG_DIE_COMMENTS), 0x2, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_03d0;
	push16(DGW(0x2062));
	push16(DGW(0x2060));
	IC(4);
	CALL_OWN(0x0002, 0x03cd);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_03d0:;
	IC(1);
	goto L_03d2;
L_03d2:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 17c3:03d5: a equip routine (no calls) */
int rw_equip_03d5(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x03e3);
	rDX = DGW(0x1f92);
	rAX = DGW(DG_TEXTS);
	SET_DGW(0x11f8, rDX);
	SET_DGW(DG_ITEMS, rAX);
	rDX = DGW(0x1f96);
	rAX = DGW(0x1f94);
	SET_DGW(0x122c, rDX);
	SET_DGW(0x122a, rAX);
	rDX = DGW(0x1f9a);
	rAX = DGW(0x1f98);
	SET_DGW(0x1260, rDX);
	SET_DGW(0x125e, rAX);
	rDX = DGW(0x1f9e);
	rAX = DGW(0x1f9c);
	SET_DGW(0x1294, rDX);
	SET_DGW(0x1292, rAX);
	rDX = DGW(0x1fa2);
	rAX = DGW(0x1fa0);
	SET_DGW(0x12c8, rDX);
	SET_DGW(0x12c6, rAX);
	rDX = DGW(0x1fa6);
	rAX = DGW(0x1fa4);
	SET_DGW(0x12fc, rDX);
	SET_DGW(0x12fa, rAX);
	rDX = DGW(0x1faa);
	rAX = DGW(0x1fa8);
	SET_DGW(0x1330, rDX);
	SET_DGW(0x132e, rAX);
	rDX = DGW(0x1fae);
	rAX = DGW(0x1fac);
	SET_DGW(0x1364, rDX);
	SET_DGW(0x1362, rAX);
	rDX = DGW(0x1fb2);
	rAX = DGW(0x1fb0);
	SET_DGW(0x1398, rDX);
	SET_DGW(0x1396, rAX);
	rDX = DGW(0x1fb6);
	rAX = DGW(0x1fb4);
	SET_DGW(0x13cc, rDX);
	SET_DGW(0x13ca, rAX);
	rDX = DGW(0x1fba);
	rAX = DGW(0x1fb8);
	SET_DGW(0x1400, rDX);
	SET_DGW(0x13fe, rAX);
	rDX = DGW(0x1fbe);
	rAX = DGW(0x1fbc);
	SET_DGW(0x1434, rDX);
	SET_DGW(0x1432, rAX);
	rDX = DGW(0x1fc2);
	rAX = DGW(0x1fc0);
	SET_DGW(0x1468, rDX);
	SET_DGW(0x1466, rAX);
	rDX = DGW(0x1fc6);
	rAX = DGW(0x1fc4);
	SET_DGW(0x149c, rDX);
	SET_DGW(0x149a, rAX);
	rDX = DGW(0x1fca);
	rAX = DGW(0x1fc8);
	SET_DGW(0x14d0, rDX);
	SET_DGW(0x14ce, rAX);
	rDX = DGW(0x1fd2);
	rAX = DGW(0x1fd0);
	SET_DGW(0x1504, rDX);
	SET_DGW(0x1502, rAX);
	rDX = DGW(0x1fd6);
	rAX = DGW(0x1fd4);
	SET_DGW(0x1538, rDX);
	SET_DGW(0x1536, rAX);
	rDX = DGW(0x1fda);
	rAX = DGW(0x1fd8);
	SET_DGW(0x156c, rDX);
	SET_DGW(0x156a, rAX);
	rDX = DGW(0x1fde);
	rAX = DGW(0x1fdc);
	SET_DGW(0x15a0, rDX);
	SET_DGW(0x159e, rAX);
	rDX = DGW(0x1fe2);
	rAX = DGW(0x1fe0);
	SET_DGW(0x15d4, rDX);
	SET_DGW(0x15d2, rAX);
	rDX = DGW(0x1fe6);
	rAX = DGW(0x1fe4);
	SET_DGW(0x1608, rDX);
	SET_DGW(0x1606, rAX);
	rDX = DGW(0x1fea);
	rAX = DGW(0x1fe8);
	SET_DGW(0x163c, rDX);
	SET_DGW(0x163a, rAX);
	rDX = DGW(0x1fee);
	rAX = DGW(0x1fec);
	SET_DGW(0x1670, rDX);
	SET_DGW(0x166e, rAX);
	rDX = DGW(0x1ff2);
	rAX = DGW(0x1ff0);
	SET_DGW(0x16a4, rDX);
	SET_DGW(0x16a2, rAX);
	rDX = DGW(0x1ff6);
	rAX = DGW(0x1ff4);
	SET_DGW(0x16d8, rDX);
	SET_DGW(0x16d6, rAX);
	rDX = DGW(0x1ffa);
	rAX = DGW(0x1ff8);
	SET_DGW(0x170c, rDX);
	SET_DGW(0x170a, rAX);
	rDX = DGW(0x1ffe);
	rAX = DGW(0x1ffc);
	SET_DGW(0x1740, rDX);
	SET_DGW(0x173e, rAX);
	rDX = DGW(0x2002);
	rAX = DGW(0x2000);
	SET_DGW(0x1774, rDX);
	SET_DGW(0x1772, rAX);
	rDX = DGW(0x2006);
	rAX = DGW(0x2004);
	SET_DGW(0x17a8, rDX);
	SET_DGW(0x17a6, rAX);
	rDX = DGW(0x200a);
	rAX = DGW(0x2008);
	SET_DGW(0x17dc, rDX);
	SET_DGW(0x17da, rAX);
	rDX = DGW(0x2012);
	rAX = DGW(0x2010);
	SET_DGW(0x1810, rDX);
	SET_DGW(0x180e, rAX);
	rDX = DGW(0x1fce);
	rAX = DGW(0x1fcc);
	SET_DGW(0x1844, rDX);
	SET_DGW(0x1842, rAX);
	rDX = DGW(0x2016);
	rAX = DGW(0x2014);
	SET_DGW(0x1878, rDX);
	SET_DGW(0x1876, rAX);
	rDX = DGW(0x201e);
	rAX = DGW(0x201c);
	SET_DGW(0x18ac, rDX);
	SET_DGW(0x18aa, rAX);
	rDX = DGW(0x2022);
	rAX = DGW(0x2020);
	SET_DGW(0x18e0, rDX);
	SET_DGW(0x18de, rAX);
	rDX = DGW(0x2026);
	rAX = DGW(0x2024);
	SET_DGW(0x1914, rDX);
	SET_DGW(0x1912, rAX);
	rDX = DGW(0x202a);
	rAX = DGW(0x2028);
	SET_DGW(0x1948, rDX);
	SET_DGW(0x1946, rAX);
	rDX = DGW(0x202e);
	rAX = DGW(0x202c);
	SET_DGW(0x197c, rDX);
	SET_DGW(0x197a, rAX);
	rDX = DGW(0x2032);
	rAX = DGW(0x2030);
	SET_DGW(0x19b0, rDX);
	SET_DGW(0x19ae, rAX);
	rDX = DGW(0x2036);
	rAX = DGW(0x2034);
	SET_DGW(0x19e4, rDX);
	SET_DGW(0x19e2, rAX);
	rDX = DGW(0x203e);
	rAX = DGW(0x203c);
	SET_DGW(0x1a18, rDX);
	SET_DGW(0x1a16, rAX);
	rDX = DGW(0x2042);
	rAX = DGW(0x2040);
	SET_DGW(0x1a4c, rDX);
	SET_DGW(0x1a4a, rAX);
	rDX = DGW(0x2052);
	rAX = DGW(0x2050);
	SET_DGW(0x1a80, rDX);
	SET_DGW(0x1a7e, rAX);
	rDX = DGW(0x2056);
	rAX = DGW(0x2054);
	SET_DGW(0x1ab4, rDX);
	SET_DGW(0x1ab2, rAX);
	rDX = DGW(0x205a);
	rAX = DGW(0x2058);
	SET_DGW(0x1ae8, rDX);
	SET_DGW(0x1ae6, rAX);
	rDX = DGW(0x2062);
	rAX = DGW(0x2060);
	SET_DGW(0x1b1c, rDX);
	SET_DGW(0x1b1a, rAX);
	rDX = DGW(0x2066);
	rAX = DGW(0x2064);
	SET_DGW(0x1b50, rDX);
	SET_DGW(0x1b4e, rAX);
	rDX = DGW(0x206a);
	rAX = DGW(0x2068);
	SET_DGW(0x1b84, rDX);
	SET_DGW(0x1b82, rAX);
	rBP = pop16();
	IC(194);
	return retf();
}

/* ---- 18b8 (extras): source file extras.cpp: the extra items and their dialog ---- */

/* 18b8:1131: a extras routine (calls through a pointer) */
int rw_extras_1131(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rDI = BPW(0x6);
	STACK_CHECK(7, 0x1144);
	(void)alu_sub(DGW(0x1c18), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_114e;
	IC(1);
	goto L_11cf;
L_114e:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_1170;
	push16(DGW(0xef28));
	les_bx_ds(0xce4c);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_add(rAX, 0x3a, 0, 2, 0x0);
	push16(rAX);
	les_bx_ds(0xce4c);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, 0xfffb, 0, 2, 0x0);
	push16(rAX);
	IC(10);
	goto L_11b0;
L_1170:;
	les_bx_ds(0xce4c);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xff96, 0, 2, 0x0);
	rSI = rAX;
	les_bx_ds(0xce4c);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, 0xff96, 0, 2, 0x0);
	{ (void)alu_sub(rAX, rSI, 0, 2, 0x8); }
	IC(10);
	if (cond(5))
		goto L_119b;
	les_bx_ds(0xce4c);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, 0xff97, 0, 2, 0x0);
	rSI = rAX;
	IC(4);
L_119b:;
	les_bx_ds(DG_CUR_TANK);
	push16(TANK_ES->w_1a);
	les_bx_ds(0xce4c);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_add(rAX, 0x3a, 0, 2, 0x0);
	push16(rAX);
	push16(rSI);
	IC(7);
L_11b0:;
	les_bx_ds(0xce4c);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_add(rAX, 0x31, 0, 2, 0x0);
	push16(rAX);
	les_bx_ds(0xce4c);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, 0xff97, 0, 2, 0x3f);
	push16(rAX);
	IC(9);
	BOX_PTR(0x11cc);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	IC(1);
L_11cf:;
	IC(1);
	goto L_11d1;
L_11d1:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* ---- 1a27 (fall_ui): falling and settling steps with delays ---- */

/* 1a27:000b: a fall_ui routine (calls 00ca, fall_ui_0201, 026b, 0319, 041d, 046c and more; calls through a pointer) */
int rw_fall_ui_000b(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(8, 0x0021);
	{ (void)alu_sub(rSI, BPW(0xa), 0, 2, 0x38); }
	IC(2);
	if (cond(14))
		goto L_002f;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(BPW(0xa)), 2, 0x0);
	{ uint32_t A = SSA(rBP + 0xa); uint32_t r = alu_logic((uint32_t)(rds16(A)) ^ (uint32_t)(rSI), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(BPW(0xa)), 2, 0x0);
	IC(3);
L_002f:;
	{ (void)alu_sub(rDI, BPW(0xc), 0, 2, 0x38); }
	IC(2);
	if (cond(14))
		goto L_003d;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(BPW(0xc)), 2, 0x0);
	{ uint32_t A = SSA(rBP + 0xc); uint32_t r = alu_logic((uint32_t)(rds16(A)) ^ (uint32_t)(rDI), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(BPW(0xc)), 2, 0x0);
	IC(3);
L_003d:;
	rBX = 0x1;
	{ (void)alu_sub(rBX, 0x6, 0, 2, 0x3f); }
	IC(3);
	if (cond(7))
		goto L_00b8;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	IC(2);
	{ uint16_t t = rd16(LIN(sCS, (uint16_t)(rBX + 0xbc)));
	switch (t) {
	case 0x004c:
		goto L_004c;
	case 0x005b:
		goto L_005b;
	case 0x006a:
		goto L_006a;
	case 0x0079:
		goto L_0079;
	case 0x0088:
		goto L_0088;
	case 0x0097:
		goto L_0097;
	case 0x00a6:
		goto L_00a6;
	default: break;
	}
	return jump_any(0x1a27, t); }
L_004c:;
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(rDI);
	push16(rSI);
	IC(7);
	CALL_OWN(0x00ca, 0x0059);
	IC(1);
	goto L_00b3;
L_005b:;
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(rDI);
	push16(rSI);
	IC(7);
	CALL_OWN(0x0201, 0x0068);
	IC(1);
	goto L_00b3;
L_006a:;
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(rDI);
	push16(rSI);
	IC(7);
	CALL_OWN(0x026b, 0x0077);
	IC(1);
	goto L_00b3;
L_0079:;
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(rDI);
	push16(rSI);
	IC(7);
	CALL_OWN(0x0319, 0x0086);
	IC(1);
	goto L_00b3;
L_0088:;
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(rDI);
	push16(rSI);
	IC(7);
	CALL_OWN(0x041d, 0x0095);
	IC(1);
	goto L_00b3;
L_0097:;
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(rDI);
	push16(rSI);
	IC(7);
	CALL_OWN(0x046c, 0x00a4);
	IC(1);
	goto L_00b3;
L_00a6:;
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(rDI);
	push16(rSI);
	IC(7);
	CALL_OWN(0x054a, 0x00b3);
L_00b3:;
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_00b8;
L_00b8:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 1a27:019a: a fall_ui routine (calls through a pointer) */
int rw_fall_ui_019a(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	STACK_CHECK(6, 0x01aa);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	alu_mul1(1, DGW(0x1c66), 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xce50), 0, 2, 0x0);
	rSI = rAX;
	{ (void)alu_sub(rSI, DGW(0xce54), 0, 2, 0x38); }
	IC(7);
	if (cond(14))
		goto L_01c2;
	rSI = DGW(0xce54);
	IC(1);
L_01c2:;
	rAX = BPW(0x8);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	alu_mul1(1, DGW(0x1c66), 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xce52), 0, 2, 0x0);
	rDI = rAX;
	{ (void)alu_sub(rDI, DGW(0xce56), 0, 2, 0x38); }
	IC(7);
	if (cond(14))
		goto L_01da;
	rDI = DGW(0xce56);
	IC(1);
L_01da:;
	push16(DGW(0xef28));
	push16(rDI);
	push16(rSI);
	rAX = DGW(0x1c66);
	alu_mul1(1, BPW(0x8), 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xce52), 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0x1c66);
	alu_mul1(1, BPW(0x6), 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xce50), 0, 2, 0x3f);
	push16(rAX);
	IC(12);
	BOX_PTR(0x01fa);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(5);
	return retf();
}

/* 1a27:0201: a fall_ui routine (calls misc176a_0027) */
int rw_fall_ui_0201(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	STACK_CHECK(6, 0x0211);
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_sub(rAX, BPW(0x6), 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rSI = rAX;
	rAX = BPW(0xc);
	rAX = (uint16_t)alu_sub(rAX, BPW(0x8), 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rDI = rAX;
	rAX = BPW(0x6);
	SET_DGW(0xce50, rAX);
	rAX = BPW(0x8);
	SET_DGW(0xce52, rAX);
	rAX = BPW(0xa);
	SET_DGW(0xce54, rAX);
	rAX = BPW(0xc);
	SET_DGW(0xce56, rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, DGW(0x1c66), 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, DGW(0x1c66), 2))) { IC(20); BAIL_RW(0x0243); }
	rSI = rAX;
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, DGW(0x1c66), 0, 2, 0x1);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, DGW(0x1c66), 2))) { IC(26); BAIL_RW(0x0251); }
	rDI = rAX;
	push16(0x1a27);
	push16(0x19a);
	push16(rDI);
	push16(rSI);
	IC(33);
	CALLF(0x176a, 0x0027, 0x0264);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(5);
	return retf();
}

/* ---- 1b2e (sky_ui): sky drawing helper ---- */

/* 1b2e:0007: a sky_ui routine (calls sky_ui_0059; calls through a pointer) */
int rw_sky_ui_0007(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	STACK_CHECK(6, 0x0017);
	rSI = DGW(0xef40);
	(void)alu_sub(DGW(0x50d8), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0044;
	push16(rSI);
	IC(2);
	goto L_0029;
L_0025:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x3e);
	rAX = rSI;
	push16(rAX);
	IC(3);
L_0029:;
	push16(BPW(0x6));
	IC(2);
	GETPIXEL_PTR(0x0030);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDI = rAX;
	{ (void)alu_sub(rDI, 0x69, 0, 2, 0x1); }
	IC(4);
	if (cond(2)) {
		LOOP(0x0025);
		goto L_0025;
	}
	{ (void)alu_sub(rSI, DGW(0xef38), 0, 2, 0x3f); }
	IC(2);
	if (cond(2))
		goto L_0044;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_0055;
L_0044:;
	push16(BPW(0x8));
	push16(rSI);
	push16(BPW(0x6));
	IC(6);
	CALL_OWN(0x0059, 0x0050);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(2);
	goto L_0055;
L_0055:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 1b2e:0059: a sky_ui routine (calls through a pointer) */
int rw_sky_ui_0059(void)
{
	enter(0x4);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x006a);
	rSI = BPW(0x8);
	IC(2);
	goto L_00f6;
L_0070:;
	push16(rSI);
	push16(BPW(0x6));
	IC(3);
	GETPIXEL_PTR(0x0078);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x4, rAX);
	(void)alu_sub(BPW(-0x4), 0x50, 0, 2, 0x30);
	IC(4);
	if (cond(12))
		goto L_008f;
	(void)alu_sub(BPW(-0x4), 0x68, 0, 2, 0x38);
	IC(2);
	if (cond(15))
		goto L_008f;
	rAX = 0x1;
	IC(2);
	goto L_0091;
L_008f:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_0091:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_00f5;
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	rDI = rAX;
	IC(3);
	goto L_00b9;
L_009c:;
	push16(rDI);
	push16(BPW(0x6));
	IC(3);
	GETPIXEL_PTR(0x00a4);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	(void)alu_sub(BPW(-0x2), 0x50, 0, 2, 0x30);
	IC(4);
	if (cond(12))
		goto L_00b6;
	(void)alu_sub(BPW(-0x2), 0x68, 0, 2, 0x38);
	IC(2);
	if (cond(14))
		goto L_00b8;
L_00b6:;
	IC(1);
	goto L_00bf;
L_00b8:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(1);
L_00b9:;
	{ (void)alu_sub(rDI, DGW(0xef38), 0, 2, 0x3f); }
	IC(2);
	if (cond(6)) {
		LOOP(0x009c);
		goto L_009c;
	}
L_00bf:;
	{ (void)alu_sub(rDI, DGW(0xef38), 0, 2, 0x9); }
	IC(2);
	if (cond(7))
		goto L_00f3;
	(void)alu_sub(BPW(-0x2), 0x69, 0, 2, 0x1);
	IC(2);
	if (cond(2))
		goto L_00f3;
	les_bx_ds(0xce18);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	wr16(LIN(sES, rBX), rSI);
	les_bx_ds(0xce18);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0004)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	wr16(LIN(sES, rBX), rDI);
	rAX = 0x1;
	IC(14);
	goto L_0103;
L_00f3:;
	rSI = rDI;
	IC(1);
L_00f5:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_00f6:;
	{ (void)alu_sub(rSI, DGW(0xef38), 0, 2, 0x3f); }
	IC(2);
	if (cond(3))
		goto L_00ff;
	IC(1);
	LOOP(0x0070);
	goto L_0070;
L_00ff:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_0103;
L_0103:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 1b2e:0107: a sky_ui routine (calls sfx_029f, key_check, sky_point, ground_point, sky_ui_0007, sky_ui_0059; calls through a pointer) */
int rw_sky_ui_0107(void)
{
	enter(0x4);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0118);
	{ uint32_t A = DSA(0x5174); uint32_t r = alu_sub(rd16(A), 0x5, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	{ uint32_t A = DSA(0x5176); uint32_t r = alu_add(rd16(A), 0x5, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = DGW(0x5174);
	{ (void)alu_sub(rAX, DGW(0xef42), 0, 2, 0x30); }
	IC(5);
	if (cond(13))
		goto L_0131;
	rAX = DGW(0xef42);
	SET_DGW(0x5174, rAX);
	IC(2);
L_0131:;
	rAX = DGW(0x5176);
	{ (void)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x38); }
	IC(3);
	if (cond(14))
		goto L_0140;
	rAX = DGW(0xef3c);
	SET_DGW(0x5176, rAX);
	IC(2);
L_0140:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	rSI = DGW(0x5174);
	IC(3);
	goto L_0168;
L_0148:;
	push16(rDI);
	push16(rSI);
	IC(4);
	CALL_OWN(0x0007, 0x014e);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_0167;
	les_bx_ds(0xce18);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0008)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	wr16(LIN(sES, rBX), rSI);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(7);
L_0167:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0168:;
	{ (void)alu_sub(rSI, DGW(0x5176), 0, 2, 0x3f); }
	IC(2);
	if (cond(6)) {
		LOOP(0x0148);
		goto L_0148;
	}
	rAX = DGW(0xef3c);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	SET_DGW(0x5174, rAX);
	SET_DGW(0x5176, 0x0);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x3f);
	IC(6);
	if (cond(5))
		goto L_0183;
	IC(1);
	goto L_02c9;
L_0183:;
	IC(1);
	CALLF(0x173c, 0x029f, 0x0188);
	IC(1);
	goto L_02c2;
L_018b:;
	IC(1);
	CALLF(0x22f6, 0x0220, 0x0190);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_02bb;
L_0195:;
	les_bx_ds(0xce18);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0008)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	SET_BPW(-0x4, rAX);
	les_bx_ds(0xce18);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x1);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_inc(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	push16(rAX);
	push16(BPW(-0x4));
	IC(17);
	CALLF(0x33d2, 0x1519, 0x01c5);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx_ds(0xce18);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0004)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	push16(BPW(-0x4));
	IC(9);
	CALLF(0x234a, 0x0c20, 0x01e1);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_01e6;
L_01e6:;
	les_bx_ds(0xce18);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0004)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x1);
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_inc(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	push16(rAX);
	push16(BPW(-0x4));
	IC(10);
	GETPIXEL_PTR(0x0202);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	(void)alu_sub(BPW(-0x2), 0x50, 0, 2, 0x30);
	IC(4);
	if (cond(12))
		goto L_0214;
	(void)alu_sub(BPW(-0x2), 0x68, 0, 2, 0x38);
	IC(2);
	if (cond(14)) {
		LOOP(0x01e6);
		goto L_01e6;
	}
L_0214:;
	(void)alu_sub(BPW(-0x2), 0x69, 0, 2, 0x9);
	IC(2);
	if (cond(6))
		goto L_0234;
	les_bx_ds(0xce18);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0004)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	{ (void)alu_sub(rAX, DGW(0xef38), 0, 2, 0x38); }
	IC(8);
	if (cond(15))
		goto L_0234;
	IC(1);
	goto L_02ba;
L_0234:;
	push16(rSI);
	les_bx_ds(0xce18);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0004)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	push16(BPW(-0x4));
	IC(10);
	CALL_OWN(0x0059, 0x024d);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_02ba;
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	les_bx_ds(0xce18);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	les_bx_ds(0xce18);
	{ uint32_t A = LIN(sES, rBX); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rDX = rSI;
	rDX = (uint16_t)alu_add(rDX, rDX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	wr16(LIN(sES, rBX), rAX);
	les_bx_ds(0xce18);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0004)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	les_bx_ds(0xce18);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0004)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rDX = rSI;
	rDX = (uint16_t)alu_add(rDX, rDX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	wr16(LIN(sES, rBX), rAX);
	les_bx_ds(0xce18);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0008)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	les_bx_ds(0xce18);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0008)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rDX = rSI;
	rDX = (uint16_t)alu_add(rDX, rDX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	wr16(LIN(sES, rBX), rAX);
	rSI = (uint16_t)alu_dec(rSI, 2, 0x0);
	IC(38);
L_02ba:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_02bb:;
	{ (void)alu_sub(rSI, rDI, 0, 2, 0x1); }
	IC(2);
	if (cond(3))
		goto L_02c2;
	IC(1);
	LOOP(0x0195);
	goto L_0195;
L_02c2:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x3f);
	IC(2);
	if (cond(6))
		goto L_02c9;
	IC(1);
	LOOP(0x018b);
	goto L_018b;
L_02c9:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* ---- 1e1b (firewall): the game's error trap ("### FIREWALL", scorch.dbg) ---- */

/* 1e1b:0043: a firewall routine (calls 03c2) */
int rw_firewall_0043(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0051);
	(void)alu_sub(DGW(0x1d72), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_005d;
	IC(3);
	CALL_OWN(0x03c2, 0x005d);
L_005d:;
	rBP = pop16();
	IC(2);
	return retf();
}

/* ---- 1e5f (fx_misc): effects with delays ---- */

/* 1e5f:0005: a fx_misc routine (calls random; calls through a pointer) */
int rw_fx_misc_0005(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rDI = BPW(0x6);
	STACK_CHECK(7, 0x0018);
	push16(BPW(0x8));
	push16(rDI);
	IC(3);
	GETPIXEL_PTR(0x0020);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = rAX;
	{ (void)alu_sub(rSI, 0x69, 0, 2, 0x30); }
	IC(4);
	if (cond(12))
		goto L_0041;
	{ (void)alu_sub(rSI, 0xc8, 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_0041;
	push16(DGW(0xcf5e));
	push16(BPW(0x8));
	push16(rDI);
	IC(4);
	POINT_PTR(0x003c);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(2);
	goto L_006d;
L_0041:;
	{ (void)alu_sub(rSI, 0x50, 0, 2, 0x30); }
	IC(2);
	if (cond(12))
		goto L_0050;
	{ (void)alu_sub(rSI, 0x68, 0, 2, 0x38); }
	IC(2);
	if (cond(15))
		goto L_0050;
	rAX = 0x1;
	IC(2);
	goto L_0052;
L_0050:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_0052:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_006d;
	a_[0] = 0x5;
	IC(2);
	GAME_STACK(1, 0x005d); rAX = game_random(a_[0]);
	rCX = a_[0];
	rAX = (uint16_t)alu_add(rAX, 0x51, 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(0x8));
	push16(rDI);
	IC(6);
	POINT_PTR(0x006a);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(1);
L_006d:;
	IC(1);
	goto L_006f;
L_006f:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 1e5f:0073: a fx_misc routine (calls through a pointer) */
int rw_fx_misc_0073(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x0082);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_00b9;
L_0086:;
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	alu_mul1(1, DGW(0xdd50), 2, 0x0);
	rBX = 0x6;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(4); BAIL_RW(0x0091); }
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	alu_mul1(1, DGW(0xdd4e), 2, 0x0);
	rBX = 0x6;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(10); BAIL_RW(0x009f); }
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	alu_mul1(1, DGW(0xdd4c), 2, 0x21);
	rBX = 0x6;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(16); BAIL_RW(0x00ad); }
	push16(rAX);
	push16(rSI);
	IC(20);
	CALLF_PTR(0xef08, 0x00b5);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_00b9:;
	{ (void)alu_sub(rSI, 0x5, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0086);
		goto L_0086;
	}
	push16(0x5);
	push16(0x51);
	IC(3);
	CALLF_PTR(0xeefc, 0x00c6);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 1e5f:00cc: a fx_misc routine (calls fx_misc_0073; calls through a pointer) */
int rw_fx_misc_00cc(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x00db);
	IC(2);
	CALL_OWN(0x0073, 0x00df);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_013a;
L_00e3:;
	rAX = (uint16_t)((uint16_t)(rSI + 0x000a));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x000a));
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x2b, 0, 2, 0x3f);
	push16(rAX);
	push16(rSI);
	IC(10);
	CALLF_PTR(0xef08, 0x00f8);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rSI + 0x000a));
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x2b, 0, 2, 0x3f);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x000a));
	push16(rAX);
	IC(14);
	CALLF_PTR(0xef08, 0x0117);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rSI + 0x000a));
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x2b, 0, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x2b, 0, 2, 0x3f);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0014));
	push16(rAX);
	IC(14);
	CALLF_PTR(0xef08, 0x0136);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_013a:;
	{ (void)alu_sub(rSI, 0xa, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x00e3);
		goto L_00e3;
	}
	push16(0x1e);
	push16(0xaa);
	IC(3);
	CALLF_PTR(0xeefc, 0x0148);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 1e5f:0258: a fx_misc routine (calls key_check, random, fx_09ca, speaker_0007, crt_9af6, sky_point and more; calls through a pointer) */
int rw_fx_misc_0258(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0xe);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0269);
	rAX = 0x3e8;
	SET_BPW(-0xc, rAX);
	SET_BPW(-0x8, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	SET_BPW(-0xe, rAX);
	SET_BPW(-0xa, rAX);
	IC(8);
	CALL_OWN(0x00cc, 0x027e);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(2);
	goto L_03a3;
L_0283:;
	IC(1);
	CALLF(0x22f6, 0x0220, 0x0288);
	a_[0] = 0xb;
	IC(2);
	GAME_STACK(1, 0x028f); rAX = game_random(a_[0]);
	rCX = a_[0];
	rAX = (uint16_t)alu_add(rAX, BPW(0x6), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfffb, 0, 2, 0x3f);
	SET_BPW(-0x2, rAX);
	rAX = BPW(0x8);
	SET_BPW(-0x4, rAX);
	a_[0] = 0xa;
	IC(8);
	GAME_STACK(1, 0x02a6); rAX = game_random(a_[0]);
	rCX = a_[0];
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x0);
	SET_BPW(-0x6, rAX);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(5);
	goto L_039a;
L_02b2:;
	SET_DGW(0xcf5e, 0xc7);
	push16(0x1e5f);
	push16(0x5);
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rDX = BPW(-0x4);
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x3f);
	push16(rDX);
	push16(BPW(-0x2));
	IC(14);
	CALLF(0x3d80, 0x09ca, 0x02d8);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(0);
	a_[0] = 0x32;
	IC(4);
	GAME_STACK(1, 0x02e4); rAX = game_random(a_[0]);
	rCX = a_[0];
	push16(rAX);
	IC(3);
	CALLF(0x4681, 0x0007, 0x02eb);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x2, 0, 2, 0x3f); }
	IC(5);
	if (cond(15))
		goto L_02fb;
	IC(1);
	goto L_0383;
L_02fb:;
	SET_DGW(0xcf5e, 0xbd);
	push16(0x1e5f);
	push16(0x5);
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rDX = BPW(-0x4);
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x3f);
	push16(rDX);
	push16(BPW(-0x2));
	IC(15);
	CALLF(0x3d80, 0x09ca, 0x0324);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(0);
	a_[0] = 0x32;
	IC(4);
	GAME_STACK(1, 0x0330); rAX = game_random(a_[0]);
	rCX = a_[0];
	push16(rAX);
	IC(3);
	CALLF(0x4681, 0x0007, 0x0337);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x4, 0, 2, 0x3f); }
	IC(5);
	if (cond(14))
		goto L_0383;
	SET_DGW(0xcf5e, 0xb3);
	push16(0x1e5f);
	push16(0x5);
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfffc, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rDX = BPW(-0x4);
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x3f);
	push16(rDX);
	push16(BPW(-0x2));
	IC(15);
	CALLF(0x3d80, 0x09ca, 0x036d);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(0);
	a_[0] = 0x32;
	IC(4);
	GAME_STACK(1, 0x0379); rAX = game_random(a_[0]);
	rCX = a_[0];
	push16(rAX);
	IC(3);
	CALLF(0x4681, 0x0007, 0x0380);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_0383:;
	a_[0] = 0x5;
	IC(2);
	GAME_STACK(1, 0x038a); rAX = game_random(a_[0]);
	rCX = a_[0];
	rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x3f); wrs16(A, (uint16_t)(r)); }
	push16(0x2);
	IC(5);
	CALLF(0x0110, 0x9af6, 0x0398);
	rCX = pop16();
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_039a:;
	{ (void)alu_sub(rSI, BPW(-0x6), 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_03a2;
	IC(1);
	LOOP(0x02b2);
	goto L_02b2;
L_03a2:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(1);
L_03a3:;
	{ (void)alu_sub(rDI, 0x6, 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_03ab;
	IC(1);
	LOOP(0x0283);
	goto L_0283;
L_03ab:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(2);
	goto L_03dc;
L_03af:;
	push16(0x1e);
	push16(0xaa);
	IC(3);
	CALLF_PTR(0xef04, 0x03b8);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(0x5);
	IC(3);
	CALLF(0x0110, 0x9af6, 0x03c2);
	rCX = pop16();
	IC(2);
	CALLF(0x22f6, 0x0220, 0x03c8);
	push16(0);
	a_[0] = 0x32;
	IC(3);
	GAME_STACK(1, 0x03d1); rAX = game_random(a_[0]);
	rCX = a_[0];
	push16(rAX);
	IC(3);
	CALLF(0x4681, 0x0007, 0x03d8);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(2);
L_03dc:;
	{ (void)alu_sub(rDI, 0x32, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x03af);
		goto L_03af;
	}
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_add(rAX, 0xffd8, 0, 2, 0x0);
	SET_BPW(-0x8, rAX);
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_add(rAX, 0x28, 0, 2, 0x0);
	SET_BPW(-0xa, rAX);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_add(rAX, 0xffd8, 0, 2, 0x0);
	SET_BPW(-0xc, rAX);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_add(rAX, 0x14, 0, 2, 0x0);
	SET_BPW(-0xe, rAX);
	rSI = BPW(-0xc);
	IC(14);
	goto L_0433;
L_040a:;
	rDI = BPW(-0x8);
	IC(2);
	goto L_042d;
L_040f:;
	push16(rSI);
	push16(rDI);
	IC(3);
	GETPIXEL_PTR(0x0415);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x6, rAX);
	(void)alu_sub(BPW(-0x6), 0xaa, 0, 2, 0x3f);
	IC(4);
	if (cond(12))
		goto L_042c;
	push16(rSI);
	push16(rDI);
	IC(3);
	CALLF(0x33d2, 0x1519, 0x0429);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_042c:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(1);
L_042d:;
	{ (void)alu_sub(rDI, BPW(-0xa), 0, 2, 0x3f); }
	IC(2);
	if (cond(14)) {
		LOOP(0x040f);
		goto L_040f;
	}
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0433:;
	{ (void)alu_sub(rSI, BPW(-0xe), 0, 2, 0x3f); }
	IC(2);
	if (cond(14)) {
		LOOP(0x040a);
		goto L_040a;
	}
	IC(1);
	goto L_043a;
L_043a:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* ---- 1ede (fx_beam): effects with sound and delays ---- */

/* 1ede:008b: a fx_beam routine (calls fx_0590, random, crt_a281, sfx_0078, fx_002b, crt_0fc8 and more; floating point) */
int rw_fx_beam_008b(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x12);
	push16(rSI);
	push16(rDI);
	rSI = BPW(0xc);
	STACK_CHECK(6, 0x009f);
	SET_BPW(-0x4, 0x0);
	{ uint32_t A = SSA(rBP + 0xa); uint32_t r = alu_add(rds16(A), 0x6, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(4);
	goto L_00f2;
L_00ac:;
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rSI, 2))) { IC(3); BAIL_RW(0x00b2); }
	rDX = BPW(0xa);
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x0);
	SET_BPW(-0x2, rDX);
	push16(BPW(-0x2));
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x1);
	push16(rAX);
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	push16(rAX);
	push16(rDI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(18);
	CALLF(0x3d80, 0x0590, 0x00d7);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_00f1;
	a_[0] = 0xbb8;
	IC(2);
	GAME_STACK(1, 0x00e9); rAX = game_random(a_[0]);
	rCX = a_[0];
	push16(rAX);
	IC(3);
	CALLF(0x0110, 0xa281, 0x00f0);
	rCX = pop16();
	IC(1);
L_00f1:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(1);
L_00f2:;
	{ (void)alu_sub(rDI, rSI, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x00ac);
		goto L_00ac;
	}
	push16(rSI);
	push16(BPW(0x6));
	IC(3);
	CALLF(0x173c, 0x0078, 0x00ff);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_0189;
L_0105:;
	les_bx(-0x8);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0018)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_0189;
	les_bx(-0x8);
	push16(ESW(0x10));
	les_bx(-0x8);
	push16(ESW(0xe));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(7);
	CALLF(0x3d80, 0x002b, 0x0128);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x1e), 1);
	IC(5);
	CALLF(0x0110, 0x0fc8, 0x0139);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x20);
	x87_fst_m64(SSA(rBP - 0x12), 1);
	SET_BPW(-0xa, rSI);
	x87_fild_m16(SSA(rBP - 0xa));
	x87_op_m64(X87_COMP, SSA(rBP - 0x12));
	x87_fstsw_m(SSA(rBP - 0xa));
	rAX = BPW(-0xa);
	exec_sahf();
	IC(11);
	if (cond(6))
		goto L_0189;
	push16(0x1);
	SET_BPW(-0xa, rSI);
	x87_fild_m16(SSA(rBP - 0xa));
	x87_op_m64(X87_SUB, SSA(rBP - 0x12));
	x87_op_m32(X87_MUL, DSA(0x1f80));
	SET_BPW(-0xa, rSI);
	x87_fild_m16(SSA(rBP - 0xa));
	x87_reg(6, 0xf9);
	IC(9);
	GAME_STACK_PUSHED(0x017a); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	push16(BPW(-0x6));
	push16(BPW(-0x8));
	IC(4);
	CALLF(0x3a22, 0x04b2, 0x0186);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(1);
L_0189:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(7);
	CALLF(0x2b26, 0x1606, 0x0198);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_01a2;
	IC(1);
	LOOP(0x0105);
	goto L_0105;
L_01a2:;
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_01ae;
	IC(1);
	CALLF(0x4681, 0x0168, 0x01ae);
L_01ae:;
	IC(1);
	goto L_01b0;
L_01b0:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 1ede:01b4: a fx_beam routine (calls random, gfx_467b_0005, gfx_state_028f, ftol, crt_9af6, fx_09ca and more; floating point; calls through a pointer) */
int rw_fx_beam_01b4(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x42);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x01c5);
	a_[0] = 0x6;
	IC(2);
	GAME_STACK(1, 0x01cc); rAX = game_random(a_[0]);
	rCX = a_[0];
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	SET_BPW(-0x4, rAX);
	push16(0x3f);
	push16(0x1e);
	push16(0x1e);
	push16(0xfe);
	IC(8);
	CALLF(0x467b, 0x0005, 0x01e1);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(3);
	goto L_02f1;
L_01e9:;
	(void)alu_sub(BPW(0xa), 0xffff, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_0221;
	rAX = DGW(0xef3c);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xef42), 0, 2, 0x3f);
	a_[0] = rAX;
	IC(4);
	GAME_STACK(1, 0x01fc); rAX = game_random(a_[0]);
	rCX = a_[0];
	rAX = (uint16_t)alu_add(rAX, DGW(0xef42), 0, 2, 0x0);
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rDX = (uint16_t)((uint16_t)(rBP + 0xffd2));
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	wrs16(LIN(sSS, rBX), rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd4));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = DGW(0xef38);
	wrs16(LIN(sSS, rBX), rAX);
	IC(14);
	goto L_02dc;
L_0221:;
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	a_[0] = rAX;
	IC(4);
	GAME_STACK(1, 0x022c); rAX = game_random(a_[0]);
	rCX = a_[0];
	rAX = (uint16_t)alu_sub(rAX, BPW(0xa), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(0x6), 0, 2, 0x0);
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rDX = (uint16_t)((uint16_t)(rBP + 0xffd2));
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	wrs16(LIN(sSS, rBX), rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd4));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = DGW(0xef38);
	wrs16(LIN(sSS, rBX), rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd2));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rds16(LIN(sSS, rBX)));
	{ (void)alu_sub(rAX, DGW(0xef42), 0, 2, 0x30); }
	IC(21);
	if (cond(13))
		goto L_0273;
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd2));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = DGW(0xef42);
	wrs16(LIN(sSS, rBX), rAX);
	IC(6);
L_0273:;
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd2));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rds16(LIN(sSS, rBX)));
	{ (void)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x38); }
	IC(7);
	if (cond(14))
		goto L_0296;
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd2));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = DGW(0xef3c);
	wrs16(LIN(sSS, rBX), rAX);
	IC(6);
L_0296:;
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd4));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rds16(LIN(sSS, rBX)));
	{ (void)alu_sub(rAX, DGW(0xef40), 0, 2, 0x30); }
	IC(7);
	if (cond(13))
		goto L_02b9;
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd4));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = DGW(0xef40);
	wrs16(LIN(sSS, rBX), rAX);
	IC(6);
L_02b9:;
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd4));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rds16(LIN(sSS, rBX)));
	{ (void)alu_sub(rAX, DGW(0xef38), 0, 2, 0x38); }
	IC(7);
	if (cond(14))
		goto L_02dc;
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd4));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = DGW(0xef38);
	wrs16(LIN(sSS, rBX), rAX);
	IC(6);
L_02dc:;
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xcf66)), rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xcf64)), rAX);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(8);
L_02f1:;
	{ (void)alu_sub(rSI, BPW(-0x4), 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_02f9;
	IC(1);
	LOOP(0x01e9);
	goto L_01e9;
L_02f9:;
	SET_DGW(0xcf8e, 0x0);
	SET_BPW(-0x2, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(4);
	goto L_03b5;
L_0309:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(2);
	goto L_0352;
L_030d:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1f66))));
	alu_mul1(1, rDI, 2, 0x0);
	rBX = 0x5;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(6); BAIL_RW(0x031c); }
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1f64))));
	alu_mul1(1, rDI, 2, 0x0);
	rBX = 0x5;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(14); BAIL_RW(0x032e); }
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1f62))));
	alu_mul1(1, rDI, 2, 0x1);
	rBX = 0x5;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(22); BAIL_RW(0x0340); }
	push16(rAX);
	rAX = BPW(-0x2);
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_inc(rds16(A), 2, 0x3e); wrs16(A, (uint16_t)(r)); }
	push16(rAX);
	IC(28);
	CALLF_PTR(0xef08, 0x034e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(2);
L_0352:;
	{ (void)alu_sub(rDI, 0x6, 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x030d);
		goto L_030d;
	}
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(2);
	goto L_03af;
L_035b:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1f66))));
	rDX = 0x5;
	rDX = (uint16_t)alu_sub(rDX, rDI, 0, 2, 0x0);
	alu_mul1(1, rDX, 2, 0x0);
	rBX = 0x5;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(8); BAIL_RW(0x036f); }
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1f64))));
	rDX = 0x5;
	rDX = (uint16_t)alu_sub(rDX, rDI, 0, 2, 0x0);
	alu_mul1(1, rDX, 2, 0x0);
	rBX = 0x5;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(18); BAIL_RW(0x0386); }
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1f62))));
	rDX = 0x5;
	rDX = (uint16_t)alu_sub(rDX, rDI, 0, 2, 0x0);
	alu_mul1(1, rDX, 2, 0x1);
	rBX = 0x5;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(28); BAIL_RW(0x039d); }
	push16(rAX);
	rAX = BPW(-0x2);
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_inc(rds16(A), 2, 0x3e); wrs16(A, (uint16_t)(r)); }
	push16(rAX);
	IC(34);
	CALLF_PTR(0xef08, 0x03ab);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(2);
L_03af:;
	{ (void)alu_sub(rDI, 0x6, 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x035b);
		goto L_035b;
	}
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_03b5:;
	{ (void)alu_sub(rSI, 0x5, 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_03bd;
	IC(1);
	LOOP(0x0309);
	goto L_0309;
L_03bd:;
	push16(0x3c);
	push16(0xaa);
	IC(3);
	CALLF_PTR(0xef04, 0x03c6);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(0x14);
	push16(0xaa);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(7);
	CALL_OWN(0x008b, 0x03d8);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(3);
	goto L_04c8;
L_03e0:;
	push16(0xfe);
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x03e8);
	rCX = pop16();
	SET_DGW(0xcf8c, rSI);
	push16(DGW(0xef40));
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd2));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rds16(LIN(sSS, rBX)));
	rAX = (uint16_t)alu_add(rAX, BPW(0x6), 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd4));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	push16((uint16_t)(rds16(LIN(sSS, rBX))));
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd2));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	push16((uint16_t)(rds16(LIN(sSS, rBX))));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(26);
	CALL_OWN(0x05df, 0x0429);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	a_[0] = 0xa;
	IC(3);
	GAME_STACK(1, 0x0433); rAX = game_random(a_[0]);
	rCX = a_[0];
	rAX = (uint16_t)alu_add(rAX, 0xf, 0, 2, 0x3f);
	SET_BPW(-0x6, rAX);
	x87_fild_m16(SSA(rBP - 0x6));
	x87_op_m64(X87_MUL, DSA(0x50da));
	IC(6);
	GAME_STACK_PUSHED(0x0448); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rDX = (uint16_t)((uint16_t)(rBP + 0xffbe));
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	wrs16(LIN(sSS, rBX), rAX);
	rAX = rSI;
	rBX = 0x5;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(8); BAIL_RW(0x045a); }
	rDX = (uint16_t)alu_imul(rDX, 0xc, 2, 0x0);
	rDX = (uint16_t)alu_add(rDX, 0xaa, 0, 2, 0x0);
	SET_BPW(-0x2, rDX);
	rBX = DGW(0xcf8c);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xcf66)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(16);
	if (cond(5))
		goto L_049f;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffbe));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	push16((uint16_t)(rds16(LIN(sSS, rBX))));
	push16(BPW(-0x2));
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd4));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	push16((uint16_t)(rds16(LIN(sSS, rBX))));
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd2));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	push16((uint16_t)(rds16(LIN(sSS, rBX))));
	IC(17);
	goto L_04c0;
L_049f:;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffbe));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	push16((uint16_t)(rds16(LIN(sSS, rBX))));
	push16(BPW(-0x2));
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcf66)))));
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcf64)))));
	IC(12);
L_04c0:;
	IC(2);
	CALL_OWN(0x008b, 0x04c4);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_04c8:;
	{ (void)alu_sub(rSI, BPW(-0x4), 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_04d0;
	IC(1);
	LOOP(0x03e0);
	goto L_03e0;
L_04d0:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_04e9;
L_04d4:;
	push16(0x3c);
	push16(0xaa);
	IC(3);
	CALLF_PTR(0xef04, 0x04dd);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(0x8);
	IC(3);
	CALLF(0x0110, 0x9af6, 0x04e7);
	rCX = pop16();
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_04e9:;
	{ (void)alu_sub(rSI, 0x50, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x04d4);
		goto L_04d4;
	}
	push16(0x78);
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x04f5);
	rCX = pop16();
	SET_DGW(0xcf8e, 0x1);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(4);
	goto L_0550;
L_0500:;
	SET_DGW(0xcf8c, rSI);
	push16(DGW(0xef40));
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd2));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rds16(LIN(sSS, rBX)));
	rAX = (uint16_t)alu_add(rAX, BPW(0x6), 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd4));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	push16((uint16_t)(rds16(LIN(sSS, rBX))));
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd2));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	push16((uint16_t)(rds16(LIN(sSS, rBX))));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(25);
	CALL_OWN(0x05df, 0x0540);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(0x3c);
	push16(0xaa);
	IC(4);
	CALLF_PTR(0xef04, 0x054c);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_0550:;
	{ (void)alu_sub(rSI, BPW(-0x4), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0500);
		goto L_0500;
	}
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_05c0;
L_0559:;
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xcf66)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_0593;
	push16(0x33d2);
	push16(0x1519);
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffbe));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	push16((uint16_t)(rds16(LIN(sSS, rBX))));
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd4));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	push16((uint16_t)(rds16(LIN(sSS, rBX))));
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd2));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	push16((uint16_t)(rds16(LIN(sSS, rBX))));
	IC(18);
	goto L_05b7;
L_0593:;
	push16(0x33d2);
	push16(0x1519);
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffbe));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	push16((uint16_t)(rds16(LIN(sSS, rBX))));
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcf66)))));
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcf64)))));
	IC(13);
L_05b7:;
	IC(1);
	CALLF(0x3d80, 0x09ca, 0x05bc);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_05c0:;
	{ (void)alu_sub(rSI, BPW(-0x4), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0559);
		goto L_0559;
	}
	push16(0x1);
	push16(DGW(0x1276));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALLF(0x3e2e, 0x015a, 0x05d6);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_05db;
L_05db:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 1ede:05df: a fx_beam routine (calls crt_19ea, lxlsh, crt_a281, sky_point, lxrsh; calls through a pointer) */
int rw_fx_beam_05df(void)
{
	enter(0x2a);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x05f0);
	SET_BPW(-0x4, 0xffff);
	SET_BPW(-0x6, 0xffff);
	SET_BPW(-0xe, 0x324);
	SET_BPW(-0x10, 0xa);
	SET_BPW(-0x2a, 0x3e8);
	rAX = BPW(0xe);
	rAX = (uint16_t)alu_sub(rAX, BPW(0xa), 0, 2, 0x0);
	SET_BPW(-0x12, rAX);
	SET_BPW(-0x14, 0x0);
	rAX = BPW(0x10);
	rAX = (uint16_t)alu_sub(rAX, BPW(0xc), 0, 2, 0x0);
	SET_BPW(-0x16, rAX);
	SET_BPW(-0x18, 0x0);
	rAX = BPW(0xe);
	rAX = (uint16_t)alu_sub(rAX, BPW(0x6), 0, 2, 0x0);
	SET_BPW(-0x1a, rAX);
	SET_BPW(-0x1c, 0x0);
	rAX = BPW(0x10);
	rAX = (uint16_t)alu_sub(rAX, BPW(0x8), 0, 2, 0x0);
	SET_BPW(-0x1e, rAX);
	SET_BPW(-0x20, 0x0);
	rAX = BPW(0x6);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rDX = (uint16_t)alu_sub(rDX, BPW(-0x14), 0, 2, 0x1);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x12), cpu.cf, 2, 0x0);
	SET_BPW(-0x22, rAX);
	SET_BPW(-0x24, rDX);
	rAX = BPW(0x8);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rDX = (uint16_t)alu_sub(rDX, BPW(-0x18), 0, 2, 0x1);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x16), cpu.cf, 2, 0x3f);
	SET_BPW(-0x26, rAX);
	SET_BPW(-0x28, rDX);
	push16(BPW(-0x12));
	push16(BPW(-0x14));
	IC(36);
	CALLF(0x0110, 0x19ea, 0x066e);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(rAX);
	push16(rDX);
	push16(BPW(-0x1a));
	push16(BPW(-0x1c));
	IC(6);
	CALLF(0x0110, 0x19ea, 0x067e);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rBX = pop16();
	rCX = pop16();
	rCX = (uint16_t)alu_add(rCX, rAX, 0, 2, 0x1);
	rBX = (uint16_t)alu_add(rBX, rDX, cpu.cf, 2, 0x3f);
	SET_BPW(-0x8, rBX);
	push16(BPW(-0x16));
	push16(BPW(-0x18));
	IC(9);
	CALLF(0x0110, 0x19ea, 0x0695);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(rAX);
	push16(rDX);
	push16(BPW(-0x1e));
	push16(BPW(-0x20));
	IC(6);
	CALLF(0x0110, 0x19ea, 0x06a5);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rBX = pop16();
	rCX = pop16();
	rCX = (uint16_t)alu_add(rCX, rAX, 0, 2, 0x1);
	rBX = (uint16_t)alu_add(rBX, rDX, cpu.cf, 2, 0x0);
	SET_BPW(-0xa, rBX);
	rAX = BPW(-0x8);
	rAX = (uint16_t)alu_add(rAX, BPW(-0xa), 0, 2, 0x0);
	SET_BPW(-0xc, rAX);
	IC(10);
	goto L_06ca;
L_06bc:;
	rAX = BPW(-0xe);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	SET_BPW(-0xe, rAX);
	{ uint32_t A = SSA(rBP - 0x10); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(6);
L_06ca:;
	rAX = BPW(-0xe);
	{ (void)alu_sub(rAX, BPW(-0xc), 0, 2, 0x3f); }
	IC(3);
	if (cond(15)) {
		LOOP(0x06bc);
		goto L_06bc;
	}
	rDX = 0x1;
	rAX = 0x9220;
	rCL = (uint8_t)(rds8(SSA(rBP - 0x10)));
	IC(4);
	CALLF(0x0110, 0x18c4, 0x06e0);
	SET_BPW(-0x2, rDX);
	IC(2);
	goto L_0814;
L_06e6:;
	(void)alu_sub(DGW(0xcf8e), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_0702;
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0702;
	push16(BPW(-0x2a));
	IC(2);
	CALLF(0x0110, 0xa281, 0x06fc);
	rCX = pop16();
	{ uint32_t A = SSA(rBP - 0x2a); uint32_t r = alu_add(rds16(A), 0xc8, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(2);
L_0702:;
	rDX = BPW(-0x22);
	rAX = BPW(-0x24);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x14), 0, 2, 0x1);
	rDX = (uint16_t)alu_add(rDX, BPW(-0x12), cpu.cf, 2, 0x0);
	rDI = rDX;
	rDX = BPW(-0x26);
	rAX = BPW(-0x28);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x18), 0, 2, 0x1);
	rDX = (uint16_t)alu_add(rDX, BPW(-0x16), cpu.cf, 2, 0x0);
	rSI = rDX;
	{ (void)alu_sub(rDI, BPW(-0x4), 0, 2, 0x3f); }
	IC(12);
	if (cond(5))
		goto L_072b;
	{ (void)alu_sub(rSI, BPW(-0x6), 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_072b;
	IC(1);
	goto L_07bb;
L_072b:;
	push16(rSI);
	push16(rDI);
	IC(3);
	GETPIXEL_PTR(0x0731);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x69, 0, 2, 0x1); }
	IC(3);
	if (cond(2))
		goto L_0751;
	{ (void)alu_sub(rSI, DGW(0xef40), 0, 2, 0x38); }
	IC(2);
	if (cond(14))
		goto L_0751;
	{ (void)alu_sub(rSI, DGW(0xef38), 0, 2, 0x38); }
	IC(2);
	if (cond(15))
		goto L_0751;
	{ (void)alu_sub(rDI, DGW(0xef42), 0, 2, 0x38); }
	IC(2);
	if (cond(14))
		goto L_0751;
	{ (void)alu_sub(rDI, DGW(0xef3c), 0, 2, 0x30); }
	IC(2);
	if (cond(12))
		goto L_077e;
L_0751:;
	rBX = DGW(0xcf8c);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xcf64)), rDI);
	rBX = DGW(0xcf8c);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xcf66)), rSI);
	{ (void)alu_sub(rSI, DGW(0xef38), 0, 2, 0x3f); }
	IC(8);
	if (cond(14))
		goto L_077b;
	rBX = DGW(0xcf8c);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x3f);
	rAX = DGW(0xef38);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xcf66)), rAX);
	IC(4);
L_077b:;
	IC(1);
	goto L_081d;
L_077e:;
	rBX = DGW(0xcf8c);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xcf64)); (void)alu_sub(rd16(A), rDI, 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_079b;
	rBX = DGW(0xcf8c);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xcf66)); (void)alu_sub(rd16(A), rSI, 0, 2, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_079b;
	IC(1);
	goto L_081d;
L_079b:;
	(void)alu_sub(DGW(0x6e2a), 0x78, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_07ae;
	push16(rSI);
	push16(rDI);
	IC(3);
	CALLF(0x33d2, 0x1519, 0x07a9);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_07bb;
L_07ae:;
	push16(DGW(0x6e2a));
	push16(rSI);
	push16(rDI);
	IC(4);
	POINT_PTR(0x07b8);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(1);
L_07bb:;
	SET_BPW(-0x4, rDI);
	SET_BPW(-0x6, rSI);
	rDX = BPW(-0x12);
	rAX = BPW(-0x14);
	rCL = (uint8_t)(rds8(SSA(rBP - 0x10)));
	IC(6);
	GAME_STACK_PUSHED(0x07cf); { uint32_t v_ = game_lsar((uint32_t)rDX << 16 | rAX, rCL); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	{ uint32_t A = SSA(rBP - 0x1c); uint32_t r = alu_sub(rds16(A), rAX, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x1a); uint32_t r = alu_sub(rds16(A), rDX, cpu.cf, 2, 0x3f); wrs16(A, (uint16_t)(r)); }
	rDX = BPW(-0x16);
	rAX = BPW(-0x18);
	rCL = (uint8_t)(rds8(SSA(rBP - 0x10)));
	IC(6);
	GAME_STACK_PUSHED(0x07e3); { uint32_t v_ = game_lsar((uint32_t)rDX << 16 | rAX, rCL); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	{ uint32_t A = SSA(rBP - 0x20); uint32_t r = alu_sub(rds16(A), rAX, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x1e); uint32_t r = alu_sub(rds16(A), rDX, cpu.cf, 2, 0x3f); wrs16(A, (uint16_t)(r)); }
	rDX = BPW(-0x1a);
	rAX = BPW(-0x1c);
	rCL = (uint8_t)(rds8(SSA(rBP - 0x10)));
	IC(6);
	GAME_STACK_PUSHED(0x07f7); { uint32_t v_ = game_lsar((uint32_t)rDX << 16 | rAX, rCL); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	{ uint32_t A = SSA(rBP - 0x14); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x12); uint32_t r = alu_add(rds16(A), rDX, cpu.cf, 2, 0x3f); wrs16(A, (uint16_t)(r)); }
	rDX = BPW(-0x1e);
	rAX = BPW(-0x20);
	rCL = (uint8_t)(rds8(SSA(rBP - 0x10)));
	IC(6);
	GAME_STACK_PUSHED(0x080b); { uint32_t v_ = game_lsar((uint32_t)rDX << 16 | rAX, rCL); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	{ uint32_t A = SSA(rBP - 0x18); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x16); uint32_t r = alu_add(rds16(A), rDX, cpu.cf, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(3);
L_0814:;
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(12))
		goto L_081d;
	IC(1);
	LOOP(0x06e6);
	goto L_06e6;
L_081d:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* ---- 1f60 (physics): floating point movement (26% floating point) ---- */

/* 1f60:05e9: a physics routine (calls sin, cos, crt_04dc, crt_0fc8, crt_1254, lxmul and more; floating point) */
int rw_physics_05e9(void)
{
	enter(0x64);
	push16(rSI);
	push16(rDI);
	rSI = BPW(0xe);
	STACK_CHECK(6, 0x05fd);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0032)); (void)alu_sub(rd16(A), 0x5a, 0, 2, 0x30); }
	IC(3);
	if (cond(13))
		goto L_060c;
	rDI = 0x1;
	IC(2);
	goto L_0623;
L_060c:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0032)); (void)alu_sub(rd16(A), 0x5a, 0, 2, 0x38); }
	IC(3);
	if (cond(14))
		goto L_061b;
	rDI = 0xffff;
	IC(2);
	goto L_0623;
L_061b:;
	les_bx(0x6);
	rDI = ESW(0x94);
	IC(2);
L_0623:;
	rAX = DGW(DG_WIND);
	SET_BPW(-0x64, rAX);
	x87_fild_m16(SSA(rBP - 0x64));
	x87_op_m32(X87_DIV, DSA(0x3208));
	x87_fst_m64(SSA(rBP - 0x50), 1);
	x87_fld_m64(DSA(0x512a));
	x87_fst_m64(SSA(rBP - 0x48), 1);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0032)); (void)alu_sub(rd16(A), 0x5a, 0, 2, 0x38); }
	IC(11);
	if (cond(15))
		goto L_0654;
	les_bx(0x6);
	rAX = ESW(0x32);
	IC(3);
	goto L_065e;
L_0654:;
	les_bx(0x6);
	rAX = 0xb4;
	rAX = (uint16_t)alu_sub(rAX, ESW(0x32), 0, 2, 0x0);
	IC(3);
L_065e:;
	SET_BPW(-0x64, rAX);
	x87_fild_m16(SSA(rBP - 0x64));
	x87_op_m64(X87_MUL, DSA(0x320c));
	x87_fst_m64(SSA(rBP - 0x18), 1);
	x87_fld_m64(SSA(rBP - 0x18));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x70), 1);
	IC(10);
	CALLF(0x0110, 0x1204, 0x0682);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	les_bx(0x6);
	rAX = ESW(0x2);
	SET_BPW(-0x64, rAX);
	x87_fild_m16(SSA(rBP - 0x64));
	x87_reg(6, 0xc9);
	les_bx(0x6);
	rAX = ESW(0x10);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x6), 0, 2, 0x0);
	SET_BPW(-0x64, rAX);
	x87_fild_m16(SSA(rBP - 0x64));
	x87_reg(6, 0xe1);
	x87_fst_m64(SSA(rBP - 0x38), 1);
	les_bx(0x6);
	rAX = ESW(0x32);
	SET_BPW(-0x64, rAX);
	x87_fild_m16(SSA(rBP - 0x64));
	x87_op_m64(X87_MUL, DSA(0x320c));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x70), 1);
	IC(24);
	CALLF(0x0110, 0x13d1, 0x06d5);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	les_bx(0x6);
	rAX = ESW(0x2);
	SET_BPW(-0x64, rAX);
	x87_fild_m16(SSA(rBP - 0x64));
	x87_reg(6, 0xc9);
	les_bx(0x6);
	rAX = ESW(0xe);
	les_bx(0x6);
	push16(rAX);
	rAX = ESW(0x4);
	alu_mul1(1, rDI, 2, 0x0);
	rDX = pop16();
	rDX = (uint16_t)alu_add(rDX, rAX, 0, 2, 0x0);
	SET_BPW(-0x64, rDX);
	x87_fild_m16(SSA(rBP - 0x64));
	x87_reg(6, 0xc1);
	x87_fst_m64(SSA(rBP - 0x30), 1);
	rAX = BPW(0xa);
	SET_BPW(-0x64, rAX);
	x87_fild_m16(SSA(rBP - 0x64));
	x87_op_m64(X87_SUB, SSA(rBP - 0x30));
	x87_fst_m64(SSA(rBP - 0x8), 1);
	x87_fld_m64(SSA(rBP - 0x8));
	x87_reg(1, 0xee);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x64));
	rAX = BPW(-0x64);
	exec_sahf();
	IC(32);
	if (cond(6))
		goto L_0751;
	x87_fld_m64(DSA(0x3200));
	x87_op_m64(X87_MUL, SSA(rBP - 0x8));
	x87_fst_m64(SSA(rBP - 0x8), 1);
	x87_fld_m64(DSA(0x3200));
	x87_op_m64(X87_MUL, SSA(rBP - 0x50));
	x87_fst_m64(SSA(rBP - 0x50), 1);
	IC(7);
L_0751:;
	rAX = BPW(0xc);
	SET_BPW(-0x64, rAX);
	x87_fild_m16(SSA(rBP - 0x64));
	x87_op_m64(X87_SUBR, SSA(rBP - 0x38));
	x87_fst_m64(SSA(rBP - 0x10), 1);
	x87_fld_m64(DSA(0x6e5a));
	x87_op_m64(X87_DIVR, SSA(rBP - 0x8));
	x87_fst_m64(SSA(rBP - 0x8), 1);
	x87_fld_m64(SSA(rBP - 0x50));
	x87_reg(1, 0xee);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x64));
	rAX = BPW(-0x64);
	exec_sahf();
	IC(16);
	if (cond(5))
		goto L_0789;
	IC(1);
	goto L_0878;
L_0789:;
	x87_fld_m64(SSA(rBP - 0x8));
	x87_reg(1, 0xee);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x64));
	rAX = BPW(-0x64);
	exec_sahf();
	IC(8);
	if (cond(5))
		goto L_07a2;
	IC(1);
	goto L_0878;
L_07a2:;
	x87_fld_m64(SSA(rBP - 0x50));
	x87_op_m64(X87_DIV, SSA(rBP - 0x48));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x70), 1);
	IC(6);
	CALLF(0x0110, 0x04dc, 0x07b8);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x20), 1);
	x87_fld_m64(SSA(rBP - 0x10));
	x87_op_m64(X87_DIV, SSA(rBP - 0x8));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x70), 1);
	IC(8);
	CALLF(0x0110, 0x04dc, 0x07d5);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	x87_op_m64(X87_SUB, SSA(rBP - 0x20));
	x87_fst_m64(SSA(rBP - 0x60), 1);
	x87_fld_m64(SSA(rBP - 0x8));
	x87_op_m64(X87_MUL, SSA(rBP - 0x8));
	x87_fld_m64(SSA(rBP - 0x10));
	x87_op_m64(X87_MUL, SSA(rBP - 0x10));
	x87_reg(6, 0xc1);
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x70), 1);
	IC(12);
	CALLF(0x0110, 0x0fc8, 0x0801);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x58), 1);
	x87_fld_m64(SSA(rBP - 0x48));
	x87_op_m64(X87_MUL, SSA(rBP - 0x48));
	x87_fld_m64(SSA(rBP - 0x50));
	x87_op_m64(X87_MUL, SSA(rBP - 0x50));
	x87_reg(6, 0xc1);
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x70), 1);
	IC(11);
	CALLF(0x0110, 0x0fc8, 0x0829);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x48), 1);
	x87_fld_m64(SSA(rBP - 0x18));
	x87_op_m64(X87_SUB, SSA(rBP - 0x20));
	x87_fst_m64(SSA(rBP - 0x18), 1);
	x87_fld_m64(SSA(rBP - 0x60));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x70), 1);
	IC(10);
	CALLF(0x0110, 0x13d1, 0x084e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	x87_op_m64(X87_MUL, SSA(rBP - 0x58));
	x87_fst_m64(SSA(rBP - 0x8), 1);
	x87_fld_m64(SSA(rBP - 0x60));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x70), 1);
	IC(8);
	CALLF(0x0110, 0x1204, 0x086b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	x87_op_m64(X87_MUL, SSA(rBP - 0x58));
	x87_fst_m64(SSA(rBP - 0x10), 1);
	IC(4);
L_0878:;
	x87_fld_m64(SSA(rBP - 0x18));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x70), 1);
	IC(5);
	CALLF(0x0110, 0x13d1, 0x088a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x28), 1);
	x87_fld_m64(SSA(rBP - 0x28));
	x87_op_m64(X87_MUL, SSA(rBP - 0x28));
	x87_fst_m64(SSA(rBP - 0x28), 1);
	x87_fld_m64(SSA(rBP - 0x18));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x70), 1);
	IC(10);
	CALLF(0x0110, 0x1254, 0x08af);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	x87_op_m64(X87_MUL, SSA(rBP - 0x8));
	x87_op_m64(X87_SUB, SSA(rBP - 0x10));
	x87_fld_m32(DSA(0x3214));
	x87_op_m64(X87_MUL, SSA(rBP - 0x28));
	x87_reg(6, 0xc9);
	x87_fst_m64(SSA(rBP - 0x58), 1);
	x87_fld_m64(SSA(rBP - 0x58));
	x87_reg(1, 0xee);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x64));
	rAX = BPW(-0x64);
	exec_sahf();
	IC(15);
	if (cond(5))
		goto L_08f4;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_08ee;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0032)); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(3);
	LOOP(0x0623);
	goto L_0623;
L_08ee:;
	rAX = 0xfffe;
	IC(2);
	goto L_0998;
L_08f4:;
	x87_fld_m64(SSA(rBP - 0x48));
	x87_op_m64(X87_MUL, SSA(rBP - 0x8));
	x87_op_m64(X87_MUL, SSA(rBP - 0x8));
	x87_op_m64(X87_DIV, SSA(rBP - 0x58));
	x87_fst_m64(SSA(rBP - 0x40), 1);
	x87_fld_m64(SSA(rBP - 0x40));
	x87_reg(1, 0xee);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x64));
	rAX = BPW(-0x64);
	exec_sahf();
	IC(13);
	if (cond(6))
		goto L_0933;
	x87_fld_m64(DSA(0x3200));
	x87_op_m64(X87_MUL, SSA(rBP - 0x40));
	x87_fst_m64(SSA(rBP - 0x40), 1);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x3f);
	IC(6);
	if (cond(4))
		goto L_0933;
	IC(1);
	goto L_0988;
L_0933:;
	x87_fld_m64(SSA(rBP - 0x40));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x70), 1);
	IC(5);
	CALLF(0x0110, 0x0fc8, 0x0945);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	x87_op_m32(X87_MUL, DSA(0x3218));
	x87_fst_m64(SSA(rBP - 0x40), 1);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x3f);
	IC(6);
	if (cond(4))
		goto L_098d;
	les_bx(0x6);
	rCX = ESW(0xa4);
	rBX = ESW(0xa2);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x3f);
	rAX = 0xa;
	IC(6);
	CALLF(0x0110, 0x17a6, 0x096e);
	SET_BPW(-0x64, rAX);
	SET_BPW(-0x62, rDX);
	x87_fild_m32(SSA(rBP - 0x64));
	x87_op_m64(X87_COMP, SSA(rBP - 0x40));
	x87_fstsw_m(SSA(rBP - 0x64));
	rAX = BPW(-0x64);
	exec_sahf();
	IC(9);
	if (cond(3))
		goto L_098d;
L_0988:;
	rAX = 0xffff;
	IC(2);
	goto L_0998;
L_098d:;
	x87_fld_m64(SSA(rBP - 0x40));
	IC(2);
	CALLF(0x0110, 0x14df, 0x0996);
	IC(1);
	goto L_0998;
L_0998:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* ---- 2081 (icons): source file icons.cpp: weapon icons ---- */

/* 2081:0000: a icons routine (calls through a pointer) */
int rw_icons_0000(void)
{
	enter(0x8);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0011);
	rAX = BPW(0xa);
	{ uint32_t A = SSA(rBP + 0x6); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	SET_BPW(-0x2, 0x0);
	rSI = BPW(0x6);
	rAX = BPW(0x8);
	rAX = (uint16_t)alu_add(rAX, BPW(0xc), 0, 2, 0x0);
	rDI = rAX;
	rDX = BPW(0x12);
	rAX = BPW(0x10);
	SET_BPW(-0x4, rDX);
	SET_BPW(-0x6, rAX);
	IC(12);
	goto L_00b2;
L_0035:;
	(void)alu_sub(BPW(0x16), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_0054;
	les_bx(-0x6);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(5);
	if (cond(14))
		goto L_0052;
	push16(BPW(0x14));
	push16(rDI);
	push16(rSI);
	IC(4);
	POINT_PTR(0x004f);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_0052:;
	IC(1);
	goto L_009a;
L_0054:;
	(void)alu_sub(BPW(0x14), 0x0, 0, 2, 0x30);
	IC(2);
	if (cond(12))
		goto L_0084;
	les_bx(-0x6);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd8(A), 0x0, 0, 1, 0x8); }
	IC(3);
	if (cond(4))
		goto L_0082;
	les_bx(-0x6);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	SET_BPW(-0x8, rAX);
	rAX = BPW(-0x8);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(0x14), 0, 2, 0x3f);
	push16(rAX);
	push16(rDI);
	push16(rSI);
	IC(13);
	POINT_PTR(0x007f);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_0082:;
	IC(1);
	goto L_009a;
L_0084:;
	les_bx(-0x6);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd8(A), 0x0, 0, 1, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_009a;
	push16(DGW(0xef28));
	push16(rDI);
	push16(rSI);
	IC(4);
	POINT_PTR(0x0097);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_009a:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x6); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = BPW(-0x2);
	{ (void)alu_sub(rAX, BPW(0xe), 0, 2, 0x8); }
	IC(6);
	if (cond(5))
		goto L_00b2;
	SET_BPW(-0x2, 0x0);
	rSI = BPW(0x6);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(3);
L_00b2:;
	les_bx(-0x6);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	{ (void)alu_sub(rAX, 0xff9d, 0, 2, 0x3f); }
	IC(5);
	if (cond(4))
		goto L_00c1;
	IC(1);
	LOOP(0x0035);
	goto L_0035;
L_00c1:;
	IC(1);
	goto L_00c3;
L_00c3:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 2081:00c7: a icons routine (calls 1e1b:00da, icons_0000) */
int rw_icons_00c7(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	rSI = BPW(0xa);
	STACK_CHECK(6, 0x00d9);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x3f);
	IC(2);
	if (cond(12))
		goto L_00e4;
	{ (void)alu_sub(rSI, 0x30, 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_00e4;
	IC(1);
	goto L_00f5;
L_00e4:;
	push16(0);
	push16(0x262);
	push16(sDS);
	push16(0x4f96);
	IC(5);
	CALLF(0x1e1b, 0x00da, 0x00f2);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_00f5:;
	push16(0x1);
	push16(BPW(0xc));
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
	CALL_OWN(0x0000, 0x012f);
	rSP = (uint16_t)alu_add(rSP, 0x12, 0, 2, 0x3f);
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 2081:0135: a icons routine (calls 1e1b:00da, icons_0000) */
int rw_icons_0135(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	rSI = BPW(0xa);
	STACK_CHECK(6, 0x0147);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x3f);
	IC(2);
	if (cond(12))
		goto L_0152;
	{ (void)alu_sub(rSI, 0x30, 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_0152;
	IC(1);
	goto L_0163;
L_0152:;
	push16(0);
	push16(0x267);
	push16(sDS);
	push16(0x4fa0);
	IC(5);
	CALLF(0x1e1b, 0x00da, 0x0160);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_0163:;
	push16(0);
	push16(0xa9);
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
	CALL_OWN(0x0000, 0x019d);
	rSP = (uint16_t)alu_add(rSP, 0x12, 0, 2, 0x3f);
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 2081:0210: a icons routine (calls 1e1b:00da, icons_0000) */
int rw_icons_0210(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	rSI = BPW(0xa);
	STACK_CHECK(6, 0x0222);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x3f);
	IC(2);
	if (cond(12))
		goto L_022d;
	{ (void)alu_sub(rSI, 0xc, 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_022d;
	IC(1);
	goto L_023e;
L_022d:;
	push16(0);
	push16(0x271);
	push16(sDS);
	push16(0x4fb4);
	IC(5);
	CALLF(0x1e1b, 0x00da, 0x023b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_023e:;
	push16(0x1);
	push16(BPW(0xc));
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x7d, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x324d, 0, 2, 0x1e);
	push16(sDS);
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x7d, 2, 0x0);
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + 0x324c))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x7d, 2, 0x0);
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + 0x324b))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x7d, 2, 0x21);
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + 0x324a))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(26);
	CALL_OWN(0x0000, 0x0278);
	rSP = (uint16_t)alu_add(rSP, 0x12, 0, 2, 0x3f);
	IC(2);
	goto L_027d;
L_027d:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* ---- 22f6 (keyboard): the keyboard handler (INT 9) and the game's key buffer ---- */

/* 22f6:0451: a keyboard routine (calls crt_17fe) */
int rw_keyboard_0451(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x045f);
	rAX = DGW(0xd0ae);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0xd0b0)), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0494;
	push16(DGW(0xd0b0));
	push16(DGW(0xd0ae));
	push16(0x9);
	IC(4);
	CALLF(0x0110, 0x17fe, 0x0477);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	les_bx_ds(0x502a);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	les_bx_ds(0x5026);
	wr16(LIN(sES, rBX), rAX);
	SET_DGW(0xd0b0, 0x0);
	SET_DGW(0xd0ae, 0x0);
	IC(7);
L_0494:;
	rBP = pop16();
	IC(2);
	return retf();
}

/* ---- 234a (land): the playing field: the ground (rolling hills, columns), sky colours, the frame, the wind indicator ---- */

/* 234a:0c6e: a land routine (calls crt_2d25, rolling_new, land_new) */
int rw_land_0c6e(void)
{
	enter(0x1e);
	STACK_CHECK(3, 0x0c7d);
	rAX = 0x234a;
	rBX = 0xc60;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x0c88);
	push16(sDS);
	push16(0xd4be);
	IC(4);
	CALL_OWN(0x0b6b, 0x0c90);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_BPW(-0x12, 0x6);
	push16(sDS);
	push16(0xd4ce);
	IC(6);
	CALL_OWN(0x07f5, 0x0ca0);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_DGW(0xd4ce, 0x5078);
	SET_DGW(0xd4da, 0x0);
	SET_DGW(0xd4d8, 0x0);
	{ uint32_t A = LIN(sSS, 0x0010); uint32_t r = alu_add(rds16(A), 0x1, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = LIN(sSS, 0x0012); uint32_t r = alu_add(rds16(A), 0x0, cpu.cf, 2, 0x3f); wrs16(A, (uint16_t)(r)); }
	rAX = BPW(-0x1e);
	wrs16(LIN(sSS, 0x0014), rAX);
	leave();
	IC(10);
	return retf();
}

/* 234a:0d62: a land routine (no calls) */
int rw_land_0d62(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0d70);
	rAX = 0x1;
	rBP = pop16();
	IC(3);
	return retf();
}

/* ---- 24b1 (main): start-up and the main loop: title, "<<Press any key>>", the copyright ---- */

/* 24b1:054a: a main routine (calls timer_0063, mouse_05e5, keyboard_0451, gfx_state_0198, market_0252, crt_164f and more) */
int rw_main_054a(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0558);
	push16(0);
	IC(2);
	CALLF(0x3c69, 0x0063, 0x055f);
	rCX = pop16();
	IC(2);
	CALLF(0x45f7, 0x05e5, 0x0565);
	IC(1);
	CALLF(0x22f6, 0x0451, 0x056a);
	IC(1);
	CALLF(0x3fb1, 0x0198, 0x056f);
	IC(1);
	CALLF(0x25f0, 0x0252, 0x0574);
	push16(DGW(0x5106));
	push16(DGW(0x5104));
	IC(3);
	CALLF(0x0110, 0x164f, 0x0581);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	CALLF(0x33d2, 0x17eb, 0x0589);
	IC(1);
	CALLF(0x17aa, 0x0001, 0x058e);
	push16(sDS);
	push16(0x5212);
	IC(3);
	CALLF(0x0110, 0x50b2, 0x0597);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(sDS);
	push16(0xc082);
	IC(4);
	CALLF(0x0110, 0x4190, 0x05a3);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_05ad;
L_05a8:;
	IC(1);
	CALLF(0x0110, 0x9b57, 0x05ad);
L_05ad:;
	IC(1);
	CALLF(0x0110, 0x9c93, 0x05b2);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(5)) {
		LOOP(0x05a8);
		goto L_05a8;
	}
	IC(1);
	CALLF(0x0110, 0x9b57, 0x05bb);
	push16(sDS);
	push16(0x5224);
	IC(3);
	CALLF(0x0110, 0x50b2, 0x05c4);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(sDS);
	push16(0x5236);
	IC(4);
	CALLF(0x0110, 0x50b2, 0x05d0);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(sDS);
	push16(0xc082);
	IC(4);
	CALLF(0x0110, 0x4190, 0x05dc);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	CALLF(0x1e1b, 0x005f, 0x05e4);
	push16(0);
	IC(2);
	CALLF(0x0110, 0x175b, 0x05eb);
	rCX = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* ---- 25f0 (market): the free market prices (scorch.mkt) ---- */

/* 25f0:000a: a market routine (no calls; floating point) */
int rw_market_000a(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0018);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	IC(2);
	goto L_006b;
L_001c:;
	rBX = rDX;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x11fa))));
	rBX = rDX;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x1212)), 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x1210)), rAX);
	rBX = rDX;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x1214)), 0x0);
	rBX = rDX;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x1218)), 0x0);
	rBX = rDX;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	x87_fld_m64(DSA(0x5268));
	x87_fst_m64(LIN(sDS, (uint16_t)(rBX + 0x121a)), 1);
	rBX = rDX;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	x87_fld_m64(DSA(0x5268));
	x87_fst_m64(LIN(sDS, (uint16_t)(rBX + 0x1222)), 1);
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	IC(23);
L_006b:;
	{ (void)alu_sub(rDX, DGW(0x1bb6), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x001c);
		goto L_001c;
	}
	rBP = pop16();
	IC(2);
	return retf();
}

/* 25f0:0073: a market routine (calls crt_45a2, crt_476b, crt_40d0, lxmul, market_000a; floating point) */
int rw_market_0073(void)
{
	enter(0xc);
	push16(rSI);
	STACK_CHECK(4, 0x0083);
	(void)alu_sub(DGW(DG_CFG_FREE_MARKET), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0091;
	IC(2);
	CALL_OWN(0x000a, 0x008e);
	IC(1);
	goto L_024f;
L_0091:;
	push16(sDS);
	push16(0x527b);
	push16(sDS);
	push16(0x5270);
	IC(5);
	CALLF(0x0110, 0x45a2, 0x009e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0x2)), 2, 0x3f);
	IC(6);
	if (cond(5))
		goto L_00b6;
	IC(2);
	CALL_OWN(0x000a, 0x00b3);
	IC(1);
	goto L_024f;
L_00b6:;
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(0x1);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	IC(8);
	CALLF(0x0110, 0x476b, 0x00ca);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(0x1);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(9);
	CALLF(0x0110, 0x476b, 0x00e1);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	(void)alu_sub(BPW(-0x6), 0x2, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_00f3;
	rAX = BPW(-0x8);
	{ (void)alu_sub(rAX, DGW(0x1bb6), 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_0108;
L_00f3:;
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(3);
	CALLF(0x0110, 0x40d0, 0x00fe);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(3);
	CALL_OWN(0x000a, 0x0105);
	IC(1);
	goto L_024f;
L_0108:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0238;
L_010d:;
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(0x1);
	push16(0x4);
	push16(sDS);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x34, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x1210, 0, 2, 0x3f);
	push16(rAX);
	IC(10);
	CALLF(0x0110, 0x476b, 0x0126);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	rDX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1212))));
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1210))));
	SET_BPW(-0xc, rAX);
	SET_BPW(-0xa, rDX);
	x87_fild_m32(SSA(rBP - 0xc));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x11fa))));
	SET_BPW(-0xc, rAX);
	SET_BPW(-0xa, 0x0);
	x87_fild_m32(SSA(rBP - 0xc));
	x87_op_m64(X87_MUL, DSA(0x5268));
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0xc));
	rAX = BPW(-0xc);
	exec_sahf();
	IC(21);
	if (cond(6))
		goto L_0181;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x11fa))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x1212)), 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x1210)), rAX);
	IC(7);
L_0181:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	rBX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x11fa))));
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) ^ (uint32_t)(rCX), 2, 0x0);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x3f);
	rAX = 0x64;
	IC(7);
	GAME_STACK_PUSHED(0x0196); { uint32_t p_ = game_lxmul((uint32_t)rDX << 16 | rAX, (uint32_t)rCX << 16 | rBX); rAX = (uint16_t)p_; rDX = (uint16_t)(p_ >> 16); }
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	{ (void)alu_sub(rDX, rd16(LIN(sDS, (uint16_t)(rBX + 0x1212))), 0, 2, 0x38); }
	IC(4);
	if (cond(15))
		goto L_01c1;
	IC(1);
	if (cond(12))
		goto L_01a9;
	{ (void)alu_sub(rAX, rd16(LIN(sDS, (uint16_t)(rBX + 0x1210))), 0, 2, 0x1); }
	IC(2);
	if (cond(3))
		goto L_01c1;
L_01a9:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x11fa))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x1212)), 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x1210)), rAX);
	IC(7);
L_01c1:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x1214)), 0x0);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(0x1);
	push16(0x2);
	push16(sDS);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x34, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x1218, 0, 2, 0x3f);
	push16(rAX);
	IC(13);
	CALLF(0x0110, 0x476b, 0x01e5);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1218)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x38); }
	IC(5);
	if (cond(15))
		goto L_01ff;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x1218)), 0x0);
	IC(3);
L_01ff:;
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(0x1);
	push16(0x8);
	push16(sDS);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x34, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x121a, 0, 2, 0x3f);
	push16(rAX);
	IC(10);
	CALLF(0x0110, 0x476b, 0x0218);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(0x1);
	push16(0x8);
	push16(sDS);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x34, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x1222, 0, 2, 0x3f);
	push16(rAX);
	IC(11);
	CALLF(0x0110, 0x476b, 0x0234);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_0238:;
	{ (void)alu_sub(rSI, DGW(0x1bb6), 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_0241;
	IC(1);
	LOOP(0x010d);
	goto L_010d;
L_0241:;
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(3);
	CALLF(0x0110, 0x40d0, 0x024c);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_024f:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* 25f0:0252: a market routine (calls 0110:2212, crt_45a2, 0110:49f1, crt_40d0) */
int rw_market_0252(void)
{
	enter(0x6);
	push16(rSI);
	STACK_CHECK(4, 0x0262);
	SET_BPW(-0x6, 0x2);
	(void)alu_sub(DGW(DG_CFG_FREE_MARKET), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0271;
	IC(1);
	goto L_0356;
L_0271:;
	push16(sDS);
	push16(0x527e);
	IC(3);
	CALLF(0x0110, 0x2212, 0x027a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(sDS);
	push16(0x5294);
	push16(sDS);
	push16(0x5289);
	IC(6);
	CALLF(0x0110, 0x45a2, 0x028a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0x2)), 2, 0x3f);
	IC(6);
	if (cond(5))
		goto L_02a0;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_035b;
L_02a0:;
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(0x1);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	IC(8);
	CALLF(0x0110, 0x49f1, 0x02b4);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(0x1);
	push16(0x2);
	push16(sDS);
	push16(0x1bb6);
	IC(8);
	CALLF(0x0110, 0x49f1, 0x02ca);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(3);
	goto L_0342;
L_02d1:;
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(0x1);
	push16(0x4);
	push16(sDS);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x34, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x1210, 0, 2, 0x3f);
	push16(rAX);
	IC(10);
	CALLF(0x0110, 0x49f1, 0x02ea);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(0x1);
	push16(0x2);
	push16(sDS);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x34, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x1218, 0, 2, 0x3f);
	push16(rAX);
	IC(11);
	CALLF(0x0110, 0x49f1, 0x0306);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(0x1);
	push16(0x8);
	push16(sDS);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x34, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x121a, 0, 2, 0x3f);
	push16(rAX);
	IC(11);
	CALLF(0x0110, 0x49f1, 0x0322);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(0x1);
	push16(0x8);
	push16(sDS);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x34, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x1222, 0, 2, 0x3f);
	push16(rAX);
	IC(11);
	CALLF(0x0110, 0x49f1, 0x033e);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_0342:;
	{ (void)alu_sub(rSI, DGW(0x1bb6), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x02d1);
		goto L_02d1;
	}
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(3);
	CALLF(0x0110, 0x40d0, 0x0353);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_0356:;
	rAX = 0x1;
	IC(2);
	goto L_035b;
L_035b:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* 25f0:035e: a market routine (calls ftol; floating point) */
int rw_market_035e(void)
{
	enter(0xc);
	push16(rSI);
	STACK_CHECK(4, 0x036e);
	(void)alu_sub(DGW(DG_CFG_FREE_MARKET), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0378;
	IC(1);
	goto L_04c0;
L_0378:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_04b7;
L_037d:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1216)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_038c;
	IC(1);
	goto L_04b6;
L_038c:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1214)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x1e); }
	IC(4);
	if (cond(5))
		goto L_03a3;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1218)); uint32_t r = alu_inc(rd16(A), 2, 0x1e); wr16(A, (uint16_t)(r)); }
	IC(4);
	goto L_03ae;
L_03a3:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x1218)), 0x0);
	IC(3);
L_03ae:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	x87_fld_m64(LIN(sDS, (uint16_t)(rBX + 0x1222)));
	x87_op_m64(X87_MUL, DSA(0x5260));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1214))));
	SET_BPW(-0xc, rAX);
	x87_fild_m16(SSA(rBP - 0xc));
	x87_reg(1, 0xe8);
	x87_op_m64(X87_SUB, DSA(0x5260));
	x87_reg(6, 0xc9);
	rAX = DGW(DG_CFG_MAXPLAYERS);
	SET_BPW(-0xc, rAX);
	x87_fild_m16(SSA(rBP - 0xc));
	x87_reg(6, 0xf9);
	x87_reg(6, 0xc1);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	x87_fst_m64(LIN(sDS, (uint16_t)(rBX + 0x1222)), 1);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	rDX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1212))));
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1210))));
	SET_BPW(-0xc, rAX);
	SET_BPW(-0xa, rDX);
	x87_fild_m32(SSA(rBP - 0xc));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x11fa))));
	SET_BPW(-0xc, rAX);
	SET_BPW(-0xa, 0x0);
	x87_fild_m32(SSA(rBP - 0xc));
	x87_reg(6, 0xf9);
	x87_fst_m64(SSA(rBP - 0x8), 1);
	x87_fld_m64(SSA(rBP - 0x8));
	x87_op_m64(X87_MUL, SSA(rBP - 0x8));
	x87_reg(1, 0xe8);
	x87_op_m64(X87_SUB, DSA(0x5260));
	x87_reg(6, 0xc9);
	x87_op_m32(X87_DIV, DSA(0x5298));
	x87_fst_m64(SSA(rBP - 0x8), 1);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	x87_fld_m64(LIN(sDS, (uint16_t)(rBX + 0x121a)));
	x87_op_m64(X87_MUL, DSA(0x5260));
	x87_op_m64(X87_ADD, SSA(rBP - 0x8));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	x87_fst_m64(LIN(sDS, (uint16_t)(rBX + 0x121a)), 1);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	x87_fld_m64(LIN(sDS, (uint16_t)(rBX + 0x1222)));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	x87_op_m64(X87_SUB, LIN(sDS, (uint16_t)(rBX + 0x121a)));
	x87_op_m64(X87_MUL, DSA(0x5190));
	x87_reg(1, 0xe8);
	x87_reg(6, 0xc1);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x21);
	rDX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1212))));
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1210))));
	SET_BPW(-0xc, rAX);
	SET_BPW(-0xa, rDX);
	x87_fild_m32(SSA(rBP - 0xc));
	x87_reg(6, 0xc9);
	IC(69);
	CALLF(0x0110, 0x14df, 0x049e);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x1212)), rDX);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x1210)), rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x1214)), 0x0);
	IC(7);
L_04b6:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_04b7:;
	{ (void)alu_sub(rSI, DGW(0x1bb6), 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_04c0;
	IC(1);
	LOOP(0x037d);
	goto L_037d;
L_04c0:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* ---- 263c (fx_263c): effect drawing ---- */

/* 263c:0003: a fx_263c routine (calls random; calls through a pointer) */
int rw_fx_263c_0003(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x2);
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(7, 0x001a);
	push16(rDI);
	push16(rSI);
	IC(3);
	GETPIXEL_PTR(0x0020);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	(void)alu_sub(BPW(-0x2), 0x69, 0, 2, 0x3f);
	IC(4);
	if (cond(14))
		goto L_002e;
	IC(1);
	goto L_0043;
L_002e:;
	a_[0] = 0x5;
	IC(2);
	GAME_STACK(1, 0x0035); rAX = game_random(a_[0]);
	rCX = a_[0];
	rAX = (uint16_t)alu_add(rAX, 0xaa, 0, 2, 0x3f);
	push16(rAX);
	push16(rDI);
	push16(rSI);
	IC(6);
	POINT_PTR(0x0040);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(1);
L_0043:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 263c:0047: a fx_263c routine (calls random, sky_point; calls through a pointer) */
int rw_fx_263c_0047(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x2);
	push16(rSI);
	push16(rDI);
	rDI = BPW(0x6);
	STACK_CHECK(6, 0x005b);
	a_[0] = 0x9;
	IC(2);
	GAME_STACK(1, 0x0062); rAX = game_random(a_[0]);
	rCX = a_[0];
	rAX = (uint16_t)alu_add(rAX, 0xfffc, 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x30);
	IC(5);
	if (cond(13))
		goto L_009b;
	rSI = rDI;
	IC(2);
	goto L_0090;
L_0073:;
	push16(BPW(0x8));
	push16(rSI);
	IC(3);
	GETPIXEL_PTR(0x007b);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x69, 0, 2, 0x3f); }
	IC(3);
	if (cond(3))
		goto L_008f;
	push16(BPW(0x8));
	push16(rSI);
	IC(3);
	CALLF(0x33d2, 0x1519, 0x008c);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_008f:;
	rSI = (uint16_t)alu_dec(rSI, 2, 0x0);
	IC(1);
L_0090:;
	rAX = rDI;
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x2), 0, 2, 0x0);
	{ (void)alu_sub(rAX, rSI, 0, 2, 0x3f); }
	IC(4);
	if (cond(14)) {
		LOOP(0x0073);
		goto L_0073;
	}
	IC(1);
	goto L_00c5;
L_009b:;
	rSI = rDI;
	IC(2);
	goto L_00bc;
L_009f:;
	push16(BPW(0x8));
	push16(rSI);
	IC(3);
	GETPIXEL_PTR(0x00a7);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x69, 0, 2, 0x3f); }
	IC(3);
	if (cond(3))
		goto L_00bb;
	push16(BPW(0x8));
	push16(rSI);
	IC(3);
	CALLF(0x33d2, 0x1519, 0x00b8);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_00bb:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_00bc:;
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, BPW(-0x2), 0, 2, 0x0);
	{ (void)alu_sub(rAX, rSI, 0, 2, 0x3f); }
	IC(4);
	if (cond(13)) {
		LOOP(0x009f);
		goto L_009f;
	}
L_00c5:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 263c:00c9: a fx_263c routine (calls random, tank_08d5, speaker_0111, tank_0007, tank_015d, speaker_0168 and more; calls through a pointer) */
int rw_fx_263c_00c9(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0xc);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x00da);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_013b;
L_00de:;
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	rAX = (uint16_t)alu_imul(rAX, 0x14, 2, 0x0);
	push16(rAX);
	rAX = 0x4;
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x0);
	alu_mul1(1, DGW(0xdd50), 2, 0x0);
	rDX = rAX;
	rAX = pop16();
	rAX = (uint16_t)alu_add(rAX, rDX, 0, 2, 0x0);
	rBX = 0x5;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(11); BAIL_RW(0x00f7); }
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	rAX = (uint16_t)alu_imul(rAX, 0x14, 2, 0x0);
	push16(rAX);
	rAX = 0x4;
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x0);
	alu_mul1(1, DGW(0xdd4e), 2, 0x0);
	rDX = rAX;
	rAX = pop16();
	rAX = (uint16_t)alu_add(rAX, rDX, 0, 2, 0x0);
	rBX = 0x5;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(24); BAIL_RW(0x0113); }
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	rAX = (uint16_t)alu_imul(rAX, 0x3f, 2, 0x0);
	push16(rAX);
	rAX = 0x4;
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x0);
	alu_mul1(1, DGW(0xdd4c), 2, 0x0);
	rDX = rAX;
	rAX = pop16();
	rAX = (uint16_t)alu_add(rAX, rDX, 0, 2, 0x3f);
	rBX = 0x5;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(37); BAIL_RW(0x012f); }
	push16(rAX);
	push16(rSI);
	IC(41);
	CALLF_PTR(0xef08, 0x0137);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_013b:;
	{ (void)alu_sub(rSI, 0x5, 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x00de);
		goto L_00de;
	}
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0168;
L_0144:;
	push16(0x3f);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x5, 2, 0x0);
	rDX = 0x3f;
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x0);
	push16(rDX);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x5, 2, 0x0);
	rDX = 0x3f;
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x3f);
	push16(rDX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0005));
	push16(rAX);
	IC(14);
	CALLF_PTR(0xef08, 0x0164);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_0168:;
	{ (void)alu_sub(rSI, 0xa, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0144);
		goto L_0144;
	}
	push16(0xa);
	push16(0x3f);
	push16(0x3f);
	push16(0xf);
	IC(5);
	CALLF_PTR(0xef08, 0x0179);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0xa);
	push16(0x2b);
	push16(0x3f);
	push16(0x10);
	IC(6);
	CALLF_PTR(0xef08, 0x0188);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0xa);
	push16(0x35);
	push16(0x35);
	push16(0x11);
	IC(6);
	CALLF_PTR(0xef08, 0x0197);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x1e);
	push16(0x3f);
	push16(0x3f);
	push16(0x12);
	IC(6);
	CALLF_PTR(0xef08, 0x01a6);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0xa);
	push16(0x3f);
	push16(0x3f);
	push16(0x13);
	IC(6);
	CALLF_PTR(0xef08, 0x01b5);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0xa);
	push16(0x3f);
	push16(0x3f);
	push16(0x14);
	IC(6);
	CALLF_PTR(0xef08, 0x01c4);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x15);
	push16(0xaa);
	IC(4);
	CALLF_PTR(0xeefc, 0x01d0);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx(0x6);
	rAX = DGW(0xef38);
	rAX = (uint16_t)alu_sub(rAX, ESW(0x10), 0, 2, 0x0);
	SET_BPW(-0x4, rAX);
	(void)alu_sub(BPW(-0x4), 0xa, 0, 2, 0x3f);
	IC(7);
	if (cond(14))
		goto L_01ea;
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_sub(rds16(A), 0x5, 0, 2, 0x3f); wrs16(A, (uint16_t)(r)); }
	IC(1);
L_01ea:;
	a_[0] = BPW(-0x4);
	IC(2);
	GAME_STACK(1, 0x01f2); rAX = game_random(a_[0]);
	rCX = a_[0];
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x10), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x0);
	SET_BPW(-0x6, rAX);
	rAX = BPW(-0x6);
	{ (void)alu_sub(rAX, DGW(0xef38), 0, 2, 0x38); }
	IC(8);
	if (cond(14))
		goto L_0212;
	rAX = DGW(0xef38);
	rAX = (uint16_t)alu_add(rAX, 0xfffb, 0, 2, 0x0);
	SET_BPW(-0x6, rAX);
	IC(3);
L_0212:;
	les_bx(0x6);
	rAX = ESW(0x10);
	{ (void)alu_sub(rAX, BPW(-0x6), 0, 2, 0x38); }
	IC(4);
	if (cond(14))
		goto L_0227;
	rAX = DGW(0xef38);
	rAX = (uint16_t)alu_add(rAX, 0xfffb, 0, 2, 0x0);
	SET_BPW(-0x6, rAX);
	IC(3);
L_0227:;
	push16(0x78);
	les_bx(0x6);
	rAX = ESW(0x1a);
	rAX = (uint16_t)alu_add(rAX, 0x4, 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	push16(ESW(0x14));
	les_bx(0x6);
	push16(ESW(0x12));
	les_bx(0x6);
	rAX = ESW(0x10);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x6), 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x94);
	les_bx(0x6);
	alu_mul1(1, ESW(0x4), 2, 0x0);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0xe), 0, 2, 0x3f);
	push16(rAX);
	IC(22);
	CALLF(0x3a22, 0x08d5, 0x026d);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	SET_BPW(-0xa, 0x0);
	IC(4);
	goto L_03ad;
L_027a:;
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_02a9;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0290;
	push16(0x1388);
	IC(2);
	CALLF(0x4681, 0x0111, 0x028d);
	rCX = pop16();
	IC(2);
	goto L_02a8;
L_0290:;
	{ (void)alu_sub(rDI, 0x3c, 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_02a0;
	push16(0x12c);
	IC(2);
	CALLF(0x4681, 0x0111, 0x029d);
	rCX = pop16();
	IC(2);
	goto L_02a8;
L_02a0:;
	{ (void)alu_sub(rDI, 0x77, 0, 2, 0x39); }
	IC(2);
	if (cond(14))
		goto L_02a8;
	rDI = 0xffff;
	IC(1);
L_02a8:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x3e);
	IC(1);
L_02a9:;
	a_[0] = 0x13;
	IC(2);
	GAME_STACK(1, 0x02b0); rAX = game_random(a_[0]);
	rCX = a_[0];
	rSI = rAX;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x8);
	IC(4);
	if (cond(4))
		goto L_02ba;
	IC(1);
	goto L_035f;
L_02ba:;
	(void)alu_sub(BPW(-0xa), 0x1, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_02c3;
	IC(1);
	goto L_0358;
L_02c3:;
	push16(0x1);
	push16(0);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALLF(0x3a22, 0x0007, 0x02d2);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x1);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0010)); uint32_t r = alu_inc(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	push16(0);
	push16(0);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(8);
	CALLF(0x3a22, 0x0007, 0x02eb);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	les_bx(0x6);
	push16(ESW(0x10));
	les_bx(0x6);
	push16(ESW(0xe));
	IC(7);
	CALL_OWN(0x0047, 0x0300);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = 0xfffa;
	IC(3);
	goto L_0325;
L_0308:;
	les_bx(0x6);
	rAX = ESW(0x10);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0xe);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x3f);
	push16(rAX);
	IC(10);
	CALL_OWN(0x0003, 0x0321);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_0325:;
	{ (void)alu_sub(rSI, 0x6, 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0308);
		goto L_0308;
	}
	rSI = 0xfffc;
	IC(2);
	goto L_034c;
L_032f:;
	les_bx(0x6);
	rAX = ESW(0x10);
	rAX = (uint16_t)alu_add(rAX, 0x3, 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0xe);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x3f);
	push16(rAX);
	IC(10);
	CALL_OWN(0x0003, 0x0348);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_034c:;
	{ (void)alu_sub(rSI, 0x4, 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x032f);
		goto L_032f;
	}
	SET_BPW(-0xa, 0x0);
	IC(2);
	goto L_035d;
L_0358:;
	SET_BPW(-0xa, 0x1);
	IC(1);
L_035d:;
	IC(1);
	goto L_03ad;
L_035f:;
	{ (void)alu_sub(rSI, 0xffff, 0, 2, 0x30); }
	IC(2);
	if (cond(12))
		goto L_038a;
	{ (void)alu_sub(rSI, 0x1, 0, 2, 0x3f); }
	IC(2);
	if (cond(15))
		goto L_038a;
	les_bx(0x6);
	push16(ESW(0x10));
	a_[0] = 0x19;
	IC(4);
	GAME_STACK(1, 0x0377); rAX = game_random(a_[0]);
	rCX = a_[0];
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0xe), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfff4, 0, 2, 0x3f);
	push16(rAX);
	IC(7);
	CALL_OWN(0x0003, 0x0387);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_038a:;
	les_bx(0x6);
	rAX = ESW(0x10);
	rDX = rSI;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) & (uint32_t)(0x1), 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rDX, 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0xe);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfff7, 0, 2, 0x3f);
	push16(rAX);
	IC(13);
	CALL_OWN(0x0003, 0x03aa);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_03ad:;
	les_bx(0x6);
	rAX = ESW(0x10);
	{ (void)alu_sub(rAX, BPW(-0x6), 0, 2, 0x38); }
	IC(4);
	if (cond(15))
		goto L_03bc;
	IC(1);
	LOOP(0x027a);
	goto L_027a;
L_03bc:;
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_03d1;
	push16(0x1388);
	IC(2);
	CALLF(0x4681, 0x0111, 0x03cb);
	rCX = pop16();
	SET_BPW(-0x8, 0x1388);
	IC(2);
L_03d1:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0442;
L_03d5:;
	rDI = BPW(-0x6);
	IC(2);
	goto L_043b;
L_03da:;
	push16(rDI);
	les_bx(0x6);
	rAX = ESW(0xe);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x3f);
	push16(rAX);
	IC(6);
	GETPIXEL_PTR(0x03e9);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x69, 0, 2, 0x9); }
	IC(3);
	if (cond(6))
		goto L_0408;
	rAX = (uint16_t)((uint16_t)(rSI + 0x00af));
	push16(rAX);
	push16(rDI);
	les_bx(0x6);
	rAX = ESW(0xe);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x3f);
	push16(rAX);
	IC(8);
	POINT_PTR(0x0405);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_0408:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_043a;
	push16(rDI);
	les_bx(0x6);
	rAX = ESW(0xe);
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x3f);
	push16(rAX);
	IC(6);
	GETPIXEL_PTR(0x041b);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x69, 0, 2, 0x9); }
	IC(3);
	if (cond(6))
		goto L_043a;
	rAX = (uint16_t)((uint16_t)(rSI + 0x00af));
	push16(rAX);
	push16(rDI);
	les_bx(0x6);
	rAX = ESW(0xe);
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x3f);
	push16(rAX);
	IC(8);
	POINT_PTR(0x0437);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_043a:;
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	IC(1);
L_043b:;
	{ (void)alu_sub(rDI, DGW(0xef40), 0, 2, 0x38); }
	IC(2);
	if (cond(15)) {
		LOOP(0x03da);
		goto L_03da;
	}
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0442:;
	{ (void)alu_sub(rSI, 0x6, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x03d5);
		goto L_03d5;
	}
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x3a22, 0x015d, 0x0452);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xef40), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfffb, 0, 2, 0x3f);
	SET_BPW(-0x4, rAX);
	push16(0xa);
	push16(0xaf);
	IC(8);
	CALLF_PTR(0xef00, 0x046b);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(3);
	goto L_04e2;
L_0472:;
	{ uint32_t A = SSA(rBP - 0x8); uint32_t r = alu_add(rds16(A), 0xa, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	(void)alu_sub(BPW(-0x8), 0x3a98, 0, 2, 0x38);
	IC(3);
	if (cond(14))
		goto L_0482;
	SET_BPW(-0x8, 0x3a98);
	IC(1);
L_0482:;
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0492;
	push16(BPW(-0x8));
	IC(2);
	CALLF(0x4681, 0x0111, 0x0491);
	rCX = pop16();
	IC(1);
L_0492:;
	push16(0xa);
	push16(0xaf);
	IC(3);
	CALLF_PTR(0xef04, 0x049b);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	a_[0] = 0x15;
	IC(3);
	GAME_STACK(1, 0x04a5); rAX = game_random(a_[0]);
	rCX = a_[0];
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0xe), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfff6, 0, 2, 0x3f);
	SET_BPW(-0x2, rAX);
	a_[0] = BPW(-0x4);
	IC(7);
	GAME_STACK(1, 0x04bb); rAX = game_random(a_[0]);
	rCX = a_[0];
	rAX = (uint16_t)alu_add(rAX, DGW(0xef40), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	rDI = rAX;
	a_[0] = 0x6;
	IC(6);
	GAME_STACK(1, 0x04cc); rAX = game_random(a_[0]);
	rCX = a_[0];
	rAX = (uint16_t)alu_add(rAX, 0xb9, 0, 2, 0x3f);
	SET_BPW(-0xc, rAX);
	push16(BPW(-0xc));
	push16(rDI);
	push16(BPW(-0x2));
	IC(7);
	POINT_PTR(0x04de);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_04e2:;
	{ (void)alu_sub(rSI, 0xc8, 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0472);
		goto L_0472;
	}
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_04f4;
	IC(1);
	CALLF(0x4681, 0x0168, 0x04f4);
L_04f4:;
	rDI = DGW(0xef38);
	IC(2);
	goto L_0535;
L_04fa:;
	les_bx(0x6);
	rAX = ESW(0xe);
	rAX = (uint16_t)alu_add(rAX, 0xfff1, 0, 2, 0x0);
	rSI = rAX;
	IC(5);
	goto L_0526;
L_0508:;
	push16(rDI);
	push16(rSI);
	IC(3);
	GETPIXEL_PTR(0x050e);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0xc, rAX);
	(void)alu_sub(BPW(-0xc), 0xaa, 0, 2, 0x3f);
	IC(4);
	if (cond(12))
		goto L_0525;
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF(0x33d2, 0x1519, 0x0522);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_0525:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0526:;
	les_bx(0x6);
	rAX = ESW(0xe);
	rAX = (uint16_t)alu_add(rAX, 0xf, 0, 2, 0x0);
	{ (void)alu_sub(rAX, rSI, 0, 2, 0x3f); }
	IC(5);
	if (cond(13)) {
		LOOP(0x0508);
		goto L_0508;
	}
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	IC(1);
L_0535:;
	{ (void)alu_sub(rDI, DGW(0xef40), 0, 2, 0x30); }
	IC(2);
	if (cond(13)) {
		LOOP(0x04fa);
		goto L_04fa;
	}
	les_bx(0x6);
	rAX = ESW(0xe);
	rAX = (uint16_t)alu_add(rAX, 0xf, 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0xe);
	rAX = (uint16_t)alu_add(rAX, 0xfff1, 0, 2, 0x3f);
	push16(rAX);
	IC(9);
	CALLF(0x173c, 0x0104, 0x0556);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_055b;
L_055b:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* ---- 273c (misc273c): three functions ---- */

/* 273c:0241: a misc273c routine (calls random, tankui_01e7, misc273c_02d1) */
int rw_misc273c_0241(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x4);
	push16(rSI);
	STACK_CHECK(4, 0x0251);
	les_bx(0x6);
	a_[0] = ESW(0xa2);
	IC(3);
	GAME_STACK(1, 0x025e); rAX = game_random(a_[0]);
	rCX = a_[0];
	rAX = (uint16_t)alu_inc(rAX, 2, 0x1e);
	rAX = (uint16_t)alu_imul(rAX, 0xa, 2, 0x21);
	les_bx(0x6);
	SET_ESW(0x34, rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffe));
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(14);
	CALLF(0x1386, 0x01e7, 0x027f);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	IC(1);
L_0282:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x3f);
	a_[0] = 0xb5;
	IC(3);
	GAME_STACK(1, 0x028c); rAX = game_random(a_[0]);
	rCX = a_[0];
	les_bx(0x6);
	SET_ESW(0x32, rAX);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0032)); (void)alu_sub(rd16(A), 0x5a, 0, 2, 0x38); }
	IC(6);
	if (cond(14))
		goto L_02a7;
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_02a7;
	rSI = 0x1;
	IC(1);
L_02a7:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0032)); (void)alu_sub(rd16(A), 0x5a, 0, 2, 0x30); }
	IC(3);
	if (cond(13))
		goto L_02ba;
	(void)alu_sub(BPW(-0x4), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_02ba;
	rSI = 0x1;
	IC(1);
L_02ba:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x3f);
	IC(2);
	if (cond(5)) {
		LOOP(0x0282);
		goto L_0282;
	}
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALL_OWN(0x02d1, 0x02c9);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_02ce;
L_02ce:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* 273c:02d1: a misc273c routine (calls random, tankui_0286) */
int rw_misc273c_02d1(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x6);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x02e2);
	SET_BPW(-0x4, 0x0);
	SET_BPW(-0x6, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(4);
	goto L_031c;
L_02f0:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x38); }
	IC(7);
	if (cond(14))
		goto L_031b;
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	{ uint32_t A = SSA(rBP - 0x6); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(8);
L_031b:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_031c:;
	{ (void)alu_sub(rSI, DGW(0xe4f0), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x02f0);
		goto L_02f0;
	}
	a_[0] = BPW(-0x4);
	IC(2);
	GAME_STACK(1, 0x032a); rAX = game_random(a_[0]);
	rCX = a_[0];
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rDI = rAX;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(5);
	goto L_034e;
L_0332:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x38); }
	IC(7);
	if (cond(14))
		goto L_034d;
	rDI = (uint16_t)alu_dec(rDI, 2, 0x38);
	IC(2);
	if (cond(15))
		goto L_034d;
	rDI = rSI;
	IC(2);
	goto L_0354;
L_034d:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_034e:;
	{ (void)alu_sub(rSI, DGW(0xe4f0), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0332);
		goto L_0332;
	}
L_0354:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x30);
	IC(2);
	if (cond(12))
		goto L_0372;
	{ (void)alu_sub(rDI, DGW(0xe4f0), 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_0372;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(7);
	if (cond(5))
		goto L_0374;
L_0372:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x3f);
	IC(1);
L_0374:;
	push16(0);
	push16(0);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALLF(0x1386, 0x0286, 0x0383);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_039c;
	a_[0] = 0x5;
	IC(2);
	GAME_STACK(1, 0x0396); rAX = game_random(a_[0]);
	rCX = a_[0];
	{ (void)alu_sub(rAX, 0x1, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_03a7;
L_039c:;
	les_bx(0x6);
	SET_ESW(0x36, 0x0);
	IC(3);
	goto L_03ae;
L_03a7:;
	les_bx(0x6);
	SET_ESW(0x36, rDI);
	IC(2);
L_03ae:;
	IC(1);
	goto L_03b0;
L_03b0:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* ---- 2777 (msgbox): message boxes ("%s: %d") ---- */

/* 2777:07c1: a msgbox routine (no calls) */
int rw_msgbox_07c1(void)
{
	/* stage 29: moveto as a C function (src/game_draw.c) */
	game_moveto((int16_t)rds16(SSA((uint16_t)(rSP + 4))), (int16_t)rds16(SSA((uint16_t)(rSP + 6))));
	rAX = 0;
	game_moveto_stack((uint16_t)(rSP + 4));
	return retf();
}

/* ---- 27f4 (misc27f4): one small function ---- */

/* 27f4:0004: a misc27f4 routine (calls random) */
int rw_misc27f4_0004(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0012);
	a_[0] = 0x43;
	IC(2);
	GAME_STACK(1, 0x0019); rAX = game_random(a_[0]);
	rCX = a_[0];
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x3f);
	rBX = rAX;
	rDX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x53b0))));
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x53ae))));
	rBP = pop16();
	IC(7);
	return retf();
}

/* ---- 28e2 (fx_28e2): effect drawing, floating point ---- */

/* 28e2:000b: a fx_28e2 routine (calls sky_point) */
int rw_fx_28e2_000b(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x001a);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0040;
L_001e:;
	les_bx(0xa);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_add(rAX, BPW(0x8), 0, 2, 0x0);
	push16(rAX);
	les_bx(0xa);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, BPW(0x6), 0, 2, 0x3f);
	push16(rAX);
	IC(9);
	CALLF(0x33d2, 0x1519, 0x0038);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ uint32_t A = SSA(rBP + 0xa); uint32_t r = alu_add(rds16(A), 0x6, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(3);
L_0040:;
	{ (void)alu_sub(rSI, BPW(0xe), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x001e);
		goto L_001e;
	}
	IC(1);
	goto L_0047;
L_0047:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 28e2:0392: a fx_28e2 routine (calls crt_1c2c, crt_1e97, vector_03f4, ftol, sky_point, speaker_0007 and more; floating point; calls through a pointer) */
int rw_fx_28e2_0392(void)
{
	enter(0x26);
	push16(rSI);
	push16(rDI);
	rDI = BPW(0xe);
	STACK_CHECK(6, 0x03a6);
	(void)alu_sub(BPW(0x10), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_03c3;
	push16(rDI);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(7);
	CALL_OWN(0x000b, 0x03bd);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	IC(2);
	goto L_0974;
L_03c3:;
	push16(0);
	push16(0);
	IC(3);
	CALLF(0x0110, 0x1c2c, 0x03cc);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x3f);
	push16(rAX);
	IC(6);
	CALLF(0x0110, 0x1e97, 0x03dd);
	rCX = pop16();
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	push16(0x4025);
	push16(0x4);
	IC(6);
	CALLF(0x0110, 0x1c2c, 0x03ef);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0x2)), 2, 0x3f);
	IC(4);
	if (cond(5))
		goto L_0411;
	push16(rDI);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(7);
	CALL_OWN(0x000b, 0x040b);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	IC(2);
	goto L_0974;
L_0411:;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	rDX = BPW(-0x2);
	rBX = BPW(-0x4);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	SET_BPW(-0x6, rDX);
	SET_BPW(-0x8, rBX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	rDX = BPW(-0x6);
	rBX = BPW(-0x8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	SET_BPW(-0xa, rDX);
	SET_BPW(-0xc, rBX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	rDX = BPW(-0xa);
	rBX = BPW(-0xc);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	SET_BPW(-0xe, rDX);
	SET_BPW(-0x10, rBX);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(23);
	goto L_0599;
L_044f:;
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	rDX = BPW(-0x8);
	rDX = (uint16_t)alu_add(rDX, rAX, 0, 2, 0x0);
	push16(BPW(-0x6));
	push16(rDX);
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	rDX = BPW(-0x4);
	rDX = (uint16_t)alu_add(rDX, rAX, 0, 2, 0x3f);
	push16(BPW(-0x2));
	push16(rDX);
	IC(13);
	CALLF(0x2d09, 0x03f4, 0x0470);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	les_bx(-0x4);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fld_m64(LIN(sES, rBX));
	x87_op_m32(X87_MUL, DSA(0x5696));
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	les_bx(-0x4);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fst_m64(LIN(sES, rBX), 1);
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	les_bx(-0x8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fld_m64(LIN(sES, rBX));
	x87_op_m32(X87_MUL, DSA(0x5696));
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	les_bx(-0x8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fst_m64(LIN(sES, rBX), 1);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	les_bx(0xa);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, BPW(0x6), 0, 2, 0x0);
	SET_BPW(-0x16, rAX);
	x87_fild_m16(SSA(rBP - 0x16));
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	les_bx(-0xc);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fst_m64(LIN(sES, rBX), 1);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x3, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0xa);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, BPW(0x8), 0, 2, 0x0);
	SET_BPW(-0x16, rAX);
	x87_fild_m16(SSA(rBP - 0x16));
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	les_bx(-0x10);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fst_m64(LIN(sES, rBX), 1);
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	les_bx(-0x8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fld_m64(LIN(sES, rBX));
	x87_reg(1, 0xee);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x16));
	rAX = BPW(-0x16);
	exec_sahf();
	IC(67);
	if (cond(6))
		goto L_0598;
	(void)alu_sub(BPW(0x10), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_0577;
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	les_bx(-0x4);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fld_m32(DSA(0x569a));
	x87_fst_m64(LIN(sES, rBX), 1);
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	les_bx(-0x10);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	x87_fld_m64(LIN(sES, rBX));
	IC(13);
	GAME_STACK_PUSHED(0x0558); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	les_bx(-0xc);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	x87_fld_m64(LIN(sES, rBX));
	IC(7);
	GAME_STACK_PUSHED(0x056c); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	IC(2);
	CALLF(0x33d2, 0x1519, 0x0572);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_0598;
L_0577:;
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	les_bx(-0x8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fld_m64(LIN(sES, rBX));
	x87_reg(1, 0xe0);
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	les_bx(-0x8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fst_m64(LIN(sES, rBX), 1);
	IC(12);
L_0598:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0599:;
	{ (void)alu_sub(rSI, rDI, 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_05a0;
	IC(1);
	LOOP(0x044f);
	goto L_044f;
L_05a0:;
	SET_BPW(-0x12, 0x1);
	rAX = DGW(DG_TIMER_TICKS);
	SET_BPW(-0x14, rAX);
	IC(4);
	goto L_095b;
L_05ae:;
	SET_BPW(-0x12, 0x0);
	rAX = DGW(DG_TIMER_TICKS);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x14), 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x1e, 0, 2, 0x30); }
	IC(5);
	if (cond(13))
		goto L_05c6;
	SET_BPW(-0x12, 0x1);
	IC(2);
	goto L_095b;
L_05c6:;
	rAX = DGW(DG_TIMER_TICKS);
	SET_BPW(-0x14, rAX);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(4);
	goto L_0954;
L_05d1:;
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	les_bx(-0x4);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fld_m64(LIN(sES, rBX));
	x87_op_m32(X87_COMP, DSA(0x569a));
	x87_fstsw_m(SSA(rBP - 0x16));
	rAX = BPW(-0x16);
	exec_sahf();
	IC(11);
	if (cond(5))
		goto L_05f3;
	IC(1);
	goto L_0953;
L_05f3:;
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	les_bx(-0x8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fld_m64(LIN(sES, rBX));
	x87_op_m32(X87_SUB, DSA(0x569e));
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	les_bx(-0x8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fst_m64(LIN(sES, rBX), 1);
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	les_bx(-0xc);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fld_m64(LIN(sES, rBX));
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	les_bx(-0x4);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fld_m64(LIN(sES, rBX));
	x87_op_m32(X87_DIV, DSA(0x56a2));
	x87_reg(6, 0xc1);
	x87_fst_m64(SSA(rBP - 0x1e), 1);
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	les_bx(-0x10);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fld_m64(LIN(sES, rBX));
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	les_bx(-0x8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	x87_fld_m64(LIN(sES, rBX));
	x87_op_m32(X87_DIV, DSA(0x56a2));
	x87_reg(6, 0xe9);
	x87_fst_m64(SSA(rBP - 0x26), 1);
	SET_BPW(-0x12, 0x1);
	x87_fld_m64(SSA(rBP - 0x1e));
	IC(43);
	GAME_STACK_PUSHED(0x0678); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	rDX = rSI;
	rDX = (uint16_t)alu_shift(23, rDX, 3, 2, 0x0);
	les_bx(-0xc);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x3f);
	x87_fld_m64(LIN(sES, rBX));
	push16(rAX);
	IC(7);
	GAME_STACK_PUSHED(0x068c); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	rDX = pop16();
	{ (void)alu_sub(rDX, rAX, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_06b6;
	x87_fld_m64(SSA(rBP - 0x26));
	IC(2);
	GAME_STACK_PUSHED(0x069a); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	rDX = rSI;
	rDX = (uint16_t)alu_shift(23, rDX, 3, 2, 0x0);
	les_bx(-0x10);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x3f);
	x87_fld_m64(LIN(sES, rBX));
	push16(rAX);
	IC(7);
	GAME_STACK_PUSHED(0x06ae); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	rDX = pop16();
	{ (void)alu_sub(rDX, rAX, 0, 2, 0x28); }
	IC(3);
	if (cond(5))
		goto L_06b6;
	IC(1);
	goto L_0953;
L_06b6:;
	rAX = DGW(0xef40);
	SET_BPW(-0x16, rAX);
	x87_fild_m16(SSA(rBP - 0x16));
	x87_op_m64(X87_COMP, SSA(rBP - 0x26));
	x87_fstsw_m(SSA(rBP - 0x16));
	rAX = BPW(-0x16);
	exec_sahf();
	IC(9);
	if (cond(7))
		goto L_06ea;
	rAX = DGW(0xef38);
	SET_BPW(-0x16, rAX);
	x87_fild_m16(SSA(rBP - 0x16));
	x87_op_m64(X87_COMP, SSA(rBP - 0x26));
	x87_fstsw_m(SSA(rBP - 0x16));
	rAX = BPW(-0x16);
	exec_sahf();
	IC(9);
	if (cond(3))
		goto L_06f8;
L_06ea:;
	x87_fld_m64(DSA(0x56a6));
	x87_fst_m64(SSA(rBP - 0x1e), 1);
	IC(4);
	goto L_07a4;
L_06f8:;
	rAX = DGW(0xef42);
	SET_BPW(-0x16, rAX);
	x87_fild_m16(SSA(rBP - 0x16));
	x87_op_m64(X87_COMP, SSA(rBP - 0x1e));
	x87_fstsw_m(SSA(rBP - 0x16));
	rAX = BPW(-0x16);
	exec_sahf();
	IC(9);
	if (cond(7))
		goto L_072c;
	rAX = DGW(0xef3c);
	SET_BPW(-0x16, rAX);
	x87_fild_m16(SSA(rBP - 0x16));
	x87_op_m64(X87_COMP, SSA(rBP - 0x1e));
	x87_fstsw_m(SSA(rBP - 0x16));
	rAX = BPW(-0x16);
	exec_sahf();
	IC(9);
	if (cond(3))
		goto L_07a4;
L_072c:;
	(void)alu_sub(DGW(0x510e), 0x0, 0, 2, 0x28);
	IC(2);
	if (cond(5))
		goto L_0740;
	x87_fld_m64(DSA(0x56a6));
	x87_fst_m64(SSA(rBP - 0x1e), 1);
	IC(4);
	goto L_07a4;
L_0740:;
	rAX = DGW(0xef42);
	SET_BPW(-0x16, rAX);
	x87_fild_m16(SSA(rBP - 0x16));
	x87_op_m64(X87_COMP, SSA(rBP - 0x1e));
	x87_fstsw_m(SSA(rBP - 0x16));
	rAX = BPW(-0x16);
	exec_sahf();
	IC(9);
	if (cond(6))
		goto L_077d;
	rAX = DGW(0xef3c);
	SET_BPW(-0x16, rAX);
	x87_fild_m16(SSA(rBP - 0x16));
	rAX = DGW(0xef42);
	SET_BPW(-0x16, rAX);
	x87_fild_m16(SSA(rBP - 0x16));
	x87_op_m64(X87_SUB, SSA(rBP - 0x1e));
	x87_reg(1, 0xe8);
	x87_reg(6, 0xe9);
	x87_reg(6, 0xe9);
	IC(11);
	goto L_079e;
L_077d:;
	rAX = DGW(0xef42);
	SET_BPW(-0x16, rAX);
	x87_fild_m16(SSA(rBP - 0x16));
	rAX = DGW(0xef3c);
	SET_BPW(-0x16, rAX);
	x87_fild_m16(SSA(rBP - 0x16));
	x87_op_m64(X87_SUBR, SSA(rBP - 0x1e));
	x87_reg(1, 0xe8);
	x87_reg(6, 0xe9);
	x87_reg(6, 0xc1);
	IC(10);
L_079e:;
	x87_fst_m64(SSA(rBP - 0x1e), 1);
	IC(2);
L_07a4:;
	x87_fld_m64(SSA(rBP - 0x1e));
	x87_op_m64(X87_COMP, DSA(0x56a6));
	x87_fstsw_m(SSA(rBP - 0x16));
	rAX = BPW(-0x16);
	exec_sahf();
	IC(7);
	if (cond(4))
		goto L_07dc;
	x87_fld_m64(SSA(rBP - 0x26));
	IC(2);
	GAME_STACK_PUSHED(0x07c2); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	x87_fld_m64(SSA(rBP - 0x1e));
	IC(3);
	CALLF(0x0110, 0x14df, 0x07cc);
	push16(rAX);
	IC(2);
	GETPIXEL_PTR(0x07d1);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x69, 0, 2, 0x1); }
	IC(3);
	if (cond(2))
		goto L_07dc;
	IC(1);
	goto L_08ce;
L_07dc:;
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	les_bx(-0xc);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fld_m64(LIN(sES, rBX));
	rAX = DGW(0xef42);
	SET_BPW(-0x16, rAX);
	x87_fild_m16(SSA(rBP - 0x16));
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x16));
	rAX = BPW(-0x16);
	exec_sahf();
	IC(14);
	if (cond(6))
		goto L_0806;
	IC(1);
	goto L_08ab;
L_0806:;
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	les_bx(-0xc);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fld_m64(LIN(sES, rBX));
	rAX = DGW(0xef3c);
	SET_BPW(-0x16, rAX);
	x87_fild_m16(SSA(rBP - 0x16));
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x16));
	rAX = BPW(-0x16);
	exec_sahf();
	IC(14);
	if (cond(2))
		goto L_08ab;
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	les_bx(-0x10);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fld_m64(LIN(sES, rBX));
	rAX = DGW(0xef40);
	SET_BPW(-0x16, rAX);
	x87_fild_m16(SSA(rBP - 0x16));
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x16));
	rAX = BPW(-0x16);
	exec_sahf();
	IC(14);
	if (cond(7))
		goto L_08ab;
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	les_bx(-0x10);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fld_m64(LIN(sES, rBX));
	rAX = DGW(0xef38);
	SET_BPW(-0x16, rAX);
	x87_fild_m16(SSA(rBP - 0x16));
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x16));
	rAX = BPW(-0x16);
	exec_sahf();
	IC(14);
	if (cond(2))
		goto L_08ab;
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	les_bx(-0x10);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	x87_fld_m64(LIN(sES, rBX));
	IC(6);
	GAME_STACK_PUSHED(0x088e); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	les_bx(-0xc);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	x87_fld_m64(LIN(sES, rBX));
	IC(7);
	GAME_STACK_PUSHED(0x08a2); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	IC(2);
	CALLF(0x33d2, 0x1519, 0x08a8);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_08ab:;
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	les_bx(-0x4);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	x87_fld_m32(DSA(0x569a));
	x87_fst_m64(LIN(sES, rBX), 1);
	push16(0);
	push16(0x32);
	IC(10);
	CALLF(0x4681, 0x0007, 0x08c9);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_092b;
L_08ce:;
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	les_bx(-0x10);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	x87_fld_m64(LIN(sES, rBX));
	IC(6);
	GAME_STACK_PUSHED(0x08e1); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	les_bx(-0xc);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	x87_fld_m64(LIN(sES, rBX));
	IC(7);
	GAME_STACK_PUSHED(0x08f5); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	IC(2);
	CALLF(0x33d2, 0x1519, 0x08fb);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x3, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0xa);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	x87_fld_m64(SSA(rBP - 0x26));
	IC(10);
	GAME_STACK_PUSHED(0x0919); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	x87_fld_m64(SSA(rBP - 0x1e));
	IC(3);
	CALLF(0x0110, 0x14df, 0x0923);
	push16(rAX);
	IC(2);
	POINT_PTR(0x0928);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_092b:;
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	les_bx(-0xc);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fld_m64(SSA(rBP - 0x1e));
	x87_fst_m64(LIN(sES, rBX), 1);
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	les_bx(-0x10);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fld_m64(SSA(rBP - 0x26));
	x87_fst_m64(LIN(sES, rBX), 1);
	IC(14);
L_0953:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0954:;
	{ (void)alu_sub(rSI, rDI, 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_095b;
	IC(1);
	LOOP(0x05d1);
	goto L_05d1;
L_095b:;
	(void)alu_sub(BPW(-0x12), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0964;
	IC(1);
	LOOP(0x05ae);
	goto L_05ae;
L_0964:;
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(3);
	CALLF(0x0110, 0x164f, 0x096f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_0974;
L_0974:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* ---- 2979 (misc2979): three functions called by main ---- */

/* 2979:0081: a misc2979 routine (calls lxmul, crt_1c2c, crt_1e97, crt_4d51, random, misc2979_0266) */
int rw_misc2979_0081(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x4);
	push16(rSI);
	push16(rDI);
	rDI = BPW(0x6);
	rSI = BPW(0xa);
	STACK_CHECK(7, 0x0098);
	rAX = rDI;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	push16(rAX);
	rAX = BPW(0x8);
	push16(rDX);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rCX = pop16();
	rBX = pop16();
	IC(9);
	GAME_STACK_PUSHED(0x00a8); { uint32_t p_ = game_lxmul((uint32_t)rDX << 16 | rAX, (uint32_t)rCX << 16 | rBX); rAX = (uint16_t)p_; rDX = (uint16_t)(p_ >> 16); }
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x3f);
	IC(4);
	if (cond(12))
		goto L_00be;
	IC(1);
	if (cond(15))
		goto L_00bc;
	(void)alu_sub(BPW(-0x4), 0xffff, 0, 2, 0x3f);
	IC(2);
	if (cond(6))
		goto L_00be;
L_00bc:;
	IC(1);
	goto L_00ff;
L_00be:;
	SET_DGW(0xe9cc, rDI);
	rAX = BPW(0x8);
	SET_DGW(0xe9ce, rAX);
	SET_DGW(0xe9d2, rSI);
	push16(0);
	push16(0);
	IC(7);
	CALLF(0x0110, 0x1c2c, 0x00d5);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(BPW(-0x4));
	IC(3);
	CALLF(0x0110, 0x1e97, 0x00e0);
	rCX = pop16();
	SET_DGW(0xe9c2, rDX);
	SET_DGW(0xe9c0, rAX);
	push16(0x4025);
	push16(0x4);
	IC(6);
	CALLF(0x0110, 0x1c2c, 0x00f3);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = DGW(0xe9c0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0xe9c2)), 2, 0x3f);
	IC(4);
	if (cond(5))
		goto L_0106;
L_00ff:;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	goto L_019c;
L_0106:;
	a_[3] = BPW(-0x4);
	a_[2] = 0;
	a_[1] = DGW(0xe9c2);
	a_[0] = DGW(0xe9c0);
	IC(5);
	LIB_CALL(4, L_MEMSET, CALLF(0x0110, 0x4d51, 0x0118), 0x0118, lib_memset(FP(a_[1], a_[0]), a_[2], a_[3]));
	(void)alu_add((uint16_t)(rSP - 0x8), 0x8, 0, 2, 0x3f);
	a_[0] = rSI;
	IC(3);
	GAME_STACK(1, 0x0121); rAX = game_random(a_[0]);
	rCX = a_[0];
	les_bx_ds(0xe9c0);
	wr8(LIN(sES, rBX), (uint8_t)(rAL));
	a_[0] = rSI;
	IC(5);
	GAME_STACK(1, 0x012f); rAX = game_random(a_[0]);
	rCX = a_[0];
	rBX = DGW(0xe9cc);
	sES = DGW(0xe9c2);
	rBX = (uint16_t)alu_add(rBX, DGW(0xe9c0), 0, 2, 0x3f);
	wr8(LIN(sES, (uint16_t)(rBX + 0xffff)), (uint8_t)(rAL));
	a_[0] = rSI;
	IC(7);
	GAME_STACK(1, 0x0146); rAX = game_random(a_[0]);
	rCX = a_[0];
	push16(rAX);
	rAX = DGW(0xe9ce);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	alu_mul1(1, DGW(0xe9cc), 2, 0x0);
	les_bx_ds(0xe9c0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	rAX = pop16();
	wr8(LIN(sES, rBX), (uint8_t)(rAL));
	a_[0] = rSI;
	IC(11);
	GAME_STACK(1, 0x0160); rAX = game_random(a_[0]);
	rCX = a_[0];
	rBX = DGW(0xe9cc);
	sES = DGW(0xe9c2);
	rBX = (uint16_t)alu_add(rBX, DGW(0xe9c0), 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xe9ce);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	alu_mul1(1, DGW(0xe9cc), 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x1);
	rAX = pop16();
	wr8(LIN(sES, (uint16_t)(rBX + 0xffff)), (uint8_t)(rAL));
	rAX = DGW(0xe9ce);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xe9cc);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	push16(0);
	push16(0);
	IC(22);
	CALL_OWN(0x0266, 0x0190);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rDX = DGW(0xe9c2);
	rAX = DGW(0xe9c0);
	IC(4);
	goto L_019c;
L_019c:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 2979:0266: a misc2979 routine (calls misc2979_03c1, misc2979_0266) */
int rw_misc2979_0266(void)
{
	enter(0x6);
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(7, 0x027d);
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x2, 0, 2, 0x30); }
	IC(4);
	if (cond(13))
		goto L_0294;
	rAX = BPW(0xc);
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x2, 0, 2, 0x3f); }
	IC(4);
	if (cond(13))
		goto L_0294;
	IC(1);
	goto L_03bd;
L_0294:;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, BPW(0xa), 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	SET_BPW(-0x2, rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, BPW(0xc), 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x3f);
	SET_BPW(-0x4, rAX);
	push16(rDI);
	push16(BPW(0xa));
	push16(rDI);
	push16(BPW(-0x2));
	push16(rDI);
	push16(rSI);
	IC(17);
	CALL_OWN(0x03c1, 0x02b7);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(BPW(-0x4));
	push16(BPW(0xa));
	push16(rDI);
	push16(BPW(0xa));
	IC(10);
	CALL_OWN(0x03c1, 0x02cf);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(BPW(0xc));
	push16(BPW(-0x2));
	push16(BPW(0xc));
	push16(rSI);
	IC(10);
	CALL_OWN(0x03c1, 0x02e7);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(BPW(0xc));
	push16(rSI);
	push16(BPW(-0x4));
	push16(rSI);
	push16(rDI);
	push16(rSI);
	IC(10);
	CALL_OWN(0x03c1, 0x02f9);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	les_bx_ds(0xe9c0);
	rBX = (uint16_t)alu_add(rBX, rSI, 0, 2, 0x0);
	rAX = rDI;
	alu_mul1(1, DGW(0xe9cc), 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAH = (uint8_t)(0x0);
	les_bx_ds(0xe9c0);
	rBX = (uint16_t)alu_add(rBX, BPW(0xa), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	alu_mul1(1, DGW(0xe9cc), 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAH = (uint8_t)(0x0);
	rDX = pop16();
	rDX = (uint16_t)alu_add(rDX, rAX, 0, 2, 0x0);
	les_bx_ds(0xe9c0);
	rBX = (uint16_t)alu_add(rBX, BPW(0xa), 0, 2, 0x0);
	rAX = BPW(0xc);
	push16(rDX);
	alu_mul1(1, DGW(0xe9cc), 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAH = (uint8_t)(0x0);
	rDX = pop16();
	rDX = (uint16_t)alu_add(rDX, rAX, 0, 2, 0x0);
	les_bx_ds(0xe9c0);
	rBX = (uint16_t)alu_add(rBX, rSI, 0, 2, 0x0);
	rAX = BPW(0xc);
	push16(rDX);
	alu_mul1(1, DGW(0xe9cc), 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAH = (uint8_t)(0x0);
	rDX = pop16();
	rDX = (uint16_t)alu_add(rDX, rAX, 0, 2, 0x0);
	rDX = (uint16_t)alu_add(rDX, 0x2, 0, 2, 0x0);
	rDX = (uint16_t)alu_shift(26, rDX, 2, 2, 0x0);
	SET_BPW(-0x6, rDX);
	les_bx_ds(0xe9c0);
	rBX = (uint16_t)alu_add(rBX, BPW(-0x2), 0, 2, 0x0);
	rAX = BPW(-0x4);
	alu_mul1(1, DGW(0xe9cc), 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	rAL = (uint8_t)(rds8(SSA(rBP - 0x6)));
	wr8(LIN(sES, rBX), (uint8_t)(rAL));
	push16(BPW(-0x4));
	push16(BPW(-0x2));
	push16(rDI);
	push16(rSI);
	IC(54);
	CALL_OWN(0x0266, 0x0383);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(BPW(-0x4));
	push16(BPW(0xa));
	push16(rDI);
	push16(BPW(-0x2));
	IC(7);
	CALL_OWN(0x0266, 0x0394);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(BPW(-0x4));
	push16(BPW(-0x2));
	IC(7);
	CALL_OWN(0x0266, 0x03a7);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(BPW(0xc));
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(rSI);
	IC(7);
	CALL_OWN(0x0266, 0x03b8);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_03bd;
L_03bd:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 2979:03c1: a misc2979 routine (calls random) */
int rw_misc2979_03c1(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x8);
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(7, 0x03d8);
	les_bx_ds(0xe9c0);
	rBX = (uint16_t)alu_add(rBX, BPW(0xa), 0, 2, 0x0);
	rAX = BPW(0xc);
	alu_mul1(1, DGW(0xe9cc), 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd8(A), 0x0, 0, 1, 0x3f); }
	IC(7);
	if (cond(4))
		goto L_03f1;
	IC(1);
	goto L_04bc;
L_03f1:;
	rAX = rSI;
	rAX = (uint16_t)alu_sub(rAX, BPW(0xe), 0, 2, 0x0);
	SET_BPW(-0x6, rAX);
	rAX = BPW(-0x6);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rDX = rDI;
	rDX = (uint16_t)alu_sub(rDX, BPW(0x10), 0, 2, 0x0);
	SET_BPW(-0x8, rDX);
	push16(rAX);
	rAX = BPW(-0x8);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rDX = rAX;
	rAX = pop16();
	rAX = (uint16_t)alu_add(rAX, rDX, 0, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	a_[0] = rAX;
	IC(25);
	GAME_STACK(1, 0x0429); rAX = game_random(a_[0]);
	rCX = a_[0];
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x4), 0, 2, 0x1);
	rDX = (uint16_t)alu_sub(rDX, BPW(-0x2), cpu.cf, 2, 0x0);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	les_bx_ds(0xe9c0);
	rBX = (uint16_t)alu_add(rBX, rSI, 0, 2, 0x0);
	rAX = rDI;
	alu_mul1(1, DGW(0xe9cc), 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAH = (uint8_t)(0x0);
	les_bx_ds(0xe9c0);
	rBX = (uint16_t)alu_add(rBX, BPW(0xe), 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(0x10);
	alu_mul1(1, DGW(0xe9cc), 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAH = (uint8_t)(0x0);
	rDX = rAX;
	rAX = pop16();
	rAX = (uint16_t)alu_add(rAX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_add(rds16(A), rDX, cpu.cf, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x38);
	IC(31);
	if (cond(15))
		goto L_0489;
	IC(1);
	if (cond(12))
		goto L_047d;
	(void)alu_sub(BPW(-0x4), 0x0, 0, 2, 0x1);
	IC(2);
	if (cond(3))
		goto L_0489;
L_047d:;
	SET_BPW(-0x2, 0x0);
	SET_BPW(-0x4, 0x0);
	IC(3);
	goto L_04a4;
L_0489:;
	rAX = DGW(0xe9d2);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	{ (void)alu_sub(rDX, BPW(-0x2), 0, 2, 0x38); }
	IC(4);
	if (cond(15))
		goto L_04a4;
	IC(1);
	if (cond(5))
		goto L_0499;
	{ (void)alu_sub(rAX, BPW(-0x4), 0, 2, 0x9); }
	IC(2);
	if (cond(7))
		goto L_04a4;
L_0499:;
	rAX = DGW(0xe9d2);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	IC(5);
L_04a4:;
	les_bx_ds(0xe9c0);
	rBX = (uint16_t)alu_add(rBX, BPW(0xa), 0, 2, 0x0);
	rAX = BPW(0xc);
	alu_mul1(1, DGW(0xe9cc), 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	rAL = (uint8_t)(rds8(SSA(rBP - 0x4)));
	wr8(LIN(sES, rBX), (uint8_t)(rAL));
	IC(8);
	goto L_04bc;
L_04bc:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* ---- 29c5 (play): source file play.cpp: a tank's turn, the status line ---- */

/* 29c5:0000: a play routine (calls player_1ad8, 1e1b:0108, mouse_0133, mouse_0147, mouse_0213, key_check and more; calls through a pointer) */
int rw_play_0000(void)
{
	enter(0xe);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0011);
	IC(1);
	CALLF(0x2b26, 0x1ad8, 0x0016);
	SET_BPW(-0x6, 0x0);
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(sES);
	{ uint32_t A = DSA(DG_CUR_TANK); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rAX = (uint16_t)(rd16(LIN(sES, (uint16_t)(rSI + 0x0016))));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	sES = pop16();
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(11);
	if (cond(15))
		goto L_0054;
	push16(sDS);
	push16(0x573b);
	push16(0);
	push16(0x4b);
	push16(sDS);
	push16(0x5732);
	IC(7);
	CALLF(0x1e1b, 0x0108, 0x0049);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(0);
	IC(5);
	CALL_OWN(0x145b, 0x0053);
	rCX = pop16();
	IC(1);
L_0054:;
	IC(1);
	CALLF(0x45f7, 0x0133, 0x0059);
	SET_BPW(-0xe, 0x0);
	IC(1);
L_005e:;
	IC(1);
	CALLF(0x45f7, 0x0147, 0x0063);
	IC(1);
	CALLF(0x45f7, 0x0213, 0x0068);
	(void)alu_sub(BPW(-0x6), 0x2, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0090;
	IC(1);
	goto L_0070;
L_0070:;
	IC(1);
	CALLF(0x22f6, 0x0220, 0x0075);
	{ (void)alu_sub(rAX, 0x80, 0, 2, 0x3f); }
	IC(2);
	if (cond(5)) {
		LOOP(0x0070);
		goto L_0070;
	}
	IC(1);
	goto L_007c;
L_007c:;
	push16(0);
	push16(0);
	push16(0);
	push16(0);
	IC(5);
	CALLF(0x45f7, 0x0533, 0x0089);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x007c);
		goto L_007c;
	}
L_0090:;
	(void)alu_sub(DGW(0x50f6), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_009e;
	(void)alu_sub(DGW(0xe1e2), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_00a6;
L_009e:;
	IC(1);
	CALLF(0x45f7, 0x01c5, 0x00a3);
	IC(1);
	goto L_05d6;
L_00a6:;
	IC(1);
	CALLF(0x45f7, 0x0213, 0x00ab);
	IC(1);
	CALLF(0x22f6, 0x0220, 0x00b0);
	SET_BPW(-0x2, rAX);
	(void)alu_sub(BPW(-0x2), 0x80, 0, 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_00c1;
	SET_BPW(-0x2, 0x0);
	IC(2);
	goto L_0107;
L_00c1:;
	(void)alu_sub(BPW(-0x6), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_00e1;
	rAX = DGW(DG_TIMER_TICKS);
	{ (void)alu_sub(rAX, BPW(-0xe), 0, 2, 0x30); }
	IC(3);
	if (cond(12))
		goto L_00e1;
	rAX = DGW(DG_TIMER_TICKS);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0xe), 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0xf, 0, 2, 0x30); }
	IC(4);
	if (cond(13))
		goto L_00e1;
	SET_BPW(-0x2, 0x0);
	IC(2);
	goto L_0107;
L_00e1:;
	(void)alu_sub(BPW(-0x6), 0x1, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_0101;
	rAX = DGW(DG_TIMER_TICKS);
	{ (void)alu_sub(rAX, BPW(-0xe), 0, 2, 0x30); }
	IC(3);
	if (cond(12))
		goto L_0101;
	rAX = DGW(DG_TIMER_TICKS);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0xe), 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x1e, 0, 2, 0x30); }
	IC(4);
	if (cond(13))
		goto L_0101;
	SET_BPW(-0x2, 0x0);
	IC(2);
	goto L_0107;
L_0101:;
	rAX = DGW(DG_TIMER_TICKS);
	SET_BPW(-0xe, rAX);
	IC(2);
L_0107:;
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0110;
	IC(1);
	goto L_020b;
L_0110:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff6));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(7);
	CALLF(0x45f7, 0x0533, 0x011f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	SET_BPW(-0xc, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(4);
	if (cond(5))
		goto L_012c;
	IC(1);
	goto L_020b;
L_012c:;
	rAX = BPW(-0xc);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) & (uint32_t)(0x3), 2, 0x0);
	{ (void)alu_sub(rAX, 0x3, 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_013c;
	SET_BPW(-0x2, 0x39);
	IC(1);
L_013c:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(2);
	goto L_0196;
L_0140:;
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0xc, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x56ae))));
	{ (void)alu_sub(rAX, BPW(-0x8), 0, 2, 0x38); }
	IC(5);
	if (cond(15))
		goto L_0195;
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0xc, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x56b2))));
	{ (void)alu_sub(rAX, BPW(-0x8), 0, 2, 0x30); }
	IC(5);
	if (cond(12))
		goto L_0195;
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0xc, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x56b0))));
	{ (void)alu_sub(rAX, BPW(-0xa), 0, 2, 0x38); }
	IC(5);
	if (cond(15))
		goto L_0195;
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0xc, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x56b4))));
	{ (void)alu_sub(rAX, BPW(-0xa), 0, 2, 0x30); }
	IC(5);
	if (cond(12))
		goto L_0195;
	{ uint32_t A = SSA(rBP - 0xc); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x1), 1, 0x8); }
	IC(2);
	if (cond(4))
		goto L_0189;
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0xc, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x56b6))));
	IC(4);
	goto L_0192;
L_0189:;
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0xc, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x56b8))));
	IC(3);
L_0192:;
	SET_BPW(-0x2, rAX);
	IC(1);
L_0195:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(1);
L_0196:;
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_01a2;
	{ (void)alu_sub(rDI, DGW(0xea10), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0140);
		goto L_0140;
	}
L_01a2:;
	(void)alu_sub(BPW(-0x2), 0xf, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_01b9;
	rAX = BPW(-0xc);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) & (uint32_t)(0x1), 2, 0x0);
	{ (void)alu_sub(rAX, 0x1, 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_01b9;
	SET_DGW(DG_KEY_BUF_HEAD, 0x1);
	IC(1);
L_01b9:;
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_01cd;
	push16(BPW(-0xa));
	push16(BPW(-0x8));
	IC(3);
	CALLF(0x20b0, 0x041d, 0x01ca);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_01cd:;
	(void)alu_sub(BPW(-0x6), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_01ed;
	rAX = DGW(DG_TIMER_TICKS);
	{ (void)alu_sub(rAX, BPW(-0xe), 0, 2, 0x30); }
	IC(3);
	if (cond(12))
		goto L_01ed;
	rAX = DGW(DG_TIMER_TICKS);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0xe), 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0xf, 0, 2, 0x30); }
	IC(4);
	if (cond(13))
		goto L_01ed;
	SET_BPW(-0x2, 0x0);
	IC(2);
	goto L_020b;
L_01ed:;
	(void)alu_sub(BPW(-0x6), 0x1, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_020b;
	rAX = DGW(DG_TIMER_TICKS);
	{ (void)alu_sub(rAX, BPW(-0xe), 0, 2, 0x30); }
	IC(3);
	if (cond(12))
		goto L_020b;
	rAX = DGW(DG_TIMER_TICKS);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0xe), 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x1e, 0, 2, 0x30); }
	IC(4);
	if (cond(13))
		goto L_020b;
	SET_BPW(-0x2, 0x0);
	IC(1);
L_020b:;
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_0214;
	IC(1);
	LOOP(0x0090);
	goto L_0090;
L_0214:;
	{ uint32_t A = DSA(DG_KEY_BUF_HEAD); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x3), 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_0222;
	SET_BPW(-0x6, 0x1);
	IC(2);
	goto L_0235;
L_0222:;
	{ uint32_t A = DSA(DG_KEY_BUF_HEAD); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x8), 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_0230;
	SET_BPW(-0x6, 0x2);
	IC(2);
	goto L_0235;
L_0230:;
	SET_BPW(-0x6, 0x0);
	IC(1);
L_0235:;
	IC(1);
	CALLF(0x45f7, 0x01c5, 0x023a);
	rBX = BPW(-0x2);
	rBX = (uint16_t)alu_sub(rBX, 0x2, 0, 2, 0x0);
	{ (void)alu_sub(rBX, 0x4f, 0, 2, 0x9); }
	IC(4);
	if (cond(6))
		goto L_0248;
	IC(1);
	goto L_05ad;
L_0248:;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	IC(2);
	{ uint16_t t = rd16(LIN(sCS, (uint16_t)(rBX + 0x5db)));
	switch (t) {
	case 0x024f:
		goto L_024f;
	case 0x0358:
		goto L_0358;
	case 0x05ad:
		goto L_05ad;
	case 0x050e:
		goto L_050e;
	case 0x041f:
		goto L_041f;
	case 0x02b2:
		goto L_02b2;
	case 0x02c8:
		goto L_02c8;
	case 0x02a7:
		goto L_02a7;
	case 0x02d0:
		goto L_02d0;
	case 0x031d:
		goto L_031d;
	case 0x0581:
		goto L_0581;
	case 0x03e7:
		goto L_03e7;
	case 0x04a6:
		goto L_04a6;
	case 0x046e:
		goto L_046e;
	case 0x029f:
		goto L_029f;
	case 0x02e2:
		goto L_02e2;
	case 0x0393:
		goto L_0393;
	case 0x03bd:
		goto L_03bd;
	case 0x058f:
		goto L_058f;
	case 0x054c:
		goto L_054c;
	case 0x0554:
		goto L_0554;
	case 0x0569:
		goto L_0569;
	case 0x056d:
		goto L_056d;
	case 0x0550:
		goto L_0550;
	case 0x0558:
		goto L_0558;
	default: break;
	}
	return jump_any(0x29c5, t); }
L_024f:;
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	SET_BPW(-0x4, rAX);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(5);
	goto L_0296;
L_025a:;
	rBX = rDI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xe4f6)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0018)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(5);
	if (cond(4))
		goto L_0295;
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_dec(rds16(A), 2, 0x38); wrs16(A, (uint16_t)(r)); }
	IC(2);
	if (cond(15))
		goto L_0295;
	rBX = rDI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xe4f6)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x10));
	rBX = rDI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x3f);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xe4f6)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0xe));
	IC(9);
	CALLF(0x20b0, 0x041d, 0x028e);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDI = DGW(DG_CFG_MAXPLAYERS);
	IC(2);
L_0295:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(1);
L_0296:;
	{ (void)alu_sub(rDI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x025a);
		goto L_025a;
	}
	IC(1);
	goto L_05af;
L_029f:;
	IC(1);
	CALLF(0x3d3f, 0x0390, 0x02a4);
	IC(1);
	goto L_05af;
L_02a7:;
	push16(0);
	IC(2);
	CALLF(0x3d3f, 0x0230, 0x02ae);
	rCX = pop16();
	IC(2);
	goto L_05af;
L_02b2:;
	IC(1);
	CALLF(0x3005, 0x0031, 0x02b7);
	les_bx_ds(DG_CUR_TANK);
	{ (void)alu_sub(TANK_ES->in_play, 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_02c5;
	IC(1);
	goto L_05d6;
L_02c5:;
	IC(1);
	goto L_05af;
L_02c8:;
	IC(1);
	CALLF(0x18b8, 0x0930, 0x02cd);
	IC(1);
	goto L_05af;
L_02d0:;
	push16(0);
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(4);
	CALLF(0x3865, 0x0395, 0x02df);
	IC(1);
	goto L_057c;
L_02e2:;
	(void)alu_sub(DGW(DG_CFG_STATUS_BAR), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_031a;
	push16(0x1);
	IC(2);
	CALLF(0x18b8, 0x13dd, 0x02f0);
	rCX = pop16();
	(void)alu_sub(DGW(DG_CFG_BIOS_KEYBOARD), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0304;
	IC(1);
	goto L_02fa;
L_02fa:;
	IC(1);
	CALLF(0x22f6, 0x0220, 0x02ff);
	{ (void)alu_sub(rAX, 0x80, 0, 2, 0x3f); }
	IC(2);
	if (cond(5)) {
		LOOP(0x02fa);
		goto L_02fa;
	}
L_0304:;
	IC(1);
	goto L_0306;
L_0306:;
	push16(0);
	push16(0);
	push16(0);
	push16(0);
	IC(5);
	CALLF(0x45f7, 0x0533, 0x0313);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x0306);
		goto L_0306;
	}
L_031a:;
	IC(1);
	goto L_05af;
L_031d:;
	(void)alu_sub(DGW(DG_CFG_STATUS_BAR), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0355;
	push16(0x1);
	IC(2);
	CALLF(0x18b8, 0x11d5, 0x032b);
	rCX = pop16();
	(void)alu_sub(DGW(DG_CFG_BIOS_KEYBOARD), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_033f;
	IC(1);
	goto L_0335;
L_0335:;
	IC(1);
	CALLF(0x22f6, 0x0220, 0x033a);
	{ (void)alu_sub(rAX, 0x80, 0, 2, 0x3f); }
	IC(2);
	if (cond(5)) {
		LOOP(0x0335);
		goto L_0335;
	}
L_033f:;
	IC(1);
	goto L_0341;
L_0341:;
	push16(0);
	push16(0);
	push16(0);
	push16(0);
	IC(5);
	CALLF(0x45f7, 0x0533, 0x034e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x0341);
		goto L_0341;
	}
L_0355:;
	IC(1);
	goto L_05af;
L_0358:;
	(void)alu_sub(DGW(DG_CFG_STATUS_BAR), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0390;
	push16(0x1);
	IC(2);
	CALLF(0x18b8, 0x0e45, 0x0366);
	rCX = pop16();
	(void)alu_sub(DGW(DG_CFG_BIOS_KEYBOARD), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_037a;
	IC(1);
	goto L_0370;
L_0370:;
	IC(1);
	CALLF(0x22f6, 0x0220, 0x0375);
	{ (void)alu_sub(rAX, 0x80, 0, 2, 0x3f); }
	IC(2);
	if (cond(5)) {
		LOOP(0x0370);
		goto L_0370;
	}
L_037a:;
	IC(1);
	goto L_037c;
L_037c:;
	push16(0);
	push16(0);
	push16(0);
	push16(0);
	IC(5);
	CALLF(0x45f7, 0x0533, 0x0389);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x037c);
		goto L_037c;
	}
L_0390:;
	IC(1);
	goto L_05af;
L_0393:;
	les_bx_ds(DG_CUR_TANK);
	{ (void)alu_sub(TANK_ES->side, 0x1, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_03ba;
	les_bx_ds(DG_CUR_TANK);
	push16(TANK_ES->angle);
	push16(0xffff);
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(6);
	CALLF(0x2b26, 0x135d, 0x03b7);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_03ba:;
	IC(1);
	goto L_05af;
L_03bd:;
	les_bx_ds(DG_CUR_TANK);
	{ (void)alu_sub(TANK_ES->side, 0xffff, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_03e4;
	les_bx_ds(DG_CUR_TANK);
	push16(TANK_ES->angle);
	push16(0x1);
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(6);
	CALLF(0x2b26, 0x135d, 0x03e1);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_03e4:;
	IC(1);
	goto L_05af;
L_03e7:;
	(void)alu_sub(DGW(DG_CFG_STATUS_BAR), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_041c;
	IC(3);
	CALL_OWN(0x1505, 0x03f3);
	(void)alu_sub(DGW(DG_CFG_BIOS_KEYBOARD), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0406;
	IC(1);
	goto L_03fc;
L_03fc:;
	IC(1);
	CALLF(0x22f6, 0x0220, 0x0401);
	{ (void)alu_sub(rAX, 0x80, 0, 2, 0x3f); }
	IC(2);
	if (cond(5)) {
		LOOP(0x03fc);
		goto L_03fc;
	}
L_0406:;
	IC(1);
	goto L_0408;
L_0408:;
	push16(0);
	push16(0);
	push16(0);
	push16(0);
	IC(5);
	CALLF(0x45f7, 0x0533, 0x0415);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x0408);
		goto L_0408;
	}
L_041c:;
	IC(1);
	goto L_05af;
L_041f:;
	(void)alu_sub(DGW(DG_CFG_STATUS_BAR), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_046b;
	push16(0);
	push16(0);
	push16(DGW(0xe1e0));
	push16(DGW(0xe1de));
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(7);
	CALLF(0x32a1, 0x0455, 0x043f);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_BIOS_KEYBOARD), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0455;
	IC(1);
	goto L_044b;
L_044b:;
	IC(1);
	CALLF(0x22f6, 0x0220, 0x0450);
	{ (void)alu_sub(rAX, 0x80, 0, 2, 0x3f); }
	IC(2);
	if (cond(5)) {
		LOOP(0x044b);
		goto L_044b;
	}
L_0455:;
	IC(1);
	goto L_0457;
L_0457:;
	push16(0);
	push16(0);
	push16(0);
	push16(0);
	IC(5);
	CALLF(0x45f7, 0x0533, 0x0464);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x0457);
		goto L_0457;
	}
L_046b:;
	IC(1);
	goto L_05af;
L_046e:;
	(void)alu_sub(DGW(DG_CFG_STATUS_BAR), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_04a3;
	IC(3);
	CALL_OWN(0x15a0, 0x047a);
	(void)alu_sub(DGW(DG_CFG_BIOS_KEYBOARD), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_048d;
	IC(1);
	goto L_0483;
L_0483:;
	IC(1);
	CALLF(0x22f6, 0x0220, 0x0488);
	{ (void)alu_sub(rAX, 0x80, 0, 2, 0x3f); }
	IC(2);
	if (cond(5)) {
		LOOP(0x0483);
		goto L_0483;
	}
L_048d:;
	IC(1);
	goto L_048f;
L_048f:;
	push16(0);
	push16(0);
	push16(0);
	push16(0);
	IC(5);
	CALLF(0x45f7, 0x0533, 0x049c);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x048f);
		goto L_048f;
	}
L_04a3:;
	IC(1);
	goto L_05af;
L_04a6:;
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(3);
	CALLF(0x2b26, 0x06be, 0x04b3);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_04ce;
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(3);
	CALLF(0x2b26, 0x06e9, 0x04c7);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_04dd;
L_04ce:;
	push16(0x28);
	push16(0xc8);
	IC(3);
	CALLF(0x4681, 0x0007, 0x04d8);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_04e2;
L_04dd:;
	IC(1);
	CALLF(0x2777, 0x0004, 0x04e2);
L_04e2:;
	(void)alu_sub(DGW(DG_CFG_BIOS_KEYBOARD), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_04f5;
	IC(1);
	goto L_04eb;
L_04eb:;
	IC(1);
	CALLF(0x22f6, 0x0220, 0x04f0);
	{ (void)alu_sub(rAX, 0x80, 0, 2, 0x3f); }
	IC(2);
	if (cond(5)) {
		LOOP(0x04eb);
		goto L_04eb;
	}
L_04f5:;
	IC(1);
	goto L_04f7;
L_04f7:;
	push16(0);
	push16(0);
	push16(0);
	push16(0);
	IC(5);
	CALLF(0x45f7, 0x0533, 0x0504);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x04f7);
		goto L_04f7;
	}
	IC(1);
	goto L_05af;
L_050e:;
	{ uint32_t A = DSA(DG_KEY_BUF_HEAD); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x3), 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_0519;
	push16(0xffff);
	IC(2);
	goto L_051b;
L_0519:;
	push16(0x1);
	IC(1);
L_051b:;
	IC(3);
	CALL_OWN(0x13c0, 0x0520);
	rCX = pop16();
	(void)alu_sub(DGW(DG_CFG_BIOS_KEYBOARD), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0534;
	IC(1);
	goto L_052a;
L_052a:;
	IC(1);
	CALLF(0x22f6, 0x0220, 0x052f);
	{ (void)alu_sub(rAX, 0x80, 0, 2, 0x3f); }
	IC(2);
	if (cond(5)) {
		LOOP(0x052a);
		goto L_052a;
	}
L_0534:;
	IC(1);
	goto L_0536;
L_0536:;
	push16(0);
	push16(0);
	push16(0);
	push16(0);
	IC(5);
	CALLF(0x45f7, 0x0533, 0x0543);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x0536);
		goto L_0536;
	}
	IC(1);
	goto L_05af;
L_054c:;
	push16(0x1);
	IC(2);
	goto L_055a;
L_0550:;
	push16(0xffff);
	IC(2);
	goto L_055a;
L_0554:;
	push16(0xf);
	IC(2);
	goto L_055a;
L_0558:;
	push16(0xfff1);
	IC(1);
L_055a:;
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(3);
	CALLF(0x2b26, 0x0abe, 0x0567);
	IC(1);
	goto L_057c;
L_0569:;
	push16(0x1);
	IC(2);
	goto L_056f;
L_056d:;
	push16(0xffff);
	IC(1);
L_056f:;
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(3);
	CALLF(0x2b26, 0x12e0, 0x057c);
L_057c:;
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(2);
	goto L_05af;
L_0581:;
	(void)alu_sub(DGW(DG_CFG_DIE_COMMENTS), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_058d;
	IC(3);
	CALL_OWN(0x1102, 0x058d);
L_058d:;
	IC(1);
	goto L_05d6;
L_058f:;
	push16(sDS);
	push16(0x575c);
	IC(3);
	CALLF(0x491a, 0x0009, 0x0598);
	push16(rAX);
	push16(0);
	IC(3);
	CALLF(0x491a, 0x0004, 0x05a0);
	push16(rAX);
	push16(0);
	IC(3);
	CALLF(0x4957, 0x0002, 0x05a8);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	IC(2);
	goto L_05af;
L_05ad:;
	IC(1);
	goto L_05af;
L_05af:;
	les_bx_ds(DG_CUR_TANK);
	{ (void)alu_sub(TANK_ES->in_play, 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_05c1;
	(void)alu_sub(DGW(0xe340), 0x2, 0, 2, 0x3f);
	IC(2);
	if (cond(13))
		goto L_05c3;
L_05c1:;
	IC(1);
	goto L_05d6;
L_05c3:;
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(3);
	CALLF(0x2b26, 0x0b03, 0x05d0);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	LOOP(0x005e);
	goto L_005e;
L_05d6:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* ---- 2d03 (misc2d03): two small functions ---- */

/* 2d03:000b: a misc2d03 routine (calls random) */
int rw_misc2d03_000b(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x001a);
	a_[0] = 0xf;
	IC(2);
	GAME_STACK(1, 0x0021); rAX = game_random(a_[0]);
	rCX = a_[0];
	rSI = rAX;
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x8)), 2, 0x8);
	IC(5);
	if (cond(4))
		goto L_0032;
	les_bx(0x6);
	wr16(LIN(sES, rBX), rSI);
	IC(2);
L_0032:;
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 3, 2, 0x3f);
	rDX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x5866))));
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x5864))));
	IC(5);
	goto L_0041;
L_0041:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 2d03:0044: a misc2d03 routine (no calls) */
int rw_misc2d03_0044(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0052);
	rBX = BPW(0x6);
	rBX = (uint16_t)alu_shift(23, rBX, 3, 2, 0x3f);
	rDX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x586a))));
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x5868))));
	rBP = pop16();
	IC(6);
	return retf();
}

/* ---- 2d09 (vector): floating point helpers (29%) used by 32 parts; also the game's random numbers (r250, random) ---- */

/* 2d09:0004: a vector routine (calls crt_1f90, rand) */
int rw_vector_0004(void)
{
	enter(0x4);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0015);
	push16(BPW(0x6));
	IC(2);
	CALLF(0x0110, 0x1f90, 0x001d);
	rCX = pop16();
	SET_DGW(0xec06, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(4);
	goto L_0036;
L_0028:;
	IC(1);
	GAME_STACK_PUSHED(0x002d); rAX = game_rand();
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xea12)), rAX);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(4);
L_0036:;
	{ (void)alu_sub(rSI, 0xfa, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0028);
		goto L_0028;
	}
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0055;
L_0040:;
	IC(1);
	GAME_STACK_PUSHED(0x0045); rAX = game_rand();
	{ (void)alu_sub(rAX, 0x4000, 0, 2, 0x38); }
	IC(2);
	if (cond(14))
		goto L_0054;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xea12)); uint32_t r = alu_logic((uint32_t)(rd16(A)) | (uint32_t)(0x8000), 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(3);
L_0054:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0055:;
	{ (void)alu_sub(rSI, 0xfa, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0040);
		goto L_0040;
	}
	SET_BPW(-0x4, 0x8000);
	SET_BPW(-0x2, 0xffff);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(4);
	goto L_0090;
L_0069:;
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0xb, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x3, 0, 2, 0x0);
	rDI = rAX;
	rBX = rDI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = BPW(-0x2);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xea12)); uint32_t r = alu_logic((uint32_t)(rd16(A)) & (uint32_t)(rAX), 2, 0x0); wr16(A, (uint16_t)(r)); }
	rBX = rDI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = BPW(-0x4);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xea12)); uint32_t r = alu_logic((uint32_t)(rd16(A)) | (uint32_t)(rAX), 2, 0x0); wr16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_shift(24, rds16(A), 1, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_shift(24, rds16(A), 1, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(15);
L_0090:;
	{ (void)alu_sub(rSI, 0x10, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0069);
		goto L_0069;
	}
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 2d09:00f7: a vector routine (no calls; floating point) */
int rw_vector_00f7(void)
{
	enter(0x4);
	STACK_CHECK(3, 0x0106);
	(void)alu_sub(DGW(0xec06), 0x93, 0, 2, 0x30);
	IC(2);
	if (cond(12))
		goto L_0116;
	rAX = DGW(0xec06);
	rAX = (uint16_t)alu_add(rAX, 0xff6d, 0, 2, 0x0);
	IC(3);
	goto L_011c;
L_0116:;
	rAX = DGW(0xec06);
	rAX = (uint16_t)alu_add(rAX, 0x67, 0, 2, 0x0);
	IC(2);
L_011c:;
	rDX = rAX;
	rBX = DGW(0xec06);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xea12))));
	rBX = rDX;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xea12)))), 2, 0x0);
	rCX = rAX;
	rBX = DGW(0xec06);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xea12)), rCX);
	(void)alu_sub(DGW(0xec06), 0xf9, 0, 2, 0x3f);
	IC(13);
	if (cond(12))
		goto L_014c;
	SET_DGW(0xec06, 0x0);
	IC(2);
	goto L_0150;
L_014c:;
	{ uint32_t A = DSA(0xec06); uint32_t r = alu_inc(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	IC(1);
L_0150:;
	SET_BPW(-0x4, rCX);
	SET_BPW(-0x2, 0x0);
	x87_fild_m32(SSA(rBP - 0x4));
	x87_op_m32(X87_DIV, DSA(0x5ee0));
	leave();
	IC(6);
	return retf();
}

/* 2d09:03f4: a vector routine (calls vector_00f7; floating point) */
int rw_vector_03f4(void)
{
	enter(0x1a);
	STACK_CHECK(3, 0x0403);
L_0403:;
	IC(2);
	CALL_OWN(0x00f7, 0x0407);
	x87_op_m32(X87_SUB, DSA(0x5ef8));
	x87_fst_m64(SSA(rBP - 0x8), 1);
	IC(5);
	CALL_OWN(0x00f7, 0x0416);
	x87_op_m32(X87_SUB, DSA(0x5ef8));
	x87_fst_m64(SSA(rBP - 0x10), 1);
	IC(5);
	CALL_OWN(0x00f7, 0x0425);
	x87_op_m32(X87_SUB, DSA(0x5ef8));
	x87_fst_m64(SSA(rBP - 0x18), 1);
	x87_fld_m64(SSA(rBP - 0x8));
	x87_op_m64(X87_MUL, SSA(rBP - 0x8));
	x87_fld_m64(SSA(rBP - 0x10));
	x87_op_m64(X87_MUL, SSA(rBP - 0x10));
	x87_reg(6, 0xc1);
	x87_fld_m64(SSA(rBP - 0x18));
	x87_op_m64(X87_MUL, SSA(rBP - 0x18));
	x87_reg(6, 0xc1);
	x87_fst_m64(SSA(rBP - 0x18), 1);
	x87_fld_m64(SSA(rBP - 0x18));
	x87_op_m64(X87_COMP, DSA(0x5efc));
	x87_fstsw_m(SSA(rBP - 0x1a));
	rAX = BPW(-0x1a);
	exec_sahf();
	IC(19);
	if (cond(2)) {
		LOOP(0x0403);
		goto L_0403;
	}
	x87_fld_m64(SSA(rBP - 0x8));
	x87_op_m64(X87_DIV, SSA(rBP - 0x18));
	les_bx(0x6);
	x87_fst_m64(LIN(sES, rBX), 1);
	x87_fld_m64(SSA(rBP - 0x10));
	x87_op_m64(X87_DIV, SSA(rBP - 0x18));
	les_bx(0xa);
	x87_fst_m64(LIN(sES, rBX), 1);
	leave();
	IC(11);
	return retf();
}

/* ---- 2dd4 (shop): the shop and the players/teams screens ("~Players", "~Teams", "%d tank%s") ---- */

/* 2dd4:1686: a shop routine (calls menu_0029, gfx_state_028f, text_0b87, text_0c6d; calls through a pointer) */
int rw_shop_1686(void)
{
	enter(0xc);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x1697);
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(3);
	CALLF(0x2124, 0x0029, 0x16a4);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(0x28);
	push16(0xb4);
	IC(4);
	CALLF_PTR(0xef04, 0x16b0);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = 0xb3;
	rDI = 0x1;
	IC(3);
L_16b9:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	rAX = rSI;
	{ (void)alu_sub(rAX, 0xdc, 0, 2, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_16c4;
	rSI = 0xb4;
	IC(1);
L_16c4:;
	push16(rSI);
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x16ca);
	rCX = pop16();
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x30);
	IC(5);
	if (cond(13))
		goto L_16d8;
	IC(1);
	goto L_178d;
L_16d8:;
	les_bx(0x6);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
	{ (void)alu_sub(rAX, DGW(0xef3e), 0, 2, 0x38); }
	IC(5);
	if (cond(14))
		goto L_16ea;
	IC(1);
	goto L_178d;
L_16ea:;
	les_bx(0x6);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x30);
	IC(4);
	if (cond(13))
		goto L_16f8;
	IC(1);
	goto L_178d;
L_16f8:;
	les_bx(0x6);
	rAX = ESW(0x6);
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
	{ (void)alu_sub(rAX, DGW(0xef3a), 0, 2, 0x38); }
	IC(5);
	if (cond(14))
		goto L_170a;
	IC(1);
	goto L_178d;
L_170a:;
	les_bx(0x6);
	rAX = ESW(0x6);
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
	SET_BPW(-0x6, rAX);
	les_bx(0x6);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
	SET_BPW(-0x8, rAX);
	les_bx(0x6);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x0);
	SET_BPW(-0xa, rAX);
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x3f);
	SET_BPW(-0xc, rAX);
	push16(DGW(0x6e2a));
	push16(BPW(-0xa));
	push16(BPW(-0x8));
	push16(BPW(-0xc));
	IC(21);
	HLINE_PTR(0x174a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	push16(BPW(-0x6));
	push16(BPW(-0xa));
	push16(BPW(-0xc));
	IC(6);
	VLINE_PTR(0x175e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	push16(BPW(-0x6));
	push16(BPW(-0x8));
	push16(BPW(-0xc));
	IC(6);
	HLINE_PTR(0x1772);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	push16(BPW(-0x6));
	push16(BPW(-0xa));
	push16(BPW(-0x8));
	IC(6);
	VLINE_PTR(0x1786);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(3);
	LOOP(0x16b9);
	goto L_16b9;
L_178d:;
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x30);
	IC(6);
	if (cond(13))
		goto L_17a3;
	SET_BPW(-0x2, 0x0);
	IC(1);
L_17a3:;
	les_bx(0x6);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
	SET_BPW(-0x4, rAX);
	rAX = BPW(-0x4);
	{ (void)alu_sub(rAX, DGW(0xef3e), 0, 2, 0x38); }
	IC(7);
	if (cond(14))
		goto L_17be;
	rAX = DGW(0xef3e);
	SET_BPW(-0x4, rAX);
	IC(2);
L_17be:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_17d5;
L_17c2:;
	push16(DGW(0xef2c));
	push16(DGW(0xef3a));
	push16(0);
	push16(rSI);
	IC(5);
	VLINE_PTR(0x17d1);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_17d5:;
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x0);
	{ (void)alu_sub(rAX, rSI, 0, 2, 0x3f); }
	IC(5);
	if (cond(13)) {
		LOOP(0x17c2);
		goto L_17c2;
	}
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_17f8;
L_17e5:;
	push16(DGW(0xef2c));
	push16(rSI);
	push16(BPW(-0x4));
	push16(BPW(-0x2));
	IC(5);
	HLINE_PTR(0x17f4);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_17f8:;
	les_bx(0x6);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x0);
	{ (void)alu_sub(rAX, rSI, 0, 2, 0x3f); }
	IC(5);
	if (cond(13)) {
		LOOP(0x17e5);
		goto L_17e5;
	}
	les_bx(0x6);
	rAX = ESW(0x6);
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
	rSI = rAX;
	IC(5);
	goto L_1825;
L_1812:;
	push16(DGW(0xef2c));
	push16(rSI);
	push16(BPW(-0x4));
	push16(BPW(-0x2));
	IC(5);
	HLINE_PTR(0x1821);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_1825:;
	{ (void)alu_sub(rSI, DGW(0xef3a), 0, 2, 0x3f); }
	IC(2);
	if (cond(14)) {
		LOOP(0x1812);
		goto L_1812;
	}
	les_bx(0x6);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
	rSI = rAX;
	IC(5);
	goto L_184b;
L_1838:;
	push16(DGW(0xef2c));
	push16(DGW(0xef3a));
	push16(0);
	push16(rSI);
	IC(5);
	VLINE_PTR(0x1847);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_184b:;
	{ (void)alu_sub(rSI, DGW(0xef3e), 0, 2, 0x3f); }
	IC(2);
	if (cond(14)) {
		LOOP(0x1838);
		goto L_1838;
	}
	push16(DGW(0xef26));
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x185a);
	rCX = pop16();
	push16(DGW(0x21ee));
	push16(DGW(0x21ec));
	IC(4);
	CALLF(0x4699, 0x0b87, 0x1868);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xef3e);
	rDX = pop16();
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfffc, 0, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	rDI = rAX;
	push16(DGW(0x21ee));
	push16(DGW(0x21ec));
	les_bx(0x6);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(rDI);
	IC(19);
	CALLF(0x4699, 0x0c6d, 0x1897);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(5);
	return retf();
}

/* 2dd4:189e: a shop routine (no calls) */
int rw_shop_189e(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x18ac);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	IC(2);
	goto L_18c3;
L_18b0:;
	rBX = rDX;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ (void)alu_sub(TANK_DS(rBX)->w_22, 0x0, 0, 2, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_18c2;
	rAX = 0x1;
	rBP = pop16();
	IC(3);
	return retf();
L_18c2:;
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	IC(1);
L_18c3:;
	{ (void)alu_sub(rDX, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x18b0);
		goto L_18b0;
	}
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 2dd4:18cf: a shop routine (no calls) */
int rw_shop_18cf(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x18dd);
	(void)alu_sub(DGW(0x6022), 0x1, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_18e8;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
L_18e8:;
	rAX = 0x1;
	rBP = pop16();
	IC(3);
	return retf();
}

/* 2dd4:18ef: a shop routine (calls dlg_2a9b, dlg_2535, dlg_36db, dlg_2c62, dlg_4808, dlg_019c and more) */
int rw_shop_18ef(void)
{
	enter(0x14);
	push16(rSI);
	push16(rDI);
	rDI = BPW(0xe);
	STACK_CHECK(6, 0x1903);
	rDX = BPW(0xc);
	rAX = BPW(0xa);
	SET_DGW(0x5184, rDX);
	SET_DGW(DG_CUR_TANK, rAX);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_BPW(-0xa, rDX);
	SET_BPW(-0xc, rAX);
	les_bx(-0xc);
	SET_ESW(0x16, 0x2dd4);
	SET_ESW(0x14, 0x1686);
	rSI = 0x2;
	push16(0x2dd4);
	push16(0x163b);
	push16(0);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x237a));
	push16(DGW(0x2378));
	push16(0xffff);
	push16(0xffff);
	push16(rDI);
	push16(0xa);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(26);
	CALLF(0x4029, 0x2a9b, 0x1956);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x3f);
	SET_BPW(-0x8, rAX);
	push16(0x2dd4);
	push16(0x163b);
	push16(0x1);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x237e));
	push16(DGW(0x237c));
	push16(0xffff);
	push16(0xffff);
	push16(rDI);
	push16(0xa);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(16);
	CALLF(0x4029, 0x2a9b, 0x1984);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x3f);
	SET_BPW(-0x6, rAX);
	IC(4);
	CALL_OWN(0x189e, 0x198e);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_19e5;
	(void)alu_sub(DGW(DG_CFG_TEAM_MODE), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_19ad;
	push16(0x2dd4);
	push16(0x13dd);
	push16(0);
	push16(0x2dd4);
	push16(0x18cf);
	push16(sDS);
	push16(0x6090);
	IC(8);
	goto L_19c3;
L_19ad:;
	push16(0x2dd4);
	push16(0x13dd);
	push16(0);
	push16(0x2dd4);
	push16(0x18cf);
	push16(DGW(0x220a));
	push16(DGW(0x2208));
	IC(7);
L_19c3:;
	push16(0xffff);
	push16(0xffff);
	push16(rDI);
	push16(0xa);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(7);
	CALLF(0x4029, 0x2a9b, 0x19d5);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x0);
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rDX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	wrs16(LIN(sSS, rBX), rAX);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(7);
L_19e5:;
	(void)alu_sub(DGW(DG_CFG_TEAM_MODE), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_19ef;
	IC(1);
	goto L_1a93;
L_19ef:;
	push16(0x2dd4);
	push16(0x131d);
	push16(0);
	push16(0x4029);
	push16(0x17d0);
	push16(sDS);
	push16(0x6096);
	push16(0xffff);
	push16(0xffff);
	push16(rDI);
	push16(0xa);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(14);
	CALLF(0x4029, 0x2a9b, 0x1a13);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x0);
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rDX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	wrs16(LIN(sSS, rBX), rAX);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	(void)alu_sub(DGW(0x6022), 0x0, 0, 2, 0x3f);
	IC(9);
	if (cond(5))
		goto L_1a93;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff6));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)(rds16(LIN(sSS, rBX)));
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	sES = BPW(0x8);
	rBX = (uint16_t)alu_add(rBX, BPW(0x6), 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x14, sDS);
	SET_ESW(0x12, 0x609f);
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff6));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)(rds16(LIN(sSS, rBX)));
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	sES = BPW(0x8);
	rBX = (uint16_t)alu_add(rBX, BPW(0x6), 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x14));
	push16(ESW(0x12));
	IC(23);
	CALLF(0x4029, 0x2535, 0x1a73);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rDX = (uint16_t)((uint16_t)(rBP + 0xfff6));
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	rBX = (uint16_t)(rds16(LIN(sSS, rBX)));
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	sES = BPW(0x8);
	rBX = (uint16_t)alu_add(rBX, BPW(0x6), 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0xc, rAX);
	IC(11);
L_1a93:;
	push16(0xa);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALLF(0x4029, 0x36db, 0x1aa0);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALLF(0x4029, 0x2c62, 0x1ab0);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(rSI);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(8);
	CALLF(0x4029, 0x4808, 0x1ac4);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_BPW(-0xe, rDX);
	SET_BPW(-0x10, rAX);
	les_bx(-0x10);
	SET_ESW(0x1e, 0x2dd4);
	SET_ESW(0x1c, 0x1666);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_BPW(-0x12, rDX);
	SET_BPW(-0x14, rAX);
	push16(DGW(0xef3a));
	push16(DGW(0xef3e));
	push16(0);
	push16(0);
	push16(BPW(-0x12));
	push16(BPW(-0x14));
	IC(19);
	CALLF(0x4029, 0x019c, 0x1b05);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(0);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALLF(0x4029, 0x045d, 0x1b15);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALLF(0x4029, 0x024c, 0x1b23);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_1b28;
L_1b28:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* ---- 31a8 (score): source file score.cpp: scoring ---- */

/* 31a8:00f3: a score routine (calls 1e1b:00da, crt_1816, score_0459, 052d) */
int rw_score_00f3(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x4);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0104);
	(void)alu_sub(DGW(0xe340), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_010e;
	IC(1);
	goto L_025f;
L_010e:;
	(void)alu_sub(DGW(DG_CFG_SCORING), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_0121;
	SET_BPW(-0x2, 0x0);
	SET_BPW(-0x4, 0x1388);
	IC(3);
	goto L_012f;
L_0121:;
	rAX = DGW(DG_CFG_MAXPLAYERS);
	rAX = (uint16_t)alu_imul(rAX, 0x3e8, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	IC(5);
L_012f:;
	(void)alu_sub(DGW(DG_CFG_TEAM_MODE), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_0174;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_016b;
L_013a:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ (void)alu_sub(TANK_DS(rBX)->in_play, 0x0, 0, 2, 0x8); }
	IC(4);
	if (cond(4))
		goto L_016a;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ uint32_t r = alu_inc(TANK_DS(rBX)->w_ac, 2, 0x0); TANK_DS(rBX)->w_ac = (uint16_t)(r); }
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x3f);
	push16(sDS);
	push16(rAX);
	IC(13);
	CALL_OWN(0x0459, 0x0167);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_016a:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_016b:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x013a);
		goto L_013a;
	}
	IC(1);
	goto L_025d;
L_0174:;
	rDI = 0xffff;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(3);
	goto L_0195;
L_017b:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ (void)alu_sub(TANK_DS(rBX)->in_play, 0x0, 0, 2, 0x8); }
	IC(4);
	if (cond(4))
		goto L_0194;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	rDI = (uint16_t)(TANK_DS(rBX)->team);
	IC(4);
	goto L_019b;
L_0194:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0195:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x017b);
		goto L_017b;
	}
L_019b:;
	{ (void)alu_sub(rDI, 0xffff, 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_01a3;
	IC(1);
	goto L_025f;
L_01a3:;
	{ (void)alu_sub(rDI, 0xa, 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_01aa;
	IC(1);
	goto L_01ba;
L_01aa:;
	push16(0);
	push16(0x40);
	push16(sDS);
	push16(0x6132);
	IC(5);
	CALLF(0x1e1b, 0x00da, 0x01b7);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_01ba:;
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0x16, 2, 0x1);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xe1f0)); uint32_t r = alu_inc(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	a_[3] = 0;
	a_[2] = 0xa;
	a_[1] = BPW(-0x2);
	a_[0] = BPW(-0x4);
	IC(8);
	if (unlikely(!(a_[2] | a_[3])) || lib_due()) { push16(a_[3]); push16(a_[2]); push16(a_[1]); push16(a_[0]); CALLF(0x0110, 0x1816, 0x01d2); } else { GAME_STACK(4, 0x01d2); { uint32_t a_l = (uint32_t)a_[1] << 16 | a_[0], b_l = (uint32_t)a_[3] << 16 | a_[2], v_; game_ldiv_stack((uint16_t)(rSP - 12), 0, a_l, b_l); v_ = game_ldiv(a_l, b_l, 0); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); } }
	push16(rDX);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x16, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xe1ec, 0, 2, 0x3f);
	push16(sDS);
	push16(rAX);
	IC(10);
	CALL_OWN(0x052d, 0x01e3);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x1e);
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0x16, 2, 0x21);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe1ec))));
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	a_[3] = rDX;
	a_[2] = rAX;
	a_[1] = BPW(-0x2);
	a_[0] = BPW(-0x4);
	IC(10);
	if (unlikely(!(a_[2] | a_[3])) || lib_due()) { push16(a_[3]); push16(a_[2]); push16(a_[1]); push16(a_[0]); CALLF(0x0110, 0x1816, 0x01fd); } else { GAME_STACK(4, 0x01fd); { uint32_t a_l = (uint32_t)a_[1] << 16 | a_[0], b_l = (uint32_t)a_[3] << 16 | a_[2], v_; game_ldiv_stack((uint16_t)(rSP - 12), 0, a_l, b_l); v_ = game_ldiv(a_l, b_l, 0); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); } }
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(4);
	goto L_0257;
L_0207:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ (void)alu_sub(TANK_DS(rBX)->team, rDI, 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_0256;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ (void)alu_sub(TANK_DS(rBX)->in_play, 0x0, 0, 2, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_0232;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ uint32_t r = alu_inc(TANK_DS(rBX)->w_ac, 2, 0x0); TANK_DS(rBX)->w_ac = (uint16_t)(r); }
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(6);
	goto L_0243;
L_0232:;
	push16(0);
	push16(0x2);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(5);
	CALLF(0x0110, 0x1816, 0x0241);
	push16(rDX);
	push16(rAX);
	IC(2);
L_0243:;
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x3f);
	push16(sDS);
	push16(rAX);
	IC(8);
	CALL_OWN(0x0459, 0x0253);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_0256:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0257:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0207);
		goto L_0207;
	}
L_025d:;
	IC(1);
	goto L_025f;
L_025f:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 31a8:0263: a score routine (calls player_198d, score_0459) */
int rw_score_0263(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0271);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x8)), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_027b;
	rBP = pop16();
	IC(2);
	return retf();
L_027b:;
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALLF(0x2b26, 0x198d, 0x028c);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_02b6;
	(void)alu_sub(DGW(DG_CFG_SCORING), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_02a1;
	push16(0);
	push16(0x1f4);
	IC(3);
	goto L_02a6;
L_02a1:;
	push16(0);
	push16(0xfa0);
	IC(2);
L_02a6:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALL_OWN(0x0459, 0x02b1);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(2);
	goto L_02e0;
L_02b6:;
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	{ (void)alu_sub(rDX, BPW(0xc), 0, 2, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_02c6;
	{ (void)alu_sub(rAX, BPW(0xa), 0, 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_02cd;
L_02c6:;
	push16(0xffff);
	push16(0xf830);
	IC(3);
	goto L_02d2;
L_02cd:;
	push16(0xffff);
	push16(0xfa24);
	IC(2);
L_02d2:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALL_OWN(0x0459, 0x02dd);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_02e0:;
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	{ (void)alu_sub(rDX, BPW(0xc), 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_02f0;
	{ (void)alu_sub(rAX, BPW(0xa), 0, 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_0304;
L_02f0:;
	les_bx(0x6);
	rAX = ESW(0xa0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0xa);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0052)); uint32_t r = alu_add(rd16(A), 0x5, 0, 2, 0x3f); wr16(A, (uint16_t)(r)); }
	IC(6);
L_0304:;
	rBP = pop16();
	IC(2);
	return retf();
}

/* 31a8:0308: a score routine (calls player_198d, lxmul, crt_1816, score_0459) */
int rw_score_0308(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0316);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x8)), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0320;
	rBP = pop16();
	IC(2);
	return retf();
L_0320:;
	rAX = BPW(0x12);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_0332;
	{ (void)alu_sub(rAX, 0x1, 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_032f;
	IC(1);
	goto L_03b3;
L_032f:;
	IC(1);
	goto L_042e;
L_0332:;
	(void)alu_sub(DGW(DG_CFG_SCORING), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_03b1;
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALLF(0x2b26, 0x198d, 0x034a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_0373;
	rCX = BPW(0x10);
	rBX = BPW(0xe);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x3f);
	rAX = 0x1e;
	IC(5);
	GAME_STACK_PUSHED(0x0361); { uint32_t p_ = game_lxmul((uint32_t)rDX << 16 | rAX, (uint32_t)rCX << 16 | rBX); rAX = (uint16_t)p_; rDX = (uint16_t)(p_ >> 16); }
	push16(rDX);
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(7);
	CALL_OWN(0x0459, 0x036e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_03b1;
L_0373:;
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	{ (void)alu_sub(rDX, BPW(0xc), 0, 2, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_0383;
	{ (void)alu_sub(rAX, BPW(0xa), 0, 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_03b1;
L_0383:;
	push16(0);
	push16(0x2);
	rCX = BPW(0x10);
	rBX = BPW(0xe);
	rDX = 0xffff;
	rAX = 0xffe2;
	IC(7);
	GAME_STACK_PUSHED(0x0398); { uint32_t p_ = game_lxmul((uint32_t)rDX << 16 | rAX, (uint32_t)rCX << 16 | rBX); rAX = (uint16_t)p_; rDX = (uint16_t)(p_ >> 16); }
	push16(rDX);
	push16(rAX);
	IC(3);
	CALLF(0x0110, 0x1816, 0x039f);
	push16(rDX);
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(7);
	CALL_OWN(0x0459, 0x03ac);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_03b1;
L_03b1:;
	IC(1);
	goto L_042e;
L_03b3:;
	(void)alu_sub(DGW(DG_CFG_SCORING), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_042c;
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALLF(0x2b26, 0x198d, 0x03cb);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_03ee;
	rDX = BPW(0x10);
	rAX = BPW(0xe);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x1f);
	rDX = (uint16_t)alu_shift(21, rDX, 1, 2, 0x21);
	push16(rDX);
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(11);
	CALL_OWN(0x0459, 0x03e9);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_042c;
L_03ee:;
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	{ (void)alu_sub(rDX, BPW(0xc), 0, 2, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_03fe;
	{ (void)alu_sub(rAX, BPW(0xa), 0, 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_042c;
L_03fe:;
	push16(0);
	push16(0x2);
	rCX = BPW(0x10);
	rBX = BPW(0xe);
	rDX = 0xffff;
	rAX = 0xfffe;
	IC(7);
	GAME_STACK_PUSHED(0x0413); { uint32_t p_ = game_lxmul((uint32_t)rDX << 16 | rAX, (uint32_t)rCX << 16 | rBX); rAX = (uint16_t)p_; rDX = (uint16_t)(p_ >> 16); }
	push16(rDX);
	push16(rAX);
	IC(3);
	CALLF(0x0110, 0x1816, 0x041a);
	push16(rDX);
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(7);
	CALL_OWN(0x0459, 0x0427);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_042c;
L_042c:;
	IC(1);
	goto L_042e;
L_042e:;
	rBP = pop16();
	IC(2);
	return retf();
}

/* 31a8:0459: a score routine (calls crt_2d25, bigint_01bc, listh_090a, bigint_00e3, listh_0166, 052d) */
int rw_score_0459(void)
{
	enter(0x26);
	STACK_CHECK(3, 0x0468);
	rAX = 0x31a8;
	rBX = 0x44b;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x0473);
	(void)alu_sub(DGW(DG_CFG_TEAM_MODE), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0497;
	push16(BPW(0xc));
	push16(BPW(0xa));
	les_bx(0x6);
	rAX = ESW(0x30);
	rAX = (uint16_t)alu_imul(rAX, 0x16, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xe1ec, 0, 2, 0x3f);
	push16(sDS);
	push16(rAX);
	IC(11);
	CALL_OWN(0x052d, 0x0494);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(1);
L_0497:;
	SET_BPW(-0x1a, 0x6);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x01bc, 0x04ac);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(sSS);
	push16(rAX);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0xba, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(12);
	CALLF(0x1199, 0x090a, 0x04c8);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x04d7);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x04e6);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(6);
	CALLF(0x1199, 0x0166, 0x04fa);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = BPW(-0x26);
	wrs16(LIN(sSS, 0x0014), rAX);
	leave();
	IC(5);
	return retf();
}

/* ---- 326d (shark): source file shark.cpp: a computer player kind ---- */

/* 326d:000c: a shark routine (calls ai_331d_007e, 1e1b:00da, random, player_1648, lxmul, crt_1421 and more; floating point) */
int rw_shark_000c(void)
{
	enter(0x1e);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x001d);
	SET_BPW(-0xa, 0x0);
	(void)alu_sub(DGW(0x5154), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0037;
	(void)alu_sub(DGW(0x5154), 0x3, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_0048;
	(void)alu_sub(DGW(0x5154), 0x4, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0048;
L_0037:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x331d, 0x007e, 0x0042);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_023d;
L_0048:;
	les_bx(0x6);
	rDX = ESW(0xb0);
	rAX = ESW(0xae);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0x2)), 2, 0x8);
	IC(8);
	if (cond(4))
		goto L_0070;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0018)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(3);
	if (cond(4))
		goto L_0070;
	IC(1);
	goto L_010a;
L_0070:;
	les_bx(0x6);
	SET_ESW(0x38, 0x0);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(5);
	goto L_0091;
L_007f:;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x007a)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(6);
	if (cond(5))
		goto L_0090;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(1);
L_0090:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0091:;
	{ (void)alu_sub(rSI, DGW(0xe340), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x007f);
		goto L_007f;
	}
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x3f);
	IC(2);
	if (cond(14))
		goto L_009d;
	IC(1);
	goto L_00ad;
L_009d:;
	push16(0);
	push16(0x20);
	push16(sDS);
	push16(0x615a);
	IC(5);
	CALLF(0x1e1b, 0x00da, 0x00aa);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(1);
L_00ad:;
	push16(rDI);
	IC(2);
	CALLF(0x2d09, 0x048b, 0x00b3);
	rCX = pop16();
	SET_BPW(-0xc, rAX);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	IC(7);
	goto L_00f4;
L_00c5:;
	les_bx(-0x8);
	rAX = ESW(0xa0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x007a)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(7);
	if (cond(5))
		goto L_00f4;
	{ uint32_t A = SSA(rBP - 0xc); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = BPW(-0xc);
	{ (void)alu_sub(rAX, 0xffff, 0, 2, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_00f4;
	rDX = BPW(-0x6);
	rAX = BPW(-0x8);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	IC(5);
	goto L_010a;
L_00f4:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff6));
	push16(rAX);
	IC(7);
	CALLF(0x2b26, 0x1648, 0x0103);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(5)) {
		LOOP(0x00c5);
		goto L_00c5;
	}
L_010a:;
	les_bx(0x6);
	rAX = ESW(0x3a);
	les_bx(0x6);
	{ (void)alu_sub(rAX, ESW(0xe), 0, 2, 0x8); }
	IC(5);
	if (cond(5))
		goto L_012d;
	les_bx(0x6);
	rAX = ESW(0x3c);
	les_bx(0x6);
	{ (void)alu_sub(rAX, ESW(0x10), 0, 2, 0x3f); }
	IC(5);
	if (cond(5))
		goto L_012d;
	IC(1);
	goto L_022d;
L_012d:;
	les_bx(-0x4);
	rAX = ESW(0xe);
	les_bx(0x6);
	rAX = (uint16_t)alu_sub(rAX, ESW(0xe), 0, 2, 0x0);
	SET_BPW(-0x16, rAX);
	x87_fild_m16(SSA(rBP - 0x16));
	les_bx(0x6);
	rAX = ESW(0x10);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xef40), 0, 2, 0x0);
	SET_BPW(-0x16, rAX);
	x87_fild_m16(SSA(rBP - 0x16));
	x87_reg(6, 0xc9);
	les_bx(0x6);
	rAX = ESW(0xe);
	SET_BPW(-0x16, rAX);
	x87_fild_m16(SSA(rBP - 0x16));
	x87_reg(6, 0xc1);
	x87_fst_m64(SSA(rBP - 0x14), 1);
	les_bx(-0x4);
	rAX = ESW(0x10);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xef40), 0, 2, 0x0);
	les_bx(0x6);
	rDX = ESW(0x10);
	rDX = (uint16_t)alu_sub(rDX, DGW(0xef40), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rDX, 0, 2, 0x0);
	SET_BPW(-0x16, rAX);
	x87_fild_m16(SSA(rBP - 0x16));
	x87_op_m64(X87_DIVR, SSA(rBP - 0x14));
	x87_fst_m64(SSA(rBP - 0x14), 1);
	les_bx(0x6);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_ESW(0xb0, rDX);
	SET_ESW(0xae, rAX);
	les_bx(0x6);
	rCX = ESW(0xa4);
	rBX = ESW(0xa2);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x3f);
	rAX = 0xa;
	IC(42);
	GAME_STACK_PUSHED(0x01c1); { uint32_t p_ = game_lxmul((uint32_t)rDX << 16 | rAX, (uint32_t)rCX << 16 | rBX); rAX = (uint16_t)p_; rDX = (uint16_t)(p_ >> 16); }
	les_bx(0x6);
	SET_ESW(0x34, rAX);
	x87_fld_m64(SSA(rBP - 0x14));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x2a), 1);
	les_bx(0x6);
	rAX = ESW(0x10);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xef40), 0, 2, 0x0);
	SET_BPW(-0x16, rAX);
	x87_fild_m16(SSA(rBP - 0x16));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x32), 1);
	IC(15);
	CALLF(0x0110, 0x1421, 0x01f5);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x1e), 1);
	x87_fld_m64(SSA(rBP - 0x1e));
	x87_op_m64(X87_MUL, DSA(0x6164));
	IC(5);
	CALLF(0x0110, 0x14df, 0x020a);
	les_bx(0x6);
	SET_ESW(0x32, rAX);
	les_bx(-0x4);
	rAX = ESW(0xe);
	les_bx(0x6);
	SET_ESW(0x3a, rAX);
	les_bx(-0x4);
	rAX = ESW(0x10);
	les_bx(0x6);
	SET_ESW(0x3c, rAX);
	IC(10);
L_022d:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x12c5, 0x0abc, 0x0238);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_023d;
L_023d:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 326d:0241: a shark routine (no calls) */
int rw_shark_0241(void)
{
	enter(0x8);
	STACK_CHECK(3, 0x0250);
	(void)alu_sub(DGW(0x5154), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0265;
	(void)alu_sub(DGW(0x5154), 0x4, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_0267;
	(void)alu_sub(DGW(0x5154), 0x3, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0267;
L_0265:;
	leave();
	IC(2);
	return retf();
L_0267:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00ae)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0018)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_0278;
	leave();
	IC(2);
	return retf();
L_0278:;
	les_bx(0x6);
	rAX = ESW(0xe);
	les_bx(0x6);
	rAX = (uint16_t)alu_sub(rAX, ESW(0xe), 0, 2, 0x0);
	SET_BPW(-0x6, rAX);
	rAX = BPW(-0x6);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	les_bx(0x6);
	rAX = ESW(0xe);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xe346), 0, 2, 0x0);
	SET_BPW(-0x8, rAX);
	rAX = BPW(-0x8);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	SET_BPW(-0x4, rAX);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0038)); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0038)); (void)alu_sub(rd16(A), 0x4, 0, 2, 0x3f); }
	IC(24);
	if (cond(14))
		goto L_02da;
	les_bx(0x6);
	SET_ESW(0x38, 0x0);
	les_bx(0x6);
	SET_ESW(0xb0, 0x0);
	SET_ESW(0xae, 0x0);
	leave();
	IC(7);
	return retf();
L_02da:;
	rAX = BPW(-0x4);
	{ (void)alu_sub(rAX, BPW(-0x2), 0, 2, 0x38); }
	IC(3);
	if (cond(14))
		goto L_0308;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0032)); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0032)); (void)alu_sub(rd16(A), 0x5a, 0, 2, 0x3f); }
	IC(5);
	if (cond(5))
		goto L_0306;
	les_bx(0x6);
	SET_ESW(0xb0, 0x0);
	SET_ESW(0xae, 0x0);
	leave();
	IC(5);
	return retf();
L_0306:;
	leave();
	IC(2);
	return retf();
L_0308:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00ae)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x10);
	{ (void)alu_sub(rAX, DGW(0xe348), 0, 2, 0x3f); }
	IC(5);
	if (cond(14))
		goto L_031c;
	leave();
	IC(2);
	return retf();
L_031c:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0032)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_0339;
	les_bx(0x6);
	SET_ESW(0xb0, 0x0);
	SET_ESW(0xae, 0x0);
	leave();
	IC(5);
	return retf();
L_0339:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0032)); uint32_t r = alu_dec(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	leave();
	IC(4);
	return retf();
}

/* ---- 331d (ai_331d): computer player helper (called by shark.cpp) ---- */

/* 331d:0004: a ai_331d routine (calls through a pointer) */
int rw_ai_331d_0004(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x0013);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	GETPIXEL_PTR(0x001d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = rAX;
	{ (void)alu_sub(rSI, 0x50, 0, 2, 0x30); }
	IC(4);
	if (cond(12))
		goto L_0031;
	{ (void)alu_sub(rSI, 0x68, 0, 2, 0x38); }
	IC(2);
	if (cond(15))
		goto L_0031;
	rAX = 0x1;
	IC(2);
	goto L_0033;
L_0031:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_0033:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0041;
	SET_DGW(0xec8a, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	goto L_0046;
L_0041:;
	rAX = 0x1;
	IC(2);
	goto L_0046;
L_0046:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 331d:0049: a ai_331d routine (calls path_follow) */
int rw_ai_331d_0049(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0057);
	SET_DGW(0xec8a, 0x1);
	push16(0x331d);
	push16(0x4);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(8);
	CALLF(0x182b, 0x0733, 0x0074);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	rAX = DGW(0xec8a);
	rBP = pop16();
	IC(4);
	return retf();
}

/* 331d:007e: a ai_331d routine (calls ai_3c7b_0007, lxmul, crt_1421, ftol, physics_05e9, aicom_0abc and more; floating point) */
int rw_ai_331d_007e(void)
{
	enter(0x3a);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x008f);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	SET_BPW(-0x8, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(4);
	goto L_0168;
L_009b:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ (void)alu_sub(TANK_DS(rBX)->in_play, 0x0, 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_00ab;
	IC(1);
	goto L_0167;
L_00ab:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	rAX = (uint16_t)(TANK_DS(rBX)->w_10);
	les_bx(0x6);
	{ (void)alu_sub(rAX, ESW(0x10), 0, 2, 0x38); }
	IC(6);
	if (cond(14))
		goto L_00c1;
	IC(1);
	goto L_0167;
L_00c1:;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x007a)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(6);
	if (cond(4))
		goto L_00d4;
	IC(1);
	goto L_0167;
L_00d4:;
	rBX = rDI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffda));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	wrs16(LIN(sSS, rBX), rSI);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	les_bx(0x6);
	rAX = ESW(0xe);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ (void)alu_sub(rAX, TANK_DS(rBX)->w_0e, 0, 2, 0x30); }
	IC(12);
	if (cond(13))
		goto L_00fb;
	SET_BPW(-0xc, 0x1);
	IC(2);
	goto L_0100;
L_00fb:;
	SET_BPW(-0xc, 0xffff);
	IC(1);
L_0100:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	rAX = (uint16_t)(TANK_DS(rBX)->w_10);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	push16((uint16_t)(TANK_DS(rBX)->w_0e));
	les_bx(0x6);
	rAX = ESW(0x10);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x6), 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0xe);
	les_bx(0x6);
	push16(rAX);
	rAX = ESW(0x4);
	alu_mul1(1, BPW(-0xc), 2, 0x0);
	rDX = pop16();
	rDX = (uint16_t)alu_add(rDX, rAX, 0, 2, 0x3f);
	push16(rDX);
	IC(24);
	CALL_OWN(0x0049, 0x013f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_0159;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffc6));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	wrs16(LIN(sSS, rBX), 0x1);
	{ uint32_t A = SSA(rBP - 0x8); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(7);
	goto L_0167;
L_0159:;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffc6));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	wrs16(LIN(sSS, rBX), 0x0);
	IC(5);
L_0167:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0168:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_0171;
	IC(1);
	LOOP(0x009b);
	goto L_009b;
L_0171:;
	(void)alu_sub(BPW(-0x8), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_017f;
	SET_DGW(0xec88, 0x0);
	IC(2);
	goto L_0185;
L_017f:;
	SET_DGW(0xec88, 0x1);
	IC(1);
L_0185:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_01ae;
	les_bx(0x6);
	rDX = DGW(0x02f0);
	rAX = DGW(0x02ee);
	SET_ESW(0x90, rDX);
	SET_ESW(0x8e, rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(8);
	CALLF(0x3c7b, 0x0007, 0x01a8);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_037c;
L_01ae:;
	les_bx(0x6);
	rDX = ESW(0x90);
	rAX = ESW(0x8e);
	{ (void)alu_sub(rDX, DGW(0x02e8), 0, 2, 0x8); }
	IC(5);
	if (cond(5))
		goto L_01c7;
	{ (void)alu_sub(rAX, DGW(0x02e6), 0, 2, 0x8); }
	IC(2);
	if (cond(4))
		goto L_01d8;
L_01c7:;
	les_bx(0x6);
	SET_ESW(0x90, 0x0);
	SET_ESW(0x8e, 0x0);
	IC(3);
L_01d8:;
	SET_BPW(-0x6, 0x2710);
	rAX = BPW(-0x26);
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x0);
	SET_BPW(-0x2, sDS);
	SET_BPW(-0x4, rAX);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(8);
	goto L_0250;
L_01f1:;
	(void)alu_sub(BPW(-0x8), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_0206;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffc6));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sSS, rBX); (void)alu_sub(rds16(A), 0x0, 0, 2, 0x8); }
	IC(6);
	if (cond(4))
		goto L_024f;
L_0206:;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffda));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)(rds16(LIN(sSS, rBX)));
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	rAX = (uint16_t)(TANK_DS(rBX)->w_0e);
	les_bx(0x6);
	rAX = (uint16_t)alu_sub(rAX, ESW(0xe), 0, 2, 0x0);
	SET_BPW(-0x12, rAX);
	rAX = BPW(-0x12);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rCX = rAX;
	{ (void)alu_sub(rCX, BPW(-0x6), 0, 2, 0x30); }
	IC(17);
	if (cond(13))
		goto L_024f;
	SET_BPW(-0x6, rCX);
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffda));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rds16(LIN(sSS, rBX)));
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x0);
	SET_BPW(-0x2, sDS);
	SET_BPW(-0x4, rAX);
	IC(10);
L_024f:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0250:;
	{ (void)alu_sub(rSI, rDI, 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x01f1);
		goto L_01f1;
	}
	les_bx(0x6);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_ESW(0xb0, rDX);
	SET_ESW(0xae, rAX);
	les_bx(0x6);
	rCX = ESW(0xa4);
	rBX = ESW(0xa2);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x3f);
	rAX = 0xa;
	IC(11);
	GAME_STACK_PUSHED(0x027e); { uint32_t p_ = game_lxmul((uint32_t)rDX << 16 | rAX, (uint32_t)rCX << 16 | rBX); rAX = (uint16_t)p_; rDX = (uint16_t)(p_ >> 16); }
	les_bx(0x6);
	SET_ESW(0x34, rAX);
	les_bx(0x6);
	rAX = ESW(0x10);
	les_bx(-0x4);
	rAX = (uint16_t)alu_sub(rAX, ESW(0x10), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x0);
	SET_BPW(-0xa, rAX);
	les_bx(-0x4);
	rAX = ESW(0xe);
	les_bx(0x6);
	rAX = (uint16_t)alu_sub(rAX, ESW(0xe), 0, 2, 0x0);
	SET_BPW(-0x10, rAX);
	x87_fild_m16(SSA(rBP - 0x10));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x46), 1);
	rAX = BPW(-0xa);
	SET_BPW(-0x10, rAX);
	x87_fild_m16(SSA(rBP - 0x10));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x4e), 1);
	IC(24);
	CALLF(0x0110, 0x1421, 0x02cf);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	x87_op_m64(X87_MUL, DSA(0x6210));
	IC(3);
	CALLF(0x0110, 0x14df, 0x02dc);
	les_bx(0x6);
	SET_ESW(0x32, rAX);
	IC(2);
L_02e3:;
	push16(0x1);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00ae)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x10));
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00ae)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0xe));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(10);
	CALLF(0x1f60, 0x05e9, 0x0308);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	SET_BPW(-0xe, rAX);
	(void)alu_sub(BPW(-0xe), 0x0, 0, 2, 0x30);
	IC(4);
	if (cond(13))
		goto L_032e;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0032)); (void)alu_sub(rd16(A), 0x5a, 0, 2, 0x30); }
	IC(3);
	if (cond(13))
		goto L_0327;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0032)); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(3);
	goto L_032e;
L_0327:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0032)); uint32_t r = alu_dec(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(2);
L_032e:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0032)); (void)alu_sub(rd16(A), 0x5a, 0, 2, 0x8); }
	IC(3);
	if (cond(5))
		goto L_0361;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00ae)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xa0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	SET_ESW(0x7a, 0x1);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(11);
	CALL_OWN(0x007e, 0x035c);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_037c;
L_0361:;
	(void)alu_sub(BPW(-0xe), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(14))
		goto L_0369;
	IC(1);
	goto L_036c;
L_0369:;
	IC(1);
	LOOP(0x02e3);
	goto L_02e3;
L_036c:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x12c5, 0x0abc, 0x0377);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_037c;
L_037c:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 331d:0380: a ai_331d routine (no calls) */
int rw_ai_331d_0380(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x038e);
	les_bx(0x6);
	rAX = ESW(0x8e);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(ESW(0x90)), 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_03cb;
	les_bx(0x6);
	rDX = ESW(0x90);
	rAX = ESW(0x8e);
	{ (void)alu_sub(rDX, DGW(0x02e8), 0, 2, 0x3f); }
	IC(5);
	if (cond(5))
		goto L_03b6;
	{ (void)alu_sub(rAX, DGW(0x02e6), 0, 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_03cb;
L_03b6:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x008e)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	IC(5);
	{ uint32_t a_ = LIN(sES, (uint16_t)(rBX + 0xc)); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x03c8); }
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_03cb:;
	rBP = pop16();
	IC(2);
	return retf();
}

/* ---- 3561 (fx_3561): effect with sound ---- */

/* 3561:000f: a fx_3561 routine (calls random, crt_a281, fx_0590, coord_00a1, sfx_0078) */
int rw_fx_3561_000f(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x6);
	push16(rSI);
	push16(rDI);
	rSI = BPW(0xa);
	STACK_CHECK(6, 0x0023);
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0039;
	a_[0] = 0x32;
	IC(2);
	GAME_STACK(1, 0x0031); rAX = game_random(a_[0]);
	rCX = a_[0];
	push16(rAX);
	IC(3);
	CALLF(0x0110, 0xa281, 0x0038);
	rCX = pop16();
	IC(1);
L_0039:;
	rDI = 0x1;
	IC(2);
	goto L_0069;
L_003e:;
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x14, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rSI, 2))) { IC(3); BAIL_RW(0x0044); }
	rDX = 0xdc;
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x1);
	SET_BPW(-0x2, rDX);
	push16(BPW(-0x2));
	push16(0xf0);
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	push16(rAX);
	push16(rDI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(16);
	CALLF(0x3d80, 0x0590, 0x0065);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(2);
L_0069:;
	{ (void)alu_sub(rDI, rSI, 0, 2, 0x3f); }
	IC(2);
	if (cond(14)) {
		LOOP(0x003e);
		goto L_003e;
	}
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(rSI);
	push16(rSI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(11);
	CALLF(0x3edc, 0x00a1, 0x0084);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x0);
	rAX = BPW(-0x4);
	{ (void)alu_sub(rAX, DGW(0xecc4), 0, 2, 0x38); }
	IC(4);
	if (cond(14))
		goto L_0096;
	rAX = BPW(-0x4);
	SET_DGW(0xecc4, rAX);
	IC(2);
L_0096:;
	rAX = BPW(-0x6);
	{ (void)alu_sub(rAX, DGW(0xecc6), 0, 2, 0x38); }
	IC(3);
	if (cond(14))
		goto L_00a5;
	rAX = BPW(-0x6);
	SET_DGW(0xecc6, rAX);
	IC(2);
L_00a5:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(15);
	CALLF(0x3edc, 0x00a1, 0x00c4);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x0);
	rAX = BPW(-0x4);
	{ (void)alu_sub(rAX, DGW(0xecc0), 0, 2, 0x30); }
	IC(4);
	if (cond(13))
		goto L_00d6;
	rAX = BPW(-0x4);
	SET_DGW(0xecc0, rAX);
	IC(2);
L_00d6:;
	rAX = BPW(-0x6);
	{ (void)alu_sub(rAX, DGW(0xecc2), 0, 2, 0x3f); }
	IC(3);
	if (cond(13))
		goto L_00e5;
	rAX = BPW(-0x6);
	SET_DGW(0xecc2, rAX);
	IC(2);
L_00e5:;
	push16(rSI);
	push16(BPW(0x6));
	IC(3);
	CALLF(0x173c, 0x0078, 0x00ee);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(5);
	return retf();
}

/* 3561:00f5: a fx_3561 routine (calls sky_point; calls through a pointer) */
int rw_fx_3561_00f5(void)
{
	enter(0x2);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0106);
	rAX = DGW(0xecc0);
	rAX = (uint16_t)alu_add(rAX, BPW(0x6), 0, 2, 0x0);
	rSI = rAX;
	rAX = DGW(0xecc2);
	rAX = (uint16_t)alu_add(rAX, BPW(0x8), 0, 2, 0x0);
	rDI = rAX;
	{ (void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x30); }
	IC(8);
	if (cond(12))
		goto L_0122;
	{ (void)alu_sub(rSI, DGW(0xef3c), 0, 2, 0x3f); }
	IC(2);
	if (cond(14))
		goto L_014e;
L_0122:;
	(void)alu_sub(DGW(0x510e), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_012b;
	IC(1);
	goto L_016b;
L_012b:;
	{ (void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_0141;
	rAX = DGW(0xef42);
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rDX = DGW(0xef3c);
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x3f);
	rSI = rDX;
	IC(7);
	goto L_014e;
L_0141:;
	rAX = rSI;
	rAX = (uint16_t)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xef42), 0, 2, 0x1);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	rSI = rAX;
	IC(5);
L_014e:;
	push16(rDI);
	push16(rSI);
	IC(3);
	GETPIXEL_PTR(0x0154);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	(void)alu_sub(BPW(-0x2), 0xaa, 0, 2, 0x3f);
	IC(4);
	if (cond(12))
		goto L_016b;
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF(0x33d2, 0x1519, 0x0168);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_016b:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 3561:016f: a fx_3561 routine (calls random, cos, ftol, sin, coord_00a1, crt_a2b1 and more; floating point; calls through a pointer) */
int rw_fx_3561_016f(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x1c);
	push16(rSI);
	push16(rDI);
	rDI = BPW(0x6);
	STACK_CHECK(6, 0x0183);
	rAX = rDI;
	SET_DGW(0xecc4, rAX);
	SET_DGW(0xecc0, rAX);
	rAX = BPW(0x8);
	SET_DGW(0xecc6, rAX);
	SET_DGW(0xecc2, rAX);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(8);
	goto L_01c5;
L_0198:;
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x3f, 2, 0x0);
	rBX = 0x13;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(4); BAIL_RW(0x01a1); }
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x3f, 2, 0x0);
	rBX = 0x13;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(10); BAIL_RW(0x01ad); }
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x3f, 2, 0x21);
	rBX = 0x13;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(16); BAIL_RW(0x01b9); }
	push16(rAX);
	push16(rSI);
	IC(20);
	CALLF_PTR(0xef08, 0x01c1);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_01c5:;
	{ (void)alu_sub(rSI, 0x14, 0, 2, 0x3e); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0198);
		goto L_0198;
	}
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0207;
L_01ce:;
	rAX = 0x13;
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x0);
	rAX = (uint16_t)alu_imul(rAX, 0x3f, 2, 0x0);
	rBX = 0x13;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(5); BAIL_RW(0x01da); }
	push16(rAX);
	rAX = 0x13;
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x0);
	rAX = (uint16_t)alu_imul(rAX, 0x3f, 2, 0x0);
	rBX = 0x13;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(12); BAIL_RW(0x01e9); }
	push16(rAX);
	rAX = 0x13;
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x1e);
	rAX = (uint16_t)alu_imul(rAX, 0x3f, 2, 0x21);
	rBX = 0x13;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(19); BAIL_RW(0x01f8); }
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0014));
	push16(rAX);
	IC(24);
	CALLF_PTR(0xef08, 0x0203);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_0207:;
	{ (void)alu_sub(rSI, 0x14, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x01ce);
		goto L_01ce;
	}
	push16(0x28);
	push16(0xc8);
	IC(3);
	CALLF_PTR(0xeefc, 0x0215);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(0x1e);
	push16(BPW(0x8));
	push16(rDI);
	IC(6);
	CALL_OWN(0x000f, 0x0222);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rSI = 0x14;
	IC(3);
	goto L_02e1;
L_022b:;
	SET_BPW(-0x2, 0x0);
	IC(2);
	goto L_02d7;
L_0233:;
	rAX = 0x14;
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x14, 0, 2, 0x3f);
	a_[0] = rAX;
	IC(5);
	GAME_STACK(1, 0x0241); rAX = game_random(a_[0]);
	rCX = a_[0];
	SET_BPW(-0x1c, rAX);
	x87_fild_m16(SSA(rBP - 0x1c));
	x87_fst_m64(SSA(rBP - 0x12), 1);
	a_[0] = 0x168;
	IC(7);
	GAME_STACK(1, 0x0257); rAX = game_random(a_[0]);
	rCX = a_[0];
	SET_BPW(-0x1c, rAX);
	x87_fild_m16(SSA(rBP - 0x1c));
	x87_op_m64(X87_MUL, DSA(0x6274));
	x87_fst_m64(SSA(rBP - 0x1a), 1);
	x87_fld_m64(SSA(rBP - 0x1a));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x28), 1);
	IC(10);
	CALLF(0x0110, 0x13d1, 0x027a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	x87_op_m64(X87_MUL, SSA(rBP - 0x12));
	IC(3);
	GAME_STACK_PUSHED(0x0286); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	SET_BPW(-0x8, rAX);
	x87_fld_m64(SSA(rBP - 0x1a));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x28), 1);
	IC(6);
	CALLF(0x0110, 0x1204, 0x029b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	x87_op_m64(X87_MUL, SSA(rBP - 0x12));
	IC(3);
	GAME_STACK_PUSHED(0x02a7); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	SET_BPW(-0xa, rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(BPW(-0xa));
	push16(BPW(-0x8));
	push16(BPW(0x8));
	push16(rDI);
	IC(12);
	CALLF(0x3edc, 0x00a1, 0x02c3);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(rSI);
	push16(BPW(-0x6));
	push16(BPW(-0x4));
	IC(6);
	CALL_OWN(0x000f, 0x02d1);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(2);
L_02d7:;
	(void)alu_sub(BPW(-0x2), 0x4, 0, 2, 0x30);
	IC(2);
	if (cond(13))
		goto L_02e0;
	IC(1);
	LOOP(0x0233);
	goto L_0233;
L_02e0:;
	rSI = (uint16_t)alu_dec(rSI, 2, 0x0);
	IC(1);
L_02e1:;
	{ (void)alu_sub(rSI, 0x5, 0, 2, 0x38); }
	IC(2);
	if (cond(14))
		goto L_02e9;
	IC(1);
	LOOP(0x022b);
	goto L_022b;
L_02e9:;
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_02f5;
	IC(1);
	CALLF(0x0110, 0xa2b1, 0x02f5);
L_02f5:;
	{ uint32_t A = DSA(0xecc0); uint32_t r = alu_dec(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	{ uint32_t A = DSA(0xecc4); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	{ uint32_t A = DSA(0xecc2); uint32_t r = alu_dec(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	{ uint32_t A = DSA(0xecc6); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = DGW(0xecc2);
	{ (void)alu_sub(rAX, DGW(0xef40), 0, 2, 0x30); }
	IC(7);
	if (cond(13))
		goto L_0314;
	rAX = DGW(0xef40);
	SET_DGW(0xecc2, rAX);
	IC(2);
L_0314:;
	rAX = DGW(0xecc6);
	{ (void)alu_sub(rAX, DGW(0xef38), 0, 2, 0x38); }
	IC(3);
	if (cond(14))
		goto L_0323;
	rAX = DGW(0xef38);
	SET_DGW(0xecc6, rAX);
	IC(2);
L_0323:;
	rAX = DGW(0xecc6);
	{ (void)alu_sub(rAX, DGW(0xef40), 0, 2, 0x30); }
	IC(3);
	if (cond(13))
		goto L_0332;
	rAX = DGW(0xef40);
	SET_DGW(0xecc6, rAX);
	IC(2);
L_0332:;
	rAX = DGW(0xecc2);
	{ (void)alu_sub(rAX, DGW(0xef38), 0, 2, 0x38); }
	IC(3);
	if (cond(14))
		goto L_0341;
	rAX = DGW(0xef38);
	SET_DGW(0xecc2, rAX);
	IC(2);
L_0341:;
	push16(0x3561);
	push16(0xf5);
	rAX = DGW(0xecc6);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xecc2), 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xecc4);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xecc0), 0, 2, 0x1);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	push16(rAX);
	IC(11);
	CALLF(0x176a, 0x0027, 0x035e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(5);
	return retf();
}

/* ---- 35c2 (ai_35c2): computer player helper ---- */

/* 35c2:000a: a ai_35c2 routine (calls physics_05e9, 1b5a:06fc, lxmul) */
int rw_ai_35c2_000a(void)
{
	enter(0x4);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x001b);
	(void)alu_sub(DGW(0x5154), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_002e;
	(void)alu_sub(DGW(0x5154), 0x1, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_002e;
	rAX = 0x1;
	IC(2);
	goto L_0030;
L_002e:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_0030:;
	SET_BPW(-0x2, rAX);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x3f);
	IC(2);
L_0035:;
	push16(0x1);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00ae)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x10));
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00ae)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0xe));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(10);
	CALLF(0x1f60, 0x05e9, 0x005a);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	rDI = rAX;
	{ (void)alu_sub(rDI, 0xffff, 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_0083;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(0x1), 2, 0x0);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0032)); (void)alu_sub(rd16(A), 0x5a, 0, 2, 0x30); }
	IC(4);
	if (cond(13))
		goto L_007a;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0032)); uint32_t r = alu_dec(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(3);
	goto L_0081;
L_007a:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0032)); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(2);
L_0081:;
	IC(1);
	goto L_0100;
L_0083:;
	{ (void)alu_sub(rDI, 0xfffe, 0, 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_00a7;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(0x2), 2, 0x0);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0032)); (void)alu_sub(rd16(A), 0x5a, 0, 2, 0x30); }
	IC(4);
	if (cond(13))
		goto L_009e;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0032)); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(3);
	goto L_00a5;
L_009e:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0032)); uint32_t r = alu_dec(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(2);
L_00a5:;
	IC(1);
	goto L_0100;
L_00a7:;
	SET_BPW(-0x4, 0x0);
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_00f8;
	push16(rDI);
	les_bx(0x6);
	push16(ESW(0x32));
	les_bx(0x6);
	push16(ESW(0x14));
	IC(6);
	CALLF(0x1b5a, 0x06fc, 0x00c6);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rDX = DGW(0xef40);
	rDX = (uint16_t)alu_add(rDX, 0x2, 0, 2, 0x0);
	{ (void)alu_sub(rAX, rDX, 0, 2, 0x30); }
	IC(5);
	if (cond(13))
		goto L_00f8;
	SET_BPW(-0x4, 0x1);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(0x1), 2, 0x0);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0032)); (void)alu_sub(rd16(A), 0x5a, 0, 2, 0x30); }
	IC(5);
	if (cond(13))
		goto L_00f0;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0032)); uint32_t r = alu_sub(rd16(A), 0x2, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(3);
	goto L_00f8;
L_00f0:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0032)); uint32_t r = alu_add(rd16(A), 0x2, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(2);
L_00f8:;
	(void)alu_sub(BPW(-0x4), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_0100;
	IC(1);
	goto L_0139;
L_0100:;
	{ (void)alu_sub(rSI, 0x3, 0, 2, 0x8); }
	IC(2);
	if (cond(4))
		goto L_011a;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0032)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x30); }
	IC(3);
	if (cond(12))
		goto L_011a;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0032)); (void)alu_sub(rd16(A), 0xb4, 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_0136;
L_011a:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00ae)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xa0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	SET_ESW(0x7a, 0x1);
	IC(8);
	goto L_0139;
L_0136:;
	IC(1);
	LOOP(0x0035);
	goto L_0035;
L_0139:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x3f);
	IC(2);
	if (cond(15))
		goto L_0156;
	les_bx(0x6);
	rCX = ESW(0xa4);
	rBX = ESW(0xa2);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x3f);
	rAX = 0xa;
	IC(6);
	CALLF(0x0110, 0x17a6, 0x0154);
	rDI = rAX;
	IC(1);
L_0156:;
	les_bx(0x6);
	SET_ESW(0x34, rDI);
	IC(3);
	goto L_015f;
L_015f:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 35c2:02f3: a ai_35c2 routine (calls player_198d, ai_3c7b_033c) */
int rw_ai_35c2_02f3(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0301);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00ae)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0018)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_0323;
	les_bx(0x6);
	SET_ESW(0xb0, 0x0);
	SET_ESW(0xae, 0x0);
	rBP = pop16();
	IC(5);
	return retf();
L_0323:;
	rAX = DGW(0xe1e4);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0xe1e6)), 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_0367;
	les_bx_ds(0xe1e4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0018)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_0367;
	push16(DGW(0xe1e6));
	push16(DGW(0xe1e4));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALLF(0x2b26, 0x198d, 0x034a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0367;
	les_bx(0x6);
	rDX = DGW(0xe1e6);
	rAX = DGW(0xe1e4);
	SET_ESW(0xb0, rDX);
	SET_ESW(0xae, rAX);
	rBP = pop16();
	IC(7);
	return retf();
L_0367:;
	(void)alu_sub(DGW(0xdd52), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_039e;
	push16(DGW(0xdd56));
	push16(DGW(0xdd54));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALLF(0x2b26, 0x198d, 0x0381);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_039e;
	les_bx(0x6);
	rDX = DGW(0xdd56);
	rAX = DGW(0xdd54);
	SET_ESW(0xb0, rDX);
	SET_ESW(0xae, rAX);
	rBP = pop16();
	IC(7);
	return retf();
L_039e:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x3c7b, 0x033c, 0x03a9);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* ---- 35fd (title): the title screen and its menus ("** Shareware Version **") ---- */

/* 35fd:0000: a title routine (no calls) */
int rw_title_0000(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x000e);
	(void)alu_sub(DGW(0x6e3e), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_001c;
	(void)alu_sub(DGW(0x6e40), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0021;
L_001c:;
	rAX = 0x1;
	IC(2);
	goto L_0023;
L_0021:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_0023:;
	rBP = pop16();
	IC(2);
	return retf();
}

/* 35fd:0027: a title routine (no calls) */
int rw_title_0027(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0035);
	rAX = DGW(0x6e3e);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 35fd:018e: a title routine (no calls) */
int rw_title_018e(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x019c);
	(void)alu_sub(DGW(0x6e2c), 0x100, 0, 2, 0x3f);
	IC(2);
	if (cond(12))
		goto L_01a9;
	rAX = 0x1;
	IC(2);
	goto L_01ab;
L_01a9:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_01ab:;
	rBP = pop16();
	IC(2);
	return retf();
}

/* 35fd:01af: a title routine (calls 4029:000c, dialogs_5260, dlg_00e2, dialogs_34ff, dialogs_2f39, dlg_2cd1 and more; floating point; calls through a pointer) */
int rw_title_01af(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x62);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x01c0);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	SET_BPW(-0xa, 0xf);
	(void)alu_sub(DGW(DG_MODE_COUNT), 0x14, 0, 2, 0x3f);
	IC(4);
	if (cond(14))
		goto L_01da;
	push16(sDS);
	push16(0x631a);
	IC(3);
	CALLF(0x4029, 0x000c, 0x01d7);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_01da:;
	SET_BPW(-0x8, 0x0);
	IC(2);
	goto L_0204;
L_01e1:;
	rBX = BPW(-0x8);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xff9e));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rSI = BPW(-0x8);
	rSI = (uint16_t)alu_imul(rSI, 0x44, 2, 0x0);
	IC(6);
	if (unlikely(hal_on) && hal_run(HAL_modes_names_menu))
		goto L_01fa;
	rDX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rSI + 0x6b68))));
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rSI + 0x6b66))));
	IC(2);
L_01fa:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_modes_names_menu);
	wrs16(LIN(sSS, (uint16_t)(rBX + 0x0002)), rDX);
	wrs16(LIN(sSS, rBX), rAX);
	{ uint32_t A = SSA(rBP - 0x8); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(3);
L_0204:;
	rAX = BPW(-0x8);
	{ (void)alu_sub(rAX, DGW(DG_MODE_COUNT), 0, 2, 0x3f); }
	IC(3);
	if (cond(12)) {
		LOOP(0x01e1);
		goto L_01e1;
	}
	push16(0x1);
	push16(BPW(0xa));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALLF(0x4029, 0x5260, 0x021d);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x8c);
	push16(0x136);
	push16(0x32);
	push16(0x6e);
	IC(6);
	CALLF(0x4029, 0x00e2, 0x022f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rBX = ESW(0xe);
	{ (void)alu_sub(rBX, 0x6, 0, 2, 0x3f); }
	IC(11);
	if (cond(6))
		goto L_0253;
	IC(1);
	goto L_0dd5;
L_0253:;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	IC(2);
	{ uint16_t t = rd16(LIN(sCS, (uint16_t)(rBX + 0x16de)));
	switch (t) {
	case 0x025a:
		goto L_025a;
	case 0x02b6:
		goto L_02b6;
	case 0x04ed:
		goto L_04ed;
	case 0x0636:
		goto L_0636;
	case 0x0817:
		goto L_0817;
	case 0x0a78:
		goto L_0a78;
	case 0x0c69:
		goto L_0c69;
	default: break;
	}
	return jump_any(0x35fd, t); }
L_025a:;
	push16(sDS);
	push16(0x6280);
	push16(0x2);
	push16(DGW(DG_CFG_SOUND));
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x215a));
	push16(DGW(0x2158));
	push16(0x5);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(13);
	CALLF(0x4029, 0x34ff, 0x0281);
	rSP = (uint16_t)alu_add(rSP, 0x18, 0, 2, 0x0);
	push16(sDS);
	push16(0x62b4);
	push16(0x3);
	push16(DGW(DG_CFG_FLY_SOUND));
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x215e));
	push16(DGW(0x215c));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(16);
	CALLF(0x4029, 0x34ff, 0x02b0);
	rSP = (uint16_t)alu_add(rSP, 0x18, 0, 2, 0x3f);
	IC(2);
	goto L_0dd5;
L_02b6:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xff9e));
	push16(rAX);
	push16(DGW(DG_MODE_COUNT));
	push16(DGW(0x6312));
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x2162));
	push16(DGW(0x2160));
	push16(0x5);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(14);
	CALLF(0x4029, 0x34ff, 0x02e0);
	rSP = (uint16_t)alu_add(rSP, 0x18, 0, 2, 0x0);
	push16(DGW(DG_CFG_BIOS_KEYBOARD));
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x2166));
	push16(DGW(0x2164));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(13);
	CALLF(0x4029, 0x2f39, 0x0309);
	rSP = (uint16_t)alu_add(rSP, 0x12, 0, 2, 0x0);
	push16(DGW(DG_CFG_LOWMEM));
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x216a));
	push16(DGW(0x2168));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(14);
	CALLF(0x4029, 0x2f39, 0x0334);
	rSP = (uint16_t)alu_add(rSP, 0x12, 0, 2, 0x0);
	rDX = DGW(0x2286);
	rAX = DGW(0x2284);
	SET_DGW(0xecca, rDX);
	SET_DGW(0xecc8, rAX);
	SET_BPW(-0x6, 0x1);
	(void)alu_sub(DGW(0x6e3e), 0x0, 0, 2, 0x8);
	IC(8);
	if (cond(4))
		goto L_0369;
	rBX = BPW(-0x6);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rDX = DGW(0x22c6);
	rAX = DGW(0x22c4);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xecca)), rDX);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xecc8)), rAX);
	{ uint32_t A = SSA(rBP - 0x6); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(7);
L_0369:;
	(void)alu_sub(DGW(0x6e40), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_0388;
	rBX = BPW(-0x6);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rDX = DGW(0x22ca);
	rAX = DGW(0x22c8);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xecca)), rDX);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xecc8)), rAX);
	{ uint32_t A = SSA(rBP - 0x6); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(7);
L_0388:;
	SET_BPW(-0x8, 0x0);
	(void)alu_sub(DGW(DG_CFG_POINTER), 0x0, 0, 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_0399;
	SET_BPW(-0x8, 0x1);
	IC(1);
L_0399:;
	(void)alu_sub(DGW(0x6e42), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_03a7;
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	SET_BPW(-0x8, rAX);
	IC(3);
L_03a7:;
	push16(sDS);
	push16(0xecc8);
	push16(BPW(-0x6));
	push16(BPW(-0x8));
	push16(0x35fd);
	push16(0);
	push16(DGW(0x22ce));
	push16(DGW(0x22cc));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_imul(rAX, 0x3, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(16);
	CALLF(0x4029, 0x34ff, 0x03d6);
	rSP = (uint16_t)alu_add(rSP, 0x18, 0, 2, 0x0);
	push16(0x1);
	x87_fld_m32(DSA(0x6338));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x70), 1);
	x87_fld_m32(DSA(0x633c));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x78), 1);
	x87_fld_m64(DSA(0x6340));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x80), 1);
	x87_fld_m64(DSA(0x6e2e));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x88), 1);
	push16(0x35fd);
	push16(0x27);
	push16(DGW(0x22d2));
	push16(DGW(0x22d0));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(27);
	CALLF(0x4029, 0x2cd1, 0x0433);
	rSP = (uint16_t)alu_add(rSP, 0x32, 0, 2, 0x0);
	push16(0);
	x87_fld_m32(DSA(0x633c));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x70), 1);
	x87_fld_m32(DSA(0x6348));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x78), 1);
	x87_reg(1, 0xee);
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x80), 1);
	rAX = DGW(DG_CFG_FIRE_DELAY);
	SET_BPW(-0xe, rAX);
	x87_fild_m16(SSA(rBP - 0xe));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x88), 1);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x2172));
	push16(DGW(0x2170));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_imul(rAX, 0x5, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(31);
	CALLF(0x4029, 0x2cd1, 0x0497);
	rSP = (uint16_t)alu_add(rSP, 0x32, 0, 2, 0x0);
	push16(0);
	x87_fld_m32(DSA(0x633c));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x70), 1);
	x87_fld_m32(DSA(0x634c));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x78), 1);
	x87_reg(1, 0xee);
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x80), 1);
	rAX = DGW(DG_CFG_FALLING_DELAY);
	SET_BPW(-0xe, rAX);
	x87_fild_m16(SSA(rBP - 0xe));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x88), 1);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x22de));
	push16(DGW(0x22dc));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	IC(26);
	goto L_0a61;
L_04ed:;
	push16(0x2);
	x87_fld_m64(DSA(0x6350));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x70), 1);
	x87_fld_m64(DSA(0x6358));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x78), 1);
	x87_reg(1, 0xee);
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x80), 1);
	x87_fld_m64(DSA(0x5190));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x88), 1);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x217a));
	push16(DGW(0x2178));
	push16(0x5);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(24);
	CALLF(0x4029, 0x2cd1, 0x053f);
	rSP = (uint16_t)alu_add(rSP, 0x32, 0, 2, 0x0);
	push16(0);
	x87_fld_m32(DSA(0x6360));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x70), 1);
	x87_fld_m32(DSA(0x6364));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x78), 1);
	x87_reg(1, 0xee);
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x80), 1);
	rDX = DGW(DG_CFG_INITIAL_CASH + 2);
	rAX = DGW(DG_CFG_INITIAL_CASH);
	SET_BPW(-0xe, rAX);
	SET_BPW(-0xc, rDX);
	x87_fild_m32(SSA(rBP - 0xe));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x88), 1);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x217e));
	push16(DGW(0x217c));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(32);
	CALLF(0x4029, 0x2cd1, 0x05a7);
	rSP = (uint16_t)alu_add(rSP, 0x32, 0, 2, 0x0);
	push16(DGW(DG_CFG_COMPUTERS_BUY));
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x2182));
	push16(DGW(0x2180));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(14);
	CALLF(0x4029, 0x2f39, 0x05d2);
	rSP = (uint16_t)alu_add(rSP, 0x12, 0, 2, 0x0);
	push16(DGW(DG_CFG_FREE_MARKET));
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x2186));
	push16(DGW(0x2184));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_imul(rAX, 0x3, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(14);
	CALLF(0x4029, 0x2f39, 0x05fe);
	rSP = (uint16_t)alu_add(rSP, 0x12, 0, 2, 0x0);
	push16(sDS);
	push16(0x6288);
	push16(0x3);
	push16(DGW(DG_CFG_SCORING));
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x218a));
	push16(DGW(0x2188));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(17);
	CALLF(0x4029, 0x34ff, 0x0630);
	rSP = (uint16_t)alu_add(rSP, 0x18, 0, 2, 0x3f);
	IC(2);
	goto L_0dd5;
L_0636:;
	push16(0);
	x87_reg(1, 0xe8);
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x70), 1);
	x87_fld_m32(DSA(0x6368));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x78), 1);
	x87_reg(1, 0xee);
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x80), 1);
	rAX = DGW(DG_CFG_AIR_VISCOSITY);
	SET_BPW(-0xe, rAX);
	x87_fild_m16(SSA(rBP - 0xe));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x88), 1);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x219e));
	push16(DGW(0x219c));
	push16(0x5);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(27);
	CALLF(0x4029, 0x2cd1, 0x068d);
	rSP = (uint16_t)alu_add(rSP, 0x32, 0, 2, 0x0);
	push16(0x1);
	x87_fld_m64(DSA(0x6340));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x70), 1);
	x87_fld_m32(DSA(0x636c));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x78), 1);
	x87_fld_m64(DSA(0x6370));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x80), 1);
	x87_fld_m64(DSA(0x512a));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x88), 1);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x21a2));
	push16(DGW(0x21a0));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(26);
	CALLF(0x4029, 0x2cd1, 0x06e7);
	rSP = (uint16_t)alu_add(rSP, 0x32, 0, 2, 0x0);
	push16(0);
	x87_fld_m32(DSA(0x633c));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x70), 1);
	x87_fld_m32(DSA(0x6378));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x78), 1);
	x87_reg(1, 0xee);
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x80), 1);
	rAX = DGW(DG_CFG_SUSPEND_DIRT);
	SET_BPW(-0xe, rAX);
	x87_fild_m16(SSA(rBP - 0xe));
	x87_op_m32(X87_SUBR, DSA(0x6378));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x88), 1);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x21ae));
	push16(DGW(0x21ac));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(32);
	CALLF(0x4029, 0x2cd1, 0x074f);
	rSP = (uint16_t)alu_add(rSP, 0x32, 0, 2, 0x0);
	push16(DGW(DG_CFG_FALLING_TANKS));
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x21ca));
	push16(DGW(0x21c8));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_imul(rAX, 0x3, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(14);
	CALLF(0x4029, 0x2f39, 0x077b);
	rSP = (uint16_t)alu_add(rSP, 0x12, 0, 2, 0x0);
	push16(0);
	x87_fld_m32(DSA(0x633c));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x70), 1);
	x87_fld_m32(DSA(0x637c));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x78), 1);
	x87_reg(1, 0xee);
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x80), 1);
	rAX = DGW(DG_CFG_EDGES_EXTEND);
	SET_BPW(-0xe, rAX);
	x87_fild_m16(SSA(rBP - 0xe));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x88), 1);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x21a6));
	push16(DGW(0x21a4));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(31);
	CALLF(0x4029, 0x2cd1, 0x07df);
	rSP = (uint16_t)alu_add(rSP, 0x32, 0, 2, 0x0);
	push16(sDS);
	push16(0x6294);
	push16(0x8);
	push16(DGW(DG_CFG_ELASTIC));
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x21aa));
	push16(DGW(0x21a8));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_imul(rAX, 0x5, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(17);
	CALLF(0x4029, 0x34ff, 0x0811);
	rSP = (uint16_t)alu_add(rSP, 0x18, 0, 2, 0x3f);
	IC(2);
	goto L_0dd5;
L_0817:;
	push16(sDS);
	push16(0x621c);
	rAX = DGW(0x624e);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	push16(rAX);
	push16(DGW(DG_CFG_SKY));
	push16(0x35fd);
	push16(0x18e);
	push16(DGW(0x21b2));
	push16(DGW(0x21b0));
	push16(0x5);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(15);
	CALLF(0x4029, 0x34ff, 0x0841);
	rSP = (uint16_t)alu_add(rSP, 0x18, 0, 2, 0x0);
	push16(0);
	x87_fld_m32(DSA(0x633c));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x70), 1);
	x87_fld_m32(DSA(0x6348));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x78), 1);
	x87_reg(1, 0xee);
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x80), 1);
	rAX = DGW(DG_CFG_MAX_WIND);
	SET_BPW(-0xe, rAX);
	x87_fild_m16(SSA(rBP - 0xe));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x88), 1);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x21b6));
	push16(DGW(0x21b4));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(30);
	CALLF(0x4029, 0x2cd1, 0x08a2);
	rSP = (uint16_t)alu_add(rSP, 0x32, 0, 2, 0x0);
	push16(DGW(DG_CFG_CHANGING_WIND));
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x21ba));
	push16(DGW(0x21b8));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(14);
	CALLF(0x4029, 0x2f39, 0x08cd);
	rSP = (uint16_t)alu_add(rSP, 0x12, 0, 2, 0x0);
	push16(DGW(DG_CFG_HOSTILE_ENVIRONMENT));
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x2292));
	push16(DGW(0x2290));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_imul(rAX, 0x3, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(14);
	CALLF(0x4029, 0x2f39, 0x08f9);
	rSP = (uint16_t)alu_add(rSP, 0x12, 0, 2, 0x0);
	push16(0);
	x87_fld_m32(DSA(0x6380));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x70), 1);
	x87_fld_m32(DSA(0x6378));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x78), 1);
	x87_reg(1, 0xee);
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x80), 1);
	rAX = DGW(DG_CFG_LAND1);
	SET_BPW(-0xe, rAX);
	x87_fild_m16(SSA(rBP - 0xe));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x88), 1);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x218e));
	push16(DGW(0x218c));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(31);
	CALLF(0x4029, 0x2cd1, 0x095d);
	rSP = (uint16_t)alu_add(rSP, 0x32, 0, 2, 0x0);
	push16(0);
	x87_fld_m32(DSA(0x6380));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x70), 1);
	x87_fld_m32(DSA(0x6378));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x78), 1);
	x87_reg(1, 0xee);
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x80), 1);
	rAX = DGW(DG_CFG_LAND2);
	SET_BPW(-0xe, rAX);
	x87_fild_m16(SSA(rBP - 0xe));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x88), 1);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x2192));
	push16(DGW(0x2190));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_imul(rAX, 0x5, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(31);
	CALLF(0x4029, 0x2cd1, 0x09c1);
	rSP = (uint16_t)alu_add(rSP, 0x32, 0, 2, 0x0);
	push16(DGW(DG_CFG_FLATLAND));
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x2196));
	push16(DGW(0x2194));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(14);
	CALLF(0x4029, 0x2f39, 0x09ed);
	rSP = (uint16_t)alu_add(rSP, 0x12, 0, 2, 0x0);
	push16(DGW(DG_CFG_RANDOM_LAND));
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x219a));
	push16(DGW(0x2198));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_imul(rAX, 0x7, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(14);
	CALLF(0x4029, 0x2f39, 0x0a19);
	rSP = (uint16_t)alu_add(rSP, 0x12, 0, 2, 0x0);
	push16(0);
	x87_fld_m32(DSA(0x6380));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x70), 1);
	x87_fld_m32(DSA(0x6378));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x78), 1);
	x87_reg(1, 0xee);
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x80), 1);
	x87_fld_m64(DSA(0x5132));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x88), 1);
	push16(0x4029);
	push16(0x17d0);
	push16(sDS);
	push16(0x6384);
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	IC(22);
L_0a61:;
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(6);
	CALLF(0x4029, 0x2cd1, 0x0a72);
	rSP = (uint16_t)alu_add(rSP, 0x32, 0, 2, 0x3f);
	IC(2);
	goto L_0dd5;
L_0a78:;
	push16(sDS);
	push16(0x62f4);
	push16(0x3);
	push16(DGW(DG_CFG_DIE_COMMENTS));
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x22ee));
	push16(DGW(0x22ec));
	push16(0x5);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(13);
	CALLF(0x4029, 0x34ff, 0x0a9f);
	rSP = (uint16_t)alu_add(rSP, 0x18, 0, 2, 0x0);
	push16(sDS);
	push16(0x6300);
	push16(0x4);
	push16(DGW(DG_CFG_TEAM_MODE));
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x22f6));
	push16(DGW(0x22f4));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(16);
	CALLF(0x4029, 0x34ff, 0x0ace);
	rSP = (uint16_t)alu_add(rSP, 0x18, 0, 2, 0x0);
	push16(DGW(DG_CFG_STATUS_BAR));
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x229a));
	push16(DGW(0x2298));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(14);
	CALLF(0x4029, 0x2f39, 0x0af9);
	rSP = (uint16_t)alu_add(rSP, 0x12, 0, 2, 0x0);
	push16(sDS);
	push16(0x62e4);
	push16(0x4);
	push16(DGW(DG_CFG_PLAY_ORDER));
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x22f2));
	push16(DGW(0x22f0));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_imul(rAX, 0x3, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(17);
	CALLF(0x4029, 0x34ff, 0x0b2b);
	rSP = (uint16_t)alu_add(rSP, 0x18, 0, 2, 0x0);
	push16(DGW(DG_CFG_FAST_COMPUTERS));
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x22e6));
	push16(DGW(0x22e4));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(14);
	CALLF(0x4029, 0x2f39, 0x0b57);
	rSP = (uint16_t)alu_add(rSP, 0x12, 0, 2, 0x0);
	push16(sDS);
	push16(0x62d8);
	push16(0x3);
	push16(DGW(DG_CFG_TALKING_TANKS));
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x21be));
	push16(DGW(0x21bc));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_imul(rAX, 0x5, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(17);
	CALLF(0x4029, 0x34ff, 0x0b89);
	rSP = (uint16_t)alu_add(rSP, 0x18, 0, 2, 0x0);
	push16(0);
	x87_fld_m32(DSA(0x633c));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x70), 1);
	x87_fld_m32(DSA(0x6378));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x78), 1);
	x87_reg(1, 0xee);
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x80), 1);
	rAX = DGW(DG_CFG_TALK_PROBABILITY);
	SET_BPW(-0xe, rAX);
	x87_fild_m16(SSA(rBP - 0xe));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x88), 1);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x22ea));
	push16(DGW(0x22e8));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(31);
	CALLF(0x4029, 0x2cd1, 0x0bed);
	rSP = (uint16_t)alu_add(rSP, 0x32, 0, 2, 0x0);
	push16(0xc);
	push16(0x35fd);
	push16(0x66);
	push16(sDS);
	push16(0xecd8);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x21c2));
	push16(DGW(0x21c0));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_imul(rAX, 0x7, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(18);
	CALLF(0x4029, 0x30be, 0x0c21);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x0);
	push16(0xc);
	push16(0x35fd);
	push16(0x66);
	push16(sDS);
	push16(0xed18);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x21c6));
	push16(DGW(0x21c4));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(18);
	CALLF(0x4029, 0x30be, 0x0c55);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x3f);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(4);
	CALLF(0x4029, 0x381d, 0x0c63);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_0dd5;
L_0c69:;
	push16(0);
	x87_reg(1, 0xe8);
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x70), 1);
	x87_fld_m32(DSA(0x63a0));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x78), 1);
	x87_reg(1, 0xee);
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x80), 1);
	rAX = DGW(DG_CFG_ARMS);
	SET_BPW(-0xe, rAX);
	x87_fild_m16(SSA(rBP - 0xe));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x88), 1);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x21d2));
	push16(DGW(0x21d0));
	push16(0x5);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(27);
	CALLF(0x4029, 0x2cd1, 0x0cc0);
	rSP = (uint16_t)alu_add(rSP, 0x32, 0, 2, 0x0);
	push16(sDS);
	push16(0x62c0);
	push16(0x3);
	push16(DGW(DG_CFG_BOMB_ICON));
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x21d6));
	push16(DGW(0x21d4));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(16);
	CALLF(0x4029, 0x34ff, 0x0cef);
	rSP = (uint16_t)alu_add(rSP, 0x18, 0, 2, 0x0);
	push16(DGW(DG_CFG_TUNNELLING));
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x21da));
	push16(DGW(0x21d8));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(14);
	CALLF(0x4029, 0x2f39, 0x0d1a);
	rSP = (uint16_t)alu_add(rSP, 0x12, 0, 2, 0x0);
	push16(sDS);
	push16(0x62cc);
	push16(0x3);
	push16(DGW(DG_CFG_EXPLOSION_SCALE));
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x21de));
	push16(DGW(0x21dc));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_imul(rAX, 0x3, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(17);
	CALLF(0x4029, 0x34ff, 0x0d4c);
	rSP = (uint16_t)alu_add(rSP, 0x18, 0, 2, 0x0);
	push16(DGW(DG_CFG_TRACE));
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x21e2));
	push16(DGW(0x21e0));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(14);
	CALLF(0x4029, 0x2f39, 0x0d78);
	rSP = (uint16_t)alu_add(rSP, 0x12, 0, 2, 0x0);
	push16(DGW(DG_CFG_EXTRA_DIRT));
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x21e6));
	push16(DGW(0x21e4));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_imul(rAX, 0x5, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(14);
	CALLF(0x4029, 0x2f39, 0x0da4);
	rSP = (uint16_t)alu_add(rSP, 0x12, 0, 2, 0x0);
	push16(DGW(DG_CFG_USELESS_ITEMS));
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x21ea));
	push16(DGW(0x21e8));
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(14);
	CALLF(0x4029, 0x2f39, 0x0dd0);
	rSP = (uint16_t)alu_add(rSP, 0x12, 0, 2, 0x3f);
	IC(2);
	goto L_0dd5;
L_0dd5:;
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(4);
	CALLF(0x4029, 0x36db, 0x0de2);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef3a));
	push16(DGW(0xef3e));
	push16(0);
	push16(0x64);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(8);
	CALLF(0x4029, 0x019c, 0x0dfc);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(4);
	CALLF(0x4029, 0x38a0, 0x0e0a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_BPW(-0x10, rDX);
	SET_BPW(-0x12, rAX);
	les_bx(-0x12);
	SET_ESW(0xc, 0x1);
	push16(0x1);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(11);
	CALLF(0x4029, 0x045d, 0x0e2f);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rBX = ESW(0xe);
	{ (void)alu_sub(rBX, 0x6, 0, 2, 0x3f); }
	IC(9);
	if (cond(6))
		goto L_0e4d;
	IC(1);
	goto L_1672;
L_0e4d:;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	IC(2);
	{ uint16_t t = rd16(LIN(sCS, (uint16_t)(rBX + 0x16d0)));
	switch (t) {
	case 0x0e54:
		goto L_0e54;
	case 0x0e9b:
		goto L_0e9b;
	case 0x1018:
		goto L_1018;
	case 0x10fb:
		goto L_10fb;
	case 0x124f:
		goto L_124f;
	case 0x13e3:
		goto L_13e3;
	case 0x1568:
		goto L_1568;
	default: break;
	}
	return jump_any(0x35fd, t); }
L_0e54:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	{ (void)alu_sub(rAX, DGW(DG_CFG_SOUND), 0, 2, 0x8); }
	IC(5);
	if (cond(4))
		goto L_0e76;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	SET_DGW(DG_CFG_SOUND, rAX);
	rDI = 0x1;
	IC(5);
L_0e76:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0024)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	{ (void)alu_sub(rAX, DGW(DG_CFG_FLY_SOUND), 0, 2, 0x3f); }
	IC(5);
	if (cond(4))
		goto L_0e98;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0024)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	SET_DGW(DG_CFG_FLY_SOUND, rAX);
	rDI = 0x1;
	IC(5);
L_0e98:;
	IC(1);
	goto L_1672;
L_0e9b:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	{ (void)alu_sub(rAX, DGW(0x6312), 0, 2, 0x8); }
	IC(5);
	if (cond(4))
		goto L_0ebd;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	SET_DGW(0x6312, rAX);
	rDI = 0x1;
	IC(5);
L_0ebd:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0024)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	{ (void)alu_sub(rAX, DGW(DG_CFG_BIOS_KEYBOARD), 0, 2, 0x8); }
	IC(5);
	if (cond(4))
		goto L_0edf;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0024)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	SET_DGW(DG_CFG_BIOS_KEYBOARD, rAX);
	rDI = 0x1;
	IC(5);
L_0edf:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0028)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	{ (void)alu_sub(rAX, DGW(DG_CFG_LOWMEM), 0, 2, 0x8); }
	IC(5);
	if (cond(4))
		goto L_0f01;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0028)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	SET_DGW(DG_CFG_LOWMEM, rAX);
	rDI = 0x1;
	IC(5);
L_0f01:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x002c)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	{ (void)alu_sub(rAX, BPW(-0x8), 0, 2, 0x28); }
	IC(5);
	if (cond(4))
		goto L_0f59;
	rDI = 0x1;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	SET_DGW(0x6e42, rAX);
	SET_DGW(DG_CFG_POINTER, rAX);
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x002c)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x000e)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(8);
	if (cond(14))
		goto L_0f51;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x002c)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x000e)); (void)alu_sub(rd16(A), 0x1, 0, 2, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_0f47;
	(void)alu_sub(DGW(0x6e3e), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0f47;
	SET_DGW(DG_CFG_POINTER, 0x1);
	IC(2);
	goto L_0f4d;
L_0f47:;
	SET_DGW(0x6e42, 0x1);
	IC(1);
L_0f4d:;
	push16(0x1);
	IC(2);
	goto L_0f53;
L_0f51:;
	push16(0);
	IC(1);
L_0f53:;
	IC(1);
	CALLF(0x45f7, 0x0097, 0x0f58);
	rCX = pop16();
	IC(1);
L_0f59:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0030)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	x87_op_m64(X87_COMP, DSA(0x6e2e));
	x87_fstsw_m(SSA(rBP - 0xe));
	rAX = BPW(-0xe);
	exec_sahf();
	IC(9);
	if (cond(4))
		goto L_0f8c;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0030)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	x87_fst_m64(DSA(0x6e2e), 1);
	rDI = 0x1;
	IC(6);
L_0f8c:;
	x87_fld_m64(DSA(0x6e2e));
	x87_op_m64(X87_MUL, DSA(0x6e5a));
	x87_fst_m64(DSA(0x6e36), 1);
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0034)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	rAX = DGW(DG_CFG_FIRE_DELAY);
	SET_BPW(-0xe, rAX);
	x87_fild_m16(SSA(rBP - 0xe));
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0xe));
	rAX = BPW(-0xe);
	exec_sahf();
	IC(16);
	if (cond(4))
		goto L_0fd9;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0034)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	IC(4);
	CALLF(0x0110, 0x14df, 0x0fd3);
	SET_DGW(DG_CFG_FIRE_DELAY, rAX);
	rDI = 0x1;
	IC(2);
L_0fd9:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0038)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	rAX = DGW(DG_CFG_FALLING_DELAY);
	SET_BPW(-0xe, rAX);
	x87_fild_m16(SSA(rBP - 0xe));
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0xe));
	rAX = BPW(-0xe);
	exec_sahf();
	IC(12);
	if (cond(4))
		goto L_1015;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0038)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	IC(4);
	CALLF(0x0110, 0x14df, 0x100f);
	SET_DGW(DG_CFG_FALLING_DELAY, rAX);
	rDI = 0x1;
	IC(2);
L_1015:;
	IC(1);
	goto L_1672;
L_1018:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	x87_op_m64(X87_COMP, DSA(0x5190));
	x87_fstsw_m(SSA(rBP - 0xe));
	rAX = BPW(-0xe);
	exec_sahf();
	IC(9);
	if (cond(4))
		goto L_104b;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	x87_fst_m64(DSA(0x5190), 1);
	rDI = 0x1;
	IC(6);
L_104b:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0024)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	rDX = DGW(DG_CFG_INITIAL_CASH + 2);
	rAX = DGW(DG_CFG_INITIAL_CASH);
	SET_BPW(-0xe, rAX);
	SET_BPW(-0xc, rDX);
	x87_fild_m32(SSA(rBP - 0xe));
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0xe));
	rAX = BPW(-0xe);
	exec_sahf();
	IC(14);
	if (cond(4))
		goto L_1092;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0024)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	IC(4);
	CALLF(0x0110, 0x14df, 0x1088);
	SET_DGW(DG_CFG_INITIAL_CASH + 2, rDX);
	SET_DGW(DG_CFG_INITIAL_CASH, rAX);
	rDI = 0x1;
	IC(3);
L_1092:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0028)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	{ (void)alu_sub(rAX, DGW(DG_CFG_COMPUTERS_BUY), 0, 2, 0x8); }
	IC(5);
	if (cond(4))
		goto L_10b4;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0028)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	SET_DGW(DG_CFG_COMPUTERS_BUY, rAX);
	rDI = 0x1;
	IC(5);
L_10b4:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x002c)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	{ (void)alu_sub(rAX, DGW(DG_CFG_FREE_MARKET), 0, 2, 0x8); }
	IC(5);
	if (cond(4))
		goto L_10d6;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x002c)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	SET_DGW(DG_CFG_FREE_MARKET, rAX);
	rDI = 0x1;
	IC(5);
L_10d6:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0030)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	{ (void)alu_sub(rAX, DGW(DG_CFG_SCORING), 0, 2, 0x3f); }
	IC(5);
	if (cond(4))
		goto L_10f8;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0030)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	SET_DGW(DG_CFG_SCORING, rAX);
	rDI = 0x1;
	IC(5);
L_10f8:;
	IC(1);
	goto L_1672;
L_10fb:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	rAX = DGW(DG_CFG_AIR_VISCOSITY);
	SET_BPW(-0xe, rAX);
	x87_fild_m16(SSA(rBP - 0xe));
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0xe));
	rAX = BPW(-0xe);
	exec_sahf();
	IC(12);
	if (cond(4))
		goto L_1153;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	IC(4);
	CALLF(0x0110, 0x14df, 0x1131);
	SET_DGW(DG_CFG_AIR_VISCOSITY, rAX);
	rAX = DGW(DG_CFG_AIR_VISCOSITY);
	SET_BPW(-0xe, rAX);
	x87_fild_m16(SSA(rBP - 0xe));
	x87_op_m32(X87_DIV, DSA(0x637c));
	x87_reg(1, 0xe8);
	x87_reg(6, 0xe1);
	x87_fst_m64(DSA(0x5178), 1);
	rDI = 0x1;
	IC(10);
L_1153:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0024)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	x87_op_m64(X87_COMP, DSA(0x512a));
	x87_fstsw_m(SSA(rBP - 0xe));
	rAX = BPW(-0xe);
	exec_sahf();
	IC(9);
	if (cond(4))
		goto L_1186;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0024)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	x87_fst_m64(DSA(0x512a), 1);
	rDI = 0x1;
	IC(6);
L_1186:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0028)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	rAX = DGW(DG_CFG_SUSPEND_DIRT);
	SET_BPW(-0xe, rAX);
	x87_fild_m16(SSA(rBP - 0xe));
	x87_op_m32(X87_SUBR, DSA(0x6378));
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0xe));
	rAX = BPW(-0xe);
	exec_sahf();
	IC(13);
	if (cond(4))
		goto L_11cc;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0028)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	x87_op_m32(X87_SUBR, DSA(0x6378));
	IC(5);
	CALLF(0x0110, 0x14df, 0x11c6);
	SET_DGW(DG_CFG_SUSPEND_DIRT, rAX);
	rDI = 0x1;
	IC(2);
L_11cc:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x002c)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	{ (void)alu_sub(rAX, DGW(DG_CFG_FALLING_TANKS), 0, 2, 0x28); }
	IC(5);
	if (cond(4))
		goto L_11ee;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x002c)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	SET_DGW(DG_CFG_FALLING_TANKS, rAX);
	rDI = 0x1;
	IC(5);
L_11ee:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0030)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	rAX = DGW(DG_CFG_EDGES_EXTEND);
	SET_BPW(-0xe, rAX);
	x87_fild_m16(SSA(rBP - 0xe));
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0xe));
	rAX = BPW(-0xe);
	exec_sahf();
	IC(12);
	if (cond(4))
		goto L_122a;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0030)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	IC(4);
	CALLF(0x0110, 0x14df, 0x1224);
	SET_DGW(DG_CFG_EDGES_EXTEND, rAX);
	rDI = 0x1;
	IC(2);
L_122a:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0034)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	{ (void)alu_sub(rAX, DGW(DG_CFG_ELASTIC), 0, 2, 0x3f); }
	IC(5);
	if (cond(4))
		goto L_124c;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0034)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	SET_DGW(DG_CFG_ELASTIC, rAX);
	rDI = 0x1;
	IC(5);
L_124c:;
	IC(1);
	goto L_1672;
L_124f:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	{ (void)alu_sub(rAX, DGW(DG_CFG_SKY), 0, 2, 0x28); }
	IC(5);
	if (cond(4))
		goto L_1271;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	SET_DGW(DG_CFG_SKY, rAX);
	rDI = 0x1;
	IC(5);
L_1271:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0024)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	rAX = DGW(DG_CFG_MAX_WIND);
	SET_BPW(-0xe, rAX);
	x87_fild_m16(SSA(rBP - 0xe));
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0xe));
	rAX = BPW(-0xe);
	exec_sahf();
	IC(12);
	if (cond(4))
		goto L_12ad;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0024)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	IC(4);
	CALLF(0x0110, 0x14df, 0x12a7);
	SET_DGW(DG_CFG_MAX_WIND, rAX);
	rDI = 0x1;
	IC(2);
L_12ad:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0028)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	{ (void)alu_sub(rAX, DGW(DG_CFG_CHANGING_WIND), 0, 2, 0x8); }
	IC(5);
	if (cond(4))
		goto L_12cf;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0028)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	SET_DGW(DG_CFG_CHANGING_WIND, rAX);
	rDI = 0x1;
	IC(5);
L_12cf:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x002c)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	{ (void)alu_sub(rAX, DGW(DG_CFG_HOSTILE_ENVIRONMENT), 0, 2, 0x28); }
	IC(5);
	if (cond(4))
		goto L_12f1;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x002c)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	SET_DGW(DG_CFG_HOSTILE_ENVIRONMENT, rAX);
	rDI = 0x1;
	IC(5);
L_12f1:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0030)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	rAX = DGW(DG_CFG_LAND1);
	SET_BPW(-0xe, rAX);
	x87_fild_m16(SSA(rBP - 0xe));
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0xe));
	rAX = BPW(-0xe);
	exec_sahf();
	IC(12);
	if (cond(4))
		goto L_132d;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0030)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	IC(4);
	CALLF(0x0110, 0x14df, 0x1327);
	SET_DGW(DG_CFG_LAND1, rAX);
	rDI = 0x1;
	IC(2);
L_132d:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0034)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	rAX = DGW(DG_CFG_LAND2);
	SET_BPW(-0xe, rAX);
	x87_fild_m16(SSA(rBP - 0xe));
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0xe));
	rAX = BPW(-0xe);
	exec_sahf();
	IC(12);
	if (cond(4))
		goto L_1369;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0034)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	IC(4);
	CALLF(0x0110, 0x14df, 0x1363);
	SET_DGW(DG_CFG_LAND2, rAX);
	rDI = 0x1;
	IC(2);
L_1369:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0038)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	{ (void)alu_sub(rAX, DGW(DG_CFG_FLATLAND), 0, 2, 0x8); }
	IC(5);
	if (cond(4))
		goto L_138b;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0038)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	SET_DGW(DG_CFG_FLATLAND, rAX);
	rDI = 0x1;
	IC(5);
L_138b:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x003c)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	{ (void)alu_sub(rAX, DGW(DG_CFG_RANDOM_LAND), 0, 2, 0x28); }
	IC(5);
	if (cond(4))
		goto L_13ad;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x003c)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	SET_DGW(DG_CFG_RANDOM_LAND, rAX);
	rDI = 0x1;
	IC(5);
L_13ad:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0040)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	x87_op_m64(X87_COMP, DSA(0x5132));
	x87_fstsw_m(SSA(rBP - 0xe));
	rAX = BPW(-0xe);
	exec_sahf();
	IC(9);
	if (cond(4))
		goto L_13e0;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0040)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	x87_fst_m64(DSA(0x5132), 1);
	rDI = 0x1;
	IC(6);
L_13e0:;
	IC(1);
	goto L_1672;
L_13e3:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	{ (void)alu_sub(rAX, DGW(DG_CFG_DIE_COMMENTS), 0, 2, 0x8); }
	IC(5);
	if (cond(4))
		goto L_1405;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	SET_DGW(DG_CFG_DIE_COMMENTS, rAX);
	rDI = 0x1;
	IC(5);
L_1405:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0024)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	{ (void)alu_sub(rAX, DGW(DG_CFG_TEAM_MODE), 0, 2, 0x8); }
	IC(5);
	if (cond(4))
		goto L_1427;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0024)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	SET_DGW(DG_CFG_TEAM_MODE, rAX);
	rDI = 0x1;
	IC(5);
L_1427:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0028)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	{ (void)alu_sub(rAX, DGW(DG_CFG_STATUS_BAR), 0, 2, 0x8); }
	IC(5);
	if (cond(4))
		goto L_1449;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0028)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	SET_DGW(DG_CFG_STATUS_BAR, rAX);
	rDI = 0x1;
	IC(5);
L_1449:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x002c)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	{ (void)alu_sub(rAX, DGW(DG_CFG_PLAY_ORDER), 0, 2, 0x8); }
	IC(5);
	if (cond(4))
		goto L_146b;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x002c)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	SET_DGW(DG_CFG_PLAY_ORDER, rAX);
	rDI = 0x1;
	IC(5);
L_146b:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0030)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	{ (void)alu_sub(rAX, DGW(DG_CFG_FAST_COMPUTERS), 0, 2, 0x8); }
	IC(5);
	if (cond(4))
		goto L_148d;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0030)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	SET_DGW(DG_CFG_FAST_COMPUTERS, rAX);
	rDI = 0x1;
	IC(5);
L_148d:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0034)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	{ (void)alu_sub(rAX, DGW(DG_CFG_TALKING_TANKS), 0, 2, 0x28); }
	IC(5);
	if (cond(4))
		goto L_14af;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0034)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	SET_DGW(DG_CFG_TALKING_TANKS, rAX);
	rDI = 0x1;
	IC(5);
L_14af:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0038)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	rAX = DGW(DG_CFG_TALK_PROBABILITY);
	SET_BPW(-0xe, rAX);
	x87_fild_m16(SSA(rBP - 0xe));
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0xe));
	rAX = BPW(-0xe);
	exec_sahf();
	IC(12);
	if (cond(4))
		goto L_14eb;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0038)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	IC(4);
	CALLF(0x0110, 0x14df, 0x14e5);
	SET_DGW(DG_CFG_TALK_PROBABILITY, rAX);
	rDI = 0x1;
	IC(2);
L_14eb:;
	push16(sDS);
	push16(0xecd8);
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x003c)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x18));
	push16(ESW(0x16));
	IC(7);
	CALLF(0x0110, 0x581d, 0x1503);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_1528;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x003c)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	a_[3] = ESW(0x18);
	a_[2] = ESW(0x16);
	a_[1] = sDS;
	a_[0] = 0xecd8;
	IC(7);
	LIB_CALL(4, L_STRCPY, CALLF(0x0110, 0x584d, 0x1522), 0x1522, lib_strcpy(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	(void)alu_add((uint16_t)(rSP - 0x8), 0x8, 0, 2, 0x3f);
	rDI = 0x1;
	IC(2);
L_1528:;
	push16(sDS);
	push16(0xed18);
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0040)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x18));
	push16(ESW(0x16));
	IC(7);
	CALLF(0x0110, 0x581d, 0x1540);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_1565;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0040)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	a_[3] = ESW(0x18);
	a_[2] = ESW(0x16);
	a_[1] = sDS;
	a_[0] = 0xed18;
	IC(7);
	LIB_CALL(4, L_STRCPY, CALLF(0x0110, 0x584d, 0x155f), 0x155f, lib_strcpy(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	(void)alu_add((uint16_t)(rSP - 0x8), 0x8, 0, 2, 0x3f);
	rDI = 0x1;
	IC(2);
L_1565:;
	IC(1);
	goto L_1672;
L_1568:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	rAX = DGW(DG_CFG_ARMS);
	SET_BPW(-0xe, rAX);
	x87_fild_m16(SSA(rBP - 0xe));
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0xe));
	rAX = BPW(-0xe);
	exec_sahf();
	IC(12);
	if (cond(4))
		goto L_15a4;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	IC(4);
	CALLF(0x0110, 0x14df, 0x159e);
	SET_DGW(DG_CFG_ARMS, rAX);
	rDI = 0x1;
	IC(2);
L_15a4:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0024)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	{ (void)alu_sub(rAX, DGW(DG_CFG_BOMB_ICON), 0, 2, 0x8); }
	IC(5);
	if (cond(4))
		goto L_15c6;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0024)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	SET_DGW(DG_CFG_BOMB_ICON, rAX);
	rDI = 0x1;
	IC(5);
L_15c6:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0028)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	{ (void)alu_sub(rAX, DGW(DG_CFG_TUNNELLING), 0, 2, 0x8); }
	IC(5);
	if (cond(4))
		goto L_15e8;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0028)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	SET_DGW(DG_CFG_TUNNELLING, rAX);
	rDI = 0x1;
	IC(5);
L_15e8:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x002c)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	{ (void)alu_sub(rAX, DGW(DG_CFG_EXPLOSION_SCALE), 0, 2, 0x8); }
	IC(5);
	if (cond(4))
		goto L_160a;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x002c)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	SET_DGW(DG_CFG_EXPLOSION_SCALE, rAX);
	rDI = 0x1;
	IC(5);
L_160a:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0030)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	{ (void)alu_sub(rAX, DGW(DG_CFG_TRACE), 0, 2, 0x8); }
	IC(5);
	if (cond(4))
		goto L_162c;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0030)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	SET_DGW(DG_CFG_TRACE, rAX);
	rDI = 0x1;
	IC(5);
L_162c:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0034)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	{ (void)alu_sub(rAX, DGW(DG_CFG_EXTRA_DIRT), 0, 2, 0x8); }
	IC(5);
	if (cond(4))
		goto L_164e;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0034)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	SET_DGW(DG_CFG_EXTRA_DIRT, rAX);
	rDI = 0x1;
	IC(5);
L_164e:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0038)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	{ (void)alu_sub(rAX, DGW(DG_CFG_USELESS_ITEMS), 0, 2, 0x3f); }
	IC(5);
	if (cond(4))
		goto L_1670;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0038)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	SET_DGW(DG_CFG_USELESS_ITEMS, rAX);
	rDI = 0x1;
	IC(5);
L_1670:;
	IC(1);
	goto L_1672;
L_1672:;
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(3);
	CALLF(0x4029, 0x024c, 0x167d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(0);
	push16(BPW(0xa));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(6);
	CALLF(0x4029, 0x5260, 0x1690);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_16b2;
	(void)alu_sub(DGW(0x6314), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_16b2;
	SET_DGW(0x6314, 0x1);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALLF(0x4029, 0x37bc, 0x16af);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_16b2:;
	rAX = DGW(0x6312);
	{ (void)alu_sub(rAX, DGW(DG_CFG_GRAPHICS_MODE), 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_16c7;
	push16(sDS);
	push16(0x63a4);
	IC(3);
	CALLF(0x3f70, 0x000d, 0x16c4);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_16c7:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_16cb;
L_16cb:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* ---- 391f (fx_391f): effect with sound ---- */

/* 391f:000c: a fx_391f routine (calls tank_04b2, random; calls through a pointer) */
int rw_fx_391f_000c(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x2);
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(7, 0x0023);
	{ (void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x30); }
	IC(2);
	if (cond(12))
		goto L_002f;
	{ (void)alu_sub(rSI, DGW(0xef3c), 0, 2, 0x3f); }
	IC(2);
	if (cond(14))
		goto L_0070;
L_002f:;
	(void)alu_sub(DGW(0x510e), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_004d;
	SET_DGW(0xee34, rSI);
	SET_DGW(0xee36, rDI);
	SET_DGW(0xee38, 0x1);
	SET_DGW(0xee3a, 0x1);
	IC(5);
	goto L_0140;
L_004d:;
	{ (void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_0063;
	rAX = DGW(0xef42);
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rDX = DGW(0xef3c);
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x3f);
	rSI = rDX;
	IC(7);
	goto L_0070;
L_0063:;
	rAX = rSI;
	rAX = (uint16_t)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xef42), 0, 2, 0x1);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	rSI = rAX;
	IC(5);
L_0070:;
	push16(rDI);
	push16(rSI);
	IC(3);
	GETPIXEL_PTR(0x0076);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	(void)alu_sub(BPW(-0x2), 0x50, 0, 2, 0x30);
	IC(4);
	if (cond(13))
		goto L_00c3;
	(void)alu_sub(DGW(DG_CFG_HOSTILE_ENVIRONMENT), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_00ad;
	push16(0x1);
	push16(0xa);
	rAX = BPW(-0x2);
	rBX = 0x8;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(5); BAIL_RW(0x0094); }
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x3f);
	push16(sDS);
	push16(rAX);
	IC(11);
	CALLF(0x3a22, 0x04b2, 0x00a4);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	SET_DGW(0xee44, 0x1);
	IC(2);
L_00ad:;
	SET_DGW(0xee34, rSI);
	SET_DGW(0xee36, rDI);
	SET_DGW(0xee38, 0x1);
	SET_DGW(0xee3a, 0x1);
	IC(5);
	goto L_0140;
L_00c3:;
	(void)alu_sub(BPW(-0x2), 0x69, 0, 2, 0x3f);
	IC(2);
	if (cond(12))
		goto L_0117;
	{ (void)alu_sub(rSI, DGW(0xee3c), 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_00d3;
	SET_DGW(0xee3c, rSI);
	IC(1);
L_00d3:;
	{ (void)alu_sub(rSI, DGW(0xee3e), 0, 2, 0x38); }
	IC(2);
	if (cond(14))
		goto L_00dd;
	SET_DGW(0xee3e, rSI);
	IC(1);
L_00dd:;
	{ (void)alu_sub(rDI, DGW(0xee40), 0, 2, 0x3f); }
	IC(2);
	if (cond(14))
		goto L_00e7;
	SET_DGW(0xee40, rDI);
	IC(1);
L_00e7:;
	push16(0xff);
	push16(rDI);
	push16(rSI);
	IC(4);
	POINT_PTR(0x00f0);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	a_[0] = 0xa;
	IC(3);
	GAME_STACK(1, 0x00fa); rAX = game_random(a_[0]);
	rCX = a_[0];
	{ (void)alu_sub(rAX, 0x2, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_0112;
	SET_DGW(0xee34, rSI);
	SET_DGW(0xee36, rDI);
	SET_DGW(0xee3a, 0x1);
	IC(4);
	goto L_0140;
L_0112:;
	rAX = 0x1;
	IC(2);
	goto L_0144;
L_0117:;
	SET_DGW(0xee34, rSI);
	SET_DGW(0xee36, rDI);
	a_[0] = 0x5;
	IC(4);
	GAME_STACK(1, 0x0126); rAX = game_random(a_[0]);
	rCX = a_[0];
	rAX = (uint16_t)alu_add(rAX, 0x51, 0, 2, 0x3f);
	push16(rAX);
	push16(rDI);
	push16(rSI);
	IC(6);
	POINT_PTR(0x0131);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	SET_DGW(0xee38, 0x1);
	SET_DGW(0xee3a, 0x1);
	IC(3);
L_0140:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_0144;
L_0144:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 391f:0148: a fx_391f routine (calls random, speaker_0007, crt_9af6; calls through a pointer) */
int rw_fx_391f_0148(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x2);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0159);
	(void)alu_sub(DGW(DG_CFG_SKY), 0x3, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0163;
	IC(1);
	goto L_0215;
L_0163:;
	a_[0] = 0x4;
	IC(2);
	GAME_STACK(1, 0x016a); rAX = game_random(a_[0]);
	rCX = a_[0];
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(5);
	goto L_020b;
L_0176:;
	push16(0x1);
	a_[0] = 0x64;
	IC(3);
	GAME_STACK(1, 0x017f); rAX = game_random(a_[0]);
	rCX = a_[0];
	push16(rAX);
	IC(3);
	CALLF(0x4681, 0x0007, 0x0186);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = 0xa;
	IC(3);
	goto L_01b5;
L_018e:;
	rAX = (uint16_t)((uint16_t)(rSI + 0xfff6));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x14, 0, 2, 0x0);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0xfff6));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x14, 0, 2, 0x0);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0xfff6));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x14, 0, 2, 0x3f);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0xfff6));
	push16(rAX);
	IC(15);
	CALLF_PTR(0xef08, 0x01b1);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_01b5:;
	{ (void)alu_sub(rSI, 0x1e, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x018e);
		goto L_018e;
	}
	push16(0x14);
	push16(0x82);
	IC(3);
	CALLF_PTR(0xeefc, 0x01c3);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = 0xa;
	IC(3);
	goto L_01e9;
L_01cb:;
	rAX = (uint16_t)((uint16_t)(rSI + 0xfff6));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0xfff6));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0xfff6));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0xfff6));
	push16(rAX);
	IC(12);
	CALLF_PTR(0xef08, 0x01e5);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_01e9:;
	{ (void)alu_sub(rSI, 0x1e, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x01cb);
		goto L_01cb;
	}
	push16(0x14);
	push16(0x82);
	IC(3);
	CALLF_PTR(0xeefc, 0x01f7);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	a_[0] = 0xc8;
	IC(3);
	GAME_STACK(1, 0x0202); rAX = game_random(a_[0]);
	rCX = a_[0];
	push16(rAX);
	IC(3);
	CALLF(0x0110, 0x9af6, 0x0209);
	rCX = pop16();
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(2);
L_020b:;
	{ (void)alu_sub(rDI, BPW(-0x2), 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_0213;
	IC(1);
	LOOP(0x0176);
	goto L_0176;
L_0213:;
	IC(1);
	goto L_0215;
L_0215:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 391f:0219: a fx_391f routine (calls fx_misc_0073, gfx_467b_0005, crt_a281, random, sky_point, speaker_0168 and more; calls through a pointer) */
int rw_fx_391f_0219(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	STACK_CHECK(6, 0x0229);
	(void)alu_sub(DGW(DG_CFG_SKY), 0x3, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0233;
	IC(1);
	goto L_038c;
L_0233:;
	IC(1);
	CALLF(0x1e5f, 0x0073, 0x0238);
	SET_DGW(0xee44, 0x0);
	SET_DGW(0xee3c, 0x3e8);
	SET_DGW(0xee3e, 0x0);
	SET_DGW(0xee40, 0x0);
	SET_DGW(0xee42, 0x0);
	push16(0xa);
	push16(0x3f);
	push16(0x3f);
	push16(0xff);
	IC(10);
	CALLF(0x467b, 0x0005, 0x0264);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0277;
	push16(0x7d0);
	IC(2);
	CALLF(0x0110, 0xa281, 0x0276);
	rCX = pop16();
	IC(1);
L_0277:;
	push16(DGW(0xef40));
	rAX = DGW(0xef3c);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xef42), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xffce, 0, 2, 0x3f);
	a_[0] = rAX;
	IC(6);
	GAME_STACK(1, 0x028b); rAX = game_random(a_[0]);
	rCX = a_[0];
	rAX = (uint16_t)alu_add(rAX, 0x19, 0, 2, 0x3f);
	push16(rAX);
	IC(6);
	CALL_OWN(0x0390, 0x0295);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(3);
	goto L_02ba;
L_029c:;
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x3, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x1e, 0, 2, 0x1e);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x3, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x3, 2, 0x21);
	push16(rAX);
	push16(rSI);
	IC(12);
	CALLF_PTR(0xef08, 0x02b6);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_02ba:;
	{ (void)alu_sub(rSI, 0xa, 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x029c);
		goto L_029c;
	}
	rSI = 0xa;
	IC(2);
	goto L_02e8;
L_02c4:;
	rAX = (uint16_t)((uint16_t)(rSI + 0xfff6));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x14, 0, 2, 0x0);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0xfff6));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x14, 0, 2, 0x0);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0xfff6));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x14, 0, 2, 0x3f);
	push16(rAX);
	push16(rSI);
	IC(14);
	CALLF_PTR(0xef08, 0x02e4);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_02e8:;
	{ (void)alu_sub(rSI, 0x1e, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x02c4);
		goto L_02c4;
	}
	push16(0x1e);
	push16(0x78);
	IC(3);
	CALLF_PTR(0xeefc, 0x02f5);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDI = DGW(0xef40);
	IC(3);
	goto L_0324;
L_02fe:;
	rSI = DGW(0xee3c);
	IC(2);
	goto L_031d;
L_0304:;
	push16(rDI);
	push16(rSI);
	IC(3);
	GETPIXEL_PTR(0x030a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0xff, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_031c;
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF(0x33d2, 0x1519, 0x0319);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_031c:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_031d:;
	{ (void)alu_sub(rSI, DGW(0xee3e), 0, 2, 0x3f); }
	IC(2);
	if (cond(14)) {
		LOOP(0x0304);
		goto L_0304;
	}
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(1);
L_0324:;
	{ (void)alu_sub(rDI, DGW(0xee40), 0, 2, 0x38); }
	IC(2);
	if (cond(14)) {
		LOOP(0x02fe);
		goto L_02fe;
	}
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_033d;
L_032e:;
	rAX = (uint16_t)((uint16_t)(rSI + 0x001e));
	push16(rAX);
	push16(rSI);
	push16(rSI);
	push16(rSI);
	IC(6);
	CALLF_PTR(0xef08, 0x0339);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_033d:;
	{ (void)alu_sub(rSI, 0xa, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x032e);
		goto L_032e;
	}
	rSI = 0xa;
	IC(2);
	goto L_0362;
L_0347:;
	rAX = (uint16_t)((uint16_t)(rSI + 0xfff6));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0xfff6));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0xfff6));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	push16(rAX);
	push16(rSI);
	IC(11);
	CALLF_PTR(0xef08, 0x035e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_0362:;
	{ (void)alu_sub(rSI, 0x1e, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0347);
		goto L_0347;
	}
	push16(0x1e);
	push16(0x78);
	IC(3);
	CALLF_PTR(0xeefc, 0x036f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_037e;
	IC(1);
	CALLF(0x4681, 0x0168, 0x037e);
L_037e:;
	(void)alu_sub(DGW(0xee44), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_038a;
	IC(1);
	CALLF(0x1b5a, 0x23f8, 0x038a);
L_038a:;
	IC(1);
	goto L_038c;
L_038c:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 391f:0390: a fx_391f routine (calls random, speaker_0007, path_follow, fx_391f_0390) */
int rw_fx_391f_0390(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x4);
	push16(rSI);
	push16(rDI);
	rDI = BPW(0x8);
	STACK_CHECK(6, 0x03a4);
	push16(0);
	a_[0] = 0x32;
	IC(3);
	GAME_STACK(1, 0x03ad); rAX = game_random(a_[0]);
	rCX = a_[0];
	push16(rAX);
	IC(3);
	CALLF(0x4681, 0x0007, 0x03b4);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rDI, DGW(0xef38), 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_03c0;
	IC(1);
	goto L_046a;
L_03c0:;
	rAX = DGW(0xef38);
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x1);
	SET_BPW(-0x4, rAX);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	a_[0] = rAX;
	IC(7);
	GAME_STACK(1, 0x03d2); rAX = game_random(a_[0]);
	rCX = a_[0];
	rAX = (uint16_t)alu_add(rAX, BPW(0x6), 0, 2, 0x0);
	rDX = BPW(-0x4);
	rDX = (uint16_t)alu_shift(26, rDX, 1, 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x3f);
	rSI = rAX;
	SET_DGW(0xee38, 0x0);
	SET_DGW(0xee3a, 0x0);
	push16(0x391f);
	push16(0xc);
	push16(DGW(0xef38));
	push16(rSI);
	push16(rDI);
	push16(BPW(0x6));
	IC(15);
	CALLF(0x182b, 0x0733, 0x03ff);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	(void)alu_sub(DGW(0xee38), 0x1, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0410;
	(void)alu_sub(DGW(0xee3a), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0412;
L_0410:;
	IC(1);
	goto L_046a;
L_0412:;
	rSI = DGW(0xee34);
	rAX = DGW(0xee36);
	SET_BPW(-0x2, rAX);
	push16(BPW(-0x2));
	push16(rSI);
	IC(7);
	CALL_OWN(0x0390, 0x0424);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	(void)alu_sub(DGW(0xee42), 0xc, 0, 2, 0x3f);
	IC(3);
	if (cond(14))
		goto L_0430;
	IC(1);
	goto L_046a;
L_0430:;
	a_[0] = 0xa;
	IC(2);
	GAME_STACK(1, 0x0437); rAX = game_random(a_[0]);
	rCX = a_[0];
	{ (void)alu_sub(rAX, 0x7, 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_0468;
	push16(BPW(-0x2));
	push16(rSI);
	IC(4);
	CALL_OWN(0x0390, 0x0445);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x1);
	{ uint32_t A = DSA(0xee42); uint32_t r = alu_inc(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	a_[0] = 0xa;
	IC(4);
	GAME_STACK(1, 0x0453); rAX = game_random(a_[0]);
	rCX = a_[0];
	{ (void)alu_sub(rAX, 0x7, 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_0468;
	push16(BPW(-0x2));
	push16(rSI);
	IC(4);
	CALL_OWN(0x0390, 0x0461);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x1);
	{ uint32_t A = DSA(0xee42); uint32_t r = alu_inc(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	IC(2);
L_0468:;
	IC(1);
	goto L_046a;
L_046a:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* ---- 39a1 (cfg_text): the settings file's text (its comment header) ---- */

/* 39a1:0001: a cfg_text routine (no calls) */
int rw_cfg_text_0001(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x000f);
	rAX = DGW(0x50f8);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 39a1:0016: a cfg_text routine (no calls) */
int rw_cfg_text_0016(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0024);
	(void)alu_sub(DGW(0x50e2), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_0037;
	(void)alu_sub(DGW(0xe1e2), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0037;
	rAX = 0x1;
	rBP = pop16();
	IC(3);
	return retf();
L_0037:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 39a1:003d: a cfg_text routine (no calls) */
int rw_cfg_text_003d(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x004b);
	(void)alu_sub(DGW(0x51a0), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_005e;
	(void)alu_sub(DGW(0x50f6), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_005e;
	rAX = 0x1;
	rBP = pop16();
	IC(3);
	return retf();
L_005e:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 39a1:0064: a cfg_text routine (no calls) */
int rw_cfg_text_0064(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0072);
	rAX = DGW(0x519e);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 39a1:0079: a cfg_text routine (no calls) */
int rw_cfg_text_0079(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0087);
	(void)alu_sub(DGW(0x519e), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_009a;
	(void)alu_sub(DGW(0x50e2), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_009a;
	rAX = 0x1;
	IC(2);
	goto L_009c;
L_009a:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_009c:;
	rBP = pop16();
	IC(2);
	return retf();
}

/* 39a1:00a0: a cfg_text routine (no calls) */
int rw_cfg_text_00a0(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x00ae);
	rAX = DGW(0x50f6);
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x1);
	rAX = (uint16_t)alu_sub(rAX, rAX, cpu.cf, 2, 0x1);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	rBP = pop16();
	IC(6);
	return retf();
}

/* 39a1:00ba: a cfg_text routine (calls dialogs_033b, 2f86:0650, 311b:04ab, 311b:0686, 3b5c:0646, 0795 and more; calls through a pointer) */
int rw_cfg_text_00ba(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x00c8);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x4029, 0x033b, 0x00d3);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rBX = ESW(0xe);
	{ (void)alu_sub(rBX, 0x7, 0, 2, 0x3f); }
	IC(9);
	if (cond(7))
		goto L_012d;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	IC(2);
	{ uint16_t t = rd16(LIN(sCS, (uint16_t)(rBX + 0x135)));
	switch (t) {
	case 0x00f5:
		goto L_00f5;
	case 0x00fc:
		goto L_00fc;
	case 0x0103:
		goto L_0103;
	case 0x010a:
		goto L_010a;
	case 0x0111:
		goto L_0111;
	case 0x0118:
		goto L_0118;
	case 0x011f:
		goto L_011f;
	case 0x0126:
		goto L_0126;
	default: break;
	}
	return jump_any(0x39a1, t); }
L_00f5:;
	IC(3);
	CALL_OWN(0x0795, 0x00fa);
	IC(1);
	goto L_012d;
L_00fc:;
	IC(3);
	CALL_OWN(0x05c6, 0x0101);
	IC(1);
	goto L_012d;
L_0103:;
	IC(3);
	CALL_OWN(0x0561, 0x0108);
	IC(1);
	goto L_012d;
L_010a:;
	IC(1);
	CALLF(0x2f86, 0x0650, 0x010f);
	IC(1);
	goto L_012d;
L_0111:;
	IC(3);
	CALL_OWN(0x058c, 0x0116);
	IC(1);
	goto L_012d;
L_0118:;
	IC(1);
	CALLF(0x311b, 0x04ab, 0x011d);
	IC(1);
	goto L_012d;
L_011f:;
	IC(1);
	CALLF(0x311b, 0x0686, 0x0124);
	IC(1);
	goto L_012d;
L_0126:;
	IC(1);
	CALLF(0x3b5c, 0x0646, 0x012b);
	IC(1);
	goto L_012d;
L_012d:;
	rAX = 0x2;
	rBP = pop16();
	IC(3);
	return retf();
}

/* 39a1:0145: a cfg_text routine (calls through a pointer) */
int rw_cfg_text_0145(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0153);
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
	HLINE_PTR(0x0186);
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
	HLINE_PTR(0x01bc);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 39a1:01c1: a cfg_text routine (no calls) */
int rw_cfg_text_01c1(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x01cf);
	(void)alu_sub(DGW(0x519e), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_01e2;
	(void)alu_sub(DGW(DG_CFG_TEAM_MODE), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_01e2;
	rAX = 0x1;
	IC(2);
	goto L_01e4;
L_01e2:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_01e4:;
	rBP = pop16();
	IC(2);
	return retf();
}

/* 39a1:01e8: a cfg_text routine (calls speaker_0168, dlg_00e2, dlg_2577, dlg_2a9b, dialogs_2f39, dlg_36db and more) */
int rw_cfg_text_01e8(void)
{
	enter(0x12);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x01f9);
	(void)alu_sub(DGW(0xef3a), 0xc8, 0, 2, 0x38);
	IC(2);
	if (cond(15))
		goto L_0206;
	rSI = 0x14;
	IC(2);
	goto L_0209;
L_0206:;
	rSI = 0x18;
	IC(1);
L_0209:;
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0215;
	IC(1);
	CALLF(0x4681, 0x0168, 0x0215);
L_0215:;
	push16(0);
	push16(0);
	push16(0);
	push16(0);
	IC(5);
	CALLF(0x4029, 0x00e2, 0x0222);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	SET_BPW(-0x4, rDX);
	SET_BPW(-0x6, rAX);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x2226));
	push16(DGW(0x2224));
	push16(0x5);
	push16(0);
	push16(BPW(-0x4));
	push16(BPW(-0x6));
	IC(12);
	CALLF(0x4029, 0x2577, 0x0248);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	rDX = BPW(-0x4);
	rAX = BPW(-0x6);
	SET_BPW(-0xc, rDX);
	SET_BPW(-0xe, rAX);
	les_bx(-0xe);
	SET_ESW(0x16, 0x39a1);
	SET_ESW(0x14, 0x145);
	push16(0x39a1);
	push16(0xba);
	push16(0);
	push16(0x39a1);
	push16(0x1);
	push16(DGW(0x222a));
	push16(DGW(0x2228));
	push16(0xffff);
	push16(0xffff);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0005));
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x4));
	push16(BPW(-0x6));
	IC(23);
	CALLF(0x4029, 0x2a9b, 0x0291);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x0);
	push16(0x39a1);
	push16(0xba);
	push16(0x1);
	push16(0x39a1);
	push16(0x16);
	push16(DGW(0x222e));
	push16(DGW(0x222c));
	push16(0xffff);
	push16(0xffff);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x4));
	push16(BPW(-0x6));
	IC(18);
	CALLF(0x4029, 0x2a9b, 0x02c3);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x0);
	push16(0x39a1);
	push16(0xba);
	push16(0x3);
	push16(0x39a1);
	push16(0x64);
	push16(DGW(0x223a));
	push16(DGW(0x2238));
	push16(0xffff);
	push16(0xffff);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x3, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x4));
	push16(BPW(-0x6));
	IC(18);
	CALLF(0x4029, 0x2a9b, 0x02f6);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x0);
	push16(0x39a1);
	push16(0xba);
	push16(0x7);
	push16(0x39a1);
	push16(0x1c1);
	push16(DGW(0x223e));
	push16(DGW(0x223c));
	push16(0xffff);
	push16(0xffff);
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x4));
	push16(BPW(-0x6));
	IC(18);
	CALLF(0x4029, 0x2a9b, 0x0329);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x0);
	push16(DGW(DG_CFG_SOUND));
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x215a));
	push16(DGW(0x2158));
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x5, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(0xa);
	push16(BPW(-0x4));
	push16(BPW(-0x6));
	IC(14);
	CALLF(0x4029, 0x2f39, 0x0354);
	rSP = (uint16_t)alu_add(rSP, 0x12, 0, 2, 0x0);
	SET_BPW(-0x8, rAX);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	SET_BPW(-0xa, 0x0);
	IC(5);
	goto L_03b8;
L_0363:;
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x1, 0, 2, 0x8); }
	IC(7);
	if (cond(4))
		goto L_038d;
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x5, 0, 2, 0x8); }
	IC(7);
	if (cond(5))
		goto L_03b5;
L_038d:;
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x004c)); (void)alu_sub(rd16(A), rDI, 0, 2, 0x38); }
	IC(7);
	if (cond(14))
		goto L_03b5;
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rDI = ESW(0x4c);
	IC(6);
L_03b5:;
	{ uint32_t A = SSA(rBP - 0xa); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(1);
L_03b8:;
	les_bx(-0x6);
	rAX = ESW(0x8);
	{ (void)alu_sub(rAX, BPW(-0xa), 0, 2, 0x38); }
	IC(4);
	if (cond(15)) {
		LOOP(0x0363);
		goto L_0363;
	}
	rDI = (uint16_t)alu_add(rDI, 0xa, 0, 2, 0x3f);
	push16(0x39a1);
	push16(0xba);
	push16(0x5);
	push16(0x39a1);
	push16(0x79);
	push16(DGW(0x2242));
	push16(DGW(0x2240));
	push16(0xffff);
	push16(0xffff);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0005));
	push16(rAX);
	push16(rDI);
	push16(BPW(-0x4));
	push16(BPW(-0x6));
	IC(16);
	CALLF(0x4029, 0x2a9b, 0x03f1);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x0);
	push16(0x39a1);
	push16(0xba);
	push16(0x6);
	push16(0x39a1);
	push16(0xa0);
	push16(DGW(0x2246));
	push16(DGW(0x2244));
	push16(0xffff);
	push16(0xffff);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(rDI);
	push16(BPW(-0x4));
	push16(BPW(-0x6));
	IC(18);
	CALLF(0x4029, 0x2a9b, 0x0422);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x0);
	push16(0x39a1);
	push16(0xba);
	push16(0x4);
	push16(0x39a1);
	push16(0x3d);
	push16(DGW(0x224a));
	push16(DGW(0x2248));
	push16(0xffff);
	push16(0xffff);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x3, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(rDI);
	push16(BPW(-0x4));
	push16(BPW(-0x6));
	IC(18);
	CALLF(0x4029, 0x2a9b, 0x0454);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x0);
	push16(0x39a1);
	push16(0xba);
	push16(0x2);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x2232));
	push16(DGW(0x2230));
	push16(0xffff);
	push16(0xffff);
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	push16(rDI);
	push16(BPW(-0x4));
	push16(BPW(-0x6));
	IC(18);
	CALLF(0x4029, 0x2a9b, 0x0486);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x3f);
	push16(0xa);
	push16(BPW(-0x4));
	push16(BPW(-0x6));
	IC(5);
	CALLF(0x4029, 0x36db, 0x0496);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0);
	push16(BPW(-0x4));
	push16(BPW(-0x6));
	IC(5);
	CALLF(0x4029, 0x2c62, 0x04a6);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rDX = BPW(-0x4);
	rAX = BPW(-0x6);
	SET_BPW(-0x10, rDX);
	SET_BPW(-0x12, rAX);
	push16(DGW(0xef3a));
	push16(DGW(0xef3e));
	push16(0);
	push16(0);
	push16(BPW(-0x10));
	push16(BPW(-0x12));
	IC(12);
	CALLF(0x4029, 0x019c, 0x04cc);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(0x1);
	IC(3);
	CALLF(0x22f6, 0x0039, 0x04d6);
	rCX = pop16();
	SET_BPW(-0x2, rAX);
	push16(0x1);
	push16(BPW(-0x4));
	push16(BPW(-0x6));
	IC(6);
	CALLF(0x4029, 0x045d, 0x04e7);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(BPW(-0x2));
	IC(3);
	CALLF(0x22f6, 0x0039, 0x04f2);
	rCX = pop16();
	rAX = BPW(-0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	SET_DGW(DG_CFG_SOUND, rAX);
	push16(BPW(-0x4));
	push16(BPW(-0x6));
	IC(11);
	CALLF(0x4029, 0x024c, 0x0514);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	(void)alu_sub(DGW(0x648e), 0xffff, 0, 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_0524;
	rAX = DGW(DG_CFG_FLY_SOUND);
	SET_DGW(0x648e, rAX);
	IC(2);
L_0524:;
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0533;
	SET_DGW(DG_CFG_FLY_SOUND, 0x0);
	IC(2);
	goto L_0539;
L_0533:;
	rAX = DGW(0x648e);
	SET_DGW(DG_CFG_FLY_SOUND, rAX);
	IC(2);
L_0539:;
	IC(1);
	goto L_053b;
L_053b:;
	IC(1);
	CALLF(0x22f6, 0x0220, 0x0540);
	{ (void)alu_sub(rAX, 0x80, 0, 2, 0x3f); }
	IC(2);
	if (cond(5)) {
		LOOP(0x053b);
		goto L_053b;
	}
	IC(1);
	goto L_0547;
L_0547:;
	push16(0);
	push16(0);
	push16(0);
	push16(0);
	IC(5);
	CALLF(0x45f7, 0x0533, 0x0554);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x0547);
		goto L_0547;
	}
	IC(1);
	goto L_055d;
L_055d:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 39a1:0561: a cfg_text routine (calls main_054a, cfg_text_062b) */
int rw_cfg_text_0561(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x056f);
	push16(DGW(0x225a));
	push16(DGW(0x2258));
	IC(5);
	CALL_OWN(0x062b, 0x057c);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0588;
	IC(1);
	CALLF(0x24b1, 0x054a, 0x0588);
L_0588:;
	rBP = pop16();
	IC(2);
	return retf();
}

/* 39a1:0600: a cfg_text routine (no calls) */
int rw_cfg_text_0600(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x060e);
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	SET_DGW(0xee46, rAX);
	rAX = 0x1;
	rBP = pop16();
	IC(10);
	return retf();
}

/* 39a1:062b: a cfg_text routine (calls text_0b87, dlg_00e2, dlg_019c, dlg_2577, dlg_2c62, dlg_2a9b and more) */
int rw_cfg_text_062b(void)
{
	enter(0x10);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x063c);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x4699, 0x0b87, 0x0647);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x14, 0, 2, 0x3f);
	rSI = rAX;
	push16(DGW(0x2252));
	push16(DGW(0x2250));
	IC(6);
	CALLF(0x4699, 0x0b87, 0x065c);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0x2256));
	push16(DGW(0x2254));
	IC(5);
	CALLF(0x4699, 0x0b87, 0x066d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDX = pop16();
	rDX = (uint16_t)alu_add(rDX, rAX, 0, 2, 0x0);
	rDX = (uint16_t)alu_add(rDX, 0x1e, 0, 2, 0x0);
	rDI = rDX;
	{ (void)alu_sub(rDI, rSI, 0, 2, 0x3f); }
	IC(7);
	if (cond(14))
		goto L_067e;
	rSI = rDI;
	IC(1);
L_067e:;
	push16(0x35);
	push16(rSI);
	push16(0);
	push16(0);
	IC(5);
	CALLF(0x4029, 0x00e2, 0x068a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_BPW(-0xa, rDX);
	SET_BPW(-0xc, rAX);
	les_bx(-0xc);
	SET_ESW(0xc, 0x1);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_BPW(-0xe, rDX);
	SET_BPW(-0x10, rAX);
	push16(DGW(0xef3a));
	push16(DGW(0xef3e));
	push16(0);
	push16(0);
	push16(BPW(-0xe));
	push16(BPW(-0x10));
	IC(20);
	CALLF(0x4029, 0x019c, 0x06cb);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(0x4029);
	push16(0x17d0);
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(0xa);
	push16(0);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(10);
	CALLF(0x4029, 0x2577, 0x06e9);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(5);
	CALLF(0x4029, 0x2c62, 0x06f8);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x39a1);
	push16(0x600);
	push16(0x1);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x2252));
	push16(DGW(0x2250));
	push16(0xffff);
	push16(0xffff);
	push16(0x1b);
	push16(0);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(15);
	CALLF(0x4029, 0x2a9b, 0x0724);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x3f);
	SET_BPW(-0x8, rAX);
	push16(0x39a1);
	push16(0x600);
	push16(0);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x2256));
	push16(DGW(0x2254));
	push16(0xffff);
	push16(0xffff);
	push16(0x1b);
	push16(0);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(16);
	CALLF(0x4029, 0x2a9b, 0x0753);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x3f);
	SET_BPW(-0x6, rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(9);
	CALLF(0x4029, 0x4808, 0x076b);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(0x1);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(5);
	CALLF(0x4029, 0x045d, 0x077b);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(4);
	CALLF(0x4029, 0x024c, 0x0789);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rAX = DGW(0xee46);
	IC(3);
	goto L_0791;
L_0791:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* ---- 3b5c (team): source file team.cpp: teams ---- */

/* 3b5c:0961: a team routine (calls crt_1c5a, bigint_0000) */
int rw_team_0961(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x096f);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x8)), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0989;
	push16(0x16);
	IC(2);
	CALLF(0x0110, 0x1c5a, 0x097e);
	rCX = pop16();
	SET_BPW(0x8, rDX);
	SET_BPW(0x6, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rDX), 2, 0x8);
	IC(5);
	if (cond(4))
		goto L_09ce;
L_0989:;
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(rAX);
	IC(5);
	CALLF(0x0c07, 0x0000, 0x0998);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0xe, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x0000, 0x09aa);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0x12, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x0000, 0x09bc);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx(0x6);
	SET_ESW(0x8, 0x0);
	SET_ESW(0x6, 0x0);
	IC(4);
L_09ce:;
	{ uint32_t A = LIN(sSS, 0x0010); uint32_t r = alu_add(rds16(A), 0x1, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = LIN(sSS, 0x0012); uint32_t r = alu_add(rds16(A), 0x0, cpu.cf, 2, 0x3f); wrs16(A, (uint16_t)(r)); }
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	rBP = pop16();
	IC(6);
	return retf();
}

/* ---- 3c69 (timer): the timer handler (INT 8) and its tick count ---- */

/* 3c69:0063: a timer routine (calls crt_16bd, crt_16aa, crt_1816, crt_1577) */
int rw_timer_0063(void)
{
	enter(0x2);
	push16(rSI);
	rSI = BPW(0x6);
	STACK_CHECK(5, 0x0076);
	{ (void)alu_sub(rSI, 0x1, 0, 2, 0x9); }
	IC(2);
	if (cond(7))
		goto L_00bc;
	SET_DGW(0xee76, 0x1);
	rAX = DGW(0xee70);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0xee72)), 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_00ba;
	push16(DGW(0xee72));
	push16(DGW(0xee70));
	push16(0x8);
	IC(4);
	CALLF(0x0110, 0x16bd, 0x0099);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rDX = 0x43;
	rAL = (uint8_t)(0x36);
	IC(3);
	port_out(rDX, rAL, 1);
	rDX = 0x40;
	rAL = (uint8_t)(0x0);
	IC(3);
	port_out(rDX, rAL, 1);
	rDX = 0x40;
	rAL = (uint8_t)(0x0);
	IC(3);
	port_out(rDX, rAL, 1);
	SET_DGW(0xee72, 0x0);
	SET_DGW(0xee70, 0x0);
	IC(3);
L_00ba:;
	IC(1);
	goto L_0122;
L_00bc:;
	rAX = DGW(0xee70);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0xee72)), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_00d4;
	push16(0x8);
	IC(2);
	CALLF(0x0110, 0x16aa, 0x00cc);
	rCX = pop16();
	SET_DGW(0xee72, rDX);
	SET_DGW(0xee70, rAX);
	IC(3);
L_00d4:;
	rAX = rSI;
	SET_DGW(0xee76, rAX);
	SET_DGW(0xee74, rAX);
	push16(0);
	push16(rSI);
	push16(0x1);
	push16(0);
	IC(8);
	CALLF(0x0110, 0x1816, 0x00e8);
	SET_BPW(-0x2, rAX);
	cpu.ifl = 0;
	rDX = 0x43;
	rAL = (uint8_t)(0x36);
	IC(4);
	port_out(rDX, rAL, 1);
	rDX = 0x40;
	rAL = (uint8_t)(rds8(SSA(rBP - 0x2)));
	IC(3);
	port_out(rDX, rAL, 1);
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_shift(24, rAX, 8, 2, 0x3f);
	rDX = 0x40;
	IC(4);
	port_out(rDX, rAL, 1);
	cpu.ifl = 1;
	push16(0x3c69);
	push16(0);
	push16(0x8);
	IC(6);
	CALLF(0x0110, 0x16bd, 0x0111);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x3c69);
	push16(0x49);
	IC(4);
	CALLF(0x0110, 0x1577, 0x011f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_0122:;
	IC(1);
	goto L_0124;
L_0124:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* ---- 3c7b (ai_3c7b): computer player helper ---- */

/* 3c7b:0007: a ai_3c7b routine (calls tankui_01e7, random, physics_05e9, aicom_0abc) */
int rw_ai_3c7b_0007(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x8);
	push16(rSI);
	STACK_CHECK(4, 0x0017);
	les_bx(0x6);
	rAX = ESW(0xae);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(ESW(0xb0)), 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_0038;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00ae)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0018)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_0038;
	IC(1);
	goto L_00f9;
L_0038:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(9);
	CALLF(0x1386, 0x01e7, 0x004d);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	SET_BPW(-0x2, rAX);
	a_[0] = 0x46;
	IC(4);
	GAME_STACK(1, 0x005a); rAX = game_random(a_[0]);
	rCX = a_[0];
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x0);
	les_bx(0x6);
	SET_ESW(0x32, rAX);
	(void)alu_sub(BPW(-0x2), 0xffff, 0, 2, 0x8);
	IC(6);
	if (cond(5))
		goto L_0094;
	les_bx(0x6);
	rAX = 0xb4;
	rAX = (uint16_t)alu_sub(rAX, ESW(0x32), 0, 2, 0x0);
	les_bx(0x6);
	SET_ESW(0x32, rAX);
	les_bx(0x6);
	rAX = ESW(0xe);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xef42), 0, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xef42), 0, 2, 0x0);
	rSI = rAX;
	IC(14);
	goto L_00b0;
L_0094:;
	les_bx(0x6);
	rAX = ESW(0xe);
	les_bx(0x6);
	push16(rAX);
	rAX = DGW(0xef3c);
	rAX = (uint16_t)alu_sub(rAX, ESW(0xe), 0, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	rDX = pop16();
	rDX = (uint16_t)alu_add(rDX, rAX, 0, 2, 0x0);
	rSI = rDX;
	IC(12);
L_00b0:;
	rAX = DGW(0xef3a);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x3f);
	SET_BPW(-0x8, rAX);
	push16(0);
	push16(BPW(-0x8));
	push16(rSI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(11);
	CALLF(0x1f60, 0x05e9, 0x00cc);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	les_bx(0x6);
	SET_ESW(0x34, rAX);
	les_bx(0x6);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_ESW(0xb0, rDX);
	SET_ESW(0xae, rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(11);
	CALLF(0x12c5, 0x0abc, 0x00f4);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_00fb;
L_00f9:;
	IC(1);
	goto L_00fb;
L_00fb:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* 3c7b:00fe: a ai_3c7b routine (calls tankui_01e7, player_198d, ai_3c7b_033c; floating point) */
int rw_ai_3c7b_00fe(void)
{
	enter(0xe);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x010f);
	SET_BPW(-0x6, 0x0);
	SET_BPW(-0x8, 0x0);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffe));
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(11);
	CALLF(0x1386, 0x01e7, 0x012e);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rDI = rAX;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0032)); (void)alu_sub(rd16(A), 0x5a, 0, 2, 0x38); }
	IC(5);
	if (cond(14))
		goto L_0159;
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0157;
	les_bx(0x6);
	SET_ESW(0xb0, 0x0);
	SET_ESW(0xae, 0x0);
	IC(4);
	goto L_0338;
L_0157:;
	IC(1);
	goto L_0173;
L_0159:;
	(void)alu_sub(BPW(-0x4), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0173;
	les_bx(0x6);
	SET_ESW(0xb0, 0x0);
	SET_ESW(0xae, 0x0);
	IC(4);
	goto L_0338;
L_0173:;
	rDI = 0x2710;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(3);
	goto L_0297;
L_017b:;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x007a)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(6);
	if (cond(5))
		goto L_0198;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ (void)alu_sub(TANK_DS(rBX)->in_play, 0x0, 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_019b;
L_0198:;
	IC(1);
	goto L_0296;
L_019b:;
	les_bx(0x6);
	rAX = ESW(0xe);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xe346), 0, 2, 0x0);
	SET_BPW(-0xa, rAX);
	x87_fild_m16(SSA(rBP - 0xa));
	x87_reg(1, 0xee);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0xa));
	rAX = BPW(-0xa);
	exec_sahf();
	IC(12);
	if (cond(6))
		goto L_01c4;
	rAX = 0xffff;
	IC(2);
	goto L_01ef;
L_01c4:;
	les_bx(0x6);
	rAX = ESW(0xe);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xe346), 0, 2, 0x0);
	SET_BPW(-0xa, rAX);
	x87_fild_m16(SSA(rBP - 0xa));
	x87_reg(1, 0xee);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0xa));
	rAX = BPW(-0xa);
	exec_sahf();
	IC(12);
	if (cond(3))
		goto L_01ed;
	rAX = 0x1;
	IC(2);
	goto L_01ef;
L_01ed:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_01ef:;
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	rAX = (uint16_t)(TANK_DS(rBX)->w_0e);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xe346), 0, 2, 0x0);
	SET_BPW(-0xa, rAX);
	x87_fild_m16(SSA(rBP - 0xa));
	x87_reg(1, 0xee);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0xa));
	rAX = BPW(-0xa);
	exec_sahf();
	IC(14);
	if (cond(6))
		goto L_021c;
	rAX = 0xffff;
	IC(2);
	goto L_024a;
L_021c:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	rAX = (uint16_t)(TANK_DS(rBX)->w_0e);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xe346), 0, 2, 0x0);
	SET_BPW(-0xa, rAX);
	x87_fild_m16(SSA(rBP - 0xa));
	x87_reg(1, 0xee);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0xa));
	rAX = BPW(-0xa);
	exec_sahf();
	IC(13);
	if (cond(3))
		goto L_0248;
	rAX = 0x1;
	IC(2);
	goto L_024a;
L_0248:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_024a:;
	rDX = pop16();
	{ (void)alu_sub(rDX, rAX, 0, 2, 0x8); }
	IC(3);
	if (cond(4))
		goto L_0251;
	IC(1);
	goto L_0296;
L_0251:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	rAX = DGW(0xe346);
	rAX = (uint16_t)alu_sub(rAX, TANK_DS(rBX)->w_0e, 0, 2, 0x0);
	SET_BPW(-0xc, rAX);
	rAX = BPW(-0xc);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	{ (void)alu_sub(rAX, rDI, 0, 2, 0x30); }
	IC(11);
	if (cond(13))
		goto L_0296;
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x0);
	SET_BPW(-0x6, sDS);
	SET_BPW(-0x8, rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	rAX = DGW(0xe346);
	rAX = (uint16_t)alu_sub(rAX, TANK_DS(rBX)->w_0e, 0, 2, 0x0);
	SET_BPW(-0xe, rAX);
	rAX = BPW(-0xe);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rDI = rAX;
	IC(15);
L_0296:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0297:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_02a0;
	IC(1);
	LOOP(0x017b);
	goto L_017b;
L_02a0:;
	les_bx(0x6);
	rDX = BPW(-0x6);
	rAX = BPW(-0x8);
	SET_ESW(0xb0, rDX);
	SET_ESW(0xae, rAX);
	les_bx(0x6);
	rAX = ESW(0xae);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(ESW(0xb0)), 2, 0x3f);
	IC(9);
	if (cond(4))
		goto L_02d1;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00ae)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0018)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_02e4;
L_02d1:;
	les_bx(0x6);
	SET_ESW(0xb0, 0x0);
	SET_ESW(0xae, 0x0);
	IC(4);
	goto L_0338;
L_02e4:;
	rAX = DGW(0xe1e4);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0xe1e6)), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0328;
	les_bx_ds(0xe1e4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0018)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_0328;
	push16(DGW(0xe1e6));
	push16(DGW(0xe1e4));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALLF(0x2b26, 0x198d, 0x030b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0328;
	les_bx(0x6);
	rDX = DGW(0xe1e6);
	rAX = DGW(0xe1e4);
	SET_ESW(0xb0, rDX);
	SET_ESW(0xae, rAX);
	IC(6);
	goto L_0338;
L_0328:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALL_OWN(0x033c, 0x0333);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_0338;
L_0338:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 3c7b:033c: a ai_3c7b routine (no calls) */
int rw_ai_3c7b_033c(void)
{
	enter(0x8);
	STACK_CHECK(3, 0x034b);
	les_bx(0x6);
	rAX = ESW(0xe);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00ae)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_sub(rAX, ESW(0xe), 0, 2, 0x0);
	SET_BPW(-0x6, rAX);
	rAX = BPW(-0x6);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	les_bx(0x6);
	rAX = ESW(0xe);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xe346), 0, 2, 0x0);
	SET_BPW(-0x8, rAX);
	rAX = BPW(-0x8);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	SET_BPW(-0x4, rAX);
	rAX = BPW(-0x4);
	{ (void)alu_sub(rAX, BPW(-0x2), 0, 2, 0x38); }
	IC(23);
	if (cond(14))
		goto L_0397;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0034)); uint32_t r = alu_sub(rd16(A), 0xa, 0, 2, 0x3f); wr16(A, (uint16_t)(r)); }
	leave();
	IC(4);
	return retf();
L_0397:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00ae)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x10);
	{ (void)alu_sub(rAX, DGW(0xe348), 0, 2, 0x38); }
	IC(5);
	if (cond(14))
		goto L_03f2;
	(void)alu_sub(DGW(0x50d8), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_03c2;
	rAX = DGW(0xef40);
	rAX = (uint16_t)alu_add(rAX, DGW(0xef38), 0, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	{ (void)alu_sub(rAX, DGW(0xe348), 0, 2, 0x30); }
	IC(7);
	if (cond(13))
		goto L_03e8;
L_03c2:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0032)); (void)alu_sub(rd16(A), 0x55, 0, 2, 0x30); }
	IC(3);
	if (cond(13))
		goto L_03d6;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0032)); uint32_t r = alu_add(rd16(A), 0x2, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(3);
	goto L_03e8;
L_03d6:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0032)); (void)alu_sub(rd16(A), 0x5f, 0, 2, 0x38); }
	IC(3);
	if (cond(14))
		goto L_03e8;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0032)); uint32_t r = alu_sub(rd16(A), 0x2, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(2);
L_03e8:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0034)); uint32_t r = alu_add(rd16(A), 0xa, 0, 2, 0x3f); wr16(A, (uint16_t)(r)); }
	leave();
	IC(4);
	return retf();
L_03f2:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0034)); uint32_t r = alu_add(rd16(A), 0xa, 0, 2, 0x3f); wr16(A, (uint16_t)(r)); }
	leave();
	IC(4);
	return retf();
}

/* ---- 3eab (gfx_pal): low level: the colour table ---- */

/* 3eab:0006: a gfx_pal routine (no calls) */
int rw_gfx_pal_0006(void)
{
	if (unlikely(hal_on) && hal_run(HAL_pal_read))
		return 1;
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rDX = 0x3da;
	IC(5);
L_000e:;
	rAL = (uint8_t)port_in(rDX, 1);
	{ uint32_t r = alu_logic((uint32_t)(rAL) & (uint32_t)(0x8), 1, 0x8); rAL = (uint8_t)(r); }
	IC(3);
	if (cond(5)) {
		LOOP(0x000e);
		goto L_000e;
	}
L_0013:;
	rAL = (uint8_t)port_in(rDX, 1);
	{ uint32_t r = alu_logic((uint32_t)(rAL) & (uint32_t)(0x8), 1, 0x8); rAL = (uint8_t)(r); }
	IC(3);
	if (cond(4)) {
		LOOP(0x0013);
		goto L_0013;
	}
	rDX = 0x3c7;
	rAL = (uint8_t)(rds8(SSA(rBP + 0x6)));
	IC(2);
	port_out(rDX, rAL, 1);
	rDI = 0x5048;
	sES = rDI;
	rDI = 0x6862;
	rDX = 0x3c9;
	{ uint32_t r = alu_sub(rCH, rCH, 0, 1, 0x3f); rCH = (uint8_t)(r); }
	rCL = (uint8_t)(rds8(SSA(rBP + 0x8)));
	IC(7);
L_002f:;
	rAL = (uint8_t)port_in(rDX, 1);
	str_stos(1, 0x0);
	IC(2);
	rAL = (uint8_t)port_in(rDX, 1);
	str_stos(1, 0x0);
	IC(2);
	rAL = (uint8_t)port_in(rDX, 1);
	str_stos(1, 0x0);
	IC(3);
	if (--rCX != 0) {
		LOOP(0x002f);
		goto L_002f;
	}
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 3eab:003b: a gfx_pal routine (no calls) */
int rw_gfx_pal_003b(void)
{
	if (unlikely(hal_on) && hal_run(HAL_pal_rotate))
		return 1;
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	{ uint32_t r = alu_sub(rAH, rAH, 0, 1, 0x0); rAH = (uint8_t)(r); }
	rAL = (uint8_t)(rds8(SSA(rBP + 0x8)));
	rCX = (uint16_t)alu_sub(rCX, rCX, 0, 2, 0x0);
	rCX = (uint16_t)alu_add(rCX, rAX, 0, 2, 0x0);
	rCX = (uint16_t)alu_add(rCX, rAX, 0, 2, 0x0);
	rCX = (uint16_t)alu_add(rCX, rAX, 0, 2, 0x0);
	push16(DGW(DG_PAL_BUF));
	push16(DGW(0x6864));
	rSI = 0x6865;
	rDI = 0x6862;
	rAX = sDS;
	sES = rAX;
	rCX = (uint16_t)alu_sub(rCX, 0x3, 0, 2, 0x0);
	rCX = (uint16_t)alu_shift(24, rCX, 1, 2, 0x0);
	str_movs(2, 3, 0xf3);
	rAL = (uint8_t)(rds8(SSA(rBP + 0x8)));
	{ uint32_t r = alu_logic((uint32_t)(rAL) & (uint32_t)(0x1), 1, 0x0); rAL = (uint8_t)(r); }
	{ (void)alu_sub(rAL, 0x1, 0, 1, 0x8); }
	IC(23);
	if (cond(4))
		goto L_0077;
	rAX = (uint16_t)(rd16(LIN(sES, rSI)));
	wr16(LIN(sES, rDI), rAX);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(4);
L_0077:;
	rBX = pop16();
	rAX = pop16();
	str_stos(2, 0x0);
	wr8(LIN(sES, rDI), (uint8_t)(rBL));
	rDX = 0x3da;
	IC(5);
L_0080:;
	rAL = (uint8_t)port_in(rDX, 1);
	{ uint32_t r = alu_logic((uint32_t)(rAL) & (uint32_t)(0x8), 1, 0x8); rAL = (uint8_t)(r); }
	IC(3);
	if (cond(5)) {
		LOOP(0x0080);
		goto L_0080;
	}
L_0085:;
	rAL = (uint8_t)port_in(rDX, 1);
	{ uint32_t r = alu_logic((uint32_t)(rAL) & (uint32_t)(0x8), 1, 0x8); rAL = (uint8_t)(r); }
	IC(3);
	if (cond(4)) {
		LOOP(0x0085);
		goto L_0085;
	}
	rDX = 0x3c8;
	rAL = (uint8_t)(rds8(SSA(rBP + 0x6)));
	IC(2);
	port_out(rDX, rAL, 1);
	rSI = 0x6862;
	rDX = 0x3c9;
	{ uint32_t r = alu_sub(rCH, rCH, 0, 1, 0x3f); rCH = (uint8_t)(r); }
	rCL = (uint8_t)(rds8(SSA(rBP + 0x8)));
	IC(5);
L_009c:;
	str_lods(1, 3, 0x0);
	IC(1);
	port_out(rDX, rAL, 1);
	str_lods(1, 3, 0x0);
	IC(2);
	port_out(rDX, rAL, 1);
	str_lods(1, 3, 0x0);
	IC(2);
	port_out(rDX, rAL, 1);
	IC(2);
	if (--rCX != 0) {
		LOOP(0x009c);
		goto L_009c;
	}
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 3eab:00a8: a gfx_pal routine (no calls) */
int rw_gfx_pal_00a8(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rDI = 0x6862;
	rAX = sDS;
	sES = rAX;
	{ uint32_t r = alu_sub(rAH, rAH, 0, 1, 0x0); rAH = (uint8_t)(r); }
	rAL = (uint8_t)(rds8(SSA(rBP + 0x6)));
	rCX = (uint16_t)alu_sub(rCX, rCX, 0, 2, 0x0);
	rCX = (uint16_t)alu_add(rCX, rAX, 0, 2, 0x0);
	rCX = (uint16_t)alu_add(rCX, rAX, 0, 2, 0x0);
	rCX = (uint16_t)alu_add(rCX, rAX, 0, 2, 0x0);
	rDI = (uint16_t)alu_add(rDI, rCX, 0, 2, 0x1);
	rAL = (uint8_t)(rds8(SSA(rBP + 0x8)));
	wr8(LIN(sES, rDI), (uint8_t)(rAL));
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	rAL = (uint8_t)(rds8(SSA(rBP + 0xa)));
	wr8(LIN(sES, rDI), (uint8_t)(rAL));
	rDI = (uint16_t)alu_inc(rDI, 2, 0x3e);
	rAL = (uint8_t)(rds8(SSA(rBP + 0xc)));
	wr8(LIN(sES, rDI), (uint8_t)(rAL));
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(26);
	return retf();
}

/* 3eab:00db: a gfx_pal routine (no calls) */
int rw_gfx_pal_00db(void)
{
	if (unlikely(hal_on) && hal_run(HAL_pal_write))
		return 1;
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rDX = 0x3da;
	IC(5);
L_00e3:;
	rAL = (uint8_t)port_in(rDX, 1);
	{ uint32_t r = alu_logic((uint32_t)(rAL) & (uint32_t)(0x8), 1, 0x8); rAL = (uint8_t)(r); }
	IC(3);
	if (cond(5)) {
		LOOP(0x00e3);
		goto L_00e3;
	}
L_00e8:;
	rAL = (uint8_t)port_in(rDX, 1);
	{ uint32_t r = alu_logic((uint32_t)(rAL) & (uint32_t)(0x8), 1, 0x8); rAL = (uint8_t)(r); }
	IC(3);
	if (cond(4)) {
		LOOP(0x00e8);
		goto L_00e8;
	}
	rDX = 0x3c8;
	rAL = (uint8_t)(rds8(SSA(rBP + 0x6)));
	IC(2);
	port_out(rDX, rAL, 1);
	rSI = 0x6862;
	rDX = 0x3c9;
	{ uint32_t r = alu_sub(rCH, rCH, 0, 1, 0x3f); rCH = (uint8_t)(r); }
	rCL = (uint8_t)(rds8(SSA(rBP + 0x8)));
	IC(5);
L_00ff:;
	str_lods(1, 3, 0x0);
	IC(1);
	port_out(rDX, rAL, 1);
	str_lods(1, 3, 0x0);
	IC(2);
	port_out(rDX, rAL, 1);
	str_lods(1, 3, 0x0);
	IC(2);
	port_out(rDX, rAL, 1);
	IC(2);
	if (--rCX != 0) {
		LOOP(0x00ff);
		goto L_00ff;
	}
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* ---- 3ebb (gfx_util): low level helpers used by 18 parts ---- */

/* 3ebb:000b: a gfx_util routine (calls through a pointer) */
int rw_gfx_util_000b(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	push16(DGW(0xef26));
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, BPW(0xc), 0, 2, 0x1);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	push16(rAX);
	push16(rSI);
	IC(15);
	VLINE_PTR(0x002a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(DGW(0xef26));
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, BPW(0xc), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x3f);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0x0002));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	push16(rAX);
	IC(11);
	VLINE_PTR(0x0046);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(DGW(0xef2e));
	push16(rDI);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, BPW(0xa), 0, 2, 0x3f);
	push16(rAX);
	push16(rSI);
	IC(8);
	HLINE_PTR(0x0059);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(DGW(0xef2e));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, BPW(0xa), 0, 2, 0x1);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	push16(rAX);
	IC(11);
	HLINE_PTR(0x0073);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	(void)alu_sub(DGW(0x6e28), 0x3, 0, 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_0099;
	push16(DGW(0xef2e));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0002));
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, BPW(0xa), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x3f);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0002));
	push16(rAX);
	IC(10);
	HLINE_PTR(0x0096);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_0099:;
	push16(DGW(0xef30));
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, BPW(0xc), 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, BPW(0xa), 0, 2, 0x3f);
	push16(rAX);
	IC(11);
	VLINE_PTR(0x00b2);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(DGW(0xef30));
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, BPW(0xc), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x0);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0x0002));
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, BPW(0xa), 0, 2, 0x1);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	IC(13);
	VLINE_PTR(0x00d1);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(DGW(0xef32));
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, BPW(0xc), 0, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, BPW(0xa), 0, 2, 0x3f);
	push16(rAX);
	push16(rSI);
	IC(10);
	HLINE_PTR(0x00e9);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	push16(DGW(0xef32));
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, BPW(0xc), 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, BPW(0xa), 0, 2, 0x1);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	push16(rAX);
	IC(13);
	HLINE_PTR(0x0106);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	(void)alu_sub(DGW(0x6e28), 0x3, 0, 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_0131;
	push16(DGW(0xef32));
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, BPW(0xc), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, BPW(0xa), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x3f);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0002));
	push16(rAX);
	IC(12);
	HLINE_PTR(0x012e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_0131:;
	(void)alu_sub(DGW(0x6e28), 0x3, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_0154;
	push16(BPW(0xe));
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, BPW(0xc), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfffd, 0, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, BPW(0xa), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, 0x3, 0, 2, 0x3f);
	IC(12);
	goto L_016e;
L_0154:;
	push16(BPW(0xe));
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, BPW(0xc), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, BPW(0xa), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x3f);
	IC(11);
L_016e:;
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0002));
	push16(rAX);
	IC(4);
	BOX_PTR(0x0177);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	IC(2);
	goto L_017c;
L_017c:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 3ebb:0180: a gfx_util routine (calls through a pointer) */
int rw_gfx_util_0180(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	push16(DGW(0xef30));
	rAX = BPW(0xc);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	push16(rDI);
	push16(rSI);
	IC(13);
	VLINE_PTR(0x019a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xef32));
	push16(rDI);
	push16(BPW(0xa));
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	push16(rAX);
	IC(7);
	HLINE_PTR(0x01ad);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xef26));
	push16(BPW(0xc));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	push16(rAX);
	push16(BPW(0xa));
	IC(7);
	VLINE_PTR(0x01c2);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x1);
	push16(DGW(0xef2e));
	push16(BPW(0xc));
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	push16(rSI);
	IC(8);
	HLINE_PTR(0x01d6);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_01db;
L_01db:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* ---- 3f60 (gfx_3f60): low level helpers ---- */

/* 3f60:000c: a gfx_3f60 routine (calls crt_181d, crt_182d, gfx_3f60_000c) */
int rw_gfx_3f60_000c(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	push16(rBP);
	rBP = rSP;
	{ uint32_t A = DSA(0xeef2); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	(void)alu_sub(BPW(0xc), 0x0, 0, 2, 0x3f);
	IC(5);
	if (cond(2))
		goto L_0045;
	IC(1);
	if (cond(5))
		goto L_0021;
	(void)alu_sub(BPW(0xa), 0xa, 0, 2, 0x3f);
	IC(2);
	if (cond(2))
		goto L_0045;
L_0021:;
	a_[3] = 0;
	a_[2] = 0xa;
	a_[1] = BPW(0xc);
	a_[0] = BPW(0xa);
	IC(5);
	if (unlikely(!(a_[2] | a_[3])) || lib_due()) { push16(a_[3]); push16(a_[2]); push16(a_[1]); push16(a_[0]); CALLF(0x0110, 0x181d, 0x0030); } else { GAME_STACK(4, 0x0030); { uint32_t a_l = (uint32_t)a_[1] << 16 | a_[0], b_l = (uint32_t)a_[3] << 16 | a_[2], v_; game_ldiv_stack((uint16_t)(rSP - 12), GAME_LUNSIGNED, a_l, b_l); v_ = game_ldiv(a_l, b_l, GAME_LUNSIGNED); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); } }
	push16(rDX);
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(6);
	CALL_OWN(0x000c, 0x003c);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x1);
	SET_BPW(0x8, rDX);
	SET_BPW(0x6, rAX);
	IC(3);
L_0045:;
	{ uint32_t A = DSA(0xeef2); uint32_t r = alu_dec(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	a_[3] = 0;
	a_[2] = 0xa;
	a_[1] = BPW(0xc);
	a_[0] = BPW(0xa);
	IC(6);
	if (unlikely(!(a_[2] | a_[3])) || lib_due()) { push16(a_[3]); push16(a_[2]); push16(a_[1]); push16(a_[0]); CALLF(0x0110, 0x182d, 0x0058); } else { GAME_STACK(4, 0x0058); { uint32_t a_l = (uint32_t)a_[1] << 16 | a_[0], b_l = (uint32_t)a_[3] << 16 | a_[2], v_; game_ldiv_stack((uint16_t)(rSP - 12), GAME_LUNSIGNED | GAME_LMOD, a_l, b_l); v_ = game_ldiv(a_l, b_l, GAME_LUNSIGNED | GAME_LMOD); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); } }
	sES = DGW(0x6e18);
	rAX = (uint16_t)alu_add(rAX, DGW(0x6e16), 0, 2, 0x0);
	rBX = rAX;
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	les_bx(0x6);
	wr8(LIN(sES, rBX), (uint8_t)(rAL));
	{ uint32_t A = SSA(rBP + 0x6); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	(void)alu_sub(DGW(0xeef2), 0x0, 0, 2, 0x38);
	IC(9);
	if (cond(14))
		goto L_008c;
	rAX = DGW(0xeef2);
	rBX = 0x3;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(3); BAIL_RW(0x007c); }
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(rDX), 2, 0x8);
	IC(6);
	if (cond(5))
		goto L_008c;
	les_bx(0x6);
	wr8(LIN(sES, rBX), (uint8_t)(0x2c));
	{ uint32_t A = SSA(rBP + 0x6); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(3);
L_008c:;
	(void)alu_sub(DGW(0xeef2), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_009d;
	les_bx(0x6);
	wr8(LIN(sES, rBX), (uint8_t)(0x0));
	{ uint32_t A = SSA(rBP + 0x6); uint32_t r = alu_inc(rds16(A), 2, 0x3e); wrs16(A, (uint16_t)(r)); }
	IC(3);
L_009d:;
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	rBP = pop16();
	IC(4);
	return retf();
}

/* 3f60:00a7: a gfx_3f60 routine (calls gfx_3f60_000c) */
int rw_gfx_3f60_00a7(void)
{
	push16(rBP);
	rBP = rSP;
	(void)alu_sub(BPW(0xc), 0x0, 0, 2, 0x3f);
	IC(4);
	if (cond(15))
		goto L_00d5;
	IC(1);
	if (cond(12))
		goto L_00b8;
	(void)alu_sub(BPW(0xa), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(3))
		goto L_00d5;
L_00b8:;
	les_bx(0x6);
	wr8(LIN(sES, rBX), (uint8_t)(0x2d));
	{ uint32_t A = SSA(rBP + 0x6); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rDX = BPW(0xc);
	rAX = BPW(0xa);
	rDX = (uint16_t)alu_sub(0, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x1);
	rDX = (uint16_t)alu_sub(rDX, 0x0, cpu.cf, 2, 0x3f);
	SET_BPW(0xc, rDX);
	SET_BPW(0xa, rAX);
	IC(10);
L_00d5:;
	SET_DGW(0xeef2, 0x0);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(7);
	CALL_OWN(0x000c, 0x00eb);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 3f60:00f0: a gfx_3f60 routine (calls gfx_3f60_00a7) */
int rw_gfx_3f60_00f0(void)
{
	push16(rBP);
	rBP = rSP;
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(sDS);
	push16(0xeea2);
	IC(8);
	CALL_OWN(0x00a7, 0x0101);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rDX = sDS;
	rAX = 0xeea2;
	rBP = pop16();
	IC(5);
	return retf();
}

/* ---- 3f70 (debug): debug output (scorch.dbg) ---- */

/* 3f70:000d: a debug routine (calls crt_45a2, crt_577a, 0110:45db, crt_4190, 0181, 00b6) */
int rw_debug_000d(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x4);
	(void)alu_sub(DGW(0x6e64), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_001a;
	leave();
	IC(2);
	return retf();
L_001a:;
	(void)alu_sub(DGW(0x6e66), 0x1, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0057;
	SET_DGW(0x6e66, 0x0);
	(void)alu_sub(DGW(0x6e64), 0x2, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0052;
	push16(sDS);
	push16(0x6e73);
	push16(sDS);
	push16(0x6e68);
	IC(5);
	CALLF(0x0110, 0x45a2, 0x003b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	SET_DGW(0xef4a, rDX);
	SET_DGW(0xef48, rAX);
	rAX = DGW(0xef48);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0xef4a)), 2, 0x3f);
	IC(6);
	if (cond(5))
		goto L_0050;
	leave();
	IC(2);
	return retf();
L_0050:;
	IC(1);
	goto L_0057;
L_0052:;
	IC(3);
	CALL_OWN(0x0181, 0x0057);
L_0057:;
	rAX = (uint16_t)((uint16_t)(rBP + 0x000a));
	SET_BPW(-0x2, sSS);
	SET_BPW(-0x4, rAX);
	push16(BPW(-0x2));
	push16(a_[4] = BPW(-0x4));
	push16(a_[3] = BPW(0x8));
	push16(a_[2] = BPW(0x6));
	push16(a_[1] = sDS);
	push16(a_[0] = 0xef54);
	IC(10);
	LIB_CALL_PUSHED(L_SPRINTF, CALLF(0x0110, 0x577a, 0x0075), 0x0075, lib_vsprintf(FP(a_[1], a_[0]), FP(a_[3], a_[2]), a_[4]));
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	(void)alu_sub(DGW(0x6e64), 0x2, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_00a6;
	push16(sDS);
	push16(0xef54);
	push16(sDS);
	push16(0x6e76);
	push16(DGW(0xef4a));
	push16(DGW(0xef48));
	IC(7);
	CALLF(0x0110, 0x45db, 0x0094);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(DGW(0xef4a));
	push16(DGW(0xef48));
	IC(4);
	CALLF(0x0110, 0x4190, 0x00a4);
	IC(1);
	goto L_00af;
L_00a6:;
	push16(sDS);
	push16(0xef54);
	IC(5);
	CALL_OWN(0x00b6, 0x00af);
L_00af:;
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	leave();
	IC(3);
	return retf();
}

/* ---- 3f8e (gfx_mode): graphics modes and the drawing switch ---- */

/* 3f8e:0001: a gfx_mode routine (calls fg_svga_0003, crt_50b2, 0110:175b, fgx_000a, vga_0005, fg_mode_0004 and more) */
int rw_gfx_mode_0001(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rBX = DGW(DG_CFG_GRAPHICS_MODE);
	rBX = (uint16_t)alu_imul(rBX, 0x44, 2, 0x0);
	IC(6);
	if (unlikely(hal_on) && hal_run(HAL_modes_fgmode))
		goto L_0011;
	rDI = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6ba8))));
	IC(1);
L_0011:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_modes_fgmode);
	{ (void)alu_sub(rDI, 0x18, 0, 2, 0x3f); }
	IC(2);
	if (cond(12))
		goto L_0045;
	push16(0);
	IC(2);
	CALLF(0x4b31, 0x0003, 0x001d);
	rCX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0045;
	rBX = DGW(DG_CFG_GRAPHICS_MODE);
	rBX = (uint16_t)alu_imul(rBX, 0x44, 2, 0x21);
	IC(2);
	if (unlikely(hal_on) && hal_run(HAL_modes_name_err1))
		goto L_0031;
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6b68)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6b66)))));
	IC(2);
L_0031:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_modes_name_err1);
	push16(sDS);
	push16(0x6e7c);
	IC(3);
	CALLF(0x0110, 0x50b2, 0x003a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x1);
	IC(3);
	CALLF(0x0110, 0x175b, 0x0044);
	rCX = pop16();
	IC(1);
L_0045:;
	push16(0);
	push16(rDI);
	IC(3);
	CALLF(0x4c80, 0x000a, 0x004d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x1e);
	IC(3);
	if (cond(5))
		goto L_0077;
	rBX = DGW(DG_CFG_GRAPHICS_MODE);
	rBX = (uint16_t)alu_imul(rBX, 0x44, 2, 0x21);
	IC(2);
	if (unlikely(hal_on) && hal_run(HAL_modes_name_err2))
		goto L_0063;
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6b68)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6b66)))));
	IC(2);
L_0063:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_modes_name_err2);
	push16(sDS);
	push16(0x6eab);
	IC(3);
	CALLF(0x0110, 0x50b2, 0x006c);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x1);
	IC(3);
	CALLF(0x0110, 0x175b, 0x0076);
	rCX = pop16();
	IC(1);
L_0077:;
	rSI = 0x1;
	IC(2);
	goto L_008d;
L_007c:;
	push16(rSI);
	push16(rDI);
	IC(3);
	CALLF(0x4c80, 0x000a, 0x0083);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_008c;
	IC(1);
	goto L_0092;
L_008c:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_008d:;
	{ (void)alu_sub(rSI, 0x10, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x007c);
		goto L_007c;
	}
L_0092:;
	rAX = (uint16_t)((uint16_t)(rSI + 0xffff));
	SET_DGW(0x6e7a, rAX);
	push16(rDI);
	IC(4);
	CALLF(0x4adc, 0x0005, 0x009e);
	rCX = pop16();
	IC(2);
	CALLF(0x491a, 0x0004, 0x00a4);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x1e);
	rBX = DGW(DG_CFG_GRAPHICS_MODE);
	rBX = (uint16_t)alu_imul(rBX, 0x44, 2, 0x21);
	IC(3);
	if (unlikely(hal_on) && hal_run(HAL_modes_width))
		goto L_00b0;
	wr16(LIN(sDS, (uint16_t)(rBX + 0x6b6a)), rAX);
	IC(1);
L_00b0:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_modes_width);
	IC(1);
	CALLF(0x491a, 0x0009, 0x00b5);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x1e);
	rBX = DGW(DG_CFG_GRAPHICS_MODE);
	rBX = (uint16_t)alu_imul(rBX, 0x44, 2, 0x21);
	IC(3);
	if (unlikely(hal_on) && hal_run(HAL_modes_height))
		goto L_00c1;
	wr16(LIN(sDS, (uint16_t)(rBX + 0x6b6c)), rAX);
	IC(1);
L_00c1:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_modes_height);
	IC(1);
	goto L_00c3;
L_00c3:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* ---- 3fb1 (gfx_state): graphics state (used by 30 parts) ---- */

/* 3fb1:0003: a gfx_state routine (calls coord_0019; floating point) */
int rw_gfx_state_0003(void)
{
	enter(0x6);
	(void)alu_sub(DGW(DG_CFG_GRAPHICS_MODE), 0x0, 0, 2, 0x30);
	IC(3);
	if (cond(12))
		goto L_0017;
	rAX = DGW(DG_CFG_GRAPHICS_MODE);
	{ (void)alu_sub(rAX, DGW(DG_MODE_COUNT), 0, 2, 0x30); }
	IC(3);
	if (cond(12))
		goto L_001d;
L_0017:;
	SET_DGW(DG_CFG_GRAPHICS_MODE, 0x0);
	IC(1);
L_001d:;
	rAX = DGW(DG_CFG_GRAPHICS_MODE);
	rAX = (uint16_t)alu_imul(rAX, 0x44, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x6b66, 0, 2, 0x3f);
	IC(3);
	if (unlikely(hal_on) && hal_run(HAL_modes_record))
		goto L_002c;
	SET_BPW(-0x2, sDS);
	SET_BPW(-0x4, rAX);
	IC(2);
L_002c:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_modes_record);
	les_bx(-0x4);
	rDX = ESW(0x18);
	rAX = ESW(0x16);
	SET_DGW(0xeef6, rDX);
	SET_DGW(0xeef4, rAX);
	les_bx(-0x4);
	rDX = ESW(0x1c);
	rAX = ESW(0x1a);
	SET_DGW(0xeefa, rDX);
	SET_DGW(0xeef8, rAX);
	les_bx(-0x4);
	rDX = ESW(0x20);
	rAX = ESW(0x1e);
	SET_DGW(0xeefe, rDX);
	SET_DGW(0xeefc, rAX);
	les_bx(-0x4);
	rDX = ESW(0x24);
	rAX = ESW(0x22);
	SET_DGW(0xef02, rDX);
	SET_DGW(0xef00, rAX);
	les_bx(-0x4);
	rDX = ESW(0x28);
	rAX = ESW(0x26);
	SET_DGW(0xef06, rDX);
	SET_DGW(0xef04, rAX);
	les_bx(-0x4);
	rDX = ESW(0x2c);
	rAX = ESW(0x2a);
	SET_DGW(0xef0a, rDX);
	SET_DGW(0xef08, rAX);
	les_bx(-0x4);
	rDX = ESW(0x30);
	rAX = ESW(0x2e);
	SET_DGW(0xef0e, rDX);
	SET_DGW(0xef0c, rAX);
	les_bx(-0x4);
	rDX = ESW(0x34);
	rAX = ESW(0x32);
	SET_DGW(0xef12, rDX);
	SET_DGW(0xef10, rAX);
	les_bx(-0x4);
	rDX = ESW(0x38);
	rAX = ESW(0x36);
	SET_DGW(0xef16, rDX);
	SET_DGW(0xef14, rAX);
	les_bx(-0x4);
	rDX = ESW(0x3c);
	rAX = ESW(0x3a);
	SET_DGW(0xef1a, rDX);
	SET_DGW(0xef18, rAX);
	les_bx(-0x4);
	rDX = ESW(0x40);
	rAX = ESW(0x3e);
	SET_DGW(0xef1e, rDX);
	SET_DGW(0xef1c, rAX);
	les_bx(-0x4);
	IC(57);
	{ uint32_t a_ = LIN(sES, (uint16_t)(rBX + 0x12)); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x00f9); }
	les_bx(-0x4);
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0xa)));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0xe), 1);
	IC(6);
	CALLF(0x3edc, 0x0019, 0x010f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	les_bx(-0x4);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	SET_DGW(0xef3e, rAX);
	les_bx(-0x4);
	rAX = ESW(0x6);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x20);
	SET_DGW(0xef3a, rAX);
	les_bx(-0x4);
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0xa)));
	x87_op_m64(X87_COMP, DSA(0x6ed8));
	x87_fstsw_m(SSA(rBP - 0x6));
	rAX = BPW(-0x6);
	exec_sahf();
	IC(17);
	if (cond(3))
		goto L_0146;
	rAX = 0x3;
	IC(2);
	goto L_0149;
L_0146:;
	rAX = 0x2;
	IC(1);
L_0149:;
	SET_DGW(0x6e28, rAX);
	les_bx(-0x4);
	rAX = ESW(0x8);
	SET_DGW(0x6e2c, rAX);
	SET_DGW(0xef42, 0x0);
	SET_DGW(0xef40, 0x0);
	rAX = DGW(0xef3e);
	SET_DGW(0xef3c, rAX);
	rAX = DGW(0xef3a);
	SET_DGW(0xef38, rAX);
	SET_DGW(0x6ed6, 0x1);
	x87_fld_m64(DSA(0x6e2e));
	x87_op_m64(X87_MUL, DSA(0x6e5a));
	x87_fst_m64(DSA(0x6e36), 1);
	x87_fld_m64(DSA(0x6e46));
	x87_op_m64(X87_MUL, DSA(0x6e5a));
	x87_fst_m64(DSA(0x6e4e), 1);
	leave();
	IC(20);
	return retf();
}

/* 3fb1:0198: a gfx_state routine (int 10h) */
int rw_gfx_state_0198(void)
{
	push16(rBP);
	rBP = rSP;
	(void)alu_sub(DGW(0x6ed6), 0x0, 0, 2, 0x3f);
	IC(4);
	if (cond(5))
		goto L_01a4;
	rBP = pop16();
	IC(2);
	return retf();
L_01a4:;
	SET_DGW(0x6ed6, 0x0);
	rAX = 0x3;
	IC(3);
	compiled_int(0x10, 0x01af);
	rBP = pop16();
	IC(2);
	return retf();
}

/* 3fb1:01b3: a gfx_state routine (calls through a pointer) */
int rw_gfx_state_01b3(void)
{
	enter(0x16);
	push16(rSI);
	push16(rDI);
	rAX = BPW(0x6);
	SET_BPW(-0x2, rAX);
	rAX = BPW(0x8);
	SET_BPW(-0x4, rAX);
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_sub(rAX, BPW(0x6), 0, 2, 0x0);
	rDI = rAX;
	rAX = BPW(0xc);
	rAX = (uint16_t)alu_sub(rAX, BPW(0x8), 0, 2, 0x0);
	rSI = rAX;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x30);
	IC(15);
	if (cond(13))
		goto L_01e6;
	rAX = rDI;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x0);
	rDI = rAX;
	SET_BPW(-0x6, 0xffff);
	IC(5);
	goto L_01eb;
L_01e6:;
	SET_BPW(-0x6, 0x1);
	IC(1);
L_01eb:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x30);
	IC(2);
	if (cond(13))
		goto L_01fc;
	rAX = rSI;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x0);
	rSI = rAX;
	SET_BPW(-0x8, 0xffff);
	IC(5);
	goto L_0201;
L_01fc:;
	SET_BPW(-0x8, 0x1);
	IC(1);
L_0201:;
	{ (void)alu_sub(rDI, rSI, 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_021a;
	SET_BPW(-0x16, rDI);
	rDI = rSI;
	rSI = BPW(-0x16);
	SET_BPW(-0xa, 0x0);
	rAX = BPW(-0x8);
	SET_BPW(-0xc, rAX);
	IC(7);
	goto L_0225;
L_021a:;
	rAX = BPW(-0x6);
	SET_BPW(-0xa, rAX);
	SET_BPW(-0xc, 0x0);
	IC(3);
L_0225:;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x0);
	SET_BPW(-0x12, rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x0);
	SET_BPW(-0x10, rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x0);
	SET_BPW(-0xe, rAX);
	SET_BPW(-0x14, 0x0);
	IC(14);
	goto L_0284;
L_0247:;
	push16(DGW(0x6e2a));
	push16(BPW(-0x4));
	push16(BPW(-0x2));
	IC(4);
	POINT_PTR(0x0255);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	(void)alu_sub(BPW(-0x12), 0x0, 0, 2, 0x30);
	IC(3);
	if (cond(13))
		goto L_026f;
	rAX = BPW(-0xa);
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = BPW(-0xc);
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = BPW(-0x10);
	IC(6);
	goto L_027e;
L_026f:;
	rAX = BPW(-0x6);
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = BPW(-0x8);
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = BPW(-0xe);
	IC(5);
L_027e:;
	{ uint32_t A = SSA(rBP - 0x12); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x14); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(2);
L_0284:;
	(void)alu_sub(BPW(-0x14), rDI, 0, 2, 0x3f);
	IC(2);
	if (cond(14)) {
		LOOP(0x0247);
		goto L_0247;
	}
	IC(1);
	goto L_028b;
L_028b:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 3fb1:028f: a gfx_state routine (no calls) */
int rw_gfx_state_028f(void)
{
	push16(rBP);
	rBP = rSP;
	rAX = BPW(0x6);
	SET_DGW(0x6e2a, rAX);
	rBP = pop16();
	IC(6);
	return retf();
}

/* ---- 3fe0 (gfx_save): saving screen areas ---- */

/* 3fe0:000d: a gfx_save routine (calls crt_1c5a, lxmul, crt_1c2c, crt_1e97, gfx_state_0198, 0110:175b and more; calls through a pointer) */
int rw_gfx_save_000d(void)
{
	if (unlikely(hal_on) && hal_run(HAL_big_save))
		return 1;
	enter(0x16);
	push16(rSI);
	push16(rDI);
	rDI = BPW(0x6);
	push16(0xe);
	IC(6);
	CALLF(0x0110, 0x1c5a, 0x001d);
	rCX = pop16();
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	les_bx(-0x4);
	wr16(LIN(sES, rBX), rDI);
	les_bx(-0x4);
	rAX = BPW(0x8);
	SET_ESW(0x2, rAX);
	les_bx(-0x4);
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	SET_ESW(0x4, rAX);
	les_bx(-0x4);
	rAX = BPW(0xc);
	rAX = (uint16_t)alu_sub(rAX, BPW(0x8), 0, 2, 0x1);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	SET_ESW(0x6, rAX);
	les_bx(-0x4);
	rAX = ESW(0x4);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	les_bx(-0x4);
	push16(rAX);
	rAX = ESW(0x6);
	push16(rDX);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rCX = pop16();
	rBX = pop16();
	IC(29);
	GAME_STACK_PUSHED(0x0068); { uint32_t p_ = game_lxmul((uint32_t)rDX << 16 | rAX, (uint32_t)rCX << 16 | rBX); rAX = (uint16_t)p_; rDX = (uint16_t)(p_ >> 16); }
	rAX = (uint16_t)alu_add(rAX, 0x4, 0, 2, 0x1);
	rDX = (uint16_t)alu_add(rDX, 0x0, cpu.cf, 2, 0x0);
	SET_BPW(-0x6, rDX);
	SET_BPW(-0x8, rAX);
	rAX = BPW(-0x8);
	SET_BPW(-0xa, rAX);
	rAX = BPW(-0xa);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	{ (void)alu_sub(rDX, BPW(-0x6), 0, 2, 0x8); }
	IC(10);
	if (cond(5))
		goto L_00c2;
	{ (void)alu_sub(rAX, BPW(-0x8), 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_00c2;
	les_bx(-0x4);
	SET_ESW(0x8, 0x2);
	push16(0);
	push16(0);
	IC(5);
	CALLF(0x0110, 0x1c2c, 0x009b);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(BPW(-0xa));
	IC(3);
	CALLF(0x0110, 0x1e97, 0x00a6);
	rCX = pop16();
	les_bx(-0x4);
	SET_ESW(0xc, rDX);
	SET_ESW(0xa, rAX);
	push16(0x4025);
	push16(0x4);
	IC(7);
	CALLF(0x0110, 0x1c2c, 0x00bd);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_00d1;
L_00c2:;
	les_bx(-0x4);
	SET_ESW(0xc, 0x0);
	SET_ESW(0xa, 0x0);
	IC(3);
L_00d1:;
	les_bx(-0x4);
	rAX = ESW(0xa);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(ESW(0xc)), 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_00e1;
	IC(1);
	goto L_01cc;
L_00e1:;
	(void)alu_sub(DGW(0x6ee0), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_00f5;
	IC(1);
	CALLF(0x3fb1, 0x0198, 0x00ed);
	push16(0x1);
	IC(2);
	CALLF(0x0110, 0x175b, 0x00f4);
	rCX = pop16();
	IC(1);
L_00f5:;
	push16(0xf);
	IC(2);
	CALLF(0x0110, 0x1e97, 0x00fc);
	rCX = pop16();
	SET_BPW(-0x14, rDX);
	SET_BPW(-0x16, rAX);
	les_bx(-0x4);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, 0x4, 0, 2, 0x3f);
	push16(rAX);
	IC(8);
	CALLF(0x0110, 0x1e97, 0x0113);
	rCX = pop16();
	SET_BPW(-0x10, rDX);
	SET_BPW(-0x12, rAX);
	push16(BPW(-0x14));
	push16(BPW(-0x16));
	IC(6);
	CALLF(0x0110, 0x5b2f, 0x0125);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	les_bx(-0x4);
	SET_ESW(0x8, 0x1);
	les_bx(-0x4);
	rDX = BPW(-0x14);
	rAX = BPW(-0x16);
	SET_ESW(0xc, rDX);
	SET_ESW(0xa, rAX);
	push16(sDS);
	push16(0x6ee2);
	push16(BPW(-0x14));
	push16(BPW(-0x16));
	IC(13);
	CALLF(0x0110, 0x45a2, 0x0151);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	SET_BPW(-0xc, rDX);
	SET_BPW(-0xe, rAX);
	rAX = BPW(-0xe);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0xc)), 2, 0x3f);
	IC(6);
	if (cond(5))
		goto L_016f;
	IC(1);
	CALLF(0x3fb1, 0x0198, 0x0167);
	push16(0x1);
	IC(2);
	CALLF(0x0110, 0x175b, 0x016e);
	rCX = pop16();
	IC(1);
L_016f:;
	rSI = BPW(0x8);
	IC(2);
	goto L_01a9;
L_0174:;
	push16(BPW(-0x10));
	push16(BPW(-0x12));
	push16(rSI);
	push16(BPW(0xa));
	push16(rSI);
	push16(rDI);
	IC(7);
	SAVE_PICTURE_PTR(0x0184);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	les_bx(-0x4);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, 0x4, 0, 2, 0x3f);
	push16(rAX);
	push16(0x1);
	push16(BPW(-0x10));
	push16(BPW(-0x12));
	IC(11);
	CALLF(0x0110, 0x49f1, 0x01a5);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_01a9:;
	{ (void)alu_sub(rSI, BPW(0xc), 0, 2, 0x3f); }
	IC(2);
	if (cond(14)) {
		LOOP(0x0174);
		goto L_0174;
	}
	push16(BPW(-0x10));
	push16(BPW(-0x12));
	IC(3);
	CALLF(0x0110, 0x164f, 0x01b9);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(4);
	CALLF(0x0110, 0x40d0, 0x01c7);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_01e8;
L_01cc:;
	les_bx(-0x4);
	push16(ESW(0xc));
	push16(ESW(0xa));
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(BPW(0x8));
	push16(rDI);
	IC(8);
	SAVE_PICTURE_PTR(0x01e5);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	IC(1);
L_01e8:;
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	IC(3);
	goto L_01f0;
L_01f0:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 3fe0:01f4: a gfx_save routine (calls crt_45a2, gfx_state_0198, 0110:175b, crt_1e97, crt_476b, crt_40d0 and more; calls through a pointer) */
int rw_gfx_save_01f4(void)
{
	enter(0xe);
	push16(rSI);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x8)), 2, 0x3f);
	IC(5);
	if (cond(5))
		goto L_0204;
	IC(1);
	goto L_032d;
L_0204:;
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0008)); (void)alu_sub(rd16(A), 0x2, 0, 2, 0x3f); }
	IC(7);
	if (cond(5))
		goto L_023c;
	les_bx(-0x4);
	push16(ESW(0xc));
	push16(ESW(0xa));
	les_bx(-0x4);
	push16(ESW(0x2));
	les_bx(-0x4);
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	IC(8);
	PUT_PICTURE_PTR(0x0236);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_030a;
L_023c:;
	les_bx(-0x4);
	rAX = ESW(0x2);
	les_bx(-0x4);
	rAX = (uint16_t)alu_add(rAX, ESW(0x6), 0, 2, 0x1);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	SET_BPW(-0x6, rAX);
	push16(sDS);
	push16(0x6ee5);
	les_bx(-0x4);
	push16(ESW(0xc));
	push16(ESW(0xa));
	IC(12);
	CALLF(0x0110, 0x45a2, 0x0262);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	SET_BPW(-0xc, rDX);
	SET_BPW(-0xe, rAX);
	rAX = BPW(-0xe);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0xc)), 2, 0x3f);
	IC(6);
	if (cond(5))
		goto L_0280;
	IC(1);
	CALLF(0x3fb1, 0x0198, 0x0278);
	push16(0x1);
	IC(2);
	CALLF(0x0110, 0x175b, 0x027f);
	rCX = pop16();
	IC(1);
L_0280:;
	les_bx(-0x4);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, 0x4, 0, 2, 0x3f);
	push16(rAX);
	IC(5);
	CALLF(0x0110, 0x1e97, 0x0290);
	rCX = pop16();
	SET_BPW(-0x8, rDX);
	SET_BPW(-0xa, rAX);
	les_bx(-0x4);
	rSI = ESW(0x2);
	IC(6);
	goto L_02d6;
L_02a0:;
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	push16(0x1);
	les_bx(-0x4);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, 0x4, 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(-0x8));
	push16(BPW(-0xa));
	IC(10);
	CALLF(0x0110, 0x476b, 0x02be);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(BPW(-0x8));
	push16(BPW(-0xa));
	push16(rSI);
	les_bx(-0x4);
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	IC(7);
	PUT_PICTURE_PTR(0x02d2);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_02d6:;
	{ (void)alu_sub(rSI, BPW(-0x6), 0, 2, 0x3f); }
	IC(2);
	if (cond(14)) {
		LOOP(0x02a0);
		goto L_02a0;
	}
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(3);
	CALLF(0x0110, 0x40d0, 0x02e6);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	les_bx(-0x4);
	push16(ESW(0xc));
	push16(ESW(0xa));
	IC(5);
	CALLF(0x0110, 0x2212, 0x02f9);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(BPW(-0x8));
	push16(BPW(-0xa));
	IC(4);
	CALLF(0x0110, 0x164f, 0x0307);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_030a:;
	les_bx(-0x4);
	push16(ESW(0xc));
	push16(ESW(0xa));
	IC(4);
	CALLF(0x0110, 0x164f, 0x031a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(4);
	CALLF(0x0110, 0x1639, 0x0328);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_032d;
L_032d:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* ---- 4025 (gfx_4025): low level helpers ---- */

/* 4025:000e: a gfx_4025 routine (calls crt_5902, crt_1e97, crt_584d) */
int rw_gfx_4025_000e(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x4);
	a_[1] = BPW(0x8);
	a_[0] = BPW(0x6);
	IC(4);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x001d), 0x001d, lib_strlen(FP(a_[1], a_[0])));
	(void)alu_add((uint16_t)(rSP - 0x4), 0x4, 0, 2, 0x1);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	push16(rAX);
	IC(4);
	CALLF(0x0110, 0x1e97, 0x0027);
	rCX = pop16();
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	a_[3] = BPW(0x8);
	a_[2] = BPW(0x6);
	a_[1] = BPW(-0x2);
	a_[0] = BPW(-0x4);
	IC(8);
	LIB_CALL(4, L_STRCPY, CALLF(0x0110, 0x584d, 0x003f), 0x003f, lib_strcpy(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	(void)alu_add((uint16_t)(rSP - 0x8), 0x8, 0, 2, 0x3f);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	leave();
	IC(5);
	return retf();
}

/* ---- 4029 (dialogs): the dialog and menu system ("Bad arg to MenuSlider") ---- */

/* 4029:033b: a dialogs routine (calls gfx_save_01f4) */
int rw_dialogs_033b(void)
{
	push16(rBP);
	rBP = rSP;
	les_bx(0x6);
	rAX = ESW(0x10);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(ESW(0x12)), 2, 0x3f);
	IC(6);
	if (cond(4))
		goto L_036d;
	les_bx(0x6);
	push16(ESW(0x12));
	push16(ESW(0x10));
	IC(4);
	CALLF(0x3fe0, 0x01f4, 0x035b);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	les_bx(0x6);
	SET_ESW(0x12, 0x0);
	SET_ESW(0x10, 0x0);
	IC(4);
L_036d:;
	rBP = pop16();
	IC(2);
	return retf();
}

/* 4029:18c5: a dialogs routine (calls through a pointer) */
int rw_dialogs_18c5(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rDI = BPW(0x6);
	rSI = BPW(0x8);
	rSI = (uint16_t)alu_sub(rSI, 0x2, 0, 2, 0x3f);
	push16(BPW(0xa));
	push16(rSI);
	push16(rDI);
	IC(11);
	POINT_PTR(0x18dc);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(BPW(0xa));
	rAX = (uint16_t)((uint16_t)(rSI + 0xffff));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0xffff));
	push16(rAX);
	IC(7);
	POINT_PTR(0x18ee);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(BPW(0xa));
	rAX = (uint16_t)((uint16_t)(rSI + 0xffff));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	push16(rAX);
	IC(7);
	POINT_PTR(0x1900);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(BPW(0xa));
	rAX = (uint16_t)((uint16_t)(rSI + 0xfffe));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0xfffe));
	push16(rAX);
	IC(7);
	POINT_PTR(0x1912);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(BPW(0xa));
	rAX = (uint16_t)((uint16_t)(rSI + 0xfffe));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0x0002));
	push16(rAX);
	IC(7);
	POINT_PTR(0x1924);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(BPW(0xa));
	rAX = (uint16_t)((uint16_t)(rSI + 0xfffd));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0x0003));
	push16(rAX);
	IC(7);
	POINT_PTR(0x1936);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(BPW(0xa));
	rAX = (uint16_t)((uint16_t)(rSI + 0xfffc));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0x0004));
	push16(rAX);
	IC(7);
	POINT_PTR(0x1948);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(2);
	goto L_194d;
L_194d:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 4029:298b: a dialogs routine (calls crt_1c5a) */
int rw_dialogs_298b(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(0x5a);
	IC(5);
	CALLF(0x0110, 0x1c5a, 0x2996);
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
	wr16(LIN(sES, rBX), 0x7);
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
	SET_ESW(0x6, 0x4029);
	SET_ESW(0x4, 0x17d0);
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
	rAX = BPW(0xc);
	SET_ESW(0x4a, rAX);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = BPW(0xe);
	SET_ESW(0x4c, rAX);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = BPW(0x10);
	SET_ESW(0x4e, rAX);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x1);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rDX = BPW(0x14);
	rAX = BPW(0x12);
	SET_ESW(0x58, rDX);
	SET_ESW(0x56, rAX);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0008)); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	IC(78);
	goto L_2a98;
L_2a98:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 4029:2f39: a dialogs routine (calls crt_1c5a, text_0b87, gfx_4025_000e, dlg_2535) */
int rw_dialogs_2f39(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rDI = BPW(0xa);
	push16(0x5a);
	IC(7);
	CALLF(0x0110, 0x1c5a, 0x2f48);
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
	wr16(LIN(sES, rBX), 0x5);
	push16(BPW(0x10));
	push16(BPW(0xe));
	IC(19);
	CALL_OWN(0x2535, 0x2f82);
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
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x48, rDI);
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
	IC(44);
	CALLF(0x4699, 0x0b87, 0x3013);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x0);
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
	rAX = ESW(0x50);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x0);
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
	IC(37);
	CALLF(0x4025, 0x000e, 0x308b);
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
	goto L_30ba;
L_30ba:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 4029:348c: a dialogs routine (calls text_0b87; floating point) */
int rw_dialogs_348c(void)
{
	enter(0x4);
	push16(rSI);
	push16(rDI);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(6);
	goto L_34cd;
L_3498:;
	rAX = BPW(0xa);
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
	CALLF(0x4699, 0x0b87, 0x34be);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	(void)alu_sub(BPW(-0x2), rDI, 0, 2, 0x38);
	IC(4);
	if (cond(14))
		goto L_34cc;
	rDI = BPW(-0x2);
	IC(1);
L_34cc:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_34cd:;
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x20);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x36)));
	SET_BPW(-0x4, rSI);
	x87_fild_m16(SSA(rBP - 0x4));
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x4));
	rAX = BPW(-0x4);
	exec_sahf();
	IC(14);
	if (cond(2)) {
		LOOP(0x3498);
		goto L_3498;
	}
	rAX = rDI;
	IC(2);
	goto L_34fb;
L_34fb:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 4029:34ff: a dialogs routine (calls crt_1c5a, text_0b87, gfx_4025_000e, dlg_2535, dialogs_348c; floating point) */
int rw_dialogs_34ff(void)
{
	enter(0x2);
	push16(rSI);
	push16(rDI);
	rDI = BPW(0xa);
	push16(0x5a);
	IC(6);
	CALLF(0x0110, 0x1c5a, 0x350f);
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
	wr16(LIN(sES, rBX), 0x3);
	push16(BPW(0x10));
	push16(BPW(0xe));
	IC(19);
	CALL_OWN(0x2535, 0x3549);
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
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = BPW(0x18);
	SET_BPW(-0x2, rAX);
	x87_fild_m16(SSA(rBP - 0x2));
	x87_fst_m64(LIN(sES, (uint16_t)(rBX + 0x36)), 1);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rDX = BPW(0x1c);
	rAX = BPW(0x1a);
	SET_ESW(0x1c, rDX);
	SET_ESW(0x1a, rAX);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x48, rDI);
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
	IC(65);
	CALLF(0x4699, 0x0b87, 0x361f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x0);
	les_bx(0x6);
	rDX = ESW(0x8);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x50, rAX);
	les_bx(0x6);
	push16(ESW(0x8));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(16);
	CALL_OWN(0x348c, 0x364f);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	les_bx(0x6);
	rDX = ESW(0x8);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x50), 0, 2, 0x0);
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
	IC(27);
	CALLF(0x4025, 0x000e, 0x36a8);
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
	goto L_36d7;
L_36d7:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 4029:381d: a dialogs routine (no calls) */
int rw_dialogs_381d(void)
{
	push16(rBP);
	rBP = rSP;
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) ^ (uint32_t)(rCX), 2, 0x0);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	IC(5);
	goto L_3861;
L_3826:;
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x4, 0, 2, 0x8); }
	IC(7);
	if (cond(5))
		goto L_3860;
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x004c)); (void)alu_sub(rd16(A), rCX, 0, 2, 0x38); }
	IC(7);
	if (cond(14))
		goto L_3860;
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rCX = ESW(0x4c);
	IC(6);
L_3860:;
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	IC(1);
L_3861:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0008)); (void)alu_sub(rd16(A), rDX, 0, 2, 0x38); }
	IC(3);
	if (cond(15)) {
		LOOP(0x3826);
		goto L_3826;
	}
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	IC(2);
	goto L_3895;
L_386e:;
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x4, 0, 2, 0x8); }
	IC(7);
	if (cond(5))
		goto L_3894;
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x4c, rCX);
	IC(6);
L_3894:;
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	IC(1);
L_3895:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0008)); (void)alu_sub(rd16(A), rDX, 0, 2, 0x3f); }
	IC(3);
	if (cond(15)) {
		LOOP(0x386e);
		goto L_386e;
	}
	rBP = pop16();
	IC(2);
	return retf();
}

/* 4029:38a0: a dialogs routine (no calls) */
int rw_dialogs_38a0(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) ^ (uint32_t)(rCX), 2, 0x0);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	IC(6);
	goto L_38f9;
L_38aa:;
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x5, 0, 2, 0x8); }
	IC(7);
	if (cond(4))
		goto L_38d2;
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x4, 0, 2, 0x8); }
	IC(7);
	if (cond(5))
		goto L_38f8;
L_38d2:;
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x004c)); (void)alu_sub(rd16(A), rCX, 0, 2, 0x38); }
	IC(7);
	if (cond(14))
		goto L_38f8;
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rCX = ESW(0x4c);
	IC(6);
L_38f8:;
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	IC(1);
L_38f9:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0008)); (void)alu_sub(rd16(A), rDX, 0, 2, 0x38); }
	IC(3);
	if (cond(15)) {
		LOOP(0x38aa);
		goto L_38aa;
	}
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	IC(2);
	goto L_39a6;
L_3907:;
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x5, 0, 2, 0x8); }
	IC(7);
	if (cond(5))
		goto L_3957;
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rCX;
	rAX = (uint16_t)alu_sub(rAX, ESW(0x4c), 0, 2, 0x0);
	rSI = rAX;
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x4c, rCX);
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0050)); uint32_t r = alu_add(rd16(A), rSI, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(21);
	goto L_39a5;
L_3957:;
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x4, 0, 2, 0x8); }
	IC(7);
	if (cond(5))
		goto L_39a5;
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rCX;
	rAX = (uint16_t)alu_sub(rAX, ESW(0x4c), 0, 2, 0x0);
	rSI = rAX;
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x4c, rCX);
	rAX = rDX;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0050)); uint32_t r = alu_add(rd16(A), rSI, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(20);
L_39a5:;
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	IC(1);
L_39a6:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0008)); (void)alu_sub(rd16(A), rDX, 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_39b2;
	IC(1);
	LOOP(0x3907);
	goto L_3907;
L_39b2:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 4029:42c9: a dialogs routine (calls ftol; floating point) */
int rw_dialogs_42c9(void)
{
	enter(0x2);
	push16(rSI);
	push16(rDI);
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rDI = rAX;
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x36)));
	SET_BPW(-0x2, rDI);
	x87_fild_m16(SSA(rBP - 0x2));
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x2));
	rAX = BPW(-0x2);
	exec_sahf();
	IC(25);
	if (cond(2))
		goto L_4311;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(1);
L_4311:;
	IC(1);
	goto L_4388;
L_4313:;
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001e)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	push16(sES);
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rSI = (uint16_t)alu_add(rSI, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rSI + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rSI + 0x36)));
	SET_BPW(-0x2, rDI);
	x87_fild_m16(SSA(rBP - 0x2));
	x87_reg(6, 0xc1);
	push16(rBX);
	IC(18);
	GAME_STACK_PUSHED(0x434b); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = pop16();
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	sES = pop16();
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(6);
	if (cond(4))
		goto L_4359;
	IC(1);
	goto L_43a0;
L_4359:;
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x36)));
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	rAX = rDI;
	SET_BPW(-0x2, rAX);
	x87_fild_m16(SSA(rBP - 0x2));
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x2));
	rAX = BPW(-0x2);
	exec_sahf();
	IC(16);
	if (cond(2))
		goto L_4388;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(1);
L_4388:;
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x000e)); (void)alu_sub(rd16(A), rDI, 0, 2, 0x8); }
	IC(7);
	if (cond(4))
		goto L_43a0;
	IC(1);
	LOOP(0x4313);
	goto L_4313;
L_43a0:;
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001e)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	IC(11);
	goto L_43be;
L_43be:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 4029:5260: a dialogs routine (calls gfx_state_028f, text_0684) */
int rw_dialogs_5260(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rDI = BPW(0xc);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(7);
	goto L_5514;
L_526d:;
	(void)alu_sub(BPW(0xa), rSI, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_5275;
	IC(1);
	goto L_5513;
L_5275:;
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(7);
	if (cond(5))
		goto L_528d;
	IC(1);
	goto L_5513;
L_528d:;
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	{ (void)alu_sub(rAX, 0x1, 0, 2, 0x8); }
	IC(8);
	if (cond(4))
		goto L_52ae;
	{ (void)alu_sub(rAX, 0x2, 0, 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_52ab;
	IC(1);
	goto L_54a9;
L_52ab:;
	IC(1);
	goto L_5513;
L_52ae:;
	{ (void)alu_sub(rDI, 0x1, 0, 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_52b6;
	IC(1);
	goto L_5381;
L_52b6:;
	push16(DGW(0xef28));
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x52bf);
	rCX = pop16();
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x14));
	push16(ESW(0x12));
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4a);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x2), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0x6e28), 0, 2, 0x0);
	push16(rAX);
	rAX = rSI;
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
	CALLF(0x4699, 0x0684, 0x5315);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xef2e));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x5321);
	rCX = pop16();
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x14));
	push16(ESW(0x12));
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4a);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x2), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0x6e28), 0, 2, 0x0);
	push16(rAX);
	rAX = rSI;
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
	CALLF(0x4699, 0x0684, 0x5377);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xef24));
	IC(3);
	goto L_5449;
L_5381:;
	push16(DGW(0xef28));
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x538a);
	rCX = pop16();
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x14));
	push16(ESW(0x12));
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4a);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x2), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0x6e28), 0, 2, 0x0);
	push16(rAX);
	rAX = rSI;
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
	CALLF(0x4699, 0x0684, 0x53e0);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xef28));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x53ec);
	rCX = pop16();
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x14));
	push16(ESW(0x12));
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4a);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x2), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0x6e28), 0, 2, 0x0);
	push16(rAX);
	rAX = rSI;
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
	CALLF(0x4699, 0x0684, 0x5442);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xef22));
	IC(2);
L_5449:;
	IC(1);
	CALLF(0x3fb1, 0x028f, 0x544e);
	rCX = pop16();
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x14));
	push16(ESW(0x12));
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4a);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x2), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0x6e28), 0, 2, 0x0);
	push16(rAX);
	rAX = rSI;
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
	CALLF(0x4699, 0x0684, 0x54a4);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(2);
	goto L_5513;
L_54a9:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_54b3;
	push16(DGW(0xef22));
	IC(2);
	goto L_54b7;
L_54b3:;
	push16(DGW(0xef24));
	IC(1);
L_54b7:;
	IC(1);
	CALLF(0x3fb1, 0x028f, 0x54bc);
	rCX = pop16();
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(ESW(0x14));
	push16(ESW(0x12));
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4a);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0x2), 0, 2, 0x0);
	push16(rAX);
	rAX = rSI;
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
	CALLF(0x4699, 0x0684, 0x550e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(2);
	goto L_5513;
L_5513:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_5514:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0008)); (void)alu_sub(rd16(A), rSI, 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_5520;
	IC(1);
	LOOP(0x526d);
	goto L_526d;
L_5520:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* ---- 45f7 (mouse): the mouse (INT 33h) ---- */

/* 45f7:0133: a mouse routine (no calls) */
int rw_mouse_0133(void)
{
	push16(rBP);
	rBP = rSP;
	(void)alu_sub(DGW(0x7030), 0x0, 0, 2, 0x3f);
	IC(4);
	if (cond(5))
		goto L_013f;
	rBP = pop16();
	IC(2);
	return retf();
L_013f:;
	SET_DGW(0x7032, 0x0);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 45f7:05e5: a mouse routine (calls crt_3688) */
int rw_mouse_05e5(void)
{
	push16(rBP);
	rBP = rSP;
	(void)alu_sub(DGW(0x7030), 0x0, 0, 2, 0x3f);
	IC(4);
	if (cond(5))
		goto L_05f1;
	rBP = pop16();
	IC(2);
	return retf();
L_05f1:;
	SET_DGW(0x7030, 0x0);
	(void)alu_sub(DGW(0x6e42), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0600;
	IC(1);
	goto L_0618;
L_0600:;
	SET_DGW(0xf1ce, 0x21);
	push16(sDS);
	push16(0xf1de);
	push16(sDS);
	push16(0xf1ce);
	push16(0x33);
	IC(7);
	CALLF(0x0110, 0x3688, 0x0615);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	IC(1);
L_0618:;
	rBP = pop16();
	IC(2);
	return retf();
}

/* ---- 467b (gfx_467b): low level helper (27 callers) ---- */

/* 467b:0005: a gfx_467b routine (calls crt_3688) */
int rw_gfx_467b_0005(void)
{
	enter(0x10);
	wrs8(SSA(rBP - 0xf), (uint8_t)(0x10));
	wrs8(SSA(rBP - 0x10), (uint8_t)(0x10));
	rAX = BPW(0x6);
	SET_BPW(-0xe, rAX);
	rAL = (uint8_t)(rds8(SSA(rBP + 0x8)));
	wrs8(SSA(rBP - 0x9), (uint8_t)(rAL));
	rAL = (uint8_t)(rds8(SSA(rBP + 0xa)));
	wrs8(SSA(rBP - 0xb), (uint8_t)(rAL));
	rAL = (uint8_t)(rds8(SSA(rBP + 0xc)));
	wrs8(SSA(rBP - 0xc), (uint8_t)(rAL));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	push16(0x10);
	IC(19);
	CALLF(0x0110, 0x3688, 0x003a);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	leave();
	IC(3);
	return retf();
}

/* 467b:003f: a gfx_467b routine (calls crt_3688) */
int rw_gfx_467b_003f(void)
{
	enter(0x10);
	wrs8(SSA(rBP - 0xf), (uint8_t)(0x10));
	wrs8(SSA(rBP - 0x10), (uint8_t)(0x1));
	rAL = (uint8_t)(rds8(SSA(rBP + 0x6)));
	wrs8(SSA(rBP - 0xd), (uint8_t)(rAL));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	push16(0x10);
	IC(13);
	CALLF(0x0110, 0x3688, 0x0062);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	leave();
	IC(3);
	return retf();
}

/* ---- 4681 (speaker): low level: nosound and the speaker ---- */

/* 4681:0007: a speaker routine (calls crt_a281, crt_9af6, speaker_0168) */
int rw_speaker_0007(void)
{
	push16(rBP);
	rBP = rSP;
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x3f);
	IC(4);
	if (cond(5))
		goto L_0013;
	rBP = pop16();
	IC(2);
	return retf();
L_0013:;
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x1, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0031;
	push16(BPW(0x6));
	IC(2);
	CALLF(0x0110, 0xa281, 0x0022);
	rCX = pop16();
	push16(BPW(0x8));
	IC(3);
	CALLF(0x0110, 0x9af6, 0x002b);
	rCX = pop16();
	IC(4);
	CALL_OWN(0x0168, 0x0031);
L_0031:;
	rBP = pop16();
	IC(2);
	return retf();
}

/* 4681:0111: a speaker routine (calls crt_1816) */
int rw_speaker_0111(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x2);
	push16(rSI);
	rSI = BPW(0x6);
	{ (void)alu_sub(rSI, 0x13, 0, 2, 0x3f); }
	IC(5);
	if (cond(3))
		goto L_0121;
	rSI = 0x13;
	IC(1);
L_0121:;
	a_[3] = 0;
	a_[2] = rSI;
	a_[1] = 0x12;
	a_[0] = 0x34dc;
	IC(5);
	if (unlikely(!(a_[2] | a_[3])) || lib_due()) { push16(a_[3]); push16(a_[2]); push16(a_[1]); push16(a_[0]); CALLF(0x0110, 0x1816, 0x012e); } else { GAME_STACK(4, 0x012e); { uint32_t a_l = (uint32_t)a_[1] << 16 | a_[0], b_l = (uint32_t)a_[3] << 16 | a_[2], v_; game_ldiv_stack((uint16_t)(rSP - 12), 0, a_l, b_l); v_ = game_ldiv(a_l, b_l, 0); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); } }
	SET_BPW(-0x2, rAX);
	rDX = 0x43;
	rAL = (uint8_t)(0xb6);
	IC(3);
	port_out(rDX, rAL, 1);
	rAX = BPW(-0x2);
	rBX = 0x100;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(4); BAIL_RW(0x013e); }
	push16(rDX);
	rDX = 0x42;
	rAX = pop16();
	IC(8);
	port_out(rDX, rAL, 1);
	rAX = BPW(-0x2);
	rBX = 0x100;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(4); BAIL_RW(0x014d); }
	rDX = 0x42;
	IC(6);
	port_out(rDX, rAL, 1);
	rDX = 0x61;
	IC(2);
	rAL = (uint8_t)port_in(rDX, 1);
	rAH = (uint8_t)(0x0);
	SET_BPW(-0x2, rAX);
	rAL = (uint8_t)(rds8(SSA(rBP - 0x2)));
	{ uint32_t r = alu_logic((uint32_t)(rAL) | (uint32_t)(0x3), 1, 0x3f); rAL = (uint8_t)(r); }
	rDX = 0x61;
	IC(6);
	port_out(rDX, rAL, 1);
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 4681:0168: a speaker routine (no calls) */
int rw_speaker_0168(void)
{
	if (unlikely(hal_on) && hal_run(HAL_nosound))
		return 1;
	enter(0x2);
	rDX = 0x61;
	IC(2);
	rAL = (uint8_t)port_in(rDX, 1);
	rAH = (uint8_t)(0x0);
	SET_BPW(-0x2, rAX);
	rAL = (uint8_t)(rds8(SSA(rBP - 0x2)));
	{ uint32_t r = alu_logic((uint32_t)(rAL) & (uint32_t)(0xfc), 1, 0x3f); rAL = (uint8_t)(r); }
	rDX = 0x61;
	IC(6);
	port_out(rDX, rAL, 1);
	leave();
	IC(3);
	return retf();
}

/* ---- 476a (kbd_low): low level keyboard ---- */

/* 476a:0013: a kbd_low routine (calls crt_21e2) */
int rw_kbd_low_0013(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rDI = BPW(0x6);
	{ (void)alu_sub(rDI, 0xa8, 0, 2, 0x30); }
	IC(7);
	if (cond(12))
		goto L_0025;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_004d;
L_0025:;
	rBX = rDI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rSI = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x9910))));
	{ (void)alu_sub(rSI, 0x80, 0, 2, 0x3f); }
	IC(5);
	if (cond(13))
		goto L_0049;
	{ uint32_t A = LIN(sDS, (uint16_t)(rSI + 0xc2eb)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x8), 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_0049;
	{ uint32_t A = SSA(rBP + 0x8); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x3), 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_0049;
	push16(rSI);
	IC(2);
	CALLF(0x0110, 0x21e2, 0x0046);
	rCX = pop16();
	IC(2);
	goto L_004d;
L_0049:;
	rAX = rSI;
	IC(2);
	goto L_004d;
L_004d:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* ---- 4770 (fg_line): graphics library: lines ---- */

/* 4770:0007: a fg_line routine (no calls; calls through a pointer) */
int rw_fg_line_0007(void)
{
	/* with an interrupt due the original runs, which takes it where it would */
	if (lib_due())
		return 0;
	/* stage 29: the C function, where the port draws natively */
	if (game_lineto((int16_t)rds16(SSA((uint16_t)(rSP + 4))), (int16_t)rds16(SSA((uint16_t)(rSP + 6)))) == 0) {
		rAX = 0;
		game_lineto_stack((uint16_t)(rSP + 4));
		GAME_DX();
		return retf();
	}
	push16(rBP);
	rBP = rSP;
	push16(rDI);
	push16(rSI);
	push16(BPW(0x6));
	push16(BPW(0x8));
	IC(6);
L_0012:;
	rBX = (uint16_t)alu_logic((uint32_t)(rBX) ^ (uint32_t)(rBX), 2, 0x0);
	rCX = BPW(0x6);
	rDX = BPW(0x8);
	(void)alu_sub(DGW(0x9a0c), rDX, 0, 2, 0x1f);
	exec_lahf();
	{ uint32_t r = alu_shift(23, rAH, 1, 1, 0x1); rAH = (uint8_t)(r); }
	{ uint32_t r = alu_shift(21, rBL, 1, 1, 0x0); rBL = (uint8_t)(r); }
	(void)alu_sub(DGW(0x9a08), rCX, 0, 2, 0x1f);
	exec_lahf();
	{ uint32_t r = alu_shift(23, rAH, 1, 1, 0x1); rAH = (uint8_t)(r); }
	{ uint32_t r = alu_shift(21, rBL, 1, 1, 0x0); rBL = (uint8_t)(r); }
	{ (void)alu_sub(rDX, DGW(0x9a0a), 0, 2, 0x1f); }
	exec_lahf();
	{ uint32_t r = alu_shift(23, rAH, 1, 1, 0x1); rAH = (uint8_t)(r); }
	{ uint32_t r = alu_shift(21, rBL, 1, 1, 0x0); rBL = (uint8_t)(r); }
	{ (void)alu_sub(rCX, DGW(0x9a06), 0, 2, 0x1f); }
	exec_lahf();
	{ uint32_t r = alu_shift(23, rAH, 1, 1, 0x1); rAH = (uint8_t)(r); }
	{ uint32_t r = alu_shift(21, rBL, 1, 1, 0x0); rBL = (uint8_t)(r); }
	rCX = DGW(0x99fe);
	rDX = DGW(0x9a00);
	(void)alu_sub(DGW(0x9a0c), rDX, 0, 2, 0x1f);
	exec_lahf();
	{ uint32_t r = alu_shift(23, rAH, 1, 1, 0x1); rAH = (uint8_t)(r); }
	{ uint32_t r = alu_shift(21, rBH, 1, 1, 0x0); rBH = (uint8_t)(r); }
	(void)alu_sub(DGW(0x9a08), rCX, 0, 2, 0x1f);
	exec_lahf();
	{ uint32_t r = alu_shift(23, rAH, 1, 1, 0x1); rAH = (uint8_t)(r); }
	{ uint32_t r = alu_shift(21, rBH, 1, 1, 0x0); rBH = (uint8_t)(r); }
	{ (void)alu_sub(rDX, DGW(0x9a0a), 0, 2, 0x1f); }
	exec_lahf();
	{ uint32_t r = alu_shift(23, rAH, 1, 1, 0x1); rAH = (uint8_t)(r); }
	{ uint32_t r = alu_shift(21, rBH, 1, 1, 0x0); rBH = (uint8_t)(r); }
	{ (void)alu_sub(rCX, DGW(0x9a06), 0, 2, 0x1f); }
	exec_lahf();
	{ uint32_t r = alu_shift(23, rAH, 1, 1, 0x1); rAH = (uint8_t)(r); }
	{ uint32_t r = alu_shift(21, rBH, 1, 1, 0x0); rBH = (uint8_t)(r); }
	rBX = (uint16_t)alu_logic((uint32_t)(rBX) | (uint32_t)(rBX), 2, 0x8);
	IC(39);
	if (cond(4))
		goto L_0074;
	{ (void)alu_logic((uint32_t)(rBL) & (uint32_t)(rBH), 1, 0x8); }
	IC(2);
	if (cond(5))
		goto L_0077;
	IC(1);
	goto L_007a;
L_0074:;
	IC(1);
	goto L_013a;
L_0077:;
	IC(1);
	goto L_1491;
L_007a:;
	{ uint32_t r = alu_logic((uint32_t)(rBH) | (uint32_t)(rBH), 1, 0x8); rBH = (uint8_t)(r); }
	IC(2);
	if (cond(5))
		goto L_008e;
	{ uint32_t A = SSA(rBP + 0x6); uint32_t t = rds16(A); wrs16(A, rCX); rCX = (uint16_t)t; }
	SET_DGW(0x99fe, rCX);
	{ uint32_t A = SSA(rBP + 0x8); uint32_t t = rds16(A); wrs16(A, rDX); rDX = (uint16_t)t; }
	SET_DGW(0x9a00, rDX);
	{ uint32_t t = rBL; rBL = (uint8_t)(rBH); rBH = (uint8_t)t; }
	IC(5);
L_008e:;
	{ uint32_t r = alu_shift(24, rBH, 1, 1, 0x1); rBH = (uint8_t)(r); }
	IC(2);
	if (cond(3))
		goto L_00b9;
	rAX = BPW(0x8);
	rAX = (uint16_t)alu_sub(rAX, DGW(0x9a00), 0, 2, 0x0);
	rDX = DGW(0x9a06);
	rDX = (uint16_t)alu_sub(rDX, DGW(0x99fe), 0, 2, 0x0);
	alu_mul1(1, rDX, 2, 0x0);
	rCX = BPW(0x6);
	rCX = (uint16_t)alu_sub(rCX, DGW(0x99fe), 0, 2, 0x0);
	if (unlikely(alu_div(1, rCX, 2))) { IC(7); BAIL_RW(0x00aa); }
	{ uint32_t A = DSA(0x9a00); uint32_t r = alu_add(rd16(A), rAX, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = DGW(0x9a06);
	SET_DGW(0x99fe, rAX);
	IC(12);
	LOOP(0x0012);
	goto L_0012;
L_00b9:;
	{ uint32_t r = alu_shift(24, rBH, 1, 1, 0x1); rBH = (uint8_t)(r); }
	IC(2);
	if (cond(3))
		goto L_00e4;
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_sub(rAX, DGW(0x99fe), 0, 2, 0x0);
	rDX = DGW(0x9a0a);
	rDX = (uint16_t)alu_sub(rDX, DGW(0x9a00), 0, 2, 0x0);
	alu_mul1(1, rDX, 2, 0x0);
	rCX = BPW(0x8);
	rCX = (uint16_t)alu_sub(rCX, DGW(0x9a00), 0, 2, 0x0);
	if (unlikely(alu_div(1, rCX, 2))) { IC(7); BAIL_RW(0x00d5); }
	{ uint32_t A = DSA(0x99fe); uint32_t r = alu_add(rd16(A), rAX, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = DGW(0x9a0a);
	SET_DGW(0x9a00, rAX);
	IC(12);
	LOOP(0x0012);
	goto L_0012;
L_00e4:;
	{ uint32_t r = alu_shift(24, rBH, 1, 1, 0x1); rBH = (uint8_t)(r); }
	IC(2);
	if (cond(3))
		goto L_010f;
	rAX = BPW(0x8);
	rAX = (uint16_t)alu_sub(rAX, DGW(0x9a00), 0, 2, 0x0);
	rDX = DGW(0x9a08);
	rDX = (uint16_t)alu_sub(rDX, DGW(0x99fe), 0, 2, 0x0);
	alu_mul1(1, rDX, 2, 0x0);
	rCX = BPW(0x6);
	rCX = (uint16_t)alu_sub(rCX, DGW(0x99fe), 0, 2, 0x0);
	if (unlikely(alu_div(1, rCX, 2))) { IC(7); BAIL_RW(0x0100); }
	{ uint32_t A = DSA(0x9a00); uint32_t r = alu_add(rd16(A), rAX, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = DGW(0x9a08);
	SET_DGW(0x99fe, rAX);
	IC(12);
	LOOP(0x0012);
	goto L_0012;
L_010f:;
	{ uint32_t r = alu_shift(24, rBH, 1, 1, 0x1); rBH = (uint8_t)(r); }
	IC(2);
	if (cond(3))
		goto L_0137;
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_sub(rAX, DGW(0x99fe), 0, 2, 0x0);
	rDX = DGW(0x9a0c);
	rDX = (uint16_t)alu_sub(rDX, DGW(0x9a00), 0, 2, 0x0);
	alu_mul1(1, rDX, 2, 0x0);
	rCX = BPW(0x8);
	rCX = (uint16_t)alu_sub(rCX, DGW(0x9a00), 0, 2, 0x0);
	if (unlikely(alu_div(1, rCX, 2))) { IC(7); BAIL_RW(0x012b); }
	{ uint32_t A = DSA(0x99fe); uint32_t r = alu_add(rd16(A), rAX, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = DGW(0x9a0c);
	SET_DGW(0x9a00, rAX);
	IC(11);
L_0137:;
	IC(1);
	LOOP(0x0012);
	goto L_0012;
L_013a:;
	sES = DGW(DG_FG_VSEG);
	rSI = BPW(0x8);
	rAX = DGW(0x9a00);
	rSI = (uint16_t)alu_sub(rSI, rAX, 0, 2, 0x3f);
	IC(5);
	if (cond(9))
		goto L_0158;
	rAX = BPW(0x8);
	rDX = DGW(0x99fe);
	{ uint32_t A = SSA(rBP + 0x6); uint32_t t = rds16(A); wrs16(A, rDX); rDX = (uint16_t)t; }
	SET_DGW(0x99fe, rDX);
	rSI = (uint16_t)alu_sub(0, rSI, 0, 2, 0x3f);
	IC(5);
L_0158:;
	rBX = DGW(0x99ee);
	IC(2);
	{ uint16_t t = rd16(LIN(sCS, (uint16_t)(rBX + 0x149f)));
	return jump_any(0x4770, t); }
L_1491:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	{ uint16_t v_ = pop16(); SET_DGW(0x9a00, v_); }
	{ uint16_t v_ = pop16(); SET_DGW(0x99fe, v_); }
	rSI = pop16();
	rDI = pop16();
	rBP = pop16();
	IC(7);
	return retf();
}

/* 4770:0d7e: a fg_line routine (no calls) */
int rw_fg_line_0d7e(void)
{
	if (unlikely(hal_on) && hal_run(HAL_line_x))
		goto L_1491;
	alu_mul1(0, DGW(DG_FG_PITCH), 2, 0x0);
	rDI = DGW(0x99fe);
	rCX = rDI;
	rDI = (uint16_t)alu_shift(24, rDI, 1, 2, 0x0);
	rDI = (uint16_t)alu_shift(24, rDI, 1, 2, 0x0);
	rDI = (uint16_t)alu_add(rDI, rAX, 0, 2, 0x0);
	rDX = 0x3c4;
	rAL = (uint8_t)(0x2);
	IC(8);
	port_out(rDX, rAL, 1);
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	{ uint32_t r = alu_logic((uint32_t)(rCL) & (uint32_t)(0x3), 1, 0x0); rCL = (uint8_t)(r); }
	rAH = (uint8_t)(0x88);
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	{ uint32_t r = alu_shift(24, rAH, n, 1, 0x0); rAH = (uint8_t)(r); } }
	rBX = BPW(0x6);
	rBX = (uint16_t)alu_sub(rBX, DGW(0x99fe), 0, 2, 0x10);
	IC(8);
	if (cond(9))
		goto L_0da8;
	IC(1);
	goto L_0e6f;
L_0da8:;
	{ (void)alu_sub(rBX, rSI, 0, 2, 0x1); }
	IC(2);
	if (cond(2))
		goto L_0e16;
	rAL = (uint8_t)(rAH);
	rCX = rBX;
	IC(3);
	if (rCX == 0)
		goto L_0e04;
	rSI = (uint16_t)alu_shift(23, rSI, 1, 2, 0x0);
	rBP = rSI;
	rBP = (uint16_t)alu_sub(rBP, rBX, 0, 2, 0x0);
	rBX = (uint16_t)alu_shift(23, rBX, 1, 2, 0x0);
	rSI = (uint16_t)alu_sub(rSI, rBX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rSI, 0, 2, 0x0);
	IC(6);
L_0dbe:;
	rBP = (uint16_t)alu_logic((uint32_t)(rBP) | (uint32_t)(rBP), 2, 0x10);
	IC(2);
	if (cond(8))
		goto L_0de5;
	push16(rBX);
	{ uint32_t r = alu_logic((uint32_t)(rAL) & (uint32_t)(0xf), 1, 0x0); rAL = (uint8_t)(r); }
	rBL = (uint8_t)(rAL);
	{ uint32_t r = alu_logic((uint32_t)(rBH) ^ (uint32_t)(rBH), 1, 0x0); rBH = (uint8_t)(r); }
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + 0xbb20))));
	IC(5);
	port_out(rDX, rAL, 1);
	rAL = (uint8_t)(rd8(DSA(DG_FG_COLORW)));
	str_stos(1, 0x0);
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	rBX = pop16();
	rDI = (uint16_t)alu_add(rDI, DGW(DG_FG_PITCH), 0, 2, 0x0);
	rBP = (uint16_t)alu_add(rBP, rSI, 0, 2, 0x0);
	{ uint32_t r = alu_shift(20, rAH, 1, 1, 0x1); rAH = (uint8_t)(r); }
	IC(9);
	if (cond(3))
		goto L_0ddf;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(1);
L_0ddf:;
	rAL = (uint8_t)(rAH);
	IC(2);
	if (--rCX != 0) {
		LOOP(0x0dbe);
		goto L_0dbe;
	}
	IC(1);
	goto L_0e04;
L_0de5:;
	rBP = (uint16_t)alu_add(rBP, rBX, 0, 2, 0x0);
	{ uint32_t r = alu_shift(20, rAH, 1, 1, 0x1); rAH = (uint8_t)(r); }
	IC(3);
	if (cond(3))
		goto L_0e00;
	push16(rBX);
	{ uint32_t r = alu_logic((uint32_t)(rAL) & (uint32_t)(0xf), 1, 0x0); rAL = (uint8_t)(r); }
	rBL = (uint8_t)(rAL);
	{ uint32_t r = alu_logic((uint32_t)(rBH) ^ (uint32_t)(rBH), 1, 0x0); rBH = (uint8_t)(r); }
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + 0xbb20))));
	IC(5);
	port_out(rDX, rAL, 1);
	rAL = (uint8_t)(rd8(DSA(DG_FG_COLORW)));
	str_stos(1, 0x0);
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	rBX = pop16();
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	{ uint32_t r = alu_logic((uint32_t)(rAL) ^ (uint32_t)(rAL), 1, 0x0); rAL = (uint8_t)(r); }
	IC(7);
L_0e00:;
	{ uint32_t r = alu_logic((uint32_t)(rAL) | (uint32_t)(rAH), 1, 0x0); rAL = (uint8_t)(r); }
	IC(2);
	if (--rCX != 0) {
		LOOP(0x0dbe);
		goto L_0dbe;
	}
L_0e04:;
	{ uint32_t r = alu_logic((uint32_t)(rAL) & (uint32_t)(0xf), 1, 0x0); rAL = (uint8_t)(r); }
	rBL = (uint8_t)(rAL);
	{ uint32_t r = alu_logic((uint32_t)(rBH) ^ (uint32_t)(rBH), 1, 0x0); rBH = (uint8_t)(r); }
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + 0xbb20))));
	IC(4);
	port_out(rDX, rAL, 1);
	rAL = (uint8_t)(rd8(DSA(DG_FG_COLORW)));
	str_stos(1, 0x0);
	IC(4);
	goto L_1491;
L_0e16:;
	push16(rBX);
	rBL = (uint8_t)(rAH);
	{ uint32_t r = alu_logic((uint32_t)(rBL) & (uint32_t)(0xf), 1, 0x0); rBL = (uint8_t)(r); }
	{ uint32_t r = alu_logic((uint32_t)(rBH) ^ (uint32_t)(rBH), 1, 0x0); rBH = (uint8_t)(r); }
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + 0xbb20))));
	IC(5);
	port_out(rDX, rAL, 1);
	rAL = (uint8_t)(rd8(DSA(DG_FG_COLORW)));
	str_stos(1, 0x0);
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	rBX = pop16();
	rCX = rSI;
	IC(7);
	if (rCX == 0)
		goto L_0e6c;
	rBX = (uint16_t)alu_shift(23, rBX, 1, 2, 0x0);
	rBP = rBX;
	rBP = (uint16_t)alu_sub(rBP, rSI, 0, 2, 0x0);
	rSI = (uint16_t)alu_shift(23, rSI, 1, 2, 0x0);
	rBX = (uint16_t)alu_sub(rBX, rSI, 0, 2, 0x0);
	rSI = (uint16_t)alu_add(rSI, rBX, 0, 2, 0x0);
	IC(6);
L_0e39:;
	rBP = (uint16_t)alu_logic((uint32_t)(rBP) | (uint32_t)(rBP), 2, 0x10);
	IC(2);
	if (cond(9))
		goto L_0e4c;
	rBP = (uint16_t)alu_add(rBP, rSI, 0, 2, 0x0);
	rDI = (uint16_t)alu_add(rDI, DGW(DG_FG_PITCH), 0, 2, 0x0);
	rAL = (uint8_t)(rd8(DSA(DG_FG_COLORW)));
	str_stos(1, 0x0);
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	IC(6);
	if (--rCX != 0) {
		LOOP(0x0e39);
		goto L_0e39;
	}
	IC(1);
	goto L_0e6c;
L_0e4c:;
	{ uint32_t r = alu_shift(20, rAH, 1, 1, 0x1); rAH = (uint8_t)(r); }
	rDI = (uint16_t)alu_add(rDI, 0x0, cpu.cf, 2, 0x0);
	push16(rBX);
	rBL = (uint8_t)(rAH);
	{ uint32_t r = alu_logic((uint32_t)(rBL) & (uint32_t)(0xf), 1, 0x0); rBL = (uint8_t)(r); }
	{ uint32_t r = alu_logic((uint32_t)(rBH) ^ (uint32_t)(rBH), 1, 0x0); rBH = (uint8_t)(r); }
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + 0xbb20))));
	IC(7);
	port_out(rDX, rAL, 1);
	rBX = pop16();
	rBP = (uint16_t)alu_add(rBP, rBX, 0, 2, 0x0);
	rDI = (uint16_t)alu_add(rDI, DGW(DG_FG_PITCH), 0, 2, 0x0);
	rAL = (uint8_t)(rd8(DSA(DG_FG_COLORW)));
	str_stos(1, 0x0);
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	IC(8);
	if (--rCX != 0) {
		LOOP(0x0e39);
		goto L_0e39;
	}
L_0e6c:;
	IC(1);
	goto L_1491;
L_0e6f:;
	rBX = (uint16_t)alu_sub(0, rBX, 0, 2, 0x0);
	{ (void)alu_sub(rBX, rSI, 0, 2, 0x1); }
	IC(3);
	if (cond(2))
		goto L_0edf;
	rAL = (uint8_t)(rAH);
	rCX = rBX;
	IC(3);
	if (rCX == 0)
		goto L_0ecd;
	rSI = (uint16_t)alu_shift(23, rSI, 1, 2, 0x0);
	rBP = rSI;
	rBP = (uint16_t)alu_sub(rBP, rBX, 0, 2, 0x0);
	rBX = (uint16_t)alu_shift(23, rBX, 1, 2, 0x0);
	rSI = (uint16_t)alu_sub(rSI, rBX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rSI, 0, 2, 0x0);
	IC(6);
L_0e87:;
	rBP = (uint16_t)alu_logic((uint32_t)(rBP) | (uint32_t)(rBP), 2, 0x10);
	IC(2);
	if (cond(8))
		goto L_0eae;
	push16(rBX);
	{ uint32_t r = alu_logic((uint32_t)(rAL) & (uint32_t)(0xf), 1, 0x0); rAL = (uint8_t)(r); }
	rBL = (uint8_t)(rAL);
	{ uint32_t r = alu_logic((uint32_t)(rBH) ^ (uint32_t)(rBH), 1, 0x0); rBH = (uint8_t)(r); }
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + 0xbb20))));
	IC(5);
	port_out(rDX, rAL, 1);
	rAL = (uint8_t)(rd8(DSA(DG_FG_COLORW)));
	str_stos(1, 0x0);
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	rBX = pop16();
	rDI = (uint16_t)alu_add(rDI, DGW(DG_FG_PITCH), 0, 2, 0x0);
	rBP = (uint16_t)alu_add(rBP, rSI, 0, 2, 0x0);
	{ uint32_t r = alu_shift(19, rAH, 1, 1, 0x1); rAH = (uint8_t)(r); }
	IC(9);
	if (cond(3))
		goto L_0ea8;
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	IC(1);
L_0ea8:;
	rAL = (uint8_t)(rAH);
	IC(2);
	if (--rCX != 0) {
		LOOP(0x0e87);
		goto L_0e87;
	}
	IC(1);
	goto L_0ecd;
L_0eae:;
	rBP = (uint16_t)alu_add(rBP, rBX, 0, 2, 0x0);
	{ uint32_t r = alu_shift(19, rAH, 1, 1, 0x1); rAH = (uint8_t)(r); }
	IC(3);
	if (cond(3))
		goto L_0ec9;
	push16(rBX);
	{ uint32_t r = alu_logic((uint32_t)(rAL) & (uint32_t)(0xf), 1, 0x0); rAL = (uint8_t)(r); }
	rBL = (uint8_t)(rAL);
	{ uint32_t r = alu_logic((uint32_t)(rBH) ^ (uint32_t)(rBH), 1, 0x0); rBH = (uint8_t)(r); }
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + 0xbb20))));
	IC(5);
	port_out(rDX, rAL, 1);
	rAL = (uint8_t)(rd8(DSA(DG_FG_COLORW)));
	str_stos(1, 0x0);
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	rBX = pop16();
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	{ uint32_t r = alu_logic((uint32_t)(rAL) ^ (uint32_t)(rAL), 1, 0x0); rAL = (uint8_t)(r); }
	IC(7);
L_0ec9:;
	{ uint32_t r = alu_logic((uint32_t)(rAL) | (uint32_t)(rAH), 1, 0x0); rAL = (uint8_t)(r); }
	IC(2);
	if (--rCX != 0) {
		LOOP(0x0e87);
		goto L_0e87;
	}
L_0ecd:;
	{ uint32_t r = alu_logic((uint32_t)(rAL) & (uint32_t)(0xf), 1, 0x0); rAL = (uint8_t)(r); }
	rBL = (uint8_t)(rAL);
	{ uint32_t r = alu_logic((uint32_t)(rBH) ^ (uint32_t)(rBH), 1, 0x0); rBH = (uint8_t)(r); }
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + 0xbb20))));
	IC(4);
	port_out(rDX, rAL, 1);
	rAL = (uint8_t)(rd8(DSA(DG_FG_COLORW)));
	str_stos(1, 0x0);
	IC(4);
	goto L_1491;
L_0edf:;
	push16(rBX);
	rBL = (uint8_t)(rAH);
	{ uint32_t r = alu_logic((uint32_t)(rBL) & (uint32_t)(0xf), 1, 0x0); rBL = (uint8_t)(r); }
	{ uint32_t r = alu_logic((uint32_t)(rBH) ^ (uint32_t)(rBH), 1, 0x0); rBH = (uint8_t)(r); }
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + 0xbb20))));
	IC(5);
	port_out(rDX, rAL, 1);
	rAL = (uint8_t)(rd8(DSA(DG_FG_COLORW)));
	str_stos(1, 0x0);
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	rBX = pop16();
	rCX = rSI;
	IC(7);
	if (rCX == 0)
		goto L_0f35;
	rBX = (uint16_t)alu_shift(23, rBX, 1, 2, 0x0);
	rBP = rBX;
	rBP = (uint16_t)alu_sub(rBP, rSI, 0, 2, 0x0);
	rSI = (uint16_t)alu_shift(23, rSI, 1, 2, 0x0);
	rBX = (uint16_t)alu_sub(rBX, rSI, 0, 2, 0x0);
	rSI = (uint16_t)alu_add(rSI, rBX, 0, 2, 0x0);
	IC(6);
L_0f02:;
	rBP = (uint16_t)alu_logic((uint32_t)(rBP) | (uint32_t)(rBP), 2, 0x10);
	IC(2);
	if (cond(9))
		goto L_0f15;
	rBP = (uint16_t)alu_add(rBP, rSI, 0, 2, 0x0);
	rDI = (uint16_t)alu_add(rDI, DGW(DG_FG_PITCH), 0, 2, 0x0);
	rAL = (uint8_t)(rd8(DSA(DG_FG_COLORW)));
	str_stos(1, 0x0);
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	IC(6);
	if (--rCX != 0) {
		LOOP(0x0f02);
		goto L_0f02;
	}
	IC(1);
	goto L_0f35;
L_0f15:;
	{ uint32_t r = alu_shift(19, rAH, 1, 1, 0x1); rAH = (uint8_t)(r); }
	rDI = (uint16_t)alu_sub(rDI, 0x0, cpu.cf, 2, 0x0);
	push16(rBX);
	rBL = (uint8_t)(rAH);
	{ uint32_t r = alu_logic((uint32_t)(rBL) & (uint32_t)(0xf), 1, 0x0); rBL = (uint8_t)(r); }
	{ uint32_t r = alu_logic((uint32_t)(rBH) ^ (uint32_t)(rBH), 1, 0x0); rBH = (uint8_t)(r); }
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + 0xbb20))));
	IC(7);
	port_out(rDX, rAL, 1);
	rBX = pop16();
	rBP = (uint16_t)alu_add(rBP, rBX, 0, 2, 0x0);
	rDI = (uint16_t)alu_add(rDI, DGW(DG_FG_PITCH), 0, 2, 0x0);
	rAL = (uint8_t)(rd8(DSA(DG_FG_COLORW)));
	str_stos(1, 0x0);
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	IC(8);
	if (--rCX != 0) {
		LOOP(0x0f02);
		goto L_0f02;
	}
L_0f35:;
	IC(1);
	goto L_1491;
L_1491:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_line_x);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	{ uint16_t v_ = pop16(); SET_DGW(0x9a00, v_); }
	{ uint16_t v_ = pop16(); SET_DGW(0x99fe, v_); }
	rSI = pop16();
	rDI = pop16();
	rBP = pop16();
	IC(7);
	return retf();
}

/* ---- 48bd (fg_image): graphics library: saving areas ---- */

/* 48bd:000b: a fg_image routine (no calls; calls through a pointer) */
int rw_fg_image_000b(void)
{
	/* with an interrupt due the original runs, which takes it where it would */
	if (lib_due())
		return 0;
	/* stage 29: the C function, where the port draws natively */
	if (game_getimage(FP(rds16(SSA((uint16_t)(rSP + 6))), rds16(SSA((uint16_t)(rSP + 4)))), rds16(SSA((uint16_t)(rSP + 8))), rds16(SSA((uint16_t)(rSP + 10))), (uint16_t)(rSP + 4)) == 0) {
		rAX = 0;
		GAME_DX();
		return retf();
	}
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x24, 0, 2, 0x3f);
	push16(rDI);
	push16(rSI);
	cpu.df = 0;
	rBX = DGW(0x99fe);
	rCX = rBX;
	rAX = DGW(0x9a00);
	rSI = DGW(0x99ee);
	IC(11);
	{ uint16_t t = rd16(LIN(sCS, (uint16_t)(rSI + 0x598)));
	return jump_any(0x48bd, t); }
}

/* 48bd:02cb: a fg_image routine (no calls) */
int rw_fg_image_02cb(void)
{
	if (unlikely(hal_on) && hal_run(HAL_getimage_x))
		goto L_0590;
	rDX = BPW(0xa);
	SET_BPW(-0x24, rDX);
	rDX = DGW(DG_FG_PITCH);
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	SET_BPW(-0x10, rDX);
	rDX = (uint16_t)alu_dec(rDX, 2, 0x0);
	alu_mul1(0, rDX, 2, 0x0);
	rBX = (uint16_t)alu_shift(26, rBX, 1, 2, 0x0);
	rBX = (uint16_t)alu_shift(26, rBX, 1, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	SET_BPW(-0x18, rBX);
	{ uint32_t r = alu_logic((uint32_t)(rCL) & (uint32_t)(0x3), 1, 0x0); rCL = (uint8_t)(r); }
	wrs8(SSA(rBP - 0x20), (uint8_t)(rCL));
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rDI = o_; sES = s_; }
	SET_BPW(-0x1c, rDI);
	push16(sDS);
	sDS = DGW(DG_FG_VSEG);
	{ uint32_t A = SSA(rBP + 0xa); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rDX = 0x3ce;
	rAL = (uint8_t)(0x4);
	IC(20);
	port_out(rDX, rAL, 1);
	IC(1);
L_02ff:;
	rAL = (uint8_t)(rds8(SSA(rBP - 0x20)));
	rDX = 0x3cf;
	IC(2);
	port_out(rDX, rAL, 1);
	rBX = BPW(0xa);
	rCX = BPW(0xc);
	rDX = BPW(-0x10);
	rDI = BPW(-0x1c);
	rSI = BPW(-0x18);
	IC(6);
L_0315:;
	str_movs(1, 3, 0x0);
	rDI = (uint16_t)alu_add(rDI, rBX, 0, 2, 0x0);
	rSI = (uint16_t)alu_sub(rSI, rDX, 0, 2, 0x0);
	IC(4);
	if (--rCX != 0) {
		LOOP(0x0315);
		goto L_0315;
	}
	{ uint32_t A = SSA(rBP - 0x24); uint32_t r = alu_dec(rds16(A), 2, 0x8); wrs16(A, (uint16_t)(r)); }
	IC(2);
	if (cond(4))
		goto L_0339;
	rCL = (uint8_t)(rds8(SSA(rBP - 0x20)));
	{ uint32_t r = alu_inc(rCL, 1, 0x0); rCL = (uint8_t)(r); }
	{ uint32_t r = alu_logic((uint32_t)(rCL) & (uint32_t)(0x3), 1, 0x0); rCL = (uint8_t)(r); }
	wrs8(SSA(rBP - 0x20), (uint8_t)(rCL));
	rAX = 0x1;
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	rAX = (uint16_t)alu_shift(24, rAX, n, 2, 0x0); }
	{ uint32_t A = SSA(rBP - 0x18); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x1c); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(9);
	LOOP(0x02ff);
	goto L_02ff;
L_0339:;
	sDS = pop16();
	IC(2);
	goto L_0590;
L_0590:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_getimage_x);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rSI = pop16();
	rDI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(6);
	return retf();
}

/* 48bd:033d: a fg_image routine (calls through a pointer) */
int rw_fg_image_033d(void)
{
	if (unlikely(hal_on) && hal_run(HAL_getimage_v))
		goto L_0590;
	rCX = DGW(DG_FG_PITCH);
	alu_mul1(0, rCX, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x1);
	{ uint32_t r = alu_add(rDL, rd8(DSA(0x9ff0)), cpu.cf, 1, 0x3f); rDL = (uint8_t)(r); }
	wrs8(SSA(rBP - 0xc), (uint8_t)(rDL));
	rSI = rBX;
	IC(7);
	CALLF_PTR(DG_FG_RBANK, 0x0352);
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rDI = o_; sES = s_; }
	rAX = BPW(0xa);
	rBX = rAX;
	rDX = BPW(0xc);
	rAX = (uint16_t)alu_add(rAX, rCX, 0, 2, 0x0);
	push16(sDS);
	SET_BPW(-0x8, sDS);
	sDS = DGW(DG_FG_VSEG);
	IC(8);
L_0367:;
	rCX = rBX;
	rSI = (uint16_t)alu_add(rSI, rCX, 0, 2, 0x1);
	IC(3);
	if (cond(2))
		goto L_0382;
	rSI = (uint16_t)alu_sub(rSI, rCX, 0, 2, 0x0);
	rCX = (uint16_t)alu_shift(24, rCX, 1, 2, 0x1);
	str_movs(2, 3, 0xf3);
	rCX = (uint16_t)alu_shift(21, rCX, 1, 2, 0x0);
	str_movs(1, 3, 0xf3);
	IC(5);
L_0377:;
	rSI = (uint16_t)alu_sub(rSI, rAX, 0, 2, 0x1);
	IC(2);
	if (cond(2))
		goto L_03ad;
	rDX = (uint16_t)alu_dec(rDX, 2, 0x8);
	IC(2);
	if (cond(5)) {
		LOOP(0x0367);
		goto L_0367;
	}
	sDS = pop16();
	IC(2);
	goto L_0590;
L_0382:;
	rCX = (uint16_t)alu_sub(rCX, rSI, 0, 2, 0x0);
	push16(rSI);
	rSI = (uint16_t)alu_sub(rSI, rBX, 0, 2, 0x0);
	rCX = (uint16_t)alu_shift(24, rCX, 1, 2, 0x1);
	str_movs(2, 3, 0xf3);
	rCX = (uint16_t)alu_shift(21, rCX, 1, 2, 0x1);
	str_movs(1, 3, 0xf3);
	push16(rAX);
	push16(rDX);
	push16(sDS);
	{ uint32_t A = SSA(rBP - 0xc); uint32_t r = alu_inc(rds8(A), 1, 0x3e); wrs8(A, (uint8_t)(r)); }
	rDL = (uint8_t)(rds8(SSA(rBP - 0xc)));
	sDS = BPW(-0x8);
	IC(14);
	CALLF_PTR(DG_FG_RBANK, 0x039f);
	sDS = pop16();
	rDX = pop16();
	rAX = pop16();
	rCX = pop16();
	rCX = (uint16_t)alu_shift(24, rCX, 1, 2, 0x1);
	str_movs(2, 3, 0xf3);
	rCX = (uint16_t)alu_shift(21, rCX, 1, 2, 0x0);
	str_movs(1, 3, 0xf3);
	IC(9);
	LOOP(0x0377);
	goto L_0377;
L_03ad:;
	push16(rAX);
	push16(rDX);
	push16(sDS);
	{ uint32_t A = SSA(rBP - 0xc); uint32_t r = alu_dec(rds8(A), 1, 0x3e); wrs8(A, (uint8_t)(r)); }
	rDL = (uint8_t)(rds8(SSA(rBP - 0xc)));
	sDS = BPW(-0x8);
	IC(7);
	CALLF_PTR(DG_FG_RBANK, 0x03bd);
	sDS = pop16();
	rDX = pop16();
	rAX = pop16();
	rDX = (uint16_t)alu_dec(rDX, 2, 0x8);
	IC(5);
	if (cond(5)) {
		LOOP(0x0367);
		goto L_0367;
	}
	sDS = pop16();
	IC(2);
	goto L_0590;
L_0590:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_getimage_v);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rSI = pop16();
	rDI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(6);
	return retf();
}

/* ---- 491a (fg_mode): graphics library: modes ---- */

/* 491a:0004: a fg_mode routine (no calls) */
int rw_fg_mode_0004(void)
{
	rAX = DGW(0xba5c);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	IC(3);
	return retf();
}

/* 491a:0009: a fg_mode routine (no calls) */
int rw_fg_mode_0009(void)
{
	rAX = DGW(0xba9a);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	IC(3);
	return retf();
}

/* ---- 494d (fg_joy): graphics library: joystick check ---- */

/* 494d:0005: a fg_joy routine (calls 4944:0007, 4948:000e; DOS int 21h) */
int rw_fg_joy_0005(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rDI);
	push16(flags_get());
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	push16(rAX);
	flags_set(pop16());
	push16(flags_get());
	rAX = pop16();
	flags_set(pop16());
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) & (uint32_t)(0xf000), 2, 0x0);
	{ (void)alu_sub(rAX, 0xf000, 0, 2, 0x3f); }
	IC(13);
	if (cond(5))
		goto L_0026;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	sES = rAX;
	rAX = (uint16_t)(rd16(LIN(sES, 0x0410)));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) & (uint32_t)(0x1000), 2, 0x3f);
	IC(5);
	if (cond(4))
		goto L_009c;
L_0026:;
	rAH = (uint8_t)(0x30);
	IC(2);
	compiled_int(0x21, 0x002a);
	rDI = BPW(0x6);
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) & (uint32_t)(0x1), 2, 0x0);
	rDI = (uint16_t)alu_shift(23, rDI, 1, 2, 0x0);
	rAH = (uint8_t)(0x3);
	rCX = rDI;
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	{ uint32_t r = alu_shift(23, rAH, n, 1, 0x0); rAH = (uint8_t)(r); } }
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) ^ (uint32_t)(rCX), 2, 0x0);
	rDX = 0x201;
	IC(9);
	if (unlikely(hal_on) && hal_run(HAL_joy_probe))
		goto L_009c;
	cpu.ifl = 0;
	IC(1);
	port_out(rDX, rAL, 1);
	IC(1);
L_0040:;
	rAL = (uint8_t)port_in(rDX, 1);
	rCX = (uint16_t)alu_add(rCX, 0x8, 0, 2, 0x3f);
	IC(3);
	if (cond(2))
		goto L_009c;
	{ uint32_t r = alu_logic((uint32_t)(rAL) ^ (uint32_t)(rAH), 1, 0x0); rAL = (uint8_t)(r); }
	{ (void)alu_logic((uint32_t)(rAH) & (uint32_t)(rAL), 1, 0x8); }
	IC(3);
	if (cond(4)) {
		LOOP(0x0040);
		goto L_0040;
	}
	cpu.ifl = 1;
	{ (void)alu_sub(rCX, 0x28, 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_009c;
	rAH = (uint8_t)(0xf);
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) ^ (uint32_t)(rCX), 2, 0x0);
	IC(2);
L_0056:;
	rAL = (uint8_t)port_in(rDX, 1);
	rCX = (uint16_t)alu_add(rCX, 0x8, 0, 2, 0x3f);
	IC(3);
	if (cond(2))
		goto L_0060;
	{ (void)alu_logic((uint32_t)(rAH) & (uint32_t)(rAL), 1, 0x3f); }
	IC(2);
	if (cond(5)) {
		LOOP(0x0056);
		goto L_0056;
	}
L_0060:;
	rAX = BPW(0x6);
	wr16(LIN(sDS, (uint16_t)(rDI + 0x9a1a)), rAX);
	push16(rAX);
	IC(4);
	CALLF(0x4944, 0x0007, 0x006d);
	rSP = (uint16_t)alu_add(rSP, 0x2, 0, 2, 0x0);
	rDX = rAX;
	rDX = (uint16_t)alu_shift(24, rDX, 1, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rDI + 0x9a12)), rDX);
	rAX = (uint16_t)alu_add(rAX, rDX, 0, 2, 0x3f);
	wr16(LIN(sDS, (uint16_t)(rDI + 0x9a16)), rAX);
	push16(BPW(0x6));
	IC(8);
	CALLF(0x4948, 0x000e, 0x0086);
	rSP = (uint16_t)alu_add(rSP, 0x2, 0, 2, 0x0);
	rDX = rAX;
	rDX = (uint16_t)alu_shift(24, rDX, 1, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rDI + 0x9a1a)), rDX);
	rAX = (uint16_t)alu_add(rAX, rDX, 0, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rDI + 0x9a0e)), rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(7);
L_0099:;
	rDI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
L_009c:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_joy_probe);
	cpu.ifl = 1;
	rAX = 0xffff;
	IC(3);
	LOOP(0x0099);
	goto L_0099;
}

/* ---- 4a0b (fg_put): graphics library: putting areas back ---- */

/* 4a0b:0001: a fg_put routine (no calls; calls through a pointer) */
int rw_fg_put_0001(void)
{
	/* with an interrupt due the original runs, which takes it where it would */
	if (lib_due())
		return 0;
	/* stage 29: the C function, where the port draws natively */
	if (game_putimage(FP(rds16(SSA((uint16_t)(rSP + 6))), rds16(SSA((uint16_t)(rSP + 4)))), rds16(SSA((uint16_t)(rSP + 8))), rds16(SSA((uint16_t)(rSP + 10))), (uint16_t)(rSP + 4)) == 0) {
		rAX = 0;
		GAME_DX();
		return retf();
	}
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x1e, 0, 2, 0x3f);
	push16(rDI);
	push16(rSI);
	cpu.df = 0;
	rAX = DGW(0x9a00);
	rBX = DGW(0x99fe);
	rCX = rBX;
	sES = DGW(DG_FG_VSEG);
	rSI = DGW(0x99ee);
	IC(12);
	{ uint16_t t = rd16(LIN(sCS, (uint16_t)(rSI + 0x6ea)));
	return jump_any(0x4a0b, t); }
}

/* 4a0b:043b: a fg_put routine (no calls) */
int rw_fg_put_043b(void)
{
	if (unlikely(hal_on) && hal_run(HAL_putimage_x))
		goto L_06e2;
	rDX = BPW(0xa);
	SET_BPW(-0x1e, rDX);
	rDX = DGW(DG_FG_PITCH);
	SET_BPW(-0xa, rDX);
	alu_mul1(0, rDX, 2, 0x0);
	rBX = (uint16_t)alu_shift(26, rBX, 1, 2, 0x0);
	rBX = (uint16_t)alu_shift(26, rBX, 1, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	SET_BPW(-0x12, rBX);
	{ uint32_t r = alu_logic((uint32_t)(rCL) & (uint32_t)(0x3), 1, 0x0); rCL = (uint8_t)(r); }
	rAL = (uint8_t)(0x1);
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	{ uint32_t r = alu_shift(23, rAL, n, 1, 0x0); rAL = (uint8_t)(r); } }
	wrs8(SSA(rBP - 0x1a), (uint8_t)(rCL));
	wrs8(SSA(rBP - 0x18), (uint8_t)(rAL));
	push16(sDS);
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sDS = s_; }
	SET_BPW(-0x16, rSI);
	{ uint32_t A = SSA(rBP + 0xa); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rDX = 0x3c4;
	rAL = (uint8_t)(0x2);
	IC(20);
	port_out(rDX, rAL, 1);
	IC(1);
L_0470:;
	rAL = (uint8_t)(rds8(SSA(rBP - 0x18)));
	rDX = 0x3c5;
	IC(2);
	port_out(rDX, rAL, 1);
	rBX = BPW(0xa);
	rCX = BPW(0xc);
	rDX = BPW(-0xa);
	rSI = BPW(-0x16);
	rDI = BPW(-0x12);
	IC(6);
L_0486:;
	str_movs(1, 3, 0x0);
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	rSI = (uint16_t)alu_add(rSI, rBX, 0, 2, 0x0);
	rDI = (uint16_t)alu_sub(rDI, rDX, 0, 2, 0x0);
	IC(5);
	if (--rCX != 0) {
		LOOP(0x0486);
		goto L_0486;
	}
	{ uint32_t A = SSA(rBP - 0x1e); uint32_t r = alu_dec(rds16(A), 2, 0x8); wrs16(A, (uint16_t)(r)); }
	IC(2);
	if (cond(4))
		goto L_04b2;
	rCL = (uint8_t)(rds8(SSA(rBP - 0x1a)));
	{ uint32_t r = alu_inc(rCL, 1, 0x0); rCL = (uint8_t)(r); }
	{ uint32_t r = alu_logic((uint32_t)(rCL) & (uint32_t)(0x3), 1, 0x0); rCL = (uint8_t)(r); }
	rAL = (uint8_t)(0x1);
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	{ uint32_t r = alu_shift(23, rAL, n, 1, 0x0); rAL = (uint8_t)(r); } }
	wrs8(SSA(rBP - 0x1a), (uint8_t)(rCL));
	wrs8(SSA(rBP - 0x18), (uint8_t)(rAL));
	rAX = 0x1;
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	rAX = (uint16_t)alu_shift(24, rAX, n, 2, 0x0); }
	{ uint32_t A = SSA(rBP - 0x12); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x16); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(12);
	LOOP(0x0470);
	goto L_0470;
L_04b2:;
	sDS = pop16();
	IC(2);
	goto L_06e2;
L_06e2:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_putimage_x);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rSI = pop16();
	rDI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(6);
	return retf();
}

/* 4a0b:04b6: a fg_put routine (calls through a pointer) */
int rw_fg_put_04b6(void)
{
	if (unlikely(hal_on) && hal_run(HAL_putimage_v))
		goto L_06e2;
	rCX = DGW(DG_FG_PITCH);
	alu_mul1(0, rCX, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x1);
	{ uint32_t r = alu_add(rDL, rd8(DSA(0x9ff0)), cpu.cf, 1, 0x3f); rDL = (uint8_t)(r); }
	wrs8(SSA(rBP - 0xe), (uint8_t)(rDL));
	rDI = rBX;
	IC(7);
	CALLF_PTR(DG_FG_WBANK, 0x04cb);
	rBX = BPW(0xa);
	rDX = BPW(0xc);
	rAX = rBX;
	rAX = (uint16_t)alu_add(rAX, rCX, 0, 2, 0x0);
	SET_BPW(-0x4, sDS);
	push16(sDS);
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sDS = s_; }
	IC(7);
L_04dc:;
	rCX = rBX;
	rDI = (uint16_t)alu_add(rDI, rCX, 0, 2, 0x1);
	IC(3);
	if (cond(2))
		goto L_04f7;
	rDI = (uint16_t)alu_sub(rDI, rCX, 0, 2, 0x0);
	rCX = (uint16_t)alu_shift(24, rCX, 1, 2, 0x1);
	str_movs(2, 3, 0xf3);
	rCX = (uint16_t)alu_shift(21, rCX, 1, 2, 0x0);
	str_movs(1, 3, 0xf3);
	IC(5);
L_04ec:;
	rDI = (uint16_t)alu_sub(rDI, rAX, 0, 2, 0x1);
	IC(2);
	if (cond(2))
		goto L_0524;
	rDX = (uint16_t)alu_dec(rDX, 2, 0x8);
	IC(2);
	if (cond(5)) {
		LOOP(0x04dc);
		goto L_04dc;
	}
	sDS = pop16();
	IC(2);
	goto L_06e2;
L_04f7:;
	push16(rAX);
	push16(rDX);
	rDX = rCX;
	rCX = (uint16_t)alu_sub(rCX, rDI, 0, 2, 0x0);
	push16(rDI);
	rDI = (uint16_t)alu_sub(rDI, rDX, 0, 2, 0x0);
	rCX = (uint16_t)alu_shift(24, rCX, 1, 2, 0x1);
	str_movs(2, 3, 0xf3);
	rCX = (uint16_t)alu_shift(21, rCX, 1, 2, 0x1);
	str_movs(1, 3, 0xf3);
	{ uint32_t A = SSA(rBP - 0xe); uint32_t r = alu_inc(rds8(A), 1, 0x3e); wrs8(A, (uint8_t)(r)); }
	rDL = (uint8_t)(rds8(SSA(rBP - 0xe)));
	push16(sDS);
	sDS = BPW(-0x4);
	IC(15);
	CALLF_PTR(DG_FG_WBANK, 0x0516);
	sDS = pop16();
	rCX = pop16();
	rCX = (uint16_t)alu_shift(24, rCX, 1, 2, 0x1);
	str_movs(2, 3, 0xf3);
	rCX = (uint16_t)alu_shift(21, rCX, 1, 2, 0x0);
	str_movs(1, 3, 0xf3);
	rDX = pop16();
	rAX = pop16();
	IC(9);
	LOOP(0x04ec);
	goto L_04ec;
L_0524:;
	push16(rAX);
	push16(rDX);
	{ uint32_t A = SSA(rBP - 0xe); uint32_t r = alu_dec(rds8(A), 1, 0x3e); wrs8(A, (uint8_t)(r)); }
	rDL = (uint8_t)(rds8(SSA(rBP - 0xe)));
	push16(sDS);
	sDS = BPW(-0x4);
	IC(7);
	CALLF_PTR(DG_FG_WBANK, 0x0534);
	sDS = pop16();
	rDX = pop16();
	rAX = pop16();
	rDX = (uint16_t)alu_dec(rDX, 2, 0x8);
	IC(5);
	if (cond(5)) {
		LOOP(0x04dc);
		goto L_04dc;
	}
	sDS = pop16();
	IC(2);
	goto L_06e2;
L_06e2:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_putimage_v);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rSI = pop16();
	rDI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(6);
	return retf();
}

/* ---- 4a7d (fg_rect): graphics library: boxes ---- */

/* 4a7d:022c: a fg_rect routine (no calls) */
int rw_fg_rect_022c(void)
{
	if (unlikely(hal_on) && hal_run(HAL_rect_x))
		goto L_04a5;
	rAX = rSI;
	rBX = rDI;
	alu_mul1(0, DGW(DG_FG_PITCH), 2, 0x0);
	rBX = (uint16_t)alu_shift(24, rBX, 1, 2, 0x0);
	rBX = (uint16_t)alu_shift(24, rBX, 1, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	push16(rBX);
	rDX = 0x3c4;
	rAL = (uint8_t)(0x2);
	IC(9);
	port_out(rDX, rAL, 1);
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	rAX = rDI;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) & (uint32_t)(0x3), 2, 0x0);
	rBH = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rDI + 0x9b6e))));
	rCX = BPW(0x8);
	rDI = rCX;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) & (uint32_t)(0x3), 2, 0x0);
	rBL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rDI + 0x9b72))));
	{ uint32_t r = alu_logic((uint32_t)(rAL) & (uint32_t)(0xfc), 1, 0x0); rAL = (uint8_t)(r); }
	rCX = (uint16_t)alu_sub(rCX, rAX, 0, 2, 0x0);
	rCX = (uint16_t)alu_shift(24, rCX, 1, 2, 0x0);
	rCX = (uint16_t)alu_shift(24, rCX, 1, 2, 0x8);
	IC(14);
	if (cond(5))
		goto L_0263;
	{ uint32_t r = alu_logic((uint32_t)(rBH) & (uint32_t)(rBL), 1, 0x0); rBH = (uint8_t)(r); }
	IC(1);
L_0263:;
	rSI = (uint16_t)alu_sub(0, rSI, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	rSI = (uint16_t)alu_add(rSI, BPW(0xc), 0, 2, 0x0);
	rDI = pop16();
	rAX = DGW(DG_FG_PITCH);
	rAX = (uint16_t)alu_sub(rAX, rCX, 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	SET_BPW(-0x4, rAX);
	rAH = (uint8_t)(rd8(DSA(DG_FG_COLOR)));
	IC(9);
L_0277:;
	push16(rCX);
	rAL = (uint8_t)(rBH);
	IC(2);
	port_out(rDX, rAL, 1);
	rAL = (uint8_t)(rAH);
	str_stos(1, 0x0);
	rCX = (uint16_t)alu_dec(rCX, 2, 0x18);
	IC(5);
	if (cond(8))
		goto L_0290;
	IC(1);
	if (cond(4))
		goto L_028a;
	rAL = (uint8_t)(0xf);
	IC(1);
	port_out(rDX, rAL, 1);
	rAL = (uint8_t)(rAH);
	str_stos(1, 0xf3);
	IC(3);
L_028a:;
	rAL = (uint8_t)(rBL);
	IC(1);
	port_out(rDX, rAL, 1);
	rAL = (uint8_t)(rAH);
	str_stos(1, 0x0);
	IC(3);
L_0290:;
	rDI = (uint16_t)alu_add(rDI, BPW(-0x4), 0, 2, 0x0);
	rCX = pop16();
	rSI = (uint16_t)alu_dec(rSI, 2, 0x8);
	IC(4);
	if (cond(5)) {
		LOOP(0x0277);
		goto L_0277;
	}
	IC(1);
	goto L_04a5;
L_04a5:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_rect_x);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rSI = pop16();
	rDI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(6);
	return retf();
}

/* ---- 4adc (fg_vga): graphics library: VGA and the colour table ---- */

/* 4adc:0533: a fg_vga routine (no calls) */
int rw_fg_vga_0533(void)
{
	if (unlikely(hal_on) && hal_run(HAL_dac_load))
		goto L_0552;
	rDX = 0x3da;
	{ uint32_t A = DSA(0x99fc); (void)alu_sub(rd8(A), 0x0, 0, 1, 0x9); }
	IC(3);
	if (cond(4))
		goto L_0542;
L_053d:;
	rAL = (uint8_t)port_in(rDX, 1);
	{ (void)alu_logic((uint32_t)(rAL) & (uint32_t)(0x8), 1, 0x9); }
	IC(3);
	if (cond(4)) {
		LOOP(0x053d);
		goto L_053d;
	}
L_0542:;
	cpu.ifl = 0;
	rDL = (uint8_t)(0xc8);
	rAL = (uint8_t)(rBL);
	IC(3);
	port_out(rDX, rAL, 1);
	rDX = (uint16_t)alu_inc(rDX, 2, 0x3e);
	IC(2);
L_0549:;
	str_lods(1, 3, 0x0);
	IC(1);
	port_out(rDX, rAL, 1);
	str_lods(1, 3, 0x0);
	IC(2);
	port_out(rDX, rAL, 1);
	str_lods(1, 3, 0x0);
	IC(2);
	port_out(rDX, rAL, 1);
	IC(2);
	if (--rCX != 0) {
		LOOP(0x0549);
		goto L_0549;
	}
	cpu.ifl = 1;
	IC(1);
L_0552:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_dac_load);
	IC(1);
	cpu.ip = pop16(); return 1;
}

/* ---- 4b31 (fg_svga): graphics library: SVGA banks (VESA) ---- */

/* 4b31:0003: a fg_svga routine (calls 09ae, 09ca, 09ec, 0a01, 0a45, 0ab2 and more; int 10h; calls through a pointer) */
int rw_fg_svga_0003(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rDI);
	push16(rSI);
	cpu.df = 0;
	rAH = (uint8_t)(0x1a);
	{ uint32_t r = alu_logic((uint32_t)(rAL) ^ (uint32_t)(rAL), 1, 0x3f); rAL = (uint8_t)(r); }
	push16(rBP);
	IC(9);
	compiled_int(0x10, 0x0010);
	rBP = pop16();
	{ (void)alu_sub(rAL, 0x1a, 0, 1, 0x8); }
	IC(3);
	if (cond(5))
		goto L_003e;
	rAX = 0xc000;
	sES = rAX;
	wr8(DSA(0x9fed), (uint8_t)(0x7));
	wr8(DSA(0x9fee), (uint8_t)(0x0));
	wr8(DSA(0x9ff2), (uint8_t)(0x0));
	SET_DGW(0x99f8, 0x100);
	rBX = BPW(0x6);
	{ (void)alu_sub(rBX, 0x1b, 0, 2, 0x3f); }
	IC(9);
	if (cond(7))
		goto L_0043;
	rBX = (uint16_t)alu_shift(23, rBX, 1, 2, 0x3f);
	IC(2);
	{ uint16_t t = rd16(LIN(sCS, (uint16_t)(rBX + 0x14c2)));
	switch (t) {
	case 0x0043:
		goto L_0043;
	case 0x0685:
		goto L_0685;
	case 0x0062:
		goto L_0062;
	case 0x0086:
		goto L_0086;
	case 0x00d7:
		goto L_00d7;
	case 0x0108:
		goto L_0108;
	case 0x0138:
		goto L_0138;
	case 0x018b:
		goto L_018b;
	case 0x01ab:
		goto L_01ab;
	case 0x01cb:
		goto L_01cb;
	case 0x020e:
		goto L_020e;
	case 0x0560:
		goto L_0560;
	case 0x0454:
		goto L_0454;
	case 0x045d:
		goto L_045d;
	case 0x047d:
		goto L_047d;
	case 0x0265:
		goto L_0265;
	case 0x027c:
		goto L_027c;
	case 0x02db:
		goto L_02db;
	case 0x0309:
		goto L_0309;
	case 0x0344:
		goto L_0344;
	case 0x04d7:
		goto L_04d7;
	case 0x0399:
		goto L_0399;
	case 0x0653:
		goto L_0653;
	case 0x0589:
		goto L_0589;
	case 0x05b2:
		goto L_05b2;
	case 0x04fc:
		goto L_04fc;
	case 0x0602:
		goto L_0602;
	default: break;
	}
	return jump_any(0x4b31, t); }
L_003e:;
	rBP = (uint16_t)alu_logic((uint32_t)(rBP) ^ (uint32_t)(rBP), 2, 0x3f);
	IC(2);
	goto L_06fe;
L_0043:;
	rDI = 0x25;
	rSI = 0xbd70;
	rCX = 0x5;
	str_cmps(1, 3, 0xf2);
	IC(5);
	if (cond(5))
		goto L_00b2;
	rDX = 0x3ce;
	rAX = 0x200f;
	IC(2);
	port_out(rDX, rAX, 2);
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	IC(2);
	rAL = (uint8_t)port_in(rDX, 1);
	{ (void)alu_sub(rAL, 0x21, 0, 1, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_0086;
	{ (void)alu_sub(rAL, 0x20, 0, 1, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_00b2;
L_0062:;
	IC(1);
	CALL_NEAR(0x09ae, 0x0065);
	SET_DGW(0x99f8, rAX);
	rSI = 0xbd81;
	rAX = 0x0705;
	rBX = 0x0bc2;
	rCX = 0x0bef;
	rDX = 0x0c18;
	rDI = 0x111e;
	rBP = 0x2;
	IC(9);
	goto L_06bf;
L_0086:;
	IC(1);
	CALL_NEAR(0x09ca, 0x0089);
	SET_DGW(0x99f8, rAX);
	rSI = 0xbd87;
	rAX = 0x0705;
	rBX = 0x0c41;
	rCX = 0x0c63;
	rDX = 0x0c7f;
	rDI = 0x111e;
	wr8(DSA(0x9ff2), (uint8_t)(0xc));
	rBP = 0x3;
	IC(10);
	goto L_06bf;
L_00af:;
	IC(1);
	goto L_0168;
L_00b2:;
	rDI = 0x31;
	rSI = 0xbd76;
	rCX = 0x9;
	str_cmps(1, 3, 0xf2);
	IC(5);
	if (cond(5)) {
		LOOP(0x00af);
		goto L_00af;
	}
	{ uint32_t A = LIN(sES, 0x0040); (void)alu_sub(rd16(A), 0x3133, 0, 2, 0x3f); }
	IC(2);
	if (cond(5)) {
		LOOP(0x00af);
		goto L_00af;
	}
	rAL = (uint8_t)(rd8(LIN(sES, 0x0043)));
	{ (void)alu_sub(rAL, 0x31, 0, 1, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_00d7;
	{ (void)alu_sub(rAL, 0x32, 0, 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_0108;
	IC(1);
	goto L_0138;
L_00d7:;
	rAX = (uint16_t)(rd16(LIN(sES, 0x0010)));
	SET_DGW(0x9fea, rAX);
	IC(3);
	CALL_NEAR(0x09ec, 0x00e1);
	SET_DGW(0x99f8, rAX);
	rSI = 0xbd8d;
	rAX = 0x073f;
	rBX = 0x0ca0;
	rCX = rBX;
	rDX = rBX;
	rDI = 0x114b;
	wr8(DSA(0x9fed), (uint8_t)(0x3));
	wr8(DSA(0x9fee), (uint8_t)(0x1));
	rBP = 0x4;
	IC(11);
	goto L_06bf;
L_0108:;
	rAX = (uint16_t)(rd16(LIN(sES, 0x0010)));
	SET_DGW(0x9fea, rAX);
	IC(3);
	CALL_NEAR(0x09ec, 0x0112);
	SET_DGW(0x99f8, rAX);
	rSI = 0xbd93;
	rAX = 0x0751;
	rBX = 0x0cff;
	rCX = 0x0cc1;
	rDX = 0x0ce2;
	rDI = 0x114b;
	wr8(DSA(0x9ff2), (uint8_t)(0x8));
	rBP = 0x5;
	IC(10);
	goto L_06bf;
L_0138:;
	rAX = (uint16_t)(rd16(LIN(sES, 0x0010)));
	SET_DGW(0x9fea, rAX);
	IC(3);
	CALL_NEAR(0x0a01, 0x0142);
	SET_DGW(0x99f8, rAX);
	rSI = 0xbd99;
	rAX = 0x0751;
	rBX = 0x0cff;
	rCX = 0x0cc1;
	rDX = 0x0ce2;
	rDI = 0x117e;
	wr8(DSA(0x9ff2), (uint8_t)(0xc));
	rBP = 0x6;
	IC(10);
	goto L_06bf;
L_0168:;
	rAX = 0x5f00;
	IC(2);
	compiled_int(0x10, 0x016d);
	{ (void)alu_sub(rAL, 0x5f, 0, 1, 0x8); }
	IC(2);
	if (cond(5))
		goto L_01eb;
	rCL = (uint8_t)(0x4);
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	{ uint32_t r = alu_shift(24, rBL, n, 1, 0x0); rBL = (uint8_t)(r); } }
	{ uint32_t r = alu_logic((uint32_t)(rBL) & (uint32_t)(0xf), 1, 0x0); rBL = (uint8_t)(r); }
	{ uint32_t r = alu_logic((uint32_t)(rBH) ^ (uint32_t)(rBH), 1, 0x0); rBH = (uint8_t)(r); }
	rBX = (uint16_t)alu_logic((uint32_t)(rBX) | (uint32_t)(rBX), 2, 0x9);
	IC(6);
	if (cond(4))
		goto L_018b;
	rBX = (uint16_t)alu_dec(rBX, 2, 0x3e);
	IC(2);
	if (cond(4))
		goto L_01ab;
	rBX = (uint16_t)alu_dec(rBX, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_018b;
	rBX = (uint16_t)alu_dec(rBX, 2, 0x3e);
	IC(2);
	if (cond(4))
		goto L_01cb;
	rBX = (uint16_t)alu_dec(rBX, 2, 0x0);
	rBX = (uint16_t)alu_dec(rBX, 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_01eb;
L_018b:;
	SET_DGW(0x99f8, 0x100);
	rSI = 0xbda5;
	rAX = 0x07ad;
	rBX = 0x0d4c;
	rCX = rBX;
	rDX = rBX;
	rDI = 0x11f8;
	rBP = 0x7;
	IC(9);
	goto L_06bf;
L_01ab:;
	IC(1);
	CALL_NEAR(0x0a45, 0x01ae);
	SET_DGW(0x99f8, rAX);
	rSI = 0xbdab;
	rAX = 0x07d0;
	rBX = 0x0d66;
	rCX = rBX;
	rDX = rBX;
	rDI = 0x120b;
	rBP = 0x8;
	IC(9);
	goto L_06bf;
L_01cb:;
	IC(1);
	CALL_NEAR(0x0a45, 0x01ce);
	SET_DGW(0x99f8, rAX);
	rSI = 0xbdb1;
	rAX = 0x07d0;
	rBX = 0x0d66;
	rCX = rBX;
	rDX = rBX;
	rDI = 0x120b;
	rBP = 0x9;
	IC(9);
	goto L_06bf;
L_01eb:;
	rBX = (uint16_t)(rd16(LIN(sES, 0x0037)));
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd8(A), 0x77, 0, 1, 0x8); }
	IC(3);
	if (cond(5))
		goto L_0237;
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); (void)alu_sub(rd16(A), 0x6699, 0, 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_0237;
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0001))));
	{ (void)alu_sub(rAL, 0x22, 0, 1, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_020e;
	{ uint32_t r = alu_logic((uint32_t)(rAL) | (uint32_t)(rAL), 1, 0x3f); rAL = (uint8_t)(r); }
	IC(2);
	if (cond(4))
		goto L_020e;
	{ (void)alu_sub(rAL, 0x11, 0, 1, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_0237;
L_020e:;
	IC(1);
	CALL_NEAR(0x0ab2, 0x0211);
	SET_DGW(0x99f8, rAX);
	rSI = 0xbdc3;
	rAX = 0x0822;
	rBX = 0x0dc9;
	rCX = 0x0dee;
	rDX = 0x0e07;
	rDI = 0x1283;
	wr8(DSA(0x9ff2), (uint8_t)(0x8));
	rBP = 0xa;
	IC(10);
	goto L_06bf;
L_0237:;
	rDX = 0x3c4;
	rAX = 0xb;
	IC(2);
	port_out(rDX, rAX, 2);
	IC(1);
	rAX = (uint16_t)port_in(rDX, 2);
	rAL = (uint8_t)(0xe);
	IC(2);
	port_out(rDX, rAL, 1);
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	IC(2);
	rAL = (uint8_t)port_in(rDX, 1);
	rAH = (uint8_t)(rAL);
	{ uint32_t r = alu_logic((uint32_t)(rAL) ^ (uint32_t)(rAL), 1, 0x0); rAL = (uint8_t)(r); }
	IC(3);
	port_out(rDX, rAL, 1);
	IC(1);
	rAL = (uint8_t)port_in(rDX, 1);
	{ uint32_t r = alu_logic((uint32_t)(rAL) & (uint32_t)(0xf), 1, 0x0); rAL = (uint8_t)(r); }
	rBH = (uint8_t)(rAL);
	rAL = (uint8_t)(rAH);
	IC(4);
	port_out(rDX, rAL, 1);
	{ (void)alu_sub(rBH, 0x2, 0, 1, 0x8); }
	IC(3);
	if (cond(5))
		goto L_02a6;
	rAL = (uint8_t)(rAH);
	{ uint32_t r = alu_logic((uint32_t)(rAL) ^ (uint32_t)(0x2), 1, 0x0); rAL = (uint8_t)(r); }
	IC(2);
	port_out(rDX, rAL, 1);
	rDX = (uint16_t)alu_dec(rDX, 2, 0x0);
	rAL = (uint8_t)(0xb);
	IC(3);
	port_out(rDX, rAL, 1);
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	IC(2);
	rAL = (uint8_t)port_in(rDX, 1);
	{ (void)alu_sub(rAL, 0x2, 0, 1, 0x3f); }
	IC(3);
	if (cond(7))
		goto L_027c;
L_0265:;
	IC(1);
	CALL_NEAR(0x0b44, 0x0268);
	SET_DGW(0x99f8, rAX);
	rSI = 0xbdf9;
	rAX = 0x08c3;
	rDI = 0x13ae;
	rBP = 0xf;
	IC(6);
	goto L_0291;
L_027c:;
	IC(1);
	CALL_NEAR(0x0b4e, 0x027f);
	SET_DGW(0x99f8, rAX);
	rSI = 0xbdff;
	rAX = 0x08e2;
	rDI = 0x13d8;
	rBP = 0x10;
	IC(5);
L_0291:;
	rBX = 0x0fa7;
	rCX = rBX;
	rDX = rBX;
	wr8(DSA(0x9fed), (uint8_t)(0x3));
	wr8(DSA(0x9fee), (uint8_t)(0x1));
	IC(6);
	goto L_06bf;
L_02a6:;
	rDX = 0x3cd;
	IC(1);
	rAL = (uint8_t)port_in(rDX, 1);
	rAH = (uint8_t)(rAL);
	rAL = (uint8_t)(0x55);
	IC(3);
	port_out(rDX, rAL, 1);
	IC(1);
	rAL = (uint8_t)port_in(rDX, 1);
	{ uint32_t t = rAH; rAH = (uint8_t)(rAL); rAL = (uint8_t)t; }
	IC(2);
	port_out(rDX, rAL, 1);
	{ (void)alu_sub(rAH, 0x55, 0, 1, 0x8); }
	IC(3);
	if (cond(5))
		goto L_02d9;
	push16(sES);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	sES = rAX;
	rDX = (uint16_t)(rd16(LIN(sES, 0x0463)));
	sES = pop16();
	rAL = (uint8_t)(0x33);
	IC(6);
	port_out(rDX, rAL, 1);
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	IC(2);
	rAL = (uint8_t)port_in(rDX, 1);
	rAH = (uint8_t)(rAL);
	{ uint32_t r = alu_logic((uint32_t)(rAL) ^ (uint32_t)(0xf), 1, 0x0); rAL = (uint8_t)(r); }
	rBL = (uint8_t)(rAL);
	IC(4);
	port_out(rDX, rAL, 1);
	IC(1);
	rAL = (uint8_t)port_in(rDX, 1);
	{ uint32_t t = rAH; rAH = (uint8_t)(rAL); rAL = (uint8_t)t; }
	IC(2);
	port_out(rDX, rAL, 1);
	{ (void)alu_sub(rAH, rBL, 0, 1, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_02db;
	IC(1);
	goto L_0309;
L_02d9:;
	IC(1);
	goto L_0337;
L_02db:;
	IC(1);
	CALL_NEAR(0x0b5d, 0x02de);
	SET_DGW(0x99f8, rAX);
	rSI = 0xbe05;
	rAX = 0x0704;
	rBX = 0x0fc5;
	rCX = 0x0fdf;
	rDX = 0x0ffa;
	rDI = 0x142a;
	wr8(DSA(0x9ff2), (uint8_t)(0x8));
	wr8(DSA(0x9fed), (uint8_t)(0x3));
	rBP = 0x11;
	IC(11);
	goto L_06bf;
L_0309:;
	IC(1);
	CALL_NEAR(0x0b5d, 0x030c);
	SET_DGW(0x99f8, rAX);
	rSI = 0xbe0b;
	rAX = 0x0704;
	rBX = 0x100f;
	rCX = 0x1029;
	rDX = 0x1041;
	rDI = 0x1452;
	wr8(DSA(0x9ff2), (uint8_t)(0xc));
	wr8(DSA(0x9fed), (uint8_t)(0x3));
	rBP = 0x12;
	IC(11);
	goto L_06bf;
L_0337:;
	rAX = 0x6f00;
	rBX = (uint16_t)alu_logic((uint32_t)(rBX) ^ (uint32_t)(rBX), 2, 0x3f);
	IC(3);
	compiled_int(0x10, 0x033e);
	{ (void)alu_sub(rBX, 0x5637, 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_0373;
L_0344:;
	IC(1);
	CALL_NEAR(0x0b74, 0x0347);
	SET_DGW(0x99f8, rAX);
	rSI = 0xbe11;
	rAX = 0x0923;
	rBX = 0x1054;
	rCX = rBX;
	rDX = rBX;
	rDI = 0x1474;
	wr8(DSA(0x9fed), (uint8_t)(0x3));
	wr8(DSA(0x9fee), (uint8_t)(0x1));
	wr8(DSA(0x9ff2), (uint8_t)(0x80));
	rBP = 0x13;
	IC(12);
	goto L_06bf;
L_0373:;
	rDX = 0x3d4;
	rAX = 0x4838;
	IC(2);
	port_out(rDX, rAX, 2);
	rAL = (uint8_t)(0x30);
	IC(2);
	port_out(rDX, rAL, 1);
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	IC(2);
	rAL = (uint8_t)port_in(rDX, 1);
	{ uint32_t r = alu_logic((uint32_t)(rAL) & (uint32_t)(0xf0), 1, 0x0); rAL = (uint8_t)(r); }
	{ (void)alu_sub(rAL, 0x80, 0, 1, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_0399;
	{ (void)alu_sub(rAL, 0x90, 0, 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_0399;
	{ (void)alu_sub(rAL, 0xa0, 0, 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_0399;
	{ (void)alu_sub(rAL, 0xb0, 0, 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_0399;
	{ (void)alu_sub(rAL, 0xc0, 0, 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_0399;
	{ (void)alu_sub(rAL, 0xd0, 0, 1, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_03c3;
L_0399:;
	IC(1);
	CALL_NEAR(0x0b26, 0x039c);
	SET_DGW(0x99f8, rAX);
	rSI = 0xbdf3;
	rAX = 0x08b3;
	rBX = 0x0f80;
	rCX = rBX;
	rDX = rBX;
	rDI = 0x1381;
	wr8(DSA(0x9fed), (uint8_t)(0x3));
	wr8(DSA(0x9fee), (uint8_t)(0x1));
	rBP = 0x15;
	IC(11);
	goto L_06bf;
L_03c3:;
	rAX = 0x4756;
	{ uint32_t A = LIN(sES, 0x007d); (void)alu_sub(rd16(A), rAX, 0, 2, 0x8); }
	IC(3);
	if (cond(5))
		goto L_03d7;
	rAX = 0x3d41;
	{ uint32_t A = LIN(sES, 0x007f); (void)alu_sub(rd16(A), rAX, 0, 2, 0x8); }
	IC(3);
	if (cond(4))
		goto L_03da;
L_03d7:;
	IC(1);
	goto L_04a6;
L_03da:;
	rDX = 0x3ce;
	rAX = 0x50f;
	IC(2);
	port_out(rDX, rAX, 2);
	push16(sES);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	sES = rAX;
	rDX = (uint16_t)(rd16(LIN(sES, 0x0463)));
	rAX = 0x8529;
	IC(6);
	port_out(rDX, rAX, 2);
	sES = pop16();
	push16(rDX);
	rDL = (uint8_t)(0xc4);
	rAX = 0x4806;
	IC(5);
	port_out(rDX, rAX, 2);
	rDX = pop16();
	rAL = (uint8_t)(0x2b);
	IC(3);
	port_out(rDX, rAL, 1);
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	IC(2);
	rAL = (uint8_t)port_in(rDX, 1);
	rAH = (uint8_t)(rAL);
	rAL = (uint8_t)(0xaa);
	IC(3);
	port_out(rDX, rAL, 1);
	IC(1);
	rAL = (uint8_t)port_in(rDX, 1);
	{ uint32_t t = rAH; rAH = (uint8_t)(rAL); rAL = (uint8_t)t; }
	IC(2);
	port_out(rDX, rAL, 1);
	{ (void)alu_sub(rAH, 0xaa, 0, 1, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_0454;
	rDL = (uint8_t)(0xc4);
	rAL = (uint8_t)(0x12);
	IC(2);
	port_out(rDX, rAL, 1);
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	IC(2);
	rAL = (uint8_t)port_in(rDX, 1);
	rAH = (uint8_t)(rAL);
	{ uint32_t r = alu_logic((uint32_t)(rAL) & (uint32_t)(0xbf), 1, 0x0); rAL = (uint8_t)(r); }
	IC(3);
	port_out(rDX, rAL, 1);
	IC(1);
	rAL = (uint8_t)port_in(rDX, 1);
	rBL = (uint8_t)(rAL);
	rAL = (uint8_t)(rAH);
	{ uint32_t r = alu_logic((uint32_t)(rAL) | (uint32_t)(0x40), 1, 0x0); rAL = (uint8_t)(r); }
	IC(4);
	port_out(rDX, rAL, 1);
	IC(1);
	rAL = (uint8_t)port_in(rDX, 1);
	rBH = (uint8_t)(rAL);
	rAL = (uint8_t)(rAH);
	IC(3);
	port_out(rDX, rAL, 1);
	{ (void)alu_logic((uint32_t)(rBL) & (uint32_t)(0x40), 1, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_045d;
	{ (void)alu_logic((uint32_t)(rBH) & (uint32_t)(0x40), 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_045d;
	rDX = (uint16_t)alu_dec(rDX, 2, 0x0);
	rAL = (uint8_t)(0x10);
	IC(2);
	port_out(rDX, rAL, 1);
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	IC(2);
	rAL = (uint8_t)port_in(rDX, 1);
	rAH = (uint8_t)(rAL);
	{ uint32_t r = alu_logic((uint32_t)(rAL) & (uint32_t)(0xfb), 1, 0x0); rAL = (uint8_t)(r); }
	IC(3);
	port_out(rDX, rAL, 1);
	IC(1);
	rAL = (uint8_t)port_in(rDX, 1);
	rBL = (uint8_t)(rAL);
	rAL = (uint8_t)(rAH);
	{ uint32_t r = alu_logic((uint32_t)(rAL) | (uint32_t)(0x4), 1, 0x0); rAL = (uint8_t)(r); }
	IC(4);
	port_out(rDX, rAL, 1);
	IC(1);
	rAL = (uint8_t)port_in(rDX, 1);
	rBH = (uint8_t)(rAL);
	rAL = (uint8_t)(rAH);
	IC(3);
	port_out(rDX, rAL, 1);
	{ (void)alu_logic((uint32_t)(rBL) & (uint32_t)(0x4), 1, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_045d;
	{ (void)alu_logic((uint32_t)(rBH) & (uint32_t)(0x4), 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_045d;
	IC(1);
	goto L_047d;
L_0454:;
	rSI = 0xbde1;
	rBP = 0xc;
	IC(3);
	goto L_0464;
L_045d:;
	rSI = 0xbde7;
	rBP = 0xd;
	IC(2);
L_0464:;
	IC(1);
	CALL_NEAR(0x0b07, 0x0467);
	SET_DGW(0x99f8, rAX);
	rAX = 0x0871;
	rBX = 0x0f12;
	rCX = rBX;
	rDX = rBX;
	rDI = 0x1352;
	IC(7);
	goto L_06bf;
L_047d:;
	IC(1);
	CALL_NEAR(0x0b07, 0x0480);
	SET_DGW(0x99f8, rAX);
	rSI = 0xbded;
	rAX = 0x088d;
	rBX = 0x0f2f;
	rCX = 0x0f4e;
	rDX = 0x0f67;
	rDI = 0x1352;
	wr8(DSA(0x9ff2), (uint8_t)(0xc));
	rBP = 0xe;
	IC(10);
	goto L_06bf;
L_04a6:;
	rDX = 0x3c4;
	rAX = 0x1206;
	IC(2);
	port_out(rDX, rAX, 2);
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	IC(2);
	rAL = (uint8_t)port_in(rDX, 1);
	{ (void)alu_sub(rAL, 0x12, 0, 1, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_04d7;
	rDL = (uint8_t)(0xce);
	rAL = (uint8_t)(0xa);
	IC(2);
	port_out(rDX, rAL, 1);
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	IC(2);
	rAL = (uint8_t)port_in(rDX, 1);
	rAH = (uint8_t)(rAL);
	rAL = (uint8_t)(0xec);
	IC(3);
	port_out(rDX, rAL, 1);
	IC(1);
	rAL = (uint8_t)port_in(rDX, 1);
	{ uint32_t t = rAH; rAH = (uint8_t)(rAL); rAL = (uint8_t)t; }
	{ (void)alu_logic((uint32_t)(rAH) & (uint32_t)(0x1), 1, 0x8); }
	IC(4);
	if (cond(4))
		goto L_04d4;
	rAH = (uint8_t)(rAL);
	rAL = (uint8_t)(0xce);
	IC(2);
	port_out(rDX, rAL, 1);
	IC(1);
	rAL = (uint8_t)port_in(rDX, 1);
	{ uint32_t t = rAH; rAH = (uint8_t)(rAL); rAL = (uint8_t)t; }
	{ (void)alu_logic((uint32_t)(rAH) & (uint32_t)(0x1), 1, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_04fc;
L_04d4:;
	port_out(rDX, rAL, 1);
	IC(2);
	goto L_0521;
L_04d7:;
	IC(1);
	CALL_NEAR(0x0a6e, 0x04da);
	SET_DGW(0x99f8, rAX);
	rSI = 0xbdb7;
	rAX = 0x07fe;
	rBX = 0x0d89;
	rCX = rBX;
	rDX = rBX;
	rDI = 0x122f;
	wr8(DSA(0x9fed), (uint8_t)(0x3));
	rBP = 0x14;
	IC(10);
	goto L_06bf;
L_04fc:;
	IC(1);
	CALL_NEAR(0x0a9b, 0x04ff);
	SET_DGW(0x99f8, rAX);
	rSI = 0xbdbd;
	rAX = 0x0810;
	rBX = 0x0da9;
	rCX = rBX;
	rDX = rBX;
	rDI = 0x125d;
	wr8(DSA(0x9fed), (uint8_t)(0x3));
	rBP = 0x1a;
	IC(10);
	goto L_06bf;
L_0521:;
	rDX = 0x3de;
	{ uint32_t r = alu_logic((uint32_t)(rAL) ^ (uint32_t)(rAL), 1, 0x0); rAL = (uint8_t)(r); }
	IC(2);
L_0526:;
	rAH = (uint8_t)(rAL);
	IC(1);
	port_out(rDX, rAL, 1);
	IC(1);
	rAL = (uint8_t)port_in(rDX, 1);
	{ uint32_t r = alu_logic((uint32_t)(rAL) & (uint32_t)(0x1f), 1, 0x0); rAL = (uint8_t)(r); }
	{ (void)alu_sub(rAL, rAH, 0, 1, 0x8); }
	IC(4);
	if (cond(5))
		goto L_055e;
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	{ (void)alu_sub(rAL, 0x20, 0, 1, 0x1); }
	IC(3);
	if (cond(2)) {
		LOOP(0x0526);
		goto L_0526;
	}
	rAL = (uint8_t)(0x1a);
	IC(1);
	port_out(rDX, rAL, 1);
	IC(1);
	rAL = (uint8_t)port_in(rDX, 1);
	{ (void)alu_sub(rAL, 0x5a, 0, 1, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_0560;
	{ (void)alu_sub(rAL, 0x7a, 0, 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_0560;
	rAL = (uint8_t)(0x24);
	IC(1);
	port_out(rDX, rAL, 1);
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	IC(2);
	rAL = (uint8_t)port_in(rDX, 1);
	rAH = (uint8_t)(rAL);
	rAL = (uint8_t)(0xa);
	IC(3);
	port_out(rDX, rAL, 1);
	rDX = (uint16_t)alu_dec(rDX, 2, 0x0);
	rAL = (uint8_t)(0x25);
	IC(3);
	port_out(rDX, rAL, 1);
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	IC(2);
	rAL = (uint8_t)port_in(rDX, 1);
	rBL = (uint8_t)(rAL);
	rDX = (uint16_t)alu_dec(rDX, 2, 0x0);
	rAL = (uint8_t)(0x24);
	IC(4);
	port_out(rDX, rAX, 2);
	{ (void)alu_sub(rBL, 0xa, 0, 1, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_05b2;
	IC(1);
	goto L_0589;
L_055e:;
	IC(1);
	goto L_05db;
L_0560:;
	IC(1);
	CALL_NEAR(0x0ace, 0x0563);
	SET_DGW(0x99f8, rAX);
	rSI = 0xbdcf;
	rAX = 0x0859;
	rBX = 0x0e8a;
	rCX = 0x0ea8;
	rDX = 0x0ebf;
	rDI = 0x12bf;
	wr8(DSA(0x9ff2), (uint8_t)(0xc));
	rBP = 0xb;
	IC(10);
	goto L_06bf;
L_0589:;
	IC(1);
	CALL_NEAR(0x0adf, 0x058c);
	SET_DGW(0x99f8, rAX);
	rSI = 0xbdd5;
	rAX = 0x0859;
	rBX = 0x0e8a;
	rCX = 0x0ea8;
	rDX = 0x0ebf;
	rDI = 0x12eb;
	wr8(DSA(0x9ff2), (uint8_t)(0xc));
	rBP = 0x17;
	IC(10);
	goto L_06bf;
L_05b2:;
	IC(1);
	CALL_NEAR(0x0af3, 0x05b5);
	SET_DGW(0x99f8, rAX);
	rSI = 0xbddb;
	rAX = 0x0704;
	rBX = 0x0edb;
	rCX = 0x0ef5;
	rDX = 0x0f05;
	rDI = 0x132c;
	wr8(DSA(0x9ff2), (uint8_t)(0xc));
	rBP = 0x18;
	IC(10);
	goto L_06bf;
L_05db:;
	rDX = 0x3d4;
	rAL = (uint8_t)(0x1a);
	IC(2);
	port_out(rDX, rAL, 1);
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	IC(2);
	rAL = (uint8_t)port_in(rDX, 1);
	rAH = (uint8_t)(rAL);
	{ uint32_t r = alu_logic((uint32_t)(rAL) | (uint32_t)(0x10), 1, 0x0); rAL = (uint8_t)(r); }
	IC(3);
	port_out(rDX, rAL, 1);
	rDX = (uint16_t)alu_dec(rDX, 2, 0x0);
	rAL = (uint8_t)(0x19);
	IC(3);
	port_out(rDX, rAL, 1);
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	IC(2);
	rAL = (uint8_t)port_in(rDX, 1);
	rBL = (uint8_t)(rAL);
	rAL = (uint8_t)(0xff);
	IC(3);
	port_out(rDX, rAL, 1);
	IC(1);
	rAL = (uint8_t)port_in(rDX, 1);
	{ uint32_t t = rBL; rBL = (uint8_t)(rAL); rAL = (uint8_t)t; }
	IC(2);
	port_out(rDX, rAL, 1);
	{ (void)alu_sub(rBL, 0xcf, 0, 1, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_0602;
	rDX = (uint16_t)alu_dec(rDX, 2, 0x0);
	rAL = (uint8_t)(0x1a);
	IC(2);
	port_out(rDX, rAX, 2);
	IC(2);
	goto L_062b;
L_0602:;
	IC(1);
	CALL_NEAR(0x0a2a, 0x0605);
	SET_DGW(0x99f8, rAX);
	rSI = 0xbd9f;
	rAX = 0x078c;
	rBX = 0x0d3a;
	rCX = 0x0d20;
	rDX = 0x0d2d;
	rDI = 0x11d2;
	wr8(DSA(0x9ff2), (uint8_t)(0xc));
	rBP = 0x1b;
	IC(10);
	goto L_06bf;
L_062b:;
	rDX = 0x3c4;
	rAL = (uint8_t)(0x5);
	IC(2);
	port_out(rDX, rAL, 1);
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	IC(2);
	rAL = (uint8_t)port_in(rDX, 1);
	{ uint32_t r = alu_logic((uint32_t)(rAL) | (uint32_t)(0x1), 1, 0x0); rAL = (uint8_t)(r); }
	IC(2);
	port_out(rDX, rAL, 1);
	rDX = (uint16_t)alu_dec(rDX, 2, 0x0);
	rAL = (uint8_t)(0x8);
	IC(3);
	port_out(rDX, rAL, 1);
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	IC(2);
	rAL = (uint8_t)port_in(rDX, 1);
	rAH = (uint8_t)(rAL);
	rAL = (uint8_t)(0xff);
	IC(3);
	port_out(rDX, rAL, 1);
	IC(1);
	rAL = (uint8_t)port_in(rDX, 1);
	{ (void)alu_sub(rAL, rAH, 0, 1, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_064e;
	{ uint32_t r = alu_logic((uint32_t)(rAL) ^ (uint32_t)(rAL), 1, 0x0); rAL = (uint8_t)(r); }
	IC(1);
	port_out(rDX, rAL, 1);
	IC(1);
	rAL = (uint8_t)port_in(rDX, 1);
	{ (void)alu_sub(rAL, rAH, 0, 1, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_0653;
L_064e:;
	rAL = (uint8_t)(rAH);
	IC(1);
	port_out(rDX, rAL, 1);
	IC(2);
	goto L_0685;
L_0653:;
	IC(1);
	CALL_NEAR(0x0aca, 0x0656);
	SET_DGW(0x99f8, rAX);
	rSI = 0xbdc9;
	rAX = 0x0842;
	rBX = 0x0e26;
	rCX = 0x0e4c;
	rDX = 0x0e6b;
	rDI = 0x129a;
	wr8(DSA(0x9ff2), (uint8_t)(0xc));
	wr8(DSA(0x9fed), (uint8_t)(0x3));
	wr8(DSA(0x9fee), (uint8_t)(0x1));
	rBP = 0x16;
	IC(12);
	goto L_06bf;
L_0685:;
	rAX = 0x4f03;
	IC(2);
	compiled_int(0x10, 0x068a);
	{ uint32_t r = alu_logic((uint32_t)(rAH) | (uint32_t)(rAH), 1, 0x3f); rAH = (uint8_t)(r); }
	IC(2);
	if (cond(4))
		goto L_0697;
	(void)alu_sub(BPW(0x6), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_06bb;
	IC(1);
	LOOP(0x0043);
	goto L_0043;
L_0697:;
	IC(1);
	CALL_NEAR(0x0b84, 0x069a);
	SET_DGW(0x99f8, rAX);
	rSI = 0xbe17;
	rAX = 0x0940;
	rBX = 0x10be;
	rCX = rBX;
	rDX = rBX;
	rDI = 0x14a1;
	wr8(DSA(0x9ff2), (uint8_t)(0x2));
	rBP = 0x1;
	IC(10);
	goto L_06bf;
L_06bb:;
	rBP = (uint16_t)alu_logic((uint32_t)(rBP) ^ (uint32_t)(rBP), 2, 0x3f);
	IC(2);
	goto L_06fe;
L_06bf:;
	push16(rDI);
	rDI = 0x9fe0;
	wr16(LIN(sDS, rDI), rAX);
	wr16(LIN(sDS, (uint16_t)(rDI + 0x0002)), sCS);
	rDI = 0x9fd8;
	wr16(LIN(sDS, rDI), rBX);
	wr16(LIN(sDS, (uint16_t)(rDI + 0x0002)), sCS);
	rDI = 0x9fd4;
	wr16(LIN(sDS, rDI), rCX);
	wr16(LIN(sDS, (uint16_t)(rDI + 0x0002)), sCS);
	rDI = 0x9fdc;
	wr16(LIN(sDS, rDI), rDX);
	wr16(LIN(sDS, (uint16_t)(rDI + 0x0002)), sCS);
	rDI = 0x9fd0;
	rAX = pop16();
	wr16(LIN(sDS, rDI), rAX);
	wr16(LIN(sDS, (uint16_t)(rDI + 0x0002)), sCS);
	push16(sDS);
	sES = pop16();
	rDI = 0x9fe4;
	rCX = 0x6;
	str_movs(1, 3, 0xf3);
	{ uint32_t A = DSA(0x9ff2); uint32_t r = alu_logic((uint32_t)(rd8(A)) | (uint32_t)(0x1), 1, 0x3f); wr8(A, (uint8_t)(r)); }
	IC(23);
L_06fe:;
	rAX = rBP;
	rSI = pop16();
	rDI = pop16();
	rBP = pop16();
	IC(5);
	return retf();
}

/* 4b31:0940: a fg_svga routine (int 10h) */
int rw_fg_svga_0940(void)
{
	rAX = 0x4f03;
	IC(2);
	compiled_int(0x10, 0x0945);
	rAX = 0x4f01;
	rCX = rBX;
	push16(sDS);
	sES = pop16();
	rDI = 0xbc70;
	IC(6);
	compiled_int(0x10, 0x0952);
	rBX = 0xbc68;
	rAX = (uint16_t)(rd16(LIN(sES, (uint16_t)(rDI + 0x000e))));
	rDX = (uint16_t)(rd16(LIN(sES, (uint16_t)(rDI + 0x000c))));
	wr16(LIN(sDS, (uint16_t)(rBX + 0x0002)), rAX);
	wr16(LIN(sDS, rBX), rDX);
	rCX = (uint16_t)(rd16(LIN(sES, (uint16_t)(rDI + 0x0004))));
	rAX = 0x40;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(0, rCX, 2))) { IC(8); BAIL_RW(0x096b); }
	SET_DGW(0xbc6c, rAX);
	rAH = (uint8_t)(rd8(LIN(sES, (uint16_t)(rDI + 0x0002))));
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rDI + 0x0003))));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) & (uint32_t)(0x707), 2, 0x0);
	rDX = 0x1;
	{ (void)alu_sub(rAX, 0x305, 0, 2, 0x8); }
	IC(16);
	if (cond(4))
		goto L_098c;
	rDX = 0x100;
	{ (void)alu_sub(rAX, 0x503, 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_098c;
	IC(1);
	return retf();
L_098c:;
	{ uint32_t A = DSA(0x9ff2); uint32_t r = alu_logic((uint32_t)(rd8(A)) | (uint32_t)(0x8), 1, 0x3f); wr8(A, (uint8_t)(r)); }
	wr8(DSA(0xbc6e), (uint8_t)(rDH));
	wr8(DSA(0xbc6f), (uint8_t)(rDL));
	rBX = 0x9fd4;
	rAX = 0x10df;
	wr16(LIN(sDS, rBX), rAX);
	rBX = 0x9fdc;
	rAX = 0x10f7;
	wr16(LIN(sDS, rBX), rAX);
	IC(10);
	return retf();
}

/* 4b31:0b84: a fg_svga routine (int 10h) */
int rw_fg_svga_0b84(void)
{
	rAX = 0x4f01;
	rCX = 0x105;
	push16(sDS);
	sES = pop16();
	rDI = 0xbc70;
	IC(6);
	compiled_int(0x10, 0x0b92);
	{ uint32_t r = alu_logic((uint32_t)(rAH) | (uint32_t)(rAH), 1, 0x3f); rAH = (uint8_t)(r); }
	IC(2);
	if (cond(5))
		goto L_0ba1;
	rAX = 0x400;
	rDX = (uint16_t)(rd16(LIN(sES, rDI)));
	{ (void)alu_logic((uint32_t)(rDL) & (uint32_t)(0x1), 1, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_0bc1;
L_0ba1:;
	rAX = 0x4f01;
	rCX = 0x101;
	push16(sDS);
	sES = pop16();
	rDI = 0xbc70;
	IC(6);
	compiled_int(0x10, 0x0baf);
	{ uint32_t r = alu_logic((uint32_t)(rAH) | (uint32_t)(rAH), 1, 0x3f); rAH = (uint8_t)(r); }
	IC(2);
	if (cond(5))
		goto L_0bbe;
	rAX = 0x200;
	rDX = (uint16_t)(rd16(LIN(sES, rDI)));
	{ (void)alu_logic((uint32_t)(rDL) & (uint32_t)(0x1), 1, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_0bc1;
L_0bbe:;
	rAX = 0x100;
	IC(1);
L_0bc1:;
	IC(1);
	cpu.ip = pop16(); return 1;
}

/* 4b31:10be: a fg_svga routine (calls through a pointer) */
int rw_fg_svga_10be(void)
{
	push16(rBX);
	wr8(DSA(0x9ff3), (uint8_t)(rDL));
	wr8(DSA(0x9ff4), (uint8_t)(rDL));
	rAX = DGW(0xbc6c);
	alu_mul1(0, rDL, 1, 0x0);
	push16(rAX);
	rBX = (uint16_t)alu_logic((uint32_t)(rBX) ^ (uint32_t)(rBX), 2, 0x3f);
	rDX = rAX;
	IC(9);
	CALLF_PTR(0xbc68, 0x10d5);
	rBX = 0x1;
	rDX = pop16();
	IC(3);
	CALLF_PTR(0xbc68, 0x10dd);
	rBX = pop16();
	IC(2);
	return retf();
}
