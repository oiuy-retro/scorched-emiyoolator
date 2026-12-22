/*
 * Rewritten functions of the tank shapes (3ae4, tools/names.txt
 * "tank_shape"), the tank drawing (3a22, "tank": turret and shield) and the
 * mouse (45f7). See rewrite_impl.h for how they still work on the simulated
 * machine.
 *
 * The functions were drafted from the translated code by
 * tools/rw_from_gen.py (the same instructions, with the game's variables by
 * name and the original's jumps kept as labels named by its addresses) and
 * then read over. The hooks of hal.c (the bigger pieces' tanks, turret,
 * preview and mouse clamps) stay where the original has them. The
 * original's names are unknown, so the functions keep their addresses; the
 * note on each says what it does as far as its calls show.
 */
#include "rewrite_impl.h"
#include "dg_names.h"
#include "hal.h"
#include "x87.h"

/* 3a22:0007: a tank drawn: its shape (3ae4:0335), turret (0526), shield (091b) and 08d5 */
int rw_tank_0007(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	rSI = BPW(0xc);
	STACK_CHECK(6, 0x0019);
	push16(rSI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALLF(0x3ae4, 0x0335, 0x0025);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	(void)alu_sub(BPW(0xa), 0x1, 0, 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_0081;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0012)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(3);
	if (cond(4))
		goto L_0081;
	les_bx(0x6);
	rAX = ESW(0x1a);
	rAX = (uint16_t)alu_add(rAX, 0x4, 0, 2, 0x0);
	push16(rAX);
	push16(0);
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
	IC(24);
	CALL_OWN(0x08d5, 0x007e);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	IC(1);
L_0081:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x000c)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_00cb;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_009e;
	push16(0x78);
	les_bx(0x6);
	rAX = ESW(0x1a);
	rAX = (uint16_t)alu_add(rAX, 0x6, 0, 2, 0x0);
	push16(rAX);
	IC(6);
	goto L_00ab;
L_009e:;
	les_bx(0x6);
	rAX = ESW(0x1a);
	rAX = (uint16_t)alu_add(rAX, 0x6, 0, 2, 0x0);
	push16(rAX);
	push16(0x78);
	IC(5);
L_00ab:;
	les_bx(0x6);
	rAX = ESW(0x10);
	les_bx(0x6);
	rAX = (uint16_t)alu_sub(rAX, ESW(0xa), 0, 2, 0x3f);
	push16(rAX);
	les_bx(0x6);
	push16(ESW(0xe));
	IC(10);
	CALL_OWN(0x0526, 0x00c6);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_00ee;
L_00cb:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x2b26, 0x121f, 0x00d6);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(14))
		goto L_00ec;
	push16(rSI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(6);
	CALL_OWN(0x091b, 0x00e9);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(1);
L_00ec:;
	IC(1);
	goto L_00ee;
L_00ee:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 3a22:00f1: a pixel given its sky back unless it is in a colour of the tank's (getpixel eef8, sky_point) */
int rw_tank_00f1(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(8, 0x0107);
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF_PTR(0xeef8, 0x010d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, DGW(0xee48), 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_0120;
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF(0x33d2, 0x1519, 0x011d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_0120:;
	IC(1);
	goto L_0122;
L_0122:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 3a22:0126: a pixel of the turret: read (getpixel eef8) and put (putpixel eef4) */
int rw_tank_0126(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(8, 0x013c);
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF_PTR(0xeef8, 0x0142);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x69, 0, 2, 0x3f); }
	IC(3);
	if (cond(2))
		goto L_0157;
	push16(DGW(0xee48));
	push16(rDI);
	push16(rSI);
	IC(4);
	CALLF_PTR(0xeef4, 0x0154);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(1);
L_0157:;
	IC(1);
	goto L_0159;
L_0159:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 3a22:015d: a tank taken away: redrawn (0007), its turret's line (path_follow) and shield (091b) */
int rw_tank_015d(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x016b);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0012)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_01e8;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0014)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_01e8;
	les_bx(0x6);
	rAX = ESW(0x12);
	SET_DGW(0xee4a, rAX);
	les_bx(0x6);
	rAX = ESW(0x14);
	SET_DGW(0xee4c, rAX);
	les_bx(0x6);
	rAX = ESW(0x1a);
	rAX = (uint16_t)alu_add(rAX, 0x4, 0, 2, 0x0);
	SET_DGW(0xee4e, rAX);
	SET_DGW(0xee50, 0x78);
	push16(0x3a22);
	push16(0x3ed);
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
	IC(30);
	CALLF(0x182b, 0x0733, 0x01e5);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	IC(1);
L_01e8:;
	push16(0x1);
	push16(0);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(6);
	CALL_OWN(0x0007, 0x01f6);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALLF(0x2b26, 0x121f, 0x0204);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(14))
		goto L_021b;
	push16(0x1);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(6);
	CALL_OWN(0x091b, 0x0218);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(1);
L_021b:;
	rBP = pop16();
	IC(2);
	return retf();
}

/* 3a22:021f: the turret's line worked out with sin and cos (path_follow with a pixel routine) */
int rw_tank_021f(void)
{
	enter(0xe);
	STACK_CHECK(3, 0x022e);
	les_bx(0x6);
	rAX = ESW(0x92);
	SET_BPW(-0xe, rAX);
	x87_fild_m16(SSA(rBP - 0xe));
	x87_op_m64(X87_MUL, DSA(0x6494));
	x87_fst_m64(SSA(rBP - 0xc), 1);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0094)); (void)alu_sub(rd16(A), 0x1, 0, 2, 0x8); }
	IC(10);
	if (cond(5))
		goto L_02a3;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffe));
	push16(rAX);
	x87_fld_m64(SSA(rBP - 0xc));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x1e), 1);
	IC(11);
	CALLF(0x0110, 0x1204, 0x026f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	x87_reg(1, 0xe0);
	les_bx(0x6);
	rAX = ESW(0x2);
	SET_BPW(-0xe, rAX);
	x87_fild_m16(SSA(rBP - 0xe));
	x87_reg(6, 0xc9);
	IC(8);
	GAME_STACK_PUSHED(0x028b); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	x87_fld_m64(SSA(rBP - 0xc));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x20), 1);
	IC(6);
	CALLF(0x0110, 0x13d1, 0x029e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_02f4;
L_02a3:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffe));
	push16(rAX);
	x87_fld_m64(SSA(rBP - 0xc));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x1e), 1);
	IC(11);
	CALLF(0x0110, 0x1204, 0x02bf);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	x87_reg(1, 0xe0);
	les_bx(0x6);
	rAX = ESW(0x2);
	SET_BPW(-0xe, rAX);
	x87_fild_m16(SSA(rBP - 0xe));
	x87_reg(6, 0xc9);
	IC(8);
	GAME_STACK_PUSHED(0x02db); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	x87_fld_m64(SSA(rBP - 0xc));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x20), 1);
	IC(6);
	CALLF(0x0110, 0x13d1, 0x02ee);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	x87_reg(1, 0xe0);
	IC(2);
L_02f4:;
	les_bx(0x6);
	rAX = ESW(0x2);
	SET_BPW(-0xe, rAX);
	x87_fild_m16(SSA(rBP - 0xe));
	x87_reg(6, 0xc9);
	IC(6);
	GAME_STACK_PUSHED(0x030a); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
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
	IC(14);
	CALLF(0x3edc, 0x00a1, 0x0336);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x0);
	les_bx(0x6);
	rAX = ESW(0x12);
	{ (void)alu_sub(rAX, BPW(-0x2), 0, 2, 0x8); }
	IC(5);
	if (cond(5))
		goto L_0355;
	les_bx(0x6);
	rAX = ESW(0x14);
	{ (void)alu_sub(rAX, BPW(-0x4), 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_0355;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	leave();
	IC(3);
	return retf();
L_0355:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0012)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_03d2;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0014)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_03d2;
	les_bx(0x6);
	rAX = ESW(0x12);
	SET_DGW(0xee4a, rAX);
	les_bx(0x6);
	rAX = ESW(0x14);
	SET_DGW(0xee4c, rAX);
	les_bx(0x6);
	rAX = ESW(0x1a);
	rAX = (uint16_t)alu_add(rAX, 0x4, 0, 2, 0x0);
	SET_DGW(0xee4e, rAX);
	SET_DGW(0xee50, 0x78);
	push16(0x3a22);
	push16(0x3ed);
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
	IC(30);
	CALLF(0x182b, 0x0733, 0x03cf);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	IC(1);
L_03d2:;
	les_bx(0x6);
	rAX = BPW(-0x2);
	SET_ESW(0x12, rAX);
	les_bx(0x6);
	rAX = BPW(-0x4);
	SET_ESW(0x14, rAX);
	rAX = 0x1;
	leave();
	IC(9);
	return retf();
}

/* 3a22:03ed: one pixel of the turret drawn or taken away (the bigger pieces' is hal.c's) */
int rw_tank_03ed(void)
{
	if (unlikely(hal_on) && hal_run(HAL_big_turret))
		return 1;
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(8, 0x0403);
	{ (void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x30); }
	IC(2);
	if (cond(12))
		goto L_040f;
	{ (void)alu_sub(rSI, DGW(0xef3c), 0, 2, 0x38); }
	IC(2);
	if (cond(14))
		goto L_0413;
L_040f:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_0461;
L_0413:;
	(void)alu_sub(DGW(0xee50), 0x78, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0435;
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF_PTR(0xeef8, 0x0420);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, DGW(0xee4e), 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_0433;
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF(0x33d2, 0x1519, 0x0430);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_0433:;
	IC(1);
	goto L_045c;
L_0435:;
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF_PTR(0xeef8, 0x043b);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x4f, 0, 2, 0x3f); }
	IC(3);
	if (cond(6))
		goto L_045c;
	{ (void)alu_sub(rSI, DGW(0xee4a), 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_044f;
	{ (void)alu_sub(rDI, DGW(0xee4c), 0, 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_045c;
L_044f:;
	push16(DGW(0xee50));
	push16(rDI);
	push16(rSI);
	IC(4);
	CALLF_PTR(0xeef4, 0x0459);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(1);
L_045c:;
	rAX = 0x1;
	IC(2);
	goto L_0461;
L_0461:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 3a22:0465: a tank redrawn (0007) */
int rw_tank_0465(void)
{
	enter(0x4);
	push16(rSI);
	STACK_CHECK(4, 0x0475);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_04a7;
L_0479:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xd580)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(4);
	if (cond(4))
		goto L_04a6;
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x3f);
	SET_BPW(-0x2, sDS);
	SET_BPW(-0x4, rAX);
	push16(0);
	push16(0x1);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(11);
	CALL_OWN(0x0007, 0x04a3);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_04a6:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_04a7:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0479);
		goto L_0479;
	}
	IC(1);
	goto L_04af;
L_04af:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* 3a22:04b2: damage to a tank (2b26:0fe8, 32a1:0034) */
int rw_tank_04b2(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	rSI = BPW(0xa);
	STACK_CHECK(6, 0x04c4);
	rAX = DGW(DG_CUR_TANK);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0x5184)), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_04f5;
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
L_04f5:;
	push16(rSI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALLF(0x32a1, 0x0034, 0x0501);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rSI = rAX;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x3f);
	IC(4);
	if (cond(14))
		goto L_0521;
	(void)alu_sub(BPW(0xc), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0521;
	push16(0);
	push16(rSI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALLF(0x2b26, 0x0fe8, 0x051e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(1);
L_0521:;
	IC(1);
	goto L_0523;
L_0523:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 3a22:0526: the turret drawn pixel by pixel in eight directions (getpixel eef8, putpixel eef4, sky_point) */
int rw_tank_0526(void)
{
	enter(0x40);
	push16(rSI);
	push16(rDI);
	rDI = BPW(0x6);
	STACK_CHECK(6, 0x053a);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_05a4;
L_053e:;
	rAX = BPW(0xc);
	SET_BPW(-0x2, rAX);
	rAX = BPW(0xa);
	SET_BPW(-0x4, rAX);
	rAX = BPW(0x8);
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x0);
	SET_BPW(-0x6, rAX);
	SET_BPW(-0x8, rDI);
	(void)alu_sub(BPW(-0x2), 0x78, 0, 2, 0x3f);
	IC(10);
	if (cond(5))
		goto L_0581;
	push16(BPW(-0x6));
	push16(BPW(-0x8));
	IC(3);
	CALLF_PTR(0xeef8, 0x0565);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x69, 0, 2, 0x3f); }
	IC(3);
	if (cond(2))
		goto L_057f;
	push16(BPW(-0x4));
	push16(BPW(-0x6));
	push16(BPW(-0x8));
	IC(4);
	CALLF_PTR(0xeef4, 0x057a);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(2);
	goto L_057f;
L_057f:;
	IC(1);
	goto L_05a3;
L_0581:;
	push16(BPW(-0x6));
	push16(BPW(-0x8));
	IC(3);
	CALLF_PTR(0xeef8, 0x058b);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(-0x2), 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_05a3;
	push16(BPW(-0x6));
	push16(BPW(-0x8));
	IC(3);
	CALLF(0x33d2, 0x1519, 0x059e);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_05a3;
L_05a3:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_05a4:;
	{ (void)alu_sub(rSI, 0x7, 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x053e);
		goto L_053e;
	}
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0685;
L_05ae:;
	rAX = BPW(0xc);
	SET_BPW(-0xa, rAX);
	rAX = BPW(0xa);
	SET_BPW(-0xc, rAX);
	rAX = BPW(0x8);
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x0);
	SET_BPW(-0xe, rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x0);
	SET_BPW(-0x10, rAX);
	(void)alu_sub(BPW(-0xa), 0x78, 0, 2, 0x3f);
	IC(13);
	if (cond(5))
		goto L_05f8;
	push16(BPW(-0xe));
	push16(BPW(-0x10));
	IC(3);
	CALLF_PTR(0xeef8, 0x05dc);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x69, 0, 2, 0x3f); }
	IC(3);
	if (cond(2))
		goto L_05f6;
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	push16(BPW(-0x10));
	IC(4);
	CALLF_PTR(0xeef4, 0x05f1);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(2);
	goto L_05f6;
L_05f6:;
	IC(1);
	goto L_061a;
L_05f8:;
	push16(BPW(-0xe));
	push16(BPW(-0x10));
	IC(3);
	CALLF_PTR(0xeef8, 0x0602);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(-0xa), 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_061a;
	push16(BPW(-0xe));
	push16(BPW(-0x10));
	IC(3);
	CALLF(0x33d2, 0x1519, 0x0615);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_061a;
L_061a:;
	rAX = BPW(0xc);
	SET_BPW(-0x12, rAX);
	rAX = BPW(0xa);
	SET_BPW(-0x14, rAX);
	rAX = BPW(0x8);
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x0);
	SET_BPW(-0x16, rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0xfffe));
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x0);
	SET_BPW(-0x18, rAX);
	(void)alu_sub(BPW(-0x12), 0x78, 0, 2, 0x3f);
	IC(12);
	if (cond(5))
		goto L_0662;
	push16(BPW(-0x16));
	push16(BPW(-0x18));
	IC(3);
	CALLF_PTR(0xeef8, 0x0646);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x69, 0, 2, 0x3f); }
	IC(3);
	if (cond(2))
		goto L_0660;
	push16(BPW(-0x14));
	push16(BPW(-0x16));
	push16(BPW(-0x18));
	IC(4);
	CALLF_PTR(0xeef4, 0x065b);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(2);
	goto L_0660;
L_0660:;
	IC(1);
	goto L_0684;
L_0662:;
	push16(BPW(-0x16));
	push16(BPW(-0x18));
	IC(3);
	CALLF_PTR(0xeef8, 0x066c);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(-0x12), 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_0684;
	push16(BPW(-0x16));
	push16(BPW(-0x18));
	IC(3);
	CALLF(0x33d2, 0x1519, 0x067f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_0684;
L_0684:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0685:;
	{ (void)alu_sub(rSI, 0x6, 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_068d;
	IC(1);
	LOOP(0x05ae);
	goto L_05ae;
L_068d:;
	rSI = 0x5;
	IC(2);
	goto L_0768;
L_0693:;
	rAX = BPW(0xc);
	SET_BPW(-0x1a, rAX);
	rAX = BPW(0xa);
	SET_BPW(-0x1c, rAX);
	rAX = BPW(0x8);
	rAX = (uint16_t)alu_add(rAX, 0xfffa, 0, 2, 0x0);
	SET_BPW(-0x1e, rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x0);
	SET_BPW(-0x20, rAX);
	(void)alu_sub(BPW(-0x1a), 0x78, 0, 2, 0x3f);
	IC(12);
	if (cond(5))
		goto L_06db;
	push16(BPW(-0x1e));
	push16(BPW(-0x20));
	IC(3);
	CALLF_PTR(0xeef8, 0x06bf);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x69, 0, 2, 0x3f); }
	IC(3);
	if (cond(2))
		goto L_06d9;
	push16(BPW(-0x1c));
	push16(BPW(-0x1e));
	push16(BPW(-0x20));
	IC(4);
	CALLF_PTR(0xeef4, 0x06d4);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(2);
	goto L_06d9;
L_06d9:;
	IC(1);
	goto L_06fd;
L_06db:;
	push16(BPW(-0x1e));
	push16(BPW(-0x20));
	IC(3);
	CALLF_PTR(0xeef8, 0x06e5);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(-0x1a), 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_06fd;
	push16(BPW(-0x1e));
	push16(BPW(-0x20));
	IC(3);
	CALLF(0x33d2, 0x1519, 0x06f8);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_06fd;
L_06fd:;
	rAX = BPW(0xc);
	SET_BPW(-0x22, rAX);
	rAX = BPW(0xa);
	SET_BPW(-0x24, rAX);
	rAX = BPW(0x8);
	rAX = (uint16_t)alu_add(rAX, 0xfffa, 0, 2, 0x0);
	SET_BPW(-0x26, rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x0);
	SET_BPW(-0x28, rAX);
	(void)alu_sub(BPW(-0x22), 0x78, 0, 2, 0x3f);
	IC(12);
	if (cond(5))
		goto L_0745;
	push16(BPW(-0x26));
	push16(BPW(-0x28));
	IC(3);
	CALLF_PTR(0xeef8, 0x0729);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x69, 0, 2, 0x3f); }
	IC(3);
	if (cond(2))
		goto L_0743;
	push16(BPW(-0x24));
	push16(BPW(-0x26));
	push16(BPW(-0x28));
	IC(4);
	CALLF_PTR(0xeef4, 0x073e);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(2);
	goto L_0743;
L_0743:;
	IC(1);
	goto L_0767;
L_0745:;
	push16(BPW(-0x26));
	push16(BPW(-0x28));
	IC(3);
	CALLF_PTR(0xeef8, 0x074f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(-0x22), 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_0767;
	push16(BPW(-0x26));
	push16(BPW(-0x28));
	IC(3);
	CALLF(0x33d2, 0x1519, 0x0762);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_0767;
L_0767:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0768:;
	{ (void)alu_sub(rSI, 0x9, 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_0770;
	IC(1);
	LOOP(0x0693);
	goto L_0693;
L_0770:;
	rSI = 0xfff9;
	IC(2);
	goto L_07e0;
L_0775:;
	rAX = BPW(0xc);
	SET_BPW(-0x2a, rAX);
	rAX = BPW(0xa);
	SET_BPW(-0x2c, rAX);
	rAX = BPW(0x8);
	rAX = (uint16_t)alu_add(rAX, 0xfff9, 0, 2, 0x0);
	SET_BPW(-0x2e, rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x0);
	SET_BPW(-0x30, rAX);
	(void)alu_sub(BPW(-0x2a), 0x78, 0, 2, 0x3f);
	IC(12);
	if (cond(5))
		goto L_07bd;
	push16(BPW(-0x2e));
	push16(BPW(-0x30));
	IC(3);
	CALLF_PTR(0xeef8, 0x07a1);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x69, 0, 2, 0x3f); }
	IC(3);
	if (cond(2))
		goto L_07bb;
	push16(BPW(-0x2c));
	push16(BPW(-0x2e));
	push16(BPW(-0x30));
	IC(4);
	CALLF_PTR(0xeef4, 0x07b6);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(2);
	goto L_07bb;
L_07bb:;
	IC(1);
	goto L_07df;
L_07bd:;
	push16(BPW(-0x2e));
	push16(BPW(-0x30));
	IC(3);
	CALLF_PTR(0xeef8, 0x07c7);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(-0x2a), 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_07df;
	push16(BPW(-0x2e));
	push16(BPW(-0x30));
	IC(3);
	CALLF(0x33d2, 0x1519, 0x07da);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_07df;
L_07df:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_07e0:;
	{ (void)alu_sub(rSI, 0x8, 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0775);
		goto L_0775;
	}
	rSI = 0xfffb;
	IC(2);
	goto L_0855;
L_07ea:;
	rAX = BPW(0xc);
	SET_BPW(-0x32, rAX);
	rAX = BPW(0xa);
	SET_BPW(-0x34, rAX);
	rAX = BPW(0x8);
	rAX = (uint16_t)alu_add(rAX, 0xfff8, 0, 2, 0x0);
	SET_BPW(-0x36, rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x0);
	SET_BPW(-0x38, rAX);
	(void)alu_sub(BPW(-0x32), 0x78, 0, 2, 0x3f);
	IC(12);
	if (cond(5))
		goto L_0832;
	push16(BPW(-0x36));
	push16(BPW(-0x38));
	IC(3);
	CALLF_PTR(0xeef8, 0x0816);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x69, 0, 2, 0x3f); }
	IC(3);
	if (cond(2))
		goto L_0830;
	push16(BPW(-0x34));
	push16(BPW(-0x36));
	push16(BPW(-0x38));
	IC(4);
	CALLF_PTR(0xeef4, 0x082b);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(2);
	goto L_0830;
L_0830:;
	IC(1);
	goto L_0854;
L_0832:;
	push16(BPW(-0x36));
	push16(BPW(-0x38));
	IC(3);
	CALLF_PTR(0xeef8, 0x083c);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(-0x32), 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_0854;
	push16(BPW(-0x36));
	push16(BPW(-0x38));
	IC(3);
	CALLF(0x33d2, 0x1519, 0x084f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_0854;
L_0854:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0855:;
	{ (void)alu_sub(rSI, 0x6, 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x07ea);
		goto L_07ea;
	}
	rSI = 0xfffe;
	IC(2);
	goto L_08ca;
L_085f:;
	rAX = BPW(0xc);
	SET_BPW(-0x3a, rAX);
	rAX = BPW(0xa);
	SET_BPW(-0x3c, rAX);
	rAX = BPW(0x8);
	rAX = (uint16_t)alu_add(rAX, 0xfff7, 0, 2, 0x0);
	SET_BPW(-0x3e, rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x0);
	SET_BPW(-0x40, rAX);
	(void)alu_sub(BPW(-0x3a), 0x78, 0, 2, 0x3f);
	IC(12);
	if (cond(5))
		goto L_08a7;
	push16(BPW(-0x3e));
	push16(BPW(-0x40));
	IC(3);
	CALLF_PTR(0xeef8, 0x088b);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0x69, 0, 2, 0x3f); }
	IC(3);
	if (cond(2))
		goto L_08a5;
	push16(BPW(-0x3c));
	push16(BPW(-0x3e));
	push16(BPW(-0x40));
	IC(4);
	CALLF_PTR(0xeef4, 0x08a0);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(2);
	goto L_08a5;
L_08a5:;
	IC(1);
	goto L_08c9;
L_08a7:;
	push16(BPW(-0x3e));
	push16(BPW(-0x40));
	IC(3);
	CALLF_PTR(0xeef8, 0x08b1);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(-0x3a), 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_08c9;
	push16(BPW(-0x3e));
	push16(BPW(-0x40));
	IC(3);
	CALLF(0x33d2, 0x1519, 0x08c4);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_08c9;
L_08c9:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_08ca:;
	{ (void)alu_sub(rSI, 0x3, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x085f);
		goto L_085f;
	}
	IC(1);
	goto L_08d1;
L_08d1:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 3a22:08d5: a line of the tank (path_follow) */
int rw_tank_08d5(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0xa);
	rDI = BPW(0xc);
	STACK_CHECK(8, 0x08eb);
	SET_DGW(0xee4a, rSI);
	SET_DGW(0xee4c, rDI);
	rAX = BPW(0xe);
	SET_DGW(0xee4e, rAX);
	rAX = BPW(0x10);
	SET_DGW(0xee50, rAX);
	push16(0x3a22);
	push16(0x3ed);
	push16(rDI);
	push16(rSI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(13);
	CALLF(0x182b, 0x0733, 0x0912);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	IC(2);
	goto L_0917;
L_0917:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 3a22:091b: a tank's shield, if it has one (09a9) */
int rw_tank_091b(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0929);
	les_bx(0x6);
	rAX = ESW(0x1a);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x0);
	SET_DGW(0xee48, rAX);
	(void)alu_sub(BPW(0xa), 0x0, 0, 2, 0x3f);
	IC(6);
	if (cond(4))
		goto L_0944;
	push16(0x3a22);
	push16(0xf1);
	IC(3);
	goto L_094a;
L_0944:;
	push16(0x3a22);
	push16(0x126);
	IC(2);
L_094a:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALL_OWN(0x09a9, 0x0955);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 3a22:09a9: a shield drawn as a circle (3d80:026f) */
int rw_tank_09a9(void)
{
	enter(0x6);
	STACK_CHECK(3, 0x09b8);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x2b26, 0x121f, 0x09c3);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_09cc;
	leave();
	IC(2);
	return retf();
L_09cc:;
	rAX = DGW(0x510e);
	SET_BPW(-0x2, rAX);
	les_bx(0x6);
	rDX = ESW(0xc8);
	rAX = ESW(0xc6);
	SET_BPW(-0x4, rDX);
	SET_BPW(-0x6, rAX);
	rDX = BPW(-0x4);
	rAX = BPW(-0x6);
	{ (void)alu_sub(rDX, DGW(0x61d2), 0, 2, 0x8); }
	IC(11);
	if (cond(5))
		goto L_0a4f;
	{ (void)alu_sub(rAX, DGW(0x61d0), 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_0a4f;
	rDX = BPW(0xc);
	rAX = BPW(0xa);
	SET_DGW(0xee54, rDX);
	SET_DGW(0xee52, rAX);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_DGW(0xee58, rDX);
	SET_DGW(0xee56, rAX);
	push16(0x3a22);
	push16(0x95c);
	push16(0xd);
	les_bx(0x6);
	push16(ESW(0x10));
	les_bx(0x6);
	push16(ESW(0xe));
	IC(16);
	CALLF(0x3d80, 0x026f, 0x0a2c);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(0x3a22);
	push16(0x95c);
	push16(0x10);
	les_bx(0x6);
	push16(ESW(0x10));
	les_bx(0x6);
	push16(ESW(0xe));
	IC(9);
	CALLF(0x3d80, 0x026f, 0x0a4a);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	IC(2);
	goto L_0aca;
L_0a4f:;
	rDX = BPW(-0x4);
	rAX = BPW(-0x6);
	{ (void)alu_sub(rDX, DGW(0x61de), 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_0a61;
	{ (void)alu_sub(rAX, DGW(0x61dc), 0, 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_0a73;
L_0a61:;
	rDX = BPW(-0x4);
	rAX = BPW(-0x6);
	{ (void)alu_sub(rDX, DGW(0x61e2), 0, 2, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_0aa7;
	{ (void)alu_sub(rAX, DGW(0x61e0), 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_0aa7;
L_0a73:;
	push16(BPW(0xc));
	push16(BPW(0xa));
	les_bx(-0x6);
	push16(ESW(0x4));
	les_bx(0x6);
	push16(ESW(0x10));
	les_bx(0x6);
	push16(ESW(0xe));
	IC(9);
	CALLF(0x3d80, 0x026f, 0x0a93);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x1);
	push16(BPW(0xc));
	push16(BPW(0xa));
	les_bx(-0x6);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	IC(8);
	goto L_0ab4;
L_0aa7:;
	push16(BPW(0xc));
	push16(BPW(0xa));
	les_bx(-0x6);
	push16(ESW(0x4));
	IC(4);
L_0ab4:;
	les_bx(0x6);
	push16(ESW(0x10));
	les_bx(0x6);
	push16(ESW(0xe));
	IC(5);
	CALLF(0x3d80, 0x026f, 0x0ac7);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	IC(1);
L_0aca:;
	rAX = BPW(-0x2);
	SET_DGW(0x510e, rAX);
	leave();
	IC(4);
	return retf();
}

/* 3a22:0ad4: a small helper with no calls */
int rw_tank_0ad4(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0ae2);
	les_bx_ds(DG_CUR_TANK);
	rDX = ESW(TANK_ANGLE);
	les_bx_ds(DG_CUR_TANK);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0094)); (void)alu_sub(rd16(A), 0xffff, 0, 2, 0x3f); }
	IC(5);
	if (cond(5))
		goto L_0afe;
	rAX = 0xb4;
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x3f);
	rDX = rAX;
	IC(3);
L_0afe:;
	rAX = rDX;
	rBP = pop16();
	IC(3);
	return retf();
}

/* 3ae4:0007: the tank preview: a tank shape drawn with sin and cos of the turret angle (hal.c draws the bigger pieces' preview) */
int rw_tshape_0007(void)
{
	enter(0x12);
	push16(rSI);
	push16(rDI);
	rSI = BPW(0xa);
	rDI = BPW(0xc);
	STACK_CHECK(7, 0x001e);
	x87_fld_m64(DSA(0x67cc));
	x87_fst_m64(SSA(rBP - 0xc), 1);
	les_bx(0x6);
	rBX = (uint16_t)(rd16(LIN(sES, rBX)));
	rBX = (uint16_t)alu_imul(rBX, 0x12, 2, 0x0);
	IC(6);
	if (unlikely(hal_on) && hal_run(HAL_big_shape1))
		goto L_003a;
	rDX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6740))));
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x673e))));
	IC(2);
L_003a:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_shape1);
	SET_BPW(-0xe, rDX);
	SET_BPW(-0x10, rAX);
	IC(3);
	goto L_0065;
L_0042:;
	push16(BPW(0xe));
	les_bx(-0x10);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0001))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
	push16(rAX);
	les_bx(-0x10);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x3f);
	push16(rAX);
	IC(12);
	CALLF_PTR(0xeef4, 0x005e);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x10); uint32_t r = alu_add(rds16(A), 0x3, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(2);
L_0065:;
	les_bx(-0x10);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd8(A), 0x63, 0, 1, 0x3f); }
	IC(3);
	if (cond(5)) {
		LOOP(0x0042);
		goto L_0042;
	}
	push16(BPW(0xe));
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x0076);
	rCX = pop16();
	x87_fld_m64(SSA(rBP - 0xc));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x1e), 1);
	IC(6);
	CALLF(0x0110, 0x1204, 0x0089);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	les_bx(0x6);
	rAX = ESW(0x2);
	SET_BPW(-0x12, rAX);
	x87_fild_m16(SSA(rBP - 0x12));
	x87_reg(6, 0xc9);
	les_bx(0x6);
	rAX = ESW(0x6);
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x3f);
	SET_BPW(-0x12, rAX);
	x87_fild_m16(SSA(rBP - 0x12));
	x87_reg(6, 0xe1);
	IC(13);
	GAME_STACK_PUSHED(0x00b5); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	SET_BPW(-0x4, rAX);
	x87_fld_m64(SSA(rBP - 0xc));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x1e), 1);
	IC(6);
	CALLF(0x0110, 0x13d1, 0x00ca);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	les_bx(0x6);
	rAX = ESW(0x2);
	SET_BPW(-0x12, rAX);
	x87_fild_m16(SSA(rBP - 0x12));
	x87_reg(6, 0xc9);
	les_bx(0x6);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x3f);
	SET_BPW(-0x12, rAX);
	x87_fild_m16(SSA(rBP - 0x12));
	x87_reg(6, 0xc1);
	IC(13);
	GAME_STACK_PUSHED(0x00f6); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	SET_BPW(-0x2, rAX);
	push16(BPW(-0x4));
	push16(BPW(-0x2));
	les_bx(0x6);
	rAX = ESW(0x6);
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x3f);
	push16(rAX);
	IC(11);
	if (unlikely(hal_on) && hal_run(HAL_big_preview))
		goto L_0118;
	IC(1);
	CALLF(0x3fb1, 0x01b3, 0x0118);
L_0118:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_preview);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_011d;
L_011d:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 3ae4:0121: a small helper with no calls (a table look-up for the shapes) */
int rw_tshape_0121(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x012f);
	rAX = DGW(0xee5e);
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	les_bx_ds(0xee5a);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(0x6);
	wr16(LIN(sES, rBX), rAX);
	rAX = DGW(0xee5e);
	rAX = (uint16_t)alu_imul(rAX, 0x3, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx_ds(0xee5a);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(0x8);
	wr16(LIN(sES, rBX), rAX);
	rAX = DGW(0xee5e);
	rAX = (uint16_t)alu_imul(rAX, 0x3, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x2, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx_ds(0xee5a);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x1);
	wr16(LIN(sES, rBX), 0x4);
	{ uint32_t A = DSA(0xee5e); uint32_t r = alu_inc(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	rAX = 0x1;
	rBP = pop16();
	IC(25);
	return retf();
}

/* 3ae4:0177: a tank shape's outline along lines (path_follow), with memory from the runtime (0110:1e97) */
int rw_tshape_0177(void)
{
	enter(0xe);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0188);
	les_bx(0x6);
	rBX = (uint16_t)(rd16(LIN(sES, rBX)));
	rBX = (uint16_t)alu_imul(rBX, 0x12, 2, 0x0);
	IC(3);
	if (unlikely(hal_on) && hal_run(HAL_big_shape2))
		goto L_0199;
	rDX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6740))));
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x673e))));
	IC(2);
L_0199:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_shape2);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(4);
	goto L_01a8;
L_01a3:;
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_add(rds16(A), 0x3, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(2);
L_01a8:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd8(A), 0x63, 0, 1, 0x8); }
	IC(3);
	if (cond(5)) {
		LOOP(0x01a3);
		goto L_01a3;
	}
	rDI = (uint16_t)alu_add(rDI, 0x14, 0, 2, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x3, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	push16(rAX);
	IC(6);
	CALLF(0x0110, 0x1e97, 0x01c1);
	rCX = pop16();
	SET_BPW(-0x6, rDX);
	SET_BPW(-0x8, rAX);
	rDX = BPW(-0x6);
	rAX = BPW(-0x8);
	SET_DGW(0xee5c, rDX);
	SET_DGW(0xee5a, rAX);
	SET_DGW(0xee5e, 0x0);
	push16(0x3ae4);
	push16(0x121);
	les_bx(0x6);
	rAX = ESW(0x14);
	les_bx(0x6);
	rAX = (uint16_t)alu_sub(rAX, ESW(0x10), 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0x12);
	les_bx(0x6);
	rAX = (uint16_t)alu_sub(rAX, ESW(0xe), 0, 2, 0x1e);
	push16(rAX);
	les_bx(0x6);
	push16(ESW(0x6));
	les_bx(0x6);
	rAX = ESW(0x94);
	les_bx(0x6);
	alu_mul1(1, ESW(0x4), 2, 0x21);
	push16(rAX);
	IC(28);
	CALLF(0x182b, 0x0733, 0x021b);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, DGW(0xee5e), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xffec, 0, 2, 0x0);
	les_bx(0xa);
	wr16(LIN(sES, rBX), rAX);
	les_bx(0x6);
	rBX = (uint16_t)(rd16(LIN(sES, rBX)));
	rBX = (uint16_t)alu_imul(rBX, 0x12, 2, 0x0);
	IC(9);
	if (unlikely(hal_on) && hal_run(HAL_big_shape3))
		goto L_023e;
	rDX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6740))));
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x673e))));
	IC(2);
L_023e:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_shape3);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	SET_BPW(-0xe, 0x0);
	IC(4);
	goto L_02b3;
L_024b:;
	rAX = DGW(0xee5e);
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	les_bx(-0x8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(-0xe);
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	push16(sES);
	{ uint32_t A = SSA(rBP - 0x4); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rAL = (uint8_t)(rd8(LIN(sES, rSI)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	sES = pop16();
	wr16(LIN(sES, rBX), rAX);
	rAX = DGW(0xee5e);
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	les_bx(-0x8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(-0xe);
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	push16(sES);
	{ uint32_t A = SSA(rBP - 0x4); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rSI + 0x0001))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	sES = pop16();
	SET_ESW(0x2, rAX);
	rAX = DGW(0xee5e);
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	les_bx(-0x8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = BPW(-0xe);
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	push16(sES);
	{ uint32_t A = SSA(rBP - 0x4); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rSI + 0x0002))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	sES = pop16();
	SET_ESW(0x4, rAX);
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_add(rds16(A), 0x3, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0xe); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(41);
L_02b3:;
	rAX = (uint16_t)((uint16_t)(rDI + 0xffec));
	{ (void)alu_sub(rAX, BPW(-0xe), 0, 2, 0x38); }
	IC(3);
	if (cond(15)) {
		LOOP(0x024b);
		goto L_024b;
	}
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0094)); (void)alu_sub(rd16(A), 0xffff, 0, 2, 0x8); }
	IC(3);
	if (cond(5))
		goto L_02f4;
	rAX = DGW(0xee5e);
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	rDX = BPW(-0x6);
	rBX = BPW(-0x8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	SET_BPW(-0xa, rDX);
	SET_BPW(-0xc, rBX);
	IC(8);
	goto L_02ef;
L_02dc:;
	les_bx(-0xc);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x0);
	les_bx(-0xc);
	wr16(LIN(sES, rBX), rAX);
	{ uint32_t A = SSA(rBP - 0xc); uint32_t r = alu_add(rds16(A), 0x6, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	IC(7);
L_02ef:;
	{ (void)alu_sub(rDI, 0x14, 0, 2, 0x38); }
	IC(2);
	if (cond(15)) {
		LOOP(0x02dc);
		goto L_02dc;
	}
L_02f4:;
	les_bx(0xa);
	rDI = (uint16_t)(rd16(LIN(sES, rBX)));
	rDX = BPW(-0x6);
	rAX = BPW(-0x8);
	SET_BPW(-0xa, rDX);
	SET_BPW(-0xc, rAX);
	les_bx(0x6);
	rAX = ESW(0xa0);
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	SET_BPW(-0xe, rAX);
	IC(11);
	goto L_0325;
L_0316:;
	les_bx(-0xc);
	rAX = BPW(-0xe);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0004)); uint32_t r = alu_add(rd16(A), rAX, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0xc); uint32_t r = alu_add(rds16(A), 0x6, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(5);
L_0325:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x3f);
	IC(2);
	if (cond(15)) {
		LOOP(0x0316);
		goto L_0316;
	}
	rDX = BPW(-0x6);
	rAX = BPW(-0x8);
	IC(3);
	goto L_0331;
L_0331:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 3ae4:0335: a tank drawn through 04d9 (the bigger pieces' tank is hal.c's) */
int rw_tshape_0335(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x0344);
	(void)alu_sub(BPW(0xa), 0x0, 0, 2, 0x1e);
	IC(2);
	if (cond(4))
		goto L_034f;
	rSI = 0x78;
	IC(2);
	goto L_0356;
L_034f:;
	les_bx(0x6);
	rSI = ESW(0x1a);
	IC(2);
L_0356:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(rSI);
	les_bx(0x6);
	rBX = (uint16_t)(rd16(LIN(sES, rBX)));
	rBX = (uint16_t)alu_imul(rBX, 0x12, 2, 0x21);
	IC(6);
	if (unlikely(hal_on) && hal_run(HAL_big_shape4))
		goto L_036e;
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6740)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x673e)))));
	IC(2);
L_036e:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_shape4);
	IC(3);
	CALL_OWN(0x04d9, 0x0373);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	IC(2);
	goto L_0378;
L_0378:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 3ae4:037b: one row of a tank shape put on the screen (putpixel eef4) */
int rw_tshape_037b(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(8, 0x0391);
	{ (void)alu_sub(rDI, DGW(0xef40), 0, 2, 0x3f); }
	IC(2);
	if (cond(12))
		goto L_039d;
	(void)alu_sub(DGW(0xef38), rDI, 0, 2, 0x3f);
	IC(2);
	if (cond(13))
		goto L_039f;
L_039d:;
	IC(1);
	goto L_03ef;
L_039f:;
	(void)alu_sub(DGW(0xef42), rSI, 0, 2, 0x38);
	IC(2);
	if (cond(15))
		goto L_03b9;
	{ (void)alu_sub(rSI, DGW(0xef3c), 0, 2, 0x3f); }
	IC(2);
	if (cond(15))
		goto L_03b9;
	push16(BPW(0xa));
	push16(rDI);
	push16(rSI);
	IC(4);
	CALLF_PTR(0xeef4, 0x03b4);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(2);
	goto L_03ef;
L_03b9:;
	(void)alu_sub(DGW(0x510e), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_03ef;
	{ (void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_03d6;
	rAX = DGW(0xef42);
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rDX = DGW(0xef3c);
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x3f);
	rSI = rDX;
	IC(7);
	goto L_03e3;
L_03d6:;
	rAX = rSI;
	rAX = (uint16_t)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xef42), 0, 2, 0x1);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	rSI = rAX;
	IC(5);
L_03e3:;
	push16(BPW(0xa));
	push16(rDI);
	push16(rSI);
	IC(4);
	CALLF_PTR(0xeef4, 0x03ec);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(1);
L_03ef:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 3ae4:0463: one row of a tank shape taken away, the sky put back (sky_point) */
int rw_tshape_0463(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(8, 0x0479);
	{ (void)alu_sub(rDI, DGW(0xef40), 0, 2, 0x3f); }
	IC(2);
	if (cond(12))
		goto L_0485;
	(void)alu_sub(DGW(0xef38), rDI, 0, 2, 0x3f);
	IC(2);
	if (cond(13))
		goto L_0487;
L_0485:;
	IC(1);
	goto L_04d5;
L_0487:;
	(void)alu_sub(DGW(0xef42), rSI, 0, 2, 0x38);
	IC(2);
	if (cond(15))
		goto L_049f;
	{ (void)alu_sub(rSI, DGW(0xef3c), 0, 2, 0x3f); }
	IC(2);
	if (cond(15))
		goto L_049f;
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF(0x33d2, 0x1519, 0x049a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_04d5;
L_049f:;
	(void)alu_sub(DGW(0x510e), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_04d3;
	{ (void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_04bc;
	rAX = DGW(0xef42);
	rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rDX = DGW(0xef3c);
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x3f);
	rSI = rDX;
	IC(7);
	goto L_04c9;
L_04bc:;
	rAX = rSI;
	rAX = (uint16_t)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xef42), 0, 2, 0x1);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	rSI = rAX;
	IC(5);
L_04c9:;
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF(0x33d2, 0x1519, 0x04d0);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_04d3:;
	IC(1);
	goto L_04d5;
L_04d5:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 3ae4:04d9: a tank shape row by row: drawn (037b) or taken away (0463) */
int rw_tshape_04d9(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	STACK_CHECK(6, 0x04e9);
	les_bx(0xc);
	rSI = ESW(0xe);
	les_bx(0xc);
	rDI = ESW(0x10);
	(void)alu_sub(BPW(0xa), 0x78, 0, 2, 0x8);
	IC(6);
	if (cond(5))
		goto L_0564;
	les_bx(0xc);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0094)); (void)alu_sub(rd16(A), 0x1, 0, 2, 0x8); }
	IC(3);
	if (cond(5))
		goto L_0535;
	IC(1);
	goto L_052a;
L_050a:;
	les_bx(0x6);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0001))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x3f);
	push16(rAX);
	IC(12);
	CALL_OWN(0x0463, 0x0523);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ uint32_t A = SSA(rBP + 0x6); uint32_t r = alu_add(rds16(A), 0x3, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(2);
L_052a:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd8(A), 0x63, 0, 1, 0x3f); }
	IC(3);
	if (cond(5)) {
		LOOP(0x050a);
		goto L_050a;
	}
	IC(1);
	goto L_0562;
L_0535:;
	IC(1);
	goto L_0559;
L_0537:;
	les_bx(0x6);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0001))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rDX = rSI;
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x3f);
	push16(rDX);
	IC(13);
	CALL_OWN(0x0463, 0x0552);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ uint32_t A = SSA(rBP + 0x6); uint32_t r = alu_add(rds16(A), 0x3, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(2);
L_0559:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd8(A), 0x63, 0, 1, 0x3f); }
	IC(3);
	if (cond(5)) {
		LOOP(0x0537);
		goto L_0537;
	}
L_0562:;
	IC(1);
	goto L_05e1;
L_0564:;
	les_bx(0xc);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0094)); (void)alu_sub(rd16(A), 0x1, 0, 2, 0x8); }
	IC(3);
	if (cond(5))
		goto L_05a8;
	IC(1);
	goto L_059d;
L_0571:;
	les_bx(0x6);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0002))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rAX = (uint16_t)alu_add(rAX, BPW(0xa), 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0001))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x3f);
	push16(rAX);
	IC(17);
	CALL_OWN(0x037b, 0x0596);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	{ uint32_t A = SSA(rBP + 0x6); uint32_t r = alu_add(rds16(A), 0x3, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(2);
L_059d:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd8(A), 0x63, 0, 1, 0x3f); }
	IC(3);
	if (cond(5)) {
		LOOP(0x0571);
		goto L_0571;
	}
	IC(1);
	goto L_05e1;
L_05a8:;
	IC(1);
	goto L_05d8;
L_05aa:;
	les_bx(0x6);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0002))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rAX = (uint16_t)alu_add(rAX, BPW(0xa), 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0001))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rDX = rSI;
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x3f);
	push16(rDX);
	IC(18);
	CALL_OWN(0x037b, 0x05d1);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	{ uint32_t A = SSA(rBP + 0x6); uint32_t r = alu_add(rds16(A), 0x3, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(2);
L_05d8:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd8(A), 0x63, 0, 1, 0x3f); }
	IC(3);
	if (cond(5)) {
		LOOP(0x05aa);
		goto L_05aa;
	}
L_05e1:;
	IC(1);
	goto L_05e3;
L_05e3:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 3ae4:05e7: four calls through the far pointer ee60 (the shape's own routine) */
int rw_tshape_05e7(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(8, 0x05fd);
	push16(rDI);
	rAX = (uint16_t)((uint16_t)(rSI + 0xffff));
	push16(rAX);
	IC(4);
	CALLF_PTR(0xee60, 0x0606);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(rDI);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	push16(rAX);
	IC(5);
	CALLF_PTR(0xee60, 0x0612);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rDI + 0xffff));
	push16(rAX);
	push16(rSI);
	IC(5);
	CALLF_PTR(0xee60, 0x061e);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	push16(rAX);
	push16(rSI);
	IC(5);
	CALLF_PTR(0xee60, 0x062a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rAX = 0x1;
	IC(3);
	goto L_0632;
L_0632:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 3ae4:0636: a shape along lines (path_follow) through a routine passed to it (the bigger pieces' is hal.c's) */
int rw_tshape_0636(void)
{
	enter(0x4);
	STACK_CHECK(3, 0x0645);
	les_bx(0x6);
	rBX = (uint16_t)(rd16(LIN(sES, rBX)));
	rBX = (uint16_t)alu_imul(rBX, 0x12, 2, 0x0);
	IC(3);
	if (unlikely(hal_on) && hal_run(HAL_big_shape5))
		goto L_0656;
	rDX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6740))));
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x673e))));
	IC(2);
L_0656:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_shape5);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	IC(3);
	goto L_072b;
L_065f:;
	les_bx(0x6);
	rAX = ESW(0x10);
	les_bx(-0x4);
	push16(rAX);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0001))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rDX = pop16();
	rDX = (uint16_t)alu_add(rDX, rAX, 0, 2, 0x0);
	push16(rDX);
	les_bx(-0x4);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	les_bx(0x6);
	alu_mul1(1, ESW(0x94), 2, 0x0);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0xe), 0, 2, 0x1);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	IC(19);
	{ uint32_t a_ = SSA(rBP + 0xa); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x068e); }
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx(0x6);
	rAX = ESW(0x10);
	les_bx(-0x4);
	push16(rAX);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0001))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rDX = pop16();
	rDX = (uint16_t)alu_add(rDX, rAX, 0, 2, 0x0);
	push16(rDX);
	les_bx(-0x4);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	les_bx(0x6);
	alu_mul1(1, ESW(0x94), 2, 0x0);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0xe), 0, 2, 0x1);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	push16(rAX);
	IC(20);
	{ uint32_t a_ = SSA(rBP + 0xa); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x06c0); }
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx(0x6);
	rAX = ESW(0x10);
	les_bx(-0x4);
	push16(rAX);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0001))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rDX = pop16();
	rDX = (uint16_t)alu_add(rDX, rAX, 0, 2, 0x0);
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	push16(rDX);
	les_bx(-0x4);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	les_bx(0x6);
	alu_mul1(1, ESW(0x94), 2, 0x0);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0xe), 0, 2, 0x3f);
	push16(rAX);
	IC(20);
	{ uint32_t a_ = SSA(rBP + 0xa); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x06f2); }
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx(0x6);
	rAX = ESW(0x10);
	les_bx(-0x4);
	push16(rAX);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0001))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rDX = pop16();
	rDX = (uint16_t)alu_add(rDX, rAX, 0, 2, 0x0);
	rDX = (uint16_t)alu_dec(rDX, 2, 0x0);
	push16(rDX);
	les_bx(-0x4);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	les_bx(0x6);
	alu_mul1(1, ESW(0x94), 2, 0x0);
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, ESW(0xe), 0, 2, 0x3f);
	push16(rAX);
	IC(20);
	{ uint32_t a_ = SSA(rBP + 0xa); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x0724); }
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_add(rds16(A), 0x3, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(2);
L_072b:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd8(A), 0x63, 0, 1, 0x8); }
	IC(3);
	if (cond(4))
		goto L_0737;
	IC(1);
	LOOP(0x065f);
	goto L_065f;
L_0737:;
	rDX = BPW(0xc);
	rAX = BPW(0xa);
	SET_DGW(0xee62, rDX);
	SET_DGW(0xee60, rAX);
	push16(0x3ae4);
	push16(0x5e7);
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
	IC(23);
	CALLF(0x182b, 0x0733, 0x0783);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	leave();
	IC(3);
	return retf();
}

/* 45f7:0009: a mouse helper with no calls */
int rw_mouse_0009(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rBX = BPW(0x6);
	rDI = BPW(0x8);
	rCX = BPW(0xa);
	rSI = BPW(0xc);
	rDX = BPW(0x10);
	SET_DGW(0x703e, rBX);
	SET_DGW(0x7044, rBX);
	SET_DGW(0x704a, rBX);
	SET_DGW(0x7050, rBX);
	SET_DGW(0x7056, rBX);
	SET_DGW(0x705c, rDI);
	SET_DGW(0x7062, rDI);
	SET_DGW(0x7068, rDI);
	SET_DGW(0x706e, rCX);
	SET_DGW(0x7074, rCX);
	SET_DGW(0x707a, rCX);
	SET_DGW(0x7080, rCX);
	SET_DGW(0x7086, rSI);
	SET_DGW(0x708c, rSI);
	SET_DGW(0x7092, rSI);
	SET_DGW(0x7098, rSI);
	rAX = BPW(0xe);
	SET_DGW(0x709e, rAX);
	rAX = BPW(0xe);
	SET_DGW(0x70a4, rAX);
	rAX = BPW(0xe);
	SET_DGW(0x70aa, rAX);
	SET_DGW(0x70b0, rDX);
	SET_DGW(0x70b6, rDX);
	SET_DGW(0x70bc, rDX);
	SET_DGW(0x70c2, rDX);
	SET_DGW(0x70c8, rDX);
	SET_DGW(0x70ce, rDX);
	SET_DGW(0x70d4, rDX);
	SET_DGW(0x70da, rDX);
	SET_DGW(0x70e0, rDX);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(44);
	return retf();
}

/* 45f7:00bf: the mouse held in a box (06c0; hal.c for the bigger pieces) */
int rw_mouse_00bf(void)
{
	push16(rBP);
	rBP = rSP;
	IC(2);
	if (unlikely(hal_on) && hal_run(HAL_big_mclamp1))
		goto L_00c5;
	rAX = DGW(0xef3e);
	IC(1);
L_00c5:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_mclamp1);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	SET_DGW(0x7036, rAX);
	IC(2);
	if (unlikely(hal_on) && hal_run(HAL_big_mclamp2))
		goto L_00cd;
	rAX = DGW(0xef3a);
	IC(1);
L_00cd:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_mclamp2);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x3f);
	SET_DGW(0x7038, rAX);
	push16(0);
	IC(6);
	CALL_OWN(0x06c0, 0x00d9);
	rCX = pop16();
	(void)alu_sub(DGW(0x6e42), 0x0, 0, 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_00ea;
	(void)alu_sub(DGW(0x6e40), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_00ea;
	IC(1);
	goto L_00f8;
L_00ea:;
	(void)alu_sub(DGW(DG_CFG_POINTER), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_00fc;
	(void)alu_sub(DGW(0x6e3e), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_00fc;
L_00f8:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
L_00fc:;
	(void)alu_sub(DGW(0x6e42), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_010a;
	(void)alu_sub(DGW(DG_CFG_POINTER), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0110;
L_010a:;
	SET_DGW(0x7030, 0x1);
	IC(1);
L_0110:;
	rAX = 0x1;
	rBP = pop16();
	IC(3);
	return retf();
}

/* 45f7:0117: a mouse helper with no calls */
int rw_mouse_0117(void)
{
	push16(rBP);
	rBP = rSP;
	(void)alu_sub(DGW(0x7030), 0x0, 0, 2, 0x8);
	IC(4);
	if (cond(4))
		goto L_0128;
	(void)alu_sub(DGW(0x7032), 0x1, 0, 2, 0x3f);
	IC(2);
	if (cond(13))
		goto L_012c;
L_0128:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
L_012c:;
	rAX = 0x1;
	rBP = pop16();
	IC(3);
	return retf();
}

/* 45f7:0147: the pointer's pixels kept (getpixel eef8) and drawn (putpixel eef4) */
int rw_mouse_0147(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	(void)alu_sub(DGW(0x7030), 0x0, 0, 2, 0x3f);
	IC(5);
	if (cond(5))
		goto L_0154;
	IC(1);
	goto L_01c2;
L_0154:;
	{ uint32_t A = DSA(0x7032); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = DGW(0x7032);
	{ (void)alu_sub(rAX, 0x1, 0, 2, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_01c2;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_01bc;
L_0164:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xf232))));
	rAX = (uint16_t)alu_add(rAX, DGW(0x7038), 0, 2, 0x0);
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xf230))));
	rAX = (uint16_t)alu_add(rAX, DGW(0x7036), 0, 2, 0x3f);
	push16(rAX);
	IC(11);
	CALLF_PTR(0xeef8, 0x0184);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xf1f8)), rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xf234)))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xf232))));
	rAX = (uint16_t)alu_add(rAX, DGW(0x7038), 0, 2, 0x0);
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xf230))));
	rAX = (uint16_t)alu_add(rAX, DGW(0x7036), 0, 2, 0x3f);
	push16(rAX);
	IC(18);
	CALLF_PTR(0xeef4, 0x01b8);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_01bc:;
	{ (void)alu_sub(rSI, DGW(0xf1f6), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0164);
		goto L_0164;
	}
L_01c2:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 45f7:01c5: the pointer taken away, its pixels put back (putpixel eef4) */
int rw_mouse_01c5(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	(void)alu_sub(DGW(0x7030), 0x0, 0, 2, 0x3f);
	IC(5);
	if (cond(5))
		goto L_01d2;
	IC(1);
	goto L_0210;
L_01d2:;
	{ uint32_t A = DSA(0x7032); uint32_t r = alu_dec(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	IC(2);
	if (cond(5))
		goto L_020e;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0208;
L_01dc:;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xf1f8)))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xf232))));
	rAX = (uint16_t)alu_add(rAX, DGW(0x7038), 0, 2, 0x0);
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xf230))));
	rAX = (uint16_t)alu_add(rAX, DGW(0x7036), 0, 2, 0x3f);
	push16(rAX);
	IC(14);
	CALLF_PTR(0xeef4, 0x0204);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_0208:;
	{ (void)alu_sub(rSI, DGW(0xf1f6), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x01dc);
		goto L_01dc;
	}
L_020e:;
	IC(1);
	goto L_0210;
L_0210:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 45f7:0213: the mouse polled and the pointer moved (with hal.c's clamps for the bigger pieces) */
int rw_mouse_0213(void)
{
	enter(0x6);
	push16(rSI);
	(void)alu_sub(DGW(0x7030), 0x0, 0, 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_0226;
	(void)alu_sub(DGW(0x7032), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(15))
		goto L_0229;
L_0226:;
	IC(1);
	goto L_03f6;
L_0229:;
	(void)alu_sub(DGW(0x6e42), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0297;
	push16(0x1);
	IC(2);
	CALLF(0x4944, 0x0007, 0x0237);
	rCX = pop16();
	SET_BPW(-0x2, rAX);
	push16(0x1);
	IC(4);
	CALLF(0x4948, 0x000e, 0x0242);
	rCX = pop16();
	SET_BPW(-0x4, rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffe));
	push16(rAX);
	IC(9);
	CALLF(0x22ed, 0x0005, 0x0255);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = DGW(0x7036);
	SET_BPW(-0x6, rAX);
	x87_fild_m16(SSA(rBP - 0x6));
	rAX = BPW(-0x2);
	SET_BPW(-0x6, rAX);
	x87_fild_m16(SSA(rBP - 0x6));
	x87_op_m64(X87_MUL, DSA(0x6e4e));
	x87_reg(6, 0xc1);
	IC(10);
	CALLF(0x0110, 0x14df, 0x0279);
	SET_BPW(-0x2, rAX);
	rAX = DGW(0x7038);
	SET_BPW(-0x6, rAX);
	x87_fild_m16(SSA(rBP - 0x6));
	rAX = BPW(-0x4);
	SET_BPW(-0x6, rAX);
	x87_fild_m16(SSA(rBP - 0x6));
	x87_op_m64(X87_MUL, DSA(0x6e46));
	IC(9);
	goto L_02e6;
L_0297:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffe));
	push16(rAX);
	IC(9);
	CALL_OWN(0x066b, 0x02a6);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = DGW(0x7036);
	SET_BPW(-0x6, rAX);
	x87_fild_m16(SSA(rBP - 0x6));
	rAX = BPW(-0x2);
	SET_BPW(-0x6, rAX);
	x87_fild_m16(SSA(rBP - 0x6));
	x87_op_m64(X87_MUL, DSA(0x6e36));
	x87_reg(6, 0xc1);
	IC(10);
	CALLF(0x0110, 0x14df, 0x02ca);
	SET_BPW(-0x2, rAX);
	rAX = DGW(0x7038);
	SET_BPW(-0x6, rAX);
	x87_fild_m16(SSA(rBP - 0x6));
	rAX = BPW(-0x4);
	SET_BPW(-0x6, rAX);
	x87_fild_m16(SSA(rBP - 0x6));
	x87_op_m64(X87_MUL, DSA(0x6e2e));
	IC(8);
L_02e6:;
	x87_reg(6, 0xc1);
	IC(2);
	GAME_STACK_PUSHED(0x02ee); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	SET_BPW(-0x4, rAX);
	rAX = BPW(-0x2);
	{ (void)alu_sub(rAX, DGW(0xf1ee), 0, 2, 0x30); }
	IC(4);
	if (cond(13))
		goto L_0300;
	rAX = DGW(0xf1ee);
	SET_BPW(-0x2, rAX);
	IC(2);
L_0300:;
	rAX = BPW(-0x4);
	{ (void)alu_sub(rAX, DGW(0xf1f0), 0, 2, 0x30); }
	IC(3);
	if (cond(13))
		goto L_030f;
	rAX = DGW(0xf1f0);
	SET_BPW(-0x4, rAX);
	IC(2);
L_030f:;
	if (unlikely(hal_on) && hal_run(HAL_big_mclamp3))
		goto L_0312;
	rAX = DGW(0xef3e);
	IC(1);
L_0312:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_mclamp3);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xf1f2), 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(-0x2), 0, 2, 0x30); }
	IC(3);
	if (cond(13))
		goto L_0325;
	if (unlikely(hal_on) && hal_run(HAL_big_mclamp4))
		goto L_031e;
	rAX = DGW(0xef3e);
	IC(1);
L_031e:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_mclamp4);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xf1f2), 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	IC(2);
L_0325:;
	if (unlikely(hal_on) && hal_run(HAL_big_mclamp5))
		goto L_0328;
	rAX = DGW(0xef3a);
	IC(1);
L_0328:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_mclamp5);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xf1f4), 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(-0x4), 0, 2, 0x30); }
	IC(3);
	if (cond(13))
		goto L_033b;
	if (unlikely(hal_on) && hal_run(HAL_big_mclamp6))
		goto L_0334;
	rAX = DGW(0xef3a);
	IC(1);
L_0334:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_mclamp6);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xf1f4), 0, 2, 0x0);
	SET_BPW(-0x4, rAX);
	IC(2);
L_033b:;
	rAX = BPW(-0x2);
	{ (void)alu_sub(rAX, DGW(0x7036), 0, 2, 0x8); }
	IC(3);
	if (cond(5))
		goto L_0350;
	rAX = BPW(-0x4);
	{ (void)alu_sub(rAX, DGW(0x7038), 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_0350;
	IC(1);
	goto L_03f4;
L_0350:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0380;
L_0354:;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xf1f8)))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xf232))));
	rAX = (uint16_t)alu_add(rAX, DGW(0x7038), 0, 2, 0x0);
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xf230))));
	rAX = (uint16_t)alu_add(rAX, DGW(0x7036), 0, 2, 0x3f);
	push16(rAX);
	IC(14);
	CALLF_PTR(0xeef4, 0x037c);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_0380:;
	{ (void)alu_sub(rSI, DGW(0xf1f6), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0354);
		goto L_0354;
	}
	rAX = BPW(-0x2);
	SET_DGW(0x7036, rAX);
	rAX = BPW(-0x4);
	SET_DGW(0x7038, rAX);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(6);
	goto L_03ee;
L_0396:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xf232))));
	rAX = (uint16_t)alu_add(rAX, DGW(0x7038), 0, 2, 0x0);
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xf230))));
	rAX = (uint16_t)alu_add(rAX, DGW(0x7036), 0, 2, 0x3f);
	push16(rAX);
	IC(11);
	CALLF_PTR(0xeef8, 0x03b6);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xf1f8)), rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xf234)))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xf232))));
	rAX = (uint16_t)alu_add(rAX, DGW(0x7038), 0, 2, 0x0);
	push16(rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xf230))));
	rAX = (uint16_t)alu_add(rAX, DGW(0x7036), 0, 2, 0x3f);
	push16(rAX);
	IC(18);
	CALLF_PTR(0xeef4, 0x03ea);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_03ee:;
	{ (void)alu_sub(rSI, DGW(0xf1f6), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0396);
		goto L_0396;
	}
L_03f4:;
	IC(1);
	goto L_03f6;
L_03f6:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* 45f7:03f9: the mouse polled without drawing (hal.c's clamps for the bigger pieces) */
int rw_mouse_03f9(void)
{
	enter(0x6);
	(void)alu_sub(DGW(0x7030), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0406;
	leave();
	IC(2);
	return retf();
L_0406:;
	(void)alu_sub(DGW(0x6e42), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_047f;
	push16(0x1);
	IC(2);
	CALLF(0x4944, 0x0007, 0x0414);
	rCX = pop16();
	SET_BPW(-0x2, rAX);
	push16(0x1);
	IC(4);
	CALLF(0x4948, 0x000e, 0x041f);
	rCX = pop16();
	SET_BPW(-0x4, rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffe));
	push16(rAX);
	IC(9);
	CALLF(0x22ed, 0x0005, 0x0432);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = DGW(0x7036);
	SET_BPW(-0x6, rAX);
	x87_fild_m16(SSA(rBP - 0x6));
	rAX = BPW(-0x2);
	SET_BPW(-0x6, rAX);
	x87_fild_m16(SSA(rBP - 0x6));
	x87_op_m64(X87_MUL, DSA(0x6e4e));
	x87_reg(6, 0xc1);
	IC(10);
	GAME_STACK_PUSHED(0x0456); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	SET_BPW(-0x2, rAX);
	rAX = DGW(0x7038);
	SET_BPW(-0x6, rAX);
	x87_fild_m16(SSA(rBP - 0x6));
	rAX = BPW(-0x4);
	SET_BPW(-0x6, rAX);
	x87_fild_m16(SSA(rBP - 0x6));
	x87_op_m64(X87_MUL, DSA(0x6e46));
	x87_reg(6, 0xc1);
	IC(10);
	CALLF(0x0110, 0x14df, 0x047a);
	SET_BPW(-0x4, rAX);
	IC(2);
	goto L_04d9;
L_047f:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffe));
	push16(rAX);
	IC(9);
	CALL_OWN(0x066b, 0x048e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = DGW(0x7036);
	SET_BPW(-0x6, rAX);
	x87_fild_m16(SSA(rBP - 0x6));
	rAX = BPW(-0x2);
	SET_BPW(-0x6, rAX);
	x87_fild_m16(SSA(rBP - 0x6));
	x87_op_m64(X87_MUL, DSA(0x6e36));
	x87_reg(6, 0xc1);
	IC(10);
	GAME_STACK_PUSHED(0x04b2); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	SET_BPW(-0x2, rAX);
	rAX = DGW(0x7038);
	SET_BPW(-0x6, rAX);
	x87_fild_m16(SSA(rBP - 0x6));
	rAX = BPW(-0x4);
	SET_BPW(-0x6, rAX);
	x87_fild_m16(SSA(rBP - 0x6));
	x87_op_m64(X87_MUL, DSA(0x6e2e));
	x87_reg(6, 0xc1);
	IC(10);
	CALLF(0x0110, 0x14df, 0x04d6);
	SET_BPW(-0x4, rAX);
	IC(1);
L_04d9:;
	rAX = BPW(-0x2);
	{ (void)alu_sub(rAX, DGW(0xf1ee), 0, 2, 0x30); }
	IC(3);
	if (cond(13))
		goto L_04e8;
	rAX = DGW(0xf1ee);
	SET_BPW(-0x2, rAX);
	IC(2);
L_04e8:;
	rAX = BPW(-0x4);
	{ (void)alu_sub(rAX, DGW(0xf1f0), 0, 2, 0x30); }
	IC(3);
	if (cond(13))
		goto L_04f7;
	rAX = DGW(0xf1f0);
	SET_BPW(-0x4, rAX);
	IC(2);
L_04f7:;
	if (unlikely(hal_on) && hal_run(HAL_big_mclamp7))
		goto L_04fa;
	rAX = DGW(0xef3e);
	IC(1);
L_04fa:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_mclamp7);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xf1f2), 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(-0x2), 0, 2, 0x30); }
	IC(3);
	if (cond(13))
		goto L_050d;
	if (unlikely(hal_on) && hal_run(HAL_big_mclamp8))
		goto L_0506;
	rAX = DGW(0xef3e);
	IC(1);
L_0506:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_mclamp8);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xf1f2), 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	IC(2);
L_050d:;
	if (unlikely(hal_on) && hal_run(HAL_big_mclamp9))
		goto L_0510;
	rAX = DGW(0xef3a);
	IC(1);
L_0510:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_mclamp9);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xf1f4), 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(-0x4), 0, 2, 0x3f); }
	IC(3);
	if (cond(13))
		goto L_0523;
	if (unlikely(hal_on) && hal_run(HAL_big_mclamp10))
		goto L_051c;
	rAX = DGW(0xef3a);
	IC(1);
L_051c:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_mclamp10);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xf1f4), 0, 2, 0x3f);
	SET_BPW(-0x4, rAX);
	IC(2);
L_0523:;
	rAX = BPW(-0x2);
	SET_DGW(0x7036, rAX);
	rAX = BPW(-0x4);
	SET_DGW(0x7038, rAX);
	leave();
	IC(6);
	return retf();
}

/* 45f7:0533: the pointer's place (hal.c gives it for the bigger pieces) */
int rw_mouse_0533(void)
{
	push16(rBP);
	rBP = rSP;
	(void)alu_sub(DGW(0x7030), 0x0, 0, 2, 0x8);
	IC(4);
	if (cond(5))
		goto L_0541;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
L_0541:;
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x8)), 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_055b;
	les_bx(0x6);
	IC(1);
	if (unlikely(hal_on) && hal_run(HAL_big_mouse_x))
		goto L_054f;
	rAX = DGW(0x7036);
	IC(1);
L_054f:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_mouse_x);
	wr16(LIN(sES, rBX), rAX);
	les_bx(0xa);
	IC(2);
	if (unlikely(hal_on) && hal_run(HAL_big_mouse_y))
		goto L_0558;
	rAX = DGW(0x7038);
	IC(1);
L_0558:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_mouse_y);
	wr16(LIN(sES, rBX), rAX);
	IC(1);
L_055b:;
	(void)alu_sub(DGW(0x6e42), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_056c;
	push16(0x1);
	IC(2);
	CALLF(0x476f, 0x0001, 0x0569);
	rCX = pop16();
	rBP = pop16();
	IC(3);
	return retf();
L_056c:;
	IC(3);
	CALL_OWN(0x061c, 0x0571);
	rBP = pop16();
	IC(2);
	return retf();
}

/* 45f7:0575: the pointer set to a place (hal.c for the bigger pieces) */
int rw_mouse_0575(void)
{
	push16(rBP);
	rBP = rSP;
	(void)alu_sub(DGW(0x7030), 0x0, 0, 2, 0x3f);
	IC(4);
	if (cond(5))
		goto L_0581;
	rBP = pop16();
	IC(2);
	return retf();
L_0581:;
	IC(2);
	CALL_OWN(0x01c5, 0x0585);
	if (unlikely(hal_on) && hal_run(HAL_big_mouse_set))
		goto L_0591;
	rAX = BPW(0x6);
	SET_DGW(0x7036, rAX);
	rAX = BPW(0x8);
	SET_DGW(0x7038, rAX);
	IC(4);
L_0591:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_mouse_set);
	rAX = DGW(0x7036);
	{ (void)alu_sub(rAX, DGW(0xf1ee), 0, 2, 0x30); }
	IC(3);
	if (cond(13))
		goto L_05a0;
	rAX = DGW(0xf1ee);
	SET_DGW(0x7036, rAX);
	IC(2);
L_05a0:;
	rAX = DGW(0x7038);
	{ (void)alu_sub(rAX, DGW(0xf1f0), 0, 2, 0x30); }
	IC(3);
	if (cond(13))
		goto L_05af;
	rAX = DGW(0xf1f0);
	SET_DGW(0x7038, rAX);
	IC(2);
L_05af:;
	if (unlikely(hal_on) && hal_run(HAL_big_mclamp11))
		goto L_05b2;
	rAX = DGW(0xef3e);
	IC(1);
L_05b2:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_mclamp11);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xf1f2), 0, 2, 0x0);
	{ (void)alu_sub(rAX, DGW(0x7036), 0, 2, 0x30); }
	IC(3);
	if (cond(13))
		goto L_05c6;
	if (unlikely(hal_on) && hal_run(HAL_big_mclamp12))
		goto L_05bf;
	rAX = DGW(0xef3e);
	IC(1);
L_05bf:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_mclamp12);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xf1f2), 0, 2, 0x0);
	SET_DGW(0x7036, rAX);
	IC(2);
L_05c6:;
	if (unlikely(hal_on) && hal_run(HAL_big_mclamp13))
		goto L_05c9;
	rAX = DGW(0xef3a);
	IC(1);
L_05c9:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_mclamp13);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xf1f4), 0, 2, 0x0);
	{ (void)alu_sub(rAX, DGW(0x7038), 0, 2, 0x3f); }
	IC(3);
	if (cond(13))
		goto L_05dd;
	if (unlikely(hal_on) && hal_run(HAL_big_mclamp14))
		goto L_05d6;
	rAX = DGW(0xef3a);
	IC(1);
L_05d6:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_mclamp14);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xf1f4), 0, 2, 0x3f);
	SET_DGW(0x7038, rAX);
	IC(2);
L_05dd:;
	IC(2);
	CALL_OWN(0x0147, 0x05e1);
	rBP = pop16();
	IC(2);
	return retf();
}

/* 45f7:061c: the mouse's state through the runtime (0110:3688) */
int rw_mouse_061c(void)
{
	push16(rBP);
	rBP = rSP;
	SET_DGW(0xf1ce, 0x3);
	push16(sDS);
	push16(0xf1de);
	push16(sDS);
	push16(0xf1ce);
	push16(0x33);
	IC(9);
	CALLF(0x0110, 0x3688, 0x0634);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	rAX = DGW(0xf1e0);
	rBP = pop16();
	IC(4);
	return retf();
}

/* 45f7:063e: the mouse's state through the runtime (0110:3688) */
int rw_mouse_063e(void)
{
	push16(rBP);
	rBP = rSP;
	SET_DGW(0xf1ce, 0x0);
	push16(sDS);
	push16(0xf1de);
	push16(sDS);
	push16(0xf1ce);
	push16(0x33);
	IC(9);
	CALLF(0x0110, 0x3688, 0x0656);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	(void)alu_sub(DGW(0xf1de), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0664;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_0667;
L_0664:;
	rAX = 0xffff;
	IC(1);
L_0667:;
	rBP = pop16();
	IC(2);
	return retf();
}

/* 45f7:066b: the mouse's state through the runtime (0110:3688) */
int rw_mouse_066b(void)
{
	push16(rBP);
	rBP = rSP;
	SET_DGW(0xf1ce, 0xb);
	push16(sDS);
	push16(0xf1de);
	push16(sDS);
	push16(0xf1ce);
	push16(0x33);
	IC(9);
	CALLF(0x0110, 0x3688, 0x0683);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	les_bx(0x6);
	rAX = DGW(0xf1e2);
	wr16(LIN(sES, rBX), rAX);
	les_bx(0xa);
	rAX = DGW(0xf1e4);
	wr16(LIN(sES, rBX), rAX);
	rBP = pop16();
	IC(9);
	return retf();
}

/* 45f7:069c: the mouse's state through the runtime (0110:3688) */
int rw_mouse_069c(void)
{
	push16(rBP);
	rBP = rSP;
	SET_DGW(0xf1ce, 0x24);
	push16(sDS);
	push16(0xf1de);
	push16(sDS);
	push16(0xf1ce);
	push16(0x33);
	IC(9);
	CALLF(0x0110, 0x3688, 0x06b4);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	rAL = (uint8_t)(rd8(DSA(0xf1e3)));
	rAH = (uint8_t)(0x0);
	rBP = pop16();
	IC(5);
	return retf();
}

/* 45f7:06c0: the pointer hidden and shown again (01c5, 0147) */
int rw_mouse_06c0(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rDI = BPW(0x6);
	{ (void)alu_sub(rDI, DGW(0x7034), 0, 2, 0x3f); }
	IC(7);
	if (cond(5))
		goto L_06d0;
	IC(1);
	goto L_0749;
L_06d0:;
	IC(2);
	CALL_OWN(0x01c5, 0x06d4);
	SET_DGW(0x7034, rDI);
	rAX = rDI;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_06e0;
	IC(1);
	goto L_0741;
L_06e0:;
	SET_DGW(0xf1ee, 0x0);
	SET_DGW(0xf1f0, 0x0);
	SET_DGW(0xf1f2, 0x5);
	SET_DGW(0xf1f4, 0x5);
	SET_DGW(0xf1f6, 0x1c);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(7);
	goto L_0739;
L_0702:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x703a))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xf230)), rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x703c))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xf232)), rAX);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x703e))));
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x6, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xf234)), rAX);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(19);
L_0739:;
	{ (void)alu_sub(rSI, DGW(0xf1f6), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0702);
		goto L_0702;
	}
	IC(1);
	goto L_0743;
L_0741:;
	IC(1);
	goto L_0743;
L_0743:;
	IC(2);
	CALL_OWN(0x0147, 0x0747);
	IC(1);
	goto L_0749;
L_0749:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 45f7:074d: the mouse buttons read (4944, 4948, 494d, 063e) */
int rw_mouse_074d(void)
{
	push16(rBP);
	rBP = rSP;
	push16(0x1);
	IC(4);
	CALLF(0x494d, 0x0005, 0x0757);
	rCX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_077a;
	SET_DGW(0x6e40, 0x1);
	push16(0x1);
	IC(3);
	CALLF(0x4944, 0x0007, 0x0769);
	rCX = pop16();
	SET_DGW(0x6e56, rAX);
	push16(0x1);
	IC(4);
	CALLF(0x4948, 0x000e, 0x0774);
	rCX = pop16();
	SET_DGW(0x6e58, rAX);
	IC(3);
	goto L_0780;
L_077a:;
	SET_DGW(0x6e40, 0x0);
	IC(1);
L_0780:;
	IC(2);
	CALL_OWN(0x063e, 0x0784);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0790;
	SET_DGW(0x6e3e, 0x1);
	IC(2);
	goto L_0796;
L_0790:;
	SET_DGW(0x6e3e, 0x0);
	IC(1);
L_0796:;
	rBP = pop16();
	IC(2);
	return retf();
}

/* 45f7:0798: a mouse helper with no calls */
int rw_mouse_0798(void)
{
	push16(rBP);
	rBP = rSP;
	rAX = DGW(0xef26);
	SET_DGW(0x703e, rAX);
	rAX = DGW(0xef26);
	SET_DGW(0x7044, rAX);
	rAX = DGW(0xef26);
	SET_DGW(0x704a, rAX);
	rAX = DGW(0xef26);
	SET_DGW(0x7050, rAX);
	rAX = DGW(0xef26);
	SET_DGW(0x7056, rAX);
	rAX = DGW(0xef24);
	SET_DGW(0x705c, rAX);
	rAX = DGW(0xef24);
	SET_DGW(0x7062, rAX);
	rAX = DGW(0xef24);
	SET_DGW(0x7068, rAX);
	rAX = DGW(0xef2e);
	SET_DGW(0x706e, rAX);
	rAX = DGW(0xef2e);
	SET_DGW(0x7074, rAX);
	rAX = DGW(0xef2e);
	SET_DGW(0x707a, rAX);
	rAX = DGW(0xef2e);
	SET_DGW(0x7080, rAX);
	rAX = DGW(0xef30);
	SET_DGW(0x7086, rAX);
	rAX = DGW(0xef30);
	SET_DGW(0x708c, rAX);
	rAX = DGW(0xef30);
	SET_DGW(0x7092, rAX);
	rAX = DGW(0xef30);
	SET_DGW(0x7098, rAX);
	rAX = DGW(0xef32);
	SET_DGW(0x709e, rAX);
	rAX = DGW(0xef32);
	SET_DGW(0x70a4, rAX);
	rAX = DGW(0xef32);
	SET_DGW(0x70aa, rAX);
	rAX = DGW(0xef28);
	SET_DGW(0x70b0, rAX);
	rAX = DGW(0xef28);
	SET_DGW(0x70b6, rAX);
	rAX = DGW(0xef28);
	SET_DGW(0x70bc, rAX);
	rAX = DGW(0xef28);
	SET_DGW(0x70c2, rAX);
	rAX = DGW(0xef28);
	SET_DGW(0x70c8, rAX);
	rAX = DGW(0xef28);
	SET_DGW(0x70ce, rAX);
	rAX = DGW(0xef28);
	SET_DGW(0x70d4, rAX);
	rAX = DGW(0xef28);
	SET_DGW(0x70da, rAX);
	rAX = DGW(0xef28);
	SET_DGW(0x70e0, rAX);
	rBP = pop16();
	IC(60);
	return retf();
}
