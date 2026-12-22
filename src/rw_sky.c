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
#include "dg_names.h"
#include "hal.h"
#include "x87.h"

#define SEG 0x33d2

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
		SET_DGW(DG_CFG_SKY, rAX);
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
	rAX = DGW(DG_CFG_SKY);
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
	rBX = DGW(DG_CFG_SKY);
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
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x1797);
	(void)alu_sub(BPW(6), 2, 0, 2, 0x3f);
	IC(2);
	if (!cond(5)) {
		IC(1);
		goto out;
	}
	rAX = DGW(DG_CFG_SKY);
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
	a_[0] = 4;
	IC(2);
	GAME_STACK(1, 0x17c9); rAX = game_random(a_[0]);
	rCX = a_[0];
	(void)alu_sub(rAX, 1, 0, 2, 0x3f);
	IC(3);
	if (!cond(5)) {
		IC(1);
		CALLF(0x391f, 0x0219, 0x17d4);
		IC(1);
	} else {
		a_[0] = 2;
		IC(2);
		GAME_STACK(1, 0x17dd); rAX = game_random(a_[0]);
		rCX = a_[0];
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

/* 33d2:00ff void sky_new(void): the round's sky. The sky type (5110) is
 * picked at random where the settings ask for it (never the mountain
 * file's picture without a mountain), the tables of row colours (6242,
 * 623e) and changed pixels (6246) are made the first time, the "drawing
 * the sky" message shows while it works where 6310 allows it, and then
 * each type sets its colours (the drawing library's set-colour at ef08 and
 * colour range at eefc) and the colour of each row: plain, shaded in 30
 * steps, random rows, and the sunset types, whose colours are worked out
 * in floating point (x87.h) from the constants at 6250..6268. A type that
 * can't be drawn (no table) falls back to plain by calling itself again.
 * The sizes on a field taller than the game knew are hal.c's (wide_sky*),
 * and the message on the bigger pieces too (big_msg_*). This rewrite keeps
 * the original's jumps as labels named by the original's addresses
 * (L_ip), and its jump table over the seven types as a switch. */
int rw_sky_new(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x2a);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0110);
	rAX = DGW(DG_CFG_SKY);
	SET_BPW(-0x2, rAX);
	rAX = DGW(0xef38);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xef40), 0, 2, 0x3f);
	SET_DGW(0xecb8, rAX);
	push16(0);
	push16(0);
	IC(8);
	CALLF(0x0110, 0x1c2c, 0x0129);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = DGW(0x6242);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0x6244)), 2, 0x8);
	IC(4);
	if (cond(5))
		goto L_0158;
	rAX = DGW(0xef3a);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	push16(rAX);
	IC(5);
	CALLF(0x0110, 0x1e97, 0x0141);
	rCX = pop16();
	SET_DGW(0x6244, rDX);
	SET_DGW(0x6242, rAX);
	rAX = DGW(0x6242);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0x6244)), 2, 0x8);
	IC(6);
	if (cond(5))
		goto L_0158;
	SET_DGW(DG_CFG_SKY, 0x0);
	IC(1);
L_0158:;
	rAX = DGW(DG_CFG_SKY);
	{ (void)alu_sub(rAX, DGW(0x624e), 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_0168;
	(void)alu_sub(DGW(0x623c), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0189;
L_0168:;
	SET_DGW(0x623c, 0x1);
	IC(1);
L_016e:;
	a_[0] = 0x6;
	IC(2);
	GAME_STACK(1, 0x0175); rAX = game_random(a_[0]);
	rCX = a_[0];
	SET_DGW(DG_CFG_SKY, rAX);
	(void)alu_sub(DGW(0x621a), 0x0, 0, 2, 0x8);
	IC(4);
	if (cond(4))
		goto L_0189;
	(void)alu_sub(DGW(DG_CFG_SKY), 0x5, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0189;
	IC(1);
	LOOP(0x016e);
	goto L_016e;
L_0189:;
	(void)alu_sub(DGW(DG_CFG_SKY), 0x5, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_0198;
	SET_DGW(0x50d8, 0x1);
	IC(2);
	goto L_019e;
L_0198:;
	SET_DGW(0x50d8, 0x0);
	IC(1);
L_019e:;
	(void)alu_sub(DGW(0x624a), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_01a8;
	IC(1);
	goto L_023c;
L_01a8:;
	rAX = DGW(0xef3e);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x3f);
	push16(rAX);
	IC(5);
	CALLF(0x0110, 0x1e97, 0x01b5);
	rCX = pop16();
	SET_DGW(0x6248, rDX);
	SET_DGW(0x6246, rAX);
	rAX = DGW(0x6246);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0x6248)), 2, 0x8);
	IC(6);
	if (cond(5))
		goto L_01ce;
	SET_DGW(0x624a, 0xffff);
	IC(2);
	goto L_023c;
L_01ce:;
	rAX = DGW(0xef3a);
	rAX = (uint16_t)alu_add(rAX, 0x9, 0, 2, 0x0);
	rBX = 0x8;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(4); BAIL_RW(0x01d8); }
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	SET_DGW(0xecba, rAX);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(9);
	goto L_0229;
L_01e2:;
	push16(DGW(0xecba));
	IC(2);
	CALLF(0x0110, 0x1e97, 0x01eb);
	rCX = pop16();
	rBX = rDI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	{ uint32_t A = DSA(0x6246); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rSI = (uint16_t)alu_add(rSI, rBX, 0, 2, 0x0);
	wr16(LIN(sES, (uint16_t)(rSI + 0x0002)), rDX);
	wr16(LIN(sES, rSI), rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx_ds(0x6246);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(ESW(0x2)), 2, 0x8);
	IC(14);
	if (cond(5))
		goto L_0228;
	SET_DGW(0x624a, 0xffff);
	rDI = DGW(0xef3e);
	SET_DGW(0x6248, 0x0);
	SET_DGW(0x6246, 0x0);
	IC(4);
L_0228:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(1);
L_0229:;
	{ (void)alu_sub(rDI, DGW(0xef3e), 0, 2, 0x3f); }
	IC(2);
	if (cond(14)) {
		LOOP(0x01e2);
		goto L_01e2;
	}
	(void)alu_sub(DGW(0x624a), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_023c;
	SET_DGW(0x624a, 0x1);
	IC(1);
L_023c:;
	rAX = DGW(0x623e);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0x6240)), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0259;
	rAX = DGW(0xef3a);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	push16(rAX);
	IC(5);
	CALLF(0x0110, 0x1e97, 0x0251);
	rCX = pop16();
	SET_DGW(0x6240, rDX);
	SET_DGW(0x623e, rAX);
	IC(3);
L_0259:;
	push16(0x4025);
	push16(0x4);
	IC(3);
	CALLF(0x0110, 0x1c2c, 0x0264);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0xc, 0x0);
	SET_BPW(-0xe, 0x0);
	(void)alu_sub(DGW(DG_CFG_SKY), 0x1, 0, 2, 0x38);
	IC(5);
	if (cond(15))
		goto L_027b;
	IC(1);
	goto L_0323;
L_027b:;
	(void)alu_sub(DGW(0x6310), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0285;
	IC(1);
	goto L_0323;
L_0285:;
	if (unlikely(hal_on) && hal_run(HAL_big_msg_on))
		return 1;
	SET_BPW(-0x12, 0x2a);
	push16(DGW(0x2316));
	push16(DGW(0x2314));
	IC(4);
	CALLF(0x4699, 0x0b87, 0x0297);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x14, rAX);
	rAX = BPW(-0x14);
	rAX = (uint16_t)alu_add(rAX, 0x28, 0, 2, 0x0);
	SET_BPW(-0x10, rAX);
	rAX = DGW(0xef3e);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x10), 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	SET_BPW(-0x16, rAX);
	rAX = DGW(0xef3a);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x12), 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	SET_BPW(-0x18, rAX);
	rAX = BPW(-0x18);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x12), 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0x16);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x10), 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(-0x18));
	push16(BPW(-0x16));
	IC(22);
	CALLF(0x3fe0, 0x000d, 0x02d5);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	SET_BPW(-0xc, rDX);
	SET_BPW(-0xe, rAX);
	push16(DGW(0xef28));
	push16(BPW(-0x12));
	push16(BPW(-0x10));
	push16(BPW(-0x18));
	push16(BPW(-0x16));
	IC(9);
	CALLF(0x3ebb, 0x000b, 0x02f3);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(DGW(0xef22));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x02ff);
	rCX = pop16();
	push16(DGW(0x2316));
	push16(DGW(0x2314));
	rAX = BPW(-0x18);
	rAX = (uint16_t)alu_add(rAX, 0xc, 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0x10);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x14), 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x16), 0, 2, 0x3f);
	push16(rAX);
	IC(12);
	CALLF(0x4699, 0x0684, 0x0320);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_0323:;
	if (unlikely(hal_on) && hal_run(HAL_big_msg_off))
		return 1;
	rBX = DGW(DG_CFG_SKY);
	{ (void)alu_sub(rBX, 0x6, 0, 2, 0x9); }
	IC(3);
	if (cond(6))
		goto L_032f;
	IC(1);
	goto L_09fc;
L_032f:;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	IC(2);
	{ uint16_t t = rd16(LIN(sCS, (uint16_t)(rBX + 0xa18)));
	switch (t) {
	case 0x0336:
		goto L_0336;
	case 0x0349:
		goto L_0349;
	case 0x03a1:
		goto L_03a1;
	case 0x04cf:
		goto L_04cf;
	case 0x0611:
		goto L_0611;
	case 0x084a:
		goto L_084a;
	case 0x0910:
		goto L_0910;
	default: break;
	}
	BAIL_RW(t); }
L_0336:;
	push16(0x1f);
	push16(0x9);
	push16(0x9);
	push16(0x78);
	IC(5);
	CALLF(0x467b, 0x0005, 0x0343);
L_0343:;
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(2);
	goto L_09fc;
L_0349:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(2);
	goto L_0364;
L_034d:;
	push16(0x3f);
	rAX = 0x1d;
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x0);
	push16(rAX);
	rAX = 0x1d;
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x3f);
	push16(rAX);
	push16(rDI);
	IC(9);
	CALLF_PTR(0xef08, 0x0360);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(2);
L_0364:;
	{ (void)alu_sub(rDI, 0x1e, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x034d);
		goto L_034d;
	}
	push16(0x1e);
	push16(0x78);
	IC(3);
	CALLF_PTR(0xeefc, 0x0371);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDI = DGW(0xef40);
	IC(3);
	goto L_0398;
L_037a:;
	rAX = DGW(0xef38);
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x0);
	IC(2);
	if (unlikely(hal_on) && hal_run(HAL_wide_sky2))
		goto L_0383;
	rAX = (uint16_t)alu_imul(rAX, 0x1d, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	IC(2);
L_0383:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_wide_sky2);
	if (unlikely(alu_div(1, DGW(0xecb8), 2))) { IC(0); BAIL_RW(0x0383); }
	rAX = (uint16_t)alu_add(rAX, 0x78, 0, 2, 0x0);
	rDX = rDI;
	rDX = (uint16_t)alu_add(rDX, rDX, 0, 2, 0x0);
	les_bx_ds(0x6242);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	wr16(LIN(sES, rBX), rAX);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(8);
L_0398:;
	{ (void)alu_sub(rDI, DGW(0xef38), 0, 2, 0x38); }
	IC(2);
	if (cond(14)) {
		LOOP(0x037a);
		goto L_037a;
	}
	IC(1);
	goto L_09fc;
L_03a1:;
	rAX = DGW(0x623e);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0x6240)), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_03b7;
	SET_DGW(DG_CFG_SKY, 0x0);
	IC(3);
	CALL_OWN(0x00ff, 0x03b4);
	IC(1);
	goto L_0a14;
L_03b7:;
	push16(0xa);
	push16(0x5);
	push16(0x5);
	push16(0x78);
	IC(5);
	CALLF(0x467b, 0x0005, 0x03c4);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(3);
	goto L_03ec;
L_03cb:;
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x7, 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x7, 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x7, 0, 2, 0x3f);
	push16(rAX);
	push16(rDI);
	IC(14);
	CALLF_PTR(0xef08, 0x03e8);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(2);
L_03ec:;
	{ (void)alu_sub(rDI, 0x1d, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x03cb);
		goto L_03cb;
	}
	push16(0x1d);
	push16(0x79);
	IC(3);
	CALLF_PTR(0xeefc, 0x03f9);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = BPW(-0x2);
	{ (void)alu_sub(rAX, DGW(DG_CFG_SKY), 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_040f;
	(void)alu_sub(DGW(0x624c), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_040f;
	IC(1);
	goto L_04cc;
L_040f:;
	SET_DGW(0x624c, 0x1);
	rDI = DGW(0xef40);
	IC(3);
	goto L_0451;
L_041b:;
	a_[0] = 0x7d00;
	IC(2);
	GAME_STACK(1, 0x0423); rAX = game_random(a_[0]);
	rCX = a_[0];
	rDX = rDI;
	rDX = (uint16_t)alu_add(rDX, rDX, 0, 2, 0x0);
	les_bx_ds(0x623e);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	wr16(LIN(sES, rBX), rAX);
	rAX = DGW(0xef38);
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x0);
	IC(8);
	if (unlikely(hal_on) && hal_run(HAL_wide_sky3))
		goto L_043a;
	rAX = (uint16_t)alu_imul(rAX, 0x1d, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	IC(2);
L_043a:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_wide_sky3);
	if (unlikely(alu_div(1, DGW(0xecb8), 2))) { IC(0); BAIL_RW(0x043a); }
	rDX = 0x1e;
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx_ds(0x6242);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	wr16(LIN(sES, rBX), rDX);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(9);
L_0451:;
	{ (void)alu_sub(rDI, DGW(0xef38), 0, 2, 0x3f); }
	IC(2);
	if (cond(14)) {
		LOOP(0x041b);
		goto L_041b;
	}
	rDI = DGW(0xef42);
	IC(2);
	goto L_047e;
L_045d:;
	a_[3] = DGW(0xecba);
	a_[2] = 0;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx_ds(0x6246);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	a_[1] = ESW(0x2);
	a_[0] = (uint16_t)(rd16(LIN(sES, rBX)));
	IC(9);
	LIB_CALL(4, L_MEMSET, CALLF(0x0110, 0x4d51, 0x047a), 0x047a, lib_memset(FP(a_[1], a_[0]), a_[2], a_[3]));
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(2);
L_047e:;
	{ (void)alu_sub(rDI, DGW(0xef3c), 0, 2, 0x38); }
	IC(2);
	if (cond(14)) {
		LOOP(0x045d);
		goto L_045d;
	}
	rAX = DGW(0xef3c);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xef42), 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rSI = rAX;
	rAX = DGW(0xef38);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xef40), 0, 2, 0x1);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	SET_BPW(-0x1c, rAX);
	push16(0);
	push16(0x1e);
	rAX = rSI;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	push16(rAX);
	rAX = BPW(-0x1c);
	push16(rDX);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rCX = pop16();
	rBX = pop16();
	IC(19);
	GAME_STACK_PUSHED(0x04ad); { uint32_t p_ = game_lxmul((uint32_t)rDX << 16 | rAX, (uint32_t)rCX << 16 | rBX); rAX = (uint16_t)p_; rDX = (uint16_t)(p_ >> 16); }
	push16(rDX);
	push16(rAX);
	IC(3);
	CALLF(0x0110, 0x1816, 0x04b4);
	SET_BPW(-0x1e, rAX);
	push16(0x33d2);
	push16(0x8);
	push16(BPW(-0x1e));
	push16(BPW(-0x1c));
	push16(rSI);
	IC(7);
	CALLF(0x176a, 0x00fb, 0x04c9);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	IC(1);
L_04cc:;
	IC(1);
	goto L_09fc;
L_04cf:;
	(void)alu_sub(DGW(0x624a), 0x1, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_04e3;
	SET_DGW(DG_CFG_SKY, 0x0);
	IC(3);
	CALL_OWN(0x00ff, 0x04e0);
	IC(1);
	goto L_0a14;
L_04e3:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(2);
	goto L_04f6;
L_04e7:;
	rAX = (uint16_t)((uint16_t)(rDI + 0x001e));
	push16(rAX);
	push16(rDI);
	push16(rDI);
	push16(rDI);
	IC(6);
	CALLF_PTR(0xef08, 0x04f2);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(2);
L_04f6:;
	{ (void)alu_sub(rDI, 0xa, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x04e7);
		goto L_04e7;
	}
	rDI = 0xa;
	IC(2);
	goto L_051b;
L_0500:;
	rAX = (uint16_t)((uint16_t)(rDI + 0xfff6));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0xfff6));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0xfff6));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x3f);
	push16(rAX);
	push16(rDI);
	IC(11);
	CALLF_PTR(0xef08, 0x0517);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(2);
L_051b:;
	{ (void)alu_sub(rDI, 0x1e, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0500);
		goto L_0500;
	}
	push16(0x1e);
	push16(0x78);
	IC(3);
	CALLF_PTR(0xeefc, 0x0528);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	(void)alu_sub(DGW(0xef3e), 0x167, 0, 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_053b;
	SET_DGW(0xecbe, 0x3);
	IC(2);
	goto L_0541;
L_053b:;
	SET_DGW(0xecbe, 0x2);
	IC(1);
L_0541:;
	rDI = DGW(0xef40);
	IC(2);
	goto L_0565;
L_0547:;
	rAX = DGW(0xef38);
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x0);
	IC(2);
	if (unlikely(hal_on) && hal_run(HAL_wide_sky4))
		goto L_0550;
	rAX = (uint16_t)alu_imul(rAX, 0x9, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	IC(2);
L_0550:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_wide_sky4);
	if (unlikely(alu_div(1, DGW(0xecb8), 2))) { IC(0); BAIL_RW(0x0550); }
	rAX = (uint16_t)alu_add(rAX, 0x78, 0, 2, 0x0);
	rDX = rDI;
	rDX = (uint16_t)alu_add(rDX, rDX, 0, 2, 0x0);
	les_bx_ds(0x6242);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	wr16(LIN(sES, rBX), rAX);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(8);
L_0565:;
	{ (void)alu_sub(rDI, DGW(0xef38), 0, 2, 0x38); }
	IC(2);
	if (cond(14)) {
		LOOP(0x0547);
		goto L_0547;
	}
	rDI = DGW(0xef42);
	IC(2);
	goto L_0592;
L_0571:;
	a_[3] = DGW(0xecba);
	a_[2] = 0;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx_ds(0x6246);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	a_[1] = ESW(0x2);
	a_[0] = (uint16_t)(rd16(LIN(sES, rBX)));
	IC(9);
	LIB_CALL(4, L_MEMSET, CALLF(0x0110, 0x4d51, 0x058e), 0x058e, lib_memset(FP(a_[1], a_[0]), a_[2], a_[3]));
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(2);
L_0592:;
	{ (void)alu_sub(rDI, DGW(0xef3c), 0, 2, 0x38); }
	IC(2);
	if (cond(14)) {
		LOOP(0x0571);
		goto L_0571;
	}
	rAX = DGW(0xef40);
	SET_DGW(0xecbc, rAX);
	x87_fld_m64(DSA(0x6e5a));
	x87_fst_m64(SSA(rBP - 0xa), 1);
	x87_fld_m64(SSA(rBP - 0xa));
	x87_op_m64(X87_MUL, DSA(0x6250));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x36), 1);
	IC(10);
	CALLF(0x3edc, 0x0019, 0x05be);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(3);
	goto L_05f6;
L_05c5:;
	a_[0] = 0x14;
	IC(2);
	GAME_STACK(1, 0x05cc); rAX = game_random(a_[0]);
	rCX = a_[0];
	rAX = (uint16_t)alu_add(rAX, 0x1e, 0, 2, 0x3f);
	SET_BPW(-0x1c, rAX);
	push16(0x33d2);
	push16(0x6d);
	push16(BPW(-0x1c));
	push16(DGW(0xef40));
	push16(rDI);
	IC(9);
	CALLF(0x3d80, 0x09ca, 0x05e6);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	a_[0] = 0x14;
	IC(3);
	GAME_STACK(1, 0x05f0); rAX = game_random(a_[0]);
	rCX = a_[0];
	rAX = (uint16_t)alu_add(rAX, 0xf, 0, 2, 0x0);
	rDI = (uint16_t)alu_add(rDI, rAX, 0, 2, 0x0);
	IC(3);
L_05f6:;
	{ (void)alu_sub(rDI, DGW(0xef3e), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x05c5);
		goto L_05c5;
	}
	x87_fld_m64(SSA(rBP - 0xa));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x36), 1);
	IC(5);
	CALLF(0x3edc, 0x0019, 0x060e);
	IC(1);
	LOOP(0x0343);
	goto L_0343;
L_0611:;
	(void)alu_sub(DGW(0x624a), 0x1, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0625;
	SET_DGW(DG_CFG_SKY, 0x0);
	IC(3);
	CALL_OWN(0x00ff, 0x0622);
	IC(1);
	goto L_0a14;
L_0625:;
	push16(0x1);
	push16(0);
	push16(0x3f);
	push16(0x3f);
	push16(0x78);
	IC(8);
	CALL_OWN(0x0a26, 0x0634);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(3);
	goto L_06a9;
L_063b:;
	SET_BPW(-0x1a, rDI);
	x87_fild_m16(SSA(rBP - 0x1a));
	x87_op_m32(X87_SUBR, DSA(0x6258));
	x87_op_m32(X87_DIV, DSA(0x625c));
	x87_fst_m64(SSA(rBP - 0x22), 1);
	x87_reg(1, 0xe8);
	x87_op_m64(X87_SUB, SSA(rBP - 0x22));
	x87_fst_m64(SSA(rBP - 0x2a), 1);
	x87_fld_m64(SSA(rBP - 0x2a));
	x87_op_m32(X87_MUL, DSA(0x6260));
	IC(11);
	GAME_STACK_PUSHED(0x0669); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	x87_fld_m64(SSA(rBP - 0x22));
	x87_op_m32(X87_MUL, DSA(0x6264));
	x87_fld_m64(SSA(rBP - 0x2a));
	x87_op_m32(X87_MUL, DSA(0x6260));
	x87_reg(6, 0xc1);
	IC(7);
	GAME_STACK_PUSHED(0x0684); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	x87_fld_m64(SSA(rBP - 0x22));
	x87_op_m32(X87_MUL, DSA(0x6264));
	x87_fld_m64(SSA(rBP - 0x2a));
	x87_op_m32(X87_MUL, DSA(0x6264));
	x87_reg(6, 0xc1);
	IC(7);
	CALLF(0x0110, 0x14df, 0x069f);
	push16(rAX);
	push16(rDI);
	IC(3);
	CALLF_PTR(0xef08, 0x06a5);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(2);
L_06a9:;
	{ (void)alu_sub(rDI, 0xa, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x063b);
		goto L_063b;
	}
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(2);
	goto L_072f;
L_06b2:;
	SET_BPW(-0x1a, rDI);
	x87_fild_m16(SSA(rBP - 0x1a));
	x87_op_m32(X87_SUBR, DSA(0x6258));
	x87_op_m32(X87_DIV, DSA(0x625c));
	x87_fst_m64(SSA(rBP - 0x22), 1);
	x87_reg(1, 0xe8);
	x87_op_m64(X87_SUB, SSA(rBP - 0x22));
	x87_fst_m64(SSA(rBP - 0x2a), 1);
	x87_fld_m64(SSA(rBP - 0x22));
	x87_op_m32(X87_MUL, DSA(0x6260));
	x87_fld_m64(SSA(rBP - 0x2a));
	x87_op_m32(X87_MUL, DSA(0x6264));
	x87_reg(6, 0xc1);
	IC(14);
	GAME_STACK_PUSHED(0x06ec); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	x87_fld_m64(SSA(rBP - 0x22));
	x87_op_m32(X87_MUL, DSA(0x6260));
	x87_fld_m64(SSA(rBP - 0x2a));
	x87_op_m32(X87_MUL, DSA(0x6268));
	x87_reg(6, 0xc1);
	IC(7);
	GAME_STACK_PUSHED(0x0707); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	x87_fld_m64(SSA(rBP - 0x22));
	x87_op_m32(X87_MUL, DSA(0x6264));
	x87_fld_m64(SSA(rBP - 0x2a));
	x87_op_m32(X87_MUL, DSA(0x6268));
	x87_reg(6, 0xc1);
	IC(7);
	CALLF(0x0110, 0x14df, 0x0722);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0x000a));
	push16(rAX);
	IC(4);
	CALLF_PTR(0xef08, 0x072b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(2);
L_072f:;
	{ (void)alu_sub(rDI, 0xa, 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_0737;
	IC(1);
	LOOP(0x06b2);
	goto L_06b2;
L_0737:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(2);
	goto L_07b8;
L_073b:;
	SET_BPW(-0x1a, rDI);
	x87_fild_m16(SSA(rBP - 0x1a));
	x87_op_m32(X87_SUBR, DSA(0x6258));
	x87_op_m32(X87_DIV, DSA(0x625c));
	x87_fst_m64(SSA(rBP - 0x22), 1);
	x87_reg(1, 0xe8);
	x87_op_m64(X87_SUB, SSA(rBP - 0x22));
	x87_fst_m64(SSA(rBP - 0x2a), 1);
	x87_fld_m64(SSA(rBP - 0x22));
	x87_op_m32(X87_MUL, DSA(0x6264));
	x87_fld_m64(SSA(rBP - 0x2a));
	x87_op_m32(X87_MUL, DSA(0x626c));
	x87_reg(6, 0xc1);
	IC(14);
	GAME_STACK_PUSHED(0x0775); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	x87_fld_m64(SSA(rBP - 0x22));
	x87_op_m32(X87_MUL, DSA(0x6268));
	x87_fld_m64(SSA(rBP - 0x2a));
	x87_op_m32(X87_MUL, DSA(0x6258));
	x87_reg(6, 0xc1);
	IC(7);
	GAME_STACK_PUSHED(0x0790); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	x87_fld_m64(SSA(rBP - 0x22));
	x87_op_m32(X87_MUL, DSA(0x6268));
	x87_fld_m64(SSA(rBP - 0x2a));
	x87_op_m32(X87_MUL, DSA(0x6258));
	x87_reg(6, 0xc1);
	IC(7);
	CALLF(0x0110, 0x14df, 0x07ab);
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rDI + 0x0014));
	push16(rAX);
	IC(4);
	CALLF_PTR(0xef08, 0x07b4);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(2);
L_07b8:;
	{ (void)alu_sub(rDI, 0x9, 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_07c0;
	IC(1);
	LOOP(0x073b);
	goto L_073b;
L_07c0:;
	push16(0x1d);
	push16(0x79);
	IC(3);
	CALLF_PTR(0xeefc, 0x07c8);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDI = DGW(0xef40);
	IC(3);
	goto L_07ef;
L_07d1:;
	rAX = DGW(0xef38);
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x0);
	IC(2);
	if (unlikely(hal_on) && hal_run(HAL_wide_sky5))
		goto L_07da;
	rAX = (uint16_t)alu_imul(rAX, 0x1c, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	IC(2);
L_07da:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_wide_sky5);
	if (unlikely(alu_div(1, DGW(0xecb8), 2))) { IC(0); BAIL_RW(0x07da); }
	rAX = (uint16_t)alu_add(rAX, 0x79, 0, 2, 0x0);
	rDX = rDI;
	rDX = (uint16_t)alu_add(rDX, rDX, 0, 2, 0x0);
	les_bx_ds(0x6242);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	wr16(LIN(sES, rBX), rAX);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(8);
L_07ef:;
	{ (void)alu_sub(rDI, DGW(0xef38), 0, 2, 0x38); }
	IC(2);
	if (cond(14)) {
		LOOP(0x07d1);
		goto L_07d1;
	}
	rDI = DGW(0xef42);
	IC(2);
	goto L_081c;
L_07fb:;
	a_[3] = DGW(0xecba);
	a_[2] = 0;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx_ds(0x6246);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	a_[1] = ESW(0x2);
	a_[0] = (uint16_t)(rd16(LIN(sES, rBX)));
	IC(9);
	LIB_CALL(4, L_MEMSET, CALLF(0x0110, 0x4d51, 0x0818), 0x0818, lib_memset(FP(a_[1], a_[0]), a_[2], a_[3]));
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(2);
L_081c:;
	{ (void)alu_sub(rDI, DGW(0xef3c), 0, 2, 0x38); }
	IC(2);
	if (cond(14)) {
		LOOP(0x07fb);
		goto L_07fb;
	}
	push16(0x33d2);
	push16(0x6d);
	rAX = DGW(0xef3e);
	rBX = 0x3;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) { IC(5); BAIL_RW(0x082f); }
	push16(rAX);
	rAX = DGW(0xef38);
	rAX = (uint16_t)alu_add(rAX, 0xfffb, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xef3e);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x3f);
	push16(rAX);
	IC(14);
	CALLF(0x3d80, 0x09ca, 0x0844);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	IC(2);
	goto L_09fc;
L_084a:;
	rAX = DGW(0xef40);
	rAX = (uint16_t)alu_add(rAX, DGW(0xef38), 0, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	SET_BPW(-0x1c, rAX);
	rAX = DGW(0xef38);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xef40), 0, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	SET_BPW(-0x1e, rAX);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(14);
	goto L_08c6;
L_086c:;
	rAX = (uint16_t)((uint16_t)(rDI + 0x0008));
	SET_BPW(-0x1a, rAX);
	x87_fild_m16(SSA(rBP - 0x1a));
	x87_op_m32(X87_DIV, DSA(0x6270));
	x87_fst_m64(SSA(rBP - 0x26), 1);
	rAX = DGW(0xdd50);
	SET_BPW(-0x1a, rAX);
	x87_fild_m16(SSA(rBP - 0x1a));
	x87_op_m64(X87_MUL, SSA(rBP - 0x26));
	IC(11);
	GAME_STACK_PUSHED(0x0894); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	rAX = DGW(0xdd4e);
	SET_BPW(-0x1a, rAX);
	x87_fild_m16(SSA(rBP - 0x1a));
	x87_op_m64(X87_MUL, SSA(rBP - 0x26));
	IC(6);
	GAME_STACK_PUSHED(0x08a8); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	rAX = DGW(0xdd4c);
	SET_BPW(-0x1a, rAX);
	x87_fild_m16(SSA(rBP - 0x1a));
	x87_op_m64(X87_MUL, SSA(rBP - 0x26));
	IC(6);
	CALLF(0x0110, 0x14df, 0x08bc);
	push16(rAX);
	push16(rDI);
	IC(3);
	CALLF_PTR(0xef08, 0x08c2);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(2);
L_08c6:;
	{ (void)alu_sub(rDI, 0x1e, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x086c);
		goto L_086c;
	}
	push16(0x1e);
	push16(0x78);
	IC(3);
	CALLF_PTR(0xeefc, 0x08d3);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDI = DGW(0xef40);
	IC(3);
	goto L_0907;
L_08dc:;
	rAX = rDI;
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x1c), 0, 2, 0x0);
	rCX = rAX;
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) | (uint32_t)(rCX), 2, 0x30);
	IC(5);
	if (cond(13))
		goto L_08ed;
	rAX = rCX;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x0);
	rCX = rAX;
	IC(3);
L_08ed:;
	rAX = rCX;
	IC(1);
	if (unlikely(hal_on) && hal_run(HAL_wide_sky6))
		goto L_08f3;
	rAX = (uint16_t)alu_imul(rAX, 0x1d, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	IC(2);
L_08f3:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_wide_sky6);
	if (unlikely(alu_div(1, BPW(-0x1e), 2))) { IC(0); BAIL_RW(0x08f3); }
	rAX = (uint16_t)alu_add(rAX, 0x78, 0, 2, 0x0);
	rDX = rDI;
	rDX = (uint16_t)alu_add(rDX, rDX, 0, 2, 0x0);
	les_bx_ds(0x6242);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	wr16(LIN(sES, rBX), rAX);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(8);
L_0907:;
	{ (void)alu_sub(rDI, DGW(0xef38), 0, 2, 0x38); }
	IC(2);
	if (cond(14)) {
		LOOP(0x08dc);
		goto L_08dc;
	}
	IC(1);
	goto L_09fc;
L_0910:;
	rAX = DGW(0xef40);
	rAX = (uint16_t)alu_add(rAX, DGW(0xef38), 0, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	SET_BPW(-0x1c, rAX);
	rAX = DGW(0xef38);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xef40), 0, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	SET_BPW(-0x1e, rAX);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(14);
	goto L_095d;
L_0932:;
	push16(0);
	rAX = 0x1d;
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x0);
	push16(rAX);
	rAX = 0x1d;
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x3f);
	push16(rAX);
	push16(0x3f);
	rAX = (uint16_t)((uint16_t)(rDI + 0x0078));
	push16(rAX);
	IC(13);
	CALL_OWN(0x0a26, 0x094b);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(0);
	push16(0);
	push16(0);
	push16(rDI);
	IC(6);
	CALLF_PTR(0xef08, 0x0959);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(2);
L_095d:;
	{ (void)alu_sub(rDI, 0x1e, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0932);
		goto L_0932;
	}
	push16(0x1e);
	push16(0x78);
	IC(3);
	CALLF_PTR(0xeefc, 0x096a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(3);
	goto L_0980;
L_0971:;
	push16(0);
	push16(0);
	push16(0);
	push16(rDI);
	IC(5);
	CALLF_PTR(0xef08, 0x097c);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(2);
L_0980:;
	{ (void)alu_sub(rDI, 0x68, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0971);
		goto L_0971;
	}
	push16(0x68);
	push16(0);
	IC(3);
	CALLF_PTR(0xeefc, 0x098d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	(void)alu_sub(DGW(0x50d8), 0x0, 0, 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_09d0;
	rDI = DGW(0xef40);
	IC(2);
	goto L_09c8;
L_099d:;
	rAX = rDI;
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x1c), 0, 2, 0x0);
	rCX = rAX;
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) | (uint32_t)(rCX), 2, 0x30);
	IC(5);
	if (cond(13))
		goto L_09ae;
	rAX = rCX;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x0);
	rCX = rAX;
	IC(3);
L_09ae:;
	rAX = rCX;
	IC(1);
	if (unlikely(hal_on) && hal_run(HAL_wide_sky7))
		goto L_09b4;
	rAX = (uint16_t)alu_imul(rAX, 0x1d, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	IC(2);
L_09b4:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_wide_sky7);
	if (unlikely(alu_div(1, BPW(-0x1e), 2))) { IC(0); BAIL_RW(0x09b4); }
	rAX = (uint16_t)alu_add(rAX, 0x78, 0, 2, 0x0);
	rDX = rDI;
	rDX = (uint16_t)alu_add(rDX, rDX, 0, 2, 0x0);
	les_bx_ds(0x6242);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	wr16(LIN(sES, rBX), rAX);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(8);
L_09c8:;
	{ (void)alu_sub(rDI, DGW(0xef38), 0, 2, 0x38); }
	IC(2);
	if (cond(14)) {
		LOOP(0x099d);
		goto L_099d;
	}
	IC(1);
	goto L_09fa;
L_09d0:;
	rDI = DGW(0xef40);
	IC(2);
	goto L_09f4;
L_09d6:;
	rAX = DGW(0xef38);
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x0);
	IC(2);
	if (unlikely(hal_on) && hal_run(HAL_wide_sky8))
		goto L_09df;
	rAX = (uint16_t)alu_imul(rAX, 0x1d, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	IC(2);
L_09df:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_wide_sky8);
	if (unlikely(alu_div(1, DGW(0xecb8), 2))) { IC(0); BAIL_RW(0x09df); }
	rAX = (uint16_t)alu_add(rAX, 0x78, 0, 2, 0x0);
	rDX = rDI;
	rDX = (uint16_t)alu_add(rDX, rDX, 0, 2, 0x0);
	les_bx_ds(0x6242);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	wr16(LIN(sES, rBX), rAX);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(8);
L_09f4:;
	{ (void)alu_sub(rDI, DGW(0xef38), 0, 2, 0x38); }
	IC(2);
	if (cond(14)) {
		LOOP(0x09d6);
		goto L_09d6;
	}
L_09fa:;
	IC(1);
	goto L_09fc;
L_09fc:;
	rAX = BPW(-0xe);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0xc)), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0a12;
	push16(BPW(-0xc));
	push16(BPW(-0xe));
	IC(3);
	CALLF(0x3fe0, 0x01f4, 0x0a0f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_0a12:;
	IC(1);
	goto L_0a14;
L_0a14:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}
