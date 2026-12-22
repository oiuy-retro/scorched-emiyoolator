/*
 * Rewritten functions of code segment 182b (tools/names.txt: "explode"): the
 * line walker that shots and explosions draw with, and the parts of an
 * explosion. See rewrite_impl.h for how they still work on the simulated
 * machine, and x87.h for their floating point.
 *
 * Variables of the game used here (DGROUP offsets):
 *   ce34/ce36 the explosion's centre (x, y), ce38 the colour it draws in,
 *   ef38/ef3c/ef40/ef42 the field's bottom, right, top and left edges,
 *   510e the field's sides don't wrap, ef46 the sounds on, 1bdc a constant
 *   (degrees to radians), ef00/ef04 the two routines that flash a tank,
 *   eef4/eef8 putpixel and getpixel (far pointers).
 */
#include "rewrite_impl.h"
#include "dg_names.h"
#include "x87.h"

/* call far dword ss:[bp + o] (a callback passed as an argument) */
#define CALLF_BP(o, ret)                                                            \
	do {                                                                        \
		uint32_t a_ = SSA(rBP + (o));                                       \
		uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2);                        \
		CALLF(ts_, to_, ret);                                               \
	} while (0)

/* 182b:0733 void path_follow(int x1, int y1, int x2, int y2,
 * int (far *at)(int x, int y)): walks the line from (x1, y1) to (x2, y2)
 * pixel by pixel (Bresenham) and calls at for each pixel, x2, y2 not
 * included; stops early when at returns 0. Locals: -2/-4 the pixel, -6/-8
 * the step in x and y, -10/-12 the step along the long axis, -14/-16/-18
 * the error's changes and the error, -20 the count. */
int rw_path_follow(void)
{
	if (unlikely(hal_on) && hal_run(HAL_big_turret_iter))
		return 1;
	enter(0x16);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0744);
	SET_BPW(-2, BPW(6));
	SET_BPW(-4, BPW(8));
	rAX = BPW(10);
	rAX = (uint16_t)alu_sub(rAX, BPW(6), 0, 2, 0x0);
	rDI = rAX;
	rAX = BPW(12);
	rAX = (uint16_t)alu_sub(rAX, BPW(8), 0, 2, 0x0);
	rSI = rAX;
	rDI = (uint16_t)alu_logic((uint32_t)rDI | (uint32_t)rDI, 2, 0x30);
	IC(12);
	if (!cond(13)) {
		rAX = rDI;
		rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x0);
		rDI = rAX;
		SET_BPW(-6, 0xffff);
		IC(5);
	} else {
		SET_BPW(-6, 1);
		IC(1);
	}
	rSI = (uint16_t)alu_logic((uint32_t)rSI | (uint32_t)rSI, 2, 0x30);
	IC(2);
	if (!cond(13)) {
		rAX = rSI;
		rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x0);
		rSI = rAX;
		SET_BPW(-8, 0xffff);
		IC(5);
	} else {
		SET_BPW(-8, 1);
		IC(1);
	}
	(void)alu_sub(rDI, rSI, 0, 2, 0x30);
	IC(2);
	if (!cond(13)) {
		/* steeper than flat: swap the axes */
		SET_BPW(-0x16, rDI);
		rDI = rSI;
		rSI = BPW(-0x16);
		SET_BPW(-10, 0);
		rAX = BPW(-8);
		SET_BPW(-12, rAX);
		IC(7);
	} else {
		rAX = BPW(-6);
		SET_BPW(-10, rAX);
		SET_BPW(-12, 0);
		IC(3);
	}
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
	SET_BPW(-0x14, 0);
	IC(14);
	for (;;) {
		(void)alu_sub(BPW(-0x14), rDI, 0, 2, 0x3f);
		IC(2);
		if (!cond(14)) {
			IC(1);
			break;
		}
		LOOP(0x07d2);
		push16(BPW(-4));
		push16(BPW(-2));
		IC(3);
		CALLF_BP(0xe, 0x07db);
		rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
		rAX = (uint16_t)alu_logic((uint32_t)rAX | (uint32_t)rAX, 2, 0x3f);
		IC(3);
		if (!cond(5)) {
			IC(1);
			break;
		}
		(void)alu_sub(BPW(-0x12), 0, 0, 2, 0x30);
		IC(2);
		if (cond(13)) {
			rAX = BPW(-6);
			SET_BPW(-2, alu_add(BPW(-2), rAX, 0, 2, 0x0));
			rAX = BPW(-8);
			SET_BPW(-4, alu_add(BPW(-4), rAX, 0, 2, 0x0));
			rAX = BPW(-0xe);
			IC(5);
		} else {
			rAX = BPW(-10);
			SET_BPW(-2, alu_add(BPW(-2), rAX, 0, 2, 0x0));
			rAX = BPW(-12);
			SET_BPW(-4, alu_add(BPW(-4), rAX, 0, 2, 0x0));
			rAX = BPW(-0x10);
			IC(6);
		}
		SET_BPW(-0x12, alu_add(BPW(-0x12), rAX, 0, 2, 0x0));
		SET_BPW(-0x14, alu_inc(BPW(-0x14), 2, 0x0));
		IC(2);
	}
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 182b:03b5 void explode_flash(int tank): flashes the tank 40 times
 * (the routines at ef00 and ef04) with a rising whistle, or a short wait
 * each time when the sounds are off */
int rw_explode_flash(void)
{
	enter(2);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x03c6);
	rSI = 0x3e8;
	rDI = (uint16_t)alu_logic((uint32_t)rDI ^ (uint32_t)rDI, 2, 0x0);
	IC(3);
	for (;;) {
		(void)alu_sub(rDI, 0x28, 0, 2, 0x30);
		IC(2);
		if (!cond(12))
			break;
		LOOP(0x03cd);
		rSI = (uint16_t)alu_add(rSI, 0xc8, 0, 2, 0x0);
		(void)alu_sub(rSI, 0xfa0, 0, 2, 0x3f);
		IC(3);
		if (!cond(14)) {
			rSI = 0x3e8;
			IC(1);
		}
		rAX = BPW(6);
		SET_BPW(-2, rAX);
		push16(8);
		push16(BPW(-2));
		IC(5);
		CALLF_PTR(0xef00, 0x03e9);
		rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x3f);
		push16(8);
		push16(BPW(-2));
		IC(4);
		CALLF_PTR(0xef04, 0x03f5);
		rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
		(void)alu_sub(DGW(DG_CFG_SOUND), 0, 0, 2, 0x3f);
		IC(3);
		if (!cond(4)) {
			push16(rSI);
			IC(2);
			CALLF(0x0110, 0xa281, 0x0405); /* sound */
			IC(1);
		} else {
			push16(5);
			IC(2);
			CALLF(0x0110, 0x9af6, 0x040e); /* delay */
		}
		rCX = pop16();
		rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
		IC(2);
	}
	(void)alu_sub(DGW(DG_CFG_SOUND), 0, 0, 2, 0x3f);
	IC(2);
	if (!cond(4)) {
		IC(1);
		CALLF(0x4681, 0x0168, 0x0421); /* nosound */
	}
	IC(1);
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 182b:0427 int explode_dot(int x, int y): one dot in three out of four
 * misses; the dot goes in the colour ce38, at x wrapped round the field's
 * sides when they wrap; off the top or bottom nothing */
int rw_explode_dot(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(6);
	rDI = BPW(8);
	STACK_CHECK(8, 0x043d);
	(void)alu_sub(rDI, DGW(0xef40), 0, 2, 0x3f);
	IC(2);
	if (cond(12))
		goto out_jmp;
	(void)alu_sub(rDI, DGW(0xef38), 0, 2, 0x3f);
	IC(2);
	if (!cond(14))
		goto out_jmp;
	(void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x30);
	IC(2);
	if (!cond(12)) {
		(void)alu_sub(rSI, DGW(0xef3c), 0, 2, 0x3f);
		IC(2);
		if (cond(14))
			goto draw;
	}
	(void)alu_sub(DGW(0x510e), 0, 0, 2, 0x3f);
	IC(2);
	if (!cond(5))
		goto out_jmp;
	(void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x30);
	IC(2);
	if (!cond(13)) {
		rAX = DGW(0xef42);
		rAX = (uint16_t)alu_sub(rAX, rSI, 0, 2, 0x0);
		rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
		rDX = DGW(0xef3c);
		rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x3f);
		rSI = rDX;
		IC(7);
	} else {
		rAX = rSI;
		rAX = (uint16_t)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x0);
		rAX = (uint16_t)alu_add(rAX, DGW(0xef42), 0, 2, 0x1);
		rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
		rSI = rAX;
		IC(5);
	}
draw:
	push16(4);
	IC(2);
	CALLF(0x2d09, 0x048b, 0x048a); /* random(4) */
	rCX = pop16();
	(void)alu_sub(rAX, 2, 0, 2, 0x3f);
	IC(3);
	if (!cond(5)) {
		push16(DGW(0xce38));
		push16(rDI);
		push16(rSI);
		IC(4);
		CALLF_PTR(0xeef4, 0x049a); /* putpixel */
		rSP = (uint16_t)alu_add(rSP, 6, 0, 2, 0x3f);
		IC(1);
	}
out_jmp:
	IC(1);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 182b:04a3 int explode_dots4(int dx, int dy): explode_dot at the four
 * mirror images of (dx, dy) round the centre ce34, ce36; the walker's
 * callback for explode_rays, so it returns 1 (go on) */
int rw_explode_dots4(void)
{
	static const uint16_t ret[4] = { 0x04c9, 0x04dc, 0x04ef, 0x0502 };
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(6);
	rDI = BPW(8);
	STACK_CHECK(8, 0x04b9);
	for (int i = 0; i < 4; i++) {
		if (i)
			rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
		rAX = DGW(0xce36);
		rAX = (uint16_t)((i & 1) ? alu_sub(rAX, rDI, 0, 2, 0x0) : alu_add(rAX, rDI, 0, 2, 0x0));
		push16(rAX);
		rAX = DGW(0xce34);
		rAX = (uint16_t)((i & 2) ? alu_sub(rAX, rSI, 0, 2, 0x3f) : alu_add(rAX, rSI, 0, 2, 0x3f));
		push16(rAX);
		IC(i ? 9 : 8);
		CALL_OWN(0x0427, ret[i]);
	}
	rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x3f);
	rAX = 1;
	IC(3);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 182b:050e void explode_undot(int x, int y): a pixel still in the
 * explosion's colour ce38 gets its sky back (the callback that clears an
 * explosion's disc) */
int rw_explode_undot(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(6);
	rDI = BPW(8);
	STACK_CHECK(8, 0x0524);
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF_PTR(0xeef8, 0x052a); /* getpixel */
	rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
	(void)alu_sub(rAX, DGW(0xce38), 0, 2, 0x3f);
	IC(3);
	if (!cond(5)) {
		push16(rDI);
		push16(rSI);
		IC(3);
		CALLF(0x33d2, 0x1519, 0x053a); /* sky_point */
		rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x3f);
		IC(1);
	}
	IC(1);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 182b:0543 void explode_rays(int x, int y): a burst of rays round (x, y),
 * each drawn as dots by path_follow and explode_dots4 at angles a random
 * step apart, growing in steps of 2 to a random radius of 45 to 104, with a
 * crackle; then each tank within that radius is hit for 20, the disc is
 * cleared back to sky (explode_undot) and the dirt settles. The ray's end is
 * found with sin and cos of the angle (in degrees, times the constant at
 * 1bdc) times the length, rounded with ftol, as the original's x87 code
 * does. Locals: -2/-6 the tank list's place (far), -8 the ray, -10 the
 * length, -12 the radius, -14 a word for fild, -16/-18 the ray's end,
 * -26 the angle in radians (double). */
int rw_explode_rays(void)
{
	enter(0x1a);
	push16(rSI);
	push16(rDI);
	rDI = BPW(6);
	STACK_CHECK(6, 0x0557);
	SET_BPW(-2, 0);
	push16(0x3c);
	IC(3);
	CALLF(0x2d09, 0x048b, 0x0563); /* random(60) */
	rCX = pop16();
	rAX = (uint16_t)alu_add(rAX, 0x2d, 0, 2, 0x0);
	SET_BPW(-0xc, rAX);
	rSI = (uint16_t)alu_logic((uint32_t)rSI ^ (uint32_t)rSI, 2, 0x3f);
	SET_DGW(0xce38, 0xfa);
	push16(DGW(0xce38));
	IC(7);
	CALLF(0x3fb1, 0x028f, 0x057b);
	rCX = pop16();
	push16(0x14);
	push16(0x2d);
	push16(0x3f);
	push16(DGW(0xce38));
	IC(6);
	CALLF(0x467b, 0x0005, 0x058b); /* the colour's palette entry */
	rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x0);
	SET_DGW(0xce34, rDI);
	rAX = BPW(8);
	SET_DGW(0xce36, rAX);
	SET_BPW(-0xa, 5);
	IC(6);
	for (;;) {
		rAX = BPW(-0xa);
		(void)alu_sub(rAX, BPW(-0xc), 0, 2, 0x3f);
		IC(3);
		if (cond(13))
			break;
		IC(1);
		LOOP(0x05a0);
		SET_BPW(-8, 0);
		IC(2);
		for (;;) {
			(void)alu_sub(BPW(-8), 4, 0, 2, 0x3f);
			IC(2);
			if (cond(13))
				break;
			IC(1);
			LOOP(0x05a8);
			/* the ray's end: sin and cos of the angle times the length */
			SET_BPW(-0xe, rSI);
			x87_fild_m16(SSA(rBP - 0xe));
			x87_op_m64(X87_MUL, DSA(0x1bdc));
			x87_fst_m64(SSA(rBP - 0x1a), 1);
			push16(sSS);
			rAX = (uint16_t)(rBP - 0x12);
			push16(rAX);
			push16(sSS);
			rAX = (uint16_t)(rBP - 0x10);
			push16(rAX);
			x87_fld_m64(SSA(rBP - 0x1a));
			rSP = (uint16_t)alu_sub(rSP, 8, 0, 2, 0x3f);
			x87_fst_m64(SSA(rBP - 0x2e), 1);
			IC(16);
			CALLF(0x0110, 0x1204, 0x05d6); /* sin */
			rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x3f);
			rAX = BPW(-0xa);
			SET_BPW(-0xe, rAX);
			x87_fild_m16(SSA(rBP - 0xe));
			x87_reg(6, 0xc9); /* fmulp */
			IC(6);
			CALLF(0x0110, 0x14df, 0x05eb); /* ftol */
			push16(rAX);
			x87_fld_m64(SSA(rBP - 0x1a));
			rSP = (uint16_t)alu_sub(rSP, 8, 0, 2, 0x3f);
			x87_fst_m64(SSA(rBP - 0x30), 1);
			IC(6);
			CALLF(0x0110, 0x13d1, 0x05fe); /* cos */
			rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x3f);
			rAX = BPW(-0xa);
			SET_BPW(-0xe, rAX);
			x87_fild_m16(SSA(rBP - 0xe));
			x87_reg(6, 0xc9); /* fmulp */
			IC(6);
			CALLF(0x0110, 0x14df, 0x0613); /* ftol */
			push16(rAX);
			push16(0);
			push16(0);
			IC(4);
			CALLF(0x3edc, 0x00a1, 0x061d); /* the end point, into -16/-18 */
			rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
			push16(0x1e);
			IC(3);
			CALLF(0x2d09, 0x048b, 0x0627); /* random(30) */
			rCX = pop16();
			rSI = (uint16_t)alu_add(rSI, rAX, 0, 2, 0x0);
			(void)alu_sub(rSI, 0x5a, 0, 2, 0x38);
			IC(4);
			if (!cond(14)) {
				rSI = (uint16_t)alu_sub(rSI, 0x5a, 0, 2, 0x0);
				IC(1);
			}
			(void)alu_sub(DGW(DG_CFG_SOUND), 0, 0, 2, 0x3f);
			IC(2);
			if (!cond(4)) {
				push16(0x2710);
				IC(2);
				CALLF(0x0110, 0xa281, 0x0641); /* sound */
				rCX = pop16();
				IC(1);
			}
			push16(0x182b);
			push16(0x04a3);
			push16(BPW(-0x12));
			push16(BPW(-0x10));
			push16(0);
			push16(0);
			IC(9);
			CALL_OWN(0x0733, 0x0657); /* path_follow(0, 0, end, explode_dots4) */
			rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
			(void)alu_sub(DGW(DG_CFG_SOUND), 0, 0, 2, 0x3f);
			IC(3);
			if (!cond(4)) {
				IC(1);
				CALLF(0x4681, 0x0168, 0x0666); /* nosound */
			}
			SET_BPW(-8, alu_inc(BPW(-8), 2, 0x0));
			IC(1);
		}
		IC(1);
		CALLF(0x22f6, 0x0220, 0x0677); /* the keyboard */
		SET_BPW(-0xa, alu_add(BPW(-0xa), 2, 0, 2, 0x0));
		IC(1);
	}
	IC(1);
	/* each tank within the radius is hit */
	for (;;) {
		push16(sSS);
		rAX = (uint16_t)(rBP - 6);
		push16(rAX);
		push16(sSS);
		rAX = (uint16_t)(rBP - 2);
		push16(rAX);
		IC(7);
		CALLF(0x2b26, 0x1648, 0x0702); /* the next tank */
		rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x0);
		rAX = (uint16_t)alu_logic((uint32_t)rAX | (uint32_t)rAX, 2, 0x3f);
		IC(3);
		if (cond(4))
			break;
		IC(1);
		LOOP(0x0688);
		les_bx(-6);
		(void)alu_sub(ESW(0xe), rDI, 0, 2, 0x3f);
		IC(3);
		if (!cond(5)) {
			les_bx(-6);
			rAX = ESW(0x10);
			(void)alu_sub(rAX, BPW(8), 0, 2, 0x3f);
			IC(4);
			if (cond(4))
				continue;
		}
		les_bx(-6);
		push16(ESW(0x10));
		les_bx(-6);
		push16(ESW(0xe));
		push16(BPW(8));
		push16(rDI);
		IC(7);
		CALLF(0x3d80, 0x002b, 0x06b4); /* the squared distance */
		rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x0);
		rSP = (uint16_t)alu_sub(rSP, 8, 0, 2, 0x3f);
		x87_fst_m64(SSA(rBP - 0x26), 1);
		IC(5);
		CALLF(0x0110, 0x0fc8, 0x06c5); /* sqrt */
		rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x20);
		rAX = BPW(-0xc);
		SET_BPW(-0xe, rAX);
		x87_fild_m16(SSA(rBP - 0xe));
		x87_reg(6, 0xd9); /* fcompp */
		x87_fstsw_m(SSA(rBP - 0xe));
		rAX = BPW(-0xe);
		exec_sahf();
		IC(10);
		if (cond(6))
			continue;
		push16(1);
		push16(0x14);
		push16(BPW(-4));
		push16(BPW(-6));
		IC(5);
		CALLF(0x3a22, 0x04b2, 0x06f0); /* hit the tank */
		rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x3f);
		IC(1);
	}
	push16(0x182b);
	push16(0x050e);
	push16(BPW(-0xc));
	push16(BPW(8));
	push16(rDI);
	IC(6);
	CALLF(0x3d80, 0x09ca, 0x071e); /* the disc, cleared by explode_undot */
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(BPW(-0xc));
	push16(rDI);
	IC(4);
	CALLF(0x173c, 0x0078, 0x072a); /* the dirt settles */
	rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x3f);
	IC(2);
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 182b:0005 void tank_death(far *tank): a tank is destroyed. In the status
 * modes 0 and 2 (5188) its place on the status line is drawn again, the
 * game is told (31a8:0263, and 1254:0315 for what tanks say where 5118 or
 * the tank allow it), its place is cleared and the dirt settles round it;
 * then one of eleven ways to go is picked at random (random(11), never the
 * ninth while 50d8 is set) and run through the original's jump table: a
 * flash and a bang, flashes with puffs in the tank's colours, a burst of
 * rays (explode_rays), a shower (16b0) and others drawn by other parts of
 * the game. Last, in status mode 1, its boxes on the status line are drawn
 * again. This rewrite keeps the original's jumps as labels named by the
 * original's addresses (L_ip). */
int rw_tank_death(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x8);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0016);
	(void)alu_sub(DGW(DG_CFG_DIE_COMMENTS), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_0024;
	(void)alu_sub(DGW(DG_CFG_DIE_COMMENTS), 0x2, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_006d;
L_0024:;
	push16(DGW(0xef28));
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xb, 0, 2, 0x1);
	push16(rAX);
	rAX = DGW(0xe9de);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	push16(DGW(0x518e));
	push16(DGW(0xe9dc));
	IC(10);
	CALLF_PTR(0xef14, 0x0040);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	les_bx(0x6);
	push16(ESW(0x1a));
	IC(4);
	CALLF(0x3fb1, 0x028f, 0x004f);
	rCX = pop16();
	les_bx(0x6);
	push16(ESW(0xb8));
	push16(ESW(0xb6));
	push16(DGW(0x518e));
	push16(DGW(0xe9dc));
	IC(7);
	CALLF(0x4699, 0x0684, 0x006a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(1);
L_006d:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(DGW(0x5184));
	push16(DGW(DG_CUR_TANK));
	IC(5);
	CALLF(0x31a8, 0x0263, 0x0080);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_TALKING_TANKS), 0x1, 0, 2, 0x3f);
	IC(3);
	if (cond(15))
		goto L_0094;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0022)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_00a2;
L_0094:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x1254, 0x0315, 0x009f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_00a2:;
	les_bx(0x6);
	rSI = ESW(0xe);
	les_bx(0x6);
	rDI = ESW(0x10);
	les_bx(0x6);
	SET_ESW(0x18, 0x0);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_BPW(-0x4, rDX);
	SET_BPW(-0x6, rAX);
	push16(0);
	push16(0x1);
	push16(BPW(-0x4));
	push16(BPW(-0x6));
	IC(15);
	CALLF(0x3a22, 0x0007, 0x00d4);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x1);
	push16(0);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(6);
	CALLF(0x2b26, 0x0fe8, 0x00e6);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x10);
	push16(rSI);
	IC(4);
	CALLF(0x173c, 0x0078, 0x00f1);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_00f4:;
	a_[0] = 0xb;
	IC(2);
	GAME_STACK(1, 0x00fb); rAX = game_random(a_[0]);
	rCX = a_[0];
	SET_BPW(-0x2, rAX);
	(void)alu_sub(DGW(0x50d8), 0x0, 0, 2, 0x8);
	IC(4);
	if (cond(4))
		goto L_010c;
	(void)alu_sub(BPW(-0x2), 0x8, 0, 2, 0x3f);
	IC(2);
	if (cond(4)) {
		LOOP(0x00f4);
		goto L_00f4;
	}
L_010c:;
	rBX = BPW(-0x2);
	{ (void)alu_sub(rBX, 0xb, 0, 2, 0x3f); }
	IC(3);
	if (cond(6))
		goto L_0117;
	IC(1);
	goto L_02b3;
L_0117:;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	IC(2);
	{ uint16_t t = rd16(LIN(sCS, (uint16_t)(rBX + 0x39d)));
	switch (t) {
	case 0x011e:
		goto L_011e;
	case 0x0145:
		goto L_0145;
	case 0x015a:
		goto L_015a;
	case 0x0187:
		goto L_0187;
	case 0x01e5:
		goto L_01e5;
	case 0x0200:
		goto L_0200;
	case 0x0219:
		goto L_0219;
	case 0x023e:
		goto L_023e;
	case 0x0262:
		goto L_0262;
	case 0x0270:
		goto L_0270;
	case 0x0279:
		goto L_0279;
	case 0x02a9:
		goto L_02a9;
	default: break;
	}
	BAIL_RW(t); }
L_011e:;
	les_bx(0x6);
	push16(ESW(0x1a));
	IC(5);
	CALL_OWN(0x03b5, 0x012a);
	rCX = pop16();
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALLF(0x3a22, 0x015d, 0x0136);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(0xa);
	push16(0x64);
	IC(4);
	CALLF(0x4681, 0x0007, 0x0142);
	IC(1);
	goto L_01df;
L_0145:;
	les_bx(0x6);
	push16(ESW(0x1a));
	IC(5);
	CALL_OWN(0x03b5, 0x0151);
	rCX = pop16();
	push16(0x1);
	push16(DGW(0x1242));
	IC(4);
	goto L_01ca;
L_015a:;
	les_bx(0x6);
	push16(ESW(0x1a));
	IC(5);
	CALL_OWN(0x03b5, 0x0166);
	rCX = pop16();
	push16(0);
	push16(DGW(0x1242));
	push16(rDI);
	push16(rSI);
	IC(6);
	CALLF(0x3e2e, 0x015a, 0x0174);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x64);
	IC(3);
	CALLF(0x0110, 0x9af6, 0x017e);
	rCX = pop16();
	push16(0x1);
	push16(DGW(0x1276));
	IC(4);
	goto L_01ca;
L_0187:;
	les_bx(0x6);
	push16(ESW(0x1a));
	IC(5);
	CALL_OWN(0x03b5, 0x0193);
	rCX = pop16();
	push16(0);
	push16(DGW(0x1242));
	push16(rDI);
	push16(rSI);
	IC(6);
	CALLF(0x3e2e, 0x015a, 0x01a1);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x64);
	IC(3);
	CALLF(0x0110, 0x9af6, 0x01ab);
	rCX = pop16();
	push16(0);
	push16(DGW(0x1276));
	push16(rDI);
	push16(rSI);
	IC(6);
	CALLF(0x3e2e, 0x015a, 0x01b9);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x64);
	IC(3);
	CALLF(0x0110, 0x9af6, 0x01c3);
	rCX = pop16();
	push16(0x1);
	push16(DGW(0x12aa));
	IC(3);
L_01ca:;
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF(0x3e2e, 0x015a, 0x01d1);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(1);
L_01d4:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x3a22, 0x015d, 0x01df);
L_01df:;
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_02b3;
L_01e5:;
	les_bx(0x6);
	push16(ESW(0x1a));
	IC(5);
	CALL_OWN(0x03b5, 0x01f1);
	rCX = pop16();
	push16(0xffff);
	push16(rDI);
	push16(rSI);
	IC(5);
	CALLF(0x1ede, 0x01b4, 0x01fb);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(2);
	LOOP(0x01d4);
	goto L_01d4;
L_0200:;
	les_bx(0x6);
	push16(ESW(0x1a));
	IC(5);
	CALL_OWN(0x03b5, 0x020c);
	rCX = pop16();
	push16(rDI);
	push16(rSI);
	IC(6);
	CALL_OWN(0x0543, 0x0214);
L_0214:;
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	LOOP(0x01d4);
	goto L_01d4;
L_0219:;
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_DGW(0xdd5a, rDX);
	SET_DGW(0xdd58, rAX);
	push16(rDI);
	push16(rSI);
	IC(7);
	CALLF(0x16b0, 0x0081, 0x022d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_DGW(0xdd5a, 0x0);
	SET_DGW(0xdd58, 0x0);
	IC(4);
	goto L_02b3;
L_023e:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x3a22, 0x015d, 0x0249);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	les_bx(0x6);
	push16(ESW(0x10));
	les_bx(0x6);
	push16(ESW(0xe));
	IC(6);
	CALLF(0x1e5f, 0x0258, 0x025f);
	IC(1);
	LOOP(0x01df);
	goto L_01df;
L_0262:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x263c, 0x00c9, 0x026d);
	IC(1);
	LOOP(0x01df);
	goto L_01df;
L_0270:;
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF(0x3561, 0x016f, 0x0277);
	IC(1);
	LOOP(0x0214);
	goto L_0214;
L_0279:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x2b26, 0x121f, 0x0284);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_029b;
	push16(0x1);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALLF(0x3a22, 0x091b, 0x0298);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(1);
L_029b:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALL_OWN(0x081b, 0x02a6);
	IC(1);
	LOOP(0x01df);
	goto L_01df;
L_02a9:;
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF(0x3cf7, 0x000f, 0x02b0);
	IC(1);
	LOOP(0x0214);
	goto L_0214;
L_02b3:;
	IC(1);
	CALLF(0x173c, 0x0238, 0x02b8);
	(void)alu_sub(DGW(DG_CFG_DIE_COMMENTS), 0x1, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_02c2;
	IC(1);
	goto L_0396;
L_02c2:;
	les_bx(0x6);
	rAX = ESW(0xa0);
	SET_BPW(-0x8, rAX);
	push16(BPW(-0x8));
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0x8);
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xe9d6), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0x8);
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xe9d6), 0, 2, 0x3f);
	push16(rAX);
	IC(20);
	CALLF(0x3005, 0x0742, 0x02fa);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	push16(DGW(0xef28));
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xb, 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0x8);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rAX = (uint16_t)alu_imul(rAX, 0xb, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xe9da), 0, 2, 0x0);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	push16(rAX);
	push16(DGW(0x518e));
	rAX = BPW(-0x8);
	rAX = (uint16_t)alu_imul(rAX, 0xb, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xe9da), 0, 2, 0x3f);
	push16(rAX);
	IC(17);
	CALLF_PTR(0xef14, 0x0328);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_STATUS_BAR), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0396;
	push16(BPW(-0x8));
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0x16, 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0x8);
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xe9ea), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xd, 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0x8);
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xe9ea), 0, 2, 0x3f);
	push16(rAX);
	IC(17);
	CALLF(0x3005, 0x0742, 0x0361);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	push16(BPW(-0x8));
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0x16, 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0x8);
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xe9ee), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0x518e);
	rAX = (uint16_t)alu_add(rAX, 0xd, 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0x8);
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xe9ee), 0, 2, 0x3f);
	push16(rAX);
	IC(18);
	CALLF(0x3005, 0x0742, 0x0393);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	IC(1);
L_0396:;
	IC(1);
	goto L_0398;
L_0398:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 182b:081b void death_drop(far *tank): one of the ways to go: what the
 * tank leaves (2124:19e5, 3ae4:0177, 28e2:0392), then the buffer freed */
int rw_death_drop(void)
{
	enter(0x6);
	STACK_CHECK(3, 0x082a);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x2124, 0x19e5, 0x0835);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffe));
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(7);
	CALLF(0x3ae4, 0x0177, 0x0848);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	SET_BPW(-0x4, rDX);
	SET_BPW(-0x6, rAX);
	push16(0);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(BPW(-0x6));
	les_bx(0x6);
	push16(ESW(0x10));
	les_bx(0x6);
	push16(ESW(0xe));
	IC(12);
	CALLF(0x28e2, 0x0392, 0x086f);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(BPW(-0x4));
	push16(BPW(-0x6));
	IC(4);
	CALLF(0x0110, 0x164f, 0x087d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	leave();
	IC(3);
	return retf();
}
