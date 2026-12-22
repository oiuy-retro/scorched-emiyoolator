/*
 * Rewritten functions of code segment 3d80 (tools/names.txt: "effects"), the
 * round shapes that the game's effects are drawn with, and of 3e2e ("sounds"),
 * effects that use them. See rewrite_impl.h for how they still work on the
 * simulated machine.
 *
 * 3d80 draws circles, filled round shapes, rings and discs round a centre
 * (ee86, ee88), scaled by ef34/ef36 where set, each point or row placed by
 * 0a4e, clipped at the field's top and bottom (ef40, ef38) and wrapped at
 * its sides (ef42, ef3c) unless 510e says they don't wrap, and drawn by a
 * callback (far pointer ee82) or put back from the ground and colours.
 * The original's names are unknown, so these keep their addresses.
 *
 * The functions were drafted from the translated code by
 * tools/rw_from_gen.py (the same instructions, with the game's variables by
 * name and the original's jumps kept as labels named by its addresses) and
 * then read over; they are checked by the trace like every rewrite that
 * calls others.
 */
#include "rewrite_impl.h"
#include "dg_names.h"
#include "hal.h"
#include "x87.h"

/* 3d80:002b: a distance worked out by the runtime's ftol, calling itself for a second step */
int rw_fx_002b(void)
{
	enter(0x14);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x003c);
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_sub(rAX, BPW(0x6), 0, 2, 0x0);
	rSI = rAX;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x30);
	IC(5);
	if (cond(13))
		goto L_004e;
	rAX = rSI;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x0);
	rSI = rAX;
	IC(3);
L_004e:;
	rAX = BPW(0xc);
	rAX = (uint16_t)alu_sub(rAX, BPW(0x8), 0, 2, 0x0);
	rDI = rAX;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x30);
	IC(5);
	if (cond(13))
		goto L_0060;
	rAX = rDI;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x0);
	rDI = rAX;
	IC(3);
L_0060:;
	(void)alu_sub(DGW(0xef34), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0095;
	(void)alu_sub(DGW(0xef36), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0093;
	SET_BPW(-0xc, 0x0);
	SET_BPW(-0xa, rDI);
	x87_fild_m32(SSA(rBP - 0xc));
	rAX = DGW(0xef36);
	SET_BPW(-0xc, rAX);
	SET_BPW(-0xa, 0x0);
	x87_fild_m32(SSA(rBP - 0xc));
	x87_reg(6, 0xf9);
	IC(9);
	CALLF(0x0110, 0x14df, 0x0091);
	rDI = rAX;
	IC(1);
L_0093:;
	IC(1);
	goto L_00ba;
L_0095:;
	SET_BPW(-0xc, 0x0);
	SET_BPW(-0xa, rSI);
	x87_fild_m32(SSA(rBP - 0xc));
	rAX = DGW(0xef34);
	SET_BPW(-0xc, rAX);
	SET_BPW(-0xa, 0x0);
	x87_fild_m32(SSA(rBP - 0xc));
	x87_reg(6, 0xf9);
	IC(9);
	CALLF(0x0110, 0x14df, 0x00b8);
	rSI = rAX;
	IC(1);
L_00ba:;
	SET_BPW(-0xc, rSI);
	x87_fild_m16(SSA(rBP - 0xc));
	SET_BPW(-0xc, rSI);
	x87_fild_m16(SSA(rBP - 0xc));
	x87_reg(6, 0xc9);
	SET_BPW(-0xc, rDI);
	x87_fild_m16(SSA(rBP - 0xc));
	SET_BPW(-0xc, rDI);
	x87_fild_m16(SSA(rBP - 0xc));
	x87_reg(6, 0xc9);
	x87_reg(6, 0xc1);
	x87_fst_m64(SSA(rBP - 0x8), 1);
	(void)alu_sub(DGW(0x5154), 0x1, 0, 2, 0x3f);
	IC(15);
	if (cond(5))
		goto L_0152;
	(void)alu_sub(DGW(0x683a), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0152;
	SET_DGW(0x683a, 0x1);
	rAX = BPW(0x6);
	{ (void)alu_sub(rAX, BPW(0xa), 0, 2, 0x30); }
	IC(4);
	if (cond(13))
		goto L_0117;
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(BPW(0x8));
	rAX = DGW(0xef3c);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xef42), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(0x6), 0, 2, 0x3f);
	push16(rAX);
	IC(8);
	goto L_012b;
L_0117:;
	push16(BPW(0xc));
	rAX = DGW(0xef3c);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xef42), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(0xa), 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(7);
L_012b:;
	IC(2);
	CALL_OWN(0x002b, 0x012f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x20);
	x87_fst_m64(SSA(rBP - 0x14), 1);
	x87_fld_m64(SSA(rBP - 0x14));
	x87_op_m64(X87_COMP, SSA(rBP - 0x8));
	x87_fstsw_m(SSA(rBP - 0xc));
	rAX = BPW(-0xc);
	exec_sahf();
	IC(10);
	if (cond(3))
		goto L_0152;
	x87_fld_m64(SSA(rBP - 0x14));
	IC(2);
	goto L_0156;
L_0152:;
	x87_fld_m64(SSA(rBP - 0x8));
	IC(1);
L_0156:;
	IC(1);
	goto L_0158;
L_0158:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 3d80:0a4e: (x, y) offset from the centre ee86/ee88, scaled by ef34/ef36 where set (lxmul), into the two far pointers */
int rw_fx_0a4e(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(8, 0x0a64);
	(void)alu_sub(DGW(0xef34), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_0ab5;
	(void)alu_sub(DGW(0xef36), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_0a8c;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, DGW(0xee86), 0, 2, 0x0);
	les_bx(0xa);
	wr16(LIN(sES, rBX), rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, DGW(0xee88), 0, 2, 0x3f);
	les_bx(0xe);
	wr16(LIN(sES, rBX), rAX);
	IC(9);
	goto L_0ab3;
L_0a8c:;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, DGW(0xee86), 0, 2, 0x0);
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
	GAME_STACK_PUSHED(0x0aa9); { uint32_t p_ = game_lxmul((uint32_t)rDX << 16 | rAX, (uint32_t)rCX << 16 | rBX); rAX = (uint16_t)p_; rDX = (uint16_t)(p_ >> 16); }
	rDX = (uint16_t)alu_add(rDX, DGW(0xee88), 0, 2, 0x3f);
	les_bx(0xe);
	wr16(LIN(sES, rBX), rDX);
	IC(3);
L_0ab3:;
	IC(1);
	goto L_0adc;
L_0ab5:;
	rAX = rSI;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	push16(rAX);
	rAX = DGW(0xef34);
	push16(rDX);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x3f);
	rCX = pop16();
	rBX = pop16();
	IC(9);
	GAME_STACK_PUSHED(0x0ac6); { uint32_t p_ = game_lxmul((uint32_t)rDX << 16 | rAX, (uint32_t)rCX << 16 | rBX); rAX = (uint16_t)p_; rDX = (uint16_t)(p_ >> 16); }
	rDX = (uint16_t)alu_add(rDX, DGW(0xee86), 0, 2, 0x0);
	les_bx(0xa);
	wr16(LIN(sES, rBX), rDX);
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, DGW(0xee88), 0, 2, 0x3f);
	les_bx(0xe);
	wr16(LIN(sES, rBX), rAX);
	IC(7);
L_0adc:;
	IC(1);
	goto L_0ade;
L_0ade:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 3d80:015c: one point of a shape: placed by 0a4e, nothing above or below the field, wrapped round the sides where they wrap (510e), then drawn by the shape's callback (ee82) */
int rw_fx_015c(void)
{
	enter(0x4);
	STACK_CHECK(3, 0x016b);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffe));
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(11);
	CALL_OWN(0x0a4e, 0x0180);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rAX = BPW(-0x4);
	{ (void)alu_sub(rAX, DGW(0xef40), 0, 2, 0x3f); }
	IC(4);
	if (cond(12))
		goto L_0195;
	rAX = BPW(-0x4);
	{ (void)alu_sub(rAX, DGW(0xef38), 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_0197;
L_0195:;
	leave();
	IC(2);
	return retf();
L_0197:;
	rAX = BPW(-0x2);
	{ (void)alu_sub(rAX, DGW(0xef42), 0, 2, 0x30); }
	IC(3);
	if (cond(12))
		goto L_01a9;
	rAX = BPW(-0x2);
	{ (void)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_01dc;
L_01a9:;
	(void)alu_sub(DGW(0x510e), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_01b2;
	leave();
	IC(2);
	return retf();
L_01b2:;
	rAX = BPW(-0x2);
	{ (void)alu_sub(rAX, DGW(0xef42), 0, 2, 0x30); }
	IC(3);
	if (cond(13))
		goto L_01cd;
	rAX = DGW(0xef42);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x2), 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rDX = DGW(0xef3c);
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x3f);
	SET_BPW(-0x2, rDX);
	IC(7);
	goto L_01dc;
L_01cd:;
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xef42), 0, 2, 0x1);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	SET_BPW(-0x2, rAX);
	IC(5);
L_01dc:;
	push16(BPW(-0x4));
	push16(BPW(-0x2));
	IC(3);
	CALLF_PTR(0xee82, 0x01e6);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	leave();
	IC(3);
	return retf();
}

/* 3d80:01ed: a point and its seven mirror images round the centre (015c), for 026f */
int rw_fx_01ed(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(8, 0x0203);
	push16(rDI);
	push16(rSI);
	IC(4);
	CALL_OWN(0x015c, 0x0209);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	push16(rDI);
	rAX = rSI;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x3f);
	push16(rAX);
	IC(7);
	CALL_OWN(0x015c, 0x0216);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x3f);
	push16(rAX);
	push16(rSI);
	IC(7);
	CALL_OWN(0x015c, 0x0223);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x3f);
	push16(rAX);
	IC(9);
	CALL_OWN(0x015c, 0x0234);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(rSI);
	push16(rDI);
	IC(5);
	CALL_OWN(0x015c, 0x023d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	push16(rSI);
	rAX = rDI;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x3f);
	push16(rAX);
	IC(7);
	CALL_OWN(0x015c, 0x024a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = rSI;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x3f);
	push16(rAX);
	push16(rDI);
	IC(7);
	CALL_OWN(0x015c, 0x0257);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = rSI;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x3f);
	push16(rAX);
	IC(9);
	CALL_OWN(0x015c, 0x0268);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(5);
	return retf();
}

/* 3d80:026f: a circle round (x, y) of radius r drawn point by point through the callback (ee82), eighth by eighth (01ed); the bigger pieces' shield is hal.c's */
int rw_fx_026f(void)
{
	if (unlikely(hal_on) && hal_run(HAL_big_shield))
		return 1;
	enter(0x2);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0280);
	rAX = BPW(0x6);
	SET_DGW(0xee86, rAX);
	rAX = BPW(0x8);
	SET_DGW(0xee88, rAX);
	rDX = BPW(0xe);
	rAX = BPW(0xc);
	SET_DGW(0xee84, rDX);
	SET_DGW(0xee82, rAX);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rDI = rAX;
	SET_BPW(-0x2, 0x0);
	IC(14);
	goto L_02d9;
L_02a9:;
	{ (void)alu_logic((uint32_t)(rSI) & (uint32_t)(0x1), 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_02c1;
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x3f);
	push16(rAX);
	IC(8);
	CALL_OWN(0x01ed, 0x02be);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_02c1:;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x38);
	IC(7);
	if (cond(14))
		goto L_02d9;
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_sub(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	IC(5);
L_02d9:;
	{ (void)alu_sub(rSI, rDI, 0, 2, 0x38); }
	IC(2);
	if (cond(14)) {
		LOOP(0x02a9);
		goto L_02a9;
	}
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x3f);
	push16(rAX);
	IC(8);
	CALL_OWN(0x01ed, 0x02ec);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(5);
	return retf();
}

/* 3d80:034c: one row pair of a filled shape: placed by 0a4e, clipped and wrapped as 015c, each pixel looked at (eef8) and the ground (234a:0c20) or the colour (eef4) put back */
int rw_fx_034c(void)
{
	enter(0x6);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x035d);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(11);
	CALL_OWN(0x0a4e, 0x0372);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffe));
	push16(rAX);
	push16(BPW(0x8));
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x3f);
	push16(rAX);
	IC(14);
	CALL_OWN(0x0a4e, 0x038d);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rAX = BPW(-0x6);
	{ (void)alu_sub(rAX, DGW(0xef40), 0, 2, 0x3f); }
	IC(4);
	if (cond(12))
		goto L_03a2;
	rAX = BPW(-0x6);
	{ (void)alu_sub(rAX, DGW(0xef38), 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_03a5;
L_03a2:;
	IC(1);
	goto L_0546;
L_03a5:;
	rAX = BPW(-0x2);
	{ (void)alu_sub(rAX, DGW(0xef42), 0, 2, 0x30); }
	IC(3);
	if (cond(13))
		goto L_0421;
	(void)alu_sub(DGW(0x510e), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_0410;
	rAX = DGW(0xef42);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x2), 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rDX = DGW(0xef3c);
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x0);
	rSI = rDX;
	IC(7);
	goto L_040a;
L_03c6:;
	push16(BPW(-0x6));
	push16(rSI);
	IC(3);
	CALLF_PTR(0xeef8, 0x03ce);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDI = rAX;
	{ (void)alu_sub(rDI, DGW(0xee7e), 0, 2, 0x30); }
	IC(4);
	if (cond(12))
		goto L_03df;
	{ (void)alu_sub(rDI, DGW(0xee80), 0, 2, 0x38); }
	IC(2);
	if (cond(14))
		goto L_0405;
L_03df:;
	(void)alu_sub(DGW(0xee8a), 0x50, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_03f4;
	push16(BPW(-0x6));
	push16(rSI);
	IC(3);
	CALLF(0x234a, 0x0c20, 0x03ef);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_0403;
L_03f4:;
	push16(DGW(0xee8a));
	push16(BPW(-0x6));
	push16(rSI);
	IC(4);
	CALLF_PTR(0xeef4, 0x0400);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_0403:;
	IC(1);
	goto L_0409;
L_0405:;
	rSI = DGW(0xef3c);
	IC(1);
L_0409:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_040a:;
	{ (void)alu_sub(rSI, DGW(0xef3c), 0, 2, 0x3f); }
	IC(2);
	if (cond(14)) {
		LOOP(0x03c6);
		goto L_03c6;
	}
L_0410:;
	rAX = DGW(0xef42);
	SET_BPW(-0x2, rAX);
	rAX = BPW(-0x2);
	{ (void)alu_sub(rAX, BPW(-0x4), 0, 2, 0x3f); }
	IC(5);
	if (cond(14))
		goto L_0421;
	IC(1);
	goto L_0546;
L_0421:;
	rAX = BPW(-0x4);
	{ (void)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x38); }
	IC(3);
	if (cond(14))
		goto L_049c;
	(void)alu_sub(DGW(0x510e), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_048b;
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xef42), 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rSI = rAX;
	IC(6);
	goto L_0485;
L_0441:;
	push16(BPW(-0x6));
	push16(rSI);
	IC(3);
	CALLF_PTR(0xeef8, 0x0449);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDI = rAX;
	{ (void)alu_sub(rDI, DGW(0xee7e), 0, 2, 0x30); }
	IC(4);
	if (cond(12))
		goto L_045a;
	{ (void)alu_sub(rDI, DGW(0xee80), 0, 2, 0x38); }
	IC(2);
	if (cond(14))
		goto L_0480;
L_045a:;
	(void)alu_sub(DGW(0xee8a), 0x50, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_046f;
	push16(BPW(-0x6));
	push16(rSI);
	IC(3);
	CALLF(0x234a, 0x0c20, 0x046a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_047e;
L_046f:;
	push16(DGW(0xee8a));
	push16(BPW(-0x6));
	push16(rSI);
	IC(4);
	CALLF_PTR(0xeef4, 0x047b);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_047e:;
	IC(1);
	goto L_0484;
L_0480:;
	rSI = DGW(0xef42);
	IC(1);
L_0484:;
	rSI = (uint16_t)alu_dec(rSI, 2, 0x0);
	IC(1);
L_0485:;
	{ (void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x3f); }
	IC(2);
	if (cond(13)) {
		LOOP(0x0441);
		goto L_0441;
	}
L_048b:;
	rAX = DGW(0xef3c);
	SET_BPW(-0x4, rAX);
	rAX = BPW(-0x2);
	{ (void)alu_sub(rAX, BPW(-0x4), 0, 2, 0x3f); }
	IC(5);
	if (cond(14))
		goto L_049c;
	IC(1);
	goto L_0546;
L_049c:;
	IC(1);
	goto L_04e8;
L_049e:;
	push16(BPW(-0x6));
	push16(BPW(-0x2));
	IC(3);
	CALLF_PTR(0xeef8, 0x04a8);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDI = rAX;
	{ (void)alu_sub(rDI, DGW(0xee7e), 0, 2, 0x30); }
	IC(4);
	if (cond(12))
		goto L_04b9;
	(void)alu_sub(DGW(0xee80), rDI, 0, 2, 0x30);
	IC(2);
	if (cond(13))
		goto L_04e6;
L_04b9:;
	(void)alu_sub(DGW(0xee8a), 0x50, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_04d0;
	push16(BPW(-0x6));
	push16(BPW(-0x2));
	IC(3);
	CALLF(0x234a, 0x0c20, 0x04cb);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_04e1;
L_04d0:;
	push16(DGW(0xee8a));
	push16(BPW(-0x6));
	push16(BPW(-0x2));
	IC(4);
	CALLF_PTR(0xeef4, 0x04de);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_04e1:;
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(2);
	goto L_04e8;
L_04e6:;
	IC(1);
	goto L_04f0;
L_04e8:;
	rAX = BPW(-0x2);
	{ (void)alu_sub(rAX, BPW(-0x4), 0, 2, 0x3f); }
	IC(3);
	if (cond(14)) {
		LOOP(0x049e);
		goto L_049e;
	}
L_04f0:;
	IC(1);
	goto L_053c;
L_04f2:;
	push16(BPW(-0x6));
	push16(BPW(-0x4));
	IC(3);
	CALLF_PTR(0xeef8, 0x04fc);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDI = rAX;
	{ (void)alu_sub(rDI, DGW(0xee7e), 0, 2, 0x30); }
	IC(4);
	if (cond(12))
		goto L_050d;
	(void)alu_sub(DGW(0xee80), rDI, 0, 2, 0x3f);
	IC(2);
	if (cond(13))
		goto L_053a;
L_050d:;
	(void)alu_sub(DGW(0xee8a), 0x50, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0524;
	push16(BPW(-0x6));
	push16(BPW(-0x4));
	IC(3);
	CALLF(0x234a, 0x0c20, 0x051f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_0535;
L_0524:;
	push16(DGW(0xee8a));
	push16(BPW(-0x6));
	push16(BPW(-0x4));
	IC(4);
	CALLF_PTR(0xeef4, 0x0532);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_0535:;
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(2);
	goto L_053c;
L_053a:;
	IC(1);
	goto L_0544;
L_053c:;
	rAX = BPW(-0x4);
	{ (void)alu_sub(rAX, BPW(-0x2), 0, 2, 0x3f); }
	IC(3);
	if (cond(13)) {
		LOOP(0x04f2);
		goto L_04f2;
	}
L_0544:;
	IC(1);
	goto L_0546;
L_0546:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 3d80:054a: 034c for the four mirror images, for 0590 */
int rw_fx_054a(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(8, 0x0560);
	push16(rDI);
	push16(rSI);
	IC(4);
	CALL_OWN(0x034c, 0x0566);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x3f);
	push16(rAX);
	push16(rSI);
	IC(7);
	CALL_OWN(0x034c, 0x0573);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(rSI);
	push16(rDI);
	IC(5);
	CALL_OWN(0x034c, 0x057c);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = rSI;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x3f);
	push16(rAX);
	push16(rDI);
	IC(7);
	CALL_OWN(0x034c, 0x0589);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(5);
	return retf();
}

/* 3d80:0590: a filled round shape drawn row by row through 054a */
int rw_fx_0590(void)
{
	enter(0x2);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x05a1);
	rAX = BPW(0x10);
	SET_DGW(0xee8a, rAX);
	rAX = BPW(0x6);
	SET_DGW(0xee86, rAX);
	rAX = BPW(0x8);
	SET_DGW(0xee88, rAX);
	rAX = BPW(0xc);
	SET_DGW(0xee7e, rAX);
	rAX = BPW(0xe);
	SET_DGW(0xee80, rAX);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rDI = rAX;
	SET_BPW(-0x2, 0x0);
	IC(16);
	goto L_05ff;
L_05cf:;
	{ (void)alu_logic((uint32_t)(rSI) & (uint32_t)(0x1), 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_05e7;
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x3f);
	push16(rAX);
	IC(8);
	CALL_OWN(0x054a, 0x05e4);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_05e7:;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x38);
	IC(7);
	if (cond(14))
		goto L_05ff;
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_sub(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	IC(5);
L_05ff:;
	{ (void)alu_sub(rSI, rDI, 0, 2, 0x38); }
	IC(2);
	if (cond(14)) {
		LOOP(0x05cf);
		goto L_05cf;
	}
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x3f);
	push16(rAX);
	IC(8);
	CALL_OWN(0x054a, 0x0612);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_0617;
L_0617:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 3d80:061b: one pixel pair of a ring: placed by 0a4e, each pixel looked at (eef8) and handed to the callback (ee82) */
int rw_fx_061b(void)
{
	enter(0x6);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x062c);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(11);
	CALL_OWN(0x0a4e, 0x0641);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffe));
	push16(rAX);
	push16(BPW(0x8));
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x3f);
	push16(rAX);
	IC(14);
	CALL_OWN(0x0a4e, 0x065c);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rAX = BPW(-0x6);
	{ (void)alu_sub(rAX, DGW(0xef40), 0, 2, 0x3f); }
	IC(4);
	if (cond(12))
		goto L_0671;
	rAX = BPW(-0x6);
	{ (void)alu_sub(rAX, DGW(0xef38), 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_0674;
L_0671:;
	IC(1);
	goto L_07ac;
L_0674:;
	rAX = BPW(-0x2);
	{ (void)alu_sub(rAX, DGW(0xef42), 0, 2, 0x30); }
	IC(3);
	if (cond(13))
		goto L_06d7;
	(void)alu_sub(DGW(0x510e), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_06c6;
	rAX = DGW(0xef42);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x2), 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rDX = DGW(0xef3c);
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x0);
	rSI = rDX;
	IC(7);
	goto L_06c0;
L_0695:;
	push16(BPW(-0x6));
	push16(rSI);
	IC(3);
	CALLF_PTR(0xeef8, 0x069d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDI = rAX;
	{ (void)alu_sub(rDI, DGW(0xee7e), 0, 2, 0x3f); }
	IC(4);
	if (cond(12))
		goto L_06ae;
	{ (void)alu_sub(rDI, DGW(0xee80), 0, 2, 0x3f); }
	IC(2);
	if (cond(14))
		goto L_06bb;
L_06ae:;
	push16(BPW(-0x6));
	push16(rSI);
	IC(3);
	CALLF_PTR(0xee82, 0x06b6);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_06bf;
L_06bb:;
	rSI = DGW(0xef3c);
	IC(1);
L_06bf:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_06c0:;
	{ (void)alu_sub(rSI, DGW(0xef3c), 0, 2, 0x3f); }
	IC(2);
	if (cond(14)) {
		LOOP(0x0695);
		goto L_0695;
	}
L_06c6:;
	rAX = DGW(0xef42);
	SET_BPW(-0x2, rAX);
	rAX = BPW(-0x2);
	{ (void)alu_sub(rAX, BPW(-0x4), 0, 2, 0x3f); }
	IC(5);
	if (cond(14))
		goto L_06d7;
	IC(1);
	goto L_07ac;
L_06d7:;
	rAX = BPW(-0x4);
	{ (void)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x38); }
	IC(3);
	if (cond(14))
		goto L_0738;
	(void)alu_sub(DGW(0x510e), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_0728;
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xef42), 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rSI = rAX;
	IC(6);
	goto L_0722;
L_06f7:;
	push16(BPW(-0x6));
	push16(rSI);
	IC(3);
	CALLF_PTR(0xeef8, 0x06ff);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDI = rAX;
	{ (void)alu_sub(rDI, DGW(0xee7e), 0, 2, 0x3f); }
	IC(4);
	if (cond(12))
		goto L_0710;
	{ (void)alu_sub(rDI, DGW(0xee80), 0, 2, 0x3f); }
	IC(2);
	if (cond(14))
		goto L_071d;
L_0710:;
	push16(BPW(-0x6));
	push16(rSI);
	IC(3);
	CALLF_PTR(0xee82, 0x0718);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_0721;
L_071d:;
	rSI = DGW(0xef42);
	IC(1);
L_0721:;
	rSI = (uint16_t)alu_dec(rSI, 2, 0x0);
	IC(1);
L_0722:;
	{ (void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x3f); }
	IC(2);
	if (cond(13)) {
		LOOP(0x06f7);
		goto L_06f7;
	}
L_0728:;
	rAX = DGW(0xef3c);
	SET_BPW(-0x4, rAX);
	rAX = BPW(-0x2);
	{ (void)alu_sub(rAX, BPW(-0x4), 0, 2, 0x3f); }
	IC(5);
	if (cond(14))
		goto L_0738;
	IC(1);
	goto L_07ac;
L_0738:;
	IC(1);
	goto L_0769;
L_073a:;
	push16(BPW(-0x6));
	push16(BPW(-0x2));
	IC(3);
	CALLF_PTR(0xeef8, 0x0744);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDI = rAX;
	{ (void)alu_sub(rDI, DGW(0xee7e), 0, 2, 0x3f); }
	IC(4);
	if (cond(12))
		goto L_0755;
	{ (void)alu_sub(rDI, DGW(0xee80), 0, 2, 0x3f); }
	IC(2);
	if (cond(14))
		goto L_0767;
L_0755:;
	push16(BPW(-0x6));
	push16(BPW(-0x2));
	IC(3);
	CALLF_PTR(0xee82, 0x075f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(3);
	goto L_0769;
L_0767:;
	IC(1);
	goto L_0771;
L_0769:;
	rAX = BPW(-0x2);
	{ (void)alu_sub(rAX, BPW(-0x4), 0, 2, 0x3f); }
	IC(3);
	if (cond(14)) {
		LOOP(0x073a);
		goto L_073a;
	}
L_0771:;
	IC(1);
	goto L_07a2;
L_0773:;
	push16(BPW(-0x6));
	push16(BPW(-0x4));
	IC(3);
	CALLF_PTR(0xeef8, 0x077d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDI = rAX;
	{ (void)alu_sub(rDI, DGW(0xee7e), 0, 2, 0x3f); }
	IC(4);
	if (cond(12))
		goto L_078e;
	{ (void)alu_sub(rDI, DGW(0xee80), 0, 2, 0x3f); }
	IC(2);
	if (cond(14))
		goto L_07a0;
L_078e:;
	push16(BPW(-0x6));
	push16(BPW(-0x4));
	IC(3);
	CALLF_PTR(0xee82, 0x0798);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(3);
	goto L_07a2;
L_07a0:;
	IC(1);
	goto L_07aa;
L_07a2:;
	rAX = BPW(-0x4);
	{ (void)alu_sub(rAX, BPW(-0x2), 0, 2, 0x3f); }
	IC(3);
	if (cond(13)) {
		LOOP(0x0773);
		goto L_0773;
	}
L_07aa:;
	IC(1);
	goto L_07ac;
L_07ac:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 3d80:07b0: 061b for the four mirror images, for 07f6 */
int rw_fx_07b0(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(8, 0x07c6);
	push16(rDI);
	push16(rSI);
	IC(4);
	CALL_OWN(0x061b, 0x07cc);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x3f);
	push16(rAX);
	push16(rSI);
	IC(7);
	CALL_OWN(0x061b, 0x07d9);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(rSI);
	push16(rDI);
	IC(5);
	CALL_OWN(0x061b, 0x07e2);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = rSI;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x3f);
	push16(rAX);
	push16(rDI);
	IC(7);
	CALL_OWN(0x061b, 0x07ef);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(5);
	return retf();
}

/* 3d80:07f6: a ring drawn through 07b0 */
int rw_fx_07f6(void)
{
	enter(0x2);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0807);
	rAX = BPW(0x6);
	SET_DGW(0xee86, rAX);
	rAX = BPW(0x8);
	SET_DGW(0xee88, rAX);
	rDX = BPW(0x12);
	rAX = BPW(0x10);
	SET_DGW(0xee84, rDX);
	SET_DGW(0xee82, rAX);
	rAX = BPW(0xc);
	SET_DGW(0xee7e, rAX);
	rAX = BPW(0xe);
	SET_DGW(0xee80, rAX);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rDI = rAX;
	SET_BPW(-0x2, 0x0);
	IC(18);
	goto L_086c;
L_083c:;
	{ (void)alu_logic((uint32_t)(rSI) & (uint32_t)(0x1), 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_0854;
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x3f);
	push16(rAX);
	IC(8);
	CALL_OWN(0x07b0, 0x0851);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_0854:;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x38);
	IC(7);
	if (cond(14))
		goto L_086c;
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_sub(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	IC(5);
L_086c:;
	{ (void)alu_sub(rSI, rDI, 0, 2, 0x38); }
	IC(2);
	if (cond(14)) {
		LOOP(0x083c);
		goto L_083c;
	}
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x3f);
	push16(rAX);
	IC(8);
	CALL_OWN(0x07b0, 0x087f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(5);
	return retf();
}

/* 3d80:0886: one row of a disc: placed by 0a4e, its pixels handed to the callback (ee82) */
int rw_fx_0886(void)
{
	enter(0x6);
	push16(rSI);
	push16(rDI);
	rDI = BPW(0x6);
	STACK_CHECK(6, 0x089a);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(BPW(0x8));
	push16(rDI);
	IC(11);
	CALL_OWN(0x0a4e, 0x08ad);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffe));
	push16(rAX);
	push16(BPW(0x8));
	rAX = rDI;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x3f);
	push16(rAX);
	IC(14);
	CALL_OWN(0x0a4e, 0x08c7);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rAX = BPW(-0x6);
	{ (void)alu_sub(rAX, DGW(0xef40), 0, 2, 0x3f); }
	IC(4);
	if (cond(12))
		goto L_08dc;
	rAX = BPW(-0x6);
	{ (void)alu_sub(rAX, DGW(0xef38), 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_08df;
L_08dc:;
	IC(1);
	goto L_0980;
L_08df:;
	rAX = BPW(-0x2);
	{ (void)alu_sub(rAX, DGW(0xef42), 0, 2, 0x30); }
	IC(3);
	if (cond(13))
		goto L_0922;
	(void)alu_sub(DGW(0x510e), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_0912;
	rAX = DGW(0xef42);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x2), 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rDX = DGW(0xef3c);
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x0);
	rSI = rDX;
	IC(7);
	goto L_090c;
L_0900:;
	push16(BPW(-0x6));
	push16(rSI);
	IC(3);
	CALLF_PTR(0xee82, 0x0908);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_090c:;
	{ (void)alu_sub(rSI, DGW(0xef3c), 0, 2, 0x3f); }
	IC(2);
	if (cond(14)) {
		LOOP(0x0900);
		goto L_0900;
	}
L_0912:;
	rAX = DGW(0xef42);
	SET_BPW(-0x2, rAX);
	rAX = BPW(-0x2);
	{ (void)alu_sub(rAX, BPW(-0x4), 0, 2, 0x3f); }
	IC(5);
	if (cond(14))
		goto L_0922;
	IC(1);
	goto L_0980;
L_0922:;
	rAX = BPW(-0x4);
	{ (void)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x38); }
	IC(3);
	if (cond(14))
		goto L_0964;
	(void)alu_sub(DGW(0x510e), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_0954;
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xef42), 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rSI = rAX;
	IC(6);
	goto L_094e;
L_0942:;
	push16(BPW(-0x6));
	push16(rSI);
	IC(3);
	CALLF_PTR(0xee82, 0x094a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = (uint16_t)alu_dec(rSI, 2, 0x0);
	IC(2);
L_094e:;
	{ (void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x3f); }
	IC(2);
	if (cond(13)) {
		LOOP(0x0942);
		goto L_0942;
	}
L_0954:;
	rAX = DGW(0xef3c);
	SET_BPW(-0x4, rAX);
	rAX = BPW(-0x2);
	{ (void)alu_sub(rAX, BPW(-0x4), 0, 2, 0x3f); }
	IC(5);
	if (cond(14))
		goto L_0964;
	IC(1);
	goto L_0980;
L_0964:;
	IC(1);
	goto L_0976;
L_0966:;
	push16(BPW(-0x6));
	push16(BPW(-0x2));
	IC(3);
	CALLF_PTR(0xee82, 0x0970);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(2);
L_0976:;
	rAX = BPW(-0x2);
	{ (void)alu_sub(rAX, BPW(-0x4), 0, 2, 0x3f); }
	IC(3);
	if (cond(14)) {
		LOOP(0x0966);
		goto L_0966;
	}
	IC(1);
	goto L_0980;
L_0980:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 3d80:0984: 0886 for the four mirror images, for 09ca */
int rw_fx_0984(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(8, 0x099a);
	push16(rDI);
	push16(rSI);
	IC(4);
	CALL_OWN(0x0886, 0x09a0);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x3f);
	push16(rAX);
	push16(rSI);
	IC(7);
	CALL_OWN(0x0886, 0x09ad);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(rSI);
	push16(rDI);
	IC(5);
	CALL_OWN(0x0886, 0x09b6);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = rSI;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x3f);
	push16(rAX);
	push16(rDI);
	IC(7);
	CALL_OWN(0x0886, 0x09c3);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(5);
	return retf();
}

/* 3d80:09ca: a disc of radius r round (x, y), each pixel through the callback (ee82; explode_undot clears an explosion this way) */
int rw_fx_09ca(void)
{
	enter(0x2);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x09db);
	rAX = BPW(0x6);
	SET_DGW(0xee86, rAX);
	rAX = BPW(0x8);
	SET_DGW(0xee88, rAX);
	rDX = BPW(0xe);
	rAX = BPW(0xc);
	SET_DGW(0xee84, rDX);
	SET_DGW(0xee82, rAX);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rDI = rAX;
	SET_BPW(-0x2, 0x0);
	IC(14);
	goto L_0a34;
L_0a04:;
	{ (void)alu_logic((uint32_t)(rSI) & (uint32_t)(0x1), 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_0a1c;
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x3f);
	push16(rAX);
	IC(8);
	CALL_OWN(0x0984, 0x0a19);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_0a1c:;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x38);
	IC(7);
	if (cond(14))
		goto L_0a34;
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_sub(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	IC(5);
L_0a34:;
	{ (void)alu_sub(rSI, rDI, 0, 2, 0x38); }
	IC(2);
	if (cond(14)) {
		LOOP(0x0a04);
		goto L_0a04;
	}
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x3f);
	push16(rAX);
	IC(8);
	CALL_OWN(0x0984, 0x0a47);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(5);
	return retf();
}

/* 3e2e:0021: for the current one of the records at e344 (0x34 bytes each): a sound (4681:0007), 3a22:04b2 (which also hurts tanks in explode_rays), 2b26:0fe8 and 015a */
int rw_snd_0021(void)
{
	enter(0x6);
	STACK_CHECK(3, 0x0030);
	rBX = DGW(0xe344);
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x120e))));
	SET_BPW(-0x2, rAX);
	rAX = DGW(0xe1e4);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0xe1e6)), 2, 0x3f);
	IC(7);
	if (cond(4))
		goto L_0097;
	(void)alu_sub(DGW(0xe1e8), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_007c;
	push16(0xa);
	push16(0x3e8);
	IC(3);
	CALLF(0x4681, 0x0007, 0x0058);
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
	CALLF(0x3a22, 0x04b2, 0x0077);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	leave();
	IC(3);
	return retf();
L_007c:;
	push16(0x1);
	les_bx_ds(0xe1e4);
	push16(ESW(0xa2));
	push16(DGW(0xe1e6));
	push16(DGW(0xe1e4));
	IC(6);
	CALLF(0x2b26, 0x0fe8, 0x0094);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(1);
L_0097:;
	push16(0);
	push16(BPW(-0x2));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(7);
	CALL_OWN(0x015a, 0x00a7);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	leave();
	IC(3);
	return retf();
}

/* 3e2e:00ae: the colours for 015a (set-colour ef08 twice, the range eefc) */
int rw_snd_00ae(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x00bd);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_00da;
L_00c1:;
	push16(0);
	push16(0);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x3f, 2, 0x21);
	rBX = 0x13;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(6); BAIL_RW(0x00ce); }
	push16(rAX);
	push16(rSI);
	IC(10);
	CALLF_PTR(0xef08, 0x00d6);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_00da:;
	{ (void)alu_sub(rSI, 0x14, 0, 2, 0x3e); }
	IC(2);
	if (cond(12)) {
		LOOP(0x00c1);
		goto L_00c1;
	}
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0102;
L_00e3:;
	push16(0);
	push16(0);
	rAX = 0x13;
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x1e);
	rAX = (uint16_t)alu_imul(rAX, 0x3f, 2, 0x21);
	rBX = 0x13;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(7); BAIL_RW(0x00f3); }
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0014));
	push16(rAX);
	IC(12);
	CALLF_PTR(0xef08, 0x00fe);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_0102:;
	{ (void)alu_sub(rSI, 0x14, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x00e3);
		goto L_00e3;
	}
	push16(0x28);
	push16(0xc8);
	IC(3);
	CALLF_PTR(0xeefc, 0x0110);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_0115;
L_0115:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 3e2e:0118: a pixel whose colour is in the range ee8c..ee8e gets its sky back (sky_point) */
int rw_snd_0118(void)
{
	enter(0x2);
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(7, 0x012f);
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF_PTR(0xeef8, 0x0135);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	rAX = DGW(0xee8c);
	{ (void)alu_sub(rAX, BPW(-0x2), 0, 2, 0x3f); }
	IC(5);
	if (cond(15))
		goto L_0156;
	rAX = BPW(-0x2);
	{ (void)alu_sub(rAX, DGW(0xee8e), 0, 2, 0x3f); }
	IC(3);
	if (cond(15))
		goto L_0156;
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF(0x33d2, 0x1519, 0x0153);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_0156:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 3e2e:015a: puffs round a point in a colour, with sounds and waits (used by tank_death) */
int rw_snd_015a(void)
{
	enter(0x10);
	push16(rSI);
	push16(rDI);
	rDI = BPW(0xa);
	STACK_CHECK(6, 0x016e);
	IC(1);
	CALLF(0x22f6, 0x0220, 0x0173);
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0182;
	push16(0x64);
	IC(2);
	CALLF(0x0110, 0xa281, 0x0181);
	rCX = pop16();
	IC(1);
L_0182:;
	IC(2);
	CALL_OWN(0x00ae, 0x0186);
	{ (void)alu_sub(rDI, DGW(0x1276), 0, 2, 0x30); }
	IC(2);
	if (cond(12))
		goto L_01a7;
	rAX = DGW(0x5104);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0x5106)), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_01a7;
	push16(rDI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(6);
	CALL_OWN(0x03e3, 0x01a1);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(2);
	goto L_02bf;
L_01a7:;
	{ (void)alu_sub(rDI, 0x28, 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_01b3;
	SET_BPW(-0x4, 0x1);
	IC(2);
	goto L_01b8;
L_01b3:;
	SET_BPW(-0x4, 0x2);
	IC(1);
L_01b8:;
	rSI = 0x1;
	IC(2);
	goto L_0203;
L_01bd:;
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_01d6;
	{ uint32_t A = SSA(rBP - 0x4); (void)alu_logic((uint32_t)(rds16(A)) & (uint32_t)(rSI), 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_01cd;
	push16(0x64);
	IC(2);
	goto L_01d0;
L_01cd:;
	push16(0xc8);
	IC(1);
L_01d0:;
	IC(1);
	CALLF(0x0110, 0xa281, 0x01d5);
	rCX = pop16();
	IC(1);
L_01d6:;
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x14, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rDI, 2))) { IC(3); BAIL_RW(0x01dc); }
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
	CALLF(0x3d80, 0x0590, 0x01fd);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rSI = (uint16_t)alu_add(rSI, BPW(-0x4), 0, 2, 0x0);
	IC(2);
L_0203:;
	{ (void)alu_sub(rSI, rDI, 0, 2, 0x38); }
	IC(2);
	if (cond(14)) {
		LOOP(0x01bd);
		goto L_01bd;
	}
	{ (void)alu_sub(rDI, 0x1e, 0, 2, 0x38); }
	IC(2);
	if (cond(15))
		goto L_020f;
	IC(1);
	goto L_029e;
L_020f:;
	rSI = 0x1;
	IC(2);
	goto L_025f;
L_0214:;
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0245;
	rAX = rSI;
	rBX = 0xa;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(3); BAIL_RW(0x0221); }
	{ (void)alu_sub(rDX, 0x5, 0, 2, 0x3f); }
	IC(6);
	if (cond(5))
		goto L_0230;
	push16(0x64);
	IC(2);
	CALLF(0x0110, 0xa281, 0x022f);
	rCX = pop16();
	IC(1);
L_0230:;
	rAX = rSI;
	rBX = 0xa;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(3); BAIL_RW(0x0236); }
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(rDX), 2, 0x3f);
	IC(6);
	if (cond(5))
		goto L_0245;
	push16(0xc8);
	IC(2);
	CALLF(0x0110, 0xa281, 0x0244);
	rCX = pop16();
	IC(1);
L_0245:;
	push16(0x28);
	push16(0xc8);
	IC(3);
	CALLF_PTR(0xef04, 0x024e);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(0x5);
	IC(3);
	CALLF(0x0110, 0x9af6, 0x0258);
	rCX = pop16();
	IC(2);
	CALLF(0x22f6, 0x0220, 0x025e);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_025f:;
	{ (void)alu_sub(rSI, 0x32, 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0214);
		goto L_0214;
	}
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0270;
	IC(1);
	CALLF(0x4681, 0x0168, 0x0270);
L_0270:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0283;
L_0274:;
	push16(0);
	push16(0);
	push16(0);
	push16(rSI);
	IC(5);
	CALLF_PTR(0xef08, 0x027f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_0283:;
	{ (void)alu_sub(rSI, 0x19, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0274);
		goto L_0274;
	}
	push16(0x28);
	push16(0xc8);
	IC(3);
	CALLF_PTR(0xeefc, 0x0291);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(0x14);
	IC(3);
	CALLF(0x0110, 0x9af6, 0x029b);
	rCX = pop16();
	IC(2);
	goto L_02aa;
L_029e:;
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_02aa;
	IC(1);
	CALLF(0x4681, 0x0168, 0x02aa);
L_02aa:;
	push16(0x33d2);
	push16(0x1519);
	push16(rDI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(6);
	CALLF(0x3d80, 0x09ca, 0x02bc);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	IC(1);
L_02bf:;
	push16(rDI);
	push16(BPW(0x6));
	IC(3);
	CALLF(0x173c, 0x0078, 0x02c8);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(3);
	goto L_0380;
L_02d0:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xd580)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x1e); }
	IC(4);
	if (cond(5))
		goto L_02e0;
	IC(1);
	goto L_037f;
L_02e0:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd578)))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x21);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd576)))));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(9);
	CALLF(0x3d80, 0x002b, 0x02ff);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x1c), 1);
	IC(5);
	CALLF(0x0110, 0x0fc8, 0x0310);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x20);
	x87_fst_m64(SSA(rBP - 0xe), 1);
	SET_BPW(-0x6, rDI);
	x87_fild_m16(SSA(rBP - 0x6));
	x87_op_m64(X87_COMP, SSA(rBP - 0xe));
	x87_fstsw_m(SSA(rBP - 0x6));
	rAX = BPW(-0x6);
	exec_sahf();
	IC(11);
	if (cond(6))
		goto L_037f;
	SET_BPW(-0x6, rDI);
	x87_fild_m16(SSA(rBP - 0x6));
	x87_op_m64(X87_SUB, SSA(rBP - 0xe));
	x87_op_m32(X87_MUL, DSA(0x683c));
	SET_BPW(-0x6, rDI);
	x87_fild_m16(SSA(rBP - 0x6));
	x87_reg(6, 0xf9);
	IC(8);
	GAME_STACK_PUSHED(0x034f); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	SET_BPW(-0x10, rAX);
	rAX = DGW(0xe344);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	alu_mul1(1, BPW(-0x10), 2, 0x0);
	SET_BPW(-0x10, rAX);
	(void)alu_sub(BPW(-0x10), 0x64, 0, 2, 0x38);
	IC(7);
	if (cond(14))
		goto L_0367;
	SET_BPW(-0x10, 0x6e);
	IC(1);
L_0367:;
	push16(0x1);
	push16(BPW(-0x10));
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x3f);
	push16(sDS);
	push16(rAX);
	IC(8);
	CALLF(0x3a22, 0x04b2, 0x037c);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_037f:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0380:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_0389;
	IC(1);
	LOOP(0x02d0);
	goto L_02d0;
L_0389:;
	IC(1);
	CALLF(0x22f6, 0x0220, 0x038e);
	(void)alu_sub(BPW(0xc), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0399;
	IC(1);
	CALLF(0x173c, 0x0238, 0x0399);
L_0399:;
	IC(1);
	goto L_039b;
L_039b:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 3e2e:039f: a pixel in the colour ee8a (putpixel eef4) */
int rw_snd_039f(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(8, 0x03b5);
	rAX = rSI;
	rAX = (uint16_t)alu_sub(rAX, DGW(0xee90), 0, 2, 0x0);
	les_bx_ds(0x5104);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_sub(rAX, DGW(0xee92), 0, 2, 0x0);
	alu_mul1(1, DGW(0xe51e), 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAH = (uint8_t)(0x0);
	rAX = (uint16_t)alu_add(rAX, 0xc8, 0, 2, 0x3f);
	push16(rAX);
	push16(rDI);
	push16(rSI);
	IC(15);
	CALLF_PTR(0xeef4, 0x03dc);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(5);
	return retf();
}

/* 3e2e:03e3: an effect with sounds, a ring (3d80:07f6) and a disc (3d80:09ca), waiting on the keyboard check */
int rw_snd_03e3(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rDI = BPW(0xa);
	STACK_CHECK(7, 0x03f6);
	push16(sDS);
	push16(0xee92);
	push16(sDS);
	push16(0xee90);
	rAX = rDI;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(13);
	CALLF(0x3edc, 0x00a1, 0x0413);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x0);
	rSI = 0x1;
	IC(3);
	goto L_0463;
L_041b:;
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_043b;
	rAX = rSI;
	rBX = 0x2;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(3); BAIL_RW(0x0428); }
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(rDX), 2, 0x3f);
	IC(6);
	if (cond(4))
		goto L_0432;
	push16(0x64);
	IC(2);
	goto L_0435;
L_0432:;
	push16(0xc8);
	IC(1);
L_0435:;
	IC(1);
	CALLF(0x0110, 0xa281, 0x043a);
	rCX = pop16();
	IC(1);
L_043b:;
	push16(0x3e2e);
	push16(0x39f);
	push16(0xef);
	push16(0xc8);
	push16(rSI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(8);
	CALLF(0x3d80, 0x07f6, 0x0453);
	rSP = (uint16_t)alu_add(rSP, 0xe, 0, 2, 0x3f);
	push16(0x28);
	push16(0xc8);
	IC(4);
	CALLF_PTR(0xef04, 0x045f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_0463:;
	{ (void)alu_sub(rSI, rDI, 0, 2, 0x38); }
	IC(2);
	if (cond(14)) {
		LOOP(0x041b);
		goto L_041b;
	}
	rSI = 0x1;
	IC(2);
	goto L_04b7;
L_046c:;
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_049d;
	rAX = rSI;
	rBX = 0xa;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(3); BAIL_RW(0x0479); }
	{ (void)alu_sub(rDX, 0x5, 0, 2, 0x3f); }
	IC(6);
	if (cond(5))
		goto L_0488;
	push16(0x64);
	IC(2);
	CALLF(0x0110, 0xa281, 0x0487);
	rCX = pop16();
	IC(1);
L_0488:;
	rAX = rSI;
	rBX = 0xa;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(3); BAIL_RW(0x048e); }
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(rDX), 2, 0x3f);
	IC(6);
	if (cond(5))
		goto L_049d;
	push16(0xc8);
	IC(2);
	CALLF(0x0110, 0xa281, 0x049c);
	rCX = pop16();
	IC(1);
L_049d:;
	push16(0x28);
	push16(0xc8);
	IC(3);
	CALLF_PTR(0xef04, 0x04a6);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(0x5);
	IC(3);
	CALLF(0x0110, 0x9af6, 0x04b0);
	rCX = pop16();
	IC(2);
	CALLF(0x22f6, 0x0220, 0x04b6);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_04b7:;
	{ (void)alu_sub(rSI, 0x64, 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x046c);
		goto L_046c;
	}
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_04c8;
	IC(1);
	CALLF(0x4681, 0x0168, 0x04c8);
L_04c8:;
	rSI = 0xc8;
	IC(2);
	goto L_0500;
L_04cd:;
	SET_DGW(0xee8c, rSI);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0004));
	SET_DGW(0xee8e, rAX);
	push16(0x3e2e);
	push16(0x118);
	push16(rDI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(9);
	CALLF(0x3d80, 0x09ca, 0x04e9);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(0x28);
	push16(0xc8);
	IC(4);
	CALLF_PTR(0xef04, 0x04f5);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	CALLF(0x22f6, 0x0220, 0x04fd);
	rSI = (uint16_t)alu_add(rSI, 0x4, 0, 2, 0x0);
	IC(1);
L_0500:;
	{ (void)alu_sub(rSI, 0xf0, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x04cd);
		goto L_04cd;
	}
	IC(1);
	goto L_0508;
L_0508:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}
