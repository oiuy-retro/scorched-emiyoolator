/*
 * Rewritten functions of code segment 1a85 (tools/names.txt: "dirt"): the
 * ground falling after an explosion, and the tanks falling with it. See
 * rewrite_impl.h for how they still work on the simulated machine.
 *
 * Variables of the game used here (DGROUP offsets):
 *   50d4 the number of tanks, d574 the tanks (0xca bytes each: +2 x, +0
 *   falling), ce6c/ce80 per tank: hurt by the fall, damage so far,
 *   dd5c the dirt is falling, d554 the current player.
 * A tank record (far pointer): +12 on a parachute, +14 its colour,
 *   +18/+20 its fall, +40, +160 its number, +178 its items (far pointer).
 */
#include "rewrite_impl.h"
#include "dg_names.h"
#include "hal.h"

#define SEG 0x1a85

/* 1a85:0008 int dirt_settle(void): lets the ground fall (048c) until
 * nothing moves and the tanks fall (0318) until they stand; then each tank
 * that fell takes its damage: a parachute used up, its fall drawn (3a22:0007,
 * 3a22:021f), its explosion sounds (173c:0078). Returns whether anything
 * fell; if tanks fell, settles again. */
int rw_dirt_settle(void)
{
	enter(0x20);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0019);
	SET_BPW(-2, 0);
	SET_BPW(-4, 0);
	SET_DGW(0xdd5c, 1);
	rDI = (uint16_t)alu_logic(0, 2, 0x0);
	IC(5);
	/* for each tank: its x into the local array [bp-32], no damage yet */
	for (;;) {
		(void)alu_sub(rDI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x3f);
		IC(2);
		if (!cond(12))
			break;
		LOOP(0x002d);
		rBX = (uint16_t)alu_add(rDI, rDI, 0, 2, 0x0);
		rAX = (uint16_t)(rBP - 0x20);
		rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
		rSI = (uint16_t)alu_imul(rDI, 0xca, 2, 0x0);
		rAX = DGW(rSI + 0xd576);
		wrs16(SSA(rBX), rAX);
		rBX = (uint16_t)alu_add(rDI, rDI, 0, 2, 0x0);
		rAX = (uint16_t)alu_logic(0, 2, 0x0);
		SET_DGW(rBX + 0xce80, rAX);
		rBX = (uint16_t)alu_add(rDI, rDI, 0, 2, 0x0);
		SET_DGW(rBX + 0xce6c, rAX);
		rBX = (uint16_t)alu_imul(rDI, 0xca, 2, 0x0);
		SET_DGW(rBX + 0xd574, 0);
		rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
		IC(19);
	}
	IC(1);
	/* the ground falls until it stands (048c returns 1), the tanks until
	 * they stand (0318 returns 0 or less) */
	goto tanks;
fell:
	SET_BPW(-2, 1);
	IC(2);
dirt:
	IC(3);
	CALL_OWN(0x048c, 0x0076);
	rAX = (uint16_t)alu_logic(rAX, 2, 0x3f);
	IC(2);
	if (cond(4)) {
		LOOP(0x0071);
		goto dirt;
	}
tanks:
	IC(3);
	CALL_OWN(0x0318, 0x007f);
	rAX = (uint16_t)alu_logic(rAX, 2, 0x3f);
	IC(2);
	if (cond(15)) {
		LOOP(0x006a);
		goto fell;
	}
	SET_DGW(0xdd5c, 0);
	(void)alu_sub(BPW(-2), 0, 0, 2, 0x3f);
	IC(3);
	if (!cond(5)) {
		IC(1);
		goto done;
	}
	/* each tank that fell: (2b26:1606 walks the tanks, [bp-8] the
	 * current one, [bp-4] the walk's place) */
	IC(1);
	for (;;) {
		push16(sSS);
		rAX = (uint16_t)(rBP - 8);
		push16(rAX);
		push16(sSS);
		rAX = (uint16_t)(rBP - 4);
		push16(rAX);
		IC(7);
		CALLF(0x2b26, 0x1606, 0x018a); /* next_tank(&walk, &tank) */
		rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x0);
		rAX = (uint16_t)alu_logic(rAX, 2, 0x3f);
		IC(3);
		if (cond(4))
			break;
		IC(1);
		LOOP(0x0095);
		les_bx(-8);
		rBX = ESW(0xa0);
		rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
		(void)alu_sub(DGW(rBX + 0xce6c), 0, 0, 2, 0x3f);
		IC(5);
		if (!cond(5)) {
			IC(1);
			continue; /* it didn't fall */
		}
		les_bx(-8);
		(void)alu_sub(ESW(12), 0, 0, 2, 0x8);
		IC(3);
		if (!cond(4)) {
			/* on a parachute: one used up; the last one gone */
			les_bx(-8);
			les_bx_es(0xb2);
			rAX = (uint16_t)alu_add(DGW(0xd554), DGW(0xd554), 0, 2, 0x0);
			rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
			wr16(LIN(sES, rBX), (uint16_t)alu_dec(rd16(LIN(sES, rBX)), 2, 0x0));
			les_bx(-8);
			les_bx_es(0xb2);
			rAX = (uint16_t)alu_add(DGW(0xd554), DGW(0xd554), 0, 2, 0x0);
			rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
			(void)alu_sub(rd16(LIN(sES, rBX)), 0, 0, 2, 0x3f);
			IC(13);
			if (!cond(15)) {
				les_bx(-8);
				les_bx_es(0xb2);
				rAX = (uint16_t)alu_add(DGW(0xd554), DGW(0xd554), 0, 2, 0x0);
				rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
				wr16(LIN(sES, rBX), 0);
				les_bx(-8);
				SET_ESW(0x28, 0);
				IC(8);
			}
			push16(1);
			push16(0);
			push16(BPW(-6));
			push16(BPW(-8));
			IC(5);
			CALLF(0x3a22, 0x0007, 0x0106);
			rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x0);
			les_bx(-8);
			SET_ESW(12, 0);
			IC(3);
		}
		les_bx(-8);
		rAX = (uint16_t)alu_logic(0, 2, 0x3f);
		SET_ESW(0x14, rAX);
		les_bx(-8);
		SET_ESW(0x12, rAX);
		push16(BPW(-6));
		push16(BPW(-8));
		IC(8);
		CALLF(0x3a22, 0x021f, 0x012d);
		rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x3f);
		rDX = BPW(-6);
		rAX = BPW(-8);
		SET_BPW(-10, rDX);
		SET_BPW(-12, rAX);
		push16(0);
		push16(1);
		push16(BPW(-10));
		push16(BPW(-12));
		IC(10);
		CALLF(0x3a22, 0x0007, 0x014b);
		rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x0);
		push16(0x10);
		les_bx(-8);
		rBX = ESW(0xa0);
		rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
		rAX = (uint16_t)(rBP - 0x20);
		rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
		push16(rds16(SSA(rBX)));
		IC(9);
		CALLF(0x173c, 0x0078, 0x0167);
		rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x3f);
		push16(0x10);
		les_bx(-8);
		push16(ESW(14));
		IC(5);
		CALLF(0x173c, 0x0078, 0x0178);
		rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x3f);
		IC(1);
	}
	IC(1);
	CALLF(0x173c, 0x0238, 0x0199);
	push16(sCS);
	IC(2);
	push16(0x019d);
	call_any(SEG, 0x0008, SEG, 0x019d);
	if (!came_back(SEG, 0x019d))
		return 1;
done:
	rAX = BPW(-2);
	IC(2);
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 1a85:0318 int tanks_unsupported(void): for each living tank (+0x0c of its
 * record at d574) not at the bottom (its y at d578 against ef38), the ground
 * under it: the pixels below its width (getpixel, colours 0x69 and up are
 * ground) into the local array [bp-50], counted in [bp-4]. A tank with two
 * or fewer such pixels, or with none under its middle or next to it,
 * is marked falling (ce58). Returns how many fall. */
int rw_tanks_unsupported(void)
{
	enter(0x32);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0329);
	SET_BPW(-2, 0);
	rSI = (uint16_t)alu_logic(0, 2, 0x0);
	IC(3);
	goto test;
next:
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
test:
	(void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x3f);
	IC(2);
	if (cond(13))
		goto done;
	IC(1);
	LOOP(0x0333);
	rBX = (uint16_t)alu_add(rSI, rSI, 0, 2, 0x0);
	SET_DGW(rBX + 0xce58, 0);
	rBX = (uint16_t)alu_imul(rSI, 0xca, 2, 0x0);
	(void)alu_sub(DGW(rBX + 0xd580), 0, 0, 2, 0x8);
	IC(7);
	if (!cond(5)) {
		IC(1);
		goto next; /* not alive */
	}
	rBX = (uint16_t)alu_imul(rSI, 0xca, 2, 0x0);
	rAX = DGW(rBX + 0xd578);
	(void)alu_sub(rAX, DGW(0xef38), 0, 2, 0x8);
	IC(5);
	if (!cond(5)) {
		IC(1);
		goto next;
	}
	SET_BPW(-4, 0);
	rBX = (uint16_t)alu_imul(rSI, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_sub(0, DGW(rBX + 0xd570), 0, 2, 0x0);
	rDI = rAX;
	IC(7);
	/* for di = -half width .. half width */
	for (;;) {
		rBX = (uint16_t)alu_imul(rSI, 0xca, 2, 0x0);
		(void)alu_sub(DGW(rBX + 0xd570), rDI, 0, 2, 0x30);
		IC(4);
		if (!cond(13))
			break;
		LOOP(0x0375);
		rBX = (uint16_t)alu_imul(rSI, 0xca, 2, 0x0);
		rAX = (uint16_t)alu_inc(DGW(rBX + 0xd578), 2, 0x0);
		push16(rAX);
		rBX = (uint16_t)alu_imul(rSI, 0xca, 2, 0x0);
		rAX = (uint16_t)alu_add(DGW(rBX + 0xd576), rDI, 0, 2, 0x3f);
		push16(rAX);
		IC(11);
		CALLF_PTR(0xeef8, 0x0392); /* getpixel(x + di, y + 1) */
		rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
		SET_BPW(-8, rAX);
		(void)alu_sub(BPW(-8), 0x69, 0, 2, 0x30);
		IC(4);
		rBX = (uint16_t)alu_imul(rSI, 0xca, 2, 0x0);
		rBX = DGW(rBX + 0xd570);
		rBX = (uint16_t)alu_add(rBX, rDI, 0, 2, 0x0);
		rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
		rAX = (uint16_t)(rBP - 0x32);
		if (!cond(12)) {
			rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
			wrs16(SSA(rBX), 0); /* ground */
			IC(9);
		} else {
			rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
			wrs16(SSA(rBX), 1); /* empty, counted */
			SET_BPW(-4, alu_inc(BPW(-4), 2, 0x0));
			IC(9);
		}
		rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
		IC(1);
	}
	(void)alu_sub(BPW(-4), 2, 0, 2, 0x38);
	IC(2);
	if (!cond(14)) {
		IC(1);
		goto next;
	}
	/* the pixels under the middle and on each side of it */
	{
		static const uint16_t at[3] = { 0xffcc, 0xffce, 0xffd0 };
		int k;
		for (k = 0; k < 3; k++) {
			rBX = (uint16_t)alu_imul(rSI, 0xca, 2, 0x0);
			rBX = DGW(rBX + 0xd570);
			rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
			rAX = (uint16_t)(rBP + at[k]);
			rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
			(void)alu_sub(rds16(SSA(rBX)), 1, 0, 2, 0x8);
			IC(8);
			if (k < 2 ? cond(4) : !cond(5)) {
				IC(1);
				goto next; /* held up */
			}
		}
	}
	(void)alu_sub(BPW(-4), 2, 0, 2, 0x8);
	IC(2);
	if (!cond(5)) {
		/* two: falls unless they are one pair beside each other */
		SET_BPW(-6, 0);
		rDI = (uint16_t)alu_logic(0, 2, 0x0);
		IC(3);
		for (;;) {
			rBX = (uint16_t)alu_imul(rSI, 0xca, 2, 0x0);
			(void)alu_sub(DGW(rBX + 0xd570), rDI, 0, 2, 0x30);
			IC(4);
			if (!cond(13))
				break;
			LOOP(0x043f);
			rBX = (uint16_t)alu_add(rDI, rDI, 0, 2, 0x0);
			rAX = (uint16_t)(rBP - 0x32);
			rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
			(void)alu_sub(rds16(SSA(rBX)), 0, 0, 2, 0x8);
			IC(6);
			if (!cond(4)) {
				SET_BPW(-6, alu_inc(BPW(-6), 2, 0x0));
				IC(1);
			}
			rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
			IC(1);
		}
		(void)alu_sub(BPW(-4), 2, 0, 2, 0x8);
		IC(2);
		if (!cond(5)) {
			(void)alu_sub(BPW(-6), 1, 0, 2, 0x8);
			IC(2);
			if (!cond(5)) {
				IC(1);
				goto next;
			}
		}
	}
	/* it falls */
	SET_BPW(-2, alu_inc(BPW(-2), 2, 0x0));
	rBX = (uint16_t)alu_add(rSI, rSI, 0, 2, 0x0);
	SET_DGW(rBX + 0xce58, 1);
	IC(4);
	goto next;
done:
	rAX = BPW(-2);
	IC(2);
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 1a85:01a6 int tank_fall_damage(Tank *t): follows the tank (x = t+14,
 * y = t+16 in [bp-8]) down as long as the ground under it doesn't hold it
 * (the same test as 0318, its pixels in [bp-54]), sliding a pixel sideways
 * away from the ground when only one side is empty; each step down adds the
 * fall damage (5164) to [bp-10], which it returns. */
int rw_tank_fall_damage(void)
{
	enter(0x36);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x01b7);
	SET_BPW(-10, 0);
	les_bx(6);
	rDI = ESW(14); /* x */
	les_bx(6);
	rAX = ESW(16);
	SET_BPW(-8, rAX); /* y */
	IC(6);
	for (;;) {
		les_bx(6);
		rAX = ESW(16);
		(void)alu_sub(rAX, DGW(0xef38), 0, 2, 0x3f);
		IC(4);
		if (!cond(5)) {
			IC(1);
			break;
		}
		SET_BPW(-2, 0);
		les_bx(6);
		rAX = (uint16_t)alu_sub(0, ESW(8), 0, 2, 0x0);
		rSI = rAX;
		IC(6);
		/* for si = -half width .. half width: empty pixels below */
		for (;;) {
			les_bx(6);
			(void)alu_sub(ESW(8), rSI, 0, 2, 0x30);
			IC(3);
			if (!cond(13))
				break;
			LOOP(0x01ef);
			rAX = (uint16_t)alu_inc(BPW(-8), 2, 0x0);
			push16(rAX);
			rAX = (uint16_t)alu_add(rDI, rSI, 0, 2, 0x3f);
			push16(rAX);
			IC(7);
			CALLF_PTR(0xeef8, 0x01fd); /* getpixel(x + si, y + 1) */
			rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
			SET_BPW(-12, rAX);
			(void)alu_sub(BPW(-12), 0x69, 0, 2, 0x30);
			IC(4);
			{
				int empty = cond(12);
				les_bx(6);
				rBX = ESW(8);
				rBX = (uint16_t)alu_add(rBX, rSI, 0, 2, 0x0);
				rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
				rAX = (uint16_t)(rBP - 0x36);
				rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
				if (!empty) {
					wrs16(SSA(rBX), 0);
					IC(8);
				} else {
					wrs16(SSA(rBX), 1);
					SET_BPW(-2, alu_inc(BPW(-2), 2, 0x0));
					IC(8);
				}
			}
			rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
			IC(1);
		}
		(void)alu_sub(BPW(-2), 2, 0, 2, 0x3f);
		IC(2);
		if (!cond(14)) {
			IC(1);
			break; /* held */
		}
		{
			static const uint16_t at[3] = { 0xffc8, 0xffca, 0xffcc };
			int k, held = 0;
			for (k = 0; k < 3 && !held; k++) {
				les_bx(6);
				rBX = ESW(8);
				rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
				rAX = (uint16_t)(rBP + at[k]);
				rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
				(void)alu_sub(rds16(SSA(rBX)), 1, 0, 2, 0x3f);
				IC(7);
				held = k < 2 ? cond(4) : !cond(5);
			}
			if (held) {
				IC(1);
				break;
			}
		}
		(void)alu_sub(BPW(-2), 0, 0, 2, 0x8);
		IC(2);
		if (!cond(5)) {
			SET_BPW(-4, 0); /* nothing below at all: straight down */
			IC(2);
		} else {
			/* which way to slide: away from the ground on the left half */
			SET_BPW(-6, 0);
			rSI = (uint16_t)alu_logic(0, 2, 0x0);
			IC(3);
			for (;;) {
				les_bx(6);
				(void)alu_sub(ESW(8), rSI, 0, 2, 0x38);
				IC(3);
				if (!cond(15))
					break;
				LOOP(0x02a0);
				rBX = (uint16_t)alu_add(rSI, rSI, 0, 2, 0x0);
				rAX = (uint16_t)(rBP - 0x36);
				rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
				(void)alu_sub(rds16(SSA(rBX)), 0, 0, 2, 0x8);
				IC(6);
				if (!cond(4)) {
					SET_BPW(-6, alu_inc(BPW(-6), 2, 0x0));
					IC(1);
				}
				rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
				IC(1);
			}
			(void)alu_sub(BPW(-6), 0, 0, 2, 0x8);
			IC(2);
			if (!cond(5)) {
				SET_BPW(-4, 0xffff);
				IC(2);
			} else {
				SET_BPW(-4, 1);
				IC(1);
			}
			(void)alu_sub(BPW(-2), 2, 0, 2, 0x8);
			IC(2);
			if (!cond(5)) {
				(void)alu_sub(BPW(-6), 1, 0, 2, 0x3f);
				IC(2);
				if (!cond(5)) {
					IC(1);
					break;
				}
			}
		}
		/* one step down (and sideways), within the field */
		SET_BPW(-8, alu_inc(BPW(-8), 2, 0x0));
		rDI = (uint16_t)alu_add(rDI, BPW(-4), 0, 2, 0x0);
		rAX = (uint16_t)alu_add(DGW(0xef42), 9, 0, 2, 0x0);
		(void)alu_sub(rAX, rDI, 0, 2, 0x38);
		IC(6);
		if (!cond(14)) {
			rAX = (uint16_t)alu_add(DGW(0xef42), 9, 0, 2, 0x0);
			rDI = rAX;
			IC(3);
		}
		rAX = (uint16_t)alu_add(DGW(0xef3c), 0xfff7, 0, 2, 0x0);
		(void)alu_sub(rAX, rDI, 0, 2, 0x30);
		IC(4);
		if (!cond(13)) {
			rAX = (uint16_t)alu_add(DGW(0xef3c), 0xfff7, 0, 2, 0x0);
			rDI = rAX;
			IC(3);
		}
		rAX = DGW(0x5164);
		SET_BPW(-10, alu_add(BPW(-10), rAX, 0, 2, 0x0));
		IC(3);
		LOOP(0x01cd);
	}
	rAX = BPW(-10);
	IC(2);
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 1a85:048c int tank_fall_step(void): one step of every tank's fall. Walks
 * the tanks (2b26:1606, the far pointer into [bp-4]); a hurt tank (ce58)
 * that has no ground under it moves down one pixel (sliding sideways where
 * only one side holds it), opens its parachute on a long fall, takes fall
 * damage (ce80) and is redrawn (3a22:0007). At the end, tanks that landed
 * show their damage (3a22:04b2). Returns how many tanks are still falling. */
int rw_tank_fall_step(void)
{
	enter(0x7a);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x049d);
	rDI = (uint16_t)alu_logic(0, 2, 0x1);
	SET_BPW(-12, 0);
	SET_DGW(0x1c68, alu_inc(DGW(0x1c68), 2, 0x3e));
	IC(4);
	goto next_tank;

body: /* 04ab: [bp-122+2n] = 0 (not falling) */
	les_bx(-4);
	rBX = ESW(0xa0);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rBP + 0xff86);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	wrs16(SSA(rBX), 0);
	les_bx(-4);
	rBX = ESW(0xa0);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	(void)alu_sub(rd16(DSA(rBX + 0xce58)), 0, 0, 2, 0x3f);
	IC(11);
	if (!cond(5)) {
		IC(1);
		goto next_tank;
	}
	/* 04d3: on a parachute, it moves every other step */
	les_bx(-4);
	(void)alu_sub(ESW(0xc), 0, 0, 2, 0x8);
	IC(3);
	if (!cond(4)) {
		rAX = DGW(0x1c68);
		rBX = 2;
		rDX = (rAX & 0x8000) ? 0xFFFF : 0;
		if (unlikely(alu_div(1, rBX, 2))) {
			IC(3);
			BAIL_RW(0x04e4);
		}
		rDX = (uint16_t)alu_logic(rDX, 2, 0x3f);
		IC(6);
		if (!cond(5)) {
			IC(1);
			goto next_tank;
		}
	}
	/* 04ed: no tank under it yet ([bp-102+4n], far pointer) */
	les_bx(-4);
	rBX = ESW(0xa0);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = (uint16_t)(rBP + 0xff9a);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	wrs16(SSA(rBX + 2), 0);
	wrs16(SSA(rBX), 0);
	les_bx(-4);
	rAX = ESW(0x10);
	(void)alu_sub(rAX, DGW(0xef38), 0, 2, 0x8);
	IC(11);
	if (!cond(5)) {
		/* at the bottom of the field: stops */
		rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
		les_bx(-4);
		rBX = ESW(0xa0);
		rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
		rAX = (uint16_t)(rBP + 0xff86);
		rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
		wrs16(SSA(rBX), 1);
		IC(8);
		goto next_tank;
	}
	/* 052d: the pixels under it, [bp-62+2(w+si)]: 1 for solid */
	SET_BPW(-6, 0);
	les_bx(-4);
	rAX = ESW(8);
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x0);
	rSI = rAX;
	IC(6);
	for (;;) {
		les_bx(-4);
		(void)alu_sub(ESW(8), rSI, 0, 2, 0x30);
		IC(3);
		if (cond(12))
			break;
		IC(1);
		LOOP(0x0540);
		les_bx(-4);
		rAX = ESW(0x10);
		rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
		push16(rAX);
		les_bx(-4);
		rAX = ESW(0xe);
		rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x3f);
		push16(rAX);
		IC(9);
		CALLF_PTR(0xeef8, 0x0557); /* getpixel */
		rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
		SET_BPW(-18, rAX);
		(void)alu_sub(BPW(-18), 0x69, 0, 2, 0x30);
		IC(4);
		if (!cond(12)) {
			les_bx(-4);
			rBX = ESW(8);
			rBX = (uint16_t)alu_add(rBX, rSI, 0, 2, 0x0);
			rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
			rAX = (uint16_t)(rBP + 0xffc2);
			rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
			wrs16(SSA(rBX), 0);
			IC(8);
		} else {
			(void)alu_sub(BPW(-18), 0x50, 0, 2, 0x30);
			IC(2);
			if (!cond(13)) {
				/* a tank's colour: remember which tank is under it */
				les_bx(-4);
				rBX = ESW(0xa0);
				rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
				rAX = (uint16_t)(rBP + 0xff9a);
				rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
				rAX = BPW(-18);
				rCX = 8;
				rDX = (rAX & 0x8000) ? 0xFFFF : 0;
				if (unlikely(alu_div(1, rCX, 2))) {
					IC(8);
					BAIL_RW(0x0597);
				}
				rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
				rAX = (uint16_t)alu_add(rAX, 0xd568, 0, 2, 0x0);
				wrs16(SSA(rBX + 2), sDS);
				wrs16(SSA(rBX), rAX);
				IC(13);
			}
			les_bx(-4);
			rBX = ESW(8);
			rBX = (uint16_t)alu_add(rBX, rSI, 0, 2, 0x0);
			rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
			rAX = (uint16_t)(rBP + 0xffc2);
			rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
			wrs16(SSA(rBX), 1);
			SET_BPW(-6, alu_inc(BPW(-6), 2, 0x0));
			IC(8);
		}
		rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
		IC(1);
	}
	/* 05cc: held by 3 or more pixels, or by the middle three: stops */
	(void)alu_sub(BPW(-6), 2, 0, 2, 0x38);
	IC(2);
	if (!cond(14))
		goto stops_1;
	{
		static const uint16_t at[3] = { 0xffc0, 0xffc2, 0xffc4 };
		int k;
		for (k = 0; k < 3; k++) {
			les_bx(-4);
			rBX = ESW(8);
			rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
			rAX = (uint16_t)(rBP + at[k]);
			rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
			(void)alu_sub(rds16(SSA(rBX)), 1, 0, 2, 0x8);
			IC(7);
			if (k < 2 ? cond(4) : !cond(5))
				goto stops_1;
		}
	}
	/* 0613: which way: straight down, or away from the solid side */
	(void)alu_sub(BPW(-6), 0, 0, 2, 0x8);
	IC(2);
	if (!cond(5)) {
		SET_BPW(-8, 0);
		IC(2);
		goto falls;
	}
	SET_BPW(-10, 0);
	rSI = (uint16_t)alu_logic(0, 2, 0x0);
	IC(3);
	for (;;) {
		les_bx(-4);
		(void)alu_sub(ESW(8), rSI, 0, 2, 0x30);
		IC(3);
		if (!cond(13))
			break;
		LOOP(0x0629);
		rBX = rSI;
		rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
		rAX = (uint16_t)(rBP + 0xffc2);
		rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
		(void)alu_sub(rds16(SSA(rBX)), 0, 0, 2, 0x8);
		IC(6);
		if (!cond(4)) {
			SET_BPW(-10, alu_inc(BPW(-10), 2, 0x0));
			IC(1);
		}
		rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
		IC(1);
	}
	(void)alu_sub(BPW(-10), 0, 0, 2, 0x8);
	IC(2);
	if (!cond(5)) {
		SET_BPW(-8, 0xffff);
		IC(2);
	} else {
		SET_BPW(-8, 1);
		IC(1);
	}
	(void)alu_sub(BPW(-6), 2, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto falls;
	(void)alu_sub(BPW(-10), 1, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto falls;
	goto stops;

stops_1:
	IC(1);
stops: /* 0663 */
	les_bx(-4);
	rBX = ESW(0xa0);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rBP + 0xff86);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x1);
	wrs16(SSA(rBX), 1);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x3e);
	IC(8);
	goto next_tank;

falls: /* 067b */
	(void)alu_sub(BPW(-6), 0, 0, 2, 0x3f);
	IC(2);
	if (!cond(14)) {
		push16(5);
		push16(0xc8);
		IC(3);
		CALLF(0x4681, 0x0007, 0x068b); /* sound */
		rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x3f);
		IC(1);
	}
	push16(1);
	push16(0);
	push16(BPW(-2));
	push16(BPW(-4));
	IC(5);
	CALLF(0x3a22, 0x0007, 0x069d); /* rub the tank out */
	rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x0);
	les_bx(-4);
	rBX = ESW(0xa0);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	(void)alu_sub(rd16(DSA(rBX + 0xce6c)), 0, 0, 2, 0x3f);
	IC(6);
	if (!cond(4)) {
		IC(1);
		goto moves;
	}
	/* 06b4: the first step of a fall */
	push16(0x10);
	les_bx(-4);
	push16(ESW(0xe));
	IC(4);
	CALLF(0x173c, 0x0078, 0x06c2);
	rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
	push16(0x78);
	les_bx(-4);
	rAX = ESW(0x1a);
	rAX = (uint16_t)alu_add(rAX, 4, 0, 2, 0x0);
	push16(rAX);
	les_bx(-4);
	push16(ESW(0x14));
	les_bx(-4);
	push16(ESW(0x12));
	les_bx(-4);
	rAX = ESW(0x10);
	les_bx(-4);
	rAX = (uint16_t)alu_add(rAX, ESW(6), 0, 2, 0x0);
	push16(rAX);
	les_bx(-4);
	rAX = ESW(0x94);
	les_bx(-4);
	alu_mul1(1, ESW(4), 2, 0x0);
	les_bx(-4);
	rAX = (uint16_t)alu_add(rAX, ESW(0xe), 0, 2, 0x3f);
	push16(rAX);
	IC(23);
	CALLF(0x3a22, 0x08d5, 0x070b);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	les_bx(-4);
	rBX = ESW(0xa0);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	wr16(DSA(rBX + 0xce6c), 1);
	les_bx(-4);
	(void)alu_sub(ESW(0x28), 0, 0, 2, 0x8);
	IC(8);
	if (!cond(5)) {
		IC(1);
		goto moves;
	}
	/* 072b: a parachute is set: has it any left? */
	les_bx(-4);
	(void)alu_sub(ESW(0xa4), 0, 0, 2, 0x38);
	IC(3);
	if (!cond(13)) {
		IC(1);
		goto moves;
	}
	IC(1);
	if (!cond(15)) {
		(void)alu_sub(ESW(0xa2), 0, 0, 2, 0x9);
		IC(2);
		if (!cond(7)) {
			IC(1);
			goto moves;
		}
	}
	les_bx(-4);
	les_bx_es(0xb2);
	rAX = DGW(0xd554);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	(void)alu_sub(ESW(0), 0, 0, 2, 0x38);
	IC(7);
	if (!cond(15)) {
		les_bx(-4);
		les_bx_es(0xb2);
		rAX = DGW(0xd554);
		rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
		rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
		SET_ESW(0, 0);
		les_bx(-4);
		SET_ESW(0x28, 0);
		IC(9);
		goto moves;
	}
	les_bx(-4);
	(void)alu_sub(ESW(0x2c), 0, 0, 2, 0x3f);
	IC(3);
	if (!cond(4)) {
		push16(BPW(-2));
		push16(BPW(-4));
		IC(4);
		CALL_OWN(0x01a6, 0x078e); /* tank_fall_damage */
		rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
		les_bx(-4);
		(void)alu_sub(rAX, ESW(0x2c), 0, 2, 0x3f);
		IC(4);
		if (cond(14))
			goto moves;
	}
	/* 079a: opens the parachute */
	push16(0x1e);
	push16(0x7d0);
	IC(3);
	CALLF(0x4681, 0x0007, 0x07a4);
	rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
	push16(0x3f);
	push16(0x3f);
	push16(0x3f);
	les_bx(-4);
	rAX = ESW(0x1a);
	rAX = (uint16_t)alu_add(rAX, 6, 0, 2, 0x3f);
	push16(rAX);
	IC(9);
	CALLF(0x467b, 0x0005, 0x07bd);
	rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x0);
	les_bx(-4);
	SET_ESW(0xc, 1);
	IC(3);

moves: /* 07c9: one pixel down, [bp-8] sideways */
	les_bx(-4);
	SET_ESW(0x10, alu_inc(ESW(0x10), 2, 0x0));
	les_bx(-4);
	rAX = BPW(-8);
	SET_ESW(0xe, alu_add(ESW(0xe), rAX, 0, 2, 0x0));
	les_bx(-4);
	(void)alu_sub(ESW(0xc), 0, 0, 2, 0x8);
	IC(8);
	if (!cond(5)) {
		IC(1);
		goto in_field;
	}
	/* 07e7: a parachute drifts with the wind */
	rAX = DGW(DG_WIND);
	SET_BPW(-14, rAX);
	rAX = BPW(-14);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_logic(rAX ^ rDX, 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	(void)alu_sub(rAX, 0xa, 0, 2, 0x38);
	IC(8);
	if (!cond(15)) {
		IC(1);
		goto in_field;
	}
	rAX = DGW(DG_WIND);
	SET_BPW(-20, rAX);
	rAX = BPW(-20);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_logic(rAX ^ rDX, 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x3f);
	SET_BPW(-16, rAX);
	fpu_load_i16(SSA(rBP - 16));       /* fild word [bp-16] */
	fpu_arith_m32(1, DSA(0x1c6a));     /* fmul dword [1c6a] */
	fpu_arith_m32(6, DSA(0x1c6a));     /* fdiv dword [1c6a] */
	IC(11);
	CALLF(0x0110, 0x14df, 0x0821); /* ftol */
	SET_BPW(-18, rAX);
	push16(0x64);
	IC(3);
	CALLF(0x2d09, 0x048b, 0x082b); /* random(100) */
	rCX = pop16();
	(void)alu_sub(rAX, BPW(-18), 0, 2, 0x30);
	IC(3);
	if (cond(13))
		goto in_field;
	(void)alu_sub(DGW(DG_WIND), 0, 0, 2, 0x30);
	IC(2);
	if (!cond(13)) {
		SET_BPW(-8, 0xffff);
		IC(2);
	} else {
		SET_BPW(-8, 1);
		IC(1);
	}
	/* 0844: only if both pixels beside it are clear */
	les_bx(-4);
	rAX = ESW(0xe);
	les_bx(-4);
	push16(rAX);
	rAX = ESW(8);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	alu_mul1(1, BPW(-8), 2, 0x0);
	rDX = pop16();
	rDX = (uint16_t)alu_add(rDX, rAX, 0, 2, 0x3f);
	push16(rDX);
	les_bx(-4);
	push16(ESW(0x10));
	IC(13);
	CALLF_PTR(0xeef8, 0x0866);
	rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
	(void)alu_sub(rAX, 0x69, 0, 2, 0x1);
	IC(3);
	if (cond(2))
		goto in_field;
	les_bx(-4);
	rAX = ESW(0xe);
	les_bx(-4);
	push16(rAX);
	rAX = ESW(8);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	alu_mul1(1, BPW(-8), 2, 0x0);
	rDX = pop16();
	rDX = (uint16_t)alu_add(rDX, rAX, 0, 2, 0x1);
	push16(rDX);
	les_bx(-4);
	rAX = ESW(0x10);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	IC(15);
	CALLF_PTR(0xeef8, 0x0892);
	rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
	(void)alu_sub(rAX, 0x69, 0, 2, 0x1);
	IC(3);
	if (cond(2))
		goto in_field;
	les_bx(-4);
	rAX = BPW(-8);
	SET_ESW(0xe, alu_add(ESW(0xe), rAX, 0, 2, 0x0));
	IC(3);

in_field: /* 08a4 */
	les_bx(-4);
	rAX = DGW(0xef42);
	rAX = (uint16_t)alu_add(rAX, 9, 0, 2, 0x0);
	(void)alu_sub(ESW(0xe), rAX, 0, 2, 0x30);
	IC(5);
	if (!cond(13)) {
		les_bx(-4);
		rAX = DGW(0xef42);
		rAX = (uint16_t)alu_add(rAX, 9, 0, 2, 0x0);
		SET_ESW(0xe, rAX);
		IC(4);
	}
	les_bx(-4);
	rAX = DGW(0xef3c);
	rAX = (uint16_t)alu_add(rAX, 0xfff7, 0, 2, 0x0);
	(void)alu_sub(ESW(0xe), rAX, 0, 2, 0x3f);
	IC(5);
	if (!cond(14)) {
		les_bx(-4);
		rAX = DGW(0xef3c);
		rAX = (uint16_t)alu_add(rAX, 0xfff7, 0, 2, 0x3f);
		SET_ESW(0xe, rAX);
		IC(4);
	}
	push16(0);
	push16(0);
	push16(BPW(-2));
	push16(BPW(-4));
	IC(5);
	CALLF(0x3a22, 0x0007, 0x08eb); /* draw the tank */
	rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x0);
	les_bx(-4);
	(void)alu_sub(ESW(0xc), 0, 0, 2, 0x8);
	IC(4);
	if (cond(5)) {
		/* 0926: on a parachute: no damage, a short wait */
		(void)alu_sub(DGW(DG_CFG_DAMAGE_TANKS_ON_IMPACT), 0, 0, 2, 0x3f);
		IC(2);
		if (!cond(5)) {
			push16(1);
			push16(0);
			push16(BPW(-2));
			push16(BPW(-4));
			IC(5);
			CALLF(0x2b26, 0x0fe8, 0x093c);
			rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x3f);
			IC(1);
		}
		push16(0x14);
		IC(2);
		CALLF(0x0110, 0x9af6, 0x0946); /* delay */
		rCX = pop16();
		IC(1);
		goto next_tank;
	}
	les_bx(-4);
	rBX = ESW(0xa0);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = DGW(0x5164);
	{
		uint32_t a = DSA(rBX + 0xce80);
		wr16(a, alu_add(rd16(a), rAX, 0, 2, 0x0));
	}
	(void)alu_sub(DGW(DG_CFG_DAMAGE_TANKS_ON_IMPACT), 0, 0, 2, 0x3f);
	IC(7);
	if (!cond(5)) {
		push16(1);
		push16(DGW(0x5164));
		push16(BPW(-2));
		push16(BPW(-4));
		IC(5);
		CALLF(0x2b26, 0x0fe8, 0x0921);
		rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x3f);
		IC(1);
	}
	IC(1);

next_tank: /* 0947 */
	push16(sSS);
	rAX = (uint16_t)(rBP + 0xfffc);
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)(rBP + 0xfff4);
	push16(rAX);
	IC(7);
	CALLF(0x2b26, 0x1606, 0x0956); /* the next tank */
	rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic(rAX, 2, 0x8);
	IC(3);
	if (!cond(4)) {
		IC(1);
		LOOP(0x04ab);
		goto body;
	}
	rDI = (uint16_t)alu_logic(rDI, 2, 0x3f);
	IC(2);
	if (!cond(5)) {
		IC(1);
		/* 0a7e: nothing moved */
		(void)alu_sub(DGW(DG_CFG_FALLING_DELAY), 0, 0, 2, 0x3f);
		IC(2);
		if (!cond(14)) {
			push16(DGW(DG_CFG_FALLING_DELAY));
			IC(2);
			CALLF(0x0110, 0x9af6, 0x0a8e); /* delay */
			rCX = pop16();
			IC(1);
		}
		goto out;
	}
	/* 0967: the tanks that stopped: land */
	SET_BPW(-12, 0);
	IC(2);
	for (;;) {
		push16(sSS);
		rAX = (uint16_t)(rBP + 0xfffc);
		push16(rAX);
		push16(sSS);
		rAX = (uint16_t)(rBP + 0xfff4);
		push16(rAX);
		IC(7);
		CALLF(0x2b26, 0x1606, 0x0a72);
		rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x0);
		rAX = (uint16_t)alu_logic(rAX, 2, 0x3f);
		IC(3);
		if (cond(4)) {
			IC(1);
			break;
		}
		IC(1);
		LOOP(0x096f);
		les_bx(-4);
		rBX = ESW(0xa0);
		rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
		rAX = (uint16_t)(rBP + 0xff86);
		rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
		(void)alu_sub(rds16(SSA(rBX)), 0, 0, 2, 0x3f);
		IC(7);
		if (!cond(5)) {
			IC(1);
			continue;
		}
		push16(0x1e);
		push16(0xc8);
		IC(3);
		CALLF(0x4681, 0x0007, 0x0991);
		rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
		(void)alu_sub(DGW(DG_CFG_DAMAGE_TANKS_ON_IMPACT), 0, 0, 2, 0x8);
		IC(3);
		if (!cond(4)) {
			push16(1);
			les_bx(-4);
			rBX = ESW(0xa0);
			rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
			push16(rd16(DSA(rBX + 0xce80)));
			push16(BPW(-2));
			push16(BPW(-4));
			IC(8);
			CALLF(0x2b26, 0x0fe8, 0x09b6);
			rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x0);
			IC(1);
		}
		les_bx(-4);
		rBX = ESW(0xa0);
		rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
		rAX = (uint16_t)(rBP + 0xff9a);
		rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
		rAX = rds16(SSA(rBX));
		rAX = (uint16_t)alu_logic(rAX | rds16(SSA(rBX + 2)), 2, 0x3f);
		IC(8);
		if (!cond(5)) {
			IC(1);
			continue;
		}
		/* 09d5: landed on a tank: that tank shares the damage */
		rDX = DGW(0x5184);
		rAX = DGW(DG_CUR_TANK);
		SET_BPW(-18, rDX);
		SET_BPW(-20, rAX);
		rDX = BPW(-2);
		rAX = BPW(-4);
		SET_DGW(0x5184, rDX);
		SET_DGW(DG_CUR_TANK, rAX);
		push16(0x1e);
		push16(0xc8);
		IC(11);
		CALLF(0x4681, 0x0007, 0x09f9);
		rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
		push16(1);
		les_bx(-4);
		rBX = ESW(0xa0);
		rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
		rAX = rd16(DSA(rBX + 0xce80));
		rAX = (uint16_t)alu_add(rAX, 0x32, 0, 2, 0x0);
		push16(rAX);
		les_bx(-4);
		rBX = ESW(0xa0);
		rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
		rAX = (uint16_t)(rBP + 0xff9a);
		rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
		push16(rds16(SSA(rBX + 2)));
		push16(rds16(SSA(rBX)));
		IC(16);
		CALLF(0x3a22, 0x04b2, 0x0a2c);
		rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x0);
		rDX = BPW(-18);
		rAX = BPW(-20);
		SET_DGW(0x5184, rDX);
		SET_DGW(DG_CUR_TANK, rAX);
		push16(1);
		les_bx(-4);
		rBX = ESW(0xa0);
		rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
		rAX = rd16(DSA(rBX + 0xce80));
		rDX = (rAX & 0x8000) ? 0xFFFF : 0;
		rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
		rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
		rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x3f);
		push16(rAX);
		push16(BPW(-2));
		push16(BPW(-4));
		IC(18);
		CALLF(0x2b26, 0x0fe8, 0x0a60);
		rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x3f);
		IC(1);
	}
out: /* 0a8f */
	rAX = rDI;
	IC(2);
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}
