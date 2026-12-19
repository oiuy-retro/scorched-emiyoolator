/*
 * Rewritten functions of code segment 234a (tools/names.txt: "land"): the
 * playing field's ground, sky colours, border and the wind indicator, as
 * each round starts. See rewrite_impl.h for how they still work on the
 * simulated machine: each mirrors its original instruction for instruction
 * where anything outside can look (calls, loop jumps, the return), so the
 * game plays exactly as before.
 *
 * Variables of the game used here (DGROUP offsets):
 *   515a wind, 515c maximum wind, 5154 sky type, 5156 sky setting,
 *   510e sky is "plain", 5110 land style, 50fa wind changes each turn,
 *   ef38/ef3c/ef3e/ef40/ef42 the field's left, right, width, top, bottom,
 *   eef4/eef8 the drawing library's put-pixel and get-pixel,
 *   ef0c/ef10 its horizontal and vertical line, 6e2a the border colour,
 *   d4e0/d4e2 where the wind indicator is drawn,
 *   d4e4 how many ground colours, d4e6 the list of them,
 *   dd4c/dd4e/dd50 the sky colour picked for the round.
 */
#include "rewrite_impl.h"
#include "hal.h"

#define SEG 0x234a

/* les bx, dword ss:[bp + o] */
static inline void les_bx(uint16_t o)
{
	uint32_t a = SSA(rBP + o);
	rBX = rd16(a);
	sES = rd16(a + 2);
}

#define ESW(o) rd16(LIN(sES, (uint16_t)(rBX + (o))))
#define SET_ESW(o, v) wr16(LIN(sES, (uint16_t)(rBX + (o))), (uint16_t)(v))

/* ---- one point of the wind indicator ---------------------------------------------------------- */

/*
 * The three plotting functions share a pattern: read the pixel at (x, y); if
 * it is a sky colour (0x50 to 0x68) put colour sky, otherwise colour other
 * (or a random ground colour). Before the plot, the original keeps the colour
 * read in its local word [bp-2].
 */
static int is_sky(void)
{
	/* mov [bp-2], ax; cmp [bp-2], 0x50; jl no; cmp [bp-2], 0x68; jg no; mov ax, 1 / no: xor ax, ax;
	 * or ax, ax */
	SET_BPW(-2, rAX);
	(void)alu_sub(BPW(-2), 0x50, 0, 2, 0x30);
	IC(4);
	if (!cond(12)) {
		(void)alu_sub(BPW(-2), 0x68, 0, 2, 0x38);
		IC(2);
		if (!cond(15)) {
			rAX = 1;
			IC(2);
			goto test;
		}
	}
	rAX = (uint16_t)alu_logic(0, 2, 0x0);
	IC(1);
test:
	rAX = (uint16_t)alu_logic(rAX, 2, 0x3f);
	IC(2);
	return !cond(4);
}

/* the start of all three: enter 2; push si; push di; si = x; di = y; stack check */
static void plot_start(void)
{
	enter(2);
	push16(rSI);
	push16(rDI);
	rSI = BPW(6);
	rDI = BPW(8);
}

static int plot_end(uint16_t args)
{
	rSP = (uint16_t)alu_add(rSP, args, 0, 2, 0x3f);
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(5);
	return retf();
}

/* 234a:0004 void plot_wind_point(int x, int y): colour 0x57 over sky, else 0x9a */
int rw_wind_point(void)
{
	plot_start();
	STACK_CHECK(7, 0x001b);
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF_PTR(0xeef8, 0x0021); /* getpixel(x, y) */
	rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
	if (is_sky()) {
		push16(0x57);
		IC(2);
	} else {
		push16(0x9a);
		IC(1);
	}
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF_PTR(0xeef4, 0x004b); /* putpixel(x, y, colour) */
	return plot_end(6);
}

/* 234a:0052 void restore_point(int x, int y): over sky, a random ground colour
 * (234a:0c20); otherwise the sky colour of that row (33d2:1519) */
int rw_restore_point(void)
{
	plot_start();
	STACK_CHECK(7, 0x0069);
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF_PTR(0xeef8, 0x006f);
	rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
	if (is_sky()) {
		push16(rDI);
		push16(rSI);
		push16(sCS);
		IC(5);
		push16(0x0093);
		call_any(SEG, 0x0c20, SEG, 0x0093);
		if (!came_back(SEG, 0x0093))
			return 1;
		IC(1);
	} else {
		push16(rDI);
		push16(rSI);
		IC(3);
		CALLF(0x33d2, 0x1519, 0x009c);
	}
	return plot_end(4);
}

/* 234a:00a3 void wind_text_point(int x, int y): as 0004, at (x, y) from the
 * indicator's place */
int rw_wind_text_point(void)
{
	plot_start();
	STACK_CHECK(7, 0x00ba);
	rSI = (uint16_t)alu_add(rSI, DGW(0xd4e0), 0, 2, 0x0);
	rDI = (uint16_t)alu_add(rDI, DGW(0xd4e2), 0, 2, 0x3f);
	push16(rDI);
	push16(rSI);
	IC(5);
	CALLF_PTR(0xeef8, 0x00c8);
	rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
	if (is_sky()) {
		push16(0x57);
		IC(2);
	} else {
		push16(0x9a);
		IC(1);
	}
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF_PTR(0xeef4, 0x00f2);
	return plot_end(6);
}

/* 234a:0c20 void ground_point(int x, int y): one of the ground colours at random */
int rw_ground_point(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0c2e);
	push16(DGW(0xd4e4));
	IC(2);
	CALLF(0x2d09, 0x048b, 0x0c37); /* random(count) */
	rCX = pop16();
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	rBX = rAX;
	push16(DGW(rBX + 0xd4e6));
	push16(BPW(8));
	push16(BPW(6));
	IC(7);
	CALLF_PTR(0xeef4, 0x0c4a);
	rSP = (uint16_t)alu_add(rSP, 6, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 234a:0dca int land_none(void): 0 */
int rw_land_none(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0dd8);
	rAX = (uint16_t)alu_logic(0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 234a:0bcb void ground_colours(unsigned mask): the ground colours 0x58 + n
 * for each bit n of mask, or only 0x50 for mask 0 */
int rw_ground_colours(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	rCX = BPW(6);
	STACK_CHECK(6, 0x0bdd);
	SET_DGW(0xd4e4, 0);
	rCX = (uint16_t)alu_logic(rCX, 2, 0x3f);
	IC(3);
	if (cond(4)) {
		SET_DGW(0xd4e4, 1);
		SET_DGW(0xd4e6, 0x50);
		IC(2);
	} else {
		rDX = (uint16_t)alu_logic(0, 2, 0x0);
		rSI = 1;
		IC(3);
		for (;;) {
			(void)alu_sub(rDX, 0x10, 0, 2, 0x3f); /* dx < 16? */
			IC(2);
			if (!cond(12))
				break;
			LOOP(0x0bee);
			(void)alu_logic(rSI & rCX, 2, 0x8);
			IC(2);
			if (!cond(4)) {
				rBX = (uint16_t)alu_add(DGW(0xd4e4), DGW(0xd4e4), 0, 2, 0x0);
				rAX = (uint16_t)alu_add(rDX, 0x58, 0, 2, 0x0);
				SET_DGW(rBX + 0xd4e6, rAX);
				SET_DGW(0xd4e4, alu_inc(DGW(0xd4e4), 2, 0x0));
				IC(6);
			}
			rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
			rSI = (uint16_t)alu_add(rSI, rSI, 0, 2, 0x0);
			IC(2);
		}
		IC(1);
	}
	IC(1);
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 234a:0765 void sky_palette(void): the colours of the sky type (5154)
 * through the palette helper 467b:0005 (start 0x9d) */
int rw_sky_palette(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0773);
	rBX = DGW(0x5154);
	(void)alu_sub(rBX, 5, 0, 2, 0x3f);
	IC(3);
	if (!cond(7)) {
		uint16_t t;
		rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
		IC(2);
		/* jmp word cs:[bx + 0x7b8]: the jump table */
		t = rd16(LIN(sCS, (uint16_t)(rBX + 0x07b8)));
		switch (t) {
		case 0x0783: /* grey */
			push16(0x32);
			push16(0x32);
			push16(0x32);
			IC(4);
			break;
		case 0x078b:
			push16(0x17);
			IC(2);
			push16(0x3f);
			IC(1);
			push16(0x3f);
			IC(1);
			break;
		case 0x078f:
			push16(0x17);
			IC(2);
			push16(0x3f);
			push16(0x17);
			IC(3);
			break;
		case 0x0793:
			push16(0x3f);
			push16(0x17);
			IC(3);
			push16(0x3f);
			IC(1);
			break;
		case 0x0799:
			push16(0x3f);
			IC(1);
			push16(0x3f);
			push16(0x17);
			IC(3);
			break;
		case 0x07a1:
			push16(0x3f);
			IC(1);
			push16(0x3f);
			IC(1);
			push16(0x3f);
			IC(1);
			break;
		default: {
			/* not one of the table's own entries: jump there, as the
			 * original does (JUMP_ANY in gen.h) */
			CompiledFn f = compiled_lookup(SEG, t);
			sCS = SEG;
			cpu.ip = t;
			if (f)
				f();
			else
				cpu.bail = 1;
			return 1;
		}
		}
		push16(0x9d);
		IC(2);
		CALLF(0x467b, 0x0005, 0x07af);
		rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x3f);
		IC(2);
	}
	rBP = pop16();
	IC(2);
	return retf();
}

/* a C++ object's constructor: void far *make(void far *self): a new block
 * of size bytes (0110:1c5a, operator new) if self is null, then the caller's
 * fields; returns self in DX:AX. ok is where the fields start. */
static int ctor_start(uint16_t size, uint16_t stack_ok, uint16_t ret_new)
{
	push16(rBP);
	rBP = rSP;
	(void)alu_sub(rd16(DSA(0x519a)), rSP, 0, 2, 0x3f);
	IC(4);
	if (!cond(7)) {
		IC(1);
		push16(sCS);
		push16(stack_ok);
		call_any(0x0110, 0xa2ce, SEG, stack_ok);
		if (!came_back(SEG, stack_ok))
			return -1;
	}
	rAX = BPW(6);
	rAX = (uint16_t)alu_logic(rAX | BPW(8), 2, 0x3f);
	IC(3);
	if (!cond(5)) {
		push16(size);
		IC(2);
		push16(sCS);
		push16(ret_new);
		call_any(0x0110, 0x1c5a, SEG, ret_new);
		if (!came_back(SEG, ret_new))
			return -1;
		rCX = pop16();
		SET_BPW(8, rDX);
		SET_BPW(6, rAX);
		rAX = (uint16_t)alu_logic(rAX | rDX, 2, 0x3f);
		IC(5);
		if (cond(4))
			return 0; /* out of memory: null */
	}
	return 1;
}

static int ctor_end(void)
{
	rDX = BPW(8);
	rAX = BPW(6);
	rBP = pop16();
	IC(4);
	return retf();
}

/* 234a:07f5 Land *land_new(Land *self): a land generator (10 bytes):
 * its class (0x50a0), direction -1, not yet split */
int rw_land_new(void)
{
	int r = ctor_start(10, 0x0803, 0x0812);
	if (r < 0)
		return 1;
	if (r) {
		les_bx(6);
		SET_ESW(0, 0x50a0);
		les_bx(6);
		SET_ESW(8, 0xffff);
		les_bx(6);
		SET_ESW(2, 0);
		IC(6);
	}
	return ctor_end();
}

/* 234a:0b6b Land *rolling_new(Land *self): the rolling-hills generator (16
 * bytes): a land generator (07f5) of class 0x508c, with chances 20 and 20 of
 * changing its slope, and no limit on the slope */
int rw_rolling_new(void)
{
	int r = ctor_start(16, 0x0b79, 0x0b88);
	if (r < 0)
		return 1;
	if (r) {
		push16(BPW(8));
		push16(BPW(6));
		push16(sCS);
		IC(4);
		push16(0x0b9d);
		call_any(SEG, 0x07f5, SEG, 0x0b9d);
		if (!came_back(SEG, 0x0b9d))
			return 1;
		rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x3f);
		les_bx(6);
		SET_ESW(0, 0x508c);
		les_bx(6);
		SET_ESW(10, 0x14);
		les_bx(6);
		SET_ESW(12, 0x14);
		les_bx(6);
		SET_ESW(14, 0);
		IC(9);
	}
	return ctor_end();
}

/* 234a:049c void pick_sky_colour(void): one of six colours (DGROUP 5036,
 * 6 bytes each) for this round */
int rw_pick_sky_colour(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x04ab);
	push16(6);
	IC(2);
	CALLF(0x2d09, 0x048b, 0x04b2); /* random(6) */
	rCX = pop16();
	rSI = rAX;
	rBX = (uint16_t)alu_imul(rSI, 6, 2, 0x0);
	rAX = DGW(rBX + 0x5036);
	SET_DGW(0xdd4c, rAX);
	rBX = (uint16_t)alu_imul(rSI, 6, 2, 0x0);
	rAX = DGW(rBX + 0x5038);
	SET_DGW(0xdd4e, rAX);
	rBX = (uint16_t)alu_imul(rSI, 6, 2, 0x21);
	rAX = DGW(rBX + 0x503a);
	SET_DGW(0xdd50, rAX);
	IC(15);
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 234a:02bd void field_frame_inset(void): the field 3 pixels smaller on each
 * side, its top below the status lines (14 each, 2 * 518e more), then the
 * frame (0308) */
int rw_field_frame_inset(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x02cc);
	rSI = 1;
	(void)alu_sub(DGW(0x5144), 0, 0, 2, 0x8);
	IC(3);
	if (!cond(4)) {
		rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
		IC(1);
	}
	(void)alu_sub(DGW(0x5142), 0, 0, 2, 0x8);
	IC(2);
	if (!cond(4)) {
		rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
		IC(1);
	}
	SET_DGW(0xef42, alu_add(DGW(0xef42), 3, 0, 2, 0x0));
	SET_DGW(0xef3c, alu_sub(DGW(0xef3c), 3, 0, 2, 0x0));
	SET_DGW(0xef38, alu_sub(DGW(0xef38), 3, 0, 2, 0x0));
	rAX = (uint16_t)alu_imul(rSI, 0xe, 2, 0x0);
	rDX = DGW(0x518e);
	rDX = (uint16_t)alu_add(rDX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rDX, 0, 2, 0x3f);
	IC(8);
	/* mov [ef40], ax: the bigger field's top in place of it (hal.c) */
	if (!(unlikely(hal_on) && hal_run(HAL_big_field_top))) {
		SET_DGW(0xef40, rAX);
		IC(1);
	}
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_field_top);
	push16(sCS);
	IC(3);
	push16(0x0303);
	call_any(SEG, 0x0308, SEG, 0x0303);
	if (!came_back(SEG, 0x0303))
		return 1;
	IC(1);
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 234a:00f9 void wind_change(void): the wind moves by -5 to +5 (within the
 * maximum); if it changed, the indicator's area is redrawn point by point
 * (0052) */
int rw_wind_change(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	STACK_CHECK(6, 0x0109);
	rSI = DGW(0x515a); /* the old wind */
	push16(0xb);
	IC(3);
	CALLF(0x2d09, 0x048b, 0x0114); /* random(11) */
	rCX = pop16();
	rAX = (uint16_t)alu_add(rAX, 0xfffb, 0, 2, 0x0);
	SET_DGW(0x515a, alu_add(DGW(0x515a), rAX, 0, 2, 0x0));
	(void)alu_sub(DGW(0x515a), rSI, 0, 2, 0x3f);
	IC(5);
	if (!cond(5)) {
		IC(1);
		goto done;
	}
	/* keep it within -max .. max */
	rAX = (uint16_t)alu_sub(0, DGW(0x515c), 0, 2, 0x0);
	(void)alu_sub(rAX, DGW(0x515a), 0, 2, 0x38);
	IC(4);
	if (!cond(14)) {
		rAX = (uint16_t)alu_sub(0, DGW(0x515c), 0, 2, 0x0);
		SET_DGW(0x515a, rAX);
		IC(4);
	} else {
		rAX = DGW(0x515a);
		(void)alu_sub(rAX, DGW(0x515c), 0, 2, 0x38);
		IC(3);
		if (!cond(14)) {
			rAX = DGW(0x515c);
			SET_DGW(0x515a, rAX);
			IC(2);
		}
	}
	/* for x = width - 80 .. right - 1, y = top + 5 .. top + 15 */
	rAX = (uint16_t)alu_add(DGW(0xef3e), 0xffb0, 0, 2, 0x0);
	rSI = rAX;
	IC(4);
	for (;;) {
		(void)alu_sub(rSI, DGW(0xef3c), 0, 2, 0x3f);
		IC(2);
		if (!cond(12))
			break;
		LOOP(0x0152);
		rAX = (uint16_t)alu_add(DGW(0xef40), 5, 0, 2, 0x0);
		rDI = rAX;
		IC(4);
		for (;;) {
			rAX = (uint16_t)alu_add(DGW(0xef40), 0x10, 0, 2, 0x0);
			(void)alu_sub(rAX, rDI, 0, 2, 0x3f);
			IC(4);
			if (!cond(15))
				break;
			LOOP(0x015c);
			push16(rDI);
			push16(rSI);
			push16(sCS);
			IC(4);
			push16(0x0162);
			call_any(SEG, 0x0052, SEG, 0x0162);
			if (!came_back(SEG, 0x0162))
				return 1;
			rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
			rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
			IC(2);
		}
		rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
		IC(1);
	}
	IC(1);
done:
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 234a:0980 void land_column(Land *self, int x, int y): one column of
 * ground at x from height y down, the sky above it. y is kept within the
 * generator's last height (+4) and its lower limit (+6) plus 20. With land
 * style 0 the column is one vertical line in colour 0x78 (ef10); otherwise
 * the sky is drawn point by point (33d2:1519). Then the column's top in
 * colour 0x50. Fields: +2 the second half of a split land, +4 and +6 the
 * heights it lies between. */
int rw_land_column(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(12);
	STACK_CHECK(7, 0x0993);
	les_bx(6);
	(void)alu_sub(ESW(4), rSI, 0, 2, 0x30);
	IC(3);
	if (!cond(13)) {
		les_bx(6);
		rSI = ESW(4);
		IC(3);
	} else {
		les_bx(6);
		rAX = (uint16_t)alu_add(ESW(6), 0x14, 0, 2, 0x0);
		(void)alu_sub(rAX, rSI, 0, 2, 0x38);
		IC(5);
		if (!cond(14)) {
			les_bx(6);
			rAX = (uint16_t)alu_add(ESW(6), 0x14, 0, 2, 0x0);
			rSI = rAX;
			IC(4);
		}
	}
	(void)alu_sub(DGW(0x5110), 0, 0, 2, 0x8);
	IC(2);
	if (!cond(5)) {
		/* land style 0: the ground as one line */
		les_bx(6);
		(void)alu_sub(ESW(2), 0, 0, 2, 0x3f);
		IC(3);
		if (!cond(4)) {
			push16(0x78);
			les_bx(6);
			push16(ESW(4));
			push16(rSI);
			IC(5);
		} else {
			push16(0x78);
			rAX = (uint16_t)(rSI - 1);
			push16(rAX);
			les_bx(6);
			push16(ESW(6));
			IC(5);
		}
		push16(BPW(10));
		IC(2);
		CALLF_PTR(0xef10, 0x09f0); /* vline(x, y1, y2, colour) */
		rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x0);
		IC(2);
	} else {
		les_bx(6);
		(void)alu_sub(ESW(2), 0, 0, 2, 0x8);
		IC(3);
		if (!cond(4)) {
			/* for y = si .. [+4]: the sky's colour at (x, y) */
			rDI = rSI;
			IC(2);
			for (;;) {
				les_bx(6);
				(void)alu_sub(ESW(4), rDI, 0, 2, 0x3f);
				IC(3);
				if (!cond(13))
					break;
				LOOP(0x0a03);
				push16(rDI);
				push16(BPW(10));
				IC(3);
				CALLF(0x33d2, 0x1519, 0x0a0c);
				rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
				rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
				IC(2);
			}
			IC(1);
		} else {
			/* for y = [+6] .. si - 1 */
			les_bx(6);
			rDI = ESW(6);
			IC(3);
			for (;;) {
				(void)alu_sub(rDI, rSI, 0, 2, 0x3f);
				IC(2);
				if (!cond(12))
					break;
				LOOP(0x0a24);
				push16(rDI);
				push16(BPW(10));
				IC(3);
				CALLF(0x33d2, 0x1519, 0x0a2d);
				rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
				rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
				IC(2);
			}
		}
	}
	les_bx(6);
	(void)alu_sub(ESW(2), 0, 0, 2, 0x3f);
	IC(3);
	if (!cond(4)) {
		push16(0x50);
		rAX = (uint16_t)(rSI - 1);
		push16(rAX);
		les_bx(6);
		push16(ESW(6));
		IC(6);
	} else {
		push16(0x50);
		les_bx(6);
		push16(ESW(4));
		push16(rSI);
		IC(4);
	}
	push16(BPW(10));
	IC(2);
	CALLF_PTR(0xef10, 0x0a5f);
	rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x3f);
	IC(2);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 234a:0a68 void rolling_draw(Land *self, int x1, int bottom, int x2, int top):
 * the rolling-hills generator's method: from a random height, walks across
 * the field one column at a time in the generator's direction (+8), its
 * slope (si) changing by -1..+1 (doubled at times) with the chances in +10
 * and +12, kept within -3..3 if +14 says so, and the height within
 * top + 40 .. bottom - 1, drawing each column (0980). */
int rw_rolling_draw(void)
{
	enter(4);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0a79);
	rSI = (uint16_t)alu_logic(0, 2, 0x0); /* slope */
	rAX = (uint16_t)alu_sub(BPW(12), BPW(16), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xffc4, 0, 2, 0x3f);
	push16(rAX);
	IC(6);
	CALLF(0x2d09, 0x048b, 0x0a8a); /* random(bottom - top - 60) */
	rCX = pop16();
	rAX = (uint16_t)alu_add(rAX, BPW(16), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x28, 0, 2, 0x0);
	rDI = rAX; /* the height */
	les_bx(6);
	(void)alu_sub(ESW(8), 1, 0, 2, 0x3f);
	IC(7);
	if (!cond(5)) {
		rAX = BPW(10);
		IC(2);
	} else {
		rAX = BPW(14);
		IC(1);
	}
	SET_BPW(-2, rAX); /* x */
	IC(1);
	for (;;) {
		push16(rDI);
		push16(BPW(-2));
		push16(BPW(8));
		push16(BPW(6));
		push16(sCS);
		IC(6);
		push16(0x0ab6);
		call_any(SEG, 0x0980, SEG, 0x0ab6);
		if (!came_back(SEG, 0x0ab6))
			return 1;
		rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x3f);
		push16(0x64);
		IC(3);
		CALLF(0x2d09, 0x048b, 0x0ac0); /* random(100) */
		rCX = pop16();
		les_bx(6);
		(void)alu_sub(rAX, ESW(10), 0, 2, 0x3f);
		IC(4);
		if (!cond(13)) {
			/* the slope changes */
			push16(3);
			IC(2);
			CALLF(0x2d09, 0x048b, 0x0ad1); /* random(3) */
			rCX = pop16();
			rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
			SET_BPW(-4, rAX);
			push16(0x64);
			IC(5);
			CALLF(0x2d09, 0x048b, 0x0add); /* random(100) */
			rCX = pop16();
			les_bx(6);
			(void)alu_sub(rAX, ESW(12), 0, 2, 0x30);
			IC(4);
			if (!cond(13)) {
				rAX = 2;
				alu_mul1(1, BPW(-4), 2, 0x0); /* imul word [bp-4]: DX too */
				SET_BPW(-4, rAX);
				IC(3);
			}
			rSI = (uint16_t)alu_add(rSI, BPW(-4), 0, 2, 0x0);
			les_bx(6);
			(void)alu_sub(ESW(14), 0, 0, 2, 0x8);
			IC(4);
			if (!cond(4)) {
				int zero = 0;
				(void)alu_sub(rSI, 0xfffd, 0, 2, 0x30);
				IC(2);
				if (cond(12)) {
					zero = 1;
				} else {
					(void)alu_sub(rSI, 3, 0, 2, 0x38);
					IC(2);
					zero = !cond(14);
				}
				if (zero) {
					rSI = (uint16_t)alu_logic(0, 2, 0x0);
					IC(1);
				}
			}
		}
		rDI = (uint16_t)alu_add(rDI, rSI, 0, 2, 0x0);
		rAX = (uint16_t)alu_add(BPW(16), 0x28, 0, 2, 0x0);
		(void)alu_sub(rAX, rDI, 0, 2, 0x38);
		IC(5);
		if (!cond(14)) {
			/* too high: back to top + 40, the slope down */
			rAX = (uint16_t)alu_add(BPW(16), 0x28, 0, 2, 0x0);
			rDI = rAX;
			rSI = (uint16_t)alu_logic(rSI, 2, 0x30);
			IC(5);
			if (!cond(13)) {
				rSI = 1;
				IC(1);
			}
		}
		rAX = (uint16_t)alu_dec(BPW(12), 2, 0x0);
		(void)alu_sub(rAX, rDI, 0, 2, 0x30);
		IC(4);
		if (!cond(13)) {
			/* too low: back to bottom - 1, the slope level */
			rAX = (uint16_t)alu_dec(BPW(12), 2, 0x0);
			rDI = rAX;
			rSI = (uint16_t)alu_logic(rSI, 2, 0x38);
			IC(5);
			if (!cond(14)) {
				rSI = (uint16_t)alu_logic(0, 2, 0x0);
				IC(1);
			}
		}
		/* the next column */
		les_bx(6);
		rAX = ESW(8);
		SET_BPW(-2, alu_add(BPW(-2), rAX, 0, 2, 0x0));
		les_bx(6);
		(void)alu_sub(ESW(8), 1, 0, 2, 0x8);
		IC(6);
		if (!cond(5)) {
			rAX = BPW(-2);
			(void)alu_sub(rAX, BPW(14), 0, 2, 0x3f);
			IC(3);
			if (!cond(14)) {
				IC(1);
				break;
			}
			IC(1);
		} else {
			rAX = BPW(-2);
			(void)alu_sub(rAX, BPW(10), 0, 2, 0x3f);
			IC(3);
			if (!cond(13)) {
				IC(1);
				break;
			}
		}
		IC(1);
		LOOP(0x0aa8);
	}
	IC(1);
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 234a:083f void land_make(Land *self, int x1, int y1, int x2, int y2):
 * turns the generator around (+8), keeps the two heights (+4, +6), asks the
 * generator whether it wants the field cleared first (its method at +4 of
 * its class), clears it (33d2:00ff), the sky's colours unless land style 6
 * (467b:0005), colour 0x50, then draws (its method at +0 of its class): once
 * over the field, or with 50d8 set in two halves meeting at the middle
 * height. */
int rw_land_make(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(12);
	rDI = BPW(16);
	STACK_CHECK(8, 0x0855);
	les_bx(6);
	(void)alu_sub(ESW(8), 1, 0, 2, 0x3f);
	IC(3);
	if (!cond(5)) {
		les_bx(6);
		SET_ESW(8, 0xffff);
		IC(3);
	} else {
		les_bx(6);
		SET_ESW(8, 1);
		IC(2);
	}
	les_bx(6);
	SET_ESW(4, rSI);
	les_bx(6);
	SET_ESW(6, rDI);
	push16(BPW(8));
	push16(BPW(6));
	les_bx(6);
	rBX = rd16(LIN(sES, rBX));
	IC(9);
	CALLF_DSBX(4, 0x0890); /* self->clears_first() */
	rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic(rAX, 2, 0x3f);
	IC(3);
	if (!cond(4)) {
		SET_DGW(0x621a, 1);
		IC(1);
	}
	IC(1);
	CALLF(0x33d2, 0x00ff, 0x08a2); /* clear the field */
	SET_DGW(0x621a, 0);
	(void)alu_sub(DGW(0x5110), 6, 0, 2, 0x3f);
	IC(3);
	if (!cond(4)) {
		push16(DGW(0xdd50));
		push16(DGW(0xdd4e));
		push16(DGW(0xdd4c));
		push16(0x50);
		IC(5);
		CALLF(0x467b, 0x0005, 0x08c2);
		rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x3f);
		IC(1);
	}
	push16(0x50);
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x08cc); /* setcolor(0x50) */
	rCX = pop16();
	(void)alu_sub(DGW(0x50d8), 0, 0, 2, 0x3f);
	IC(3);
	if (cond(5)) {
		/* in two halves, meeting at the middle height */
		rAX = (uint16_t)alu_add(rSI, rDI, 0, 2, 0x0);
		rDX = (rAX & 0x8000) ? 0xffff : 0;
		rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
		rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x3f);
		les_bx(6);
		SET_ESW(6, rAX);
		les_bx(6);
		push16(ESW(6));
		push16(BPW(14));
		les_bx(6);
		push16(ESW(4));
		push16(BPW(10));
		push16(BPW(8));
		push16(BPW(6));
		les_bx(6);
		rBX = rd16(LIN(sES, rBX));
		IC(18);
		CALLF_DSBX(0, 0x0909); /* self->draw(x1, [+4], x2, [+6]) */
		rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
		les_bx(6);
		SET_ESW(2, 1);
		les_bx(6);
		rAX = ESW(6);
		les_bx(6);
		SET_ESW(4, rAX);
		les_bx(6);
		SET_ESW(6, rDI);
		les_bx(6);
		push16(ESW(6));
		push16(BPW(14));
		les_bx(6);
		push16(ESW(4));
		push16(BPW(10));
		push16(BPW(8));
		push16(BPW(6));
		les_bx(6);
		rBX = rd16(LIN(sES, rBX));
		IC(20);
		CALLF_DSBX(0, 0x094c);
		rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
		les_bx(6);
		SET_ESW(4, rSI);
		les_bx(6);
		SET_ESW(2, 0);
		IC(6);
	} else {
		IC(1);
		push16(rDI);
		push16(BPW(14));
		push16(rSI);
		push16(BPW(10));
		push16(BPW(8));
		push16(BPW(6));
		les_bx(6);
		rBX = rd16(LIN(sES, rBX));
		IC(9);
		CALLF_DSBX(0, 0x0977); /* self->draw(x1, y1, x2, y2) */
		rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
		IC(2);
	}
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* one instruction that hal.c may replace (the bigger playfield's sizes):
 * the instruction itself (one count) unless hal_run did it */
#define HAL_OR(hook, insn)                                                          \
	do {                                                                        \
		if (!(unlikely(hal_on) && hal_run(hook))) {                         \
			insn;                                                       \
			IC(1);                                                      \
		}                                                                   \
		if (unlikely(hal_checking))                                         \
			hal_check_done(hook);                                       \
	} while (0)

/* 234a:017d void wind_draw(void): the wind indicator at the field's top
 * right: its colours (467b:0005 from 0x57), a new wind if it changes each
 * turn (00f9), the text "<< n", "n >>" or "No Wind" (sprintf 0110:5754 into
 * e05e, colour 0x9a, width 4699:0b87), the text drawn through the arrow
 * plotter 00a3 (4699:0bd4), then the arrow head beside it, a triangle of
 * points (0004) pointing with the wind. */
int rw_wind_draw(void)
{
	enter(4);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x018e);
	push16(0x3f);
	push16(0x28);
	push16(0x28);
	push16(0x57);
	IC(5);
	CALLF(0x467b, 0x0005, 0x019b);
	rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x0);
	(void)alu_sub(DGW(0x50fa), 0, 0, 2, 0x3f);
	IC(3);
	if (!cond(4)) {
		push16(sCS);
		IC(2);
		push16(0x01a9);
		call_any(SEG, 0x00f9, SEG, 0x01a9);
		if (!came_back(SEG, 0x01a9))
			return 1;
	}
	(void)alu_sub(DGW(0x515a), 0, 0, 2, 0x30);
	IC(2);
	if (!cond(13)) {
		/* wind to the left: [bp-4] = -1, "<< %d" with -wind */
		SET_BPW(-4, 0xffff);
		rAX = (uint16_t)alu_sub(0, DGW(0x515a), 0, 2, 0x3f);
		push16(rAX);
		push16(DGW(0x2216));
		push16(DGW(0x2214));
		push16(sDS);
		push16(0x505a);
		push16(sDS);
		push16(0xe05e);
		IC(11);
		CALLF(0x0110, 0x5754, 0x01d0);
		rSP = (uint16_t)alu_add(rSP, 0xe, 0, 2, 0x3f);
		IC(2);
	} else {
		(void)alu_sub(DGW(0x515a), 0, 0, 2, 0x3f);
		IC(2);
		if (!cond(14)) {
			/* to the right */
			SET_BPW(-4, 1);
			push16(DGW(0x515a));
			push16(DGW(0x2216));
			push16(DGW(0x2214));
			push16(sDS);
			push16(0x5061);
			push16(sDS);
			push16(0xe05e);
			IC(9);
			CALLF(0x0110, 0x5754, 0x01fa);
			rSP = (uint16_t)alu_add(rSP, 0xe, 0, 2, 0x3f);
			IC(2);
		} else {
			/* none */
			SET_BPW(-4, 0);
			push16(DGW(0x221a));
			push16(DGW(0x2218));
			push16(sDS);
			push16(0x5068);
			push16(sDS);
			push16(0xe05e);
			IC(8);
			CALLF(0x0110, 0x5754, 0x0219);
			rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
			IC(1);
		}
	}
	push16(0x9a);
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x0224); /* setcolor(0x9a) */
	rCX = pop16();
	push16(sDS);
	push16(0xe05e);
	IC(4);
	CALLF(0x4699, 0x0b87, 0x022e); /* the text's width */
	rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
	IC(1);
	HAL_OR(HAL_big_wind1, rDX = DGW(0xef3e));
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x0);
	rDX = (uint16_t)alu_add(rDX, 0xffec, 0, 2, 0x0);
	rSI = rDX;
	SET_DGW(0xd4e0, rSI); /* x: width - text width - 20 */
	IC(4);
	HAL_OR(HAL_big_wind2, rAX = DGW(0xef40));
	rAX = (uint16_t)alu_add(rAX, 5, 0, 2, 0x3f);
	SET_DGW(0xd4e2, rAX); /* y: top + 5 */
	push16(SEG);
	push16(0xa3);
	push16(sDS);
	push16(0xe05e);
	IC(7);
	CALLF(0x4699, 0x0bd4, 0x0258); /* the text, each point through 00a3 */
	rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x0);
	(void)alu_sub(BPW(-4), 0, 0, 2, 0x3f);
	IC(3);
	if (!cond(5)) {
		IC(1);
		goto done;
	}
	/* the arrow head: left of the text or at the right edge */
	(void)alu_sub(BPW(-4), 0xffff, 0, 2, 0x8);
	IC(2);
	if (!cond(5)) {
		rSI = (uint16_t)alu_sub(rSI, 5, 0, 2, 0x0);
		IC(2);
	} else {
		HAL_OR(HAL_big_wind3, rAX = DGW(0xef3e));
		rAX = (uint16_t)alu_add(rAX, 0xfff1, 0, 2, 0x0);
		rSI = rAX;
		IC(2);
	}
	/* for n = 4 .. 0 (column si, stepping with the wind): points at
	 * top + 10 + di and top + 10 - di for di = 0 .. n */
	SET_BPW(-2, 4);
	IC(2);
	for (;;) {
		(void)alu_sub(BPW(-2), 0, 0, 2, 0x3f);
		IC(2);
		if (!cond(13))
			break;
		LOOP(0x027f);
		rDI = (uint16_t)alu_logic(0, 2, 0x0);
		IC(2);
		for (;;) {
			(void)alu_sub(rDI, BPW(-2), 0, 2, 0x38);
			IC(2);
			if (!cond(14))
				break;
			LOOP(0x0283);
			HAL_OR(HAL_big_wind4, rAX = DGW(0xef40));
			rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x0);
			rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x3f);
			push16(rAX);
			push16(rSI);
			push16(sCS);
			IC(6);
			push16(0x0291);
			call_any(SEG, 0x0004, SEG, 0x0291);
			if (!came_back(SEG, 0x0291))
				return 1;
			rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
			IC(1);
			HAL_OR(HAL_big_wind5, rAX = DGW(0xef40));
			rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x0);
			rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x3f);
			push16(rAX);
			push16(rSI);
			push16(sCS);
			IC(6);
			push16(0x02a2);
			call_any(SEG, 0x0004, SEG, 0x02a2);
			if (!came_back(SEG, 0x02a2))
				return 1;
			rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
			rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
			IC(2);
		}
		rSI = (uint16_t)alu_add(rSI, BPW(-4), 0, 2, 0x0);
		SET_BPW(-2, alu_dec(BPW(-2), 2, 0x0));
		IC(2);
	}
	IC(1);
done:
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* ---- the field's frame ----------------------------------------------------------------------- */

/* one rectangle of the frame: hline(b, r, t), vline(b, t, l), hline(b, r, l),
 * vline(r, t, l) in the border colour, as the original pushes them (right
 * to left: colour first). ret: the four calls' return addresses. The count
 * of the first call's instructions is the caller's. */
static int frame_lines(uint16_t l, uint16_t r, uint16_t t, uint16_t b, const uint16_t *ret)
{
	push16(DGW(0x6e2a));
	push16(t);
	push16(r);
	push16(b);
	CALLF_PTR(0xef0c, ret[0]);
	rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	push16(l);
	push16(t);
	push16(b);
	IC(6);
	CALLF_PTR(0xef10, ret[1]);
	rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	push16(l);
	push16(r);
	push16(b);
	IC(6);
	CALLF_PTR(0xef0c, ret[2]);
	rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	push16(l);
	push16(t);
	push16(r);
	IC(6);
	CALLF_PTR(0xef10, ret[3]);
	rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x3f);
	return 0;
}

/* The frame around the field (in 0308 and 04de, after setcolor(0x96)): three
 * rectangles 3, 1 and 2 pixels outside it, the first in colour 0x96 (already
 * set), then 0x9d, then the colour in ef2c. Locals [bp-2] .. [bp-20] keep the
 * sides as the original does. ret: the 12 lines' and 2 setcolor calls'
 * return addresses. Returns 1 if the interpreter took over. */
static int field_frame(const uint16_t *ret)
{
	rCX = pop16();
	rSI = (uint16_t)alu_add(DGW(0xef38), 3, 0, 2, 0x0);
	rDI = (uint16_t)alu_add(DGW(0xef3c), 3, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(DGW(0xef40), 0xfffd, 0, 2, 0x0);
	SET_BPW(-2, rAX);
	rAX = (uint16_t)alu_add(DGW(0xef42), 0xfffd, 0, 2, 0x3f);
	SET_BPW(-4, rAX);
	IC(18);
	if (frame_lines(rSI, rDI, BPW(-2), BPW(-4), ret))
		return 1;
	push16(0x9d);
	IC(3);
	CALLF(0x3fb1, 0x028f, ret[4]);
	rCX = pop16();
	rAX = (uint16_t)alu_inc(DGW(0xef38), 2, 0x0);
	SET_BPW(-6, rAX);
	rAX = (uint16_t)alu_inc(DGW(0xef3c), 2, 0x0);
	SET_BPW(-8, rAX);
	rAX = (uint16_t)alu_dec(DGW(0xef40), 2, 0x0);
	SET_BPW(-10, rAX);
	rAX = (uint16_t)alu_dec(DGW(0xef42), 2, 0x3e);
	SET_BPW(-12, rAX);
	IC(18);
	if (frame_lines(BPW(-6), BPW(-8), BPW(-10), BPW(-12), ret + 5))
		return 1;
	push16(DGW(0xef2c));
	IC(3);
	CALLF(0x3fb1, 0x028f, ret[9]);
	rCX = pop16();
	rAX = (uint16_t)alu_add(DGW(0xef38), 2, 0, 2, 0x0);
	SET_BPW(-14, rAX);
	rAX = (uint16_t)alu_add(DGW(0xef3c), 2, 0, 2, 0x0);
	SET_BPW(-16, rAX);
	rAX = (uint16_t)alu_add(DGW(0xef40), 0xfffe, 0, 2, 0x0);
	SET_BPW(-18, rAX);
	rAX = (uint16_t)alu_add(DGW(0xef42), 0xfffe, 0, 2, 0x3f);
	SET_BPW(-20, rAX);
	IC(18);
	return frame_lines(BPW(-14), BPW(-16), BPW(-18), BPW(-20), ret + 10);
}

/* 234a:0308 void field_frame_draw(void): the area above the field cleared
 * (3ebb:000b, colour ef28), then the frame */
int rw_field_frame_draw(void)
{
	static const uint16_t ret[14] = { 0x036e, 0x0380, 0x0390, 0x03a0, 0x03ab, 0x03d9, 0x03ed,
		                          0x0401, 0x0415, 0x0421, 0x0457, 0x046b, 0x047f, 0x0493 };
	enter(0x14);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0319);
	push16(DGW(0xef28));
	rAX = (uint16_t)alu_add(DGW(0xef40), 0xfffc, 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0xef3e));
	push16(0);
	push16(0);
	IC(8);
	CALLF(0x3ebb, 0x000b, 0x0331); /* box(0, 0, width, top - 4, colour) */
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(0x96);
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x033c);
	if (field_frame(ret))
		return 1;
	IC(2);
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 234a:04de void round_field(void): a new round's playing field: the sky
 * colour (049c), the sky type (5154 from 5156, random for 6 and 7) and its
 * palette (0765), the frame, a new wind (-max/4 .. max/4, sometimes
 * doubled), the ground's colours (0bcb) and the generator: rolling hills
 * (d4be), or with land style 5 or by chance a mountain file (2d54:05d6 into
 * d4ce); then the land (083f) and the wind indicator (017d). */
int rw_round_field(void)
{
	static const uint16_t ret[14] = { 0x0572, 0x0584, 0x0594, 0x05a4, 0x05af, 0x05dd, 0x05f1,
		                          0x0605, 0x0619, 0x0625, 0x065b, 0x066f, 0x0683, 0x0697 };
	enter(0x16);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x04ef);
	push16(sCS);
	IC(2);
	push16(0x04f3);
	call_any(SEG, 0x049c, SEG, 0x04f3);
	if (!came_back(SEG, 0x04f3))
		return 1;
	(void)alu_sub(DGW(0x5150), 0, 0, 2, 0x3f);
	IC(2);
	if (!cond(4)) {
		push16(sCS);
		IC(3);
		push16(0x04ff);
		call_any(SEG, 0x07c4, SEG, 0x04ff);
		if (!came_back(SEG, 0x04ff))
			return 1;
	}
	rAX = DGW(0x5156);
	SET_DGW(0x5154, rAX);
	(void)alu_sub(DGW(0x5154), 6, 0, 2, 0x3f);
	IC(4);
	{
		int pick = cond(4);
		if (!pick) {
			(void)alu_sub(DGW(0x5154), 7, 0, 2, 0x3f);
			IC(2);
			pick = !cond(5);
		}
		if (pick) {
			push16(6);
			IC(2);
			CALLF(0x2d09, 0x048b, 0x051a);
			rCX = pop16();
			SET_DGW(0x5154, rAX);
			IC(2);
		}
	}
	push16(sCS);
	IC(3);
	push16(0x0523);
	call_any(SEG, 0x0765, SEG, 0x0523);
	if (!came_back(SEG, 0x0523))
		return 1;
	(void)alu_sub(DGW(0x5154), 1, 0, 2, 0x3f);
	IC(2);
	if (!cond(5)) {
		SET_DGW(0x510e, 1);
		IC(2);
	} else {
		SET_DGW(0x510e, 0);
		IC(1);
	}
	push16(0x96);
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x0540);
	if (field_frame(ret))
		return 1;
	/* the wind: random(max / 2) - max / 4 */
	rAX = DGW(0x515c);
	rDX = (rAX & 0x8000) ? 0xffff : 0;
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x3f);
	push16(rAX);
	IC(7);
	CALLF(0x2d09, 0x048b, 0x06a8);
	rCX = pop16();
	push16(rAX);
	rAX = DGW(0x515c);
	rBX = 4;
	rDX = (rAX & 0x8000) ? 0xffff : 0;
	(void)alu_div(1, rBX, 2); /* idiv bx: never by 0 */
	rDX = pop16();
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x3f);
	SET_DGW(0x515a, rDX);
	push16(0x64);
	IC(11);
	CALLF(0x2d09, 0x048b, 0x06c1);
	rCX = pop16();
	(void)alu_sub(rAX, 0x14, 0, 2, 0x3e);
	IC(3);
	if (!cond(13)) {
		/* one time in five twice as strong, then maybe twice again */
		rAX = 2;
		alu_mul1(1, DGW(0x515a), 2, 0x21);
		SET_DGW(0x515a, rAX);
		push16(0x64);
		IC(5);
		CALLF(0x2d09, 0x048b, 0x06d8);
		rCX = pop16();
		(void)alu_sub(rAX, 0x28, 0, 2, 0x30);
		IC(3);
		if (!cond(13)) {
			rAX = 2;
			alu_mul1(1, DGW(0x515a), 2, 0x0);
			SET_DGW(0x515a, rAX);
			IC(3);
		}
	}
	(void)alu_sub(DGW(0x5110), 5, 0, 2, 0x3f);
	IC(2);
	{
		int file = 0;
		if (!cond(4)) {
			/* frand() * [506c] > [5132]: a mountain file (with e1ea set) */
			IC(1);
			CALLF(0x2d09, 0x00f7, 0x06f4);
			fpu_arith_m32(1, DSA(0x506c));               /* fmul dword [506c] */
			fpu_arith_m64(3, DSA(0x5132));               /* fcomp qword [5132] */
			wr16(SSA(rBP - 22), fpu_status());           /* fstsw [bp-22] */
			rAX = BPW(-22);
			exec_sahf();
			IC(7);
			if (!cond(7)) {
				(void)alu_sub(DGW(0xe1ea), 0, 0, 2, 0x3f);
				IC(2);
				file = cond(5);
			}
		}
		if (!file) {
			push16(0);
			push16(sCS);
			IC(4);
			push16(0x0718);
			call_any(SEG, 0x0bcb, SEG, 0x0718);
			if (!came_back(SEG, 0x0718))
				return 1;
			rCX = pop16();
			SET_DGW(0xd4de, sDS);
			SET_DGW(0xd4dc, 0xd4be);
			IC(4);
		} else {
			push16(sDS);
			push16(0xd4ce);
			IC(3);
			CALLF(0x2d54, 0x05d6, 0x072e);
			rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x3f);
			SET_DGW(0xd4de, sDS);
			SET_DGW(0xd4dc, 0xd4ce);
			IC(3);
		}
	}
	push16(DGW(0xef40));
	push16(DGW(0xef3c));
	push16(DGW(0xef38));
	push16(DGW(0xef42));
	push16(DGW(0xd4de));
	push16(DGW(0xd4dc));
	push16(sCS);
	IC(9);
	push16(0x0758);
	call_any(SEG, 0x083f, SEG, 0x0758);
	if (!came_back(SEG, 0x0758))
		return 1;
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(sCS);
	IC(3);
	push16(0x075f);
	call_any(SEG, 0x017d, SEG, 0x075f);
	if (!came_back(SEG, 0x075f))
		return 1;
	IC(1);
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}
