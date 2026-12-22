/*
 * Rewritten functions of more of the graphics and sound helpers: low level coordinates (3edc), the
 * graphics library (4c80, 4adc: VGA and the colour table), effect drawing with
 * sound (2691) and short sound effects (173c): every function of these parts that the recordings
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

/* 3edc:0003: a low level coordinates routine (calls through a pointer) */
int rw_coord_0003(void)
{
	push16(rBP);
	rBP = rSP;
	push16(DGW(0xeea0));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(6);
	CALLF_PTR(0xeef4, 0x0014);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 3edc:0019: a low level coordinates routine (calls crt_0500, ftol; floating point) */
int rw_coord_0019(void)
{
	enter(0x2);
	x87_fld_m64(SSA(rBP + 0x6));
	x87_fst_m64(DSA(0x6e5a), 1);
	SET_DGW(0xef34, 0x0);
	SET_DGW(0xef36, 0x0);
	x87_fld_m64(SSA(rBP + 0x6));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0xa), 1);
	IC(11);
	CALLF(0x0110, 0x0500, 0x0046);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x20);
	x87_fst_m64(SSA(rBP + 0x6), 1);
	x87_fld_m64(SSA(rBP + 0x6));
	x87_reg(1, 0xe8);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x2));
	rAX = BPW(-0x2);
	exec_sahf();
	IC(10);
	if (cond(4))
		goto L_009d;
	x87_fld_m64(SSA(rBP + 0x6));
	x87_reg(1, 0xe8);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x2));
	rAX = BPW(-0x2);
	exec_sahf();
	IC(8);
	if (cond(3))
		goto L_008c;
	x87_fld_m32(DSA(0x6b62));
	x87_op_m64(X87_DIV, SSA(rBP + 0x6));
	IC(3);
	CALLF(0x0110, 0x14df, 0x0087);
	SET_DGW(0xef36, rAX);
	IC(2);
	goto L_009d;
L_008c:;
	x87_fld_m32(DSA(0x6b62));
	x87_op_m64(X87_MUL, SSA(rBP + 0x6));
	IC(3);
	CALLF(0x0110, 0x14df, 0x009a);
	SET_DGW(0xef34, rAX);
	IC(1);
L_009d:;
	leave();
	IC(2);
	return retf();
}

/* 3edc:00a1: a low level coordinates routine (calls coord_00ce) */
int rw_coord_00a1(void)
{
	push16(rBP);
	rBP = rSP;
	rAX = BPW(0x6);
	SET_DGW(0xee9c, rAX);
	rAX = BPW(0x8);
	SET_DGW(0xee9e, rAX);
	push16(BPW(0x14));
	push16(BPW(0x12));
	push16(BPW(0x10));
	push16(BPW(0xe));
	push16(BPW(0xc));
	push16(BPW(0xa));
	IC(15);
	CALL_OWN(0x00ce, 0x00c7);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 3edc:00ce: a low level coordinates routine (calls lxmul) */
int rw_coord_00ce(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	(void)alu_sub(DGW(0xef34), 0x0, 0, 2, 0x8);
	IC(8);
	if (cond(5))
		goto L_012a;
	(void)alu_sub(DGW(0xef36), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_0101;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, DGW(0xee9c), 0, 2, 0x0);
	les_bx(0xa);
	wr16(LIN(sES, rBX), rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, DGW(0xee9e), 0, 2, 0x3f);
	les_bx(0xe);
	wr16(LIN(sES, rBX), rAX);
	IC(9);
	goto L_0128;
L_0101:;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, DGW(0xee9c), 0, 2, 0x0);
	les_bx(0xa);
	wr16(LIN(sES, rBX), rAX);
	rAX = rDI;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	push16(rAX);
	rAX = DGW(0xef36);
	push16(rDX);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x3f);
	rCX = pop16();
	rBX = pop16();
	IC(13);
	GAME_STACK_PUSHED(0x011e); { uint32_t p_ = game_lxmul((uint32_t)rDX << 16 | rAX, (uint32_t)rCX << 16 | rBX); rAX = (uint16_t)p_; rDX = (uint16_t)(p_ >> 16); }
	rDX = (uint16_t)alu_add(rDX, DGW(0xee9e), 0, 2, 0x3f);
	les_bx(0xe);
	wr16(LIN(sES, rBX), rDX);
	IC(3);
L_0128:;
	IC(1);
	goto L_0151;
L_012a:;
	rAX = rSI;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	push16(rAX);
	rAX = DGW(0xef34);
	push16(rDX);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x3f);
	rCX = pop16();
	rBX = pop16();
	IC(9);
	GAME_STACK_PUSHED(0x013b); { uint32_t p_ = game_lxmul((uint32_t)rDX << 16 | rAX, (uint32_t)rCX << 16 | rBX); rAX = (uint16_t)p_; rDX = (uint16_t)(p_ >> 16); }
	rDX = (uint16_t)alu_add(rDX, DGW(0xee9c), 0, 2, 0x0);
	les_bx(0xa);
	wr16(LIN(sES, rBX), rDX);
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, DGW(0xee9e), 0, 2, 0x3f);
	les_bx(0xe);
	wr16(LIN(sES, rBX), rAX);
	IC(7);
L_0151:;
	IC(1);
	goto L_0153;
L_0153:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 3edc:036b: a low level coordinates routine (calls coord_07d3) */
int rw_coord_036b(void)
{
	push16(rBP);
	rBP = rSP;
	rAX = BPW(0xc);
	SET_DGW(0xeea0, rAX);
	push16(0x3edc);
	push16(0x3);
	push16(BPW(0xa));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(12);
	CALL_OWN(0x07d3, 0x0388);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 3edc:06fc: a low level coordinates routine (calls coord_00ce; calls through a pointer) */
int rw_coord_06fc(void)
{
	enter(0x6);
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(rDI);
	push16(rSI);
	IC(15);
	CALL_OWN(0x00ce, 0x0718);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffe));
	push16(rAX);
	push16(rDI);
	rAX = rSI;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x3f);
	push16(rAX);
	IC(13);
	CALL_OWN(0x00ce, 0x072f);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rAX = BPW(-0x6);
	{ (void)alu_sub(rAX, DGW(0xef40), 0, 2, 0x3f); }
	IC(4);
	if (cond(12))
		goto L_0744;
	rAX = BPW(-0x6);
	{ (void)alu_sub(rAX, DGW(0xef38), 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_0746;
L_0744:;
	IC(1);
	goto L_0794;
L_0746:;
	rAX = BPW(-0x2);
	{ (void)alu_sub(rAX, DGW(0xef42), 0, 2, 0x30); }
	IC(3);
	if (cond(13))
		goto L_075f;
	rAX = DGW(0xef42);
	SET_BPW(-0x2, rAX);
	rAX = BPW(-0x2);
	{ (void)alu_sub(rAX, BPW(-0x4), 0, 2, 0x3f); }
	IC(5);
	if (cond(14))
		goto L_075f;
	IC(1);
	goto L_0794;
L_075f:;
	rAX = BPW(-0x4);
	{ (void)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x38); }
	IC(3);
	if (cond(14))
		goto L_0778;
	rAX = DGW(0xef3c);
	SET_BPW(-0x4, rAX);
	rAX = BPW(-0x2);
	{ (void)alu_sub(rAX, BPW(-0x4), 0, 2, 0x3f); }
	IC(5);
	if (cond(14))
		goto L_0778;
	IC(1);
	goto L_0794;
L_0778:;
	IC(1);
	goto L_078a;
L_077a:;
	push16(BPW(-0x6));
	push16(BPW(-0x2));
	IC(3);
	CALLF_PTR(0xee98, 0x0784);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(2);
L_078a:;
	rAX = BPW(-0x2);
	{ (void)alu_sub(rAX, BPW(-0x4), 0, 2, 0x3f); }
	IC(3);
	if (cond(14)) {
		LOOP(0x077a);
		goto L_077a;
	}
	IC(1);
	goto L_0794;
L_0794:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 3edc:0798: a low level coordinates routine (calls coord_06fc) */
int rw_coord_0798(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	push16(rDI);
	push16(rSI);
	IC(10);
	CALL_OWN(0x06fc, 0x07a9);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x3f);
	push16(rAX);
	push16(rSI);
	IC(7);
	CALL_OWN(0x06fc, 0x07b6);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(rSI);
	push16(rDI);
	IC(5);
	CALL_OWN(0x06fc, 0x07bf);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = rSI;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x3f);
	push16(rAX);
	push16(rDI);
	IC(7);
	CALL_OWN(0x06fc, 0x07cc);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(5);
	return retf();
}

/* 3edc:07d3: a low level coordinates routine (calls coord_0798) */
int rw_coord_07d3(void)
{
	enter(0x2);
	push16(rSI);
	push16(rDI);
	rAX = BPW(0x6);
	SET_DGW(0xee9c, rAX);
	rAX = BPW(0x8);
	SET_DGW(0xee9e, rAX);
	rDX = BPW(0xe);
	rAX = BPW(0xc);
	SET_DGW(0xee9a, rDX);
	SET_DGW(0xee98, rAX);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rDI = rAX;
	SET_BPW(-0x2, 0x0);
	IC(17);
	goto L_0832;
L_0802:;
	{ (void)alu_logic((uint32_t)(rSI) & (uint32_t)(0x1), 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_081a;
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x3f);
	push16(rAX);
	IC(8);
	CALL_OWN(0x0798, 0x0817);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_081a:;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x38);
	IC(7);
	if (cond(14))
		goto L_0832;
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_sub(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	IC(5);
L_0832:;
	{ (void)alu_sub(rSI, rDI, 0, 2, 0x38); }
	IC(2);
	if (cond(14)) {
		LOOP(0x0802);
		goto L_0802;
	}
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x3f);
	push16(rAX);
	IC(8);
	CALL_OWN(0x0798, 0x0845);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(5);
	return retf();
}

/* 4c80:000a: a graphics library routine (no calls; calls through a pointer) */
int rw_fgx_000a(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rDI);
	push16(rSI);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	sES = rAX;
	rAX = BPW(0x6);
	{ (void)alu_sub(rAX, 0x1d, 0, 2, 0x9); }
	IC(9);
	if (cond(7))
		goto L_0089;
	rDX = BPW(0x8);
	{ (void)alu_sub(rDX, 0x40, 0, 2, 0x9); }
	IC(3);
	if (cond(7))
		goto L_0089;
	rDI = 0x1;
	rBX = rAX;
	rBX = (uint16_t)alu_shift(23, rBX, 1, 2, 0x3f);
	IC(4);
	{ uint16_t t = rd16(LIN(sCS, (uint16_t)(rBX + 0x199)));
	return jump_any(0x4c80, t); }
L_0089:;
	IC(1);
	goto L_018e;
L_018e:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_0195;
L_0195:;
	rSI = pop16();
	rDI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 4c80:012c: a graphics library routine (calls fgx_02c5) */
int rw_fgx_012c(void)
{
	rAX = 0x3;
	IC(2);
	goto L_0134;
L_0134:;
	{ (void)alu_sub(rDX, rAX, 0, 2, 0x3f); }
	IC(2);
	if (cond(15))
		goto L_018e;
	IC(1);
	CALL_NEAR(0x02c5, 0x013b);
	{ (void)alu_sub(rAL, 0x5, 0, 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_0192;
	IC(1);
	goto L_018e;
L_018e:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_0195;
L_0192:;
	rAX = 0x1;
	IC(1);
L_0195:;
	rSI = pop16();
	rDI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 4c80:0141: a graphics library routine (calls fgx_02c5, fgx_022a; int 10h) */
int rw_fgx_0141(void)
{
	IC(1);
	CALL_NEAR(0x02c5, 0x0144);
	{ (void)alu_sub(rAL, 0x5, 0, 1, 0x8); }
	IC(2);
	if (cond(5))
		goto L_018e;
	rBX = 0x9fe4;
	rAX = BPW(0x6);
	{ uint32_t r = alu_sub(rAL, 0x18, 0, 1, 0x0); rAL = (uint8_t)(r); }
	rAL = rd8(LIN(sDS, (uint16_t)(rBX + rAL)));
	{ uint32_t A = DSA(0x9ff2); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x2), 1, 0x3f); }
	IC(6);
	if (cond(5))
		goto L_015f;
	{ uint32_t r = alu_logic((uint32_t)(rAL) | (uint32_t)(rAL), 1, 0x3f); rAL = (uint8_t)(r); }
	IC(2);
	if (cond(4))
		goto L_018e;
	IC(1);
	goto L_0189;
L_015f:;
	rAH = (uint8_t)(0x1);
	rCX = rAX;
	rAX = 0x4f01;
	push16(sDS);
	sES = pop16();
	rDI = 0xa02e;
	IC(7);
	compiled_int(0x10, 0x016e);
	{ uint32_t r = alu_logic((uint32_t)(rAH) | (uint32_t)(rAH), 1, 0x8); rAH = (uint8_t)(r); }
	IC(2);
	if (cond(5))
		goto L_018e;
	rAX = (uint16_t)(rd16(LIN(sES, rDI)));
	{ (void)alu_logic((uint32_t)(rAL) & (uint32_t)(0x1), 1, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_018e;
	IC(1);
	goto L_0189;
L_0189:;
	IC(1);
	CALL_NEAR(0x022a, 0x018c);
	IC(1);
	if (cond(3))
		goto L_0192;
L_018e:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_0195;
L_0192:;
	rAX = 0x1;
	IC(1);
L_0195:;
	rSI = pop16();
	rDI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 4c80:022a: a graphics library routine (no calls) */
int rw_fgx_022a(void)
{
	rBX = 0x024a;
	rAX = BPW(0x6);
	{ uint32_t r = alu_sub(rAL, 0x18, 0, 1, 0x0); rAL = (uint8_t)(r); }
	rAL = rd8(LIN(sCS, (uint16_t)(rBX + rAL)));
	rDX = BPW(0x8);
	alu_mul1(0, rDL, 1, 0x0);
	rAX = (uint16_t)alu_shift(24, rAX, 1, 2, 0x0);
	rAX = (uint16_t)alu_shift(24, rAX, 1, 2, 0x0);
	{ uint32_t t = rAH; rAH = (uint8_t)(rAL); rAL = (uint8_t)t; }
	{ (void)alu_sub(rAX, DGW(0x99f8), 0, 2, 0x3f); }
	IC(11);
	if (cond(6))
		goto L_0248;
	cpu.cf = 1;
	IC(2);
	cpu.ip = pop16(); return 1;
L_0248:;
	cpu.cf = 0;
	IC(2);
	cpu.ip = pop16(); return 1;
}

/* 4c80:02c5: a graphics library routine (int 10h) */
int rw_fgx_02c5(void)
{
	rAH = (uint8_t)(0x1a);
	{ uint32_t r = alu_logic((uint32_t)(rAL) ^ (uint32_t)(rAL), 1, 0x3f); rAL = (uint8_t)(r); }
	push16(rBP);
	push16(rDI);
	IC(5);
	compiled_int(0x10, 0x02cd);
	rDI = pop16();
	rBP = pop16();
	{ (void)alu_sub(rAL, 0x1a, 0, 1, 0x8); }
	IC(4);
	if (cond(5))
		goto L_02f3;
	rAX = 0x1;
	{ (void)alu_sub(rBL, 0xb, 0, 1, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_02f5;
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	{ (void)alu_sub(rBL, 0x7, 0, 1, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_02f5;
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	{ (void)alu_sub(rBL, 0xa, 0, 1, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_02f5;
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	{ (void)alu_sub(rBL, 0xc, 0, 1, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_02f5;
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	{ (void)alu_sub(rBL, 0x8, 0, 1, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_02f5;
L_02f3:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_02f5:;
	IC(1);
	cpu.ip = pop16(); return 1;
}

/* 4c80:02cd: a graphics library routine (no calls) */
int rw_fgx_02cd(void)
{
	rDI = pop16();
	rBP = pop16();
	{ (void)alu_sub(rAL, 0x1a, 0, 1, 0x8); }
	IC(4);
	if (cond(5))
		goto L_02f3;
	rAX = 0x1;
	{ (void)alu_sub(rBL, 0xb, 0, 1, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_02f5;
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	{ (void)alu_sub(rBL, 0x7, 0, 1, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_02f5;
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	{ (void)alu_sub(rBL, 0xa, 0, 1, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_02f5;
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	{ (void)alu_sub(rBL, 0xc, 0, 1, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_02f5;
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	{ (void)alu_sub(rBL, 0x8, 0, 1, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_02f5;
L_02f3:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_02f5:;
	IC(1);
	cpu.ip = pop16(); return 1;
}

/* 4adc:0005: a graphics library routine (VGA, colour table) (calls 491a:000e; calls through a pointer) */
int rw_vga_0005(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rDI);
	push16(rSI);
	cpu.df = 0;
	rAX = BPW(0x6);
	{ (void)alu_sub(rAX, 0x1d, 0, 2, 0x38); }
	IC(8);
	if (cond(15))
		goto L_0041;
	{ uint32_t A = DSA(0xa002); (void)alu_sub(rd8(A), 0x0, 0, 1, 0x30); }
	IC(2);
	if (cond(13))
		goto L_0041;
	rBX = (uint16_t)alu_logic((uint32_t)(rBX) ^ (uint32_t)(rBX), 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(9))
		goto L_002e;
	IC(1);
	CALLF(0x491a, 0x000e, 0x0025);
	rBX = (uint16_t)alu_logic((uint32_t)(rBX) ^ (uint32_t)(rBX), 2, 0x0);
	sES = rBX;
	rBL = (uint8_t)(rd8(LIN(sES, 0x0462)));
	IC(3);
L_002e:;
	wr8(DSA(0x99fb), (uint8_t)(rBL));
	wr8(DSA(0x99fa), (uint8_t)(rAL));
	rAX = (uint16_t)alu_shift(23, rAX, 1, 2, 0x3f);
	SET_DGW(0x99ee, rAX);
	rBX = rAX;
	IC(6);
	{ uint16_t t = rd16(LIN(sCS, (uint16_t)(rBX + 0x46c)));
	return jump_any(0x4adc, t); }
L_0041:;
	IC(1);
	goto L_0466;
L_0466:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rSI = pop16();
	rDI = pop16();
	rBP = pop16();
	IC(5);
	return retf();
}

/* 4adc:0128: a graphics library routine (VGA, colour table) (calls vga_04a8, vga_04de, 0533; int 10h; calls through a pointer) */
int rw_vga_0128(void)
{
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(12))
		goto L_016c;
	rBX = 0x9fe4;
	{ uint32_t r = alu_sub(rAL, 0x18, 0, 1, 0x0); rAL = (uint8_t)(r); }
	rAL = rd8(LIN(sDS, (uint16_t)(rBX + rAL)));
	{ uint32_t r = alu_logic((uint32_t)(rAH) ^ (uint32_t)(rAH), 1, 0x0); rAH = (uint8_t)(r); }
	wr8(DSA(0x9ff3), (uint8_t)(rAH));
	wr8(DSA(0x9ff4), (uint8_t)(rAH));
	rAH = (uint8_t)(rd8(DSA(0x9ff2)));
	{ (void)alu_logic((uint32_t)(rAH) & (uint32_t)(0x80), 1, 0x3f); }
	IC(9);
	if (cond(4))
		goto L_0152;
	rBL = (uint8_t)(rAL);
	rAX = 0x6f05;
	IC(3);
	compiled_int(0x10, 0x0150);
	IC(1);
	goto L_016c;
L_0152:;
	{ (void)alu_logic((uint32_t)(rAH) & (uint32_t)(0x2), 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_0168;
	rBL = (uint8_t)(rAL);
	rBH = (uint8_t)(0x1);
	rAX = 0x4f02;
	IC(4);
	compiled_int(0x10, 0x0160);
	{ (void)alu_sub(rAX, 0x4f, 0, 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_016c;
	IC(1);
	goto L_0466;
L_0168:;
	{ uint32_t r = alu_logic((uint32_t)(rAH) ^ (uint32_t)(rAH), 1, 0x3f); rAH = (uint8_t)(r); }
	IC(2);
	compiled_int(0x10, 0x016c);
L_016c:;
	IC(1);
	CALL_NEAR(0x04a8, 0x016f);
	IC(1);
	CALL_NEAR(0x04de, 0x0172);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	sES = rAX;
	rAX = 0x10;
	wr16(LIN(sES, 0x0485), rAX);
	IC(5);
	CALLF_PTR(0x9fe0, 0x0181);
	IC(1);
	goto L_0196;
L_0196:;
	rAX = 0xa02e;
	rBX = 0xa028;
	wr16(LIN(sDS, rBX), rAX);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x0002)), sDS);
	SET_DGW(0xa02c, 0x1000);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	wr8(DSA(0x99c8), (uint8_t)(rAL));
	wr8(DSA(0x99ec), (uint8_t)(rAL));
	wr8(DSA(DG_FG_COLOR), (uint8_t)(rAL));
	wr8(DSA(0x99cc), (uint8_t)(rAL));
	wr8(DSA(0x9a24), (uint8_t)(rAL));
	wr8(DSA(0x99f2), (uint8_t)(rAL));
	wr8(DSA(0x9a30), (uint8_t)(rAL));
	wr8(DSA(0x9fca), (uint8_t)(rAL));
	wr8(DSA(0x9fcb), (uint8_t)(rAL));
	wr8(DSA(0x9fec), (uint8_t)(rAL));
	wr8(DSA(0x9ff0), (uint8_t)(rAL));
	wr8(DSA(0x9ff1), (uint8_t)(rAL));
	SET_DGW(0x99f4, rAX);
	SET_DGW(DG_FG_COLORW, rAX);
	SET_DGW(0x99f0, rAX);
	SET_DGW(0x9a3c, rAX);
	SET_DGW(0x9a3e, rAX);
	SET_DGW(0xa010, rAX);
	SET_DGW(0xa014, rAX);
	SET_DGW(0xa01c, rAX);
	SET_DGW(0xa020, rAX);
	SET_DGW(0x99fe, rAX);
	SET_DGW(0x9a00, rAX);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	SET_DGW(0x9a02, rAX);
	SET_DGW(0x9a04, rAX);
	SET_DGW(0x9a3a, rAX);
	wr8(DSA(0x99fc), (uint8_t)(rAL));
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x0);
	wr8(DSA(0x99f6), (uint8_t)(rAL));
	wr8(DSA(0x99f7), (uint8_t)(rAL));
	rBX = DGW(0x99ee);
	rBX = (uint16_t)alu_inc(rBX, 2, 0x0);
	rBX = (uint16_t)alu_inc(rBX, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xb86c))));
	SET_DGW(0xb86c, rAX);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xb964))));
	SET_DGW(DG_FG_PITCH, rAX);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xb9a2))));
	SET_DGW(0xb9a2, rAX);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xb8e8))));
	SET_DGW(0xb8e8, rAX);
	rDX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xb926))));
	SET_DGW(0xb926, rDX);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xba1e))));
	SET_DGW(0xba1e, rAX);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xb9e0))));
	SET_DGW(0xb9e0, rAX);
	SET_DGW(DG_FG_VSEG, rAX);
	SET_DGW(0x9a46, rAX);
	SET_DGW(0x9a4a, rAX);
	rCL = (uint8_t)(0x4);
	push16(sDS);
	sES = pop16();
	rDI = 0x9a8c;
	{ uint32_t A = DSA(0x99fa); (void)alu_sub(rd8(A), 0x18, 0, 1, 0x30); }
	IC(63);
	if (cond(13))
		goto L_026e;
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	rDX = (uint16_t)alu_shift(24, rDX, n, 2, 0x0); }
	SET_DGW(0x9fc4, rDX);
	rCX = DGW(0xb8e8);
	push16(rBX);
	rBX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xb9e0))));
	IC(5);
L_0264:;
	rAX = rBX;
	str_stos(2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	IC(4);
	if (--rCX != 0) {
		LOOP(0x0264);
		goto L_0264;
	}
	rBX = pop16();
	IC(2);
	goto L_0280;
L_026e:;
	rAX = rDX;
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	rAX = (uint16_t)alu_shift(20, rAX, n, 2, 0x0); }
	SET_DGW(0x9fc4, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	rCX = DGW(0xb8e8);
	IC(5);
L_027b:;
	str_stos(2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rDX, 0, 2, 0x0);
	IC(3);
	if (--rCX != 0) {
		LOOP(0x027b);
		goto L_027b;
	}
L_0280:;
	rCX = 0x40;
	rCX = (uint16_t)alu_sub(rCX, DGW(0xb8e8), 0, 2, 0x0);
	rDX = rCX;
	rAX = DGW(0xb9e0);
	str_stos(2, 0xf3);
	rDI = 0x9b0c;
	rAX = 0x1;
	rCX = DGW(0xb8e8);
	str_stos(1, 0xf3);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rCX = rDX;
	str_stos(1, 0xf3);
	rDI = 0x9c76;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	rCX = 0x80;
	str_stos(2, 0xf3);
	rDI = 0x9a4c;
	rCX = 0x20;
	str_stos(2, 0xf3);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xba5c))));
	SET_DGW(0xba5c, rAX);
	SET_DGW(0xa018, rAX);
	SET_DGW(0xa024, rAX);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	SET_DGW(0xa012, rAX);
	SET_DGW(0xa01e, rAX);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	SET_DGW(0x9a06, rDX);
	SET_DGW(0x9a08, rAX);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xba9a))));
	SET_DGW(0xba9a, rAX);
	SET_DGW(0xa01a, rAX);
	SET_DGW(0xa026, rAX);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	SET_DGW(0xa016, rAX);
	SET_DGW(0xa022, rAX);
	SET_DGW(0x9a0a, rDX);
	SET_DGW(0x9a0c, rAX);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xb8aa))));
	SET_DGW(0xb8aa, rAX);
	{ uint32_t r = alu_logic((uint32_t)(rAH) | (uint32_t)(rAH), 1, 0x8); rAH = (uint8_t)(r); }
	IC(42);
	if (cond(4))
		goto L_030c;
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(8))
		goto L_030c;
	rSI = 0xbc42;
	rBL = (uint8_t)(0xf8);
	rCX = 0x8;
	IC(4);
	CALL_NEAR(0x0533, 0x030a);
	IC(1);
	goto L_0344;
L_030c:;
	{ uint32_t r = alu_logic((uint32_t)(rAL) | (uint32_t)(rAL), 1, 0x8); rAL = (uint8_t)(r); }
	IC(2);
	if (cond(4))
		goto L_0344;
	rDX = rAX;
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xb82e))));
	SET_DGW(0xb82e, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	rCX = 0x100;
	rDX = (uint16_t)alu_dec(rDX, 2, 0x0);
	rDI = 0x9b76;
	IC(7);
L_0323:;
	{ uint32_t r = alu_logic((uint32_t)(rAL) & (uint32_t)(rDL), 1, 0x0); rAL = (uint8_t)(r); }
	str_stos(1, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	IC(4);
	if (--rCX != 0) {
		LOOP(0x0323);
		goto L_0323;
	}
	rCX = 0x100;
	rDX = (uint16_t)alu_shift(23, rDX, 1, 2, 0x0);
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	rBX = (uint16_t)alu_logic((uint32_t)(rBX) ^ (uint32_t)(rBX), 2, 0x0);
	rSI = 0xb82e;
	rSI = (uint16_t)(rd16(LIN(sDS, rSI)));
	rDI = 0x9d76;
	IC(7);
L_033b:;
	rBX = (uint16_t)alu_logic((uint32_t)(rBX) & (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + rSI))));
	str_stos(2, 0x0);
	rBX = (uint16_t)alu_inc(rBX, 2, 0x0);
	rBX = (uint16_t)alu_inc(rBX, 2, 0x0);
	IC(6);
	if (--rCX != 0) {
		LOOP(0x033b);
		goto L_033b;
	}
L_0344:;
	rAL = (uint8_t)(rd8(DSA(0x99fa)));
	{ (void)alu_sub(rAL, 0xd, 0, 1, 0x30); }
	IC(3);
	if (cond(12))
		goto L_039f;
	{ (void)alu_sub(rAL, 0x12, 0, 1, 0x38); }
	IC(2);
	if (cond(14))
		goto L_035b;
	{ (void)alu_sub(rAL, 0x13, 0, 1, 0x8); }
	IC(2);
	if (cond(4))
		goto L_039d;
	{ (void)alu_sub(rAL, 0x17, 0, 1, 0x38); }
	IC(2);
	if (cond(14))
		goto L_03a2;
	{ (void)alu_sub(rAL, 0x1b, 0, 1, 0x38); }
	IC(2);
	if (cond(14))
		goto L_039f;
L_035b:;
	rAL = (uint8_t)(0x1);
	rAH = (uint8_t)(0xf);
	{ uint32_t A = DSA(0x9a30); (void)alu_sub(rd8(A), 0x0, 0, 1, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_036c;
	rDX = 0x3ce;
	IC(1);
	port_out(rDX, rAX, 2);
	IC(2);
	goto L_0375;
L_036c:;
	rBX = rAX;
	rDX = 0x10;
	rAH = (uint8_t)(0xf1);
	IC(4);
	compiled_int(0x10, 0x0375);
L_0375:;
	wr8(DSA(0x99f2), (uint8_t)(0x1));
	rAH = (uint8_t)(0x10);
	rAL = (uint8_t)(0x3);
	{ uint32_t r = alu_logic((uint32_t)(rBL) ^ (uint32_t)(rBL), 1, 0x3f); rBL = (uint8_t)(r); }
	IC(5);
	compiled_int(0x10, 0x0382);
	rAL = (uint8_t)(rd8(DSA(0x99fa)));
	{ (void)alu_sub(rAL, 0xf, 0, 1, 0x8); }
	IC(3);
	if (cond(4))
		goto L_03b3;
	{ (void)alu_sub(rAL, 0x11, 0, 1, 0x8); }
	IC(2);
	if (cond(4))
		goto L_03bd;
	rDX = DGW(0x9fc4);
	rDX = (uint16_t)alu_shift(23, rDX, 1, 2, 0x0);
	rDX = (uint16_t)alu_shift(23, rDX, 1, 2, 0x0);
	SET_DGW(0x9fc4, rDX);
	{ (void)alu_sub(rAL, 0x12, 0, 1, 0x30); }
	IC(6);
	if (cond(13))
		goto L_03d5;
L_039d:;
	IC(1);
	goto L_03f1;
L_039f:;
	IC(1);
	goto L_0466;
L_03a2:;
	rAX = DGW(0x9fc4);
	rAX = (uint16_t)alu_shift(23, rAX, 1, 2, 0x0);
	rAX = (uint16_t)alu_shift(23, rAX, 1, 2, 0x0);
	SET_DGW(0x9fc4, rAX);
	wr8(DSA(0x99f2), (uint8_t)(0x1));
	IC(6);
	goto L_03f1;
L_03b3:;
	rAX = DGW(0x9fc4);
	rAX = (uint16_t)alu_shift(23, rAX, 1, 2, 0x0);
	SET_DGW(0x9fc4, rAX);
	IC(4);
	goto L_03f1;
L_03bd:;
	(void)alu_sub(BPW(0x6), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(8))
		goto L_03f1;
	rSI = 0xbc0f;
	rCX = 0x1;
	rBL = (uint8_t)(rCL);
	IC(4);
	CALL_NEAR(0x0533, 0x03cf);
	rDX = 0x9fa2;
	IC(2);
	goto L_03eb;
L_03d5:;
	(void)alu_sub(BPW(0x6), 0x0, 0, 2, 0x10);
	IC(2);
	if (cond(8))
		goto L_03f1;
	rSI = 0xbbe2;
	{ uint32_t r = alu_logic((uint32_t)(rBL) ^ (uint32_t)(rBL), 1, 0x3f); rBL = (uint8_t)(r); }
	rCX = 0x10;
	IC(4);
	CALL_NEAR(0x0533, 0x03e7);
	rDX = 0x9fb2;
	IC(1);
L_03eb:;
	rAH = (uint8_t)(0x10);
	rAL = (uint8_t)(0x2);
	IC(3);
	compiled_int(0x10, 0x03f1);
L_03f1:;
	{ uint32_t A = DSA(0x9ff2); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x4), 1, 0x8); }
	IC(2);
	if (cond(4))
		goto L_0466;
	rAL = (uint8_t)(rd8(DSA(0x99fa)));
	{ (void)alu_sub(rAL, 0x17, 0, 1, 0x38); }
	IC(3);
	if (cond(15))
		goto L_0466;
	rCL = (uint8_t)(0x2);
	{ (void)alu_sub(rAL, 0x13, 0, 1, 0x8); }
	IC(3);
	if (cond(4))
		goto L_0407;
	{ uint32_t r = alu_logic((uint32_t)(rCL) ^ (uint32_t)(rCL), 1, 0x0); rCL = (uint8_t)(r); }
	IC(1);
L_0407:;
	rBP = DGW(0x99f8);
	rBP = (uint16_t)alu_logic((uint32_t)(rBP) & (uint32_t)(0x7ff), 2, 0x3f);
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	rBP = (uint16_t)alu_shift(23, rBP, n, 2, 0x3f); }
	push16(sES);
	IC(5);
	CALLF_PTR(0x9fe0, 0x0416);
	{ uint32_t r = alu_logic((uint32_t)(rDL) ^ (uint32_t)(rDL), 1, 0x3f); rDL = (uint8_t)(r); }
	IC(2);
	CALLF_PTR(0x9fd8, 0x041c);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	sES = rAX;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rBX = rAX;
	rDX = (uint16_t)(rd16(LIN(sES, 0x0463)));
	IC(6);
	CALLF_PTR(0x9fd0, 0x042d);
	sES = pop16();
	rAX = 0x100;
	rDI = 0x9a4c;
	rSI = 0x9a8c;
	rBX = 0x9b0c;
	rDX = DGW(0xb8e8);
	IC(6);
L_0441:;
	rCX = rDX;
	str_stos(1, 0xf3);
	{ uint32_t t = rAH; rAH = (uint8_t)(rAL); rAL = (uint8_t)t; }
	{ uint32_t t = rDI; rDI = rBX; rBX = (uint16_t)t; }
	rCX = rDX;
	str_stos(1, 0xf3);
	{ uint32_t t = rDI; rDI = rBX; rBX = (uint16_t)t; }
	{ uint32_t t = rAH; rAH = (uint8_t)(rAL); rAL = (uint8_t)t; }
	push16(rDI);
	rDI = rSI;
	rSI = 0x9a8c;
	rCX = rDX;
	str_movs(2, 3, 0xf3);
	rSI = rDI;
	rDI = pop16();
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rBP = (uint16_t)alu_sub(rBP, 0x100, 0, 2, 0x38);
	IC(18);
	if (cond(15)) {
		LOOP(0x0441);
		goto L_0441;
	}
L_0466:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rSI = pop16();
	rDI = pop16();
	rBP = pop16();
	IC(5);
	return retf();
}

/* 4adc:04a8: a graphics library routine (VGA, colour table) (int 10h) */
int rw_vga_04a8(void)
{
	push16(rBP);
	rAH = (uint8_t)(0x11);
	rAL = (uint8_t)(0x30);
	rBH = (uint8_t)(0x3);
	IC(5);
	compiled_int(0x10, 0x04b1);
	rBX = 0x99ce;
	wr16(LIN(sDS, rBX), rBP);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x0002)), sES);
	rAH = (uint8_t)(0x11);
	rAL = (uint8_t)(0x30);
	rBH = (uint8_t)(0x2);
	IC(7);
	compiled_int(0x10, 0x04c2);
	rBX = 0x99d4;
	wr16(LIN(sDS, rBX), rBP);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x0002)), sES);
	rAH = (uint8_t)(0x11);
	rAL = (uint8_t)(0x30);
	rBH = (uint8_t)(0x6);
	IC(7);
	compiled_int(0x10, 0x04d3);
	rBX = 0x99da;
	wr16(LIN(sDS, rBX), rBP);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x0002)), sES);
	rBP = pop16();
	IC(5);
	cpu.ip = pop16(); return 1;
}

/* 4adc:04b1: a graphics library routine (VGA, colour table) (int 10h) */
int rw_vga_04b1(void)
{
	rBX = 0x99ce;
	wr16(LIN(sDS, rBX), rBP);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x0002)), sES);
	rAH = (uint8_t)(0x11);
	rAL = (uint8_t)(0x30);
	rBH = (uint8_t)(0x2);
	IC(7);
	compiled_int(0x10, 0x04c2);
	rBX = 0x99d4;
	wr16(LIN(sDS, rBX), rBP);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x0002)), sES);
	rAH = (uint8_t)(0x11);
	rAL = (uint8_t)(0x30);
	rBH = (uint8_t)(0x6);
	IC(7);
	compiled_int(0x10, 0x04d3);
	rBX = 0x99da;
	wr16(LIN(sDS, rBX), rBP);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x0002)), sES);
	rBP = pop16();
	IC(5);
	cpu.ip = pop16(); return 1;
}

/* 4adc:04de: a graphics library routine (VGA, colour table) (no calls) */
int rw_vga_04de(void)
{
	rSI = 0x99da;
	push16(sDS);
	sES = pop16();
	rDI = 0x99e6;
	rCX = 0x2;
	str_movs(2, 3, 0xf3);
	IC(7);
	cpu.ip = pop16(); return 1;
}

/* 4adc:0506: a graphics library routine (VGA, colour table) (no calls) */
int rw_vga_0506(void)
{
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	sES = rAX;
	rBX = 0x10c;
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rDX = ESW(0x2);
	rBX = 0x99e6;
	wr16(LIN(sDS, rBX), rAX);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x0002)), rDX);
	IC(9);
	cpu.ip = pop16(); return 1;
}

/* 2691:000f: an effect drawing routine with sound (calls random, crt_4d51, fxs_00d4; calls through a pointer) */
int rw_fxs_000f(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x8);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0020);
	rAX = DGW(0xef3c);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xef42), 0, 2, 0x3f);
	a_[0] = rAX;
	IC(4);
	GAME_STACK(1, 0x002d); rAX = game_random(a_[0]);
	rCX = a_[0];
	rAX = (uint16_t)alu_add(rAX, DGW(0xef42), 0, 2, 0x0);
	rDI = rAX;
	rAX = DGW(0xef40);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	SET_BPW(-0x2, rAX);
	rAX = DGW(0xef3c);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xef42), 0, 2, 0x3f);
	a_[0] = rAX;
	IC(10);
	GAME_STACK(1, 0x0048); rAX = game_random(a_[0]);
	rCX = a_[0];
	rAX = (uint16_t)alu_add(rAX, DGW(0xef42), 0, 2, 0x0);
	SET_BPW(-0x4, rAX);
	rAX = DGW(0xef38);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xef40), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xffec, 0, 2, 0x3f);
	a_[0] = rAX;
	IC(8);
	GAME_STACK(1, 0x0060); rAX = game_random(a_[0]);
	rCX = a_[0];
	rAX = (uint16_t)alu_add(rAX, DGW(0xef40), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x14, 0, 2, 0x0);
	SET_BPW(-0x6, rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, BPW(-0x4), 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	SET_BPW(-0x8, rAX);
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x6), 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	rSI = rAX;
	rSI = (uint16_t)alu_sub(rSI, 0xa, 0, 2, 0x3f);
	SET_DGW(0xe560, 0xdc);
	push16(0x3f);
	push16(0x3f);
	push16(0x3f);
	push16(0);
	IC(19);
	CALLF_PTR(0xef08, 0x0094);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x1);
	push16(DGW(0xe560));
	IC(4);
	CALLF_PTR(0xeefc, 0x00a1);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	a_[3] = 0x3c;
	a_[2] = 0;
	a_[1] = sDS;
	a_[0] = 0xe522;
	IC(6);
	LIB_CALL(4, L_MEMSET, CALLF(0x0110, 0x4d51, 0x00b1), 0x00b1, lib_memset(FP(a_[1], a_[0]), a_[2], a_[3]));
	(void)alu_add((uint16_t)(rSP - 0x8), 0x8, 0, 2, 0x3f);
	SET_DGW(0xe55e, 0x0);
	push16(rSI);
	push16(BPW(-0x8));
	push16(BPW(-0x6));
	push16(BPW(-0x4));
	push16(BPW(-0x2));
	push16(rDI);
	IC(11);
	CALL_OWN(0x00d4, 0x00cd);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(5);
	return retf();
}

/* 2691:00d4: an effect drawing routine with sound (calls crt_19ea, lxlsh, 0110:a281, 0110:9af6, crt_a2b1, sky_point and more; calls through a pointer) */
int rw_fxs_00d4(void)
{
	enter(0x2a);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x00e5);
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
	CALLF(0x0110, 0x19ea, 0x0163);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(rAX);
	push16(rDX);
	push16(BPW(-0x1a));
	push16(BPW(-0x1c));
	IC(6);
	CALLF(0x0110, 0x19ea, 0x0173);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rBX = pop16();
	rCX = pop16();
	rCX = (uint16_t)alu_add(rCX, rAX, 0, 2, 0x1);
	rBX = (uint16_t)alu_add(rBX, rDX, cpu.cf, 2, 0x3f);
	SET_BPW(-0x8, rBX);
	push16(BPW(-0x16));
	push16(BPW(-0x18));
	IC(9);
	CALLF(0x0110, 0x19ea, 0x018a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(rAX);
	push16(rDX);
	push16(BPW(-0x1e));
	push16(BPW(-0x20));
	IC(6);
	CALLF(0x0110, 0x19ea, 0x019a);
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
	goto L_01bf;
L_01b1:;
	rAX = BPW(-0xe);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	SET_BPW(-0xe, rAX);
	{ uint32_t A = SSA(rBP - 0x10); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(6);
L_01bf:;
	rAX = BPW(-0xe);
	{ (void)alu_sub(rAX, BPW(-0xc), 0, 2, 0x3f); }
	IC(3);
	if (cond(15)) {
		LOOP(0x01b1);
		goto L_01b1;
	}
	rDX = 0x1;
	rAX = 0x9220;
	rCL = (uint8_t)(rds8(SSA(rBP - 0x10)));
	IC(4);
	CALLF(0x0110, 0x18c4, 0x01d5);
	SET_BPW(-0x2, rDX);
	IC(2);
	goto L_0339;
L_01db:;
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_01fc;
	push16(BPW(-0x2a));
	IC(2);
	CALLF(0x0110, 0xa281, 0x01ea);
	rCX = pop16();
	{ uint32_t A = SSA(rBP - 0x2a); uint32_t r = alu_add(rds16(A), 0x96, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	(void)alu_sub(BPW(-0x2a), 0x4e20, 0, 2, 0x3f);
	IC(4);
	if (cond(14))
		goto L_01fc;
	SET_BPW(-0x2a, 0x4e20);
	IC(1);
L_01fc:;
	push16(0x1);
	IC(2);
	CALLF(0x0110, 0x9af6, 0x0203);
	rCX = pop16();
	rDX = BPW(-0x22);
	rAX = BPW(-0x24);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x14), 0, 2, 0x1);
	rDX = (uint16_t)alu_add(rDX, BPW(-0x12), cpu.cf, 2, 0x0);
	rSI = rDX;
	rDX = BPW(-0x26);
	rAX = BPW(-0x28);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x18), 0, 2, 0x1);
	rDX = (uint16_t)alu_add(rDX, BPW(-0x16), cpu.cf, 2, 0x0);
	rDI = rDX;
	{ (void)alu_sub(rSI, BPW(-0x4), 0, 2, 0x3f); }
	IC(13);
	if (cond(5))
		goto L_022d;
	{ (void)alu_sub(rDI, BPW(-0x6), 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_022d;
	IC(1);
	goto L_02e0;
L_022d:;
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF_PTR(0xeef8, 0x0233);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x69, 0, 2, 0x1); }
	IC(3);
	if (cond(2))
		goto L_0253;
	{ (void)alu_sub(rDI, DGW(0xef40), 0, 2, 0x38); }
	IC(2);
	if (cond(14))
		goto L_0253;
	{ (void)alu_sub(rDI, DGW(0xef38), 0, 2, 0x38); }
	IC(2);
	if (cond(15))
		goto L_0253;
	{ (void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x38); }
	IC(2);
	if (cond(14))
		goto L_0253;
	{ (void)alu_sub(rSI, DGW(0xef3c), 0, 2, 0x3f); }
	IC(2);
	if (cond(12))
		goto L_027f;
L_0253:;
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_025f;
	IC(1);
	CALLF(0x0110, 0xa2b1, 0x025f);
L_025f:;
	IC(3);
	CALL_OWN(0x04ec, 0x0264);
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF_PTR(0xeef8, 0x026a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x69, 0, 2, 0x3f); }
	IC(3);
	if (cond(3))
		goto L_027c;
	push16(rDI);
	push16(rSI);
	IC(5);
	CALL_OWN(0x03f1, 0x0279);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_027c:;
	IC(1);
	goto L_0355;
L_027f:;
	push16(DGW(0xe560));
	push16(rDI);
	push16(rSI);
	IC(4);
	CALLF_PTR(0xeef4, 0x0289);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rBX = DGW(0xe55e);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xe522)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(5);
	if (cond(4))
		goto L_02b8;
	rBX = DGW(0xe55e);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe524)))));
	rBX = DGW(0xe55e);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe522)))));
	IC(7);
	CALLF(0x33d2, 0x1519, 0x02b5);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_02b8:;
	rBX = DGW(0xe55e);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xe522)), rSI);
	rBX = DGW(0xe55e);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xe524)), rDI);
	{ uint32_t A = DSA(0xe55e); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = DGW(0xe55e);
	{ (void)alu_sub(rAX, 0xf, 0, 2, 0x3f); }
	IC(10);
	if (cond(12))
		goto L_02e0;
	SET_DGW(0xe55e, 0x0);
	IC(1);
L_02e0:;
	SET_BPW(-0x4, rSI);
	SET_BPW(-0x6, rDI);
	rDX = BPW(-0x12);
	rAX = BPW(-0x14);
	rCL = (uint8_t)(rds8(SSA(rBP - 0x10)));
	IC(6);
	CALLF(0x0110, 0x18e5, 0x02f4);
	{ uint32_t A = SSA(rBP - 0x1c); uint32_t r = alu_sub(rds16(A), rAX, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x1a); uint32_t r = alu_sub(rds16(A), rDX, cpu.cf, 2, 0x3f); wrs16(A, (uint16_t)(r)); }
	rDX = BPW(-0x16);
	rAX = BPW(-0x18);
	rCL = (uint8_t)(rds8(SSA(rBP - 0x10)));
	IC(6);
	CALLF(0x0110, 0x18e5, 0x0308);
	{ uint32_t A = SSA(rBP - 0x20); uint32_t r = alu_sub(rds16(A), rAX, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x1e); uint32_t r = alu_sub(rds16(A), rDX, cpu.cf, 2, 0x3f); wrs16(A, (uint16_t)(r)); }
	rDX = BPW(-0x1a);
	rAX = BPW(-0x1c);
	rCL = (uint8_t)(rds8(SSA(rBP - 0x10)));
	IC(6);
	CALLF(0x0110, 0x18e5, 0x031c);
	{ uint32_t A = SSA(rBP - 0x14); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x12); uint32_t r = alu_add(rds16(A), rDX, cpu.cf, 2, 0x3f); wrs16(A, (uint16_t)(r)); }
	rDX = BPW(-0x1e);
	rAX = BPW(-0x20);
	rCL = (uint8_t)(rds8(SSA(rBP - 0x10)));
	IC(6);
	CALLF(0x0110, 0x18e5, 0x0330);
	{ uint32_t A = SSA(rBP - 0x18); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x16); uint32_t r = alu_add(rds16(A), rDX, cpu.cf, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(3);
L_0339:;
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x30);
	IC(2);
	if (cond(12))
		goto L_0342;
	IC(1);
	LOOP(0x01db);
	goto L_01db;
L_0342:;
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_034e;
	IC(1);
	CALLF(0x0110, 0xa2b1, 0x034e);
L_034e:;
	IC(3);
	CALL_OWN(0x04ec, 0x0353);
	IC(1);
	goto L_0355;
L_0355:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 2691:0359: an effect drawing routine with sound (calls sky_point; calls through a pointer) */
int rw_fxs_0359(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(8, 0x036f);
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF_PTR(0xeef8, 0x0375);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x50, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_03ed;
	rAX = DGW(0xe562);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0xe564)), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0392;
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF(0x33d2, 0x1519, 0x038d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_03ed;
L_0392:;
	(void)alu_sub(DGW(0xe566), 0x190, 0, 2, 0x3f);
	IC(2);
	if (cond(13))
		goto L_03e3;
	rAX = DGW(0xe566);
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	les_bx_ds(0xe562);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = rSI;
	rAX = (uint16_t)alu_sub(rAX, DGW(0xe568), 0, 2, 0x0);
	wr16(LIN(sES, rBX), rAX);
	rAX = DGW(0xe566);
	rAX = (uint16_t)alu_imul(rAX, 0x3, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx_ds(0xe562);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_sub(rAX, DGW(0xe56a), 0, 2, 0x0);
	wr16(LIN(sES, rBX), rAX);
	rAX = DGW(0xe566);
	rAX = (uint16_t)alu_imul(rAX, 0x3, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx_ds(0xe562);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x1);
	wr16(LIN(sES, rBX), 0x50);
	{ uint32_t A = DSA(0xe566); uint32_t r = alu_inc(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	IC(25);
	goto L_03ed;
L_03e3:;
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF(0x33d2, 0x1519, 0x03ea);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_03ed:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 2691:03f1: an effect drawing routine with sound (calls sfx_0078, snd_0021, round_23f8, crt_1c2c, crt_1e97, fx_09ca and more; calls through a pointer) */
int rw_fxs_03f1(void)
{
	enter(0x2);
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(7, 0x0408);
	push16(0xa);
	push16(rSI);
	IC(3);
	CALLF(0x173c, 0x0078, 0x0410);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(rDI);
	push16(rSI);
	IC(4);
	CALLF_PTR(0xeef8, 0x0419);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	(void)alu_sub(BPW(-0x2), 0x50, 0, 2, 0x3f);
	IC(4);
	if (cond(13))
		goto L_0468;
	rAX = BPW(-0x2);
	rBX = 0x8;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(3); BAIL_RW(0x042c); }
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x0);
	SET_DGW(0xe1e6, sDS);
	SET_DGW(0xe1e4, rAX);
	rAX = BPW(-0x2);
	rBX = 0x8;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(11); BAIL_RW(0x0443); }
	{ (void)alu_sub(rDX, 0x5, 0, 2, 0x3f); }
	IC(14);
	if (cond(5))
		goto L_0450;
	SET_DGW(0xe1e8, 0x1);
	IC(1);
L_0450:;
	SET_DGW(0xe344, 0x2);
	push16(rDI);
	push16(rSI);
	IC(4);
	CALLF(0x3e2e, 0x0021, 0x045d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	CALLF(0x1b5a, 0x23f8, 0x0465);
	IC(1);
	goto L_04e8;
L_0468:;
	push16(0);
	push16(0);
	IC(3);
	CALLF(0x0110, 0x1c2c, 0x0471);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(0x960);
	IC(3);
	CALLF(0x0110, 0x1e97, 0x047c);
	rCX = pop16();
	SET_DGW(0xe564, rDX);
	SET_DGW(0xe562, rAX);
	push16(0x4025);
	push16(0x4);
	IC(6);
	CALLF(0x0110, 0x1c2c, 0x048f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_DGW(0xe568, rSI);
	SET_DGW(0xe56a, rDI);
	SET_DGW(0xe566, 0x0);
	push16(0x2691);
	push16(0x359);
	push16(0xa);
	push16(rDI);
	push16(rSI);
	IC(10);
	CALLF(0x3d80, 0x09ca, 0x04af);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	rAX = DGW(0xe562);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0xe564)), 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_04e3;
	push16(0x1);
	push16(DGW(0xe566));
	push16(DGW(0xe564));
	push16(DGW(0xe562));
	push16(rDI);
	push16(rSI);
	IC(7);
	CALLF(0x28e2, 0x0392, 0x04d0);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(DGW(0xe564));
	push16(DGW(0xe562));
	IC(4);
	CALLF(0x0110, 0x164f, 0x04e0);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_04e3:;
	IC(1);
	CALLF(0x1b5a, 0x23f8, 0x04e8);
L_04e8:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 2691:04ec: an effect drawing routine with sound (calls sky_point) */
int rw_fxs_04ec(void)
{
	enter(0x2);
	STACK_CHECK(3, 0x04fb);
	rAX = DGW(0xe55e);
	SET_BPW(-0x2, rAX);
	IC(2);
L_0501:;
	rBX = DGW(0xe55e);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xe522)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(4);
	if (cond(4))
		goto L_052d;
	rBX = DGW(0xe55e);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe524)))));
	rBX = DGW(0xe55e);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe522)))));
	IC(7);
	CALLF(0x33d2, 0x1519, 0x052a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_052d:;
	{ uint32_t A = DSA(0xe55e); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = DGW(0xe55e);
	{ (void)alu_sub(rAX, 0xf, 0, 2, 0x30); }
	IC(4);
	if (cond(12))
		goto L_053f;
	SET_DGW(0xe55e, 0x0);
	IC(1);
L_053f:;
	rAX = DGW(0xe55e);
	{ (void)alu_sub(rAX, BPW(-0x2), 0, 2, 0x3f); }
	IC(3);
	if (cond(5)) {
		LOOP(0x0501);
		goto L_0501;
	}
	leave();
	IC(2);
	return retf();
}

/* 173c:000c: a short sound effect routine (calls crt_1e97) */
int rw_sfx_000c(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x001a);
	SET_DGW(0x0b26, 0x0);
	push16(0xc);
	IC(3);
	CALLF(0x0110, 0x1e97, 0x0027);
	rCX = pop16();
	SET_DGW(0xce1a, rDX);
	SET_DGW(0xce18, rAX);
	rAX = DGW(0xef3e);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	push16(rAX);
	IC(7);
	CALLF(0x0110, 0x1e97, 0x003a);
	rCX = pop16();
	les_bx_ds(0xce18);
	SET_ESW(0x2, rDX);
	wr16(LIN(sES, rBX), rAX);
	rAX = DGW(0xef3e);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	push16(rAX);
	IC(8);
	CALLF(0x0110, 0x1e97, 0x0051);
	rCX = pop16();
	les_bx_ds(0xce18);
	SET_ESW(0x6, rDX);
	SET_ESW(0x4, rAX);
	rAX = DGW(0xef3e);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	push16(rAX);
	IC(8);
	CALLF(0x0110, 0x1e97, 0x0069);
	rCX = pop16();
	les_bx_ds(0xce18);
	SET_ESW(0xa, rDX);
	SET_ESW(0x8, rAX);
	rBP = pop16();
	IC(6);
	return retf();
}

/* 173c:0078: a short sound effect routine (calls coord_00a1, sfx_0104) */
int rw_sfx_0078(void)
{
	enter(0x6);
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(7, 0x008f);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffe));
	push16(rAX);
	push16(0);
	push16(rDI);
	push16(0);
	push16(rSI);
	IC(11);
	CALLF(0x3edc, 0x00a1, 0x00a4);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x0);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(0);
	rAX = rDI;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x3f);
	push16(rAX);
	push16(0);
	push16(rSI);
	IC(14);
	CALLF(0x3edc, 0x00a1, 0x00c0);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x1);
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	IC(10);
	CALL_OWN(0x0104, 0x00d2);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	(void)alu_sub(DGW(0x5154), 0x1, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_00fe;
	rAX = BPW(-0x4);
	{ (void)alu_sub(rAX, DGW(0xef42), 0, 2, 0x3f); }
	IC(3);
	if (cond(12))
		goto L_00ee;
	rAX = BPW(-0x2);
	{ (void)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_00fe;
L_00ee:;
	push16(DGW(0xef3c));
	push16(DGW(0xef42));
	IC(5);
	CALL_OWN(0x0104, 0x00fb);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_00fe:;
	IC(1);
	goto L_0100;
L_0100:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 173c:0104: a short sound effect routine (no calls) */
int rw_sfx_0104(void)
{
	push16(rBP);
	rBP = rSP;
	rDX = BPW(0x6);
	rBX = BPW(0x8);
	STACK_CHECK(6, 0x0118);
	{ (void)alu_sub(rBX, DGW(0xef42), 0, 2, 0x3f); }
	IC(2);
	if (cond(12))
		goto L_0124;
	{ (void)alu_sub(rDX, DGW(0xef3c), 0, 2, 0x3f); }
	IC(2);
	if (cond(14))
		goto L_0126;
L_0124:;
	rBP = pop16();
	IC(2);
	return retf();
L_0126:;
	(void)alu_sub(DGW(0x5174), rDX, 0, 2, 0x38);
	IC(2);
	if (cond(14))
		goto L_0130;
	SET_DGW(0x5174, rDX);
	IC(1);
L_0130:;
	(void)alu_sub(DGW(0x5176), rBX, 0, 2, 0x3f);
	IC(2);
	if (cond(13))
		goto L_013a;
	SET_DGW(0x5176, rBX);
	IC(1);
L_013a:;
	rBP = pop16();
	IC(2);
	return retf();
}

/* 173c:0238: a short sound effect routine (calls tank_0465, random, 1b2e:0107, sfx_000c, sfx_029f) */
int rw_sfx_0238(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0246);
	IC(1);
	CALLF(0x3a22, 0x0465, 0x024b);
	(void)alu_sub(DGW(DG_CFG_SUSPEND_DIRT), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0254;
	rBP = pop16();
	IC(2);
	return retf();
L_0254:;
	(void)alu_sub(DGW(0x0b26), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_025f;
	IC(2);
	CALL_OWN(0x000c, 0x025f);
L_025f:;
	rAX = DGW(0x5174);
	{ (void)alu_sub(rAX, DGW(0x5176), 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_026a;
	rBP = pop16();
	IC(2);
	return retf();
L_026a:;
	(void)alu_sub(DGW(DG_CFG_SUSPEND_DIRT), 0x64, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0286;
	(void)alu_sub(DGW(0x50ec), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_029b;
	a_[0] = 0x64;
	IC(2);
	GAME_STACK(1, 0x027f); rAX = game_random(a_[0]);
	rCX = a_[0];
	{ (void)alu_sub(rAX, DGW(DG_CFG_SUSPEND_DIRT), 0, 2, 0x3f); }
	IC(3);
	if (cond(13))
		goto L_029b;
L_0286:;
	SET_DGW(0x50ec, 0x1);
	IC(4);
	CALL_OWN(0x029f, 0x0291);
	IC(1);
	CALLF(0x1b2e, 0x0107, 0x0296);
	IC(1);
	CALLF(0x3a22, 0x0465, 0x029b);
L_029b:;
	rBP = pop16();
	IC(2);
	return retf();
}

/* 173c:029f: a short sound effect routine (calls shield_06ca, player_1606) */
int rw_sfx_029f(void)
{
	enter(0x6);
	STACK_CHECK(3, 0x02ae);
	SET_BPW(-0x2, 0x0);
	IC(2);
	goto L_02cd;
L_02b5:;
	les_bx(-0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0018)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_02cd;
	push16(BPW(-0x4));
	push16(BPW(-0x6));
	IC(3);
	CALLF(0x32a1, 0x06ca, 0x02ca);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_02cd:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffe));
	push16(rAX);
	IC(7);
	CALLF(0x2b26, 0x1606, 0x02dc);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x02b5);
		goto L_02b5;
	}
	leave();
	IC(2);
	return retf();
}
