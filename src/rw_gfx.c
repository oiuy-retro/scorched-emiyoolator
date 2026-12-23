/*
 * Rewritten functions of the graphics library (4925 reading pixels, 49e8
 * points, 4acb the colour, 3f8e the drawing switch) and of the keyboard
 * code (22f6). See rewrite_impl.h for how they still work on the simulated
 * machine.
 *
 * The library picks the code for the screen mode from a table in its code
 * segment, indexed by the mode times 2 (DGROUP 99ee). Each rewrite here
 * does the modes the port uses itself, the 640x480 and bigger VESA modes
 * and the 320x240 "mode X", including the native routines of hal.c that
 * take their place on desktop builds; any other mode goes on to the
 * translated code, as the original's jump does.
 *
 * Variables of the library used here (DGROUP offsets):
 *   9a48 the screen's segment, b964 the bytes to a row, 9ff0 the bank of
 *   the window, 9fd4/9fdc the bank switch for reading and for writing (far
 *   pointers), 9a06/9a08/9a0a/9a0c the clip box (left, right, top,
 *   bottom), 99c9/99ca/99cc the colour.
 */
#include "rewrite_impl.h"
#include "dg_names.h"
#include "hal.h"
#include "game.h"

/* 4925:0007 int getpixel(int x, int y): the colour at (x, y) */
int rw_getpixel(void)
{
	uint16_t t;
	int c;
	if (unlikely(hal_on) && hal_run(HAL_big_getpixel))
		return 1;
	/* stage 28: the C function, where the port draws natively */
	if ((c = game_getpixel((int16_t)rds16(SSA((uint16_t)(rSP + 4))), (int16_t)rds16(SSA((uint16_t)(rSP + 6))))) >= 0) {
		rAX = (uint16_t)c;
		GAME_DX();
		game_frame_stack((uint16_t)(rSP + 4));
		return retf();
	}
	push16(rBP);
	rBP = rSP;
	rDX = BPW(6);
	rAX = BPW(8);
	sES = DGW(DG_FG_VSEG);
	rBX = DGW(0x99ee);
	IC(7);
	t = rd16(LIN(sCS, (uint16_t)(rBX + 0x1bb)));
	if (t == 0x0145) {
		/* mode X: four planes, plane x & 3 at x / 4 */
		if (!(unlikely(hal_on) && hal_run(HAL_getpixel_x))) {
			rBX = rDX;
			rCX = rDX;
			rDX = DGW(DG_FG_PITCH);
			alu_mul1(0, rDX, 2, 0x0);
			rBX = (uint16_t)alu_shift(24, rBX, 1, 2, 0x0);
			rBX = (uint16_t)alu_shift(24, rBX, 1, 2, 0x0);
			rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
			rAH = rCL;
			rAH = (uint8_t)alu_logic((uint32_t)rAH & 3u, 1, 0x0);
			rAL = 4;
			rDX = 0x3ce;
			IC(11);
			port_out(rDX, rAX, 2); /* the plane to read */
			rAL = rd8(LIN(sES, rBX));
			IC(3);
		}
		if (unlikely(hal_checking))
			hal_check_done(HAL_getpixel_x);
	} else if (t == 0x0182) {
		/* VESA: y * row + x in 64 KB banks */
		if (!(unlikely(hal_on) && hal_run(HAL_getpixel_v))) {
			rBX = rDX;
			rDX = DGW(DG_FG_PITCH);
			alu_mul1(0, rDX, 2, 0x0);
			rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x1);
			rDL = (uint8_t)alu_add(rDL, rd8(DSA(0x9ff0)), cpu.cf, 1, 0x3f);
			IC(6);
			CALLF_PTR(DG_FG_RBANK, 0x0194); /* the bank */
			rAL = rd8(LIN(sES, rBX));
			IC(2);
		}
		if (unlikely(hal_checking))
			hal_check_done(HAL_getpixel_v);
	} else {
		return jump_any(0x4925, t);
	}
	rAH = (uint8_t)alu_logic((uint32_t)rAH ^ (uint32_t)rAH, 1, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 49e8:000d int point(int x, int y): a point at (x, y) in the colour
 * (99c9) if it is inside the clip box; returns 0 */
int rw_point(void)
{
	uint16_t t;
	if (game_point((int16_t)rds16(SSA((uint16_t)(rSP + 4))), (int16_t)rds16(SSA((uint16_t)(rSP + 6)))) == 0) {
		rAX = 0;
		game_frame_stack((uint16_t)(rSP + 4));
		GAME_DX();
		return retf();
	}
	push16(rBP);
	rBP = rSP;
	rAX = BPW(6);
	(void)alu_sub(rAX, DGW(0x9a06), 0, 2, 0x30);
	IC(5);
	if (cond(12))
		goto clipped;
	(void)alu_sub(rAX, DGW(0x9a08), 0, 2, 0x38);
	IC(2);
	if (cond(15))
		goto clipped;
	rDX = rAX;
	rAX = BPW(8);
	(void)alu_sub(rAX, DGW(0x9a0a), 0, 2, 0x30);
	IC(4);
	if (cond(12))
		goto clipped;
	(void)alu_sub(rAX, DGW(0x9a0c), 0, 2, 0x3f);
	IC(2);
	if (cond(15))
		goto clipped;
	sES = DGW(DG_FG_VSEG);
	rBX = DGW(0x99ee);
	IC(3);
	t = rd16(LIN(sCS, (uint16_t)(rBX + 0x1f5)));
	if (t == 0x0177) {
		/* mode X */
		if (!(unlikely(hal_on) && hal_run(HAL_point_x))) {
			rBX = rDX;
			rCX = rDX;
			alu_mul1(0, DGW(DG_FG_PITCH), 2, 0x0);
			rBX = (uint16_t)alu_shift(24, rBX, 1, 2, 0x0);
			rBX = (uint16_t)alu_shift(24, rBX, 1, 2, 0x0);
			rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
			rDX = 0x3c4;
			rAL = 2;
			rCL = (uint8_t)alu_logic((uint32_t)rCL & 3u, 1, 0x0);
			rAH = 1;
			{
				uint32_t n = (uint32_t)rCL & 0x1f;
				if (n)
					rAH = (uint8_t)alu_shift(23, rAH, n, 1, 0x0);
			}
			IC(11);
			port_out(rDX, rAX, 2); /* the plane to write */
			rAL = rd8(DSA(DG_FG_COLOR));
			wr8(LIN(sES, rBX), rAL);
			IC(4);
		}
		if (unlikely(hal_checking))
			hal_check_done(HAL_point_x);
	} else if (t == 0x01b6) {
		/* VESA */
		if (!(unlikely(hal_on) && hal_run(HAL_point_v))) {
			rBX = rDX;
			rDX = DGW(DG_FG_PITCH);
			alu_mul1(0, rDX, 2, 0x0);
			rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x1);
			rDL = (uint8_t)alu_add(rDL, rd8(DSA(0x9ff0)), cpu.cf, 1, 0x3f);
			IC(6);
			CALLF_PTR(DG_FG_WBANK, 0x01c8); /* the bank */
			rAL = rd8(DSA(DG_FG_COLOR));
			wr8(LIN(sES, rBX), rAL);
			IC(3);
		}
		if (unlikely(hal_checking))
			hal_check_done(HAL_point_v);
	} else {
		return jump_any(0x49e8, t);
	}
	goto done;
clipped:
	IC(1);
done:
	rAX = (uint16_t)alu_logic((uint32_t)rAX ^ (uint32_t)rAX, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 4acb:0009 int set_colour(int colour): the colour for points and lines
 * (in the 256-colour modes the byte in 99c9 and 99cc and twice in 99ca);
 * returns 0 */
int rw_set_colour_fg(void)
{
	uint16_t t;
	if (game_set_colour(rds16(SSA((uint16_t)(rSP + 4)))) == 0) {
		rAX = 0;
		game_frame_stack((uint16_t)(rSP + 4));
		return retf();
	}
	push16(rBP);
	rBP = rSP;
	rAX = BPW(6);
	rBX = DGW(0x99ee);
	IC(5);
	t = rd16(LIN(sCS, (uint16_t)(rBX + 0xd9)));
	if (t != 0x00c8)
		return jump_any(0x4acb, t);
	wr8(DSA(0x99cc), rAL);
	wr8(DSA(DG_FG_COLOR), rAL);
	rAH = rAL;
	SET_DGW(DG_FG_COLORW, rAX);
	IC(5);
	rAX = (uint16_t)alu_logic((uint32_t)rAX ^ (uint32_t)rAX, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 3f8e:0217 void draw_point(int x, int y, int colour): the game's point:
 * the colour, then the point */
int rw_draw_point(void)
{
	if (unlikely(hal_on) && hal_run(HAL_big_point))
		return 1;
	/* stage 28: the C functions, where the port draws natively */
	if (game_draw_point((int16_t)rds16(SSA((uint16_t)(rSP + 4))), (int16_t)rds16(SSA((uint16_t)(rSP + 6))),
	                    rds16(SSA((uint16_t)(rSP + 8)))) == 0) {
		rAX = 0;
		game_draw_point_stack((uint16_t)(rSP + 4));
		GAME_DX();
		return retf();
	}
	push16(rBP);
	rBP = rSP;
	push16(BPW(0xa));
	IC(4);
	CALLF(0x4acb, 0x0009, 0x0222); /* set_colour */
	rCX = pop16();
	push16(BPW(8));
	push16(BPW(6));
	IC(4);
	CALLF(0x49e8, 0x000d, 0x022e); /* point */
	rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 22f6:0220 int key_check(void): the key waiting, if any (0x80 for none),
 * as the game asks for it many times a frame. With the game's own key
 * handler off (502e 0) it takes the BIOS's key buffer (kbhit, getch, an
 * extended key as 0x100 + its code), mapped by 476a:0003; otherwise, by
 * the input setting (5030), the last key the handler saw (d0b8, below
 * 0x80 while held) or 22f6:00da. A routine of the game's (far pointer
 * d0b4) may change what is returned; [bp-4] holds the key state from
 * d0b2 for it. */
int rw_key_check(void)
{
	enter(4);
	push16(rSI);
	STACK_CHECK(4, 0x0230);
	rAX = DGW(DG_KEY_BUF_HEAD);
	SET_BPW(-4, rAX);
	(void)alu_sub(DGW(DG_CFG_BIOS_KEYBOARD), 0, 0, 2, 0x3f);
	IC(4);
	if (!cond(4)) {
		IC(1);
		CALLF(0x0110, 0x9c93, 0x0242); /* kbhit */
		rAX = (uint16_t)alu_logic((uint32_t)rAX | (uint32_t)rAX, 2, 0x3f);
		IC(2);
		if (!cond(5)) {
			IC(1);
			goto none;
		}
		IC(1);
		CALLF(0x0110, 0x9b57, 0x024d); /* getch */
		rSI = rAX;
		rSI = (uint16_t)alu_logic((uint32_t)rSI | (uint32_t)rSI, 2, 0x3f);
		IC(3);
		if (!cond(5)) {
			IC(1);
			CALLF(0x0110, 0x9b57, 0x0258); /* the extended key */
			rAX = (uint16_t)alu_add(rAX, 0x100, 0, 2, 0x3f);
			rSI = rAX;
			IC(2);
		}
		push16(rSI);
		IC(2);
		CALLF(0x476a, 0x0003, 0x0263);
		rCX = pop16();
		SET_BPW(-2, rAX);
		(void)alu_sub(BPW(-2), 0, 0, 2, 0x3f);
		IC(4);
		if (!cond(5)) {
			IC(1);
			goto none;
		}
		IC(1);
		goto have;
	}
	rAX = DGW(0x5030);
	rAX = (uint16_t)alu_logic((uint32_t)rAX | (uint32_t)rAX, 2, 0x8);
	IC(3);
	if (!cond(4)) {
		(void)alu_sub(rAX, 1, 0, 2, 0x3f);
		IC(2);
		if (cond(4)) {
			push16(sSS);
			rAX = (uint16_t)(rBP - 4);
			push16(rAX);
			push16(sSS);
			rAX = (uint16_t)(rBP - 2);
			push16(rAX);
			IC(8);
			CALL_OWN(0x00da, 0x02a2);
			rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x0);
			rAX = (uint16_t)alu_logic((uint32_t)rAX | (uint32_t)rAX, 2, 0x3f);
			IC(3);
			if (!cond(5))
				goto none;
			IC(1);
			goto have;
		}
		(void)alu_sub(rAX, 2, 0, 2, 0x8);
		IC(2);
		if (!cond(4)) {
			IC(1);
			goto have;
		}
	}
	/* the last key the handler saw */
	rAX = DGW(0xd0b8);
	SET_BPW(-2, rAX);
	(void)alu_sub(BPW(-2), 0x7f, 0, 2, 0x3f);
	IC(4);
	if (!cond(14)) {
		IC(1);
		goto none;
	}
	IC(1);
	goto have;
none:
	rAX = 0x80;
	IC(2);
	goto out;
have:
	rAX = DGW(0xd0b4);
	rAX = (uint16_t)alu_logic((uint32_t)rAX | (uint32_t)DGW(0xd0b6), 2, 0x3f);
	IC(3);
	if (!cond(4)) {
		push16(BPW(-4));
		push16(BPW(-2));
		IC(3);
		CALLF_PTR(0xd0b4, 0x02c3);
		rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x3f);
		SET_BPW(-2, rAX);
		IC(2);
	}
	rAX = BPW(-2);
	IC(2);
out:
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}
