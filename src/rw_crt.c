/*
 * Rewritten functions of the game's copy of the Borland C++ runtime (0110): the busiest of its
 * routines that the recordings reach (the interrupt caller, time and date,
 * streams, the printf engine, floating point, memory). See rewrite_impl.h for how they still work on
 * the simulated machine.
 *
 * The functions were drafted from the translated code by
 * tools/rw_from_gen.py (the same instructions, with the game's variables by
 * name and the original's jumps kept as labels named by its addresses) and
 * then read over. The original's names are unknown, so they keep their
 * addresses; "probably" marks a guess at the C library routine it is.
 */
#include "rewrite_impl.h"
#include "hal.h"
#include "x87.h"

/* 0110:04dc: a runtime helper loading a floating-point constant (x87) */
int rw_crt_04dc(void)
{
	push16(rBP);
	rBP = rSP;
	x87_fld_m64(SSA(rBP + 0x6));
	fpu_shortcut(0xf2);
	rBP = pop16();
	IC(6);
	return retf();
}

/* 0110:0fc8: probably sqrt() (x87, with 1323) */
int rw_crt_0fc8(void)
{
	push16(rBP);
	rBP = rSP;
	x87_fld_m64(SSA(rBP + 0x6));
	rAX = BPW(0xc);
	rAX = (uint16_t)alu_shift(23, rAX, 1, 2, 0x3f);
	IC(6);
	if (cond(4))
		goto L_0fdb;
	IC(1);
	if (cond(2))
		goto L_0fdd;
	x87_reg(1, 0xfa);
	IC(1);
L_0fdb:;
	rBP = pop16();
	IC(2);
	return retf();
L_0fdd:;
	x87_reg(5, 0xd8);
	x87_fld_m64(DSA(0xbfcc));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x8), 1);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	push16(rAX);
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0x0006));
	push16(rAX);
	push16(sDS);
	rAX = 0xbfd4;
	push16(rAX);
	rAX = 0x1;
	push16(rAX);
	IC(19);
	CALL_OWN(0x1323, 0x1005);
	rSP = (uint16_t)alu_add(rSP, 0x16, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 0110:1254: a floating-point routine (x87, with 1323) */
int rw_crt_1254(void)
{
	push16(rBP);
	rBP = rSP;
	x87_fld_m64(SSA(rBP + 0x6));
	rAX = 0x7ff0;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) & (uint32_t)(BPW(0xc)), 2, 0x0);
	{ (void)alu_sub(rAX, 0x4340, 0, 2, 0x1); }
	IC(7);
	if (cond(3))
		goto L_127a;
	(void)alu_sub(DGW(0xbe30), 0x3, 0, 2, 0x3f);
	IC(2);
	if (cond(12))
		goto L_1274;
	x87_reg(1, 0xfb);
	x87_reg(6, 0xf9);
	rBP = pop16();
	IC(4);
	return retf();
L_1274:;
	fpu_shortcut(0xf0);
	rBP = pop16();
	IC(3);
	return retf();
L_127a:;
	x87_reg(5, 0xd8);
	x87_fld_m64(DSA(0xbff6));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x8), 1);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	push16(rAX);
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0x0006));
	push16(rAX);
	push16(sDS);
	rAX = 0xbffe;
	push16(rAX);
	rAX = 0x5;
	push16(rAX);
	IC(19);
	CALL_OWN(0x1323, 0x12a2);
	rSP = (uint16_t)alu_add(rSP, 0x16, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 0110:15b6: probably biostime() (BIOS 1Ah) */
int rw_crt_15b6(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rAH = (uint8_t)(rds8(SSA(rBP + 0x6)));
	rCX = BPW(0xa);
	rDX = BPW(0x8);
	IC(8);
	compiled_int(0x1a, 0x15c6);
	{ uint32_t t = rAX; rAX = rDX; rDX = (uint16_t)t; }
	rDX = rCX;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(6);
	return retf();
}

/* 0110:15cd: a runtime helper with no calls */
int rw_crt_15cd(void)
{
	rAX = pop16();
	rAX = pop16();
	rBX = BPW(0xe);
	rAX = BPW(0x10);
	{ uint16_t v_ = pop16(); wr16(SSA(rBP + 0xe), v_); }
	{ uint16_t v_ = pop16(); wr16(SSA(rBP + 0x10), v_); }
	rSP = rBP;
	rBP = pop16();
	rDI = pop16();
	rSI = pop16();
	sDS = pop16();
	sES = pop16();
	rDX = pop16();
	rCX = pop16();
	cpu.ifl = 0;
	IC(16);
	return retf();
}

/* 0110:1639: a routine that frees memory (free) */
int rw_crt_1639(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(9);
	CALL_OWN(0x3236, 0x1649);
	rCX = pop16();
	rCX = pop16();
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(6);
	return retf();
}

/* 0110:17bd: getdate (DOS 2Ah) */
int rw_crt_17bd(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rAH = (uint8_t)(0x2a);
	IC(6);
	compiled_int(0x21, 0x17c6);
	les_bx(0x6);
	wr16(LIN(sES, rBX), rCX);
	SET_ESW(0x2, rDX);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(7);
	return retf();
}

/* 0110:17d4: gettime (DOS 2Ch) */
int rw_crt_17d4(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rAH = (uint8_t)(0x2c);
	IC(6);
	compiled_int(0x21, 0x17dd);
	les_bx(0x6);
	wr16(LIN(sES, rBX), rCX);
	SET_ESW(0x2, rDX);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(7);
	return retf();
}

/* 0110:1a16: part of the printf engine with no calls (number to text) */
int rw_crt_1a16(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x22, 0, 2, 0x0);
	push16(rSI);
	push16(rDI);
	push16(sES);
	{ uint32_t A = SSA(rBP + 0xa); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rDI = o_; sES = s_; }
	rBX = BPW(0x8);
	{ (void)alu_sub(rBX, 0x24, 0, 2, 0x3f); }
	IC(10);
	if (cond(7))
		goto L_1a86;
	{ (void)alu_sub(rBL, 0x2, 0, 1, 0x3f); }
	IC(2);
	if (cond(2))
		goto L_1a86;
	rAX = BPW(0xe);
	rCX = BPW(0x10);
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) | (uint32_t)(rCX), 2, 0x30);
	IC(4);
	if (cond(13))
		goto L_1a4b;
	{ uint32_t A = SSA(rBP + 0x6); (void)alu_sub(rds8(A), 0x0, 0, 1, 0x8); }
	IC(2);
	if (cond(4))
		goto L_1a4b;
	wr8(LIN(sES, rDI), (uint8_t)(0x2d));
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	rCX = (uint16_t)alu_sub(0, rCX, 0, 2, 0x0);
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x1);
	rCX = (uint16_t)alu_sub(rCX, 0x0, cpu.cf, 2, 0x0);
	IC(5);
L_1a4b:;
	rSI = (uint16_t)((uint16_t)(rBP + 0xffde));
	IC(2);
	if (rCX == 0)
		goto L_1a60;
L_1a50:;
	{ uint32_t t = rAX; rAX = rCX; rCX = (uint16_t)t; }
	rDX = (uint16_t)alu_sub(rDX, rDX, 0, 2, 0x0);
	if (unlikely(alu_div(0, rBX, 2))) { IC(2); BAIL_RW(0x1a53); }
	{ uint32_t t = rAX; rAX = rCX; rCX = (uint16_t)t; }
	if (unlikely(alu_div(0, rBX, 2))) { IC(4); BAIL_RW(0x1a56); }
	wrs8(LIN(sSS, rSI), (uint8_t)(rDL));
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(8);
	if (rCX == 0)
		goto L_1a68;
	IC(1);
	LOOP(0x1a50);
	goto L_1a50;
L_1a60:;
	rDX = (uint16_t)alu_sub(rDX, rDX, 0, 2, 0x0);
	if (unlikely(alu_div(0, rBX, 2))) { IC(1); BAIL_RW(0x1a62); }
	wrs8(LIN(sSS, rSI), (uint8_t)(rDL));
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(4);
L_1a68:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(2);
	if (cond(5)) {
		LOOP(0x1a60);
		goto L_1a60;
	}
	rCX = (uint16_t)((uint16_t)(rBP + 0xffde));
	rCX = (uint16_t)alu_sub(0, rCX, 0, 2, 0x0);
	rCX = (uint16_t)alu_add(rCX, rSI, 0, 2, 0x0);
	cpu.df = 0;
	IC(4);
L_1a74:;
	rSI = (uint16_t)alu_dec(rSI, 2, 0x0);
	rAL = (uint8_t)(rds8(LIN(sSS, rSI)));
	{ uint32_t r = alu_sub(rAL, 0xa, 0, 1, 0x1); rAL = (uint8_t)(r); }
	IC(4);
	if (cond(3))
		goto L_1a80;
	{ uint32_t r = alu_add(rAL, 0x3a, 0, 1, 0x3f); rAL = (uint8_t)(r); }
	IC(2);
	goto L_1a83;
L_1a80:;
	{ uint32_t r = alu_add(rAL, rds8(SSA(rBP + 0x4)), 0, 1, 0x3f); rAL = (uint8_t)(r); }
	IC(1);
L_1a83:;
	str_stos(1, 0x0);
	IC(2);
	if (--rCX != 0) {
		LOOP(0x1a74);
		goto L_1a74;
	}
L_1a86:;
	rAL = (uint8_t)(0x0);
	str_stos(1, 0x0);
	sES = pop16();
	rDX = BPW(0xc);
	rAX = BPW(0xa);
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(10);
	cpu.ip = pop16(); rSP += 0xe; return 1;
}

/* 0110:1c5a: probably calloc(): malloc and the routine at c29a */
int rw_crt_1c5a(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x4, 0, 2, 0x0);
	push16(rSI);
	push16(rDI);
	SET_BPW(-0x2, 0x0);
	SET_BPW(-0x4, 0x0);
	(void)alu_sub(BPW(0x6), 0x0, 0, 2, 0x3f);
	IC(9);
	if (cond(4))
		goto L_1c77;
	rAX = BPW(0x6);
	IC(2);
	goto L_1c7a;
L_1c77:;
	rAX = 0x1;
	IC(1);
L_1c7a:;
	SET_BPW(0x6, rAX);
	IC(2);
	goto L_1c83;
L_1c7f:;
	IC(1);
	CALLF_PTR(0xc29a, 0x1c83);
L_1c83:;
	push16(BPW(0x6));
	IC(4);
	CALL_OWN(0x3340, 0x1c8b);
	rCX = pop16();
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rDX), 2, 0x3f);
	IC(5);
	if (cond(5))
		goto L_1c9f;
	rAX = DGW(0xc29a);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0xc29c)), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x1c7f);
		goto L_1c7f;
	}
L_1c9f:;
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(7);
	return retf();
}

/* 0110:201c: probably segread(): the segment registers into a structure */
int rw_crt_201c(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rBX = sES;
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	wr16(LIN(sES, rSI), rBX);
	rAX = BPW(0x4);
	wr16(LIN(sES, (uint16_t)(rSI + 0x0002)), rAX);
	wr16(LIN(sES, (uint16_t)(rSI + 0x0004)), sSS);
	wr16(LIN(sES, (uint16_t)(rSI + 0x0006)), sDS);
	sES = rBX;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(16);
	return retf();
}

/* 0110:2150: probably time(): getdate, gettime and 5aa4 */
int rw_crt_2150(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0xc, 0, 2, 0x3f);
	push16(rSI);
	push16(rDI);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(11);
	CALL_OWN(0x17bd, 0x2162);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(6);
	CALL_OWN(0x17d4, 0x216c);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(10);
	CALL_OWN(0x5aa4, 0x217e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	SET_BPW(-0xa, rDX);
	SET_BPW(-0xc, rAX);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x8)), 2, 0x3f);
	IC(6);
	if (cond(4))
		goto L_219c;
	les_bx(0x6);
	rAX = BPW(-0xc);
	SET_ESW(0x2, rDX);
	wr16(LIN(sES, rBX), rAX);
	IC(4);
L_219c:;
	rDX = BPW(-0xa);
	rAX = BPW(-0xc);
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(7);
	return retf();
}

/* 0110:279a: probably the printf engine (__vprinter) of the runtime, with its helpers */
int rw_crt_279a(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x96, 0, 2, 0x0);
	push16(rSI);
	push16(rDI);
	SET_BPW(-0x12, 0x0);
	SET_BPW(-0x14, 0x50);
	SET_BPW(-0x16, 0x0);
	IC(9);
	goto L_27fe;
L_27fe:;
	push16(sES);
	cpu.df = 0;
	rDI = (uint16_t)((uint16_t)(rBP + 0xff6a));
	SET_BPW(-0x4, rDI);
	IC(4);
L_2807:;
	rDI = BPW(-0x4);
	IC(1);
L_280a:;
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	IC(1);
L_280d:;
	str_lods(1, 0, 0x0);
	{ uint32_t r = alu_logic((uint32_t)(rAL) | (uint32_t)(rAL), 1, 0x8); rAL = (uint8_t)(r); }
	IC(3);
	if (cond(4))
		goto L_2825;
	{ (void)alu_sub(rAL, 0x25, 0, 1, 0x9); }
	IC(2);
	if (cond(4))
		goto L_2828;
L_2817:;
	wrs8(LIN(sSS, rDI), (uint8_t)(rAL));
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x14); uint32_t r = alu_dec(rds8(A), 1, 0x3e); wrs8(A, (uint8_t)(r)); }
	IC(4);
	if (cond(15)) {
		LOOP(0x280d);
		goto L_280d;
	}
	IC(1);
	CALL_NEAR(0x27ca, 0x2823);
	IC(1);
	LOOP(0x280d);
	goto L_280d;
L_2825:;
	IC(1);
	goto L_2c0d;
L_2828:;
	SET_BPW(-0x10, rSI);
	str_lods(1, 0, 0x0);
	{ (void)alu_sub(rAL, 0x25, 0, 1, 0x9); }
	IC(4);
	if (cond(4)) {
		LOOP(0x2817);
		goto L_2817;
	}
	SET_BPW(-0x4, rDI);
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) ^ (uint32_t)(rCX), 2, 0x0);
	SET_BPW(-0xe, rCX);
	SET_BPW(-0x2, 0x20);
	wrs8(SSA(rBP - 0xb), (uint8_t)(rCL));
	SET_BPW(-0x8, 0xffff);
	SET_BPW(-0xa, 0xffff);
	IC(8);
	goto L_284f;
L_284d:;
	str_lods(1, 0, 0x0);
	IC(1);
L_284f:;
	{ uint32_t r = alu_logic((uint32_t)(rAH) ^ (uint32_t)(rAH), 1, 0x0); rAH = (uint8_t)(r); }
	rDX = rAX;
	rBX = rAX;
	{ uint32_t r = alu_sub(rBL, 0x20, 0, 1, 0x0); rBL = (uint8_t)(r); }
	{ (void)alu_sub(rBL, 0x60, 0, 1, 0x3f); }
	IC(6);
	if (cond(3))
		goto L_2870;
	rBL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + 0xc42f))));
	{ (void)alu_sub(rBX, 0x17, 0, 2, 0x3f); }
	IC(3);
	if (cond(6))
		goto L_2869;
	IC(1);
	goto L_2bf9;
L_2869:;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	IC(2);
	{ uint16_t t = rd16(LIN(sCS, (uint16_t)(rBX + 0x2c2d)));
	switch (t) {
	case 0x2889:
		goto L_2889;
	case 0x2873:
		goto L_2873;
	case 0x28be:
		goto L_28be;
	case 0x287e:
		goto L_287e;
	case 0x28ec:
		goto L_28ec;
	case 0x28f9:
		goto L_28f9;
	case 0x2937:
		goto L_2937;
	case 0x293e:
		goto L_293e;
	case 0x2943:
		goto L_2943;
	case 0x28a7:
		goto L_28a7;
	case 0x296c:
		goto L_296c;
	case 0x294a:
		goto L_294a;
	case 0x294e:
		goto L_294e;
	case 0x2952:
		goto L_2952;
	case 0x29cc:
		goto L_29cc;
	case 0x2a79:
		goto L_2a79;
	case 0x2a1c:
		goto L_2a1c;
	case 0x2a3c:
		goto L_2a3c;
	case 0x2bbd:
		goto L_2bbd;
	case 0x2bf9:
		goto L_2bf9;
	case 0x2899:
		goto L_2899;
	case 0x289f:
		goto L_289f;
	default: break;
	}
	return jump_any(0x0110, t); }
L_2870:;
	IC(1);
	goto L_2bf9;
L_2873:;
	{ (void)alu_sub(rCH, 0x0, 0, 1, 0x3f); }
	IC(2);
	if (cond(7)) {
		LOOP(0x2870);
		goto L_2870;
	}
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_logic((uint32_t)(rds16(A)) | (uint32_t)(0x1), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(2);
	LOOP(0x284d);
	goto L_284d;
L_287e:;
	{ (void)alu_sub(rCH, 0x0, 0, 1, 0x3f); }
	IC(2);
	if (cond(7)) {
		LOOP(0x2870);
		goto L_2870;
	}
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_logic((uint32_t)(rds16(A)) | (uint32_t)(0x2), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(2);
	LOOP(0x284d);
	goto L_284d;
L_2889:;
	{ (void)alu_sub(rCH, 0x0, 0, 1, 0x3f); }
	IC(2);
	if (cond(7)) {
		LOOP(0x2870);
		goto L_2870;
	}
	{ uint32_t A = SSA(rBP - 0xb); (void)alu_sub(rds8(A), 0x2b, 0, 1, 0x8); }
	IC(2);
	if (cond(4))
		goto L_2897;
	wrs8(SSA(rBP - 0xb), (uint8_t)(rDL));
	IC(1);
L_2897:;
	IC(1);
	LOOP(0x284d);
	goto L_284d;
L_2899:;
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_logic((uint32_t)(rds16(A)) & (uint32_t)(0xffdf), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(2);
	goto L_28a3;
L_289f:;
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_logic((uint32_t)(rds16(A)) | (uint32_t)(0x20), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(1);
L_28a3:;
	rCH = (uint8_t)(0x5);
	IC(2);
	LOOP(0x284d);
	goto L_284d;
L_28a7:;
	{ (void)alu_sub(rCH, 0x0, 0, 1, 0x9); }
	IC(2);
	if (cond(7))
		goto L_28f9;
	{ uint32_t A = SSA(rBP - 0x2); (void)alu_logic((uint32_t)(rds16(A)) & (uint32_t)(0x2), 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_28dc;
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_logic((uint32_t)(rds16(A)) | (uint32_t)(0x8), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rCH = (uint8_t)(0x1);
	IC(3);
	LOOP(0x284d);
	goto L_284d;
L_28bb:;
	IC(1);
	goto L_2bf9;
L_28be:;
	rDI = BPW(0x4);
	rAX = (uint16_t)(rds16(LIN(sSS, rDI)));
	{ uint32_t A = SSA(rBP + 0x4); uint32_t r = alu_add(rds16(A), 0x2, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	{ (void)alu_sub(rCH, 0x2, 0, 1, 0x1); }
	IC(5);
	if (cond(3))
		goto L_28df;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x10);
	IC(2);
	if (cond(9))
		goto L_28d7;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_logic((uint32_t)(rds16(A)) | (uint32_t)(0x2), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(2);
L_28d7:;
	SET_BPW(-0x8, rAX);
	rCH = (uint8_t)(0x3);
	IC(2);
L_28dc:;
	IC(1);
	LOOP(0x284d);
	goto L_284d;
L_28df:;
	{ (void)alu_sub(rCH, 0x4, 0, 1, 0x3f); }
	IC(2);
	if (cond(5)) {
		LOOP(0x28bb);
		goto L_28bb;
	}
	SET_BPW(-0xa, rAX);
	{ uint32_t r = alu_inc(rCH, 1, 0x0); rCH = (uint8_t)(r); }
	IC(3);
	LOOP(0x284d);
	goto L_284d;
L_28ec:;
	{ (void)alu_sub(rCH, 0x4, 0, 1, 0x3f); }
	IC(2);
	if (cond(3)) {
		LOOP(0x28bb);
		goto L_28bb;
	}
	rCH = (uint8_t)(0x4);
	{ uint32_t A = SSA(rBP - 0xa); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(3);
	LOOP(0x284d);
	goto L_284d;
L_28f9:;
	{ uint32_t t = rAX; rAX = rDX; rDX = (uint16_t)t; }
	{ uint32_t r = alu_sub(rAL, 0x30, 0, 1, 0x0); rAL = (uint8_t)(r); }
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	{ (void)alu_sub(rCH, 0x2, 0, 1, 0x9); }
	IC(5);
	if (cond(7))
		goto L_291b;
	rCH = (uint8_t)(0x2);
	{ uint32_t A = SSA(rBP - 0x8); uint32_t t = rds16(A); wrs16(A, rAX); rAX = (uint16_t)t; }
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x30);
	IC(4);
	if (cond(12)) {
		LOOP(0x28dc);
		goto L_28dc;
	}
	rAX = (uint16_t)alu_shift(23, rAX, 1, 2, 0x0);
	rDX = rAX;
	rAX = (uint16_t)alu_shift(23, rAX, 1, 2, 0x0);
	rAX = (uint16_t)alu_shift(23, rAX, 1, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rDX, 0, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x8); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(7);
	LOOP(0x284d);
	goto L_284d;
L_291b:;
	{ (void)alu_sub(rCH, 0x4, 0, 1, 0x3f); }
	IC(2);
	if (cond(5)) {
		LOOP(0x28bb);
		goto L_28bb;
	}
	{ uint32_t A = SSA(rBP - 0xa); uint32_t t = rds16(A); wrs16(A, rAX); rAX = (uint16_t)t; }
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(4)) {
		LOOP(0x28dc);
		goto L_28dc;
	}
	rAX = (uint16_t)alu_shift(23, rAX, 1, 2, 0x0);
	rDX = rAX;
	rAX = (uint16_t)alu_shift(23, rAX, 1, 2, 0x0);
	rAX = (uint16_t)alu_shift(23, rAX, 1, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rDX, 0, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0xa); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(7);
	LOOP(0x284d);
	goto L_284d;
L_2937:;
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_logic((uint32_t)(rds16(A)) | (uint32_t)(0x10), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(2);
	LOOP(0x28a3);
	goto L_28a3;
L_293e:;
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_logic((uint32_t)(rds16(A)) | (uint32_t)(0x100), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(1);
L_2943:;
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_logic((uint32_t)(rds16(A)) & (uint32_t)(0xffef), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(2);
	LOOP(0x28a3);
	goto L_28a3;
L_294a:;
	rBH = (uint8_t)(0x8);
	IC(2);
	goto L_2958;
L_294e:;
	rBH = (uint8_t)(0xa);
	IC(2);
	goto L_2958;
L_2952:;
	rBH = (uint8_t)(0x10);
	rBL = (uint8_t)(0xe9);
	{ uint32_t r = alu_add(rBL, rDL, 0, 1, 0x0); rBL = (uint8_t)(r); }
	IC(3);
L_2958:;
	wrs8(SSA(rBP - 0xb), (uint8_t)(0x0));
	wrs8(SSA(rBP - 0x5), (uint8_t)(rDL));
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	wrs8(SSA(rBP - 0x6), (uint8_t)(rDL));
	rDI = BPW(0x4);
	rAX = (uint16_t)(rds16(LIN(sSS, rDI)));
	IC(7);
	goto L_297c;
L_296c:;
	rBH = (uint8_t)(0xa);
	wrs8(SSA(rBP - 0x6), (uint8_t)(0x1));
	wrs8(SSA(rBP - 0x5), (uint8_t)(rDL));
	rDI = BPW(0x4);
	rAX = (uint16_t)(rds16(LIN(sSS, rDI)));
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	IC(6);
L_297c:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	SET_BPW(0x6, rSI);
	{ uint32_t A = SSA(rBP - 0x2); (void)alu_logic((uint32_t)(rds16(A)) & (uint32_t)(0x10), 2, 0x8); }
	IC(5);
	if (cond(4))
		goto L_298d;
	rDX = (uint16_t)(rds16(LIN(sSS, rDI)));
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(3);
L_298d:;
	SET_BPW(0x4, rDI);
	rDI = (uint16_t)((uint16_t)(rBP + 0xffbb));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(4);
	if (cond(5))
		goto L_29a9;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(rDX), 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_29a9;
	(void)alu_sub(BPW(-0xa), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_29ad;
	wrs8(LIN(sSS, rDI), (uint8_t)(0x0));
	rAX = rDI;
	IC(3);
	goto L_29bd;
L_29a9:;
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_logic((uint32_t)(rds16(A)) | (uint32_t)(0x4), 2, 0x3f); wrs16(A, (uint16_t)(r)); }
	IC(1);
L_29ad:;
	push16(rDX);
	push16(rAX);
	push16(sSS);
	push16(rDI);
	rAL = (uint8_t)(rBH);
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	push16(rAX);
	rAL = (uint8_t)(rds8(SSA(rBP - 0x6)));
	push16(rAX);
	push16(rBX);
	IC(11);
	CALL_NEAR(0x1a16, 0x29bd);
L_29bd:;
	push16(sSS);
	sES = pop16();
	rDX = BPW(-0xa);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(rDX), 2, 0x3f);
	IC(5);
	if (cond(13))
		goto L_29c9;
	IC(1);
	goto L_2abd;
L_29c9:;
	IC(1);
	goto L_2acb;
L_29cc:;
	wrs8(SSA(rBP - 0x5), (uint8_t)(rDL));
	SET_BPW(0x6, rSI);
	rDI = (uint16_t)((uint16_t)(rBP + 0xffba));
	rBX = BPW(0x4);
	push16((uint16_t)(rds16(LIN(sSS, rBX))));
	rBX = (uint16_t)alu_inc(rBX, 2, 0x0);
	rBX = (uint16_t)alu_inc(rBX, 2, 0x0);
	SET_BPW(0x4, rBX);
	{ uint32_t A = SSA(rBP - 0x2); (void)alu_logic((uint32_t)(rds16(A)) & (uint32_t)(0x20), 2, 0x3f); }
	IC(10);
	if (cond(4))
		goto L_29f7;
	rDX = (uint16_t)(rds16(LIN(sSS, rBX)));
	rBX = (uint16_t)alu_inc(rBX, 2, 0x0);
	rBX = (uint16_t)alu_inc(rBX, 2, 0x3e);
	SET_BPW(0x4, rBX);
	push16(sSS);
	sES = pop16();
	IC(7);
	CALL_NEAR(0x2782, 0x29f4);
	rAL = (uint8_t)(0x3a);
	str_stos(1, 0x0);
	IC(2);
L_29f7:;
	push16(sSS);
	sES = pop16();
	rDX = pop16();
	IC(4);
	CALL_NEAR(0x2782, 0x29fd);
	wrs8(LIN(sSS, rDI), (uint8_t)(0x0));
	wrs8(SSA(rBP - 0x6), (uint8_t)(0x0));
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_logic((uint32_t)(rds16(A)) & (uint32_t)(0xfffb), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rCX = (uint16_t)((uint16_t)(rBP + 0xffba));
	rDI = (uint16_t)alu_sub(rDI, rCX, 0, 2, 0x0);
	{ uint32_t t = rDI; rDI = rCX; rCX = (uint16_t)t; }
	rDX = BPW(-0xa);
	{ (void)alu_sub(rDX, rCX, 0, 2, 0x38); }
	IC(9);
	if (cond(15))
		goto L_2a19;
	rDX = rCX;
	IC(1);
L_2a19:;
	IC(1);
	goto L_2abd;
L_2a1c:;
	SET_BPW(0x6, rSI);
	wrs8(SSA(rBP - 0x5), (uint8_t)(rDL));
	rDI = BPW(0x4);
	rAX = (uint16_t)(rds16(LIN(sSS, rDI)));
	{ uint32_t A = SSA(rBP + 0x4); uint32_t r = alu_add(rds16(A), 0x2, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	push16(sSS);
	sES = pop16();
	rDI = (uint16_t)((uint16_t)(rBP + 0xffbb));
	{ uint32_t r = alu_logic((uint32_t)(rAH) ^ (uint32_t)(rAH), 1, 0x0); rAH = (uint8_t)(r); }
	wrs16(LIN(sSS, rDI), rAX);
	rCX = 0x1;
	IC(12);
	goto L_2b00;
L_2a3c:;
	SET_BPW(0x6, rSI);
	wrs8(SSA(rBP - 0x5), (uint8_t)(rDL));
	rDI = BPW(0x4);
	{ uint32_t A = SSA(rBP - 0x2); (void)alu_logic((uint32_t)(rds16(A)) & (uint32_t)(0x20), 2, 0x8); }
	IC(5);
	if (cond(5))
		goto L_2a59;
	rDI = (uint16_t)(rds16(LIN(sSS, rDI)));
	{ uint32_t A = SSA(rBP + 0x4); uint32_t r = alu_add(rds16(A), 0x2, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	push16(sDS);
	sES = pop16();
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x3f);
	IC(6);
	goto L_2a64;
L_2a59:;
	{ uint32_t A = LIN(sSS, rDI); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rDI = o_; sES = s_; }
	{ uint32_t A = SSA(rBP + 0x4); uint32_t r = alu_add(rds16(A), 0x4, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = sES;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rDI), 2, 0x3f);
	IC(4);
L_2a64:;
	IC(1);
	if (cond(5))
		goto L_2a6b;
	push16(sDS);
	sES = pop16();
	rDI = 0xc428;
	IC(3);
L_2a6b:;
	IC(1);
	CALL_NEAR(0x27b4, 0x2a6e);
	{ (void)alu_sub(rCX, BPW(-0xa), 0, 2, 0x9); }
	IC(2);
	if (cond(6))
		goto L_2a76;
	rCX = BPW(-0xa);
	IC(1);
L_2a76:;
	IC(1);
	goto L_2b00;
L_2a79:;
	SET_BPW(0x6, rSI);
	wrs8(SSA(rBP - 0x5), (uint8_t)(rDL));
	rDI = BPW(0x4);
	rCX = BPW(-0xa);
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) | (uint32_t)(rCX), 2, 0x30);
	IC(6);
	if (cond(13))
		goto L_2a8c;
	rCX = 0x6;
	IC(1);
L_2a8c:;
	push16(sSS);
	push16(rDI);
	push16(rCX);
	push16(sSS);
	rBX = (uint16_t)((uint16_t)(rBP + 0xffbb));
	push16(rBX);
	push16(rDX);
	rAX = 0x1;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) & (uint32_t)(BPW(-0x2)), 2, 0x0);
	push16(rAX);
	rAX = BPW(-0x2);
	{ (void)alu_logic((uint32_t)(rAX) & (uint32_t)(0x100), 2, 0x8); }
	IC(13);
	if (cond(4))
		goto L_2aad;
	rAX = 0x8;
	{ uint32_t A = SSA(rBP + 0x4); uint32_t r = alu_add(rds16(A), 0xa, 0, 2, 0x3f); wrs16(A, (uint16_t)(r)); }
	IC(3);
	goto L_2ab4;
L_2aad:;
	{ uint32_t A = SSA(rBP + 0x4); uint32_t r = alu_add(rds16(A), 0x8, 0, 2, 0x3f); wrs16(A, (uint16_t)(r)); }
	rAX = 0x6;
	IC(2);
L_2ab4:;
	push16(rAX);
	IC(2);
	CALL_NEAR(0x9d6a, 0x2ab8);
	push16(sSS);
	sES = pop16();
	rDI = (uint16_t)((uint16_t)(rBP + 0xffbb));
	IC(3);
L_2abd:;
	{ uint32_t A = SSA(rBP - 0x2); (void)alu_logic((uint32_t)(rds16(A)) & (uint32_t)(0x8), 2, 0x8); }
	IC(2);
	if (cond(4))
		goto L_2adc;
	rDX = BPW(-0x8);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(rDX), 2, 0x3f);
	IC(3);
	if (cond(14))
		goto L_2adc;
L_2acb:;
	IC(1);
	CALL_NEAR(0x27b4, 0x2ace);
	{ uint32_t A = LIN(sES, rDI); (void)alu_sub(rd8(A), 0x2d, 0, 1, 0x8); }
	IC(2);
	if (cond(5))
		goto L_2ad5;
	rCX = (uint16_t)alu_dec(rCX, 2, 0x0);
	IC(1);
L_2ad5:;
	rDX = (uint16_t)alu_sub(rDX, rCX, 0, 2, 0x38);
	IC(2);
	if (cond(14))
		goto L_2adc;
	SET_BPW(-0xe, rDX);
	IC(1);
L_2adc:;
	{ uint32_t A = LIN(sES, rDI); (void)alu_sub(rd8(A), 0x2d, 0, 1, 0x8); }
	IC(2);
	if (cond(4))
		goto L_2aed;
	rAL = (uint8_t)(rds8(SSA(rBP - 0xb)));
	{ uint32_t r = alu_logic((uint32_t)(rAL) | (uint32_t)(rAL), 1, 0x3f); rAL = (uint8_t)(r); }
	IC(3);
	if (cond(4))
		goto L_2afd;
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	wr8(LIN(sES, rDI), (uint8_t)(rAL));
	IC(2);
L_2aed:;
	(void)alu_sub(BPW(-0xe), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(14))
		goto L_2afd;
	rCX = BPW(-0xa);
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) | (uint32_t)(rCX), 2, 0x3f);
	IC(3);
	if (cond(13))
		goto L_2afd;
	{ uint32_t A = SSA(rBP - 0xe); uint32_t r = alu_dec(rds16(A), 2, 0x3e); wrs16(A, (uint16_t)(r)); }
	IC(1);
L_2afd:;
	IC(1);
	CALL_NEAR(0x27b4, 0x2b00);
L_2b00:;
	rSI = rDI;
	rDI = BPW(-0x4);
	rBX = BPW(-0x8);
	rAX = 0x5;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) & (uint32_t)(BPW(-0x2)), 2, 0x0);
	{ (void)alu_sub(rAX, 0x5, 0, 2, 0x8); }
	IC(7);
	if (cond(5))
		goto L_2b26;
	rAH = (uint8_t)(rds8(SSA(rBP - 0x5)));
	{ (void)alu_sub(rAH, 0x6f, 0, 1, 0x8); }
	IC(3);
	if (cond(5))
		goto L_2b28;
	(void)alu_sub(BPW(-0xe), 0x0, 0, 2, 0x38);
	IC(2);
	if (cond(15))
		goto L_2b26;
	SET_BPW(-0xe, 0x1);
	IC(1);
L_2b26:;
	IC(1);
	goto L_2b43;
L_2b28:;
	{ (void)alu_sub(rAH, 0x78, 0, 1, 0x8); }
	IC(2);
	if (cond(4))
		goto L_2b32;
	{ (void)alu_sub(rAH, 0x58, 0, 1, 0x8); }
	IC(2);
	if (cond(5))
		goto L_2b43;
L_2b32:;
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_logic((uint32_t)(rds16(A)) | (uint32_t)(0x40), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rBX = (uint16_t)alu_dec(rBX, 2, 0x0);
	rBX = (uint16_t)alu_dec(rBX, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0xe); uint32_t r = alu_sub(rds16(A), 0x2, 0, 2, 0x30); wrs16(A, (uint16_t)(r)); }
	IC(5);
	if (cond(13))
		goto L_2b43;
	SET_BPW(-0xe, 0x0);
	IC(1);
L_2b43:;
	rCX = (uint16_t)alu_add(rCX, BPW(-0xe), 0, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x2); (void)alu_logic((uint32_t)(rds16(A)) & (uint32_t)(0x2), 2, 0x8); }
	IC(3);
	if (cond(5))
		goto L_2b59;
	IC(1);
	goto L_2b55;
L_2b4f:;
	rAL = (uint8_t)(0x20);
	IC(2);
	CALL_NEAR(0x27c1, 0x2b54);
	rBX = (uint16_t)alu_dec(rBX, 2, 0x0);
	IC(1);
L_2b55:;
	{ (void)alu_sub(rBX, rCX, 0, 2, 0x3f); }
	IC(2);
	if (cond(15)) {
		LOOP(0x2b4f);
		goto L_2b4f;
	}
L_2b59:;
	{ uint32_t A = SSA(rBP - 0x2); (void)alu_logic((uint32_t)(rds16(A)) & (uint32_t)(0x40), 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_2b6b;
	rAL = (uint8_t)(0x30);
	IC(2);
	CALL_NEAR(0x27c1, 0x2b65);
	rAL = (uint8_t)(rds8(SSA(rBP - 0x5)));
	IC(2);
	CALL_NEAR(0x27c1, 0x2b6b);
L_2b6b:;
	rDX = BPW(-0xe);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(rDX), 2, 0x38);
	IC(3);
	if (cond(14))
		goto L_2b99;
	rCX = (uint16_t)alu_sub(rCX, rDX, 0, 2, 0x0);
	rBX = (uint16_t)alu_sub(rBX, rDX, 0, 2, 0x0);
	rAL = (uint8_t)(rd8(LIN(sES, rSI)));
	{ (void)alu_sub(rAL, 0x2d, 0, 1, 0x3f); }
	IC(5);
	if (cond(4))
		goto L_2b85;
	{ (void)alu_sub(rAL, 0x20, 0, 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_2b85;
	{ (void)alu_sub(rAL, 0x2b, 0, 1, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_2b8c;
L_2b85:;
	str_lods(1, 0, 0x0);
	IC(2);
	CALL_NEAR(0x27c1, 0x2b8a);
	rCX = (uint16_t)alu_dec(rCX, 2, 0x0);
	rBX = (uint16_t)alu_dec(rBX, 2, 0x3e);
	IC(2);
L_2b8c:;
	{ uint32_t t = rDX; rDX = rCX; rCX = (uint16_t)t; }
	IC(2);
	if (rCX == 0)
		goto L_2b97;
L_2b90:;
	rAL = (uint8_t)(0x30);
	IC(2);
	CALL_NEAR(0x27c1, 0x2b95);
	IC(1);
	if (--rCX != 0) {
		LOOP(0x2b90);
		goto L_2b90;
	}
L_2b97:;
	{ uint32_t t = rDX; rDX = rCX; rCX = (uint16_t)t; }
	IC(1);
L_2b99:;
	IC(1);
	if (rCX == 0)
		goto L_2bad;
	rBX = (uint16_t)alu_sub(rBX, rCX, 0, 2, 0x1);
	IC(1);
L_2b9d:;
	str_lods(1, 0, 0x0);
	wrs8(LIN(sSS, rDI), (uint8_t)(rAL));
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x14); uint32_t r = alu_dec(rds8(A), 1, 0x3e); wrs8(A, (uint8_t)(r)); }
	IC(5);
	if (cond(15))
		goto L_2bab;
	IC(1);
	CALL_NEAR(0x27ca, 0x2bab);
L_2bab:;
	IC(1);
	if (--rCX != 0) {
		LOOP(0x2b9d);
		goto L_2b9d;
	}
L_2bad:;
	rBX = (uint16_t)alu_logic((uint32_t)(rBX) | (uint32_t)(rBX), 2, 0x3f);
	IC(2);
	if (cond(14))
		goto L_2bba;
	rCX = rBX;
	IC(1);
L_2bb3:;
	rAL = (uint8_t)(0x20);
	IC(2);
	CALL_NEAR(0x27c1, 0x2bb8);
	IC(1);
	if (--rCX != 0) {
		LOOP(0x2bb3);
		goto L_2bb3;
	}
L_2bba:;
	IC(1);
	LOOP(0x280a);
	goto L_280a;
L_2bbd:;
	SET_BPW(0x6, rSI);
	rDI = BPW(0x4);
	{ uint32_t A = SSA(rBP - 0x2); (void)alu_logic((uint32_t)(rds16(A)) & (uint32_t)(0x20), 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_2bd5;
	rDI = (uint16_t)(rds16(LIN(sSS, rDI)));
	{ uint32_t A = SSA(rBP + 0x4); uint32_t r = alu_add(rds16(A), 0x2, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	push16(sDS);
	sES = pop16();
	IC(5);
	goto L_2bdc;
L_2bd5:;
	{ uint32_t A = LIN(sSS, rDI); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rDI = o_; sES = s_; }
	{ uint32_t A = SSA(rBP + 0x4); uint32_t r = alu_add(rds16(A), 0x4, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(2);
L_2bdc:;
	rAX = 0x50;
	{ uint32_t r = alu_sub(rAL, rds8(SSA(rBP - 0x14)), 0, 1, 0x0); rAL = (uint8_t)(r); }
	rAX = (uint16_t)alu_add(rAX, BPW(-0x12), 0, 2, 0x0);
	wr16(LIN(sES, rDI), rAX);
	{ uint32_t A = SSA(rBP - 0x2); (void)alu_logic((uint32_t)(rds16(A)) & (uint32_t)(0x10), 2, 0x8); }
	IC(6);
	if (cond(4))
		goto L_2bf6;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	wr16(LIN(sES, rDI), 0x0);
	IC(3);
L_2bf6:;
	IC(1);
	LOOP(0x2807);
	goto L_2807;
L_2bf9:;
	rSI = BPW(-0x10);
	sES = BPW(0x8);
	rDI = BPW(-0x4);
	rAL = (uint8_t)(0x25);
	IC(4);
L_2c04:;
	IC(1);
	CALL_NEAR(0x27c1, 0x2c07);
	str_lods(1, 0, 0x0);
	{ uint32_t r = alu_logic((uint32_t)(rAL) | (uint32_t)(rAL), 1, 0x3f); rAL = (uint8_t)(r); }
	IC(3);
	if (cond(5)) {
		LOOP(0x2c04);
		goto L_2c04;
	}
L_2c0d:;
	{ uint32_t A = SSA(rBP - 0x14); (void)alu_sub(rds8(A), 0x50, 0, 1, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_2c16;
	IC(1);
	CALL_NEAR(0x27ca, 0x2c16);
L_2c16:;
	sES = pop16();
	(void)alu_sub(BPW(-0x16), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_2c22;
	rAX = 0xffff;
	IC(2);
	goto L_2c25;
L_2c22:;
	rAX = BPW(-0x12);
	IC(1);
L_2c25:;
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(5);
	cpu.ip = pop16(); rSP += 0xc; return 1;
}

/* 0110:27b4: part of the printf engine with no calls */
int rw_crt_27b4(void)
{
	push16(rDI);
	rCX = 0xffff;
	{ uint32_t r = alu_logic((uint32_t)(rAL) ^ (uint32_t)(rAL), 1, 0x1); rAL = (uint8_t)(r); }
	str_scas(1, 0xf2);
	{ uint32_t r = ~(uint32_t)(rCX); rCX = (uint16_t)(r); }
	rCX = (uint16_t)alu_dec(rCX, 2, 0x3e);
	rDI = pop16();
	IC(8);
	cpu.ip = pop16(); return 1;
}

/* 0110:27ca: part of the printf engine: the output routine called through a pointer */
int rw_crt_27ca(void)
{
	push16(rBX);
	push16(rCX);
	push16(rDX);
	push16(sES);
	rAX = (uint16_t)((uint16_t)(rBP + 0xff6a));
	rDI = (uint16_t)alu_sub(rDI, rAX, 0, 2, 0x3f);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xff6a));
	push16(rAX);
	push16(rDI);
	push16(BPW(0xc));
	push16(BPW(0xa));
	IC(13);
	{ uint16_t t_ = rd16(SSA(rBP + 0xe)); CALL_NEAR(t_, 0x27e4); }
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_27ed;
	SET_BPW(-0x16, 0x1);
	IC(1);
L_27ed:;
	SET_BPW(-0x14, 0x50);
	{ uint32_t A = SSA(rBP - 0x12); uint32_t r = alu_add(rds16(A), rDI, 0, 2, 0x3f); wrs16(A, (uint16_t)(r)); }
	rDI = (uint16_t)((uint16_t)(rBP + 0xff6a));
	sES = pop16();
	rDX = pop16();
	rCX = pop16();
	rBX = pop16();
	IC(8);
	cpu.ip = pop16(); return 1;
}

/* 0110:3688: probably int86(): the registers in and out of 36bd (with 201c) */
int rw_crt_3688(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	push16(rSI);
	push16(rDI);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(11);
	CALL_OWN(0x201c, 0x369a);
	rCX = pop16();
	rCX = pop16();
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	push16(BPW(0xe));
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(12);
	CALL_OWN(0x36bd, 0x36b4);
	rSP = (uint16_t)alu_add(rSP, 0xe, 0, 2, 0x3f);
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(6);
	return retf();
}

/* 0110:36bd: probably intr(): writes "int n; retf" on the stack and calls it (run natively by int86_stub in gen.h) */
int rw_crt_36bd(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0xe, 0, 2, 0x0);
	push16(rSI);
	push16(rDI);
	push16(sDS);
	rCX = (uint16_t)((uint16_t)(rBP + 0xfff2));
	SET_BPW(-0x4, rCX);
	SET_BPW(-0x2, sSS);
	wrs8(SSA(rBP - 0xe), (uint8_t)(0x55));
	wrs8(SSA(rBP - 0xd), (uint8_t)(0xcd));
	rAX = BPW(0x6);
	wrs8(SSA(rBP - 0xc), (uint8_t)(rAL));
	SET_BPW(-0xb, 0xcb5d);
	{ (void)alu_sub(rAL, 0x25, 0, 1, 0x3f); }
	IC(16);
	if (cond(2))
		goto L_36fb;
	{ (void)alu_sub(rAL, 0x26, 0, 1, 0x3f); }
	IC(2);
	if (cond(7))
		goto L_36fb;
	wrs8(SSA(rBP - 0xb), (uint8_t)(0x36));
	SET_BPW(-0xa, 0x68f);
	SET_BPW(-0x8, rCX);
	SET_BPW(-0x6, 0xcb5d);
	IC(4);
L_36fb:;
	{ uint32_t A = SSA(rBP + 0x10); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sDS = s_; }
	push16((uint16_t)(rd16(LIN(sDS, rSI))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rSI + 0x0006)))));
	{ uint32_t A = SSA(rBP + 0x8); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sDS = s_; }
	rAX = (uint16_t)(rd16(LIN(sDS, rSI)));
	rBX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rSI + 0x0002))));
	rCX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rSI + 0x0004))));
	rDX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rSI + 0x0006))));
	rDI = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rSI + 0x000a))));
	rSI = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rSI + 0x0008))));
	sDS = pop16();
	sES = pop16();
	cpu.cf = 0;
	IC(14);
	{ uint32_t a_ = SSA(rBP - 0x4); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x371d); }
	push16(flags_get());
	push16(flags_get());
	push16(rSI);
	push16(sDS);
	push16(sES);
	{ uint32_t A = SSA(rBP + 0x10); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sDS = s_; }
	{ uint16_t v_ = pop16(); wr16(LIN(sDS, rSI), v_); }
	{ uint16_t v_ = pop16(); wr16(LIN(sDS, (uint16_t)(rSI + 0x0006)), v_); }
	{ uint32_t A = SSA(rBP + 0xc); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sDS = s_; }
	{ uint16_t v_ = pop16(); wr16(LIN(sDS, (uint16_t)(rSI + 0x0008)), v_); }
	{ uint16_t v_ = pop16(); wr16(LIN(sDS, (uint16_t)(rSI + 0x000e)), v_); }
	{ uint16_t v_ = pop16(); wr16(LIN(sDS, (uint16_t)(rSI + 0x000c)), v_); }
	{ uint32_t A = LIN(sDS, (uint16_t)(rSI + 0x000c)); uint32_t r = alu_logic((uint32_t)(rd16(A)) & (uint32_t)(0x1), 2, 0x3f); wr16(A, (uint16_t)(r)); }
	wr16(LIN(sDS, (uint16_t)(rSI + 0x000a)), rDI);
	wr16(LIN(sDS, (uint16_t)(rSI + 0x0006)), rDX);
	wr16(LIN(sDS, (uint16_t)(rSI + 0x0004)), rCX);
	wr16(LIN(sDS, (uint16_t)(rSI + 0x0002)), rBX);
	wr16(LIN(sDS, rSI), rAX);
	sDS = pop16();
	IC(20);
	if (cond(4))
		goto L_3751;
	push16(rAX);
	push16(rAX);
	IC(3);
	CALL_NEAR(0x1983, 0x3750);
	rAX = pop16();
	IC(1);
L_3751:;
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(5);
	return retf();
}

/* 0110:3bfb: part of the date and time to seconds (5b46, 5d42, lxmul_near) */
int rw_crt_3bfb(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	push16(rSI);
	push16(rDI);
	IC(8);
	CALL_OWN(0x5b46, 0x3c08);
	rDX = DGW(0xc8f0);
	rAX = DGW(0xc8ee);
	rAX = (uint16_t)alu_add(rAX, 0xa600, 0, 2, 0x1);
	rDX = (uint16_t)alu_add(rDX, 0x12ce, cpu.cf, 2, 0x0);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, 0xf844, 0, 2, 0x3f);
	SET_BPW(-0x6, rAX);
	rCL = (uint8_t)(0x2);
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	rAX = (uint16_t)alu_shift(26, rAX, n, 2, 0x3f); }
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	push16(rAX);
	push16(rDX);
	rDX = 0x786;
	rAX = 0x1f80;
	rCX = pop16();
	rBX = pop16();
	IC(20);
	CALL_NEAR(0x1f14, 0x3c3a);
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_add(rds16(A), rDX, cpu.cf, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) & (uint32_t)(0x3), 2, 0x3f);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	push16(rAX);
	push16(rDX);
	rDX = 0x1e1;
	rAX = 0x3380;
	rCX = pop16();
	rBX = pop16();
	IC(12);
	CALL_NEAR(0x1f14, 0x3c54);
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_add(rds16(A), rDX, cpu.cf, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x6); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x3), 1, 0x8); }
	IC(4);
	if (cond(4))
		goto L_3c69;
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_add(rds16(A), 0x5180, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_add(rds16(A), 0x1, cpu.cf, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(2);
L_3c69:;
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) ^ (uint32_t)(rCX), 2, 0x0);
	les_bx(0x6);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0003))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	SET_BPW(-0x6, rAX);
	IC(7);
	goto L_3c86;
L_3c79:;
	{ uint32_t A = SSA(rBP - 0x6); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rBX = BPW(-0x6);
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + 0xc5e6))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rCX = (uint16_t)alu_add(rCX, rAX, 0, 2, 0x0);
	IC(5);
L_3c86:;
	(void)alu_sub(BPW(-0x6), 0x0, 0, 2, 0x38);
	IC(2);
	if (cond(15)) {
		LOOP(0x3c79);
		goto L_3c79;
	}
	les_bx(0x6);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0002))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rCX = (uint16_t)alu_add(rCX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0003)); (void)alu_sub(rd8(A), 0x2, 0, 1, 0x38); }
	IC(7);
	if (cond(14))
		goto L_3ca5;
	{ uint32_t A = LIN(sES, rBX); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x3), 1, 0x8); }
	IC(2);
	if (cond(5))
		goto L_3ca5;
	rCX = (uint16_t)alu_inc(rCX, 2, 0x0);
	IC(1);
L_3ca5:;
	rAX = 0x18;
	alu_mul1(1, rCX, 2, 0x0);
	les_bx(0xa);
	rDL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0001))));
	rDH = (uint8_t)(0x0);
	rAX = (uint16_t)alu_add(rAX, rDX, 0, 2, 0x0);
	SET_BPW(-0x8, rAX);
	(void)alu_sub(DGW(0xc8f2), 0x0, 0, 2, 0x8);
	IC(9);
	if (cond(4))
		goto L_3cde;
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0001))));
	rAH = (uint8_t)(0x0);
	push16(rAX);
	push16(rCX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, 0xf84e, 0, 2, 0x3f);
	push16(rAX);
	IC(11);
	CALL_NEAR(0x5d42, 0x3cd7);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_3cde;
	{ uint32_t A = SSA(rBP - 0x8); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(1);
L_3cde:;
	rAX = BPW(-0x8);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	push16(rAX);
	push16(rDX);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x3f);
	rAX = 0xe10;
	rCX = pop16();
	rBX = pop16();
	IC(9);
	CALL_NEAR(0x1f14, 0x3cee);
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_add(rds16(A), rDX, cpu.cf, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	les_bx(0xa);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAH = (uint8_t)(0x0);
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) ^ (uint32_t)(rCX), 2, 0x0);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x3f);
	push16(rAX);
	rAX = 0x3c;
	rBX = pop16();
	IC(11);
	CALL_NEAR(0x1f14, 0x3d08);
	les_bx(0xa);
	rBL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0003))));
	rBH = (uint8_t)(0x0);
	rAX = (uint16_t)alu_add(rAX, rBX, 0, 2, 0x1);
	rDX = (uint16_t)alu_add(rDX, 0x0, cpu.cf, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_add(rds16(A), rDX, cpu.cf, 2, 0x3f); wrs16(A, (uint16_t)(r)); }
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(14);
	return retf();
}

/* 0110:4650: a runtime routine filling a stream's buffer (dos_read, 4b4a) */
int rw_crt_4650(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x4, 0, 2, 0x0);
	push16(rSI);
	push16(rDI);
	IC(6);
	goto L_4757;
L_465b:;
	{ uint32_t A = SSA(rBP + 0x8); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	les_bx(0x4);
	rAX = ESW(0x6);
	{ (void)alu_sub(rAX, BPW(0x8), 0, 2, 0x9); }
	IC(5);
	if (cond(6))
		goto L_466f;
	rAX = BPW(0x8);
	IC(2);
	goto L_4676;
L_466f:;
	les_bx(0x4);
	rAX = ESW(0x6);
	IC(2);
L_4676:;
	SET_BPW(-0x2, rAX);
	les_bx(0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x40), 1, 0x8); }
	IC(4);
	if (cond(5))
		goto L_4686;
	IC(1);
	goto L_4712;
L_4686:;
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0006)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_4690;
	IC(1);
	goto L_4712;
L_4690:;
	rAX = ESW(0x6);
	{ (void)alu_sub(rAX, BPW(0x8), 0, 2, 0x1); }
	IC(3);
	if (cond(3))
		goto L_4712;
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_4712;
	{ uint32_t A = SSA(rBP + 0x8); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	SET_BPW(-0x2, 0x0);
	IC(3);
	goto L_46bb;
L_46a9:;
	les_bx(0x4);
	rBX = (uint16_t)alu_add(rBX, 0x6, 0, 2, 0x0);
	SET_BPW(-0x4, rBX);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP + 0x8); uint32_t r = alu_sub(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(6);
L_46bb:;
	les_bx(0x4);
	rAX = ESW(0x6);
	{ (void)alu_sub(rAX, BPW(0x8), 0, 2, 0x3f); }
	IC(4);
	if (cond(6)) {
		LOOP(0x46a9);
		goto L_46a9;
	}
	push16(BPW(-0x2));
	push16(BPW(0xc));
	push16(BPW(0xa));
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0004))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	push16(rAX);
	IC(9);
	CALL_OWN(0x1fce, 0x46db);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rDX = rAX;
	{ (void)alu_sub(rDX, 0xffff, 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_46ef;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	les_bx(0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); uint32_t r = alu_logic((uint32_t)(rd16(A)) | (uint32_t)(0x10), 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(3);
L_46ef:;
	{ uint32_t A = SSA(rBP + 0xa); uint32_t r = alu_add(rds16(A), rDX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	{ (void)alu_sub(rDX, BPW(-0x2), 0, 2, 0x8); }
	IC(3);
	if (cond(4))
		goto L_4757;
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	{ uint32_t A = SSA(rBP + 0x8); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(3);
L_46ff:;
	les_bx(0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); uint32_t r = alu_logic((uint32_t)(rd16(A)) | (uint32_t)(0x20), 2, 0x3f); wr16(A, (uint16_t)(r)); }
	IC(3);
	goto L_4760;
L_4709:;
	les_bx(0xa);
	wr8(LIN(sES, rBX), (uint8_t)(rDL));
	{ uint32_t A = SSA(rBP + 0xa); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(3);
L_4712:;
	{ uint32_t A = SSA(rBP + 0x8); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = BPW(0x8);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x9);
	IC(4);
	if (cond(4))
		goto L_4752;
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_dec(rds16(A), 2, 0x8); wrs16(A, (uint16_t)(r)); }
	IC(2);
	if (cond(4))
		goto L_4752;
	les_bx(0x4);
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_dec(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	IC(3);
	if (cond(12))
		goto L_473e;
	rDX = ESW(0xe);
	rSI = ESW(0xc);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x000c)); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	sES = rDX;
	rAL = (uint8_t)(rd8(LIN(sES, rSI)));
	rAH = (uint8_t)(0x0);
	IC(7);
	goto L_474b;
L_473e:;
	push16(BPW(0x6));
	push16(BPW(0x4));
	IC(5);
	CALL_OWN(0x4b4a, 0x4749);
	rCX = pop16();
	rCX = pop16();
	IC(2);
L_474b:;
	rDX = rAX;
	{ (void)alu_sub(rAX, 0xffff, 0, 2, 0x8); }
	IC(3);
	if (cond(5)) {
		LOOP(0x4709);
		goto L_4709;
	}
L_4752:;
	{ (void)alu_sub(rDX, 0xffff, 0, 2, 0x8); }
	IC(2);
	if (cond(4)) {
		LOOP(0x46ff);
		goto L_46ff;
	}
L_4757:;
	(void)alu_sub(BPW(0x8), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_4760;
	IC(1);
	LOOP(0x465b);
	goto L_465b;
L_4760:;
	rAX = BPW(0x8);
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(6);
	cpu.ip = pop16(); rSP += 0xa; return 1;
}

/* 0110:476b: a runtime routine reading a stream (4650, 1923, lxmul_near) */
int rw_crt_476b(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x6, 0, 2, 0x0);
	push16(rSI);
	push16(rDI);
	(void)alu_sub(BPW(0xa), 0x0, 0, 2, 0x8);
	IC(7);
	if (cond(5))
		goto L_477e;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_47ff;
L_477e:;
	rBX = BPW(0xa);
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) ^ (uint32_t)(rCX), 2, 0x0);
	rAX = BPW(0xc);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x3f);
	IC(5);
	CALL_NEAR(0x1f14, 0x478b);
	SET_BPW(-0x4, rDX);
	SET_BPW(-0x6, rAX);
	{ (void)alu_sub(rDX, 0x1, 0, 2, 0x3f); }
	IC(4);
	if (cond(7))
		goto L_47bc;
	IC(1);
	if (cond(2))
		goto L_479c;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(3))
		goto L_47bc;
L_479c:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(BPW(-0x6));
	push16(BPW(0x10));
	push16(BPW(0xe));
	IC(6);
	CALL_NEAR(0x4650, 0x47ae);
	rDX = BPW(-0x6);
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x0);
	push16(rDX);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x3f);
	rAX = pop16();
	if (unlikely(alu_div(0, BPW(0xa), 2))) { IC(5); BAIL_RW(0x47b7); }
	IC(7);
	goto L_47ff;
L_47bc:;
	rAX = BPW(0xc);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	SET_BPW(-0x2, rAX);
	IC(4);
	goto L_47d9;
L_47c5:;
	rBX = BPW(0xa);
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) ^ (uint32_t)(rCX), 2, 0x3f);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	IC(5);
	CALL_NEAR(0x1923, 0x47d3);
	SET_BPW(0x8, rDX);
	SET_BPW(0x6, rAX);
	IC(2);
L_47d9:;
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_47f9;
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(BPW(0xa));
	push16(BPW(0x10));
	push16(BPW(0xe));
	IC(6);
	CALL_NEAR(0x4650, 0x47f5);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(2);
	if (cond(4)) {
		LOOP(0x47c5);
		goto L_47c5;
	}
L_47f9:;
	rAX = BPW(0xc);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x2), 0, 2, 0x3f);
	IC(2);
L_47ff:;
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(5);
	return retf();
}

/* 0110:4c6f: a runtime helper with no calls */
int rw_crt_4c6f(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x4, 0, 2, 0x0);
	push16(rSI);
	push16(rDI);
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rDI = o_; sES = s_; }
	rAX = sES;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rDI), 2, 0x8);
	IC(9);
	if (cond(4))
		goto L_4ca0;
	rAL = (uint8_t)(0x0);
	rAH = (uint8_t)(rd8(LIN(sES, rDI)));
	rCX = 0xffff;
	cpu.df = 0;
	str_scas(1, 0xf2);
	{ uint32_t r = ~(uint32_t)(rCX); rCX = (uint16_t)(r); }
	rCX = (uint16_t)alu_dec(rCX, 2, 0x8);
	IC(8);
	if (cond(4))
		goto L_4ca0;
	{ uint32_t A = DSA(0xc972); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rDI = o_; sES = s_; }
	SET_BPW(-0x2, sES);
	rBX = sES;
	rBX = (uint16_t)alu_logic((uint32_t)(rBX) | (uint32_t)(rDI), 2, 0x8);
	SET_BPW(-0x4, rDI);
	IC(6);
	if (cond(5))
		goto L_4cad;
L_4ca0:;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	goto L_4cd9;
L_4ca6:;
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_add(rds16(A), 0x4, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x4); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rDI = o_; sES = s_; }
	IC(2);
L_4cad:;
	{ uint32_t A = LIN(sES, rDI); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rDI = o_; sES = s_; }
	rBX = sES;
	rBX = (uint16_t)alu_logic((uint32_t)(rBX) | (uint32_t)(rDI), 2, 0x8);
	IC(4);
	if (cond(4)) {
		LOOP(0x4ca0);
		goto L_4ca0;
	}
	rAL = (uint8_t)(rd8(LIN(sES, rDI)));
	{ uint32_t r = alu_logic((uint32_t)(rAL) | (uint32_t)(rAL), 1, 0x8); rAL = (uint8_t)(r); }
	IC(3);
	if (cond(4)) {
		LOOP(0x4ca0);
		goto L_4ca0;
	}
	{ (void)alu_sub(rAH, rAL, 0, 1, 0x8); }
	IC(2);
	if (cond(5)) {
		LOOP(0x4ca6);
		goto L_4ca6;
	}
	rBX = rCX;
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + rDI)); (void)alu_sub(rd8(A), 0x3d, 0, 1, 0x9); }
	IC(3);
	if (cond(5)) {
		LOOP(0x4ca6);
		goto L_4ca6;
	}
	push16(sDS);
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sDS = s_; }
	str_cmps(1, 3, 0xf3);
	sDS = pop16();
	{ uint32_t t = rBX; rBX = rCX; rCX = (uint16_t)t; }
	IC(6);
	if (cond(5)) {
		LOOP(0x4ca6);
		goto L_4ca6;
	}
	rDI = (uint16_t)alu_inc(rDI, 2, 0x3e);
	rAX = rDI;
	rDX = sES;
	IC(3);
L_4cd9:;
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(5);
	return retf();
}

/* 0110:4d07: a runtime helper with no calls */
int rwo_crt_4d07(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rDX = sDS;
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rDI = o_; sES = s_; }
	{ uint32_t A = SSA(rBP + 0xa); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sDS = s_; }
	rCX = BPW(0xe);
	rCX = (uint16_t)alu_shift(24, rCX, 1, 2, 0x3f);
	cpu.df = 0;
	str_movs(2, 3, 0xf3);
	IC(12);
	if (cond(3))
		goto L_4d1f;
	str_movs(1, 3, 0x0);
	IC(1);
L_4d1f:;
	sDS = rDX;
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(7);
	return retf();
}

/* 0110:570f: a runtime routine (4d07) */
int rw_crt_570f(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	a_[4] = BPW(0x8);
	a_[3] = BPW(0xc);
	a_[2] = BPW(0xa);
	les_bx(0x4);
	a_[1] = ESW(0x2);
	a_[0] = (uint16_t)(rd16(LIN(sES, rBX)));
	IC(13);
	LIB_CALL(5, L_MEMCPY, CALL_OWN(0x4d07, 0x572c), 0x572c, lib_memcpy(FP(a_[1], a_[0]), FP(a_[3], a_[2]), a_[4]));
	rAX = BPW(0x8);
	les_bx(0x4);
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_add(rd16(A), rAX, 0, 2, 0x3f); wr16(A, (uint16_t)(r)); }
	push16(rBX);
	push16(sES);
	sES = ESW(0x2);
	rAX = sES;
	sES = pop16();
	rBX = pop16();
	rBX = (uint16_t)(rd16(LIN(sES, rBX)));
	sES = rAX;
	wr8(LIN(sES, rBX), (uint8_t)(0x0));
	rAX = BPW(0x8);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(18);
	cpu.ip = pop16(); rSP += 0xa; return 1;
}

/* 0110:5754: probably sprintf() through the engine (279a) */
int rwo_crt_5754(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	les_bx(0x6);
	wr8(LIN(sES, rBX), (uint8_t)(0x0));
	rAX = 0x570f;
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0x0006));
	push16(rAX);
	push16(BPW(0xc));
	push16(BPW(0xa));
	rAX = (uint16_t)((uint16_t)(rBP + 0x000e));
	push16(rAX);
	IC(16);
	CALL_NEAR(0x279a, 0x5776);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 0110:577a: a printf-type routine through the engine (279a) */
int rwo_crt_577a(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	les_bx(0x6);
	wr8(LIN(sES, rBX), (uint8_t)(0x0));
	rAX = 0x570f;
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0x0006));
	push16(rAX);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(BPW(0xe));
	IC(15);
	CALL_NEAR(0x279a, 0x579b);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 0110:584d: a runtime helper with no calls */
int rwo_crt_584d(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	cpu.df = 0;
	{ uint32_t A = SSA(rBP + 0xa); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rDI = o_; sES = s_; }
	rSI = rDI;
	{ uint32_t r = alu_logic((uint32_t)(rAL) ^ (uint32_t)(rAL), 1, 0x3f); rAL = (uint8_t)(r); }
	rCX = 0xffff;
	str_scas(1, 0xf2);
	{ uint32_t r = ~(uint32_t)(rCX); rCX = (uint16_t)(r); }
	push16(sDS);
	rAX = sES;
	sDS = rAX;
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rDI = o_; sES = s_; }
	str_movs(1, 3, 0xf3);
	sDS = pop16();
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(23);
	return retf();
}

/* 0110:5902: a runtime helper with no calls */
int rwo_crt_5902(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rDI = o_; sES = s_; }
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	{ (void)alu_sub(rAX, BPW(0x8), 0, 2, 0x9); }
	IC(8);
	if (cond(5))
		goto L_5915;
	{ (void)alu_sub(rAX, rDI, 0, 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_591f;
L_5915:;
	cpu.df = 0;
	rCX = 0xffff;
	str_scas(1, 0xf2);
	{ uint32_t t = rAX; rAX = rCX; rCX = (uint16_t)t; }
	{ uint32_t r = ~(uint32_t)(rAX); rAX = (uint16_t)(r); }
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	IC(6);
L_591f:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 0110:5aa4: probably dostounix(): a date and time to seconds (3bfb) */
int rw_crt_5aa4(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(11);
	CALL_OWN(0x3bfb, 0x5aba);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(5);
	return retf();
}

/* 0110:5b46: a runtime routine of the time and date code (calls 4c6f, 584d, 5902, 595b, 3f49, 4d51 and lxmul_near) */
int rw_crt_5b46(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x6, 0, 2, 0x3f);
	push16(rSI);
	push16(rDI);
	push16(sDS);
	rAX = 0xc8f4;
	push16(rAX);
	IC(11);
	CALL_OWN(0x4c6f, 0x5b58);
	rCX = pop16();
	rCX = pop16();
	SET_BPW(-0x4, rDX);
	SET_BPW(-0x6, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rDX), 2, 0x3f);
	IC(6);
	if (cond(5))
		goto L_5b67;
	IC(1);
	goto L_5bfc;
L_5b67:;
	a_[1] = rDX;
	a_[0] = BPW(-0x6);
	IC(5);
	LIB_CALL(2, L_STRLEN, CALL_OWN(0x5902, 0x5b70), 0x5b70, lib_strlen(FP(a_[1], a_[0])));
	rCX = a_[0];
	rCX = a_[1];
	{ (void)alu_sub(rAX, 0x4, 0, 2, 0x3f); }
	IC(4);
	if (cond(3))
		goto L_5b7a;
	IC(1);
	goto L_5bfc;
L_5b7a:;
	les_bx(-0x6);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rBX = rAX;
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + 0xc2eb))));
	rAH = (uint8_t)(0x0);
	{ (void)alu_logic((uint32_t)(rAL) & (uint32_t)(0xc), 1, 0x3f); }
	IC(8);
	if (cond(4))
		goto L_5bfc;
	rBX = BPW(-0x6);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0001))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rBX = rAX;
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + 0xc2eb))));
	rAH = (uint8_t)(0x0);
	{ (void)alu_logic((uint32_t)(rAL) & (uint32_t)(0xc), 1, 0x3f); }
	IC(8);
	if (cond(4))
		goto L_5bfc;
	rBX = BPW(-0x6);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0002))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rBX = rAX;
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + 0xc2eb))));
	rAH = (uint8_t)(0x0);
	{ (void)alu_logic((uint32_t)(rAL) & (uint32_t)(0xc), 1, 0x3f); }
	IC(8);
	if (cond(4))
		goto L_5bfc;
	rBX = BPW(-0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0003)); (void)alu_sub(rd8(A), 0x2d, 0, 1, 0x8); }
	IC(3);
	if (cond(4))
		goto L_5bd4;
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0003)); (void)alu_sub(rd8(A), 0x2b, 0, 1, 0x8); }
	IC(2);
	if (cond(4))
		goto L_5bd4;
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0003))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rBX = rAX;
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xc2eb)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x2), 1, 0x3f); }
	IC(5);
	if (cond(4))
		goto L_5bfc;
L_5bd4:;
	les_bx(-0x6);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0003))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rBX = rAX;
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + 0xc2eb))));
	rAH = (uint8_t)(0x0);
	{ (void)alu_logic((uint32_t)(rAL) & (uint32_t)(0x2), 1, 0x8); }
	IC(8);
	if (cond(5))
		goto L_5c38;
	rBX = BPW(-0x6);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0004))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rBX = rAX;
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + 0xc2eb))));
	rAH = (uint8_t)(0x0);
	{ (void)alu_logic((uint32_t)(rAL) & (uint32_t)(0x2), 1, 0x3f); }
	IC(8);
	if (cond(5))
		goto L_5c38;
L_5bfc:;
	SET_DGW(0xc8f2, 0x1);
	SET_DGW(0xc8f0, 0x0);
	SET_DGW(0xc8ee, 0x4650);
	push16(sDS);
	rAX = 0xc8f7;
	push16(rAX);
	push16(DGW(0xc8e8));
	push16(DGW(0xc8e6));
	IC(11);
	CALL_OWN(0x584d, 0x5c20);
	push16(a_[3] = sDS);
	rAX = 0xc8fb;
	push16(a_[2] = rAX);
	push16(a_[1] = DGW(0xc8ec));
	push16(a_[0] = DGW(0xc8ea));
	IC(8);
	LIB_CALL_PUSHED(L_STRCPY, CALL_OWN(0x584d, 0x5c32), 0x5c32, lib_strcpy(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	IC(2);
	goto L_5d3c;
L_5c38:;
	rAX = 0x4;
	push16(rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	push16(rAX);
	push16(DGW(0xc8ec));
	push16(DGW(0xc8ea));
	IC(9);
	CALL_OWN(0x4d51, 0x5c4c);
	rAX = 0x3;
	push16(rAX);
	push16(BPW(-0x4));
	push16(BPW(-0x6));
	push16(DGW(0xc8e8));
	push16(DGW(0xc8e6));
	IC(9);
	CALL_OWN(0x595b, 0x5c63);
	rSP = (uint16_t)alu_add(rSP, 0x12, 0, 2, 0x0);
	les_bx_ds(0xc8e6);
	wr8(LIN(sES, (uint16_t)(rBX + 0x0003)), (uint8_t)(0x0));
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_add(rAX, 0x3, 0, 2, 0x3f);
	push16(BPW(-0x4));
	push16(rAX);
	IC(10);
	CALL_OWN(0x3f49, 0x5c7e);
	rCX = pop16();
	rCX = pop16();
	push16(rAX);
	push16(rDX);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x3f);
	rAX = 0xe10;
	rCX = pop16();
	rBX = pop16();
	IC(9);
	CALL_NEAR(0x1f14, 0x5c8c);
	SET_DGW(0xc8f0, rDX);
	SET_DGW(0xc8ee, rAX);
	SET_DGW(0xc8f2, 0x0);
	SET_BPW(-0x2, 0x3);
	IC(5);
	goto L_5d2d;
L_5ca1:;
	les_bx(-0x6);
	rBX = (uint16_t)alu_add(rBX, BPW(-0x2), 0, 2, 0x0);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rBX = rAX;
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xc2eb)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0xc), 1, 0x8); }
	IC(7);
	if (cond(4))
		goto L_5d2a;
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x2), 0, 2, 0x3f);
	a_[1] = BPW(-0x4);
	a_[0] = rAX;
	IC(7);
	LIB_CALL(2, L_STRLEN, CALL_OWN(0x5902, 0x5cc3), 0x5cc3, lib_strlen(FP(a_[1], a_[0])));
	rCX = a_[0];
	rCX = a_[1];
	{ (void)alu_sub(rAX, 0x3, 0, 2, 0x3f); }
	IC(4);
	if (cond(2))
		goto L_5d3c;
	rBX = BPW(-0x2);
	sES = BPW(-0x4);
	rBX = (uint16_t)alu_add(rBX, BPW(-0x6), 0, 2, 0x0);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0001))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rBX = rAX;
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + 0xc2eb))));
	rAH = (uint8_t)(0x0);
	{ (void)alu_logic((uint32_t)(rAL) & (uint32_t)(0xc), 1, 0x3f); }
	IC(10);
	if (cond(4))
		goto L_5d3c;
	rBX = BPW(-0x2);
	rBX = (uint16_t)alu_add(rBX, BPW(-0x6), 0, 2, 0x0);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0002))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rBX = rAX;
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + 0xc2eb))));
	rAH = (uint8_t)(0x0);
	{ (void)alu_logic((uint32_t)(rAL) & (uint32_t)(0xc), 1, 0x3f); }
	IC(9);
	if (cond(4))
		goto L_5d3c;
	rAX = 0x3;
	push16(rAX);
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x2), 0, 2, 0x3f);
	push16(BPW(-0x4));
	push16(rAX);
	push16(DGW(0xc8ec));
	push16(DGW(0xc8ea));
	IC(11);
	CALL_OWN(0x595b, 0x5d16);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	les_bx_ds(0xc8ea);
	wr8(LIN(sES, (uint16_t)(rBX + 0x0003)), (uint8_t)(0x0));
	SET_DGW(0xc8f2, 0x1);
	IC(5);
	goto L_5d3c;
L_5d2a:;
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(1);
L_5d2d:;
	les_bx(-0x6);
	rBX = (uint16_t)alu_add(rBX, BPW(-0x2), 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd8(A), 0x0, 0, 1, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_5d3c;
	IC(1);
	LOOP(0x5ca1);
	goto L_5ca1;
L_5d3c:;
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(5);
	return retf();
}

/* 0110:5d42: a runtime helper with no calls */
int rw_crt_5d42(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x2, 0, 2, 0x0);
	push16(rSI);
	push16(rDI);
	(void)alu_sub(BPW(0x6), 0x0, 0, 2, 0x8);
	IC(7);
	if (cond(5))
		goto L_5d83;
	rAX = BPW(0x8);
	SET_BPW(-0x2, rAX);
	(void)alu_sub(BPW(0x8), 0x3b, 0, 2, 0x1);
	IC(4);
	if (cond(2))
		goto L_5d69;
	rAX = BPW(0x4);
	rAX = (uint16_t)alu_add(rAX, 0x46, 0, 2, 0x0);
	{ (void)alu_logic((uint32_t)(rAL) & (uint32_t)(0x3), 1, 0x8); }
	IC(4);
	if (cond(5))
		goto L_5d69;
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(1);
L_5d69:;
	SET_BPW(0x6, 0x0);
	IC(2);
	goto L_5d73;
L_5d70:;
	{ uint32_t A = SSA(rBP + 0x6); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(1);
L_5d73:;
	rBX = BPW(0x6);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xc8cc))));
	{ (void)alu_sub(rAX, BPW(-0x2), 0, 2, 0x9); }
	IC(5);
	if (cond(6)) {
		LOOP(0x5d70);
		goto L_5d70;
	}
	IC(1);
	goto L_5da3;
L_5d83:;
	rBX = BPW(0x6);
	rBX = (uint16_t)alu_dec(rBX, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xc8cc))));
	{ uint32_t A = SSA(rBP + 0x8); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	(void)alu_sub(BPW(0x6), 0x3, 0, 2, 0x9);
	IC(7);
	if (cond(6))
		goto L_5da3;
	rAX = BPW(0x4);
	rAX = (uint16_t)alu_add(rAX, 0x46, 0, 2, 0x0);
	{ (void)alu_logic((uint32_t)(rAL) & (uint32_t)(0x3), 1, 0x8); }
	IC(4);
	if (cond(5))
		goto L_5da3;
	{ uint32_t A = SSA(rBP + 0x8); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(1);
L_5da3:;
	(void)alu_sub(BPW(0x6), 0x4, 0, 2, 0x9);
	IC(2);
	if (cond(2))
		goto L_5e24;
	IC(1);
	if (cond(4))
		goto L_5db3;
	(void)alu_sub(BPW(0x6), 0xa, 0, 2, 0x3f);
	IC(2);
	if (cond(7))
		goto L_5e24;
	IC(1);
	if (cond(5))
		goto L_5e1f;
L_5db3:;
	rBX = BPW(0x6);
	rBX = (uint16_t)alu_shift(23, rBX, 1, 2, 0x0);
	(void)alu_sub(BPW(0x4), 0x10, 0, 2, 0x38);
	IC(4);
	if (cond(14))
		goto L_5dcd;
	(void)alu_sub(BPW(0x6), 0x4, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_5dcd;
	rCX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xc8ca))));
	rCX = (uint16_t)alu_add(rCX, 0x7, 0, 2, 0x0);
	IC(3);
	goto L_5dd1;
L_5dcd:;
	rCX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xc8cc))));
	IC(1);
L_5dd1:;
	rBX = BPW(0x4);
	rBX = (uint16_t)alu_add(rBX, 0x7b2, 0, 2, 0x0);
	{ (void)alu_logic((uint32_t)(rBL) & (uint32_t)(0x3), 1, 0x8); }
	IC(4);
	if (cond(4))
		goto L_5dde;
	rCX = (uint16_t)alu_dec(rCX, 2, 0x0);
	IC(1);
L_5dde:;
	rBX = BPW(0x4);
	rBX = (uint16_t)alu_inc(rBX, 2, 0x0);
	rBX = (uint16_t)alu_shift(26, rBX, 1, 2, 0x0);
	rBX = (uint16_t)alu_shift(26, rBX, 1, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rCX, 0, 2, 0x0);
	rAX = 0x16d;
	alu_mul1(0, BPW(0x4), 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x4, 0, 2, 0x0);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rBX = 0x7;
	if (unlikely(alu_div(0, rBX, 2))) { IC(11); BAIL_RW(0x5df8); }
	rCX = (uint16_t)alu_sub(rCX, rDX, 0, 2, 0x0);
	rAX = BPW(0x8);
	(void)alu_sub(BPW(0x6), 0x4, 0, 2, 0x8);
	IC(16);
	if (cond(5))
		goto L_5e13;
	{ (void)alu_sub(rAX, rCX, 0, 2, 0x3f); }
	IC(2);
	if (cond(7))
		goto L_5e1f;
	IC(1);
	if (cond(5))
		goto L_5e24;
	{ uint32_t A = SSA(rBP + 0xa); (void)alu_sub(rds8(A), 0x2, 0, 1, 0x3f); }
	IC(2);
	if (cond(2))
		goto L_5e24;
	IC(1);
	goto L_5e1f;
L_5e13:;
	{ (void)alu_sub(rAX, rCX, 0, 2, 0x3f); }
	IC(2);
	if (cond(2))
		goto L_5e1f;
	IC(1);
	if (cond(5))
		goto L_5e24;
	{ uint32_t A = SSA(rBP + 0xa); (void)alu_sub(rds8(A), 0x1, 0, 1, 0x3f); }
	IC(2);
	if (cond(7))
		goto L_5e24;
L_5e1f:;
	rAX = 0x1;
	IC(2);
	goto L_5e26;
L_5e24:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_5e26:;
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(5);
	cpu.ip = pop16(); rSP += 0x8; return 1;
}
