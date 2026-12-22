/*
 * Rewritten functions that the session added in stage 27 reaches (tests/ai4_delay.txt:
 * a computer match with sound, delays, talking tanks and flat land).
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
#include "hal.h"
#include "x87.h"

/* ---- 3e7e (gfx_text): the 360-wide unchained VGA mode (0x5A bytes to a row) ---- */

/* 3e7e:000c: a gfx_text routine (int 10h) */
int rw_gfx_text_000c(void)
{
	push16(rSI);
	push16(rDI);
	rAX = 0x12;
	IC(4);
	compiled_int(0x10, 0x0013);
	rAX = 0x13;
	IC(2);
	compiled_int(0x10, 0x0018);
	rDX = 0x3c4;
	rAX = 0x604;
	IC(2);
	port_out(rDX, rAX, 2);
	rAX = 0x100;
	IC(2);
	port_out(rDX, rAX, 2);
	rDX = 0x3c2;
	rAL = (uint8_t)(0xe7);
	IC(3);
	port_out(rDX, rAL, 1);
	rDX = 0x3c4;
	rAX = 0x300;
	IC(3);
	port_out(rDX, rAX, 2);
	rDX = 0x3d4;
	rAL = (uint8_t)(0x11);
	IC(3);
	port_out(rDX, rAL, 1);
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	IC(2);
	rAL = (uint8_t)port_in(rDX, 1);
	{ uint32_t r = alu_logic((uint32_t)(rAL) & (uint32_t)(0x7f), 1, 0x1); rAL = (uint8_t)(r); }
	IC(2);
	port_out(rDX, rAL, 1);
	rDX = (uint16_t)alu_dec(rDX, 2, 0x3e);
	cpu.df = 0;
	rSI = 0x6840;
	rCX = 0x11;
	IC(5);
L_0043:;
	str_lods(2, 3, 0x0);
	IC(1);
	port_out(rDX, rAX, 2);
	IC(2);
	if (--rCX != 0) {
		LOOP(0x0043);
		goto L_0043;
	}
	rDI = pop16();
	rSI = pop16();
	IC(3);
	return retf();
}

/* 3e7e:004a: a gfx_text routine (no calls) */
int rw_gfx_text_004a(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rAX = 0xa000;
	sES = rAX;
	rAX = 0x5a;
	rCX = BPW(0x8);
	alu_mul1(0, rCX, 2, 0x0);
	rDI = BPW(0x6);
	rDI = (uint16_t)alu_shift(24, rDI, 1, 2, 0x0);
	rDI = (uint16_t)alu_shift(24, rDI, 1, 2, 0x0);
	rDI = (uint16_t)alu_add(rDI, rAX, 0, 2, 0x0);
	rCL = (uint8_t)(rds8(SSA(rBP + 0x6)));
	{ uint32_t r = alu_logic((uint32_t)(rCL) & (uint32_t)(0x3), 1, 0x3f); rCL = (uint8_t)(r); }
	rAH = (uint8_t)(0x1);
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	{ uint32_t r = alu_shift(23, rAH, n, 1, 0x3f); rAH = (uint8_t)(r); } }
	rAL = (uint8_t)(0x2);
	rDX = 0x3c4;
	IC(19);
	port_out(rDX, rAX, 2);
	rAL = (uint8_t)(rds8(SSA(rBP + 0xa)));
	str_stos(1, 0x0);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(7);
	return retf();
}

/* 3e7e:007d: a gfx_text routine (no calls) */
int rw_gfx_text_007d(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rAX = 0xa000;
	sES = rAX;
	rAX = 0x5a;
	rCX = BPW(0x8);
	alu_mul1(0, rCX, 2, 0x0);
	rSI = BPW(0x6);
	rSI = (uint16_t)alu_shift(24, rSI, 1, 2, 0x0);
	rSI = (uint16_t)alu_shift(24, rSI, 1, 2, 0x0);
	rSI = (uint16_t)alu_add(rSI, rAX, 0, 2, 0x0);
	rAH = (uint8_t)(rds8(SSA(rBP + 0x6)));
	{ uint32_t r = alu_logic((uint32_t)(rAH) & (uint32_t)(0x3), 1, 0x0); rAH = (uint8_t)(r); }
	rAL = (uint8_t)(0x4);
	rDX = 0x3ce;
	IC(17);
	port_out(rDX, rAX, 2);
	str_lods(1, 0, 0x0);
	{ uint32_t r = alu_logic((uint32_t)(rAH) ^ (uint32_t)(rAH), 1, 0x3f); rAH = (uint8_t)(r); }
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(7);
	return retf();
}

/* 3e7e:00ac: a gfx_text routine (no calls) */
int rw_gfx_text_00ac(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rAX = 0xa000;
	sES = rAX;
	rAX = 0x5a;
	rCX = BPW(0xa);
	alu_mul1(0, rCX, 2, 0x0);
	rDI = BPW(0x6);
	rBX = BPW(0x8);
	rBX = (uint16_t)alu_sub(rBX, rDI, 0, 2, 0x1);
	IC(13);
	if (cond(3))
		goto L_00cc;
	rBX = (uint16_t)alu_sub(0, rBX, 0, 2, 0x0);
	{ uint32_t t = rDI; rDI = rBX; rBX = (uint16_t)t; }
	IC(2);
L_00cc:;
	rDI = (uint16_t)alu_shift(24, rDI, 1, 2, 0x0);
	rDI = (uint16_t)alu_shift(24, rDI, 1, 2, 0x0);
	rDI = (uint16_t)alu_add(rDI, rAX, 0, 2, 0x0);
	rCL = (uint8_t)(rds8(SSA(rBP + 0x6)));
	{ uint32_t r = alu_logic((uint32_t)(rCL) & (uint32_t)(0x3), 1, 0x0); rCL = (uint8_t)(r); }
	rAH = (uint8_t)(0x1);
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	{ uint32_t r = alu_shift(23, rAH, n, 1, 0x0); rAH = (uint8_t)(r); } }
	rCX = rBX;
	rCX = (uint16_t)alu_inc(rCX, 2, 0x0);
	cpu.df = 0;
	IC(10);
L_00e0:;
	rAL = (uint8_t)(0x2);
	rDX = 0x3c4;
	IC(2);
	port_out(rDX, rAX, 2);
	rAL = (uint8_t)(rds8(SSA(rBP + 0xc)));
	str_stos(1, 0x0);
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	{ uint32_t r = alu_shift(23, rAH, 1, 1, 0x0); rAH = (uint8_t)(r); }
	{ (void)alu_logic((uint32_t)(rAH) & (uint32_t)(0x10), 1, 0x3f); }
	IC(7);
	if (cond(4))
		goto L_00f5;
	rAH = (uint8_t)(0x1);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x3e);
	IC(2);
L_00f5:;
	IC(1);
	if (--rCX != 0) {
		LOOP(0x00e0);
		goto L_00e0;
	}
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 3e7e:00fb: a gfx_text routine (no calls) */
int rw_gfx_text_00fb(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rAX = 0xa000;
	sES = rAX;
	rCL = (uint8_t)(rds8(SSA(rBP + 0x6)));
	{ uint32_t r = alu_logic((uint32_t)(rCL) & (uint32_t)(0x3), 1, 0x0); rCL = (uint8_t)(r); }
	rAH = (uint8_t)(0x1);
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	{ uint32_t r = alu_shift(23, rAH, n, 1, 0x0); rAH = (uint8_t)(r); } }
	rAL = (uint8_t)(0x2);
	rDX = 0x3c4;
	IC(12);
	port_out(rDX, rAX, 2);
	rAX = 0x5a;
	rCX = BPW(0x8);
	alu_mul1(0, rCX, 2, 0x0);
	rDI = BPW(0xa);
	rCX = (uint16_t)alu_sub(rCX, rDI, 0, 2, 0x1);
	IC(7);
	if (cond(3))
		goto L_0126;
	rCX = (uint16_t)alu_sub(0, rCX, 0, 2, 0x0);
	IC(1);
L_0126:;
	rCX = (uint16_t)alu_inc(rCX, 2, 0x0);
	rDI = BPW(0x6);
	rDI = (uint16_t)alu_shift(24, rDI, 1, 2, 0x0);
	rDI = (uint16_t)alu_shift(24, rDI, 1, 2, 0x0);
	rDI = (uint16_t)alu_add(rDI, rAX, 0, 2, 0x0);
	rAL = (uint8_t)(rds8(SSA(rBP + 0xc)));
	cpu.df = 0;
	IC(7);
L_0134:;
	str_stos(1, 0x0);
	rDI = (uint16_t)alu_add(rDI, 0x59, 0, 2, 0x3f);
	IC(3);
	if (--rCX != 0) {
		LOOP(0x0134);
		goto L_0134;
	}
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 3e7e:0271: a gfx_text routine (no calls) */
int rw_gfx_text_0271(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	push16(sDS);
	rAX = 0xa000;
	sES = rAX;
	rAX = 0x5a;
	rCX = BPW(0x8);
	alu_mul1(0, rCX, 2, 0x0);
	rCX = (uint16_t)alu_sub(rCX, BPW(0xc), 0, 2, 0x1);
	IC(12);
	if (cond(3))
		goto L_028b;
	rCX = (uint16_t)alu_sub(0, rCX, 0, 2, 0x0);
	IC(1);
L_028b:;
	rCX = (uint16_t)alu_inc(rCX, 2, 0x0);
	rBX = rCX;
	rDI = BPW(0x6);
	rDI = (uint16_t)alu_shift(24, rDI, 1, 2, 0x0);
	rDI = (uint16_t)alu_shift(24, rDI, 1, 2, 0x0);
	rDI = (uint16_t)alu_add(rDI, rAX, 0, 2, 0x0);
	rCL = (uint8_t)(rds8(SSA(rBP + 0x6)));
	{ uint32_t r = alu_logic((uint32_t)(rCL) & (uint32_t)(0x3), 1, 0x0); rCL = (uint8_t)(r); }
	rAH = (uint8_t)(0x1);
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	{ uint32_t r = alu_shift(23, rAH, n, 1, 0x0); rAH = (uint8_t)(r); } }
	rCX = BPW(0xa);
	rCX = (uint16_t)alu_sub(rCX, BPW(0x6), 0, 2, 0x1);
	IC(13);
	if (cond(3))
		goto L_02ab;
	rCX = (uint16_t)alu_sub(0, rCX, 0, 2, 0x0);
	IC(1);
L_02ab:;
	rCX = (uint16_t)alu_inc(rCX, 2, 0x0);
	rDX = 0x3c4;
	rAL = (uint8_t)(0x2);
	cpu.df = 0;
	IC(4);
L_02b2:;
	port_out(rDX, rAX, 2);
	push16(rCX);
	push16(rDI);
	push16(rAX);
	rCX = rBX;
	IC(5);
L_02b8:;
	rAL = (uint8_t)(rds8(SSA(rBP + 0xe)));
	str_stos(1, 0x0);
	rDI = (uint16_t)alu_add(rDI, 0x59, 0, 2, 0x0);
	IC(4);
	if (--rCX != 0) {
		LOOP(0x02b8);
		goto L_02b8;
	}
	rAX = pop16();
	rDI = pop16();
	rCX = pop16();
	{ uint32_t r = alu_shift(23, rAH, 1, 1, 0x0); rAH = (uint8_t)(r); }
	{ (void)alu_logic((uint32_t)(rAH) & (uint32_t)(0x10), 1, 0x3f); }
	IC(6);
	if (cond(4))
		goto L_02ce;
	rAH = (uint8_t)(0x1);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x3e);
	IC(2);
L_02ce:;
	IC(1);
	if (--rCX != 0) {
		LOOP(0x02b2);
		goto L_02b2;
	}
	sDS = pop16();
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(5);
	return retf();
}
