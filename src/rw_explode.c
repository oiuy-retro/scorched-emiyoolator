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
		(void)alu_sub(DGW(0xef46), 0, 0, 2, 0x3f);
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
	(void)alu_sub(DGW(0xef46), 0, 0, 2, 0x3f);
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
			(void)alu_sub(DGW(0xef46), 0, 0, 2, 0x3f);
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
			(void)alu_sub(DGW(0xef46), 0, 0, 2, 0x3f);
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
