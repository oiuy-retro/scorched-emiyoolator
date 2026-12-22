/*
 * Rewritten functions of code segment 1b5a (tools/names.txt: "round"): the
 * shots in flight. See rewrite_impl.h for how they still work on the
 * simulated machine, and x87.h for their floating point.
 *
 * The shots in the air are records of 0x6c bytes from the far pointer
 * [ceb8], [1c7c] of them: +0/+2 the pixel it is at (x, y), +4/+0c its speed
 * (x, y), +14/+1c where it is exactly (x, y), +26 its weapon, +2a its tank
 * (far pointer), +2e, +30 bounces so far, +32 a factor for each bounce,
 * +3c in the air, +4a how it left the field (1 off the side, -1 stopped),
 * +4c its weapon's "still flying?" routine, +50 its "hit" routine (far
 * pointers, 0 for none).
 *
 * Variables of the game used here (DGROUP offsets):
 *   1c78 no shot is flying, 1c7a a bounce happened, 1c7e the path was cut,
 *   ce98 the shot hit something, ce9a it bounced off a side (1) or the top
 *   or bottom (2), 5146 the sounds on, 5154 the field's edges (0 open,
 *   1 wrap, 2 and 3 bounce, 4 and 5 rubber), 5156 the edge setting (7:
 *   random each round), 5178 air friction, ceac its factor, ce9c gravity,
 *   cea4 wind, e4da/e344/e4ec/1c76/5182 the current shot, its weapon, ...,
 *   e4dc/e4e4 the shot's speed before this step, e34a/e412 where a shot that
 *   wraps reappears, 1c80 the list of things to tell (far pointer), 1d2c..
 *   1d44 constants (1d2c the fastest a shot may go), 6e2a the border colour.
 */
#include "rewrite_impl.h"
#include "dg_names.h"
#include "x87.h"

#define SEG 0x1b5a

/* es:bx = the shot record of shot si (bx's add with the flags fm) */
static inline void shot_bx(int fm)
{
	uint32_t a = DSA(0xceb8);
	rAX = (uint16_t)alu_imul(rSI, 0x6c, 2, 0x0);
	rBX = rd16(a);
	sES = rd16(a + 2);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, fm);
}

/* the same with the offset in dx (rax kept) */
static inline void shot_bx_dx(void)
{
	uint32_t a = DSA(0xceb8);
	rDX = (uint16_t)alu_imul(rSI, 0x6c, 2, 0x0);
	rBX = rd16(a);
	sES = rd16(a + 2);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
}

#define ESA(o) LIN(sES, (uint16_t)(rBX + (o)))

/* fstsw [bp-14]; mov ax, [bp-14]; sahf */
static inline void fpu_flags(void)
{
	x87_fstsw_m(SSA(rBP - 14));
	rAX = BPW(-14);
	exec_sahf();
}

/* push a far pointer to the function at seg:ip, as the original does with
 * two pushes of constants */
static inline void push_far(uint16_t seg, uint16_t ip)
{
	push16(seg);
	push16(ip);
}

/* 1b5a:0b1f void shots_step(void): every shot in the air one step on: its
 * weapon may end it (+4c), the speed is held to the fastest allowed, air
 * friction and gravity and wind change it, and the path from where it was
 * to where it is now is followed pixel by pixel (182b:0733, which calls
 * 1b5a:1349 for each pixel: what it hits). Then the field's edges: a shot
 * that left the field wraps, bounces or stops; the things waiting on the
 * shot are told (the list at 1c80), and its weapon's hit routine (+50). When
 * no shot is left, the edges for the next round are drawn. */
int rw_shots_step(void)
{
	enter(0x1c);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0b30);
	(void)alu_sub(DGW(0x1c78), 0, 0, 2, 0x3f);
	IC(2);
	if (!cond(5)) {
		IC(1);
		goto out;
	}
	SET_DGW(0xe1e6, 0);
	SET_DGW(0xe1e4, 0);
	SET_DGW(0xe1e8, 0);
	SET_DGW(0xce98, 0);
	IC(5);
	CALLF(0x22f6, 0x0220, 0x0b57); /* the keyboard */
	rSI = (uint16_t)alu_logic(0, 2, 0x0);
	IC(2);
	goto next_check;

shot:
	shot_bx(0x0);
	(void)alu_sub(rd16(ESA(0x3c)), 0, 0, 2, 0x8);
	IC(6);
	if (!cond(5)) {
		IC(1);
		goto next;
	}
	/* the current shot */
	SET_DGW(0xe4da, rSI);
	shot_bx(0x0);
	SET_DGW(0xe344, rd16(ESA(0x26)));
	shot_bx(0x0);
	SET_DGW(0xe4ec, rd16(ESA(0x28)));
	shot_bx(0x0);
	SET_DGW(0x1c76, rd16(ESA(0x2e)));
	shot_bx(0x0);
	rDX = rd16(ESA(0x2c));
	rAX = rd16(ESA(0x2a));
	SET_DGW(0x5184, rDX);
	SET_DGW(DG_CUR_TANK, rAX);
	shot_bx(0x0);
	rAX = rd16(ESA(0x4c));
	rAX = (uint16_t)alu_logic(rAX | rd16(ESA(0x4e)), 2, 0x8);
	IC(34);
	if (!cond(4)) {
		/* its weapon's "still flying?" */
		shot_bx(0x3f);
		IC(5);
		CALLF_ESBX(0x4c, 0x0be9);
		rAX = (uint16_t)alu_logic(rAX, 2, 0x8);
		IC(2);
		if (cond(4)) {
			IC(1);
			goto next;
		}
		shot_bx(0x0);
		(void)alu_sub(rd16(ESA(0x3c)), 0, 0, 2, 0x8);
		IC(6);
		if (!cond(5)) {
			IC(1);
			goto next;
		}
	}
	/* the speed, held to the fastest: [bp-8] = dx*dx + dy*dy */
	shot_bx(0x0);
	x87_fld_m64(ESA(4));
	shot_bx(0x0);
	x87_op_m64(X87_MUL, ESA(4));
	shot_bx(0x0);
	x87_fld_m64(ESA(0xc));
	shot_bx(0x0);
	x87_op_m64(X87_MUL, ESA(0xc));
	x87_reg(6, 0xc1); /* faddp */
	x87_fst_m64(SSA(rBP - 8), 1);
	x87_fld_m64(SSA(rBP - 8));
	x87_op_m32(X87_COMP, DSA(0x1d2c));
	fpu_flags();
	IC(29);
	if (!cond(6)) {
		x87_fld_m64(SSA(rBP - 8));
		rSP = (uint16_t)alu_sub(rSP, 8, 0, 2, 0x3f);
		x87_fst_m64(SSA(rBP - 40), 1);
		IC(5);
		CALLF(0x0110, 0x0fc8, 0x0c70); /* sqrt */
		rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x0);
		x87_op_m32(X87_DIV, DSA(0x1d30));
		x87_fst_m64(SSA(rBP - 8), 1);
		shot_bx(0x0);
		x87_fld_m64(ESA(4));
		x87_op_m64(X87_DIV, SSA(rBP - 8));
		shot_bx(0x0);
		x87_fst_m64(ESA(4), 1);
		shot_bx(0x0);
		x87_fld_m64(ESA(0xc));
		x87_op_m64(X87_DIV, SSA(rBP - 8));
		shot_bx(0x0);
		x87_fst_m64(ESA(0xc), 1);
		x87_fld_m32(DSA(0x1d2c));
		x87_fst_m64(SSA(rBP - 8), 1);
		IC(30);
	}
	/* the whistle: its pitch from the speed */
	(void)alu_sub(DGW(DG_CFG_FLY_SOUND), 1, 0, 2, 0x8);
	IC(2);
	if (!cond(5)) {
		x87_fld_m64(SSA(rBP - 8));
		rSP = (uint16_t)alu_sub(rSP, 8, 0, 2, 0x3f);
		x87_fst_m64(SSA(rBP - 40), 1);
		IC(5);
		CALLF(0x0110, 0x0fc8, 0x0cec); /* sqrt */
		rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x3f);
		x87_op_m32(X87_MUL, DSA(0x1ca2));
		x87_op_m32(X87_ADD, DSA(0x1d30));
		IC(4);
		CALLF(0x0110, 0x14df, 0x0cfe); /* ftol */
		push16(rAX);
		IC(2);
		CALLF(0x0110, 0xa281, 0x0d04); /* sound */
		rCX = pop16();
		IC(1);
	}
	/* friction, gravity and wind; the speed before kept in e4dc/e4e4 */
	shot_bx(0x0);
	x87_fld_m64(ESA(4));
	x87_op_m64(X87_MUL, DSA(0xceac));
	shot_bx(0x0);
	x87_op_m64(X87_ADD, ESA(0x14));
	shot_bx(0x0);
	x87_fst_m64(ESA(0x14), 1);
	shot_bx(0x0);
	x87_fld_m64(ESA(0xc));
	x87_op_m64(X87_MUL, DSA(0xceac));
	shot_bx(0x0);
	x87_op_m64(X87_SUBR, ESA(0x1c));
	shot_bx(0x0);
	x87_fst_m64(ESA(0x1c), 1);
	shot_bx(0x0);
	x87_fld_m64(ESA(4));
	x87_fst_m64(DSA(0xe4dc), 1);
	shot_bx(0x0);
	x87_fld_m64(ESA(0xc));
	x87_fst_m64(DSA(0xe4e4), 1);
	shot_bx(0x0);
	(void)alu_sub(rd16(ESA(0x4a)), 1, 0, 2, 0x8);
	IC(54);
	if (cond(5)) {
		x87_fld_m64(DSA(0x5178));
		x87_reg(1, 0xe8); /* fld1 */
		x87_reg(6, 0xd9); /* fcompp */
		fpu_flags();
		IC(8);
		if (!cond(4)) {
			shot_bx(0x0);
			x87_fld_m64(ESA(4));
			x87_op_m64(X87_MUL, DSA(0x5178));
			shot_bx(0x0);
			x87_fst_m64(ESA(4), 1);
			shot_bx(0x0);
			x87_fld_m64(ESA(0xc));
			x87_op_m64(X87_MUL, DSA(0x5178));
			shot_bx(0x0);
			x87_fst_m64(ESA(0xc), 1);
			IC(24);
		}
		shot_bx(0x0);
		x87_fld_m64(ESA(0xc));
		x87_op_m64(X87_SUB, DSA(0xce9c));
		shot_bx(0x0);
		x87_fst_m64(ESA(0xc), 1);
		shot_bx(0x0);
		x87_fld_m64(ESA(4));
		x87_op_m64(X87_ADD, DSA(0xcea4));
		shot_bx(0x0);
		x87_fst_m64(ESA(4), 1);
		IC(24);
	} else {
		IC(1);
	}
	/* the path, pixel by pixel */
	SET_DGW(0xce9a, 0);
	SET_DGW(0x1c7e, 0);
	push_far(0x1b5a, 0x1349);
	shot_bx(0x3f);
	x87_fld_m64(ESA(0x1c));
	IC(10);
	CALLF(0x0110, 0x14df, 0x0e90); /* ftol */
	push16(rAX);
	shot_bx(0x3f);
	x87_fld_m64(ESA(0x14));
	IC(7);
	GAME_STACK_PUSHED(0x0ea6); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	push16(rAX);
	shot_bx(0x0);
	push16(rd16(ESA(2)));
	shot_bx(0x3f);
	push16(rd16(ESA(0)));
	IC(12);
	CALLF(0x182b, 0x0733, 0x0ec9); /* path_follow(x, y, x2, y2, shot_pixel) */
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	(void)alu_sub(DGW(0x1c7e), 0, 0, 2, 0x8);
	IC(3);
	if (!cond(4)) {
		/* the path was cut: the speed as it was, off the side */
		shot_bx(0x0);
		x87_fld_m64(DSA(0xe4dc));
		x87_fst_m64(ESA(4), 1);
		shot_bx(0x0);
		x87_fld_m64(DSA(0xe4e4));
		x87_fst_m64(ESA(0xc), 1);
		shot_bx(0x0);
		wr16(ESA(0x4a), 1);
		IC(20);
	} else {
		shot_bx(0x0);
		(void)alu_sub(rd16(ESA(0x4a)), 1, 0, 2, 0x8);
		IC(6);
		if (!cond(5)) {
			/* still where it was: stopped */
			shot_bx(0x0);
			rAX = rd16(ESA(0));
			SET_BPW(-14, rAX);
			x87_fild_m16(SSA(rBP - 14));
			shot_bx(0x0);
			x87_op_m64(X87_COMP, ESA(0x14));
			fpu_flags();
			IC(17);
			if (!cond(5)) {
				shot_bx(0x0);
				rAX = rd16(ESA(2));
				SET_BPW(-14, rAX);
				x87_fild_m16(SSA(rBP - 14));
				shot_bx(0x0);
				x87_op_m64(X87_COMP, ESA(0x1c));
				fpu_flags();
				IC(17);
				if (cond(4))
					goto hit_check;
			}
			shot_bx(0x0);
			wr16(ESA(0x4a), 0xffff);
			IC(5);
		}
	}
hit_check:
	(void)alu_sub(DGW(0xce98), 0, 0, 2, 0x3f);
	IC(2);
	if (!cond(4)) {
		push16(rSI);
		IC(4);
		CALL_OWN(0x2827, 0x0fa8); /* shot_hit */
		rCX = pop16();
		SET_DGW(0xce98, 0);
		IC(3);
		goto next;
	}
	(void)alu_sub(DGW(0xce9a), 0, 0, 2, 0x8);
	IC(2);
	if (!cond(5)) {
		/* inside the field: where the pixel was drawn */
		IC(1);
		shot_bx(0x3f);
		x87_fld_m64(ESA(0x1c));
		IC(6);
		GAME_STACK_PUSHED(0x11a5); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
		push16(rAX);
		shot_bx(0x3f);
		x87_fld_m64(ESA(0x14));
		IC(7);
		GAME_STACK_PUSHED(0x11bb); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
		push16(rAX);
		IC(4);
		CALL_OWN(0x1f5a, 0x11c1); /* shot_plot */
		rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
		IC(1);
		goto store_xy;
	}
	/* at an edge */
	(void)alu_sub(DGW(0x5154), 1, 0, 2, 0x8);
	IC(2);
	if (!cond(5)) {
		/* wrap: it comes in on the other side */
		rBX = rSI;
		rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
		rAX = rd16(DSA(rBX + 0xe34a));
		SET_BPW(-14, rAX);
		x87_fild_m16(SSA(rBP - 14));
		shot_bx(0x0);
		x87_fst_m64(ESA(0x14), 1);
		rBX = rSI;
		rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
		rAX = rd16(DSA(rBX + 0xe412));
		SET_BPW(-14, rAX);
		x87_fild_m16(SSA(rBP - 14));
		shot_bx(0x0);
		x87_fst_m64(ESA(0x1c), 1);
		IC(23);
		goto bounced;
	}
	/* bounce: count it, and the factor for this kind of edge */
	shot_bx(0x0);
	{
		uint32_t a = ESA(0x30);
		wr16(a, alu_inc(rd16(a), 2, 0x0));
	}
	(void)alu_sub(DGW(0x1c7a), 0, 0, 2, 0x8);
	IC(7);
	if (!cond(4)) {
		x87_reg(1, 0xe8); /* fld1 */
		x87_fst_m64(SSA(rBP - 28), 1);
		shot_bx(0x0);
		x87_fld_m64(DSA(0xe4dc));
		x87_fst_m64(ESA(4), 1);
		shot_bx(0x0);
		x87_fld_m64(DSA(0xe4e4));
		x87_fst_m64(ESA(0xc), 1);
		SET_DGW(0x1c7a, 0);
		IC(19);
	} else {
		(void)alu_sub(DGW(0x5154), 3, 0, 2, 0x8);
		IC(2);
		if (!cond(5)) {
			x87_fld_m64(DSA(0x1d34));
			x87_fst_m64(SSA(rBP - 28), 1);
			IC(4);
		} else {
			(void)alu_sub(DGW(0x5154), 2, 0, 2, 0x8);
			IC(2);
			if (!cond(5)) {
				x87_fld_m64(DSA(0x1d3c));
				IC(2);
			} else {
				x87_fld_m64(DSA(0x1d44));
				IC(1);
			}
			x87_fst_m64(SSA(rBP - 28), 1);
			IC(2);
		}
	}
	shot_bx(0x0);
	(void)alu_sub(rd16(ESA(0x30)), 6, 0, 2, 0x3f);
	IC(6);
	if (!cond(14)) {
		/* after six bounces each one takes more */
		shot_bx(0x0);
		x87_fld_m64(ESA(0x32));
		x87_op_m64(X87_MUL, SSA(rBP - 28));
		x87_fst_m64(SSA(rBP - 28), 1);
		shot_bx(0x0);
		x87_fld_m64(ESA(0x32));
		x87_op_m64(X87_MUL, DSA(0x1d24));
		shot_bx(0x3f);
		x87_fst_m64(ESA(0x32), 1);
		IC(20);
	}
	push16(0x14);
	push16(0x3e8);
	IC(3);
	CALLF(0x4681, 0x0007, 0x10e7); /* sound */
	rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = rd16(DSA(rBX + 0xe34a));
	SET_BPW(-14, rAX);
	x87_fild_m16(SSA(rBP - 14));
	shot_bx(0x0);
	x87_fst_m64(ESA(0x14), 1);
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = rd16(DSA(rBX + 0xe412));
	SET_BPW(-14, rAX);
	x87_fild_m16(SSA(rBP - 14));
	shot_bx(0x0);
	x87_fst_m64(ESA(0x1c), 1);
	(void)alu_sub(DGW(0xce9a), 1, 0, 2, 0x8);
	IC(25);
	if (!cond(5)) {
		shot_bx(0x0);
		x87_fld_m64(ESA(4));
		x87_op_m64(X87_MUL, SSA(rBP - 28));
		shot_bx(0x0);
		x87_fst_m64(ESA(4), 1);
		IC(13);
		goto bounced;
	}
	(void)alu_sub(DGW(0xce9a), 2, 0, 2, 0x8);
	IC(2);
	if (!cond(5)) {
		shot_bx(0x0);
		x87_fld_m64(ESA(0xc));
		x87_op_m64(X87_MUL, SSA(rBP - 28));
		shot_bx(0x0);
		x87_fst_m64(ESA(0xc), 1);
		IC(12);
	}
bounced:
	SET_DGW(0xce9a, 0);
	IC(2);
store_xy:
	/* the pixel it is at now */
	shot_bx(0x3f);
	x87_fld_m64(ESA(0x14));
	IC(6);
	GAME_STACK_PUSHED(0x11d9); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	shot_bx_dx();
	wr16(ESA(0), rAX);
	shot_bx(0x3f);
	x87_fld_m64(ESA(0x1c));
	IC(11);
	GAME_STACK_PUSHED(0x11fc); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	shot_bx_dx();
	wr16(ESA(2), rAX);
	rDX = DGW(0x1c82);
	rAX = DGW(0x1c80);
	IC(8);
	/* tell the things waiting on the shot: a list of records, +4 the
	 * routine, +0c the next */
	for (;;) {
		SET_BPW(-10, rDX);
		SET_BPW(-12, rAX);
		rAX = BPW(-12);
		rAX = (uint16_t)alu_logic(rAX | BPW(-10), 2, 0x3f);
		IC(5);
		if (!cond(5))
			break;
		LOOP(0x1214);
		push16(BPW(-10));
		push16(BPW(-12));
		push16(rSI);
		les_bx(-12);
		IC(5);
		CALLF_ESBX(4, 0x1222);
		rSP = (uint16_t)alu_add(rSP, 6, 0, 2, 0x0);
		les_bx(-12);
		rDX = rd16(ESA(0xe));
		rAX = rd16(ESA(0xc));
		IC(4);
	}
	/* its weapon's hit routine */
	shot_bx(0x0);
	rAX = rd16(ESA(0x50));
	rAX = (uint16_t)alu_logic(rAX | rd16(ESA(0x52)), 2, 0x8);
	IC(7);
	if (!cond(4)) {
		push16(rSI);
		shot_bx(0x3f);
		IC(6);
		CALLF_ESBX(0x50, 0x1263);
		rCX = pop16();
		rAX = (uint16_t)alu_logic(rAX, 2, 0x8);
		IC(3);
		if (!cond(4)) {
			push16(rSI);
			shot_bx(0x1e);
			rBX = rd16(ESA(0x26));
			rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x21);
			IC(8);
			CALLF_DSBX(0x120a, 0x127f); /* its weapon's explosion */
			rCX = pop16();
			IC(1);
		}
	}
next:
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
next_check:
	(void)alu_sub(rSI, DGW(0x1c7c), 0, 2, 0x30);
	IC(2);
	if (!cond(13)) {
		IC(1);
		LOOP(0x0b5c);
		goto shot;
	}
	(void)alu_sub(DGW(0x1c78), 0, 0, 2, 0x3f);
	IC(2);
	if (!cond(4)) {
		IC(2);
		goto out;
	}
	/* no shot left: the next round's edges */
	(void)alu_sub(DGW(DG_CFG_FLY_SOUND), 0, 0, 2, 0x3f);
	IC(2);
	if (!cond(4)) {
		IC(1);
		CALLF(0x4681, 0x0168, 0x12a0); /* nosound */
	}
	(void)alu_sub(DGW(DG_CFG_ELASTIC), 7, 0, 2, 0x3f);
	IC(2);
	if (!cond(5)) {
		push16(6);
		IC(2);
		CALLF(0x2d09, 0x048b, 0x12ae); /* random(6) */
		rCX = pop16();
		SET_DGW(0x5154, rAX);
		IC(2);
	}
	IC(1);
	CALLF(0x234a, 0x0765, 0x12b7); /* sky_palette */
	(void)alu_sub(DGW(0x5154), 1, 0, 2, 0x3f);
	IC(2);
	if (!cond(5)) {
		SET_DGW(0x510e, 1);
		IC(2);
	} else {
		SET_DGW(0x510e, 0);
		IC(1);
	}
	push16(DGW(0xef2c));
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x12d5);
	rCX = pop16();
	rAX = DGW(0xef38);
	rAX = (uint16_t)alu_add(rAX, 2, 0, 2, 0x0);
	rDI = rAX;
	rAX = DGW(0xef3c);
	rAX = (uint16_t)alu_add(rAX, 2, 0, 2, 0x0);
	SET_BPW(-16, rAX);
	rAX = DGW(0xef40);
	rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x0);
	SET_BPW(-18, rAX);
	rAX = DGW(0xef42);
	rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x3f);
	SET_BPW(-20, rAX);
	/* the border: two lines across and two down */
	push16(DGW(0x6e2a));
	push16(BPW(-18));
	push16(BPW(-16));
	push16(BPW(-20));
	IC(18);
	CALLF_PTR(0xef0c, 0x130a);
	rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	push16(rDI);
	push16(BPW(-18));
	push16(BPW(-20));
	IC(6);
	CALLF_PTR(0xef10, 0x131c);
	rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	push16(rDI);
	push16(BPW(-16));
	push16(BPW(-20));
	IC(6);
	CALLF_PTR(0xef0c, 0x132e);
	rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x3f);
	push16(DGW(0x6e2a));
	push16(rDI);
	push16(BPW(-18));
	push16(BPW(-16));
	IC(6);
	CALLF_PTR(0xef10, 0x1340);
	rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x3f);
	IC(1);
	IC(1);
out:
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* es:bx = the record of the current shot [e4da] (rax = its offset) */
static inline void cur_bx(int fm)
{
	uint32_t a = DSA(0xceb8);
	rAX = (uint16_t)alu_imul(DGW(0xe4da), 0x6c, 2, 0x0);
	rBX = rd16(a);
	sES = rd16(a + 2);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, fm);
}

/* the same with the offset in dx (rax kept) */
static inline void cur_bx_dx(void)
{
	uint32_t a = DSA(0xceb8);
	rDX = (uint16_t)alu_imul(DGW(0xe4da), 0x6c, 2, 0x0);
	rBX = rd16(a);
	sES = rd16(a + 2);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
}

/* the shot stops at (si, di): 211c, then 2228(x, y); ce98 = 1 */
#define SHOT_STOPS(r1, r2)                                                          \
	do {                                                                        \
		IC(3);                                                              \
		CALL_OWN(0x211c, r1);                                               \
		push16(rDI);                                                        \
		push16(rSI);                                                        \
		IC(5);                                                              \
		CALL_OWN(0x2228, r2);                                               \
		rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);                         \
		SET_DGW(0xce98, 1);                                                 \
	} while (0)

/* call shot_plot(a, b) with the two words pushed in that order */
#define SHOT_PLOT(a, b, n, ret, fm)                                                 \
	do {                                                                        \
		push16(a);                                                          \
		push16(b);                                                          \
		IC(n);                                                              \
		CALL_OWN(0x1f5a, ret);                                              \
		rSP = (uint16_t)alu_add(rSP, 4, 0, 2, fm);                          \
	} while (0)

/* 1b5a:1349 int shot_pixel(int x, int y): one pixel of the current shot's
 * path (called back by 182b:0733). Off the sides or the top the field's
 * edges decide (wrap, bounce, stop); on the field, what is at the pixel:
 * the sky goes on (and draws the trail), a tank (colours 0x50..0x68) is
 * hit, the ground stops it, unless its weapon digs or rolls. Returns 0 to
 * end the path there, 1 to go on. */
int rw_shot_pixel(void)
{
	enter(8);
	push16(rSI);
	push16(rDI);
	rSI = BPW(6);
	rDI = BPW(8);
	STACK_CHECK(7, 0x1360);
	(void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x30);
	IC(2);
	if (!cond(12)) {
		(void)alu_sub(rSI, DGW(0xef3c), 0, 2, 0x38);
		IC(2);
		if (!cond(15)) {
			IC(1);
			goto top;
		}
	}
	/* off a side */
	(void)alu_sub(DGW(0x5154), 0, 0, 2, 0x8);
	IC(2);
	if (!cond(5)) {
		/* open sides: gone once past the margin */
		rAX = DGW(0xef42);
		rAX = (uint16_t)alu_sub(rAX, DGW(DG_CFG_EDGES_EXTEND), 0, 2, 0x0);
		(void)alu_sub(rAX, rSI, 0, 2, 0x3f);
		IC(4);
		if (!cond(15)) {
			rAX = DGW(0xef3c);
			rAX = (uint16_t)alu_add(rAX, DGW(DG_CFG_EDGES_EXTEND), 0, 2, 0x0);
			(void)alu_sub(rAX, rSI, 0, 2, 0x3f);
			IC(4);
			if (cond(13)) {
				IC(1);
				goto top;
			}
		}
		IC(3);
		CALL_OWN(0x211c, 0x1391);
		IC(3);
		CALL_OWN(0x2337, 0x1396);
		SET_DGW(0xce98, 1);
		IC(2);
		goto stop;
	}
	(void)alu_sub(DGW(0x5154), 5, 0, 2, 0x3f);
	IC(2);
	if (!cond(5)) {
		SHOT_STOPS(0x13ad, 0x13b4);
		IC(3);
		IC(1);
		goto stop;
	}
	(void)alu_sub(DGW(0x5154), 1, 0, 2, 0x8);
	IC(2);
	if (!cond(5)) {
		/* wrap: in at the other side */
		(void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x3f);
		IC(2);
		if (!cond(13)) {
			push16(rDI);
			push16(DGW(0xef3c));
			IC(3);
		} else {
			push16(rDI);
			push16(DGW(0xef42));
			IC(2);
		}
		IC(3);
		CALL_OWN(0x1f5a, 0x13dd);
		rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
		IC(2);
	} else {
		/* bounce: back from the side it reached */
		(void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x3f);
		IC(2);
		if (!cond(13)) {
			push16(rDI);
			push16(DGW(0xef42));
			IC(3);
		} else {
			push16(rDI);
			push16(DGW(0xef3c));
			IC(2);
		}
		IC(3);
		CALL_OWN(0x1f5a, 0x13f9);
		rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
		IC(1);
	}
	SET_DGW(0xce9a, 1);
	IC(1);
	IC(1);
	goto stop;

top:
	(void)alu_sub(rDI, DGW(0xef40), 0, 2, 0x30);
	IC(2);
	if (!cond(13)) {
		/* above the top */
		(void)alu_sub(DGW(0x5154), 0, 0, 2, 0x8);
		IC(2);
		if (!cond(4)) {
			(void)alu_sub(DGW(0x5154), 1, 0, 2, 0x8);
			IC(2);
			if (!cond(4)) {
				(void)alu_sub(DGW(0x5154), 5, 0, 2, 0x3f);
				IC(2);
				if (!cond(5)) {
					SHOT_STOPS(0x1425, 0x142c);
					IC(3);
				} else {
					SHOT_PLOT(DGW(0xef40), rSI, 5, 0x1441, 0x0);
					SET_DGW(0xce9a, 2);
					IC(2);
				}
				IC(1);
				goto stop;
			}
		}
		(void)alu_sub(DGW(0x50d8), 0, 0, 2, 0x3f);
		IC(2);
		if (!cond(4)) {
			SHOT_STOPS(0x145b, 0x1462);
			IC(2);
		}
	}
	(void)alu_sub(rDI, DGW(0xef38), 0, 2, 0x30);
	IC(2);
	if (!cond(13)) {
		IC(1);
		goto on_field;
	}
	/* below the bottom */
	(void)alu_sub(DGW(0x5154), 0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto bottom_stops;
	(void)alu_sub(DGW(0x5154), 3, 0, 2, 0x8);
	IC(2);
	if (!cond(4)) {
		(void)alu_sub(DGW(0x5154), 4, 0, 2, 0x3f);
		IC(2);
		if (cond(5))
			goto bottom_stops;
	}
	(void)alu_sub(rDI, DGW(0xef38), 0, 2, 0x28);
	IC(2);
	if (!cond(5)) {
		/* on the bottom row: a slow shot stops */
		x87_fld_m64(DSA(0x1d4c));
		x87_op_m64(X87_COMP, DSA(0xe4e4));
		x87_fstsw_m(SSA(rBP - 2));
		rAX = BPW(-2);
		exec_sahf();
		IC(7);
		if (!cond(3)) {
			x87_fld_m64(DSA(0xe4e4));
			x87_op_m32(X87_COMP, DSA(0x1cf2));
			x87_fstsw_m(SSA(rBP - 2));
			rAX = BPW(-2);
			exec_sahf();
			IC(7);
			if (!cond(3)) {
				SHOT_STOPS(0x14c0, 0x14c7);
				IC(3);
				goto stop;
			}
		}
	}
	(void)alu_sub(rDI, DGW(0xef38), 0, 2, 0x3f);
	IC(2);
	if (!cond(14)) {
		SHOT_PLOT(DGW(0xef38), rSI, 5, 0x14e3, 0x0);
		SET_DGW(0xce9a, 2);
		IC(3);
		goto stop;
	}
	IC(1);
	goto on_field;
bottom_stops:
	SHOT_STOPS(0x14f6, 0x14fd);
	IC(3);
	goto stop;

on_field:
	(void)alu_sub(rDI, DGW(0xef40), 0, 2, 0x30);
	IC(2);
	if (!cond(13)) {
		IC(1);
		goto beside;
	}
	(void)alu_sub(DGW(0xef42), rSI, 0, 2, 0x38);
	IC(2);
	if (!cond(14)) {
		IC(1);
		goto beside;
	}
	(void)alu_sub(rSI, DGW(0xef3c), 0, 2, 0x3f);
	IC(2);
	if (!cond(14)) {
		IC(1);
		goto beside;
	}
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF_PTR(0xeef8, 0x152a); /* getpixel */
	rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
	SET_BPW(-4, rAX);
	(void)alu_sub(BPW(-4), 0x69, 0, 2, 0x30);
	IC(4);
	if (!cond(12)) {
		IC(2);
		goto sky; /* 0x69 and up: the sky */
	}
	(void)alu_sub(BPW(-4), 0x50, 0, 2, 0x30);
	IC(2);
	if (!cond(12)) {
		IC(1);
		goto ground_or_tank;
	}
	/* below 0x50: a tank's colour, 8 to a tank */
	rAX = BPW(-4);
	rBX = 8;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) {
		IC(3);
		BAIL_RW(0x1549);
	}
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x0);
	SET_DGW(0xe1e6, sDS);
	SET_DGW(0xe1e4, rAX);
	rAX = BPW(-4);
	rBX = 8;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, rBX, 2))) {
		IC(11);
		BAIL_RW(0x1560);
	}
	(void)alu_sub(rDX, 5, 0, 2, 0x8);
	IC(14);
	if (!cond(4)) {
		IC(1);
		goto ground_or_tank;
	}
	SET_DGW(0xe1e8, 1);
	rDX = DGW(0xe1e6);
	rAX = DGW(0xe1e4);
	(void)alu_sub(rDX, DGW(0x5184), 0, 2, 0x8);
	IC(5);
	if (cond(5) || ((void)alu_sub(rAX, DGW(DG_CUR_TANK), 0, 2, 0x8), IC(2), !cond(4))) {
		/* not its own tank: a tank whose shield takes it whole is not hit */
		les_bx_ds(0xe1e4);
		rDX = ESW(0xc8);
		rAX = ESW(0xc6);
		(void)alu_sub(rDX, DGW(0x61d2), 0, 2, 0x8);
		IC(5);
		if (!cond(5)) {
			(void)alu_sub(rAX, DGW(0x61d0), 0, 2, 0x3f);
			IC(2);
			if (!cond(5)) {
				SET_DGW(0xe1e6, 0);
				SET_DGW(0xe1e4, 0);
				SET_DGW(0xe1e8, 0);
				IC(4);
				goto go_on;
			}
		}
	}
	rDX = DGW(0xe1e6);
	rAX = DGW(0xe1e4);
	(void)alu_sub(rDX, DGW(0x5184), 0, 2, 0x8);
	IC(4);
	if (!cond(5)) {
		(void)alu_sub(rAX, DGW(DG_CUR_TANK), 0, 2, 0x8);
		IC(2);
		if (cond(4))
			goto ground_or_tank;
	}
	/* another tank: its shield's kind */
	les_bx_ds(0xe1e4);
	les_bx_es(0xc6);
	(void)alu_logic(rd8(LIN(sES, (uint16_t)(rBX + 0xc))) & 1, 1, 0x3f);
	IC(4);
	if (!cond(4)) {
		/* it bounces off */
		rDX = DGW(0xe1e6);
		rAX = DGW(0xe1e4);
		SET_BPW(-6, rDX);
		SET_BPW(-8, rAX);
		SET_DGW(0xe1e6, 0);
		SET_DGW(0xe1e4, 0);
		SET_DGW(0xe1e8, 0);
		SHOT_PLOT(rDI, rSI, 12, 0x15fb, 0x3f);
		push16(rDI);
		push16(rSI);
		push16(BPW(-6));
		push16(BPW(-8));
		IC(8);
		CALL_OWN(0x2487, 0x160b);
		rSP = (uint16_t)alu_add(rSP, 8, 0, 2, 0x3f);
		IC(2);
		goto out;
	}
	les_bx_ds(0xe1e4);
	les_bx_es(0xc6);
	(void)alu_logic(rd8(LIN(sES, (uint16_t)(rBX + 0xc))) & 8, 1, 0x3f);
	IC(4);
	if (!cond(4)) {
		push16(DGW(0xe4da));
		push16(DGW(0xe1e6));
		push16(DGW(0xe1e4));
		IC(6);
		CALL_OWN(0x273e, 0x1634);
		rSP = (uint16_t)alu_add(rSP, 6, 0, 2, 0x0);
		IC(2);
		goto stop;
	}

ground_or_tank: /* 163a */
	rDX = DGW(0xe1e6);
	rAX = DGW(0xe1e4);
	(void)alu_sub(rDX, DGW(0x5184), 0, 2, 0x8);
	IC(4);
	if (!cond(5)) {
		(void)alu_sub(rAX, DGW(DG_CUR_TANK), 0, 2, 0x8);
		IC(2);
		if (!cond(5)) {
			(void)alu_sub(DGW(0xe1e8), 1, 0, 2, 0x8);
			IC(2);
			if (!cond(5)) {
				/* its own tank, just left: go on */
				IC(1);
				SET_DGW(0xe1e6, 0);
				SET_DGW(0xe1e4, 0);
				SET_DGW(0xe1e8, 0);
				IC(3);
				IC(1);
				goto sky;
			}
		}
	}
	(void)alu_sub(DGW(DG_CFG_TUNNELLING), 0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto hits;
	rAX = DGW(0xe1e4);
	rAX = (uint16_t)alu_logic(rAX | DGW(0xe1e6), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto hits;
	cur_bx(0x0);
	(void)alu_sub(rd16(ESA(0x4a)), 0, 0, 2, 0x3f);
	IC(6);
	if (cond(4))
		goto hits;
	(void)alu_sub(DGW(0x1c76), 0, 0, 2, 0x3f);
	IC(2);
	if (cond(4)) {
		/* the ground slows it: on if still fast */
		SET_DGW(0x1c7e, 1);
		x87_fld_m32(DSA(0x1d54));
		x87_op_m64(X87_MUL, DSA(0xe4dc));
		x87_fst_m64(DSA(0xe4dc), 1);
		x87_fld_m32(DSA(0x1d54));
		x87_op_m64(X87_MUL, DSA(0xe4e4));
		x87_fst_m64(DSA(0xe4e4), 1);
		x87_fld_m64(DSA(0xe4e4));
		x87_op_m64(X87_MUL, DSA(0xe4e4));
		x87_fld_m64(DSA(0xe4dc));
		x87_op_m64(X87_MUL, DSA(0xe4dc));
		x87_reg(6, 0xc1); /* faddp */
		x87_op_m32(X87_COMP, DSA(0x1d58));
		x87_fstsw_m(SSA(rBP - 2));
		rAX = BPW(-2);
		exec_sahf();
		IC(18);
		if (cond(3)) {
			/* through: the pixel becomes sky */
			push16(rDI);
			push16(rSI);
			IC(3);
			CALLF(0x33d2, 0x1519, 0x1707); /* sky_point */
			rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x3f);
			push16(rSI);
			push16(rSI);
			IC(4);
			CALLF(0x173c, 0x0104, 0x1711);
			rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x3f);
			IC(2);
			goto go_on;
		}
		SHOT_STOPS(0x16eb, 0x16f2);
		IC(2);
		goto stop;
	}
hits:
	SHOT_STOPS(0x1686, 0x168d);
	IC(3);
	goto stop;

beside: /* 1766, by way of 172b */
	(void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x30);
	IC(2);
	if (!cond(12)) {
		(void)alu_sub(rSI, DGW(0xef3c), 0, 2, 0x38);
		IC(2);
		if (cond(14))
			goto sky;
	}
	(void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x30);
	IC(2);
	if (!cond(13)) {
		(void)alu_sub(rDI, DGW(0xceb4), 0, 2, 0x3f);
		IC(2);
		if (cond(15))
			goto beside_stops;
	}
	(void)alu_sub(rSI, DGW(0xef3c), 0, 2, 0x38);
	IC(2);
	if (cond(14))
		goto sky;
	(void)alu_sub(rDI, DGW(0xceb6), 0, 2, 0x3f);
	IC(2);
	if (cond(14))
		goto sky;
beside_stops:
	SHOT_STOPS(0x1754, 0x175b);
	IC(3);
	LOOP(0x16fb);
	goto stop;

sky: /* 1766: on through the sky; the whistle falls with height */
	(void)alu_sub(DGW(DG_CFG_FLY_SOUND), 2, 0, 2, 0x8);
	IC(2);
	if (!cond(5)) {
		rAX = DGW(0xce96);
		rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x0);
		rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
		SET_BPW(-4, rAX);
		SET_BPW(-4, alu_add(BPW(-4), 0x3e8, 0, 2, 0x0));
		(void)alu_sub(BPW(-4), 0x32, 0, 2, 0x3f);
		IC(7);
		if (!cond(3)) {
			SET_BPW(-4, 0x32);
			IC(1);
		}
		push16(BPW(-4));
		IC(2);
		CALLF(0x0110, 0xa281, 0x1790); /* sound */
		rCX = pop16();
		IC(1);
	}
	/* a weapon that acts in flight (+24) */
	cur_bx(0x0);
	(void)alu_sub(rd16(ESA(0x24)), 0, 0, 2, 0x8);
	IC(6);
	if (!cond(5)) {
		IC(1);
		goto plain;
	}
	cur_bx(0x0);
	rAX = rd16(ESA(0x24));
	(void)alu_sub(rAX, DGW(0xd54e), 0, 2, 0x8);
	IC(7);
	if (cond(4)) {
		cur_bx(0x0);
		(void)alu_sub(rd16(ESA(0x46)), rDI, 0, 2, 0x3f);
		IC(6);
		if (!cond(4)) {
			IC(3);
			goto go_on;
		}
		push16(rDI);
		push16(rSI);
		push16(DGW(0xe4da));
		IC(4);
		CALLF(0x3cbc, 0x022c, 0x17e0);
		rSP = (uint16_t)alu_add(rSP, 6, 0, 2, 0x0);
		SET_BPW(-4, rAX);
		rAX = (uint16_t)alu_logic(rAX, 2, 0x3f);
		IC(4);
		if (cond(4)) {
			IC(1);
			IC(1);
			goto go_on;
		}
		cur_bx(0x0);
		wr16(ESA(0x24), 0);
		cur_bx(0x0);
		wr16(ESA(0x4e), 0x1f60);
		wr16(ESA(0x4c), 0x0c30);
		cur_bx(0x0);
		rAX = BPW(-4);
		wr16(ESA(0x66), rAX);
		cur_bx(0x0);
		wr16(ESA(0x68), 0);
		cur_bx(0x3f);
		wr16(ESA(0x6a), 1);
		SHOT_PLOT(rDI, rSI, 32, 0x1852, 0x0);
		IC(2);
		LOOP(0x16fb);
		goto stop;
	}
	IC(1);
	cur_bx(0x0);
	rAX = rd16(ESA(0x24));
	(void)alu_sub(rAX, DGW(0xd550), 0, 2, 0x8);
	IC(7);
	if (cond(4)) {
		cur_bx(0x0);
		(void)alu_sub(rd16(ESA(0x44)), rSI, 0, 2, 0x3f);
		IC(6);
		if (!cond(4)) {
			IC(3);
			goto go_on;
		}
		cur_bx(0x0);
		wr16(ESA(0x24), 0);
		cur_bx(0x0);
		wr16(ESA(0x4e), 0x1f60);
		wr16(ESA(0x4c), 0x099c);
		cur_bx(0x0);
		wr16(ESA(0x66), 0);
		cur_bx(0x0);
		(void)alu_sub(rd16(ESA(0x46)), rDI, 0, 2, 0x38);
		IC(22);
		if (cond(14)) {
			rAX = 1;
			IC(1);
		} else {
			rAX = 0xffff;
			IC(2);
		}
		cur_bx_dx();
		wr16(ESA(0x68), rAX);
		cur_bx(0x3f);
		wr16(ESA(0x6a), 1);
		SHOT_PLOT(rDI, rSI, 15, 0x1909, 0x0);
		IC(2);
		LOOP(0x16fb);
		goto stop;
	}
	IC(1);
	cur_bx(0x0);
	rAX = rd16(ESA(0x24));
	(void)alu_sub(rAX, DGW(0xd54a), 0, 2, 0x3f);
	IC(7);
	if (!cond(4)) {
		IC(1);
		IC(1);
		goto go_on;
	}
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF(0x1f60, 0x0001, 0x1932);
	rSP = (uint16_t)alu_add(rSP, 4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic(rAX, 2, 0x3f);
	IC(3);
	if (!cond(5)) {
		IC(1);
		IC(1);
		goto go_on;
	}
	cur_bx(0x0);
	wr16(ESA(0x24), 0);
	cur_bx(0x0);
	wr16(ESA(0x4e), 0x1f60);
	wr16(ESA(0x4c), 0x099c);
	cur_bx(0x0);
	(void)alu_sub(rd16(ESA(0x44)), rSI, 0, 2, 0x38);
	IC(17);
	if (cond(14)) {
		rAX = 1;
		IC(1);
	} else {
		rAX = 0xffff;
		IC(2);
	}
	cur_bx_dx();
	wr16(ESA(0x66), rAX);
	cur_bx(0x0);
	(void)alu_sub(rd16(ESA(0x46)), rDI, 0, 2, 0x38);
	IC(11);
	if (cond(14)) {
		rAX = 1;
		IC(1);
	} else {
		rAX = 0xffff;
		IC(2);
	}
	cur_bx_dx();
	wr16(ESA(0x68), rAX);
	cur_bx(0x3f);
	wr16(ESA(0x6a), 2);
	SHOT_PLOT(rDI, rSI, 15, 0x19d5, 0x0);
	IC(2);
	LOOP(0x16fb);
	goto stop;

plain: /* 19dd: a shot that waits for a place */
	cur_bx(0x0);
	rAX = rd16(ESA(0x4c));
	rAX = (uint16_t)alu_logic(rAX | rd16(ESA(0x4e)), 2, 0x3f);
	IC(7);
	if (cond(4))
		goto go_on;
	cur_bx(0x0);
	(void)alu_sub(rd16(ESA(0x44)), rSI, 0, 2, 0x3f);
	IC(6);
	if (cond(5))
		goto go_on;
	cur_bx(0x0);
	(void)alu_sub(rd16(ESA(0x46)), rDI, 0, 2, 0x3f);
	IC(6);
	if (cond(5))
		goto go_on;
	SHOT_STOPS(0x1a1c, 0x1a23);
	IC(3);
	LOOP(0x16fb);
	goto stop;

stop: /* 16fb */
	rAX = (uint16_t)alu_logic(0, 2, 0x3f);
	IC(2);
	goto out;
go_on: /* 1a32 */
	rAX = 1;
	IC(2);
out:
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 1b5a:1f5a void shot_plot(int x, int y): the current shot's trail moves to
 * (x, y): with trails off its old pixel (e34a/e412) is put back (1c8a),
 * the field's edges drawn again where it crossed them. */
int rw_shot_plot(void)
{
	enter(6);
	push16(rSI);
	push16(rDI);
	rSI = BPW(6);
	STACK_CHECK(6, 0x1f6e);
#define CUR2(fm) (rBX = DGW(0xe4da), rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, fm))
	CUR2(0x0);
	rAX = rd16(DSA(rBX + 0xe412));
	(void)alu_sub(rAX, DGW(0xef40), 0, 2, 0x30);
	IC(5);
	if (cond(13)) {
		CUR2(0x0);
		rAX = rd16(DSA(rBX + 0xe412));
		IC(3);
	} else {
		rAX = DGW(0xef40);
		rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
		IC(3);
	}
	SET_BPW(-2, rAX);
	rAX = BPW(8);
	(void)alu_sub(rAX, DGW(0xef40), 0, 2, 0x30);
	IC(4);
	if (cond(13)) {
		rDI = BPW(8);
		IC(1);
	} else {
		rAX = DGW(0xef40);
		rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
		rDI = rAX;
		IC(4);
	}
	CUR2(0x0);
	rAX = rd16(DSA(rBX + 0xe34a));
	(void)alu_sub(rAX, DGW(0xef42), 0, 2, 0x30);
	IC(5);
	if (!cond(13)) {
		rAX = DGW(0xef42);
		rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
		SET_BPW(-4, rAX);
		IC(4);
	} else {
		CUR2(0x0);
		rAX = rd16(DSA(rBX + 0xe34a));
		(void)alu_sub(rAX, DGW(0xef3c), 0, 2, 0x38);
		IC(5);
		if (cond(14)) {
			CUR2(0x0);
			rAX = rd16(DSA(rBX + 0xe34a));
			IC(3);
		} else {
			rAX = DGW(0xef3c);
			rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
			IC(3);
		}
		SET_BPW(-4, rAX);
		IC(1);
	}
	(void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x30);
	IC(2);
	if (!cond(13)) {
		rAX = DGW(0xef42);
		rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
		SET_BPW(-6, rAX);
		IC(4);
	} else {
		(void)alu_sub(rSI, DGW(0xef3c), 0, 2, 0x38);
		IC(2);
		if (!cond(14)) {
			rAX = DGW(0xef3c);
			rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
			SET_BPW(-6, rAX);
			IC(4);
		} else {
			SET_BPW(-6, rSI);
			IC(1);
		}
	}
	(void)alu_sub(DGW(0x514e), 0, 0, 2, 0x8);
	IC(2);
	if (!cond(4)) {
		IC(1);
		goto move;
	}
	CUR2(0x0);
	(void)alu_sub(rd16(DSA(rBX + 0xe34a)), 0, 0, 2, 0x8);
	IC(4);
	if (cond(5))
		goto redraw;
	CUR2(0x0);
	(void)alu_sub(rd16(DSA(rBX + 0xe412)), 0, 0, 2, 0x3f);
	IC(4);
	if (cond(5))
		goto redraw;
	/* the first pixel: the edges in the border colour */
	push16(DGW(0xef26));
	push16(rDI);
	push16(1);
	IC(4);
	CALLF_PTR(0xeef4, 0x2031);
	rSP = (uint16_t)alu_add(rSP, 6, 0, 2, 0x1);
	push16(DGW(0xef26));
	push16(rDI);
	rAX = DGW(0xef3e);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
	push16(rAX);
	IC(7);
	CALLF_PTR(0xeef4, 0x2042);
	rSP = (uint16_t)alu_add(rSP, 6, 0, 2, 0x0);
	push16(DGW(0xef26));
	rAX = DGW(0xef40);
	rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(-6));
	IC(7);
	CALLF_PTR(0xeef4, 0x2057);
	rSP = (uint16_t)alu_add(rSP, 6, 0, 2, 0x0);
	IC(2);
	goto move;
redraw:
	(void)alu_sub(BPW(-2), rDI, 0, 2, 0x3f);
	IC(2);
	if (!cond(4)) {
		push16(DGW(0xef26));
		push16(rDI);
		push16(1);
		IC(4);
		CALLF_PTR(0xeef4, 0x206c);
		rSP = (uint16_t)alu_add(rSP, 6, 0, 2, 0x1);
		push16(DGW(0xef26));
		push16(rDI);
		rAX = DGW(0xef3e);
		rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
		push16(rAX);
		IC(7);
		CALLF_PTR(0xeef4, 0x207d);
		rSP = (uint16_t)alu_add(rSP, 6, 0, 2, 0x3f);
		push16(DGW(0xef2c));
		push16(BPW(-2));
		push16(1);
		IC(5);
		CALLF_PTR(0xeef4, 0x208d);
		rSP = (uint16_t)alu_add(rSP, 6, 0, 2, 0x1);
		push16(DGW(0xef2c));
		push16(BPW(-2));
		rAX = DGW(0xef3e);
		rAX = (uint16_t)alu_dec(rAX, 2, 0x3e);
		push16(rAX);
		IC(7);
		CALLF_PTR(0xeef4, 0x20a0);
		rSP = (uint16_t)alu_add(rSP, 6, 0, 2, 0x0);
		IC(1);
	}
	rAX = BPW(-4);
	(void)alu_sub(rAX, BPW(-6), 0, 2, 0x8);
	IC(3);
	if (!cond(4)) {
		push16(DGW(0xef26));
		rAX = DGW(0xef40);
		rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x3f);
		push16(rAX);
		push16(BPW(-6));
		IC(6);
		CALLF_PTR(0xeef4, 0x20bd);
		rSP = (uint16_t)alu_add(rSP, 6, 0, 2, 0x0);
		push16(DGW(0xef2c));
		rAX = DGW(0xef40);
		rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x3f);
		push16(rAX);
		push16(BPW(-4));
		IC(7);
		CALLF_PTR(0xeef4, 0x20d2);
		rSP = (uint16_t)alu_add(rSP, 6, 0, 2, 0x0);
		IC(1);
	}
move:
	CUR2(0x0);
	(void)alu_sub(rd16(DSA(rBX + 0xe34a)), rSI, 0, 2, 0x3f);
	IC(4);
	if (!cond(5)) {
		CUR2(0x0);
		rAX = rd16(DSA(rBX + 0xe412));
		(void)alu_sub(rAX, BPW(8), 0, 2, 0x3f);
		IC(5);
		if (!cond(5)) {
			IC(1);
			goto out;
		}
	}
	push16(0);
	push16(BPW(8));
	push16(rSI);
	IC(4);
	CALLF_PTR(0x1c8a, 0x20fc);
	rSP = (uint16_t)alu_add(rSP, 6, 0, 2, 0x0);
	CUR2(0x0);
	wr16(DSA(rBX + 0xe34a), rSI);
	CUR2(0x3f);
	rAX = BPW(8);
	wr16(DSA(rBX + 0xe412), rAX);
	IC(9);
out:
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
#undef CUR2
}
