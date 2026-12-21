/*
 * Rewritten functions of code segment 2d54 (tools/names.txt: "ranges",
 * source file ranges.cpp): the mountain files (*.MTN) that can stand in for
 * the made-up ground. See rewrite_impl.h for how they still work on the
 * simulated machine.
 *
 * A mountain file: 24 bytes of header ("MT" be ef, then the width in
 * columns at +6, +8 and +10 how the picture sits, +12 the number of
 * colours, +16 the sky colour, +18 the ground's colour scheme), the colours
 * (3 bytes each), then each column bottom to top: a word, the number of
 * pixels, then the pixels two to a byte (4 bits each, colours from 0x58).
 *
 * Variables of the game used here (DGROUP offsets):
 *   50d8 no mountain files, 5f54 how many there are (-1: not counted),
 *   5f56 the name last found, 5f04 the names and sizes of the 10 sample
 *   files that are left out, 5fd2 "*.mtn", 5fd8/5fcf "rb",
 *   5110 the screen type (6: VGA, the colours set through 33d2:0a26),
 *   dd4c/dd4e/dd50 the sky colour, eef4 the drawing library's put-pixel.
 * Borland's library: 0110:45a2 fopen, 476b fread, 488e fseek, 4910 ftell,
 * 40d0 fclose, 42fb findfirst, 4332 findnext, 1e97 malloc, 164f free,
 * 5902 strlen, 584d strcpy, 5876 strdup, 58c1 strcmp, 3236 free (far),
 * 1639 operator delete.
 */
#include "rewrite_impl.h"
#include "dg_names.h"

#define SEG 0x2d54

/* the return addresses of one pass of mtn_column (two copies of the code) */
struct col_ips {
	uint16_t nib_loop, rd, px1, px2, gp_loop, gp, sky_loop, sky;
};

/* one column of the picture (DI = 0): its pixels two to a byte from the
 * file, put on the screen from the bottom (y [bp+12]) up, the [bp-12]
 * lowest skipped; then the ground between the picture and the bottom
 * (234a:0c20) and the sky above it (33d2:1519). Returns 1 if the game was
 * handed to the interpreter. */
static int mtn_column(const struct col_ips *ip)
{
	for (;;) {
		(void)alu_sub(rDI, BPW(-8), 0, 2, 0x3f);
		IC(2);
		if (cond(13))
			break;
		IC(1);
		LOOP(ip->nib_loop);
		push16(BPW(-2));
		push16(BPW(-4));
		push16(1);
		push16(1);
		push16(sSS);
		rAX = (uint16_t)(rBP - 19);
		push16(rAX);
		IC(8);
		CALLF(0x0110, 0x476b, ip->rd); /* fread(&b, 1, 1, f) */
		rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
		(void)alu_sub(rDI, BPW(-12), 0, 2, 0x30);
		IC(3);
		if (cond(12))
			goto next;
		rAX = rds8(SSA(rBP - 19));
		rAX = (uint16_t)alu_logic(rAX & 0xf, 2, 0x0);
		SET_BPW(-22, rAX);
		rAX = BPW(-22);
		rAX = (uint16_t)alu_add(rAX, 0x58, 0, 2, 0x0);
		push16(rAX);
		rAX = BPW(0xc);
		rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x0);
		rAX = (uint16_t)alu_add(rAX, BPW(-12), 0, 2, 0x0);
		push16(rAX);
		rAX = BPW(0xa);
		rAX = (uint16_t)alu_add(rAX, BPW(-6), 0, 2, 0x3f);
		push16(rAX);
		IC(15);
		CALLF_PTR(0xeef4, ip->px1);
		rSP = (uint16_t)alu_add(rSP, 6, 0, 2, 0x0);
		rAX = (uint16_t)(rDI + 1);
		(void)alu_sub(rAX, BPW(-8), 0, 2, 0x30);
		IC(4);
		if (cond(13))
			goto next;
		rAX = rds8(SSA(rBP - 19));
		rAX = (uint16_t)alu_shift(26, rAX, 4, 2, 0x0);
		rAX = (uint16_t)alu_logic(rAX & 0xf, 2, 0x0);
		SET_BPW(-22, rAX);
		rAX = BPW(-22);
		rAX = (uint16_t)alu_add(rAX, 0x58, 0, 2, 0x0);
		push16(rAX);
		rAX = BPW(0xc);
		rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x0);
		rAX = (uint16_t)alu_add(rAX, BPW(-12), 0, 2, 0x0);
		rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
		push16(rAX);
		rAX = BPW(0xa);
		rAX = (uint16_t)alu_add(rAX, BPW(-6), 0, 2, 0x3f);
		push16(rAX);
		IC(17);
		CALLF_PTR(0xeef4, ip->px2);
		rSP = (uint16_t)alu_add(rSP, 6, 0, 2, 0x0);
		IC(1);
	next:
		rDI = (uint16_t)alu_add(rDI, 2, 0, 2, 0x0);
		IC(1);
	}
	/* the ground below the picture */
	rAX = BPW(0xc);
	rAX = (uint16_t)alu_sub(rAX, BPW(-8), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(-12), 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rDI = rAX;
	rAX = BPW(0xc);
	rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x0);
	(void)alu_sub(rAX, rDI, 0, 2, 0x30);
	IC(9);
	if (!cond(13)) {
		rDI = BPW(0xc);
		IC(2);
		for (;;) {
			rAX = BPW(0xc);
			rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x0);
			(void)alu_sub(rAX, rDI, 0, 2, 0x38);
			IC(4);
			if (!cond(14))
				break;
			LOOP(ip->gp_loop);
			push16(rDI);
			rAX = BPW(0xa);
			rAX = (uint16_t)alu_add(rAX, BPW(-6), 0, 2, 0x3f);
			push16(rAX);
			IC(5);
			CALLF(0x234a, 0x0c20, ip->gp); /* ground_point */
			rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
			rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
			IC(2);
		}
	}
	IC(1);
	/* the sky above it */
	for (;;) {
		(void)alu_sub(rDI, BPW(0x10), 0, 2, 0x30);
		IC(2);
		if (!cond(13))
			break;
		LOOP(ip->sky_loop);
		push16(rDI);
		rAX = BPW(0xa);
		rAX = (uint16_t)alu_add(rAX, BPW(-6), 0, 2, 0x3f);
		push16(rAX);
		IC(5);
		CALLF(0x33d2, 0x1519, ip->sky); /* sky_point */
		rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
		rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
		IC(2);
	}
	return 0;
}

/* push the file, count, size and address (lea ax) for fread */
static inline void push_read(uint16_t n, uint16_t size, int16_t at)
{
	push16(BPW(-2));
	push16(BPW(-4));
	push16(n);
	push16(size);
	push16(sSS);
	rAX = (uint16_t)(rBP + at);
	push16(rAX);
}

/* 2d54:0004 void mtn_land(Mtn far *m, int left, int bottom, int right,
 * int top): the ground from the mountain file m names, or made-up hills
 * (234a:0b6b, 234a:083f) without one. The picture is cut or stretched to
 * the field: a wider field reads it again from the far end backwards. */
int rw_mtn_land(void)
{
	static const struct col_ips first = { 0x02fa, 0x030e, 0x033c, 0x0371, 0x039a, 0x03a7, 0x03b7, 0x03c4 };
	static const struct col_ips again = { 0x0464, 0x0478, 0x04a6, 0x04db, 0x0504, 0x0511, 0x0521, 0x052e };

	enter(0x44);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0015);
	SET_BPW(-12, 0);
	SET_BPW(-14, 0);
	SET_BPW(-16, 0);
	SET_BPW(-18, 0);
	(void)alu_sub(DGW(0x50d8), 0, 0, 2, 0x8);
	IC(6);
	if (cond(5))
		goto no_file;
	les_bx(6);
	rAX = ESW(0xa);
	rAX = (uint16_t)alu_logic(rAX | ESW(0xc), 2, 0x3f);
	IC(4);
	if (cond(4))
		goto no_file;
	push16(sDS);
	push16(0x5fcf);
	les_bx(6);
	push16(ESW(0xc));
	push16(ESW(0xa));
	IC(6);
	CALLF(0x0110, 0x45a2, 0x0051); /* fopen(name, "rb") */
	rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x0);
	SET_BPW(-2, rDX);
	SET_BPW(-4, rAX);
	IC(4);
	goto opened;
no_file:
	SET_BPW(-2, 0);
	SET_BPW(-4, 0);
	IC(2);
opened:
	rAX = BPW(-4);
	rAX = (uint16_t)alu_logic(rAX | BPW(-2), 2, 0x3f);
	IC(3);
	if (!cond(5)) {
		/* no file: rolling hills */
		push16(sSS);
		rAX = (uint16_t)(rBP - 68);
		push16(rAX);
		IC(4);
		CALLF(0x234a, 0x0b6b, 0x0078); /* rolling_new */
		rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x3f);
		push16(BPW(0x10));
		push16(BPW(0xe));
		push16(BPW(0xc));
		push16(BPW(0xa));
		push16(sSS);
		rAX = (uint16_t)(rBP - 68);
		push16(rAX);
		IC(9);
		CALLF(0x234a, 0x083f, 0x0091); /* land_make */
		rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
		IC(2);
		goto out;
	}

	push_read(1, 0x18, -52);
	IC(8);
	CALLF(0x0110, 0x476b, 0x00ab); /* the header */
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rAX = BPW(0xc);
	rAX = (uint16_t)alu_sub(rAX, BPW(0x10), 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	SET_BPW(-10, rAX); /* the field's height */
	rAX = BPW(0xe);
	rAX = (uint16_t)alu_sub(rAX, BPW(0xa), 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	(void)alu_sub(rAX, BPW(-46), 0, 2, 0x3f);
	IC(10);
	if (!cond(14)) {
		/* the field is wider than the picture: keep where each column starts */
		rAX = BPW(-46);
		rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x3f);
		push16(rAX);
		IC(4);
		CALLF(0x0110, 0x1e97, 0x00d0); /* malloc */
		rCX = pop16();
		SET_BPW(-16, rDX);
		SET_BPW(-18, rAX);
		IC(4);
	} else {
		/* narrower: skip a random number of columns at the left */
		IC(1);
		CALLF(0x2d09, 0x00f7, 0x00de); /* a random fraction on the FPU */
		rAX = BPW(0xe);
		rAX = (uint16_t)alu_sub(rAX, BPW(0xa), 0, 2, 0x0);
		rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
		rDX = BPW(-46);
		rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x1);
		rDX = (uint16_t)alu_dec(rDX, 2, 0x3e);
		SET_BPW(-24, rDX);
		fpu_load_i16(SSA(rBP - 24)); /* fild word [bp-24] */
		(void)fpu_reg_insn(6, 0xc9); /* fmulp st(1), st */
		IC(10);
		CALLF(0x0110, 0x14df, 0x00fa); /* ftol */
		SET_BPW(-14, rAX);
		IC(1);
	}
	/* how far the picture is lifted ([bp-12]): a taller picture than 4/5 of
	 * the field is cut at the bottom */
	rAX = BPW(-10);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	rBX = 5;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) {
		IC(4);
		BAIL_RW(0x0107);
	}
	(void)alu_sub(rAX, BPW(-42), 0, 2, 0x3f);
	IC(7);
	if (!cond(13)) {
		rAX = BPW(-10);
		rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
		rBX = 5;
		rDX = (rAX & 0x8000) ? 0xFFFF : 0;
		if (unlikely(alu_div(1, rBX, 2))) {
			IC(4);
			BAIL_RW(0x0118);
		}
		rDX = BPW(-42);
		rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x0);
		SET_BPW(-12, rDX);
		rAX = BPW(-12);
		(void)alu_sub(rAX, BPW(-44), 0, 2, 0x38);
		IC(11);
		if (!cond(14)) {
			rAX = BPW(-44);
			SET_BPW(-12, rAX);
			rAX = BPW(-10);
			rAX = (uint16_t)alu_imul(rAX, 0x5f, 2, 0x0);
			rBX = 0x64;
			rDX = (rAX & 0x8000) ? 0xFFFF : 0;
			if (unlikely(alu_div(1, rBX, 2))) {
				IC(6);
				BAIL_RW(0x013a);
			}
			rDX = BPW(-42);
			rDX = (uint16_t)alu_sub(rDX, BPW(-12), 0, 2, 0x0);
			(void)alu_sub(rAX, rDX, 0, 2, 0x30);
			IC(11);
			if (!cond(13)) {
				rAX = BPW(-10);
				rAX = (uint16_t)alu_imul(rAX, 0x5f, 2, 0x0);
				rBX = 0x64;
				rDX = (rAX & 0x8000) ? 0xFFFF : 0;
				if (unlikely(alu_div(1, rBX, 2))) {
					IC(4);
					BAIL_RW(0x0150);
				}
				rDX = BPW(-42);
				rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x0);
				SET_BPW(-12, rDX);
				IC(8);
			}
		}
		/* an even number of rows (two pixels to a byte) */
		(void)alu_logic(rds8(SSA(rBP - 12)) & 1, 1, 0x3f);
		IC(2);
		if (!cond(4)) {
			SET_BPW(-12, alu_inc(BPW(-12), 2, 0x3e));
			IC(1);
		}
	}
	push16(BPW(-34));
	IC(2);
	CALLF(0x234a, 0x0bcb, 0x016b); /* ground_colours */
	rCX = pop16();
	SET_BPW(-6, 0);
	IC(3);
	/* the colours */
	for (;;) {
		rAX = BPW(-6);
		(void)alu_sub(rAX, BPW(-40), 0, 2, 0x3f);
		IC(3);
		if (cond(13))
			break;
		IC(1);
		LOOP(0x0174);
		push_read(1, 3, -28);
		IC(8);
		CALLF(0x0110, 0x476b, 0x0188);
		rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
		rAX = BPW(-6);
		(void)alu_sub(rAX, BPW(-36), 0, 2, 0x8);
		IC(4);
		if (!cond(5)) {
			/* the sky's colour */
			rAX = rds8(SSA(rBP - 28));
			rAX = (uint16_t)alu_shift(26, rAX, 2, 2, 0x0);
			SET_DGW(0xdd4c, rAX);
			rAX = rds8(SSA(rBP - 27));
			rAX = (uint16_t)alu_shift(26, rAX, 2, 2, 0x0);
			SET_DGW(0xdd4e, rAX);
			rAX = rds8(SSA(rBP - 26));
			rAX = (uint16_t)alu_shift(26, rAX, 2, 2, 0x0);
			SET_DGW(0xdd50, rAX);
			IC(12);
		}
		(void)alu_sub(DGW(DG_CFG_SKY), 6, 0, 2, 0x8);
		IC(2);
		if (!cond(5)) {
			push16(0);
			rAX = rds8(SSA(rBP - 26));
			rAX = (uint16_t)alu_shift(26, rAX, 3, 2, 0x0);
			push16(rAX);
			rAX = rds8(SSA(rBP - 27));
			rAX = (uint16_t)alu_shift(26, rAX, 3, 2, 0x0);
			push16(rAX);
			rAX = rds8(SSA(rBP - 28));
			rAX = (uint16_t)alu_shift(26, rAX, 3, 2, 0x0);
			push16(rAX);
			rAX = BPW(-6);
			rAX = (uint16_t)alu_add(rAX, 0x58, 0, 2, 0x3f);
			push16(rAX);
			IC(17);
			CALLF(0x33d2, 0x0a26, 0x01e4);
			rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
			IC(2);
		} else {
			rAX = rds8(SSA(rBP - 26));
			rAX = (uint16_t)alu_shift(26, rAX, 2, 2, 0x0);
			push16(rAX);
			rAX = rds8(SSA(rBP - 27));
			rAX = (uint16_t)alu_shift(26, rAX, 2, 2, 0x0);
			push16(rAX);
			rAX = rds8(SSA(rBP - 28));
			rAX = (uint16_t)alu_shift(26, rAX, 2, 2, 0x0);
			push16(rAX);
			rAX = BPW(-6);
			rAX = (uint16_t)alu_add(rAX, 0x58, 0, 2, 0x3f);
			push16(rAX);
			IC(16);
			CALLF(0x467b, 0x0005, 0x0210); /* set a palette colour */
			rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x0);
			IC(1);
		}
		SET_BPW(-6, alu_inc(BPW(-6), 2, 0x0));
		IC(1);
	}
	(void)alu_sub(DGW(DG_CFG_SKY), 6, 0, 2, 0x3f);
	IC(2);
	if (!cond(5)) {
		push16(0);
		rAX = DGW(0xdd50);
		rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
		push16(rAX);
		rAX = DGW(0xdd4e);
		rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
		push16(rAX);
		rAX = DGW(0xdd4c);
		rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x3f);
		push16(rAX);
		push16(0x50);
		IC(12);
		CALLF(0x33d2, 0x0a26, 0x0243);
		rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
		IC(2);
	} else {
		push16(DGW(0xdd50));
		push16(DGW(0xdd4e));
		push16(DGW(0xdd4c));
		push16(0x50);
		IC(5);
		CALLF(0x467b, 0x0005, 0x025b);
		rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x0);
		IC(1);
	}
	/* skip the columns left out */
	(void)alu_sub(BPW(-14), 0, 0, 2, 0x8);
	IC(2);
	if (!cond(4)) {
		SET_BPW(-6, 0);
		IC(2);
		for (;;) {
			rAX = BPW(-6);
			(void)alu_sub(rAX, BPW(-14), 0, 2, 0x3f);
			IC(3);
			if (!cond(12))
				break;
			LOOP(0x026b);
			push_read(1, 2, -8);
			IC(8);
			CALLF(0x0110, 0x476b, 0x027f);
			rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
			push16(1);
			rAX = BPW(-8);
			rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
			rDX = (rAX & 0x8000) ? 0xFFFF : 0;
			rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
			rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x3f);
			rDX = (rAX & 0x8000) ? 0xFFFF : 0;
			push16(rDX);
			push16(rAX);
			push16(BPW(-2));
			push16(BPW(-4));
			IC(13);
			CALLF(0x0110, 0x488e, 0x029b); /* fseek(f, (n + 1) / 2, SEEK_CUR) */
			rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
			SET_BPW(-6, alu_inc(BPW(-6), 2, 0x0));
			IC(2);
		}
		rAX = BPW(-14);
		SET_BPW(-46, alu_sub(BPW(-46), rAX, 0, 2, 0x0));
		IC(2);
	}
	SET_BPW(-6, 0);
	IC(2);
	/* the columns, left to right */
	for (;;) {
		rAX = BPW(-6);
		(void)alu_sub(rAX, BPW(-46), 0, 2, 0x30);
		IC(3);
		if (cond(13))
			break;
		rAX = BPW(0xa);
		rAX = (uint16_t)alu_add(rAX, BPW(-6), 0, 2, 0x0);
		(void)alu_sub(rAX, BPW(0xe), 0, 2, 0x38);
		IC(4);
		if (cond(15))
			break;
		IC(1);
		LOOP(0x02b7);
		rAX = BPW(-18);
		rAX = (uint16_t)alu_logic(rAX | BPW(-16), 2, 0x3f);
		IC(3);
		if (!cond(4)) {
			push16(BPW(-2));
			push16(BPW(-4));
			IC(3);
			CALLF(0x0110, 0x4910, 0x02ca); /* ftell */
			rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
			rBX = BPW(-6);
			rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
			{
				uint32_t a = SSA(rBP - 18);
				rSI = rd16(a);
				sES = rd16(a + 2);
			}
			rSI = (uint16_t)alu_add(rSI, rBX, 0, 2, 0x3f);
			wr16(LIN(sES, (uint16_t)(rSI + 2)), rDX);
			wr16(LIN(sES, rSI), rAX);
			IC(7);
		}
		push_read(1, 2, -8);
		IC(8);
		CALLF(0x0110, 0x476b, 0x02f3);
		rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
		rDI = (uint16_t)alu_logic(0, 2, 0x0);
		IC(3);
		if (mtn_column(&first))
			return 1;
		SET_BPW(-6, alu_inc(BPW(-6), 2, 0x0));
		IC(1);
	}
	rAX = BPW(-18);
	rAX = (uint16_t)alu_logic(rAX | BPW(-16), 2, 0x3f);
	IC(3);
	if (!cond(5)) {
		IC(1);
		goto close;
	}
	/* the rest of a wider field: back and forth over the picture */
	rAX = BPW(-46);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rSI = rAX;
	SET_BPW(-26, 0xffff);
	IC(5);
	for (;;) {
		rAX = BPW(0xa);
		rAX = (uint16_t)alu_add(rAX, BPW(-6), 0, 2, 0x0);
		(void)alu_sub(rAX, BPW(0xe), 0, 2, 0x3f);
		IC(4);
		if (cond(15))
			break;
		IC(1);
		LOOP(0x03ff);
		rSI = (uint16_t)alu_add(rSI, BPW(-26), 0, 2, 0x0);
		(void)alu_sub(BPW(-26), 0, 0, 2, 0x38);
		IC(3);
		if (!cond(14)) {
			(void)alu_sub(rSI, BPW(-46), 0, 2, 0x30);
			IC(2);
			if (!cond(12)) {
				rAX = BPW(-46);
				rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x0);
				rSI = rAX;
				SET_BPW(-26, 0xffff);
				IC(4);
			}
			IC(1);
		} else {
			rSI = (uint16_t)alu_logic(rSI, 2, 0x30);
			IC(2);
			if (!cond(13)) {
				rSI = 1;
				SET_BPW(-26, 1);
				IC(2);
			}
		}
		push16(0);
		rAX = rSI;
		rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
		les_bx(-18);
		rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
		push16(ESW(2));
		push16(ESW(0));
		push16(BPW(-2));
		push16(BPW(-4));
		IC(10);
		CALLF(0x0110, 0x488e, 0x0446); /* fseek(f, start[si], SEEK_SET) */
		rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
		push_read(1, 2, -8);
		IC(9);
		CALLF(0x0110, 0x476b, 0x045d);
		rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
		rDI = (uint16_t)alu_logic(0, 2, 0x0);
		IC(3);
		if (mtn_column(&again))
			return 1;
		SET_BPW(-6, alu_inc(BPW(-6), 2, 0x0));
		IC(1);
	}
	push16(BPW(-16));
	push16(BPW(-18));
	IC(3);
	CALLF(0x0110, 0x164f, 0x0553); /* free */
	rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x3f);
	IC(1);
close:
	push16(BPW(-2));
	push16(BPW(-4));
	IC(3);
	CALLF(0x0110, 0x40d0, 0x0561); /* fclose */
	rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x3f);
	IC(2);
out:
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 2d54:056a void mtn_set_name(Mtn far *m, const char far *name): a copy of
 * name in place of m's name */
int rw_mtn_set_name(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0578);
	les_bx(6);
	push16(ESW(0xc));
	push16(ESW(0xa));
	IC(4);
	CALLF(0x0110, 0x164f, 0x0588); /* free */
	rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x3f);
	push16(BPW(0xc));
	push16(BPW(0xa));
	IC(4);
	CALLF(0x0110, 0x5902, 0x0596); /* strlen */
	rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x1);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	push16(rAX);
	IC(4);
	CALLF(0x0110, 0x1e97, 0x05a0); /* malloc */
	rCX = pop16();
	les_bx(6);
	SET_ESW(0xc, rDX);
	SET_ESW(0xa, rAX);
	les_bx(6);
	rAX = ESW(0xa);
	rAX = (uint16_t)alu_logic(rAX | ESW(0xc), 2, 0x3f);
	IC(8);
	if (!cond(4)) {
		push16(BPW(0xc));
		push16(BPW(0xa));
		les_bx(6);
		push16(ESW(0xc));
		push16(ESW(0xa));
		IC(6);
		CALLF(0x0110, 0x584d, 0x05cf); /* strcpy */
		rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x3f);
		IC(1);
	}
	rBP = pop16();
	IC(2);
	return retf();
}

/* 2d54:05d6 void mtn_pick(Mtn far *m): one of the mountain files at random */
int rw_mtn_pick(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x05e4);
	(void)alu_sub(DGW(0x5f54), 0, 0, 2, 0x3f);
	IC(2);
	if (!cond(13)) {
		push16(0xffff);
		IC(4);
		CALL_OWN(0x0676, 0x05f2); /* find_mtn_file(-1): count them */
		rCX = pop16();
		IC(1);
	}
	(void)alu_sub(DGW(0x5f54), 0, 0, 2, 0x3f);
	IC(2);
	push16(DGW(0x5f54));
	IC(2);
	CALLF(0x2d09, 0x048b, 0x0603); /* random */
	rCX = pop16();
	push16(rAX);
	IC(5);
	CALL_OWN(0x0676, 0x060a); /* find_mtn_file */
	rCX = pop16();
	push16(rDX);
	push16(rAX);
	push16(BPW(8));
	push16(BPW(6));
	IC(7);
	CALL_OWN(0x056a, 0x0617); /* mtn_set_name */
	rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 2d54:061e void mtn_destroy(Mtn far *m, int flags): the destructor */
int rw_mtn_destroy(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	rSI = BPW(0xa);
	STACK_CHECK(6, 0x0630);
	{ /* the count of live objects, a long at ss:0010 */
		uint32_t a = SSA(0x10);
		wrs16(a, alu_sub(rds16(a), 1, 0, 2, 0x1));
		a = SSA(0x12);
		wrs16(a, alu_sub(rds16(a), 0, cpu.cf, 2, 0x0));
	}
	rAX = BPW(6);
	rAX = (uint16_t)alu_logic(rAX | BPW(8), 2, 0x3f);
	IC(5);
	if (!cond(4)) {
		les_bx(6);
		SET_ESW(0, 0x5078); /* its class */
		les_bx(6);
		push16(ESW(0xc));
		push16(ESW(0xa));
		IC(6);
		CALLF(0x0110, 0x164f, 0x065c); /* free the name */
		rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
		(void)alu_logic(rSI & 1, 2, 0x3f);
		IC(3);
		if (!cond(4)) {
			push16(BPW(8));
			push16(BPW(6));
			IC(3);
			CALLF(0x0110, 0x1639, 0x0670); /* delete */
			rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x3f);
			IC(1);
		}
	}
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 2d54:0676 char far *find_mtn_file(int n): the name of the n-th mountain
 * file in the game's folder (the 10 samples left out), or with n = -1 the
 * count of them into [5f54] */
int rw_find_mtn_file(void)
{
	enter(0x4a);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0687);
	SET_BPW(-2, 0);
	push16(0);
	push16(sSS);
	rAX = (uint16_t)(rBP - 50);
	push16(rAX);
	push16(sDS);
	push16(0x5fd2);
	IC(8);
	CALLF(0x0110, 0x42fb, 0x069c); /* findfirst("*.mtn") */
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	IC(2);
	goto found;

next:
	push16(sSS);
	rAX = (uint16_t)(rBP - 50);
	push16(rAX);
	IC(4);
	CALLF(0x0110, 0x4332, 0x079b); /* findnext */
	rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
	IC(1);
found:
	rDI = rAX;
	IC(1);
check:
	rDI = (uint16_t)alu_logic(rDI, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto none_left;
	IC(1);
	LOOP(0x06a2);
	push16(sDS);
	push16(0x5fd8);
	push16(sSS);
	rAX = (uint16_t)(rBP - 20);
	push16(rAX);
	IC(6);
	CALLF(0x0110, 0x45a2, 0x06b0); /* fopen(its name, "rb") */
	rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x0);
	SET_BPW(-4, rDX);
	SET_BPW(-6, rAX);
	rAX = BPW(-6);
	rAX = (uint16_t)alu_logic(rAX | BPW(-4), 2, 0x3f);
	IC(6);
	if (!cond(5)) {
		IC(1);
		goto check;
	}
	push16(BPW(-4));
	push16(BPW(-6));
	push16(1);
	push16(0x18);
	push16(sSS);
	rAX = (uint16_t)(rBP - 74);
	push16(rAX);
	IC(8);
	CALLF(0x0110, 0x476b, 0x06d8); /* its header */
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	rDI = rAX;
	push16(BPW(-4));
	push16(BPW(-6));
	IC(5);
	CALLF(0x0110, 0x40d0, 0x06e8); /* fclose */
	rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
	rSI = (uint16_t)alu_logic(0, 2, 0x0);
	IC(3);
	/* one of the samples (same name and size)? */
	for (;;) {
		(void)alu_sub(rSI, 0xa, 0, 2, 0x30);
		IC(2);
		if (!cond(12))
			break;
		LOOP(0x06ef);
		push16(sSS);
		rAX = (uint16_t)(rBP - 20);
		push16(rAX);
		rBX = rSI;
		rBX = (uint16_t)alu_shift(23, rBX, 3, 2, 0x3f);
		push16(rd16(DSA(rBX + 0x5f06)));
		push16(rd16(DSA(rBX + 0x5f04)));
		IC(8);
		CALLF(0x0110, 0x58c1, 0x0706); /* strcmp */
		rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x0);
		rAX = (uint16_t)alu_logic(rAX, 2, 0x8);
		IC(3);
		if (!cond(5)) {
			rBX = rSI;
			rBX = (uint16_t)alu_shift(23, rBX, 3, 2, 0x0);
			rDX = rd16(DSA(rBX + 0x5f0a));
			rAX = rd16(DSA(rBX + 0x5f08));
			(void)alu_sub(rDX, BPW(-22), 0, 2, 0x8);
			IC(6);
			if (!cond(5)) {
				(void)alu_sub(rAX, BPW(-24), 0, 2, 0x8);
				IC(2);
				if (!cond(5)) {
					IC(1);
					break;
				}
			}
		}
		rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
		IC(1);
	}
	(void)alu_sub(rSI, 0xa, 0, 2, 0x30);
	IC(2);
	if (!cond(12)) {
		rDI = (uint16_t)alu_logic(0, 2, 0x0); /* a sample: not counted */
		IC(1);
	}
	/* a whole header that starts "MT" be ef */
	(void)alu_sub(rDI, 1, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto next;
	{
		static const uint8_t magic[4] = { 0x4d, 0x54, 0xbe, 0xef };
		int k;
		for (k = 0; k < 4; k++) {
			(void)alu_sub(rds8(SSA(rBP - 74 + k)), magic[k], 0, 1, 0x3f);
			IC(2);
			if (cond(5))
				goto next;
		}
	}
	rAX = BPW(6);
	(void)alu_sub(rAX, BPW(-2), 0, 2, 0x9);
	IC(3);
	if (cond(5)) {
		SET_BPW(-2, alu_inc(BPW(-2), 2, 0x3e));
		IC(1);
		goto next;
	}
	/* the n-th: keep a copy of its name */
	rAX = DGW(0x5f56);
	rAX = (uint16_t)alu_logic(rAX | DGW(0x5f58), 2, 0x3f);
	IC(3);
	if (!cond(4)) {
		push16(DGW(0x5f58));
		push16(DGW(0x5f56));
		IC(3);
		CALLF(0x0110, 0x3236, 0x076e); /* free */
		rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x3f);
		IC(1);
	}
	push16(sSS);
	rAX = (uint16_t)(rBP - 20);
	push16(rAX);
	IC(4);
	CALLF(0x0110, 0x5876, 0x077b); /* strdup */
	rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x3f);
	SET_DGW(0x5f58, rDX);
	SET_DGW(0x5f56, rAX);
	rDX = DGW(0x5f58);
	rAX = DGW(0x5f56);
	IC(6);
	goto out;

none_left:
	(void)alu_sub(BPW(6), 0, 0, 2, 0x3f);
	IC(2);
	if (!cond(12)) {
		/* there is no n-th file: the game's own error */
		push16(sDS);
		push16(0x5fe6);
		push16(0);
		push16(0xfa);
		push16(sDS);
		push16(0x5fdb);
		IC(7);
		CALLF(0x1e1b, 0x0108, 0x07bf); /* firewall_exception_at */
		rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
		push16(DGW(0x5f54));
		push16(sDS);
		push16(0x6000);
		IC(5);
	} else {
		rAX = BPW(-2);
		SET_DGW(0x5f54, rAX); /* the count */
		push16(DGW(0x5f54));
		push16(sDS);
		push16(0x6011);
		IC(5);
	}
	IC(1);
	CALLF(0x3f70, 0x000d, 0x07df); /* debug_open: a line in the debug log */
	rSP = (uint16_t)alu_add(rSP, 6, 0, 2, 0x0);
	rDX = (uint16_t)alu_logic(0, 2, 0x0);
	rAX = (uint16_t)alu_logic(0, 2, 0x3f);
	IC(4);
out:
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 2d54:07ec int mtn_count(void): how many mountain files there are */
int rw_mtn_count(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x07fa);
	(void)alu_sub(DGW(0x5f54), 0, 0, 2, 0x3f);
	IC(2);
	if (!cond(13)) {
		push16(0xffff);
		IC(3);
		CALL_OWN(0x0676, 0x0807); /* find_mtn_file(-1) */
		rCX = pop16();
		IC(1);
	}
	rAX = DGW(0x5f54);
	rBP = pop16();
	IC(3);
	return retf();
}
