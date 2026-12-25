/*
 * Stage 35: the play of a round in simultaneous play as real C functions
 * (the turn module, 3359): the round's loop, the people's keys, and a
 * computer player's step. They call the rest of the game, still translated
 * code, through src/game_call.h, and keep the machine as the original's code
 * does at each call and loop end: SI, DI, BP and the stack, the registers the
 * original sets before a call (rAX, rBX ... below), and the flags of its
 * compares (game_cmp(), with the translated code's masks). What the data the
 * functions use is for is read from how the game uses it (inferred where it
 * says so).
 */
#include "rewrite_impl.h"
#include "game.h"
#include "game_call.h"
#include "tank.h"
#include "dg_names.h"

#define DG_KEYS 0xe2c8        /* each tank's six keys (signed bytes), 12 bytes a tank */
#define DG_KEYS_PRESSED 0xeca2   /* the key each player's last press was, a word a player (0x16 bytes) */
#define DG_STEPPERS 0xec8c    /* the computer players in play, by tank number */
#define DG_STEPPER_COUNT 0xeca0
#define DG_NEXT_STEPPER 0x6218 /* the one whose step was last */
#define DG_KIND_ROUTINES 0x026a /* each computer player kind's routine (a far pointer, 16 bytes a kind) */
#define DG_QUIT 0xe1e2        /* set when the game is to end (24b1:0e84 then runs) */
#define DG_ROUND_END 0x50f6   /* set to end the round */
#define DG_LAST_KEY 0xecb6    /* the last key's scan code (0x3b: F1, the System Menu) */
#define DG_SHOTS 0x1c78       /* shots in flight (inferred from the round's step) */
#define DG_TANKS_LEFT 0xe340  /* tanks in play (inferred) */
#define DG_CUR_TANK_SEG (DG_CUR_TANK + 2)
#define KEY_LOOK_TICKS 0x14   /* the people's keys are looked at every 20 timer ticks */

static uint16_t players(void)
{
	return GV16(DG_CFG_MAXPLAYERS);
}

static Tank *tank(uint16_t n)
{
	return TANK_DS((uint16_t)(n * 0xca));
}

/* a < b, signed, after the original's cmp with the flags it uses */
static int lt(uint16_t a, uint16_t b, int m)
{
	game_cmp(a, b, m);
	return (int16_t)a < (int16_t)b;
}

/* the current tank (ds:5182) set to tank n */
static void set_current(uint16_t n)
{
	rAX = (uint16_t)(n * 0xca + DG_TANKS);
	SET_GV16(DG_CUR_TANK_SEG, sDS);
	SET_GV16(DG_CUR_TANK, rAX);
}

static Tank *current(void)
{
	return tank_at(GV16(DG_CUR_TANK_SEG), GV16(DG_CUR_TANK));
}

/* memset(ds:eca2, 0, 0x16): no key held */
static int clear_keys_held(GameFrame *f, uint16_t ret)
{
	uint16_t a[4] = {DG_KEYS_PRESSED, sDS, 0, 0x16};
	return game_call(f, 0x0110, 0x4d51, ret, 4, a, 0x3f);
}

/* 3359:000f: a round's play. The keyboard handler is set up for the people's
 * keys (22f6:0498, each key of each person in play given to them with
 * 22f6:04bb, then 22f6:04e8 and 22f6:0039, which gives the mode it had),
 * the status line drawn (29c5:0734) and each computer player in play told the
 * round starts (its kind's routine) and listed for steps. Then until the round
 * is over (24b1:0ff5): the game ends or the round does where they are set;
 * F1 opens the System Menu; every 20 ticks the people's keys are looked at;
 * the round takes a step (1b5a:0b1f), and the computer players take steps
 * in turn, one each time their share of 40 beats has gone by (or whenever
 * ds:50f0 is set: inferred, when no person plays). At the end the shots in
 * flight finish and the keyboard handler is put back. Its locals: bp-6 the
 * tick of the last look at the keys, bp-4 the beats, bp-2 the keyboard
 * mode to put back. 0 where the interpreter took over in a callee */
int game_round_play(GameFrame *f)
{
	uint16_t a[2], ticks;

	rAX = GV16(DG_TIMER_TICKS);
	game_set_local(f, -6, rAX);
	if (!game_call(f, 0x22f6, 0x0498, 0x002b, 0, NULL, 0))
		return 0;
	/* each person's six keys (the tank number in SI, the key in DI) */
	rSI = 0;
	while (lt(rSI, players(), 0x3f) && game_loop_end(f, 0x002f)) {
		rBX = (uint16_t)(rSI * 0xca);
		game_cmp(tank(rSI)->w_22, 0, 0x8);
		if (tank(rSI)->w_22 == 0) { /* a person (no computer player kind) */
			game_cmp(tank(rSI)->in_play, 0, 0x8);
			if (tank(rSI)->in_play) {
				rDI = 0;
				while (lt(rDI, 6, 0x3e) && game_loop_end(f, 0x004d)) {
					rBX = (uint16_t)alu_imul((uint16_t)rSI, 0xc, 2, 0x21);
					rAX = (uint16_t)(int16_t)(int8_t)rd8(DSA((uint16_t)(DG_KEYS + rBX + rDI)));
					a[0] = rAX;
					a[1] = rSI;
					if (!game_call(f, 0x22f6, 0x04bb, 0x005e, 2, a, 0))
						return 0;
					rDI++;
				}
				if (f->gone)
					return 0;
			}
		}
		rSI++;
	}
	if (f->gone)
		return 0;
	a[0] = 0xa;
	if (!game_call(f, 0x22f6, 0x04e8, 0x0075, 1, a, GAME_POP_CX))
		return 0;
	a[0] = 2;
	if (!game_call(f, 0x22f6, 0x0039, 0x007d, 1, a, GAME_POP_CX))
		return 0;
	game_set_local(f, -2, rAX);
	if (!clear_keys_held(f, 0x008e))
		return 0;
	a[0] = DG_KEYS_PRESSED;
	a[1] = sDS;
	if (!game_call(f, 0x22f6, 0x0525, 0x009a, 2, a, 0x3f))
		return 0;
	SET_GV16(DG_QUIT, 0);
	if (!game_call(f, 0x29c5, 0x0734, 0x00a8, 0, NULL, 0))
		return 0;
	/* the computer players in play: listed, and told the round starts */
	SET_GV16(DG_STEPPER_COUNT, 0);
	rSI = 0;
	while (lt(rSI, players(), 0x3f) && game_loop_end(f, 0x00b2)) {
		rBX = (uint16_t)(rSI * 0xca);
		game_cmp(tank(rSI)->w_22, 0, 0x38);
		if ((int16_t)tank(rSI)->w_22 > 0) {
			rBX = (uint16_t)(GV16(DG_STEPPER_COUNT) * 2);
			SET_GV16(DG_STEPPERS + rBX, rSI);
			SET_GV16(DG_STEPPER_COUNT, GV16(DG_STEPPER_COUNT) + 1);
			set_current(rSI);
			a[0] = GV16(DG_CUR_TANK);
			a[1] = GV16(DG_CUR_TANK_SEG);
			rBX = (uint16_t)alu_shift(23, tank(rSI)->w_22, 4, 2, 0x3f);
			if (!game_call_ptr(f, (uint16_t)(DG_KIND_ROUTINES + rBX), 0x00f6, 2, a, 0))
				return 0;
		}
		rSI++;
	}
	if (f->gone)
		return 0;
	game_set_local(f, -4, 0);
	if (!game_call(f, 0x1b5a, 0x2a0e, 0x010a, 0, NULL, 0))
		return 0;
	for (;;) {
		if (!game_call(f, 0x24b1, 0x0ff5, 0x01be, 0, NULL, 0))
			return 0;
		rAX = (uint16_t)alu_logic(rAX, 2, 0x8);
		if (rAX) /* the round is over */
			break;
		if (!game_loop_end(f, 0x010d))
			return 0;
		game_cmp(GV16(DG_QUIT), 0, 0x8);
		if (!GV16(DG_QUIT))
			game_cmp(GV16(DG_ROUND_END), 0, 0x8);
		if (GV16(DG_QUIT) || GV16(DG_ROUND_END)) {
			game_cmp(GV16(DG_QUIT), 0, 0x3f);
			if (GV16(DG_QUIT) && !game_call(f, 0x24b1, 0x0e84, 0x0127, 0, NULL, 0))
				return 0;
			return 1; /* without putting the keyboard handler back */
		}
		game_cmp(GV16(DG_LAST_KEY), 0x3b, 0x3f);
		if (GV16(DG_LAST_KEY) == 0x3b) { /* F1 */
			if (!game_call(f, 0x39a1, 0x01e8, 0x0136, 0, NULL, 0) || !clear_keys_held(f, 0x0143))
				return 0;
			continue;
		}
		/* each read of the tick count is a look at the time (the poll
		 * clock): read as often as the original does */
		rAX = (uint16_t)(game_local(f, -6) + KEY_LOOK_TICKS);
		ticks = GV16(DG_TIMER_TICKS);
		game_cmp(rAX, ticks, 0x3f);
		if ((int16_t)rAX <= (int16_t)ticks) {
			rAX = GV16(DG_TIMER_TICKS);
			game_set_local(f, -6, rAX);
			if (!game_call(f, 0x3359, 0x01ee, 0x015f, 0, NULL, 0))
				return 0;
		}
		if (!game_call(f, 0x1b5a, 0x0b1f, 0x0164, 0, NULL, 0))
			return 0;
		game_cmp(GV16(DG_STEPPER_COUNT), 0, 0x3f);
		if ((int16_t)GV16(DG_STEPPER_COUNT) <= 0)
			continue;
		game_cmp(GV16(DG_TANKS_LEFT), 1, 0x3f);
		if ((int16_t)GV16(DG_TANKS_LEFT) <= 1)
			continue;
		game_cmp(GV16(0x50ee), 0, 0x3f);
		if (GV16(0x50ee)) {
			if (!game_call(f, 0x24b1, 0x06aa, 0x017e, 0, NULL, 0))
				return 0;
			rAX = (uint16_t)alu_logic(rAX, 2, 0x8);
		}
		SET_GV16(0x50f0, GV16(0x50ee) && !rAX ? 1 : 0);
		game_cmp(GV16(0x50f0), 0, 0x3f);
		if (!GV16(0x50f0)) {
			/* a computer player's step once its share of 40 beats is past */
			rAX = 0x28;
			rDX = 0;
			alu_div(1, GV16(DG_STEPPER_COUNT), 2);
			game_set_local(f, -4, game_local(f, -4) + 1);
			rDX = game_local(f, -4);
			game_cmp(rAX, rDX, 0x3f);
			if ((int16_t)rAX >= (int16_t)rDX)
				continue;
		}
		game_set_local(f, -4, 0);
		SET_GV16(0x50ec, 0);
		if (!game_call(f, 0x3359, 0x03d6, 0x01b9, 0, NULL, 0))
			return 0;
	}
	/* the shots in flight finish */
	game_cmp(GV16(DG_SHOTS), 0, 0x3f);
	while ((int16_t)GV16(DG_SHOTS) > 0) {
		if (!game_loop_end(f, 0x01c7) || !game_call(f, 0x1b5a, 0x0b1f, 0x01cc, 0, NULL, 0))
			return 0;
		game_cmp(GV16(DG_SHOTS), 0, 0x3f);
	}
	a[0] = 0;
	a[1] = 0;
	if (!game_call(f, 0x22f6, 0x0525, 0x01dc, 2, a, 0x3f))
		return 0;
	a[0] = game_local(f, -2);
	return game_call(f, 0x22f6, 0x0039, 0x01e7, 1, a, GAME_POP_CX);
}

/* 3359:01ee: the people's keys: for each person in play with a key held
 * (ds:eca2), the one of their six keys it is is acted on (3359:02fe, with
 * the person and the key's number; ds:50ec cleared first). The tank number
 * in SI, the key's number in DI. 0 where the interpreter took over */
int game_keys_play(GameFrame *f)
{
	uint16_t a[2];

	rSI = 0;
	while (lt(rSI, players(), 0x3f) && game_loop_end(f, 0x0202)) {
		rBX = (uint16_t)(rSI + rSI);
		game_cmp(GV16(DG_KEYS_PRESSED + rBX), 0, 0x8);
		if (GV16(DG_KEYS_PRESSED + rBX)) {
			rBX = (uint16_t)(rSI * 0xca);
			game_cmp(tank(rSI)->in_play, 0, 0x8);
			if (tank(rSI)->in_play) {
				rDI = 0;
				while (lt(rDI, 6, 0x30) && game_loop_end(f, 0x021e)) {
					rBX = (uint16_t)(rSI * 0xc);
					rAX = (uint16_t)(int16_t)(int8_t)rd8(DSA((uint16_t)(DG_KEYS + rBX + rDI)));
					rBX = (uint16_t)(rSI + rSI);
					game_cmp(rAX, GV16(DG_KEYS_PRESSED + rBX), 0x3f);
					if (rAX == GV16(DG_KEYS_PRESSED + rBX)) {
						SET_GV16(0x50ec, 0);
						a[0] = rSI;
						a[1] = rDI;
						if (!game_call(f, 0x3359, 0x02fe, 0x023f, 2, a, 0))
							return 0;
					}
					rDI++;
				}
				if (f->gone)
					return 0;
			}
		}
		rSI++;
	}
	return !f->gone;
}

/* 3359:02fe: a person's key in simultaneous play (its player in SI, the
 * key's number 0 to 5 the second argument): the turret 1 one way or the
 * other (2b26:12e0), power up or down by 2 (2b26:0abe, then 3359:0255 shows
 * it), fire unless the tank waits (word 0x2e; 29c5:1102) or the next weapon
 * (29c5:13c0, then 3359:0255); the key held is cleared for the last two. Its
 * locals: bp-2 and bp-4, the player (the original's copies). 0 where the
 * interpreter took over */
int game_key_action(GameFrame *f)
{
	uint16_t a[3], key = game_local(f, 8);

	rSI = game_local(f, 6);
	set_current(rSI);
	sES = GV16(DG_CUR_TANK_SEG);
	rBX = GV16(DG_CUR_TANK);
	rAX = current()->w_16;
	SET_GV16(0xe344, rAX);
	rBX = key;
	game_cmp(rBX, 5, 0x3f);
	if (rBX > 5)
		return 1;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	a[0] = GV16(DG_CUR_TANK);
	a[1] = GV16(DG_CUR_TANK_SEG);
	switch (key) {
	case 0: /* the turret one way */
	case 1: /* and the other */
		a[2] = key == 0 ? 1 : 0xffff;
		return game_call(f, 0x2b26, 0x12e0, 0x0351, 3, a, 0x3f);
	case 2: /* power up */
	case 3: /* down */
		a[2] = key == 2 ? 2 : 0xfffe;
		if (!game_call(f, 0x2b26, 0x0abe, key == 2 ? 0x0365 : 0x037b, 3, a, 0x3f))
			return 0;
		a[0] = rSI;
		a[1] = key == 2 ? 1 : 0;
		return game_call(f, 0x3359, 0x0255, 0x03bf, 2, a, 0x3f);
	case 4: /* fire */
		game_set_local(f, -2, rSI);
		rBX = (uint16_t)(game_local(f, -2) * 2);
		SET_GV16(DG_KEYS_PRESSED + rBX, 0);
		sES = GV16(DG_CUR_TANK_SEG);
		rBX = GV16(DG_CUR_TANK);
		game_cmp(current()->w_2e, 0, 0x3f);
		if (current()->w_2e)
			return 1;
		return game_call(f, 0x29c5, 0x1102, 0x03a0, 0, NULL, 0);
	default: /* the next weapon */
		game_set_local(f, -4, rSI);
		rBX = (uint16_t)alu_add(game_local(f, -4), game_local(f, -4), 0, 2, 0x3f);
		SET_GV16(DG_KEYS_PRESSED + rBX, 0);
		a[0] = 1;
		if (!game_call(f, 0x29c5, 0x13c0, 0x03b7, 1, a, GAME_POP_CX))
			return 0;
		a[0] = rSI;
		a[1] = 2;
		return game_call(f, 0x3359, 0x0255, 0x03bf, 2, a, 0x3f);
	}
}

/* 3359:03d6: the next computer player's step. It moves on through the list
 * of those in play (ds:ec8c), dropping any out of play, and makes it the
 * current tank. A tank waiting (word 0x2e) does nothing. Without a target in
 * play its kind's routine plans a shot (angle in word 0x32, kept to 0 to 180,
 * power in word 0x34, at least 0, the weapon in word 0x36, 0 where none is
 * left). Then one step toward the plan: power by 15 (2b26:0abe, and
 * 3359:0255 shows it), else the angle by 1 (2b26:12e0), and when both are
 * there the weapon is set (29c5:145b) and the shot fired (29c5:1102). 0 where
 * the interpreter took over */
int game_computer_step(GameFrame *f)
{
	uint16_t a[3];
	Tank *t;

	game_cmp(GV16(DG_STEPPER_COUNT), 0, 0x3f);
	if (!GV16(DG_STEPPER_COUNT))
		return 1;
	do {
		SET_GV16(DG_NEXT_STEPPER, GV16(DG_NEXT_STEPPER) + 1);
		rAX = GV16(DG_NEXT_STEPPER);
		if (!lt(rAX, GV16(DG_STEPPER_COUNT), 0x30))
			SET_GV16(DG_NEXT_STEPPER, 0);
		rBX = (uint16_t)(GV16(DG_STEPPERS + 2 * GV16(DG_NEXT_STEPPER)) * 0xca);
		game_cmp(TANK_DS(rBX)->in_play, 0, 0x8);
		if (!TANK_DS(rBX)->in_play) { /* out of play: the last in the list takes its place */
			SET_GV16(DG_STEPPER_COUNT, GV16(DG_STEPPER_COUNT) - 1);
			rBX = (uint16_t)(GV16(DG_STEPPER_COUNT) * 2);
			rAX = GV16(DG_STEPPERS + rBX);
			rBX = (uint16_t)(GV16(DG_NEXT_STEPPER) * 2);
			SET_GV16(DG_STEPPERS + rBX, rAX);
		}
		rBX = (uint16_t)(GV16(DG_STEPPERS + 2 * GV16(DG_NEXT_STEPPER)) * 0xca);
		game_cmp(TANK_DS(rBX)->in_play, 0, 0x8);
	} while (!TANK_DS(rBX)->in_play && game_loop_end(f, 0x03f0));
	if (f->gone)
		return 0;
	set_current(GV16(DG_STEPPERS + 2 * GV16(DG_NEXT_STEPPER)));
	t = current();
	sES = GV16(DG_CUR_TANK_SEG);
	rBX = GV16(DG_CUR_TANK);
	rAX = t->w_16;
	SET_GV16(0xe344, rAX);
	game_cmp(t->w_2e, 0, 0x3f);
	if (t->w_2e)
		return 1;
	rAX = (uint16_t)alu_logic((uint16_t)(t->w_ae | t->w_b0), 2, 0x8);
	if (rAX) {
		sES = t->w_b0;
		rBX = t->w_ae;
		game_cmp(tank_at(t->w_b0, t->w_ae)->in_play, 0, 0x8);
	}
	if (!rAX || !tank_at(t->w_b0, t->w_ae)->in_play) {
		/* no target in play: its kind plans the shot */
		a[0] = GV16(DG_CUR_TANK);
		a[1] = GV16(DG_CUR_TANK_SEG);
		sES = GV16(DG_CUR_TANK_SEG);
		rBX = (uint16_t)alu_shift(23, t->w_22, 4, 2, 0x3f);
		if (!game_call_ptr(f, (uint16_t)(DG_KIND_ROUTINES + rBX), 0x04b0, 2, a, 0))
			return 0;
		t = current();
		sES = GV16(DG_CUR_TANK_SEG);
		rBX = GV16(DG_CUR_TANK);
		game_cmp(t->w_32, 0, 0x30);
		if ((int16_t)t->w_32 < 0)
			t->w_32 = 0;
		game_cmp(t->w_34, 0, 0x30);
		if ((int16_t)t->w_34 < 0)
			t->w_34 = 0;
		game_cmp(t->w_32, 0xb4, 0x38);
		if ((int16_t)t->w_32 > 0xb4)
			t->w_32 = 0xb4;
		/* its weapon, where it has none left: 0 (push es / pop es
		 * around the reload of the current tank into ES:SI) */
		rBX = (uint16_t)(LO16(t->items) + 2 * t->w_36);
		wrs16(SSA((uint16_t)(rSP - 2)), HI16(t->items));
		rSI = GV16(DG_CUR_TANK);
		rAX = (uint16_t)(t->w_36 * 2);
		sES = HI16(t->items);
		game_cmp(rd16(LIN(sES, rBX)), 0, 0x8);
		if (!rd16(LIN(sES, rBX))) {
			sES = GV16(DG_CUR_TANK_SEG);
			rBX = GV16(DG_CUR_TANK);
			t->w_36 = 0;
		}
	}
	sES = GV16(DG_CUR_TANK_SEG);
	rBX = GV16(DG_CUR_TANK);
	rAX = t->power;
	game_cmp(rAX, t->w_34, 0x3f);
	if (rAX != t->w_34) {
		/* power by 15 toward the plan (the game's way: down by 15 unless
		 * more than 15 under it) */
		rDI = t->power;
		rSI = (uint16_t)(rDI - t->w_34);
		game_cmp(rSI, 0xfff1, 0x3f);
		rSI = (int16_t)rSI < -15 ? 0xfff1 : 0xf;
		a[0] = GV16(DG_CUR_TANK);
		a[1] = GV16(DG_CUR_TANK_SEG);
		a[2] = rSI;
		if (!game_call(f, 0x2b26, 0x0abe, 0x055d, 3, a, 0))
			return 0;
		(void)alu_logic(rSI, 2, 0x3f);
		t = current();
		sES = GV16(DG_CUR_TANK_SEG);
		rBX = GV16(DG_CUR_TANK);
		a[0] = t->w_a0;
		a[1] = (int16_t)rSI > 0 ? 1 : 0;
		if (!game_call(f, 0x3359, 0x0255, 0x0577, 2, a, 0))
			return 0;
		t = current();
		sES = GV16(DG_CUR_TANK_SEG);
		rBX = GV16(DG_CUR_TANK);
		game_cmp(t->power, rDI, 0x3f);
		if (t->power == rDI) { /* it couldn't move: the plan is where it is */
			sES = GV16(DG_CUR_TANK_SEG);
			rBX = GV16(DG_CUR_TANK);
			t->w_34 = rDI;
		}
		return 1;
	}
	/* the angle by 1 toward the plan, or the shot */
	if (!game_call(f, 0x3a22, 0x0ad4, 0x05bd, 0, NULL, 0))
		return 0;
	t = current();
	sES = GV16(DG_CUR_TANK_SEG);
	rBX = GV16(DG_CUR_TANK);
	game_cmp(rAX, t->w_32, 0x3f);
	if (rAX != t->w_32) {
		if (!game_loop_end(f, 0x0591) || !game_call(f, 0x3a22, 0x0ad4, 0x0596, 0, NULL, 0))
			return 0;
		t = current();
		sES = GV16(DG_CUR_TANK_SEG);
		rBX = GV16(DG_CUR_TANK);
		game_cmp(rAX, t->w_32, 0x3f);
		a[0] = GV16(DG_CUR_TANK);
		a[1] = GV16(DG_CUR_TANK_SEG);
		a[2] = (int16_t)rAX > (int16_t)t->w_32 ? 0xffff : 1;
		return game_call(f, 0x2b26, 0x12e0, 0x05b3, 3, a, 0x3f);
	}
	sES = GV16(DG_CUR_TANK_SEG);
	rBX = GV16(DG_CUR_TANK);
	a[0] = t->w_36;
	if (!game_call(f, 0x29c5, 0x145b, 0x05d4, 1, a, GAME_POP_CX))
		return 0;
	t = current();
	sES = GV16(DG_CUR_TANK_SEG);
	rBX = GV16(DG_CUR_TANK);
	a[0] = t->w_a0;
	a[1] = 2;
	if (!game_call(f, 0x3359, 0x0255, 0x05e4, 2, a, 0x3f))
		return 0;
	return game_call(f, 0x29c5, 0x1102, 0x05ec, 0, NULL, 0);
}
