/*
 * Rewritten functions that the session added in stage 22 reaches (tests/arsenal.txt:
 * two people firing nearly every weapon: weapon effects and the shot
 * flight effects, with some smaller pieces).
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

/* ---- 0ecc (lists): lists for the shop and inventory screens ("$%ld/%d", "%s:") ---- */

/* 0ecc:132c: a lists routine (calls crt_2d25, bigint_01bc, listh_0038, bigint_25c9, bigint_00e3, speaker_0007 and more; calls through a pointer) */
int rw_list_132c(void)
{
	enter(0x28);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x133d);
	rAX = 0xecc;
	rBX = 0x131e;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x1348);
	SET_BPW(-0x28, 0xffff);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(3);
	goto L_1393;
L_1351:;
	rBX = rDI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac6))));
	{ (void)alu_sub(rAX, BPW(0xa), 0, 2, 0x38); }
	IC(5);
	if (cond(15))
		goto L_1392;
	rBX = rDI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac6))));
	rAX = (uint16_t)alu_add(rAX, 0xa6, 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(0xa), 0, 2, 0x30); }
	IC(6);
	if (cond(12))
		goto L_1392;
	rBX = rDI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac8))));
	{ (void)alu_sub(rAX, BPW(0xc), 0, 2, 0x38); }
	IC(5);
	if (cond(15))
		goto L_1392;
	rBX = rDI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcac8))));
	rAX = (uint16_t)alu_add(rAX, 0xb, 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(0xc), 0, 2, 0x30); }
	IC(6);
	if (cond(12))
		goto L_1392;
	SET_BPW(-0x28, rDI);
	IC(1);
L_1392:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(1);
L_1393:;
	(void)alu_sub(BPW(-0x28), 0xffff, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_139f;
	{ (void)alu_sub(rDI, DGW(0xcac0), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x1351);
		goto L_1351;
	}
L_139f:;
	(void)alu_sub(BPW(-0x28), 0xffff, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_13a8;
	IC(1);
	goto L_1511;
L_13a8:;
	push16(BPW(-0x28));
	push16(DGW(0xcab6));
	IC(4);
	CALL_OWN(0x069c, 0x13b3);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = BPW(-0x28);
	SET_DGW(0xcab6, rAX);
	SET_BPW(-0x1a, 0x6);
	rBX = DGW(0xcab6);
	rBX = (uint16_t)alu_add(rBX, DGW(0xcac2), 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x1e);
	rBX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcbae))));
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x21);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1212)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1210)))));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(15);
	CALLF(0x0c07, 0x01bc, 0x13e4);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBX = rAX;
	sES = rDX;
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(sSS);
	push16(rAX);
	push16(sSS);
	push16(DGW(0xcaba));
	push16(DGW(0xcab8));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(13);
	CALLF(0x1199, 0x0038, 0x1403);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(4);
	CALLF(0x0c07, 0x25c9, 0x140f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x00e3, 0x141f);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x142e);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rAX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_1443;
	push16(0x28);
	push16(0xc8);
	IC(3);
	CALLF(0x4681, 0x0007, 0x1440);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_1443:;
	rBX = DGW(0xcab6);
	rBX = (uint16_t)alu_add(rBX, DGW(0xcac2), 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcbae)))));
	push16(DGW(0xcaba));
	push16(DGW(0xcab8));
	IC(8);
	CALL_OWN(0x0364, 0x145d);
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
	CALLF_PTR(0xef14, 0x149c);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	les_bx_ds(0xcab8);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rSI = DGW(0xcab6);
	rSI = (uint16_t)alu_add(rSI, DGW(0xcac2), 0, 2, 0x0);
	rSI = (uint16_t)alu_add(rSI, rSI, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rSI + 0xcbae))));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	push16(sDS);
	push16(0xfd);
	push16(sDS);
	push16(0xe05e);
	IC(15);
	CALLF(0x0110, 0x5754, 0x14ca);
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
	CALLF(0x4699, 0x0684, 0x14ec);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xcab6));
	IC(5);
	CALL_OWN(0x20d0, 0x14f8);
	rCX = pop16();
	rDI = rAX;
	{ (void)alu_sub(rDI, DGW(0xcab6), 0, 2, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_1511;
	push16(rDI);
	push16(DGW(0xcab6));
	IC(4);
	CALL_OWN(0x069c, 0x150a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_DGW(0xcab6, rDI);
	IC(2);
L_1511:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rDX = BPW(-0x26);
	wrs16(LIN(sSS, 0x0014), rDX);
	IC(4);
	goto L_151d;
L_151d:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* ---- 162b (fx_flight): shot flight effects (sound, delay, drawing) ---- */

/* 162b:000a: a fx_flight routine (calls speaker_0007, tank_04b2, crt_a281, crt_9af6, speaker_0168, sfx_0104 and more; calls through a pointer) */
int rw_fx_flight_000a(void)
{
	enter(0x6);
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	STACK_CHECK(6, 0x001e);
	rAX = DGW(0xe1e4);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0xe1e6)), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_006b;
	push16(0x28);
	push16(0xc8);
	IC(3);
	CALLF(0x4681, 0x0007, 0x0031);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	(void)alu_sub(DGW(0xe1e8), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0054;
	rDX = DGW(0xe1e6);
	rAX = DGW(0xe1e4);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	push16(0);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(9);
	goto L_0060;
L_0054:;
	push16(0x1);
	push16(0xa);
	push16(DGW(0xe1e6));
	push16(DGW(0xe1e4));
	IC(4);
L_0060:;
	IC(1);
	CALLF(0x3a22, 0x04b2, 0x0065);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_011c;
L_006b:;
	push16(BPW(0x8));
	push16(rSI);
	IC(3);
	CALLF_PTR(0xeef8, 0x0073);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x6, rAX);
	(void)alu_sub(BPW(-0x6), 0x50, 0, 2, 0x30);
	IC(4);
	if (cond(12))
		goto L_008a;
	(void)alu_sub(BPW(-0x6), 0x68, 0, 2, 0x38);
	IC(2);
	if (cond(15))
		goto L_008a;
	rAX = 0x1;
	IC(2);
	goto L_008c;
L_008a:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_008c:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_009f;
	push16(0x28);
	push16(0xc8);
	IC(3);
	CALLF(0x4681, 0x0007, 0x009a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_011c;
L_009f:;
	{ (void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x3f); }
	IC(2);
	if (cond(12))
		goto L_00ab;
	{ (void)alu_sub(rSI, DGW(0xef3c), 0, 2, 0x3f); }
	IC(2);
	if (cond(14))
		goto L_00ad;
L_00ab:;
	IC(1);
	goto L_011c;
L_00ad:;
	rBX = DGW(0xe344);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	rDI = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x120e))));
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x30);
	IC(5);
	if (cond(13))
		goto L_00cc;
	SET_DGW(0xcdee, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0xfffe, 2, 0x0);
	SET_DGW(0xcde8, rAX);
	IC(5);
	goto L_00d6;
L_00cc:;
	SET_DGW(0xcdee, 0x1);
	SET_DGW(0xcde8, rDI);
	IC(2);
L_00d6:;
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_00f2;
	push16(0x64);
	IC(2);
	CALLF(0x0110, 0xa281, 0x00e4);
	rCX = pop16();
	push16(0xa);
	IC(3);
	CALLF(0x0110, 0x9af6, 0x00ec);
	rCX = pop16();
	IC(2);
	CALLF(0x4681, 0x0168, 0x00f2);
L_00f2:;
	SET_DGW(0x514c, 0x1);
	push16(BPW(0x8));
	push16(rSI);
	IC(6);
	CALL_OWN(0x05f8, 0x0101);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(DGW(0xcdec));
	push16(DGW(0xcdea));
	IC(4);
	CALLF(0x173c, 0x0104, 0x0111);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_DGW(0x514c, 0x0);
	IC(3);
	goto L_011c;
L_011c:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 162b:0120: a fx_flight routine (calls random; calls through a pointer) */
int rw_fx_flight_0120(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x012e);
	a_[0] = 0x2;
	IC(2);
	GAME_STACK(1, 0x0135); rAX = game_random(a_[0]);
	rCX = a_[0];
	{ (void)alu_sub(rAX, 0x1, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_014b;
	push16(0xc8);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALLF_PTR(0xeef4, 0x0148);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(1);
L_014b:;
	rBP = pop16();
	IC(2);
	return retf();
}

/* 162b:014d: a fx_flight routine (calls sky_point; calls through a pointer) */
int rw_fx_flight_014d(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(8, 0x0163);
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF_PTR(0xeef8, 0x0169);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0xc8, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_017b;
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF(0x33d2, 0x1519, 0x0178);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_017b:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 162b:017f: a fx_flight routine (calls crt_a281, gfx_467b_0005, fx_09ca, sfx_0078, fx_002b, crt_0fc8 and more; floating point) */
int rw_fx_flight_017f(void)
{
	enter(0xc);
	push16(rSI);
	push16(rDI);
	rDI = BPW(0xa);
	STACK_CHECK(6, 0x0193);
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_01a2;
	push16(0x64);
	IC(2);
	CALLF(0x0110, 0xa281, 0x01a1);
	rCX = pop16();
	IC(1);
L_01a2:;
	push16(0xa);
	push16(0xa);
	push16(0x3c);
	push16(0xc8);
	IC(5);
	CALLF(0x467b, 0x0005, 0x01b0);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x162b);
	push16(0x120);
	push16(rDI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(7);
	CALLF(0x3d80, 0x09ca, 0x01c5);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(rDI);
	push16(BPW(0x6));
	IC(4);
	CALLF(0x173c, 0x0078, 0x01d1);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(3);
	goto L_027e;
L_01d9:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xd580)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x1e); }
	IC(4);
	if (cond(5))
		goto L_01e9;
	IC(1);
	goto L_027d;
L_01e9:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd578)))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x21);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd576)))));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(9);
	CALLF(0x3d80, 0x002b, 0x0208);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x18), 1);
	IC(5);
	CALLF(0x0110, 0x0fc8, 0x0219);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x20);
	x87_fst_m64(SSA(rBP - 0xa), 1);
	SET_BPW(-0x2, rDI);
	x87_fild_m16(SSA(rBP - 0x2));
	x87_op_m64(X87_COMP, SSA(rBP - 0xa));
	x87_fstsw_m(SSA(rBP - 0x2));
	rAX = BPW(-0x2);
	exec_sahf();
	IC(11);
	if (cond(6))
		goto L_027d;
	SET_BPW(-0x2, rDI);
	x87_fild_m16(SSA(rBP - 0x2));
	x87_op_m64(X87_SUB, SSA(rBP - 0xa));
	x87_op_m32(X87_MUL, DSA(0x0b18));
	SET_BPW(-0x2, rDI);
	x87_fild_m16(SSA(rBP - 0x2));
	x87_reg(6, 0xf9);
	IC(8);
	GAME_STACK_PUSHED(0x0258); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	SET_BPW(-0xc, rAX);
	rAX = DGW(0xe344);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	alu_mul1(1, BPW(-0xc), 2, 0x0);
	SET_BPW(-0xc, rAX);
	push16(0x1);
	push16(BPW(-0xc));
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x3f);
	push16(sDS);
	push16(rAX);
	IC(13);
	CALLF(0x3a22, 0x04b2, 0x027a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_027d:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_027e:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_0287;
	IC(1);
	LOOP(0x01d9);
	goto L_01d9;
L_0287:;
	push16(0x162b);
	push16(0x14d);
	push16(rDI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(6);
	CALLF(0x3d80, 0x09ca, 0x0299);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	IC(2);
	CALLF(0x4681, 0x0168, 0x02a1);
	IC(1);
	goto L_02a3;
L_02a3:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 162b:02a7: a fx_flight routine (calls crt_a281, fx_09ca, sfx_0078, speaker_0168) */
int rw_fx_flight_02a7(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0xa);
	STACK_CHECK(8, 0x02bd);
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_02cc;
	push16(0x64);
	IC(2);
	CALLF(0x0110, 0xa281, 0x02cb);
	rCX = pop16();
	IC(1);
L_02cc:;
	push16(0x162b);
	push16(0x120);
	push16(rDI);
	push16(BPW(0x8));
	push16(rSI);
	IC(6);
	CALLF(0x3d80, 0x09ca, 0x02dc);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(rDI);
	push16(rSI);
	IC(4);
	CALLF(0x173c, 0x0078, 0x02e6);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(0x162b);
	push16(0x14d);
	push16(rDI);
	push16(BPW(0x8));
	push16(rSI);
	IC(7);
	CALLF(0x3d80, 0x09ca, 0x02f9);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	IC(2);
	CALLF(0x4681, 0x0168, 0x0301);
	IC(1);
	goto L_0303;
L_0303:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 162b:0307: a fx_flight routine (calls sky_point; calls through a pointer) */
int rw_fx_flight_0307(void)
{
	enter(0x6);
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	STACK_CHECK(6, 0x031b);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcd1e))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	rBX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcd26))));
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, rd16(LIN(sDS, (uint16_t)(rBX + 0x0af6))), 0, 2, 0x0);
	rDI = rAX;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcd20))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	rBX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcd26))));
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, rd16(LIN(sDS, (uint16_t)(rBX + 0x0af8))), 0, 2, 0x3f);
	SET_BPW(-0x2, rAX);
	push16(BPW(-0x2));
	push16(rDI);
	IC(21);
	CALLF_PTR(0xeef8, 0x035a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x4, rAX);
	(void)alu_sub(BPW(-0x4), 0x50, 0, 2, 0x30);
	IC(4);
	if (cond(12))
		goto L_0371;
	(void)alu_sub(BPW(-0x4), 0x68, 0, 2, 0x38);
	IC(2);
	if (cond(15))
		goto L_0371;
	rAX = 0x1;
	IC(2);
	goto L_0373;
L_0371:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_0373:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0383;
	push16(BPW(-0x2));
	push16(rDI);
	IC(3);
	CALLF(0x33d2, 0x1519, 0x0380);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_0383:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcd1e))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	rBX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcd26))));
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sDS, (uint16_t)(rBX + 0x0af6))), 0, 2, 0x0);
	rDI = rAX;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcd20))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	rBX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcd26))));
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sDS, (uint16_t)(rBX + 0x0af8))), 0, 2, 0x3f);
	SET_BPW(-0x2, rAX);
	push16(BPW(-0x2));
	push16(rDI);
	IC(21);
	CALLF_PTR(0xeef8, 0x03c2);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x6, rAX);
	(void)alu_sub(BPW(-0x6), 0x50, 0, 2, 0x30);
	IC(4);
	if (cond(12))
		goto L_03d9;
	(void)alu_sub(BPW(-0x6), 0x68, 0, 2, 0x38);
	IC(2);
	if (cond(15))
		goto L_03d9;
	rAX = 0x1;
	IC(2);
	goto L_03db;
L_03d9:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_03db:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_03eb;
	push16(BPW(-0x2));
	push16(rDI);
	IC(3);
	CALLF(0x33d2, 0x1519, 0x03e8);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_03eb:;
	IC(1);
	goto L_03ed;
L_03ed:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 162b:03f1: a fx_flight routine (calls random; calls through a pointer) */
int rw_fx_flight_03f1(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x18);
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	STACK_CHECK(6, 0x0405);
	SET_BPW(-0x8, 0x0);
	SET_BPW(-0x2, 0x0);
	IC(3);
	goto L_04af;
L_0412:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcd1e))));
	rBX = BPW(-0x2);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sDS, (uint16_t)(rBX + 0x0ad6))), 0, 2, 0x0);
	SET_BPW(-0x4, rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcd20))));
	rBX = BPW(-0x2);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sDS, (uint16_t)(rBX + 0x0ad8))), 0, 2, 0x0);
	SET_BPW(-0x6, rAX);
	(void)alu_sub(DGW(0x510e), 0x0, 0, 2, 0x3f);
	IC(16);
	if (cond(4))
		goto L_0465;
	rAX = BPW(-0x4);
	{ (void)alu_sub(rAX, DGW(0xef42), 0, 2, 0x3f); }
	IC(3);
	if (cond(13))
		goto L_0456;
	rAX = DGW(0xef3c);
	SET_BPW(-0x4, rAX);
	IC(3);
	goto L_0465;
L_0456:;
	rAX = BPW(-0x4);
	{ (void)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_0465;
	rAX = DGW(0xef42);
	SET_BPW(-0x4, rAX);
	IC(2);
L_0465:;
	push16(BPW(-0x6));
	push16(BPW(-0x4));
	IC(3);
	CALLF_PTR(0xeef8, 0x046f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDI = rAX;
	{ (void)alu_sub(rDI, 0x50, 0, 2, 0x30); }
	IC(4);
	if (cond(12))
		goto L_0483;
	{ (void)alu_sub(rDI, 0x68, 0, 2, 0x38); }
	IC(2);
	if (cond(15))
		goto L_0483;
	rAX = 0x1;
	IC(2);
	goto L_0485;
L_0483:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_0485:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_049d;
	{ uint32_t A = SSA(rBP - 0x8); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rBX = BPW(-0x2);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe8));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	wrs16(LIN(sSS, rBX), 0x1);
	IC(7);
	goto L_04ac;
L_049d:;
	rBX = BPW(-0x2);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe8));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	wrs16(LIN(sSS, rBX), 0x0);
	IC(5);
L_04ac:;
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(1);
L_04af:;
	(void)alu_sub(BPW(-0x2), 0x8, 0, 2, 0x30);
	IC(2);
	if (cond(13))
		goto L_04b8;
	IC(1);
	LOOP(0x0412);
	goto L_0412;
L_04b8:;
	(void)alu_sub(BPW(-0x8), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_04d5;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x1e);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xcd24)), rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x21);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xcd22)), rAX);
	IC(8);
	goto L_05f4;
L_04d5:;
	a_[0] = BPW(-0x8);
	IC(2);
	GAME_STACK(1, 0x04dd); rAX = game_random(a_[0]);
	rCX = a_[0];
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	SET_BPW(-0x8, rAX);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(4);
L_04e4:;
	rBX = rDI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe8));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sSS, rBX); (void)alu_sub(rds16(A), 0x0, 0, 2, 0x8); }
	IC(6);
	if (cond(4))
		goto L_04f6;
	{ uint32_t A = SSA(rBP - 0x8); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(1);
L_04f6:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	(void)alu_sub(BPW(-0x8), 0x0, 0, 2, 0x38);
	IC(3);
	if (cond(15)) {
		LOOP(0x04e4);
		goto L_04e4;
	}
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	(void)alu_sub(DGW(0xcdee), 0x0, 0, 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_0541;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	rBX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcd26))));
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe8));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sSS, rBX); (void)alu_sub(rds16(A), 0x0, 0, 2, 0x8); }
	IC(8);
	if (cond(4))
		goto L_0541;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xcdf0)); uint32_t r = alu_dec(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcdf0))));
	{ (void)alu_sub(rAX, 0x1, 0, 2, 0x30); }
	IC(6);
	if (cond(13))
		goto L_0538;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xcdf0)), 0x14);
	IC(4);
	goto L_0541;
L_0538:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	rDI = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcd26))));
	IC(3);
L_0541:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xcd26)), rDI);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcd1e))));
	rBX = rDI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sDS, (uint16_t)(rBX + 0x0ad6))), 0, 2, 0x0);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xcd22)), rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcd22))));
	{ (void)alu_sub(rAX, DGW(0xef42), 0, 2, 0x30); }
	IC(17);
	if (cond(13))
		goto L_0582;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	rAX = DGW(0xef3c);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xcd22)), rAX);
	IC(5);
	goto L_059d;
L_0582:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcd22))));
	{ (void)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x38); }
	IC(5);
	if (cond(14))
		goto L_059d;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	rAX = DGW(0xef42);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xcd22)), rAX);
	IC(4);
L_059d:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcd20))));
	rBX = rDI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sDS, (uint16_t)(rBX + 0x0ad8))), 0, 2, 0x0);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xcd24)), rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcd22))));
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	{ (void)alu_sub(rAX, DGW(0xcdea), 0, 2, 0x30); }
	IC(15);
	if (cond(13))
		goto L_05d5;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcd22))));
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	SET_DGW(0xcdea, rAX);
	IC(5);
L_05d5:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcd22))));
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	{ (void)alu_sub(rAX, DGW(0xcdec), 0, 2, 0x3f); }
	IC(6);
	if (cond(14))
		goto L_05f2;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x1);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcd22))));
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	SET_DGW(0xcdec, rAX);
	IC(5);
L_05f2:;
	IC(1);
	goto L_05f4;
L_05f4:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 162b:05f8: a fx_flight routine (calls key_check, 03f1, 0665) */
int rw_fx_flight_05f8(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rDI = BPW(0x6);
	STACK_CHECK(7, 0x060b);
	SET_DGW(0xcdea, rDI);
	SET_DGW(0xcdec, rDI);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(4);
	goto L_063d;
L_0617:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xcd1e)), rDI);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	rAX = BPW(0x8);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xcd20)), rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xcdf0)), 0x14);
	push16(rSI);
	IC(13);
	CALL_OWN(0x03f1, 0x063b);
	rCX = pop16();
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_063d:;
	{ (void)alu_sub(rSI, 0x1, 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0617);
		goto L_0617;
	}
	SET_DGW(0xcde6, 0x1);
	{ uint32_t A = DSA(0xcde8); uint32_t r = alu_dec(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(3);
	goto L_0658;
L_064e:;
	IC(3);
	CALL_OWN(0x0665, 0x0653);
	IC(1);
	CALLF(0x22f6, 0x0220, 0x0658);
L_0658:;
	(void)alu_sub(DGW(0xcde6), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(15)) {
		LOOP(0x064e);
		goto L_064e;
	}
	IC(1);
	goto L_0661;
L_0661:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 162b:0665: a fx_flight routine (calls random, sky_point, ftol, 0307, 03f1, 017f; floating point) */
int rw_fx_flight_0665(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	STACK_CHECK(6, 0x0675);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_068d;
L_0679:;
	a_[0] = 0x3;
	IC(2);
	GAME_STACK(1, 0x0680); rAX = game_random(a_[0]);
	rCX = a_[0];
	{ (void)alu_sub(rAX, 0x1, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_068c;
	push16(rSI);
	IC(3);
	CALL_OWN(0x0307, 0x068b);
	rCX = pop16();
	IC(1);
L_068c:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_068d:;
	{ (void)alu_sub(rSI, DGW(0xcde6), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0679);
		goto L_0679;
	}
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0785;
L_0698:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcd22))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xcd1e)), rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcd24))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x21);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xcd20)), rAX);
	push16(rSI);
	IC(15);
	CALL_OWN(0x03f1, 0x06c1);
	rCX = pop16();
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcd20)))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x21);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcd1e)))));
	IC(8);
	CALLF(0x33d2, 0x1519, 0x06d9);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xcd22)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(5);
	if (cond(4))
		goto L_06eb;
	IC(1);
	goto L_0784;
L_06eb:;
	(void)alu_sub(DGW(0xcdee), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_071b;
	x87_fld_m64(DSA(0x50da));
	x87_op_m32(X87_MUL, DSA(0x0b1c));
	IC(3);
	GAME_STACK_PUSHED(0x0701); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcd20)))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x21);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcd1e)))));
	IC(9);
	CALL_OWN(0x017f, 0x0718);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_071b:;
	{ uint32_t A = DSA(0xcde6); uint32_t r = alu_dec(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	rBX = DGW(0xcde6);
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcd1e))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xcd1e)), rAX);
	rBX = DGW(0xcde6);
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcd20))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xcd20)), rAX);
	rBX = DGW(0xcde6);
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcd22))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xcd22)), rAX);
	rBX = DGW(0xcde6);
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcd24))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xcd24)), rAX);
	rBX = DGW(0xcde6);
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcd26))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xcd26)), rAX);
	rSI = (uint16_t)alu_dec(rSI, 2, 0x0);
	IC(32);
L_0784:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0785:;
	{ (void)alu_sub(rSI, DGW(0xcde6), 0, 2, 0x3e); }
	IC(2);
	if (cond(13))
		goto L_078e;
	IC(1);
	LOOP(0x0698);
	goto L_0698;
L_078e:;
	(void)alu_sub(DGW(0xcde8), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(15))
		goto L_0798;
	IC(1);
	goto L_0855;
L_0798:;
	(void)alu_sub(DGW(0xcde6), 0x14, 0, 2, 0x3f);
	IC(2);
	if (cond(12))
		goto L_07a2;
	IC(1);
	goto L_0855;
L_07a2:;
	{ uint32_t A = DSA(0x0b16); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = DGW(0x0b16);
	rBX = 0x8;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(4); BAIL_RW(0x07ad); }
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(rDX), 2, 0x3f);
	IC(7);
	if (cond(4))
		goto L_07b6;
	IC(1);
	goto L_0855;
L_07b6:;
	(void)alu_sub(DGW(0xcde6), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_07c0;
	IC(1);
	goto L_0855;
L_07c0:;
	a_[0] = DGW(0xcde6);
	IC(2);
	GAME_STACK(1, 0x07c9); rAX = game_random(a_[0]);
	rCX = a_[0];
	rDI = rAX;
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcd1e))));
	rBX = DGW(0xcde6);
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xcd1e)), rAX);
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcd20))));
	rBX = DGW(0xcde6);
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xcd20)), rAX);
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xcd26))));
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rBX = DGW(0xcde6);
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xcd26)), rAX);
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xcd26)); (void)alu_sub(rd16(A), 0x7, 0, 2, 0x30); }
	IC(25);
	if (cond(12))
		goto L_0822;
	rBX = DGW(0xcde6);
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xcd26)), 0x0);
	IC(3);
L_0822:;
	rBX = DGW(0xcde6);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xcdf0)), 0x14);
	push16(DGW(0xcde6));
	IC(6);
	CALL_OWN(0x03f1, 0x0836);
	rCX = pop16();
	rBX = DGW(0xcde6);
	rBX = (uint16_t)alu_imul(rBX, 0xa, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xcd22)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(5);
	if (cond(5))
		goto L_0847;
	IC(1);
	goto L_0855;
L_0847:;
	{ uint32_t A = DSA(0xcde6); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	{ uint32_t A = DSA(0xcde8); uint32_t r = alu_dec(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	SET_DGW(0x0b16, 0x0);
	IC(3);
L_0855:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* ---- 16b0 (fx_trail): a shot's path, with floating point (21%) ---- */

/* 16b0:0009: a fx_trail routine (calls speaker_0007, fx_0590, key_check, sfx_0078, tank_0465, sfx_0238) */
int rw_fx_trail_0009(void)
{
	enter(0x2);
	push16(rSI);
	push16(rDI);
	rDI = BPW(0x6);
	STACK_CHECK(6, 0x001d);
	rBX = DGW(0xe344);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x120e))));
	SET_BPW(-0x2, rAX);
	rSI = 0x1;
	IC(6);
	goto L_0060;
L_0030:;
	push16(0xa);
	rAX = rSI;
	rBX = 0x5;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(4); BAIL_RW(0x0038); }
	rDX = (uint16_t)alu_inc(rDX, 2, 0x1e);
	rDX = (uint16_t)alu_imul(rDX, 0x64, 2, 0x21);
	push16(rDX);
	IC(9);
	CALLF(0x4681, 0x0007, 0x0044);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(0x50);
	push16(0x68);
	push16(0x50);
	push16(rSI);
	push16(BPW(0x8));
	push16(rDI);
	IC(8);
	CALLF(0x3d80, 0x0590, 0x0057);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	IC(2);
	CALLF(0x22f6, 0x0220, 0x005f);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0060:;
	{ (void)alu_sub(rSI, BPW(-0x2), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0030);
		goto L_0030;
	}
	push16(BPW(-0x2));
	push16(rDI);
	IC(3);
	CALLF(0x173c, 0x0078, 0x006e);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	CALLF(0x3a22, 0x0465, 0x0076);
	IC(1);
	CALLF(0x173c, 0x0238, 0x007b);
	IC(1);
	goto L_007d;
L_007d:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* ---- 1e5f (fx_misc): effects with delays ---- */

/* 1e5f:014e: a fx_misc routine (calls random, fx_09ca, speaker_0007) */
int rw_fx_misc_014e(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	STACK_CHECK(6, 0x015e);
	a_[0] = 0xa;
	IC(2);
	GAME_STACK(1, 0x0165); rAX = game_random(a_[0]);
	rCX = a_[0];
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x0);
	rDI = rAX;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(5);
	goto L_024b;
L_0170:;
	SET_DGW(0xcf5e, 0xc7);
	push16(0x1e5f);
	push16(0x5);
	rAX = rDI;
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rDX = BPW(0x8);
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x3f);
	push16(rDX);
	push16(BPW(0x6));
	IC(14);
	CALLF(0x3d80, 0x09ca, 0x0195);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(0);
	a_[0] = 0x32;
	IC(4);
	GAME_STACK(1, 0x01a1); rAX = game_random(a_[0]);
	rCX = a_[0];
	push16(rAX);
	IC(3);
	CALLF(0x4681, 0x0007, 0x01a8);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x2, 0, 2, 0x3f); }
	IC(5);
	if (cond(15))
		goto L_01b7;
	IC(1);
	goto L_023c;
L_01b7:;
	SET_DGW(0xcf5e, 0xbd);
	push16(0x1e5f);
	push16(0x5);
	rAX = rDI;
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rDX = BPW(0x8);
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x3f);
	push16(rDX);
	push16(BPW(0x6));
	IC(15);
	CALLF(0x3d80, 0x09ca, 0x01df);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(0);
	a_[0] = 0x32;
	IC(4);
	GAME_STACK(1, 0x01eb); rAX = game_random(a_[0]);
	rCX = a_[0];
	push16(rAX);
	IC(3);
	CALLF(0x4681, 0x0007, 0x01f2);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x4, 0, 2, 0x3f); }
	IC(5);
	if (cond(14))
		goto L_023c;
	SET_DGW(0xcf5e, 0xb3);
	push16(0x1e5f);
	push16(0x5);
	rAX = rDI;
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfffc, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rDX = BPW(0x8);
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x3f);
	push16(rDX);
	push16(BPW(0x6));
	IC(15);
	CALLF(0x3d80, 0x09ca, 0x0226);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(0);
	a_[0] = 0x32;
	IC(4);
	GAME_STACK(1, 0x0232); rAX = game_random(a_[0]);
	rCX = a_[0];
	push16(rAX);
	IC(3);
	CALLF(0x4681, 0x0007, 0x0239);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_023c:;
	a_[0] = 0x5;
	IC(2);
	GAME_STACK(1, 0x0243); rAX = game_random(a_[0]);
	rCX = a_[0];
	rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x0);
	{ uint32_t A = SSA(rBP + 0x6); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(4);
L_024b:;
	{ (void)alu_sub(rSI, rDI, 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_0252;
	IC(1);
	LOOP(0x0170);
	goto L_0170;
L_0252:;
	IC(1);
	goto L_0254;
L_0254:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* ---- 1ede (fx_beam): effects with sound and delays ---- */

/* 1ede:0000: a fx_beam routine (calls speaker_0007, tank_04b2, player_0fe8, fx_beam_01b4) */
int rw_fx_beam_0000(void)
{
	enter(0x6);
	STACK_CHECK(3, 0x000f);
	rBX = DGW(0xe344);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x120e))));
	SET_BPW(-0x2, rAX);
	rAX = DGW(0xe1e4);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0xe1e6)), 2, 0x3f);
	IC(7);
	if (cond(4))
		goto L_0076;
	(void)alu_sub(DGW(0xe1e8), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_005b;
	push16(0xa);
	push16(0x3e8);
	IC(3);
	CALLF(0x4681, 0x0007, 0x0037);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rDX = DGW(0xe1e6);
	rAX = DGW(0xe1e4);
	SET_BPW(-0x4, rDX);
	SET_BPW(-0x6, rAX);
	push16(0);
	push16(0xa);
	push16(BPW(-0x4));
	push16(BPW(-0x6));
	IC(10);
	CALLF(0x3a22, 0x04b2, 0x0056);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	leave();
	IC(3);
	return retf();
L_005b:;
	push16(0x1);
	les_bx_ds(0xe1e4);
	push16(ESW(0xa2));
	push16(DGW(0xe1e6));
	push16(DGW(0xe1e4));
	IC(6);
	CALLF(0x2b26, 0x0fe8, 0x0073);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(1);
L_0076:;
	push16(BPW(-0x2));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(6);
	CALL_OWN(0x01b4, 0x0084);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	leave();
	IC(3);
	return retf();
}

/* ---- 2429 (weapon_fx): weapon effects with delays and floating point ---- */

/* 2429:0016: a weapon_fx routine (calls sin, cos, ftol; floating point) */
int rw_weapon_fx_0016(void)
{
	enter(0x1a);
	push16(rSI);
	STACK_CHECK(4, 0x0026);
	x87_fld_m64(DSA(0x50ae));
	x87_op_m64(X87_ADD, SSA(rBP + 0x6));
	x87_fst_m64(SSA(rBP + 0x6), 1);
	x87_fld_m64(SSA(rBP + 0x6));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x24), 1);
	IC(8);
	CALLF(0x0110, 0x1204, 0x0045);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	x87_op_m32(X87_MUL, DSA(0x50b6));
	x87_fst_m64(SSA(rBP - 0x10), 1);
	x87_fld_m64(SSA(rBP + 0x6));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x24), 1);
	IC(8);
	CALLF(0x0110, 0x13d1, 0x0063);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	x87_op_m32(X87_MUL, DSA(0x50b6));
	x87_fst_m64(SSA(rBP - 0x8), 1);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(6);
	goto L_00ce;
L_0075:;
	SET_BPW(-0x12, rSI);
	x87_fild_m16(SSA(rBP - 0x12));
	x87_op_m64(X87_MUL, DSA(0x50ba));
	x87_op_m32(X87_DIV, DSA(0x50c2));
	x87_fst_m64(SSA(rBP - 0x1a), 1);
	x87_fld_m64(SSA(rBP - 0x1a));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x24), 1);
	IC(10);
	CALLF(0x0110, 0x1204, 0x009c);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x1a), 1);
	x87_fld_m64(SSA(rBP - 0x1a));
	x87_op_m64(X87_MUL, SSA(rBP - 0x8));
	IC(5);
	GAME_STACK_PUSHED(0x00b0); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xd508)), rAX);
	x87_fld_m64(SSA(rBP - 0x1a));
	x87_op_m64(X87_MUL, SSA(rBP - 0x10));
	IC(6);
	GAME_STACK_PUSHED(0x00c5); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xd526)), rAX);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(4);
L_00ce:;
	{ (void)alu_sub(rSI, 0xf, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0075);
		goto L_0075;
	}
	IC(1);
	goto L_00d5;
L_00d5:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* 2429:00d8: a weapon_fx routine (calls sky_point; calls through a pointer) */
int rw_weapon_fx_00d8(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(8, 0x00ee);
	{ (void)alu_sub(rDI, DGW(0xef40), 0, 2, 0x30); }
	IC(2);
	if (cond(12))
		goto L_00fa;
	{ (void)alu_sub(rDI, DGW(0xef38), 0, 2, 0x38); }
	IC(2);
	if (cond(14))
		goto L_00fc;
L_00fa:;
	IC(1);
	goto L_0136;
L_00fc:;
	{ (void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x30); }
	IC(2);
	if (cond(12))
		goto L_0108;
	{ (void)alu_sub(rSI, DGW(0xef3c), 0, 2, 0x3f); }
	IC(2);
	if (cond(14))
		goto L_013b;
L_0108:;
	(void)alu_sub(DGW(0x5154), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_0111;
	IC(1);
	goto L_0136;
L_0111:;
	(void)alu_sub(DGW(0x5154), 0x1, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_0136;
	{ (void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_012a;
	rAX = DGW(0xef3c);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xef42), 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rSI = (uint16_t)alu_add(rSI, rAX, 0, 2, 0x3f);
	IC(5);
	goto L_0134;
L_012a:;
	rAX = DGW(0xef3c);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xef42), 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rSI = (uint16_t)alu_sub(rSI, rAX, 0, 2, 0x3f);
	IC(4);
L_0134:;
	IC(1);
	goto L_013b;
L_0136:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_01fa;
L_013b:;
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF_PTR(0xeef8, 0x0141);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0xe6, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_0153;
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF(0x33d2, 0x1519, 0x0150);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_0153:;
	rBX = DGW(0xd544);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd526))));
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
	push16(rAX);
	rBX = DGW(0xd544);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd508))));
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x3f);
	push16(rAX);
	IC(11);
	CALLF_PTR(0xeef8, 0x0171);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0xe7, 0, 2, 0x8); }
	IC(3);
	if (cond(5))
		goto L_019b;
	rBX = DGW(0xd544);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd526))));
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
	push16(rAX);
	rBX = DGW(0xd544);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd508))));
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x3f);
	push16(rAX);
	IC(11);
	CALLF(0x33d2, 0x1519, 0x0198);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_019b:;
	rBX = DGW(0xd544);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_sub(rAX, rd16(LIN(sDS, (uint16_t)(rBX + 0xd526))), 0, 2, 0x0);
	push16(rAX);
	rBX = DGW(0xd544);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = rSI;
	rAX = (uint16_t)alu_sub(rAX, rd16(LIN(sDS, (uint16_t)(rBX + 0xd508))), 0, 2, 0x3f);
	push16(rAX);
	IC(11);
	CALLF_PTR(0xeef8, 0x01b9);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0xe8, 0, 2, 0x8); }
	IC(3);
	if (cond(5))
		goto L_01e3;
	rBX = DGW(0xd544);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_sub(rAX, rd16(LIN(sDS, (uint16_t)(rBX + 0xd526))), 0, 2, 0x0);
	push16(rAX);
	rBX = DGW(0xd544);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = rSI;
	rAX = (uint16_t)alu_sub(rAX, rd16(LIN(sDS, (uint16_t)(rBX + 0xd508))), 0, 2, 0x3f);
	push16(rAX);
	IC(11);
	CALLF(0x33d2, 0x1519, 0x01e0);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_01e3:;
	{ uint32_t A = DSA(0xd544); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = DGW(0xd544);
	{ (void)alu_sub(rAX, 0xf, 0, 2, 0x3f); }
	IC(4);
	if (cond(12))
		goto L_01f5;
	SET_DGW(0xd544, 0x0);
	IC(1);
L_01f5:;
	rAX = 0x1;
	IC(2);
	goto L_01fa;
L_01fa:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 2429:01fe: a weapon_fx routine (calls player_121f, 32a1:0262, gfx_467b_0005, 162b:02a7, tank_04b2, tshape_037b; calls through a pointer) */
int rw_weapon_fx_01fe(void)
{
	enter(0x4);
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(7, 0x0215);
	{ (void)alu_sub(rDI, DGW(0xef40), 0, 2, 0x30); }
	IC(2);
	if (cond(12))
		goto L_0221;
	{ (void)alu_sub(rDI, DGW(0xef38), 0, 2, 0x38); }
	IC(2);
	if (cond(14))
		goto L_0224;
L_0221:;
	IC(1);
	goto L_0411;
L_0224:;
	{ (void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x30); }
	IC(2);
	if (cond(12))
		goto L_0230;
	{ (void)alu_sub(rSI, DGW(0xef3c), 0, 2, 0x3f); }
	IC(2);
	if (cond(14))
		goto L_0262;
L_0230:;
	(void)alu_sub(DGW(0x5154), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_023a;
	IC(1);
	goto L_0411;
L_023a:;
	(void)alu_sub(DGW(0x5154), 0x1, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_025f;
	{ (void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_0253;
	rAX = DGW(0xef3c);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xef42), 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rSI = (uint16_t)alu_add(rSI, rAX, 0, 2, 0x3f);
	IC(5);
	goto L_025d;
L_0253:;
	rAX = DGW(0xef3c);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xef42), 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rSI = (uint16_t)alu_sub(rSI, rAX, 0, 2, 0x3f);
	IC(4);
L_025d:;
	IC(1);
	goto L_0262;
L_025f:;
	IC(1);
	goto L_0411;
L_0262:;
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF_PTR(0xeef8, 0x0268);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	(void)alu_sub(BPW(-0x2), 0x69, 0, 2, 0x3f);
	IC(4);
	if (cond(12))
		goto L_0277;
	IC(1);
	goto L_039d;
L_0277:;
	(void)alu_sub(BPW(-0x2), 0x50, 0, 2, 0x30);
	IC(2);
	if (cond(12))
		goto L_0280;
	IC(1);
	goto L_0364;
L_0280:;
	rAX = BPW(-0x2);
	rBX = 0x8;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(3); BAIL_RW(0x0287); }
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x0);
	SET_DGW(0xe1e6, sDS);
	SET_DGW(0xe1e4, rAX);
	rAX = DGW(0xd506);
	rBX = 0x5;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(11); BAIL_RW(0x029e); }
	SET_BPW(-0x4, rAX);
	rAX = BPW(-0x2);
	rBX = 0x8;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(16); BAIL_RW(0x02aa); }
	{ (void)alu_sub(rDX, 0x5, 0, 2, 0x3f); }
	IC(19);
	if (cond(5))
		goto L_0300;
	push16(DGW(0xe1e6));
	push16(DGW(0xe1e4));
	IC(3);
	CALLF(0x2b26, 0x121f, 0x02be);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0300;
	les_bx_ds(0xe1e4);
	rDX = ESW(0xc8);
	rAX = ESW(0xc6);
	{ (void)alu_sub(rDX, DGW(0x61e2), 0, 2, 0x3f); }
	IC(5);
	if (cond(5))
		goto L_0300;
	{ (void)alu_sub(rAX, DGW(0x61e0), 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_0300;
	rBX = 0x14;
	rAX = BPW(-0x4);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(3); BAIL_RW(0x02e6); }
	SET_BPW(-0x4, rAX);
	push16(BPW(-0x4));
	push16(DGW(0xe1e6));
	push16(DGW(0xe1e4));
	IC(9);
	CALLF(0x32a1, 0x0262, 0x02fb);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(2);
	goto L_035c;
L_0300:;
	les_bx_ds(DG_CUR_TANK);
	push16(ESW(TANK_BLUE));
	les_bx_ds(DG_CUR_TANK);
	push16(ESW(TANK_GREEN));
	les_bx_ds(DG_CUR_TANK);
	push16(ESW(TANK_RED));
	push16(0xc8);
	IC(8);
	CALLF(0x467b, 0x0005, 0x0320);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(2);
	goto L_0356;
L_0325:;
	push16(0x4);
	push16(rDI);
	push16(rSI);
	IC(4);
	CALLF(0x162b, 0x02a7, 0x032e);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(0x1);
	(void)alu_sub(BPW(-0x4), 0xa, 0, 2, 0x3f);
	IC(4);
	if (cond(14))
		goto L_033e;
	rAX = 0xa;
	IC(2);
	goto L_0341;
L_033e:;
	rAX = BPW(-0x4);
	IC(1);
L_0341:;
	push16(rAX);
	push16(DGW(0xe1e6));
	push16(DGW(0xe1e4));
	IC(4);
	CALLF(0x3a22, 0x04b2, 0x034f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_sub(rds16(A), 0x32, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(2);
L_0356:;
	(void)alu_sub(BPW(-0x4), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(15)) {
		LOOP(0x0325);
		goto L_0325;
	}
L_035c:;
	SET_DGW(0xd506, 0x0);
	IC(2);
	goto L_039d;
L_0364:;
	(void)alu_sub(BPW(-0x2), 0x50, 0, 2, 0x30);
	IC(2);
	if (cond(12))
		goto L_0375;
	(void)alu_sub(BPW(-0x2), 0x68, 0, 2, 0x38);
	IC(2);
	if (cond(15))
		goto L_0375;
	rAX = 0x1;
	IC(2);
	goto L_0377;
L_0375:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_0377:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_039d;
	push16(0xa);
	push16(0xa);
	push16(0x3c);
	push16(0xc8);
	IC(5);
	CALLF(0x467b, 0x0005, 0x0389);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x3);
	push16(rDI);
	push16(rSI);
	IC(5);
	CALLF(0x162b, 0x02a7, 0x0395);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	{ uint32_t A = DSA(0xd506); uint32_t r = alu_sub(rd16(A), 0x28, 0, 2, 0x3f); wr16(A, (uint16_t)(r)); }
	IC(2);
L_039d:;
	push16(0xe6);
	push16(rDI);
	push16(rSI);
	IC(4);
	CALLF_PTR(0xeef4, 0x03a6);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(0xe7);
	rBX = DGW(0xd544);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd526))));
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
	push16(rAX);
	rBX = DGW(0xd544);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd508))));
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x3f);
	push16(rAX);
	IC(13);
	CALLF(0x3ae4, 0x037b, 0x03cb);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(0xe8);
	rBX = DGW(0xd544);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_sub(rAX, rd16(LIN(sDS, (uint16_t)(rBX + 0xd526))), 0, 2, 0x0);
	push16(rAX);
	rBX = DGW(0xd544);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = rSI;
	rAX = (uint16_t)alu_sub(rAX, rd16(LIN(sDS, (uint16_t)(rBX + 0xd508))), 0, 2, 0x3f);
	push16(rAX);
	IC(13);
	CALLF(0x3ae4, 0x037b, 0x03f0);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	{ uint32_t A = DSA(0xd544); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = DGW(0xd544);
	{ (void)alu_sub(rAX, 0xf, 0, 2, 0x30); }
	IC(5);
	if (cond(12))
		goto L_0405;
	SET_DGW(0xd544, 0x0);
	IC(1);
L_0405:;
	{ uint32_t A = DSA(0xd506); uint32_t r = alu_sub(rd16(A), 0x28, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	(void)alu_sub(DGW(0xd506), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(15))
		goto L_0415;
L_0411:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_041a;
L_0415:;
	rAX = 0x1;
	IC(2);
	goto L_041a;
L_041a:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 2429:0516: a weapon_fx routine (calls cos, ftol, sin, player_121f, tank_091b, gfx_467b_0005 and more; floating point) */
int rw_weapon_fx_0516(void)
{
	enter(0x8);
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(7, 0x052d);
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_imul(rAX, 0xa, 2, 0x0);
	SET_DGW(0xd506, rAX);
	rBX = DGW(0xe344);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x120e))));
	SET_BPW(-0x6, rAX);
	x87_fld_m64(SSA(rBP + 0xc));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x14), 1);
	IC(12);
	CALLF(0x0110, 0x13d1, 0x0556);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	x87_op_m32(X87_MUL, DSA(0x50c6));
	SET_BPW(-0x8, rSI);
	x87_fild_m16(SSA(rBP - 0x8));
	x87_reg(6, 0xc1);
	IC(6);
	GAME_STACK_PUSHED(0x056d); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	SET_BPW(-0x2, rAX);
	x87_fld_m64(SSA(rBP + 0xc));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x14), 1);
	IC(6);
	CALLF(0x0110, 0x1204, 0x0582);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	x87_op_m32(X87_MUL, DSA(0x50c6));
	SET_BPW(-0x8, rDI);
	x87_fild_m16(SSA(rBP - 0x8));
	x87_reg(6, 0xe1);
	IC(6);
	GAME_STACK_PUSHED(0x0599); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	SET_BPW(-0x4, rAX);
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(4);
	CALLF(0x2b26, 0x121f, 0x05a9);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_05c2;
	push16(0x1);
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(4);
	CALLF(0x3a22, 0x091b, 0x05bf);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_05c2:;
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_05d4;
	{ (void)alu_sub(rAX, 0x1, 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_05d1;
	IC(1);
	goto L_065d;
L_05d1:;
	IC(1);
	goto L_066a;
L_05d4:;
	x87_fld_m64(SSA(rBP + 0xc));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x14), 1);
	IC(6);
	CALL_OWN(0x0016, 0x05e5);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x3c);
	push16(0x3c);
	push16(0x14);
	push16(0xe6);
	IC(6);
	CALLF(0x467b, 0x0005, 0x05f6);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x14);
	push16(0x3c);
	push16(0x14);
	push16(0xe7);
	IC(6);
	CALLF(0x467b, 0x0005, 0x0607);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x3c);
	push16(0x14);
	push16(0x14);
	push16(0xe8);
	IC(6);
	CALLF(0x467b, 0x0005, 0x0618);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	SET_DGW(0xd544, 0x0);
	push16(0x2429);
	push16(0x1fe);
	push16(BPW(-0x4));
	push16(BPW(-0x2));
	push16(rDI);
	push16(rSI);
	IC(9);
	CALLF(0x182b, 0x0733, 0x0634);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(0x64);
	IC(3);
	CALLF(0x0110, 0x9af6, 0x063e);
	rCX = pop16();
	SET_DGW(0xd544, 0x0);
	push16(0x2429);
	push16(0xd8);
	IC(4);
L_064b:;
	push16(BPW(-0x4));
	push16(BPW(-0x2));
	push16(rDI);
	push16(rSI);
	IC(5);
	CALLF(0x182b, 0x0733, 0x0658);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	IC(2);
	goto L_066a;
L_065d:;
	IC(1);
	CALLF(0x3e2e, 0x00ae, 0x0662);
	push16(0x2429);
	push16(0x41e);
	IC(3);
	LOOP(0x064b);
	goto L_064b;
L_066a:;
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(3);
	CALLF(0x2b26, 0x121f, 0x0677);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0690;
	push16(0);
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(4);
	CALLF(0x3a22, 0x091b, 0x068d);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(1);
L_0690:;
	IC(1);
	goto L_0692;
L_0692:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* ---- 26e5 (fx_26e5): effect with sound and floating point ---- */

/* 26e5:0009: a fx_26e5 routine (calls ftol, crt_a281, crt_9af6, speaker_0168, crt_0fc8, tank_04b2 and more; floating point; calls through a pointer) */
int rw_fx_26e5_0009(void)
{
	enter(0x18);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x001a);
	rBX = DGW(0xe344);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1202)); (void)alu_sub(rd16(A), 0x26e5, 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_0055;
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1200)); (void)alu_sub(rd16(A), 0x239, 0, 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_0055;
	rBX = DGW(0xe344);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	rBX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x120e))));
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x529e))));
	SET_BPW(-0x6, rAX);
	x87_fild_m16(SSA(rBP - 0x6));
	x87_op_m64(X87_MUL, DSA(0x50da));
	IC(9);
	CALLF(0x0110, 0x14df, 0x0053);
	IC(1);
	goto L_0060;
L_0055:;
	rBX = DGW(0xe344);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x120e))));
	IC(3);
L_0060:;
	SET_BPW(-0x4, rAX);
	(void)alu_sub(DGW(0x529c), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_006d;
	IC(1);
	goto L_0235;
L_006d:;
	(void)alu_sub(DGW(DG_CFG_DIE_COMMENTS), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_007b;
	SET_BPW(-0x2, 0x32);
	IC(2);
	goto L_0080;
L_007b:;
	SET_BPW(-0x2, 0x5);
	IC(1);
L_0080:;
	rSI = 0x1;
	IC(2);
	goto L_00cb;
L_0085:;
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_00b6;
	rAX = rSI;
	rBX = 0xa;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(3); BAIL_RW(0x0092); }
	{ (void)alu_sub(rDX, 0x5, 0, 2, 0x3f); }
	IC(6);
	if (cond(5))
		goto L_00a1;
	push16(0x64);
	IC(2);
	CALLF(0x0110, 0xa281, 0x00a0);
	rCX = pop16();
	IC(1);
L_00a1:;
	rAX = rSI;
	rBX = 0xa;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(3); BAIL_RW(0x00a7); }
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(rDX), 2, 0x3f);
	IC(6);
	if (cond(5))
		goto L_00b6;
	push16(0xc8);
	IC(2);
	CALLF(0x0110, 0xa281, 0x00b5);
	rCX = pop16();
	IC(1);
L_00b6:;
	push16(0x28);
	push16(0xc8);
	IC(3);
	CALLF_PTR(0xef04, 0x00bf);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(0x5);
	IC(3);
	CALLF(0x0110, 0x9af6, 0x00c9);
	rCX = pop16();
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_00cb:;
	{ (void)alu_sub(rSI, BPW(-0x2), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0085);
		goto L_0085;
	}
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_00dc;
	IC(1);
	CALLF(0x4681, 0x0168, 0x00dc);
L_00dc:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_00ef;
L_00e0:;
	push16(0);
	push16(0);
	push16(0);
	push16(rSI);
	IC(5);
	CALLF_PTR(0xef08, 0x00eb);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_00ef:;
	{ (void)alu_sub(rSI, 0x19, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x00e0);
		goto L_00e0;
	}
	push16(0x28);
	push16(0xc8);
	IC(3);
	CALLF_PTR(0xeefc, 0x00fd);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(3);
	goto L_021f;
L_0105:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(2);
	goto L_01f2;
L_010a:;
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xd580)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_011a;
	IC(1);
	goto L_01f1;
L_011a:;
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe56c))));
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, rd16(LIN(sDS, (uint16_t)(rBX + 0xd576))), 0, 2, 0x0);
	SET_BPW(-0x6, rAX);
	x87_fild_m16(SSA(rBP - 0x6));
	x87_fst_m64(SSA(rBP - 0xe), 1);
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe56e))));
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, rd16(LIN(sDS, (uint16_t)(rBX + 0xd578))), 0, 2, 0x0);
	SET_BPW(-0x6, rAX);
	x87_fild_m16(SSA(rBP - 0x6));
	x87_fst_m64(SSA(rBP - 0x16), 1);
	x87_fld_m64(SSA(rBP - 0xe));
	x87_op_m64(X87_MUL, SSA(rBP - 0xe));
	x87_fld_m64(SSA(rBP - 0x16));
	x87_op_m64(X87_MUL, SSA(rBP - 0x16));
	x87_reg(6, 0xc1);
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x24), 1);
	IC(28);
	CALLF(0x0110, 0x0fc8, 0x0179);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x20);
	x87_fst_m64(SSA(rBP - 0xe), 1);
	rAX = BPW(-0x4);
	SET_BPW(-0x6, rAX);
	x87_fild_m16(SSA(rBP - 0x6));
	x87_op_m64(X87_COMP, SSA(rBP - 0xe));
	x87_fstsw_m(SSA(rBP - 0x6));
	rAX = BPW(-0x6);
	exec_sahf();
	IC(12);
	if (cond(6))
		goto L_01f1;
	rAX = BPW(-0x4);
	SET_BPW(-0x6, rAX);
	x87_fild_m16(SSA(rBP - 0x6));
	x87_op_m64(X87_SUB, SSA(rBP - 0xe));
	x87_op_m32(X87_MUL, DSA(0x52aa));
	rAX = BPW(-0x4);
	SET_BPW(-0x6, rAX);
	x87_fild_m16(SSA(rBP - 0x6));
	x87_reg(6, 0xf9);
	IC(10);
	GAME_STACK_PUSHED(0x01c1); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	SET_BPW(-0x18, rAX);
	rAX = DGW(0xe344);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	alu_mul1(1, BPW(-0x18), 2, 0x0);
	SET_BPW(-0x18, rAX);
	(void)alu_sub(BPW(-0x18), 0x64, 0, 2, 0x38);
	IC(7);
	if (cond(14))
		goto L_01d9;
	SET_BPW(-0x18, 0x6e);
	IC(1);
L_01d9:;
	push16(0x1);
	push16(BPW(-0x18));
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x3f);
	push16(sDS);
	push16(rAX);
	IC(8);
	CALLF(0x3a22, 0x04b2, 0x01ee);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_01f1:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(1);
L_01f2:;
	{ (void)alu_sub(rDI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_01fb;
	IC(1);
	LOOP(0x010a);
	goto L_010a;
L_01fb:;
	push16(0x33d2);
	push16(0x1519);
	push16(BPW(-0x4));
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe56e)))));
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe56c)))));
	IC(10);
	CALLF(0x3d80, 0x09ca, 0x021b);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_021f:;
	{ (void)alu_sub(rSI, DGW(0x529c), 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_0228;
	IC(1);
	LOOP(0x0105);
	goto L_0105;
L_0228:;
	SET_DGW(0x529c, 0x0);
	IC(2);
	CALLF(0x1b5a, 0x23f8, 0x0233);
	IC(1);
	goto L_0235;
L_0235:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 26e5:0239: a fx_26e5 routine (calls speaker_0007, ftol, tank_04b2, player_0fe8, crt_a281, fx_0590 and more; floating point; calls through a pointer) */
int rw_fx_26e5_0239(void)
{
	enter(0x8);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x024a);
	rAX = DGW(0xe4da);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = ESW(0x50);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(ESW(0x52)), 2, 0x3f);
	IC(7);
	if (cond(4))
		goto L_0270;
	push16(0x28);
	push16(0xc8);
	IC(3);
	CALLF(0x4681, 0x0007, 0x026a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_0417;
L_0270:;
	rBX = DGW(0xe344);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1202)); (void)alu_sub(rd16(A), 0x26e5, 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_02ad;
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1200)); (void)alu_sub(rd16(A), 0x239, 0, 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_02ad;
	rBX = DGW(0xe344);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	rBX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x120e))));
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x529e))));
	SET_BPW(-0x4, rAX);
	x87_fild_m16(SSA(rBP - 0x4));
	x87_op_m64(X87_MUL, DSA(0x50da));
	IC(9);
	CALLF(0x0110, 0x14df, 0x02a9);
	rDI = rAX;
	IC(2);
	goto L_02b8;
L_02ad:;
	rBX = DGW(0xe344);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	rDI = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x120e))));
	IC(3);
L_02b8:;
	rAX = DGW(0xe1e4);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0xe1e6)), 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_0312;
	(void)alu_sub(DGW(0xe1e8), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_02f7;
	push16(0xa);
	push16(0x3e8);
	IC(3);
	CALLF(0x4681, 0x0007, 0x02d2);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rDX = DGW(0xe1e6);
	rAX = DGW(0xe1e4);
	SET_BPW(-0x6, rDX);
	SET_BPW(-0x8, rAX);
	push16(0);
	push16(0xa);
	push16(BPW(-0x6));
	push16(BPW(-0x8));
	IC(10);
	CALLF(0x3a22, 0x04b2, 0x02f1);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_0417;
L_02f7:;
	push16(0x1);
	les_bx_ds(0xe1e4);
	push16(ESW(0xa2));
	push16(DGW(0xe1e6));
	push16(DGW(0xe1e4));
	IC(6);
	CALLF(0x2b26, 0x0fe8, 0x030f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_0312:;
	rBX = DGW(0x529c);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = BPW(0x6);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xe56c)), rAX);
	rBX = DGW(0x529c);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = BPW(0x8);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xe56e)), rAX);
	{ uint32_t A = DSA(0x529c); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	(void)alu_sub(DGW(0x529c), 0x1, 0, 2, 0x8);
	IC(11);
	if (cond(5))
		goto L_038f;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0356;
L_033d:;
	push16(0);
	push16(0);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x3f, 2, 0x21);
	rBX = 0x13;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(6); BAIL_RW(0x034a); }
	push16(rAX);
	push16(rSI);
	IC(10);
	CALLF_PTR(0xef08, 0x0352);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_0356:;
	{ (void)alu_sub(rSI, 0x14, 0, 2, 0x3e); }
	IC(2);
	if (cond(12)) {
		LOOP(0x033d);
		goto L_033d;
	}
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_037e;
L_035f:;
	push16(0);
	push16(0);
	rAX = 0x13;
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x1e);
	rAX = (uint16_t)alu_imul(rAX, 0x3f, 2, 0x21);
	rBX = 0x13;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(7); BAIL_RW(0x036f); }
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0014));
	push16(rAX);
	IC(12);
	CALLF_PTR(0xef08, 0x037a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_037e:;
	{ (void)alu_sub(rSI, 0x14, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x035f);
		goto L_035f;
	}
	push16(0x28);
	push16(0xc8);
	IC(3);
	CALLF_PTR(0xef04, 0x038c);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_038f:;
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_039e;
	push16(0x64);
	IC(2);
	CALLF(0x0110, 0xa281, 0x039d);
	rCX = pop16();
	IC(1);
L_039e:;
	rSI = 0x1;
	IC(2);
	goto L_03ee;
L_03a3:;
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_03c3;
	rAX = rSI;
	rBX = 0x2;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(3); BAIL_RW(0x03b0); }
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(rDX), 2, 0x3f);
	IC(6);
	if (cond(4))
		goto L_03ba;
	push16(0x64);
	IC(2);
	goto L_03bd;
L_03ba:;
	push16(0xc8);
	IC(1);
L_03bd:;
	IC(1);
	CALLF(0x0110, 0xa281, 0x03c2);
	rCX = pop16();
	IC(1);
L_03c3:;
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x14, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rDI, 2))) { IC(3); BAIL_RW(0x03c9); }
	rDX = 0xdc;
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x1);
	SET_BPW(-0x2, rDX);
	push16(BPW(-0x2));
	push16(0xf0);
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	push16(rAX);
	push16(rSI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(16);
	CALLF(0x3d80, 0x0590, 0x03ea);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_03ee:;
	{ (void)alu_sub(rSI, rDI, 0, 2, 0x38); }
	IC(2);
	if (cond(14)) {
		LOOP(0x03a3);
		goto L_03a3;
	}
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_03fe;
	IC(1);
	CALLF(0x4681, 0x0168, 0x03fe);
L_03fe:;
	push16(rDI);
	push16(BPW(0x6));
	IC(3);
	CALLF(0x173c, 0x0078, 0x0407);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_DIE_COMMENTS), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0415;
	IC(2);
	CALL_OWN(0x0009, 0x0415);
L_0415:;
	IC(1);
	goto L_0417;
L_0417:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 26e5:041b: a fx_26e5 routine (calls speaker_0007, round_0763; floating point) */
int rw_fx_26e5_041b(void)
{
	enter(0x8);
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	STACK_CHECK(6, 0x042f);
	rBX = DGW(0xe344);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	rBX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x120e))));
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x52a2))));
	SET_BPW(-0x4, rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	SET_ESW(0x52, 0x0);
	SET_ESW(0x50, 0x0);
	(void)alu_sub(DGW(DG_CFG_DIE_COMMENTS), 0x0, 0, 2, 0x3f);
	IC(14);
	if (cond(5))
		goto L_048b;
	rAX = BPW(-0x4);
	SET_DGW(0xcebc, rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x003a)); uint32_t r = alu_logic((uint32_t)(rd16(A)) | (uint32_t)(0x1), 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	rAX = ESW(0x3a);
	SET_BPW(-0x2, rAX);
	IC(14);
	goto L_0490;
L_048b:;
	SET_BPW(-0x2, 0x0);
	IC(1);
L_0490:;
	push16(0xf);
	push16(0x64);
	IC(3);
	CALLF(0x4681, 0x0007, 0x0499);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(3);
	goto L_056a;
L_04a1:;
	rBX = DGW(0xe344);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	rBX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x120e))));
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x52a6))));
	push16(rAX);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	rDX = rDI;
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x0);
	rAX = pop16();
	alu_mul1(1, rDX, 2, 0x0);
	SET_BPW(-0x6, rAX);
	(void)alu_sub(BPW(-0x6), 0x0, 0, 2, 0x8);
	IC(18);
	if (cond(5))
		goto L_04cf;
	IC(1);
	goto L_0569;
L_04cf:;
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0xc)));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x14), 1);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x4)));
	rAX = BPW(-0x6);
	SET_BPW(-0x8, rAX);
	x87_fild_m16(SSA(rBP - 0x8));
	x87_reg(6, 0xc1);
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x1c), 1);
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe412)))));
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe34a)))));
	push16(BPW(-0x2));
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	push16(ESW(0x24));
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	push16(ESW(0x2e));
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	push16(ESW(0x26));
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	push16(ESW(0x2c));
	push16(ESW(0x2a));
	IC(49);
	CALLF(0x1b5a, 0x0763, 0x0566);
	rSP = (uint16_t)alu_add(rSP, 0x20, 0, 2, 0x0);
	IC(1);
L_0569:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(1);
L_056a:;
	{ (void)alu_sub(rDI, BPW(-0x4), 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_0572;
	IC(1);
	LOOP(0x04a1);
	goto L_04a1;
L_0572:;
	IC(1);
	goto L_0574;
L_0574:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* ---- 27f6 (fx_27f6): effect drawing with delays ---- */

/* 27f6:000b: a fx_27f6 routine (no calls) */
int rw_fx_27f6_000b(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0019);
	(void)alu_sub(DGW(0xe9b2), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0025;
	rAX = 0xffff;
	rBP = pop16();
	IC(3);
	return retf();
L_0025:;
	(void)alu_sub(DGW(0xe9b6), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_004a;
	rDX = DGW(0xe9b4);
	{ uint32_t A = DSA(0xe9b4); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = DGW(0xe9b4);
	{ (void)alu_sub(rAX, 0x65, 0, 2, 0x31); }
	IC(5);
	if (cond(12))
		goto L_0048;
	SET_DGW(0xe9b4, 0x1);
	SET_DGW(0xe9b6, 0x1);
	IC(2);
L_0048:;
	IC(1);
	goto L_0070;
L_004a:;
	IC(1);
	goto L_005e;
L_004c:;
	{ uint32_t A = DSA(0xe9b4); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = DGW(0xe9b4);
	{ (void)alu_sub(rAX, 0x65, 0, 2, 0x30); }
	IC(4);
	if (cond(12))
		goto L_005e;
	SET_DGW(0xe9b4, 0x1);
	IC(1);
L_005e:;
	rBX = DGW(0xe9b4);
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xe758)); (void)alu_sub(rd16(A), 0xffff, 0, 2, 0x9); }
	IC(4);
	if (cond(5)) {
		LOOP(0x004c);
		goto L_004c;
	}
	rDX = DGW(0xe9b4);
	IC(1);
L_0070:;
	{ uint32_t A = DSA(0xe9b2); uint32_t r = alu_dec(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	rAX = rDX;
	rBP = pop16();
	IC(4);
	return retf();
}

/* 27f6:007a: a fx_27f6 routine (calls 000b, 0861) */
int rw_fx_27f6_007a(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	STACK_CHECK(6, 0x008a);
	IC(2);
	CALL_OWN(0x000b, 0x008e);
	rSI = rAX;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x3f);
	IC(3);
	if (cond(13))
		goto L_0096;
	IC(1);
	goto L_00e9;
L_0096:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = BPW(0x6);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xe754)), rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = BPW(0x8);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xe756)), rAX);
	(void)alu_sub(DGW(0xe9ba), 0x0, 0, 2, 0x3f);
	IC(10);
	if (cond(4))
		goto L_00c6;
	push16(DGW(0xe9ba));
	push16(rSI);
	IC(5);
	CALL_OWN(0x0861, 0x00bf);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x30);
	IC(3);
	if (cond(13))
		goto L_00d8;
L_00c6:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = DGW(0xe9ba);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xe758)), rAX);
	SET_DGW(0xe9ba, rSI);
	IC(6);
	goto L_0136;
L_00d8:;
	rDI = DGW(0xe9ba);
	IC(2);
	goto L_010f;
L_00de:;
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xe758)); (void)alu_sub(rd16(A), rDI, 0, 2, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_00ee;
L_00e9:;
	rAX = 0x1;
	IC(2);
	goto L_013a;
L_00ee:;
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x21);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe758)))));
	push16(rSI);
	IC(7);
	CALL_OWN(0x0861, 0x00fd);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x30);
	IC(3);
	if (cond(13))
		goto L_0106;
	IC(1);
	goto L_011b;
L_0106:;
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rDI = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe758))));
	IC(3);
L_010f:;
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xe758)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(4);
	if (cond(5)) {
		LOOP(0x00de);
		goto L_00de;
	}
L_011b:;
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe758))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xe758)), rAX);
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xe758)), rSI);
	IC(9);
L_0136:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_013a;
L_013a:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 27f6:013e: a fx_27f6 routine (calls random, gfx_467b_0005) */
int rw_fx_27f6_013e(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x014c);
	a_[0] = 0x12;
	IC(2);
	GAME_STACK(1, 0x0153); rAX = game_random(a_[0]);
	rCX = a_[0];
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x0);
	{ uint32_t A = DSA(0x567e); uint32_t r = alu_add(rd16(A), rAX, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	(void)alu_sub(DGW(0x567e), 0x28, 0, 2, 0x3f);
	IC(5);
	if (cond(12))
		goto L_0167;
	{ uint32_t A = DSA(0x567e); uint32_t r = alu_sub(rd16(A), 0x28, 0, 2, 0x3f); wr16(A, (uint16_t)(r)); }
	IC(1);
L_0167:;
	a_[0] = 0x8;
	IC(2);
	GAME_STACK(1, 0x016e); rAX = game_random(a_[0]);
	rCX = a_[0];
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x0);
	{ uint32_t A = DSA(0x5680); uint32_t r = alu_add(rd16(A), rAX, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	(void)alu_sub(DGW(0x5680), 0xa, 0, 2, 0x30);
	IC(5);
	if (cond(12))
		goto L_0182;
	{ uint32_t A = DSA(0x5680); uint32_t r = alu_sub(rd16(A), 0xa, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(1);
L_0182:;
	rAX = DGW(0x5680);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0x567e);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x3f);
	push16(rAX);
	push16(0x3f);
	push16(DGW(0xe702));
	IC(9);
	CALLF(0x467b, 0x0005, 0x019b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 27f6:01a0: a fx_27f6 routine (calls gfx_467b_0005, ground_point, fx_misc_00cc, 1e5f:014e, key_check, random and more; floating point; calls through a pointer) */
int rw_fx_27f6_01a0(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x22);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x01b1);
	SET_BPW(-0x12, 0x0);
	SET_BPW(-0x14, 0x0);
	rBX = DGW(0xe344);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x120e))));
	SET_BPW(-0x2, rAX);
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x3f);
	IC(8);
	if (cond(13))
		goto L_01df;
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	SET_DGW(0xe702, 0x50);
	IC(5);
	goto L_01f7;
L_01df:;
	SET_DGW(0xe702, 0xfe);
	push16(0x14);
	push16(0x14);
	push16(0x3c);
	push16(DGW(0xe702));
	IC(6);
	CALLF(0x467b, 0x0005, 0x01f4);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_01f7:;
	(void)alu_sub(BPW(-0x2), 0x14, 0, 2, 0x38);
	IC(2);
	if (cond(14))
		goto L_0202;
	SET_BPW(-0x2, 0x14);
	IC(1);
L_0202:;
	rAX = BPW(0x6);
	{ (void)alu_sub(rAX, DGW(0xef42), 0, 2, 0x3f); }
	IC(3);
	if (cond(12))
		goto L_0214;
	rAX = BPW(0x6);
	{ (void)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_0217;
L_0214:;
	IC(1);
	goto L_0753;
L_0217:;
	(void)alu_sub(DGW(0xe346), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_0234;
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(0x12);
	SET_DGW(0xe346, rAX);
	les_bx_ds(DG_CUR_TANK);
	rAX = ESW(0x14);
	SET_DGW(0xe348, rAX);
	IC(6);
L_0234:;
	rAX = DGW(0xe346);
	SET_BPW(-0xe, rAX);
	SET_BPW(-0xa, rAX);
	rAX = DGW(0xe348);
	SET_BPW(-0x10, rAX);
	SET_BPW(-0xc, rAX);
	SET_DGW(0xe9b2, 0x63);
	SET_DGW(0xe9b4, 0x2);
	SET_DGW(0xe9b6, 0x0);
	SET_DGW(0xe9ba, 0x1);
	rAX = DGW(0xe346);
	SET_DGW(0xe704, rAX);
	rAX = DGW(0xe348);
	SET_DGW(0xe706, rAX);
	rAX = DGW(0xe346);
	SET_DGW(0xe75a, rAX);
	rAX = DGW(0xe348);
	SET_DGW(0xe75c, rAX);
	SET_DGW(0xe75e, 0x0);
	(void)alu_sub(DGW(0xe702), 0x50, 0, 2, 0x3f);
	IC(21);
	if (cond(5))
		goto L_0295;
	push16(DGW(0xe348));
	push16(DGW(0xe346));
	IC(3);
	CALLF(0x234a, 0x0c20, 0x0290);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_02a8;
L_0295:;
	push16(DGW(0xe702));
	push16(DGW(0xe348));
	push16(DGW(0xe346));
	IC(4);
	CALLF_PTR(0xeef4, 0x02a5);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_02a8:;
	SET_DGW(0xe9b8, 0x1);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	SET_BPW(-0x8, 0x0);
	IC(4);
	goto L_04c6;
L_02b8:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x14); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = BPW(-0x14);
	{ (void)alu_sub(rAX, 0x3e8, 0, 2, 0x3f); }
	IC(5);
	if (cond(14))
		goto L_02ca;
	SET_BPW(-0x12, 0x1);
	IC(1);
L_02ca:;
	IC(3);
	CALL_OWN(0x0757, 0x02cf);
	SET_BPW(-0x1a, rAX);
	(void)alu_sub(BPW(-0x1a), 0x0, 0, 2, 0x1e);
	IC(3);
	if (cond(5))
		goto L_02db;
	IC(1);
	goto L_04d7;
L_02db:;
	rBX = BPW(-0x1a);
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe756)))));
	rBX = BPW(-0x1a);
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x21);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe754)))));
	IC(9);
	CALL_OWN(0x076c, 0x02f4);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x18, rAX);
	rBX = BPW(-0x1a);
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe754))));
	SET_BPW(-0x1e, rAX);
	rBX = BPW(-0x1a);
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe756))));
	SET_BPW(-0x20, rAX);
	(void)alu_sub(BPW(-0x18), 0x2, 0, 2, 0x9);
	IC(12);
	if (cond(5))
		goto L_0350;
	rAX = BPW(-0x20);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	push16(BPW(-0x1e));
	IC(5);
	CALLF_PTR(0xeef8, 0x0326);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x22, rAX);
	rAX = BPW(-0x20);
	{ (void)alu_sub(rAX, DGW(0xef40), 0, 2, 0x38); }
	IC(5);
	if (cond(14))
		goto L_034e;
	rAX = BPW(-0x22);
	{ (void)alu_sub(rAX, DGW(0xe702), 0, 2, 0x8); }
	IC(3);
	if (cond(4))
		goto L_034e;
	(void)alu_sub(BPW(-0x22), 0x69, 0, 2, 0x30);
	IC(2);
	if (cond(12))
		goto L_034e;
	rDI = BPW(-0x1e);
	rAX = BPW(-0x20);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	SET_BPW(-0x1c, rAX);
	IC(4);
L_034e:;
	IC(1);
	goto L_03a5;
L_0350:;
	(void)alu_sub(BPW(-0x18), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_0362;
	rDI = BPW(-0x1e);
	rAX = BPW(-0x20);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	SET_BPW(-0x1c, rAX);
	IC(5);
	goto L_03a5;
L_0362:;
	rAX = BPW(-0x1e);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x18), 0, 2, 0x0);
	rDI = rAX;
	rAX = BPW(-0x20);
	SET_BPW(-0x1c, rAX);
	(void)alu_sub(DGW(0x510e), 0x0, 0, 2, 0x8);
	IC(7);
	if (cond(5))
		goto L_038f;
	{ (void)alu_sub(rDI, DGW(0xef42), 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_0383;
	rDI = DGW(0xef42);
	IC(2);
	goto L_038d;
L_0383:;
	{ (void)alu_sub(rDI, DGW(0xef3c), 0, 2, 0x38); }
	IC(2);
	if (cond(14))
		goto L_038d;
	rDI = DGW(0xef3c);
	IC(1);
L_038d:;
	IC(1);
	goto L_03a5;
L_038f:;
	{ (void)alu_sub(rDI, DGW(0xef42), 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_039b;
	rDI = DGW(0xef3c);
	IC(2);
	goto L_03a5;
L_039b:;
	{ (void)alu_sub(rDI, DGW(0xef3c), 0, 2, 0x38); }
	IC(2);
	if (cond(14))
		goto L_03a5;
	rDI = DGW(0xef42);
	IC(1);
L_03a5:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_03ac;
	IC(1);
	goto L_0437;
L_03ac:;
	(void)alu_sub(DGW(0xe702), 0x50, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_03c1;
	push16(BPW(-0x1c));
	push16(rDI);
	IC(3);
	CALLF(0x234a, 0x0c20, 0x03bc);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_03d0;
L_03c1:;
	push16(DGW(0xe702));
	push16(BPW(-0x1c));
	push16(rDI);
	IC(4);
	CALLF_PTR(0xeef4, 0x03cd);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_03d0:;
	{ (void)alu_sub(rDI, BPW(-0xa), 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_03d8;
	SET_BPW(-0xa, rDI);
	IC(1);
L_03d8:;
	{ (void)alu_sub(rDI, BPW(-0xe), 0, 2, 0x38); }
	IC(2);
	if (cond(14))
		goto L_03e0;
	SET_BPW(-0xe, rDI);
	IC(1);
L_03e0:;
	rAX = BPW(-0x1c);
	{ (void)alu_sub(rAX, BPW(-0xc), 0, 2, 0x30); }
	IC(3);
	if (cond(13))
		goto L_03ee;
	rAX = BPW(-0x1c);
	SET_BPW(-0xc, rAX);
	IC(2);
L_03ee:;
	rAX = BPW(-0x1c);
	{ (void)alu_sub(rAX, BPW(-0x10), 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_03fc;
	rAX = BPW(-0x1c);
	SET_BPW(-0x10, rAX);
	IC(2);
L_03fc:;
	push16(BPW(-0x1c));
	push16(rDI);
	IC(4);
	CALL_OWN(0x007a, 0x0404);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x12, rAX);
	{ uint32_t A = SSA(rBP - 0x8); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = BPW(-0x8);
	{ (void)alu_sub(rAX, 0x14, 0, 2, 0x30); }
	IC(6);
	if (cond(12))
		goto L_0437;
	SET_BPW(-0x8, 0x0);
	rBX = DGW(0xe9b8);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xe704)), rDI);
	rBX = DGW(0xe9b8);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = BPW(-0x1c);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xe706)), rAX);
	{ uint32_t A = DSA(0xe9b8); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(9);
L_0437:;
	{ uint32_t A = SSA(rBP - 0x8); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x1), 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_0448;
	(void)alu_sub(DGW(0xe702), 0x50, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0448;
	IC(2);
	CALL_OWN(0x013e, 0x0448);
L_0448:;
	push16(BPW(-0x20));
	push16(BPW(-0x1e));
	IC(5);
	CALL_OWN(0x076c, 0x0453);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x2, 0, 2, 0x9); }
	IC(3);
	if (cond(5))
		goto L_04c6;
	rAX = BPW(-0x20);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	push16(BPW(-0x1e));
	IC(5);
	CALLF_PTR(0xeef8, 0x0467);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x6, rAX);
	rAX = BPW(-0x20);
	{ (void)alu_sub(rAX, DGW(0xef40), 0, 2, 0x38); }
	IC(5);
	if (cond(14))
		goto L_0485;
	(void)alu_sub(BPW(-0x6), 0x69, 0, 2, 0x30);
	IC(2);
	if (cond(12))
		goto L_0485;
	rAX = BPW(-0x6);
	{ (void)alu_sub(rAX, DGW(0xe702), 0, 2, 0x8); }
	IC(3);
	if (cond(5))
		goto L_04c4;
L_0485:;
	rAX = DGW(0xe9ba);
	{ (void)alu_sub(rAX, BPW(-0x1a), 0, 2, 0x8); }
	IC(3);
	if (cond(4))
		goto L_04a4;
	rBX = BPW(-0x1a);
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe758))));
	rBX = DGW(0xe9ba);
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xe758)), rAX);
	IC(7);
	goto L_04b2;
L_04a4:;
	rBX = DGW(0xe9ba);
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe758))));
	SET_DGW(0xe9ba, rAX);
	IC(4);
L_04b2:;
	rBX = BPW(-0x1a);
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xe758)), 0xffff);
	{ uint32_t A = DSA(0xe9b2); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(5);
	goto L_04c4;
L_04c4:;
	IC(1);
	goto L_04c6;
L_04c6:;
	rAX = DGW(0xe9b8);
	{ (void)alu_sub(rAX, BPW(-0x2), 0, 2, 0x30); }
	IC(3);
	if (cond(13))
		goto L_04d7;
	(void)alu_sub(BPW(-0x12), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_04d7;
	IC(1);
	LOOP(0x02b8);
	goto L_02b8;
L_04d7:;
	(void)alu_sub(DGW(0xe702), 0x50, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_04e1;
	IC(1);
	goto L_0753;
L_04e1:;
	IC(1);
	CALLF(0x1e5f, 0x00cc, 0x04e6);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0695;
L_04eb:;
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe706)))));
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe704)))));
	IC(7);
	CALLF(0x1e5f, 0x014e, 0x0502);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe704))));
	rAX = (uint16_t)alu_add(rAX, 0xffd3, 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(-0xa), 0, 2, 0x30); }
	IC(7);
	if (cond(13))
		goto L_0525;
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe704))));
	rAX = (uint16_t)alu_add(rAX, 0xffd3, 0, 2, 0x0);
	SET_BPW(-0xa, rAX);
	IC(5);
L_0525:;
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe704))));
	rAX = (uint16_t)alu_add(rAX, 0x2d, 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(-0xe), 0, 2, 0x38); }
	IC(6);
	if (cond(14))
		goto L_0545;
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe704))));
	rAX = (uint16_t)alu_add(rAX, 0x2d, 0, 2, 0x0);
	SET_BPW(-0xe, rAX);
	IC(5);
L_0545:;
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe706))));
	rAX = (uint16_t)alu_add(rAX, 0xffe2, 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(-0xc), 0, 2, 0x30); }
	IC(6);
	if (cond(13))
		goto L_0565;
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe706))));
	rAX = (uint16_t)alu_add(rAX, 0xffe2, 0, 2, 0x0);
	SET_BPW(-0xc, rAX);
	IC(5);
L_0565:;
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe706))));
	rAX = (uint16_t)alu_add(rAX, 0x14, 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(-0x10), 0, 2, 0x3f); }
	IC(6);
	if (cond(14))
		goto L_0585;
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe706))));
	rAX = (uint16_t)alu_add(rAX, 0x14, 0, 2, 0x3f);
	SET_BPW(-0x10, rAX);
	IC(5);
L_0585:;
	push16(0x1e);
	push16(0xaa);
	IC(3);
	CALLF_PTR(0xef04, 0x058e);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	CALLF(0x22f6, 0x0220, 0x0596);
	push16(0);
	a_[0] = 0x32;
	IC(3);
	GAME_STACK(1, 0x059f); rAX = game_random(a_[0]);
	rCX = a_[0];
	push16(rAX);
	IC(3);
	CALLF(0x4681, 0x0007, 0x05a6);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x4, 0x0);
	IC(3);
	goto L_0688;
L_05b1:;
	rBX = BPW(-0x4);
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xd580)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_05c2;
	IC(1);
	goto L_0685;
L_05c2:;
	rBX = BPW(-0x4);
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd578)))));
	rBX = BPW(-0x4);
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd576)))));
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe706)))));
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe704)))));
	IC(13);
	CALLF(0x3d80, 0x002b, 0x05ef);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x2e), 1);
	IC(5);
	CALLF(0x0110, 0x0fc8, 0x0600);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x1e), 1);
	(void)alu_sub(BPW(-0x2), 0xf, 0, 2, 0x38);
	IC(5);
	if (cond(14))
		goto L_064b;
	x87_fld_m64(SSA(rBP - 0x1e));
	x87_op_m32(X87_COMP, DSA(0x5682));
	x87_fstsw_m(SSA(rBP - 0x16));
	rAX = BPW(-0x16);
	exec_sahf();
	IC(7);
	if (cond(3))
		goto L_0649;
	push16(0x1);
	x87_fld_m32(DSA(0x5686));
	x87_op_m64(X87_SUB, SSA(rBP - 0x1e));
	IC(4);
	GAME_STACK_PUSHED(0x0634); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x3f);
	push16(sDS);
	push16(rAX);
	IC(7);
	CALLF(0x3a22, 0x04b2, 0x0646);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_0649:;
	IC(1);
	goto L_0685;
L_064b:;
	x87_fld_m64(SSA(rBP - 0x1e));
	x87_op_m32(X87_COMP, DSA(0x568a));
	x87_fstsw_m(SSA(rBP - 0x16));
	rAX = BPW(-0x16);
	exec_sahf();
	IC(7);
	if (cond(3))
		goto L_0685;
	push16(0x1);
	x87_fld_m32(DSA(0x568e));
	x87_op_m64(X87_SUB, SSA(rBP - 0x1e));
	IC(4);
	GAME_STACK_PUSHED(0x0670); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x3f);
	push16(sDS);
	push16(rAX);
	IC(7);
	CALLF(0x3a22, 0x04b2, 0x0682);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_0685:;
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(1);
L_0688:;
	rAX = BPW(-0x4);
	{ (void)alu_sub(rAX, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x30); }
	IC(3);
	if (cond(13))
		goto L_0694;
	IC(1);
	LOOP(0x05b1);
	goto L_05b1;
L_0694:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0695:;
	{ (void)alu_sub(rSI, DGW(0xe9b8), 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_069e;
	IC(1);
	LOOP(0x04eb);
	goto L_04eb;
L_069e:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_06cf;
L_06a2:;
	push16(0x1e);
	push16(0xaa);
	IC(3);
	CALLF_PTR(0xef04, 0x06ab);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(0x5);
	IC(3);
	CALLF(0x0110, 0x9af6, 0x06b5);
	rCX = pop16();
	IC(2);
	CALLF(0x22f6, 0x0220, 0x06bb);
	push16(0);
	a_[0] = 0x32;
	IC(3);
	GAME_STACK(1, 0x06c4); rAX = game_random(a_[0]);
	rCX = a_[0];
	push16(rAX);
	IC(3);
	CALLF(0x4681, 0x0007, 0x06cb);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_06cf:;
	{ (void)alu_sub(rSI, 0x32, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x06a2);
		goto L_06a2;
	}
	rAX = BPW(-0xc);
	SET_BPW(-0x4, rAX);
	IC(3);
	goto L_0736;
L_06dc:;
	rSI = BPW(-0xa);
	IC(2);
	goto L_072e;
L_06e1:;
	rDI = rSI;
	{ (void)alu_sub(rDI, DGW(0xef42), 0, 2, 0x30); }
	IC(3);
	if (cond(13))
		goto L_06f9;
	rAX = DGW(0xef42);
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rDX = DGW(0xef3c);
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x3f);
	rDI = rDX;
	IC(7);
	goto L_070c;
L_06f9:;
	{ (void)alu_sub(rDI, DGW(0xef3c), 0, 2, 0x3f); }
	IC(2);
	if (cond(14))
		goto L_070c;
	rAX = rDI;
	rAX = (uint16_t)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xef42), 0, 2, 0x1);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	rDI = rAX;
	IC(5);
L_070c:;
	push16(BPW(-0x4));
	push16(rSI);
	IC(3);
	CALLF_PTR(0xeef8, 0x0714);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x6, rAX);
	(void)alu_sub(BPW(-0x6), 0xaa, 0, 2, 0x3f);
	IC(4);
	if (cond(12))
		goto L_072d;
	push16(BPW(-0x4));
	push16(rSI);
	IC(3);
	CALLF(0x33d2, 0x1519, 0x072a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_072d:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_072e:;
	{ (void)alu_sub(rSI, BPW(-0xe), 0, 2, 0x38); }
	IC(2);
	if (cond(14)) {
		LOOP(0x06e1);
		goto L_06e1;
	}
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(1);
L_0736:;
	rAX = BPW(-0x4);
	{ (void)alu_sub(rAX, BPW(-0x10), 0, 2, 0x3f); }
	IC(3);
	if (cond(14)) {
		LOOP(0x06dc);
		goto L_06dc;
	}
	push16(BPW(-0xe));
	push16(BPW(-0xa));
	IC(3);
	CALLF(0x173c, 0x0104, 0x0749);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	CALLF(0x173c, 0x0238, 0x0751);
	IC(1);
	goto L_0753;
L_0753:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 27f6:0757: a fx_27f6 routine (no calls) */
int rw_fx_27f6_0757(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0765);
	rAX = DGW(0xe9ba);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 27f6:076c: a fx_27f6 routine (calls through a pointer) */
int rw_fx_27f6_076c(void)
{
	enter(0x4);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x077d);
	rAX = BPW(0x8);
	{ (void)alu_sub(rAX, DGW(0xef38), 0, 2, 0x31); }
	IC(3);
	if (cond(13))
		goto L_07a7;
	rAX = BPW(0x8);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	push16(rAX);
	push16(BPW(0x6));
	IC(5);
	CALLF_PTR(0xeef8, 0x0792);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDI = rAX;
	{ (void)alu_sub(rDI, DGW(0xe702), 0, 2, 0x8); }
	IC(4);
	if (cond(4))
		goto L_07a7;
	{ (void)alu_sub(rDI, 0x69, 0, 2, 0x30); }
	IC(2);
	if (cond(12))
		goto L_07a7;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_085d;
L_07a7:;
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rSI = rAX;
	(void)alu_sub(DGW(0x510e), 0x0, 0, 2, 0x3f);
	IC(5);
	if (cond(4))
		goto L_07be;
	{ (void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_07be;
	rSI = DGW(0xef3c);
	IC(1);
L_07be:;
	push16(BPW(0x8));
	push16(rSI);
	IC(3);
	CALLF_PTR(0xeef8, 0x07c6);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDI = rAX;
	{ (void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x30); }
	IC(4);
	if (cond(12))
		goto L_07e1;
	{ (void)alu_sub(rDI, DGW(0xe702), 0, 2, 0x8); }
	IC(2);
	if (cond(4))
		goto L_07e1;
	{ (void)alu_sub(rDI, 0x69, 0, 2, 0x30); }
	IC(2);
	if (cond(12))
		goto L_07e1;
	rAX = 0x1;
	IC(2);
	goto L_07e3;
L_07e1:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_07e3:;
	SET_BPW(-0x2, rAX);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rSI = rAX;
	(void)alu_sub(DGW(0x510e), 0x0, 0, 2, 0x3f);
	IC(6);
	if (cond(4))
		goto L_07fd;
	{ (void)alu_sub(rSI, DGW(0xef3c), 0, 2, 0x3f); }
	IC(2);
	if (cond(14))
		goto L_07fd;
	rSI = DGW(0xef42);
	IC(1);
L_07fd:;
	push16(BPW(0x8));
	push16(rSI);
	IC(3);
	CALLF_PTR(0xeef8, 0x0805);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDI = rAX;
	{ (void)alu_sub(rSI, DGW(0xef3c), 0, 2, 0x38); }
	IC(4);
	if (cond(15))
		goto L_0820;
	{ (void)alu_sub(rDI, DGW(0xe702), 0, 2, 0x8); }
	IC(2);
	if (cond(4))
		goto L_0820;
	{ (void)alu_sub(rDI, 0x69, 0, 2, 0x30); }
	IC(2);
	if (cond(12))
		goto L_0820;
	rAX = 0x1;
	IC(2);
	goto L_0822;
L_0820:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_0822:;
	SET_BPW(-0x4, rAX);
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_0842;
	(void)alu_sub(BPW(-0x4), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_0842;
	(void)alu_sub(DGW(DG_WIND), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(15))
		goto L_083d;
	rAX = 0xffff;
	IC(2);
	goto L_0840;
L_083d:;
	rAX = 0x1;
	IC(1);
L_0840:;
	IC(1);
	goto L_085d;
L_0842:;
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_084d;
	rAX = 0xffff;
	IC(2);
	goto L_085d;
L_084d:;
	(void)alu_sub(BPW(-0x4), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0858;
	rAX = 0x1;
	IC(2);
	goto L_085d;
L_0858:;
	rAX = 0x2;
	IC(2);
	goto L_085d;
L_085d:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 27f6:0861: a fx_27f6 routine (no calls) */
int rw_fx_27f6_0861(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	rDX = BPW(0x6);
	rCX = BPW(0x8);
	STACK_CHECK(7, 0x0876);
	rBX = rCX;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe756))));
	rBX = rDX;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, rd16(LIN(sDS, (uint16_t)(rBX + 0xe756))), 0, 2, 0x0);
	rSI = rAX;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x3f);
	IC(9);
	if (cond(5))
		goto L_08a2;
	rBX = rDX;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe754))));
	rBX = rCX;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, rd16(LIN(sDS, (uint16_t)(rBX + 0xe754))), 0, 2, 0x3f);
	IC(7);
	goto L_08a4;
L_08a2:;
	rAX = rSI;
	IC(1);
L_08a4:;
	IC(1);
	goto L_08a6;
L_08a6:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* ---- 2880 (options): the Play Options dialog ---- */

/* 2880:0009: a options routine (calls gfx_save_000d, gfx_util_000b, gfx_state_028f, text_0684, key_check, mouse_0533 and more; calls through a pointer) */
int rw_options_0009(void)
{
	enter(0x14);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x001a);
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd556);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(7);
	if (cond(5))
		goto L_0045;
	push16(DGW(0x1242));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(6);
	CALL_OWN(0x041d, 0x003f);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(2);
	goto L_02c9;
L_0045:;
	push16(0xa5);
	push16(0xf0);
	push16(0x64);
	push16(0x64);
	IC(5);
	CALLF(0x3fe0, 0x000d, 0x0054);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	push16(DGW(0xef28));
	push16(0x41);
	push16(0x8c);
	push16(0x64);
	push16(0x64);
	IC(9);
	CALLF(0x3ebb, 0x000b, 0x006f);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(DGW(0xef22));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x007b);
	rCX = pop16();
	push16(DGW(0x236e));
	push16(DGW(0x236c));
	push16(0x69);
	push16(0x6a);
	IC(6);
	CALLF(0x4699, 0x0684, 0x008d);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd556);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	SET_BPW(-0xc, rAX);
	(void)alu_sub(BPW(-0xc), 0xa, 0, 2, 0x38);
	IC(10);
	if (cond(14))
		goto L_00b1;
	SET_BPW(-0xc, 0xa);
	IC(1);
L_00b1:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0119;
L_00b5:;
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0xa, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x73, 0, 2, 0x0);
	SET_BPW(-0xe, rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0xa, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x69, 0, 2, 0x3f);
	SET_BPW(-0x10, rAX);
	push16(DGW(0x6e2a));
	push16(0x76);
	push16(BPW(-0xe));
	push16(BPW(-0x10));
	IC(13);
	CALLF_PTR(0xef0c, 0x00db);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	push16(0x80);
	push16(0x76);
	push16(BPW(-0x10));
	IC(6);
	CALLF_PTR(0xef10, 0x00ee);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	push16(0x80);
	push16(BPW(-0xe));
	push16(BPW(-0x10));
	IC(6);
	CALLF_PTR(0xef0c, 0x0102);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	push16(0x80);
	push16(0x76);
	push16(BPW(-0xe));
	IC(6);
	CALLF_PTR(0xef10, 0x0115);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_0119:;
	{ (void)alu_sub(rSI, BPW(-0xc), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x00b5);
		goto L_00b5;
	}
	push16(DGW(0xef28));
	push16(0x14);
	push16(0x32);
	push16(0x87);
	push16(0x7d);
	IC(6);
	CALLF(0x3ebb, 0x000b, 0x0130);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(DGW(0xef22));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x013c);
	rCX = pop16();
	push16(DGW(0x2372));
	push16(DGW(0x2370));
	push16(0x8c);
	push16(0x83);
	IC(6);
	CALLF(0x4699, 0x0684, 0x0150);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_0155;
L_0155:;
	IC(1);
	CALLF(0x22f6, 0x0220, 0x015a);
	{ (void)alu_sub(rAX, 0x80, 0, 2, 0x3f); }
	IC(2);
	if (cond(5)) {
		LOOP(0x0155);
		goto L_0155;
	}
	IC(1);
	goto L_0161;
L_0161:;
	push16(0);
	push16(0);
	push16(0);
	push16(0);
	IC(5);
	CALLF(0x45f7, 0x0533, 0x016e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x0161);
		goto L_0161;
	}
	IC(1);
	CALLF(0x45f7, 0x0147, 0x017a);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x3f);
	IC(1);
L_017c:;
	IC(1);
	CALLF(0x45f7, 0x0213, 0x0181);
	IC(1);
	CALLF(0x22f6, 0x0220, 0x0186);
	SET_BPW(-0xa, rAX);
	(void)alu_sub(BPW(-0xa), 0x80, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_01f9;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	IC(7);
	CALLF(0x45f7, 0x0533, 0x019f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_01f9;
	(void)alu_sub(BPW(-0x6), 0x69, 0, 2, 0x38);
	IC(2);
	if (cond(14))
		goto L_01d9;
	rAX = BPW(-0xc);
	rAX = (uint16_t)alu_imul(rAX, 0xa, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x69, 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(-0x6), 0, 2, 0x38); }
	IC(5);
	if (cond(14))
		goto L_01d9;
	(void)alu_sub(BPW(-0x8), 0x76, 0, 2, 0x38);
	IC(2);
	if (cond(14))
		goto L_01d9;
	(void)alu_sub(BPW(-0x8), 0x80, 0, 2, 0x30);
	IC(2);
	if (cond(13))
		goto L_01d9;
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_add(rAX, 0xff97, 0, 2, 0x0);
	rBX = 0xa;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(4); BAIL_RW(0x01d1); }
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x0);
	SET_BPW(-0xa, rAX);
	IC(7);
L_01d9:;
	(void)alu_sub(BPW(-0x6), 0x7d, 0, 2, 0x38);
	IC(2);
	if (cond(14))
		goto L_01f9;
	(void)alu_sub(BPW(-0x6), 0xaf, 0, 2, 0x30);
	IC(2);
	if (cond(13))
		goto L_01f9;
	(void)alu_sub(BPW(-0x8), 0x87, 0, 2, 0x38);
	IC(2);
	if (cond(14))
		goto L_01f9;
	(void)alu_sub(BPW(-0x8), 0x9b, 0, 2, 0x30);
	IC(2);
	if (cond(13))
		goto L_01f9;
	SET_BPW(-0xa, 0x1c);
	IC(1);
L_01f9:;
	rAX = BPW(-0xa);
	SET_BPW(-0x12, rAX);
	rCX = 0xc;
	rBX = 0x2cd;
	IC(4);
L_0205:;
	rAX = (uint16_t)(rd16(LIN(sCS, rBX)));
	{ (void)alu_sub(rAX, BPW(-0x12), 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_0215;
	rBX = (uint16_t)alu_add(rBX, 0x2, 0, 2, 0x3f);
	IC(2);
	if (--rCX != 0) {
		LOOP(0x0205);
		goto L_0205;
	}
	IC(1);
	goto L_02c6;
L_0215:;
	IC(1);
	{ uint16_t t = rd16(LIN(sCS, (uint16_t)(rBX + 0x18)));
	return jump_any(0x2880, t); }
L_02c6:;
	IC(1);
	LOOP(0x017c);
	goto L_017c;
L_02c9:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 2880:02fd: a options routine (calls through a pointer) */
int rw_options_02fd(void)
{
	enter(0x2);
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(7, 0x0314);
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF_PTR(0xeef8, 0x031a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	rAX = BPW(-0x2);
	rBX = 0x8;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(5); BAIL_RW(0x0327); }
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rDX = sDS;
	rAX = (uint16_t)alu_add(rAX, 0xd568, 0, 2, 0x0);
	{ (void)alu_sub(rDX, DGW(0x5184), 0, 2, 0x8); }
	IC(11);
	if (cond(5))
		goto L_033e;
	{ (void)alu_sub(rAX, DGW(DG_CUR_TANK), 0, 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_0355;
L_033e:;
	(void)alu_sub(BPW(-0x2), 0x50, 0, 2, 0x30);
	IC(2);
	if (cond(12))
		goto L_034f;
	(void)alu_sub(BPW(-0x2), 0x68, 0, 2, 0x38);
	IC(2);
	if (cond(15))
		goto L_034f;
	rAX = 0x1;
	IC(2);
	goto L_0351;
L_034f:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_0351:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0357;
L_0355:;
	IC(1);
	goto L_0381;
L_0357:;
	rAX = rSI;
	rAX = (uint16_t)alu_sub(rAX, DGW(0xe9bc), 0, 2, 0x0);
	les_bx_ds(0x5104);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_sub(rAX, DGW(0xe9be), 0, 2, 0x0);
	alu_mul1(1, DGW(0xe51e), 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAH = (uint8_t)(0x0);
	rAX = (uint16_t)alu_add(rAX, 0xc8, 0, 2, 0x3f);
	push16(rAX);
	push16(rDI);
	push16(rSI);
	IC(15);
	CALLF_PTR(0xeef4, 0x037e);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(1);
L_0381:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 2880:03eb: a options routine (calls sky_point; calls through a pointer) */
int rw_options_03eb(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(8, 0x0401);
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF_PTR(0xeef8, 0x0407);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0xc8, 0, 2, 0x3f); }
	IC(3);
	if (cond(2))
		goto L_0419;
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF(0x33d2, 0x1519, 0x0416);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_0419:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 2880:041d: a options routine (calls snd_00ae, coord_00a1, crt_a281, fx_07f6, key_check, crt_9af6 and more; floating point; calls through a pointer) */
int rw_options_041d(void)
{
	enter(0x12);
	push16(rSI);
	push16(rDI);
	rDI = BPW(0xa);
	STACK_CHECK(6, 0x0431);
	SET_BPW(-0x6, 0x0);
	{ (void)alu_sub(rDI, DGW(0x12aa), 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_0440;
	rDI = DGW(0x12aa);
	IC(1);
L_0440:;
	IC(1);
	CALLF(0x3e2e, 0x00ae, 0x0445);
	push16(sDS);
	push16(0xe9be);
	push16(sDS);
	push16(0xe9bc);
	rAX = rDI;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(13);
	CALLF(0x3edc, 0x00a1, 0x0462);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x0);
	rSI = 0x1;
	IC(3);
	goto L_04c8;
L_046a:;
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_048a;
	rAX = rSI;
	rBX = 0x2;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(3); BAIL_RW(0x0477); }
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(rDX), 2, 0x3f);
	IC(6);
	if (cond(4))
		goto L_0481;
	push16(0x64);
	IC(2);
	goto L_0484;
L_0481:;
	push16(0xc8);
	IC(1);
L_0484:;
	IC(1);
	CALLF(0x0110, 0xa281, 0x0489);
	rCX = pop16();
	IC(1);
L_048a:;
	rAX = DGW(0x5104);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0x5106)), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_049b;
	push16(0x2880);
	push16(0x2fd);
	IC(3);
	goto L_04a1;
L_049b:;
	push16(0x2880);
	push16(0x385);
	IC(2);
L_04a1:;
	push16(0xef);
	push16(0xc8);
	push16(rSI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(6);
	CALLF(0x3d80, 0x07f6, 0x04b3);
	rSP = (uint16_t)alu_add(rSP, 0xe, 0, 2, 0x3f);
	push16(0x28);
	push16(0xc8);
	IC(4);
	CALLF_PTR(0xef04, 0x04bf);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	CALLF(0x22f6, 0x0220, 0x04c7);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_04c8:;
	{ (void)alu_sub(rSI, rDI, 0, 2, 0x38); }
	IC(2);
	if (cond(14)) {
		LOOP(0x046a);
		goto L_046a;
	}
	rSI = 0x1;
	IC(2);
	goto L_051c;
L_04d1:;
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0502;
	rAX = rSI;
	rBX = 0xa;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(3); BAIL_RW(0x04de); }
	{ (void)alu_sub(rDX, 0x5, 0, 2, 0x3f); }
	IC(6);
	if (cond(5))
		goto L_04ed;
	push16(0x64);
	IC(2);
	CALLF(0x0110, 0xa281, 0x04ec);
	rCX = pop16();
	IC(1);
L_04ed:;
	rAX = rSI;
	rBX = 0xa;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(3); BAIL_RW(0x04f3); }
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(rDX), 2, 0x3f);
	IC(6);
	if (cond(5))
		goto L_0502;
	push16(0xc8);
	IC(2);
	CALLF(0x0110, 0xa281, 0x0501);
	rCX = pop16();
	IC(1);
L_0502:;
	push16(0x28);
	push16(0xc8);
	IC(3);
	CALLF_PTR(0xef04, 0x050b);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(0x5);
	IC(3);
	CALLF(0x0110, 0x9af6, 0x0515);
	rCX = pop16();
	IC(2);
	CALLF(0x22f6, 0x0220, 0x051b);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_051c:;
	{ (void)alu_sub(rSI, 0x82, 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x04d1);
		goto L_04d1;
	}
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_052e;
	IC(1);
	CALLF(0x4681, 0x0168, 0x052e);
L_052e:;
	rSI = 0xc8;
	IC(2);
	goto L_054b;
L_0533:;
	push16(0x1f);
	push16(0x9);
	push16(0x9);
	push16(rSI);
	IC(5);
	CALLF(0x467b, 0x0005, 0x053f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0xa);
	IC(3);
	CALLF(0x0110, 0x9af6, 0x0549);
	rCX = pop16();
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_054b:;
	{ (void)alu_sub(rSI, 0xf2, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0533);
		goto L_0533;
	}
	push16(0x2880);
	push16(0x3eb);
	push16(rDI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(6);
	CALLF(0x3d80, 0x09ca, 0x0563);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	IC(2);
	goto L_060c;
L_0569:;
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	{ (void)alu_sub(rDX, DGW(0x5184), 0, 2, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_057e;
	{ (void)alu_sub(rAX, DGW(DG_CUR_TANK), 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_057e;
	IC(1);
	goto L_060c;
L_057e:;
	les_bx(-0x4);
	push16(ESW(0x10));
	les_bx(-0x4);
	push16(ESW(0xe));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(7);
	CALLF(0x3d80, 0x002b, 0x0597);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x1e), 1);
	IC(5);
	CALLF(0x0110, 0x0fc8, 0x05a8);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x20);
	x87_fst_m64(SSA(rBP - 0xe), 1);
	SET_BPW(-0x10, rDI);
	x87_fild_m16(SSA(rBP - 0x10));
	x87_op_m64(X87_COMP, SSA(rBP - 0xe));
	x87_fstsw_m(SSA(rBP - 0x10));
	rAX = BPW(-0x10);
	exec_sahf();
	IC(11);
	if (cond(6))
		goto L_060c;
	SET_BPW(-0x10, rDI);
	x87_fild_m16(SSA(rBP - 0x10));
	x87_op_m64(X87_SUB, SSA(rBP - 0xe));
	x87_op_m32(X87_MUL, DSA(0x5692));
	SET_BPW(-0x10, rDI);
	x87_fild_m16(SSA(rBP - 0x10));
	x87_reg(6, 0xf9);
	IC(8);
	GAME_STACK_PUSHED(0x05e7); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	SET_BPW(-0x12, rAX);
	{ uint32_t A = SSA(rBP - 0x12); uint32_t r = alu_add(rds16(A), 0x50, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	(void)alu_sub(BPW(-0x12), 0x64, 0, 2, 0x3f);
	IC(4);
	if (cond(14))
		goto L_05f9;
	SET_BPW(-0x12, 0x6e);
	IC(1);
L_05f9:;
	push16(0x1);
	push16(BPW(-0x12));
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(5);
	CALLF(0x3a22, 0x04b2, 0x0609);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(1);
L_060c:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	IC(7);
	CALLF(0x2b26, 0x1648, 0x061b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0625;
	IC(1);
	LOOP(0x0569);
	goto L_0569;
L_0625:;
	IC(1);
	goto L_0627;
L_0627:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* ---- 3086 (fx_3086): effect, floating point ---- */

/* 3086:000d: a fx_3086 routine (calls ftol, tank_0ad4, gfx_467b_0005, speaker_0007, sfx_0078, sfx_0104 and more; floating point) */
int rw_fx_3086_000d(void)
{
	enter(0x8);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x001e);
	rBX = DGW(0xe344);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	rBX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x120e))));
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x60f8))));
	SET_BPW(-0x8, rAX);
	x87_fild_m16(SSA(rBP - 0x8));
	x87_op_m64(X87_MUL, DSA(0x50da));
	IC(9);
	GAME_STACK_PUSHED(0x0040); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	SET_BPW(-0x4, rAX);
	rBX = DGW(0xe344);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	rBX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x120e))));
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x60fc))));
	SET_BPW(-0x6, rAX);
	SET_DGW(0xec50, 0x3e8);
	SET_DGW(0xec52, 0x0);
	IC(10);
	CALLF(0x3a22, 0x0ad4, 0x0068);
	rDI = rAX;
	rAX = rDI;
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x6), 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	rDI = (uint16_t)alu_add(rDI, BPW(-0x6), 0, 2, 0x3f);
	push16(0xf);
	push16(0xf);
	push16(0x28);
	push16(0xfe);
	IC(10);
	CALLF(0x467b, 0x0005, 0x0083);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = 0x1;
	IC(3);
	goto L_00b2;
L_008b:;
	push16(0x1);
	push16(rSI);
	push16(rDI);
	push16(BPW(-0x2));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(9);
	CALL_OWN(0x01c1, 0x009d);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x1e);
	push16(0xa);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x3e8, 2, 0x21);
	push16(rAX);
	IC(6);
	CALLF(0x4681, 0x0007, 0x00ae);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_00b2:;
	{ (void)alu_sub(rSI, BPW(-0x4), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x008b);
		goto L_008b;
	}
	rSI = 0x1;
	IC(2);
	goto L_00e6;
L_00bc:;
	push16(0);
	push16(rSI);
	push16(rDI);
	push16(BPW(-0x2));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(9);
	CALL_OWN(0x01c1, 0x00ce);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	push16(0xa);
	rAX = 0xa;
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x1e);
	rAX = (uint16_t)alu_imul(rAX, 0x3e8, 2, 0x21);
	push16(rAX);
	IC(7);
	CALLF(0x4681, 0x0007, 0x00e2);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_00e6:;
	{ (void)alu_sub(rSI, BPW(-0x4), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x00bc);
		goto L_00bc;
	}
	push16(0x10);
	les_bx_ds(DG_CUR_TANK);
	push16(ESW(0xe));
	IC(4);
	CALLF(0x173c, 0x0078, 0x00fa);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(DGW(0xec52));
	push16(DGW(0xec50));
	IC(4);
	CALLF(0x173c, 0x0104, 0x010a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(5);
	return retf();
}

/* 3086:0111: a fx_3086 routine (calls sky_point; calls through a pointer) */
int rw_fx_3086_0111(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(8, 0x0127);
	{ (void)alu_sub(rDI, DGW(0xef40), 0, 2, 0x3f); }
	IC(2);
	if (cond(12))
		goto L_0133;
	{ (void)alu_sub(rDI, DGW(0xef38), 0, 2, 0x3f); }
	IC(2);
	if (cond(14))
		goto L_0136;
L_0133:;
	IC(1);
	goto L_01b8;
L_0136:;
	{ (void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x30); }
	IC(2);
	if (cond(12))
		goto L_0142;
	{ (void)alu_sub(rSI, DGW(0xef3c), 0, 2, 0x38); }
	IC(2);
	if (cond(14))
		goto L_016e;
L_0142:;
	(void)alu_sub(DGW(0x510e), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_014b;
	IC(1);
	goto L_01b8;
L_014b:;
	{ (void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_0161;
	rAX = DGW(0xef42);
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rDX = DGW(0xef3c);
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x0);
	rSI = rDX;
	IC(7);
	goto L_016e;
L_0161:;
	rAX = rSI;
	rAX = (uint16_t)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xef42), 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rSI = rAX;
	IC(5);
L_016e:;
	(void)alu_sub(DGW(0xec4c), 0xffff, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0184;
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF_PTR(0xeef8, 0x017b);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, DGW(0xec4c), 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_01b8;
L_0184:;
	(void)alu_sub(DGW(0xec4e), 0x78, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0197;
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF(0x33d2, 0x1519, 0x0192);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_01a4;
L_0197:;
	push16(DGW(0xec4e));
	push16(rDI);
	push16(rSI);
	IC(4);
	CALLF_PTR(0xeef4, 0x01a1);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_01a4:;
	{ (void)alu_sub(rSI, DGW(0xec50), 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_01ae;
	SET_DGW(0xec50, rSI);
	IC(1);
L_01ae:;
	{ (void)alu_sub(rSI, DGW(0xec52), 0, 2, 0x3f); }
	IC(2);
	if (cond(14))
		goto L_01b8;
	SET_DGW(0xec52, rSI);
	IC(1);
L_01b8:;
	rAX = 0x1;
	IC(2);
	goto L_01bd;
L_01bd:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 3086:01c1: a fx_3086 routine (calls sin, ftol, cos, coord_00a1, path_follow; floating point) */
int rw_fx_3086_01c1(void)
{
	enter(0x1a);
	push16(rSI);
	push16(rDI);
	rDI = BPW(0x6);
	rSI = BPW(0xe);
	STACK_CHECK(7, 0x01d8);
	rAX = BPW(0xa);
	SET_BPW(-0x1a, rAX);
	x87_fild_m16(SSA(rBP - 0x1a));
	x87_op_m64(X87_MUL, DSA(0x6100));
	x87_fst_m64(SSA(rBP - 0x8), 1);
	rAX = BPW(0xc);
	SET_BPW(-0x1a, rAX);
	x87_fild_m16(SSA(rBP - 0x1a));
	x87_op_m64(X87_MUL, DSA(0x6100));
	x87_fst_m64(SSA(rBP - 0x10), 1);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffec));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffee));
	push16(rAX);
	x87_fld_m64(SSA(rBP - 0x8));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x2e), 1);
	IC(23);
	CALLF(0x0110, 0x1204, 0x021e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = rSI;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x3f);
	SET_BPW(-0x1a, rAX);
	x87_fild_m16(SSA(rBP - 0x1a));
	x87_reg(6, 0xc9);
	IC(7);
	GAME_STACK_PUSHED(0x0234); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	x87_fld_m64(SSA(rBP - 0x8));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x30), 1);
	IC(6);
	CALLF(0x0110, 0x13d1, 0x0247);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	SET_BPW(-0x1a, rSI);
	x87_fild_m16(SSA(rBP - 0x1a));
	x87_reg(6, 0xc9);
	IC(5);
	GAME_STACK_PUSHED(0x0259); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	push16(BPW(0x8));
	push16(rDI);
	IC(4);
	CALLF(0x3edc, 0x00a1, 0x0263);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x0);
	(void)alu_sub(BPW(0x10), 0x0, 0, 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_027a;
	SET_DGW(0xec4c, 0xffff);
	SET_DGW(0xec4e, 0xfe);
	IC(3);
	goto L_0286;
L_027a:;
	SET_DGW(0xec4c, 0xfe);
	SET_DGW(0xec4e, 0x78);
	IC(2);
L_0286:;
	IC(1);
	goto L_0322;
L_0289:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe8));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffea));
	push16(rAX);
	x87_fld_m64(SSA(rBP - 0x8));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x2e), 1);
	IC(11);
	CALLF(0x0110, 0x1204, 0x02a5);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = rSI;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x3f);
	SET_BPW(-0x1a, rAX);
	x87_fild_m16(SSA(rBP - 0x1a));
	x87_reg(6, 0xc9);
	IC(7);
	GAME_STACK_PUSHED(0x02bb); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	x87_fld_m64(SSA(rBP - 0x8));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x30), 1);
	IC(6);
	CALLF(0x0110, 0x13d1, 0x02ce);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	SET_BPW(-0x1a, rSI);
	x87_fild_m16(SSA(rBP - 0x1a));
	x87_reg(6, 0xc9);
	IC(5);
	GAME_STACK_PUSHED(0x02e0); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	push16(BPW(0x8));
	push16(rDI);
	IC(4);
	CALLF(0x3edc, 0x00a1, 0x02ea);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(0x3086);
	push16(0x111);
	push16(BPW(-0x18));
	push16(BPW(-0x16));
	push16(BPW(-0x14));
	push16(BPW(-0x12));
	IC(8);
	CALLF(0x182b, 0x0733, 0x0304);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rAX = BPW(-0x16);
	SET_BPW(-0x12, rAX);
	rAX = BPW(-0x18);
	SET_BPW(-0x14, rAX);
	x87_fld_m64(DSA(0x6108));
	x87_op_m64(X87_ADD, SSA(rBP - 0x8));
	x87_fst_m64(SSA(rBP - 0x8), 1);
	IC(9);
L_0322:;
	x87_fld_m64(SSA(rBP - 0x8));
	x87_op_m64(X87_COMP, SSA(rBP - 0x10));
	x87_fstsw_m(SSA(rBP - 0x1a));
	rAX = BPW(-0x1a);
	exec_sahf();
	IC(7);
	if (cond(3))
		goto L_0339;
	IC(1);
	LOOP(0x0289);
	goto L_0289;
L_0339:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe8));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffea));
	push16(rAX);
	x87_fld_m64(SSA(rBP - 0x10));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x2e), 1);
	IC(11);
	CALLF(0x0110, 0x1204, 0x0355);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = rSI;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x3f);
	SET_BPW(-0x1a, rAX);
	x87_fild_m16(SSA(rBP - 0x1a));
	x87_reg(6, 0xc9);
	IC(7);
	GAME_STACK_PUSHED(0x036b); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	x87_fld_m64(SSA(rBP - 0x10));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x30), 1);
	IC(6);
	CALLF(0x0110, 0x13d1, 0x037e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	SET_BPW(-0x1a, rSI);
	x87_fild_m16(SSA(rBP - 0x1a));
	x87_reg(6, 0xc9);
	IC(5);
	GAME_STACK_PUSHED(0x0390); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	push16(BPW(0x8));
	push16(rDI);
	IC(4);
	CALLF(0x3edc, 0x00a1, 0x039a);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(0x3086);
	push16(0x111);
	push16(BPW(-0x18));
	push16(BPW(-0x16));
	push16(BPW(-0x14));
	push16(BPW(-0x12));
	IC(8);
	CALLF(0x182b, 0x0733, 0x03b4);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	IC(2);
	goto L_03b9;
L_03b9:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 3086:03bd: a fx_3086 routine (calls gfx_467b_0005, speaker_0007, sfx_0104, 01c1) */
int rw_fx_3086_03bd(void)
{
	enter(0x2);
	push16(rSI);
	push16(rDI);
	rDI = BPW(0x6);
	STACK_CHECK(6, 0x03d1);
	rBX = DGW(0xe344);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x21);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x120e))));
	SET_BPW(-0x2, rAX);
	SET_DGW(0xec50, 0x3e8);
	SET_DGW(0xec52, 0x0);
	push16(0xf);
	push16(0xf);
	push16(0x28);
	push16(0xfe);
	IC(11);
	CALLF(0x467b, 0x0005, 0x03f9);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = 0x1;
	IC(3);
	goto L_0426;
L_0401:;
	push16(0x1);
	push16(rSI);
	push16(0x168);
	push16(0);
	push16(BPW(0x8));
	push16(rDI);
	IC(8);
	CALL_OWN(0x01c1, 0x0411);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x1e);
	push16(0xa);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x3e8, 2, 0x21);
	push16(rAX);
	IC(6);
	CALLF(0x4681, 0x0007, 0x0422);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_0426:;
	{ (void)alu_sub(rSI, BPW(-0x2), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0401);
		goto L_0401;
	}
	rSI = 0x1;
	IC(2);
	goto L_0458;
L_0430:;
	push16(0);
	push16(rSI);
	push16(0x168);
	push16(0);
	push16(BPW(0x8));
	push16(rDI);
	IC(8);
	CALL_OWN(0x01c1, 0x0440);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	push16(0xa);
	rAX = 0xa;
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x1e);
	rAX = (uint16_t)alu_imul(rAX, 0x3e8, 2, 0x21);
	push16(rAX);
	IC(7);
	CALLF(0x4681, 0x0007, 0x0454);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_0458:;
	{ (void)alu_sub(rSI, BPW(-0x2), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0430);
		goto L_0430;
	}
	push16(DGW(0xec52));
	push16(DGW(0xec50));
	IC(3);
	CALLF(0x173c, 0x0104, 0x046a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_046f;
L_046f:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* ---- 30cd (unused30cd): two functions reached only through a pointer, during play ---- */

/* 30cd:0003: a 30cd routine (calls snd_015a, player_0fe8, round_0763; floating point; calls through a pointer) */
int rw_fx30cd_0003(void)
{
	enter(0x14);
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	STACK_CHECK(6, 0x0017);
	{ (void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x3f); }
	IC(2);
	if (cond(12))
		goto L_0023;
	{ (void)alu_sub(rSI, DGW(0xef3c), 0, 2, 0x3f); }
	IC(2);
	if (cond(14))
		goto L_0026;
L_0023:;
	IC(1);
	goto L_0277;
L_0026:;
	rBX = DGW(0xe344);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x120e))));
	SET_BPW(-0x4, rAX);
	rAX = DGW(0xe1e4);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0xe1e6)), 2, 0x8);
	IC(7);
	if (cond(4))
		goto L_0073;
	(void)alu_sub(DGW(0xe1e8), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0073;
	push16(0x1);
	push16(BPW(-0x4));
	push16(BPW(0x8));
	push16(rSI);
	IC(5);
	CALLF(0x3e2e, 0x015a, 0x0052);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x1);
	les_bx_ds(0xe1e4);
	push16(ESW(0xa2));
	push16(DGW(0xe1e6));
	push16(DGW(0xe1e4));
	IC(7);
	CALLF(0x2b26, 0x0fe8, 0x006d);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_0277;
L_0073:;
	rSI = DGW(0xe346);
	rAX = DGW(0xe348);
	SET_BPW(0x8, rAX);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x3f);
	IC(5);
	if (cond(5))
		goto L_009b;
	(void)alu_sub(BPW(0x8), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_009b;
	push16(0x1);
	push16(BPW(-0x4));
	push16(BPW(0x8));
	push16(rSI);
	IC(5);
	CALLF(0x3e2e, 0x015a, 0x0095);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_0277;
L_009b:;
	push16(0xff);
	push16(BPW(0x8));
	push16(rSI);
	IC(4);
	CALLF_PTR(0xeef4, 0x00a6);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	x87_fld_m64(DSA(0xe4dc));
	x87_reg(1, 0xee);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0xa));
	rAX = BPW(-0xa);
	exec_sahf();
	IC(9);
	if (cond(3))
		goto L_00c7;
	SET_BPW(-0x2, 0x1);
	IC(2);
	goto L_00cc;
L_00c7:;
	SET_BPW(-0x2, 0xffff);
	IC(1);
L_00cc:;
	rAX = BPW(-0x2);
	SET_BPW(-0x6, rAX);
	SET_BPW(-0xc, 0x0);
	SET_BPW(-0xe, 0x0);
	SET_BPW(-0x10, 0x0);
	SET_BPW(-0x12, 0x0);
	rAX = BPW(0x8);
	SET_BPW(-0x14, rAX);
	IC(9);
	goto L_00f1;
L_00ee:;
	{ uint32_t A = SSA(rBP - 0x14); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(1);
L_00f1:;
	rAX = BPW(-0x14);
	{ (void)alu_sub(rAX, DGW(0xef38), 0, 2, 0x31); }
	IC(3);
	if (cond(13))
		goto L_010c;
	rAX = BPW(-0x14);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	push16(rAX);
	push16(rSI);
	IC(5);
	CALLF_PTR(0xeef8, 0x0104);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x69, 0, 2, 0x1); }
	IC(3);
	if (cond(3)) {
		LOOP(0x00ee);
		goto L_00ee;
	}
L_010c:;
	rAX = BPW(-0x14);
	{ (void)alu_sub(rAX, DGW(0xef38), 0, 2, 0x30); }
	IC(3);
	if (cond(12))
		goto L_0118;
	IC(1);
	goto L_01e5;
L_0118:;
	rDI = 0x1;
	IC(2);
	goto L_0154;
L_011d:;
	push16(BPW(-0x14));
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x3f);
	push16(rAX);
	IC(5);
	CALLF_PTR(0xeef8, 0x0129);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x69, 0, 2, 0x1); }
	IC(3);
	if (cond(3))
		goto L_0133;
	IC(1);
	goto L_015e;
L_0133:;
	rAX = BPW(-0x14);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x3f);
	push16(rAX);
	IC(7);
	CALLF_PTR(0xeef8, 0x0141);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x69, 0, 2, 0x9); }
	IC(3);
	if (cond(6))
		goto L_0150;
	SET_BPW(-0xe, 0x1);
	IC(2);
	goto L_015e;
L_0150:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x12); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(2);
L_0154:;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
	{ (void)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x38); }
	IC(4);
	if (cond(14)) {
		LOOP(0x011d);
		goto L_011d;
	}
L_015e:;
	rDI = 0xffff;
	IC(2);
	goto L_019a;
L_0163:;
	push16(BPW(-0x14));
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x3f);
	push16(rAX);
	IC(5);
	CALLF_PTR(0xeef8, 0x016f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x69, 0, 2, 0x1); }
	IC(3);
	if (cond(3))
		goto L_0179;
	IC(1);
	goto L_01a4;
L_0179:;
	rAX = BPW(-0x14);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x3f);
	push16(rAX);
	IC(7);
	CALLF_PTR(0xeef8, 0x0187);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x69, 0, 2, 0x9); }
	IC(3);
	if (cond(6))
		goto L_0196;
	SET_BPW(-0xc, 0x1);
	IC(2);
	goto L_01a4;
L_0196:;
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x10); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(2);
L_019a:;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
	{ (void)alu_sub(rAX, DGW(0xef42), 0, 2, 0x30); }
	IC(4);
	if (cond(13)) {
		LOOP(0x0163);
		goto L_0163;
	}
L_01a4:;
	(void)alu_sub(BPW(-0xc), 0x1, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_01b7;
	(void)alu_sub(BPW(-0xe), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_01b7;
	SET_BPW(-0x2, 0xffff);
	IC(2);
	goto L_01c8;
L_01b7:;
	(void)alu_sub(BPW(-0xc), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_01c8;
	(void)alu_sub(BPW(-0xe), 0x1, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_01c8;
	SET_BPW(-0x2, 0x1);
	IC(1);
L_01c8:;
	rAX = BPW(-0x10);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x12), 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x6, 0, 2, 0x38); }
	IC(4);
	if (cond(14))
		goto L_01e5;
	(void)alu_sub(BPW(-0x10), 0x2, 0, 2, 0x38);
	IC(2);
	if (cond(14))
		goto L_01e5;
	(void)alu_sub(BPW(-0x12), 0x2, 0, 2, 0x38);
	IC(2);
	if (cond(14))
		goto L_01e5;
	rAX = BPW(-0x6);
	SET_BPW(-0x2, rAX);
	IC(2);
L_01e5:;
	x87_fld_m32(DSA(0x6118));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x20), 1);
	x87_fld_m32(DSA(0x6118));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x28), 1);
	push16(BPW(0x8));
	push16(rSI);
	push16(0);
	push16(0);
	push16(0);
	push16(DGW(0xe344));
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(16);
	CALLF(0x1b5a, 0x0763, 0x021a);
	rSP = (uint16_t)alu_add(rSP, 0x20, 0, 2, 0x0);
	SET_BPW(-0x8, rAX);
	(void)alu_sub(BPW(-0x8), 0x0, 0, 2, 0x3f);
	IC(4);
	if (cond(12))
		goto L_0275;
	rAX = BPW(-0x8);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	SET_ESW(0x4e, 0x30cd);
	SET_ESW(0x4c, 0x27b);
	rAX = BPW(-0x8);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	SET_ESW(0x44, 0xff9c);
	rAX = BPW(-0x8);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	SET_ESW(0x46, 0xff9c);
	rAX = BPW(-0x8);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	rAX = BPW(-0x2);
	SET_ESW(0x66, rAX);
	IC(22);
L_0275:;
	IC(1);
	goto L_0277;
L_0277:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 30cd:027b: a 30cd routine (calls ftol, sky_point, round_2827, snd_015a, round_23f8, speaker_0007; floating point; calls through a pointer) */
int rw_fx30cd_027b(void)
{
	enter(0xa);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x028c);
	rBX = DGW(0xe344);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x120e))));
	SET_BPW(-0x8, rAX);
	rAX = DGW(0xe4da);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x1c)));
	IC(10);
	GAME_STACK_PUSHED(0x02b0); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	rDI = rAX;
	SET_BPW(-0x6, rAX);
	rAX = DGW(0xe4da);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x14)));
	IC(8);
	GAME_STACK_PUSHED(0x02cb); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	rSI = rAX;
	SET_BPW(-0x4, rAX);
	rAX = DGW(0xe4da);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = ESW(0x66);
	SET_BPW(-0x2, rAX);
	x87_fld_m64(DSA(0xceac));
	x87_op_m32(X87_MUL, DSA(0x611c));
	x87_op_m64(X87_ADD, DSA(0x6110));
	x87_fst_m64(DSA(0x6110), 1);
	IC(13);
	goto L_0497;
L_02fa:;
	{ (void)alu_sub(rDI, DGW(0xef38), 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_0315;
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	push16(rAX);
	push16(rSI);
	IC(4);
	CALLF_PTR(0xeef8, 0x0309);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x69, 0, 2, 0x1); }
	IC(3);
	if (cond(2))
		goto L_0315;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x3e);
	IC(2);
	goto L_046a;
L_0315:;
	rSI = (uint16_t)alu_add(rSI, BPW(-0x2), 0, 2, 0x0);
	{ (void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x30); }
	IC(3);
	if (cond(12))
		goto L_0327;
	{ (void)alu_sub(rSI, DGW(0xef3c), 0, 2, 0x3f); }
	IC(2);
	if (cond(15))
		goto L_0327;
	IC(1);
	goto L_042d;
L_0327:;
	(void)alu_sub(DGW(0x5154), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0357;
	rAX = BPW(-0x4);
	SET_DGW(0xe346, rAX);
	rAX = BPW(-0x6);
	SET_DGW(0xe348, rAX);
	push16(DGW(0xe348));
	push16(DGW(0xe346));
	IC(7);
	CALLF(0x33d2, 0x1519, 0x0347);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(DGW(0xe4da));
	IC(3);
	CALLF(0x1b5a, 0x2827, 0x0353);
	rCX = pop16();
	IC(2);
	goto L_04e7;
L_0357:;
	(void)alu_sub(DGW(0x5154), 0x5, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_039e;
	rAX = BPW(-0x4);
	SET_DGW(0xe346, rAX);
	rAX = BPW(-0x6);
	SET_DGW(0xe348, rAX);
	push16(DGW(0xe348));
	push16(DGW(0xe346));
	IC(7);
	CALLF(0x33d2, 0x1519, 0x0377);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(0x1);
	push16(BPW(-0x8));
	push16(rDI);
	push16(rSI);
	IC(6);
	CALLF(0x3e2e, 0x015a, 0x0386);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xe4da));
	IC(3);
	CALLF(0x1b5a, 0x2827, 0x0392);
	rCX = pop16();
	IC(2);
	CALLF(0x1b5a, 0x23f8, 0x0398);
	IC(1);
	goto L_04e7;
L_039e:;
	(void)alu_sub(DGW(0x5154), 0x1, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_0402;
	{ (void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_03b1;
	rSI = DGW(0xef3c);
	IC(2);
	goto L_03b5;
L_03b1:;
	rSI = DGW(0xef42);
	IC(1);
L_03b5:;
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF_PTR(0xeef8, 0x03bb);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x69, 0, 2, 0x3f); }
	IC(3);
	if (cond(3))
		goto L_0400;
	rAX = BPW(-0x4);
	SET_DGW(0xe346, rAX);
	rAX = BPW(-0x6);
	SET_DGW(0xe348, rAX);
	push16(DGW(0xe348));
	push16(DGW(0xe346));
	IC(7);
	CALLF(0x33d2, 0x1519, 0x03dc);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(0x1);
	push16(BPW(-0x8));
	push16(rDI);
	push16(rSI);
	IC(6);
	CALLF(0x3e2e, 0x015a, 0x03eb);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xe4da));
	IC(3);
	CALLF(0x1b5a, 0x2827, 0x03f7);
	rCX = pop16();
	IC(2);
	CALLF(0x1b5a, 0x23f8, 0x03fd);
	IC(1);
	goto L_04e7;
L_0400:;
	IC(1);
	goto L_042d;
L_0402:;
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	rSI = BPW(-0x4);
	rAX = DGW(0xe4da);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	rAX = BPW(-0x2);
	SET_ESW(0x66, rAX);
	push16(0x14);
	push16(0x3e8);
	IC(13);
	CALLF(0x4681, 0x0007, 0x042a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_042d:;
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF_PTR(0xeef8, 0x0433);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x69, 0, 2, 0x3f); }
	IC(3);
	if (cond(3))
		goto L_046a;
	rAX = BPW(-0x4);
	SET_DGW(0xe346, rAX);
	rAX = BPW(-0x6);
	SET_DGW(0xe348, rAX);
	push16(0x1);
	push16(BPW(-0x8));
	push16(rDI);
	push16(rSI);
	IC(9);
	CALLF(0x3e2e, 0x015a, 0x0453);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xe4da));
	IC(3);
	CALLF(0x1b5a, 0x2827, 0x045f);
	rCX = pop16();
	IC(2);
	CALLF(0x1b5a, 0x23f8, 0x0465);
	IC(1);
	goto L_04e7;
L_046a:;
	push16(0xff);
	push16(rDI);
	push16(rSI);
	IC(4);
	CALLF_PTR(0xeef4, 0x0473);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(BPW(-0x6));
	push16(BPW(-0x4));
	IC(4);
	CALLF(0x33d2, 0x1519, 0x0481);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x4, rSI);
	SET_BPW(-0x6, rDI);
	x87_reg(1, 0xe8);
	x87_op_m64(X87_SUBR, DSA(0x6110));
	x87_fst_m64(DSA(0x6110), 1);
	IC(6);
L_0497:;
	x87_fld_m64(DSA(0x6110));
	x87_reg(1, 0xe8);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0xa));
	rAX = BPW(-0xa);
	exec_sahf();
	IC(9);
	if (cond(3))
		goto L_04b3;
	IC(1);
	LOOP(0x02fa);
	goto L_02fa;
L_04b3:;
	rAX = DGW(0xe4da);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	SET_BPW(-0xa, rSI);
	x87_fild_m16(SSA(rBP - 0xa));
	x87_fst_m64(LIN(sES, (uint16_t)(rBX + 0x14)), 1);
	rAX = DGW(0xe4da);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	SET_BPW(-0xa, rDI);
	x87_fild_m16(SSA(rBP - 0xa));
	x87_fst_m64(LIN(sES, (uint16_t)(rBX + 0x1c)), 1);
	IC(16);
L_04e7:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_04eb;
L_04eb:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* ---- 3cbc (misc3cbc): four functions called by the round ---- */

/* 3cbc:0000: a misc3cbc routine (no calls; floating point) */
int rw_misc3cbc_0000(void)
{
	enter(0x2);
	STACK_CHECK(3, 0x000f);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x20);
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0xc)));
	x87_reg(1, 0xee);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x2));
	rAX = BPW(-0x2);
	exec_sahf();
	IC(12);
	if (cond(6))
		goto L_0037;
	rAX = 0x1;
	IC(2);
	goto L_0039;
L_0037:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_0039:;
	leave();
	IC(2);
	return retf();
}

/* ---- 3e2e (sounds): sounds with delays ---- */

/* 3e2e:0002: a sounds routine (calls speaker_0007) */
int rw_snd_0002(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0010);
	push16(0x1e);
	push16(0xc8);
	IC(3);
	CALLF(0x4681, 0x0007, 0x001a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}
