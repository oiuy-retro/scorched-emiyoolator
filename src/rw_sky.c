/*
 * Rewritten functions of code segment 33d2 (tools/names.txt: "screen"): the
 * sky behind the ground. See rewrite_impl.h for how they still work on the
 * simulated machine.
 *
 * The field keeps a bit for every pixel where the sky has been changed
 * (by an explosion's hole, dirt, a tank): [6246] is a far pointer to a table
 * of far pointers, one for each column, to its bits (8 rows to a byte).
 * [623e] and [6242] are far pointers to a word for each row: the sky's
 * pattern and colour in the "shaded" skies.
 *
 * Variables of the game used here (DGROUP offsets):
 *   5110 the sky type (0 plain .. 6 the picture of the mountain file),
 *   ecbc the lowest row marked, ecbe the rows to a colour band,
 *   ef3e/ef40/ef42 the field's width, top and left,
 *   eef4/eefc/ef08 the drawing library's put-pixel, colour range and
 *   set-colour, dd5e the colours (3 bytes each), dea8 the sky's.
 */
#include "rewrite_impl.h"
#include "hal.h"

#define SEG 0x33d2

/* les bx, dword ds:[o] */
static inline void les_bx_ds(uint16_t o)
{
	uint32_t a = DSA(o);
	rBX = rd16(a);
	sES = rd16(a + 2);
}

/* the bit of pixel ([bp-2], row) in the table of changed pixels: set
 * (row in rSI or rDI; [bp-4..-12] the original's locals) */
static void sky_mark_bit(uint16_t row)
{
	rDX = DGW(0x6248);
	rAX = DGW(0x6246);
	SET_BPW(-4, rDX);
	SET_BPW(-6, rAX);
	rAX = row;
	rAX = (uint16_t)alu_logic(rAX & 7, 2, 0x0);
	SET_BPW(-8, rAX);
	rAX = BPW(-2);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rDX = ESW(2);
	rAX = ESW(0);
	rBX = row;
	rBX = (uint16_t)alu_shift(26, rBX, 3, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rBX, 0, 2, 0x0);
	SET_BPW(-10, rDX);
	SET_BPW(-12, rAX);
	rAL = 1;
	rCL = rds8(SSA(rBP - 8));
	{
		uint32_t n = rCL & 0x1f;
		if (n)
			rAL = (uint8_t)alu_shift(23, rAL, n, 1, 0x0);
	}
	les_bx(-12);
	{
		uint32_t a = LIN(sES, rBX);
		wr8(a, (uint8_t)alu_logic(rd8(a) | rAL, 1, 0x3f));
	}
}

/* 33d2:0008 void sky_mark_field(int x, int y): sky_mark with x and y
 * from the field's left and top */
int rw_sky_mark_field(void)
{
	enter(0xc);
	push16(rSI);
	STACK_CHECK(4, 0x0018);
	rAX = DGW(0xef40);
	rAX = (uint16_t)alu_add(rAX, BPW(8), 0, 2, 0x0);
	rSI = rAX;
	rAX = DGW(0xef42);
	rAX = (uint16_t)alu_add(rAX, BPW(6), 0, 2, 0x0);
	SET_BPW(-2, rAX);
	sky_mark_bit(rSI);
	rSI = pop16();
	leave();
	IC(32);
	return retf();
}

/* 33d2:006d void sky_mark(int x, int y): marks the pixel as changed */
int rw_sky_mark(void)
{
	enter(0xc);
	push16(rSI);
	push16(rDI);
	rSI = BPW(8);
	STACK_CHECK(6, 0x0081);
	(void)alu_sub(rSI, DGW(0xecbc), 0, 2, 0x38);
	IC(2);
	if (!cond(14)) {
		SET_DGW(0xecbc, rSI);
		IC(1);
	}
	rDI = rSI;
	rAX = BPW(6);
	SET_BPW(-2, rAX);
	sky_mark_bit(rDI);
	IC(27);
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 33d2:00da void screen_type_restore(void): the sky type kept aside, back */
int rw_screen_type_restore(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x00e8);
	(void)alu_sub(DGW(0x623c), 0, 0, 2, 0x3f);
	IC(2);
	if (!cond(4)) {
		rAX = DGW(0x624e);
		SET_DGW(0x5110, rAX);
		SET_DGW(0x623c, 0);
		IC(3);
	}
	rBP = pop16();
	IC(2);
	return retf();
}

/* 33d2:0a26 void set_colour(int i, int r, int g, int b, int now): colour i
 * into the table at dd5e, and on the screen now (467b:0005) if asked */
int rw_set_colour(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	rSI = BPW(6);
	STACK_CHECK(6, 0x0a38);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 3, 2, 0x0);
	rAL = rds8(SSA(rBP + 8));
	wr8(DSA(rBX + 0xdd5e), rAL);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 3, 2, 0x0);
	rAL = rds8(SSA(rBP + 0xa));
	wr8(DSA(rBX + 0xdd5f), rAL);
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 3, 2, 0x0);
	rAL = rds8(SSA(rBP + 0xc));
	wr8(DSA(rBX + 0xdd60), rAL);
	(void)alu_sub(BPW(0xe), 0, 0, 2, 0x3f);
	IC(14);
	if (!cond(4)) {
		push16(BPW(0xc));
		push16(BPW(0xa));
		push16(BPW(8));
		push16(rSI);
		IC(5);
		CALLF(0x467b, 0x0005, 0x0a71);
		rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x3f);
		IC(1);
	}
	IC(1);
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 33d2:0a79 void sky_palette_show(int on): in the VGA picture mode, the
 * mountain file's colours (on) or black (off) through the drawing library */
int rw_sky_palette_show(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	STACK_CHECK(6, 0x0a89);
	rAX = DGW(0x5110);
	(void)alu_sub(rAX, 6, 0, 2, 0x3f);
	IC(3);
	if (!cond(4)) {
		IC(1);
		goto out;
	}
	rDI = 0x69;
	(void)alu_sub(BPW(6), 0, 0, 2, 0x8);
	IC(3);
	if (!cond(4)) {
		rSI = (uint16_t)alu_logic(0, 2, 0x0);
		IC(2);
		for (;;) {
			(void)alu_sub(rSI, 0x28, 0, 2, 0x3f);
			IC(2);
			if (!cond(12))
				break;
			LOOP(0x0aa1);
			rBX = rSI;
			rBX = (uint16_t)alu_imul(rBX, 3, 2, 0x0);
			rAX = rd8(DSA(rBX + 0xdeaa));
			push16(rAX);
			rBX = rSI;
			rBX = (uint16_t)alu_imul(rBX, 3, 2, 0x0);
			rAX = rd8(DSA(rBX + 0xdea9));
			push16(rAX);
			rBX = rSI;
			rBX = (uint16_t)alu_imul(rBX, 3, 2, 0x21);
			rAX = rd8(DSA(rBX + 0xdea8));
			push16(rAX);
			push16(rSI);
			IC(17);
			CALLF_PTR(0xef08, 0x0aca);
			rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x0);
			rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
			IC(2);
		}
		push16(0x28);
		push16(0x6e);
		IC(3);
		CALLF_PTR(0xeefc, 0x0adb);
		rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
		rSI = (uint16_t)alu_logic(0, 2, 0x0);
		IC(3);
		for (;;) {
			(void)alu_sub(rSI, rDI, 0, 2, 0x3f);
			IC(2);
			if (!cond(12))
				break;
			LOOP(0x0ae2);
			rBX = rSI;
			rBX = (uint16_t)alu_imul(rBX, 3, 2, 0x0);
			rAX = rd8(DSA(rBX + 0xdd60));
			push16(rAX);
			rBX = rSI;
			rBX = (uint16_t)alu_imul(rBX, 3, 2, 0x0);
			rAX = rd8(DSA(rBX + 0xdd5f));
			push16(rAX);
			rBX = rSI;
			rBX = (uint16_t)alu_imul(rBX, 3, 2, 0x21);
			rAX = rd8(DSA(rBX + 0xdd5e));
			push16(rAX);
			push16(rSI);
			IC(17);
			CALLF_PTR(0xef08, 0x0b0b);
			rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x0);
			rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
			IC(2);
		}
		IC(1);
	} else {
		rSI = (uint16_t)alu_logic(0, 2, 0x0);
		IC(2);
		for (;;) {
			(void)alu_sub(rSI, 0x28, 0, 2, 0x3f);
			IC(2);
			if (!cond(12))
				break;
			LOOP(0x0b19);
			push16(0);
			push16(0);
			push16(0);
			push16(rSI);
			IC(5);
			CALLF_PTR(0xef08, 0x0b24);
			rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x0);
			rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
			IC(2);
		}
		push16(0x28);
		push16(0x6e);
		IC(3);
		CALLF_PTR(0xeefc, 0x0b35);
		rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
		rSI = 0x28;
		IC(3);
		for (;;) {
			(void)alu_sub(rSI, rDI, 0, 2, 0x3f);
			IC(2);
			if (!cond(12))
				break;
			LOOP(0x0b3d);
			push16(0);
			push16(0);
			push16(0);
			push16(rSI);
			IC(5);
			CALLF_PTR(0xef08, 0x0b48);
			rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x0);
			rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
			IC(2);
		}
	}
	push16(rDI);
	push16(0);
	IC(3);
	CALLF_PTR(0xeefc, 0x0b57);
	rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x3f);
	IC(2);
out:
	IC(1);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* the pixel's bit in the table of changed pixels into the flags (ZF clear
 * if set), through the locals [bp+b .. bp+b-6] as the original does */
static void sky_test_bit(int b, int fm)
{
	SET_BPW(b, rSI);
	SET_BPW(b - 2, rDI);
	rDX = DGW(0x6248);
	rAX = DGW(0x6246);
	SET_BPW(b - 4, rDX);
	SET_BPW(b - 6, rAX);
	rAX = BPW(b - 2);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(b - 6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	les_bx_es(0);
	rAX = BPW(b);
	rAX = (uint16_t)alu_shift(26, rAX, 3, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = rd8(LIN(sES, rBX));
	rCX = BPW(b);
	rDX = 7;
	rCL = (uint8_t)alu_logic(rCL & rDL, 1, 0x0);
	rDX = 1;
	{
		uint32_t n = rCL & 0x1f;
		if (n)
			rDX = (uint16_t)alu_shift(23, rDX, n, 2, 0x0);
	}
	rAX = (uint16_t)alu_logic(rAX & rDX, 2, 0x0);
	rAX = (uint16_t)alu_logic(rAX, 2, fm);
	IC(24);
}

/* push the row's sky colour: word [6242][2y] */
static void push_row_colour(void)
{
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx_ds(0x6242);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	push16(ESW(0));
}

/* 33d2:1519 void sky_point(int x, int y): one pixel of sky, as the sky type
 * draws it: plain (0x78), the row's colour, a pattern where the pixel was
 * changed, or colour bands. hal.c draws it in place of this on a field
 * bigger than the game's own. */
int rw_sky_point(void)
{
	if (unlikely(hal_on) && hal_run(HAL_big_sky))
		return 1;
	enter(0x1a);
	push16(rSI);
	push16(rDI);
	rDI = BPW(6);
	rSI = BPW(8);
	STACK_CHECK(7, 0x1530);
	rBX = DGW(0x5110);
	(void)alu_sub(rBX, 6, 0, 2, 0x3f);
	IC(3);
	if (!cond(6)) {
		IC(1);
		goto out_1;
	}
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	IC(2);
	switch (rBX) { /* jmp word cs:[bx+16e5] */
	case 0:
		push16(0x78);
		IC(2);
		goto put;
	case 2:
		IC(1);
		goto row_colour;
	case 4:
		/* where the pixel was changed: the pattern */
		sky_test_bit(-4, 0x3f);
		if (!cond(5)) {
			push16(0x78);
			push16(rSI);
			push16(rDI);
			IC(4);
			CALLF_PTR(0xeef4, 0x1594);
			rSP = (uint16_t)alu_add(rSP, 6, 0, 2, 0x3f);
			IC(2);
		} else {
			rAX = rSI;
			rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
			les_bx_ds(0x623e);
			rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
			rAX = ESW(0);
			alu_mul1(1, rDI, 2, 0x0);
			rBX = 0x1e;
			rDX = (rAX & 0x8000) ? 0xFFFF : 0;
			if (unlikely(alu_div(1, rBX, 2))) {
				IC(8);
				BAIL_RW(0x15ac);
			}
			SET_BPW(-2, rDX);
			(void)alu_sub(BPW(-2), 0, 0, 2, 0x30);
			IC(12);
			if (!cond(13)) {
				rAX = BPW(-2);
				rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x0);
				SET_BPW(-2, rAX);
				IC(3);
			}
			rAX = rSI;
			rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
			les_bx_ds(0x6242);
			rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
			rAX = ESW(0);
			SET_BPW(-2, alu_sub(BPW(-2), rAX, 0, 2, 0x0));
			(void)alu_sub(BPW(-2), 1, 0, 2, 0x3f);
			IC(8);
			if (!cond(13)) {
				push16(0x78);
				IC(2);
			} else {
				rAX = BPW(-2);
				rAX = (uint16_t)alu_add(rAX, 0x78, 0, 2, 0x3f);
				push16(rAX);
				IC(3);
			}
			push16(rSI);
			push16(rDI);
			IC(3);
			CALLF_PTR(0xeef4, 0x15e6);
			rSP = (uint16_t)alu_add(rSP, 6, 0, 2, 0x3f);
			IC(1);
		}
		IC(1);
		goto out_1;
	case 6:
		/* the row's colour where changed, bands elsewhere */
		sky_test_bit(-12, 0x8);
		if (!cond(5)) {
			push_row_colour();
			push16(rSI);
			push16(rDI);
			IC(8);
			CALLF_PTR(0xeef4, 0x1640);
			rSP = (uint16_t)alu_add(rSP, 6, 0, 2, 0x3f);
			IC(2);
			goto out;
		}
		rAX = rSI;
		rAX = (uint16_t)alu_sub(rAX, DGW(0xef40), 0, 2, 0x0);
		rDX = (rAX & 0x8000) ? 0xFFFF : 0;
		if (unlikely(alu_div(1, DGW(0xecbe), 2))) {
			IC(3);
			BAIL_RW(0x164d);
		}
		SET_BPW(-2, rAX);
		(void)alu_sub(BPW(-2), 0x14, 0, 2, 0x38);
		IC(7);
		if (!cond(14)) {
			SET_BPW(-2, 0x14);
			IC(1);
		}
		rAX = BPW(-2);
		rAX = (uint16_t)alu_add(rAX, 0x82, 0, 2, 0x3f);
		push16(rAX);
		IC(4);
		goto put;
	case 8:
		/* plain where changed, the row's colour elsewhere */
		sky_test_bit(-20, 0x3f);
		if (!cond(4)) {
			push16(0x78);
			IC(2);
		} else {
			push_row_colour();
			IC(5);
		}
		push16(rSI);
		push16(rDI);
		IC(3);
		CALLF_PTR(0xeef4, 0x16c0);
		rSP = (uint16_t)alu_add(rSP, 6, 0, 2, 0x3f);
		IC(2);
		goto out_1;
	case 10:
		IC(1);
		goto row_colour;
	default: /* 12 */
		goto row_colour;
	}
row_colour:
	push_row_colour();
	IC(5);
put:
	push16(rSI);
	push16(rDI);
	IC(3);
	CALLF_PTR(0xeef4, 0x16da);
	rSP = (uint16_t)alu_add(rSP, 6, 0, 2, 0x3f);
	IC(2);
out_1:
	IC(1);
out:
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 33d2:1789 void sky_extras(int when): with when = 2, now and then
 * something in the sky (2691:000f, 391f:0219, 391f:0148) on the sky types
 * 2 and 3 */
int rw_sky_extras(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x1797);
	(void)alu_sub(BPW(6), 2, 0, 2, 0x3f);
	IC(2);
	if (!cond(5)) {
		IC(1);
		goto out;
	}
	rAX = DGW(0x5110);
	(void)alu_sub(rAX, 2, 0, 2, 0x3f);
	IC(3);
	if (cond(4)) {
		push16(4);
		IC(2);
		CALLF(0x2d09, 0x048b, 0x17b5); /* random(4) */
		rCX = pop16();
		(void)alu_sub(rAX, 1, 0, 2, 0x3f);
		IC(3);
		if (!cond(5)) {
			IC(1);
			CALLF(0x2691, 0x000f, 0x17c0);
		}
		IC(1);
		goto out;
	}
	(void)alu_sub(rAX, 3, 0, 2, 0x3f);
	IC(2);
	if (!cond(4)) {
		IC(1);
		goto out;
	}
	push16(4);
	IC(2);
	CALLF(0x2d09, 0x048b, 0x17c9);
	rCX = pop16();
	(void)alu_sub(rAX, 1, 0, 2, 0x3f);
	IC(3);
	if (!cond(5)) {
		IC(1);
		CALLF(0x391f, 0x0219, 0x17d4);
		IC(1);
	} else {
		push16(2);
		IC(2);
		CALLF(0x2d09, 0x048b, 0x17dd);
		rCX = pop16();
		rAX = (uint16_t)alu_logic(rAX, 2, 0x3f);
		IC(3);
		if (!cond(5)) {
			IC(1);
			CALLF(0x391f, 0x0148, 0x17e7);
		}
	}
	IC(1);
out:
	rBP = pop16();
	IC(2);
	return retf();
}

/* 33d2:17eb void sky_free(void): the table of changed pixels and the rows'
 * colours, freed */
int rw_sky_free(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x17fa);
	rAX = DGW(0x6246);
	rAX = (uint16_t)alu_logic(rAX | DGW(0x6248), 2, 0x3f);
	IC(3);
	if (!cond(4)) {
		rSI = (uint16_t)alu_logic(0, 2, 0x0);
		IC(2);
		for (;;) {
			(void)alu_sub(rSI, DGW(0xef3e), 0, 2, 0x3f);
			IC(2);
			if (!cond(14))
				break;
			LOOP(0x1807);
			rAX = rSI;
			rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
			les_bx_ds(0x6246);
			rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
			push16(ESW(2));
			push16(ESW(0));
			IC(7);
			CALLF(0x0110, 0x164f, 0x181e); /* free */
			rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
			rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
			IC(2);
		}
		push16(DGW(0x6248));
		push16(DGW(0x6246));
		IC(3);
		CALLF(0x0110, 0x164f, 0x1835);
		rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x3f);
		SET_DGW(0x6248, 0);
		SET_DGW(0x6246, 0);
		IC(3);
	}
	push16(DGW(0x6240));
	push16(DGW(0x623e));
	IC(3);
	CALLF(0x0110, 0x164f, 0x1851);
	rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x3f);
	SET_DGW(0x6240, 0);
	SET_DGW(0x623e, 0);
	push16(DGW(0x6244));
	push16(DGW(0x6242));
	IC(6);
	CALLF(0x0110, 0x164f, 0x186d);
	rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x3f);
	SET_DGW(0x6244, 0);
	SET_DGW(0x6242, 0);
	rSI = pop16();
	rBP = pop16();
	IC(6);
	return retf();
}

/* 33d2:187f void screen_save_drawing(void): the drawing library's eight
 * routines kept aside (621c..623b) */
int rw_screen_save_drawing(void)
{
	static const uint16_t from[8] = { 0x22fc, 0x2300, 0x2304, 0x2308, 0x230c, 0x2404, 0x2310, 0x20dc };
	int i;

	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x188d);
	for (i = 0; i < 8; i++) {
		rDX = DGW(from[i] + 2);
		rAX = DGW(from[i]);
		SET_DGW(0x621e + 4 * i, rDX);
		SET_DGW(0x621c + 4 * i, rAX);
	}
	rBP = pop16();
	IC(34);
	return retf();
}
