/*
 * Stage 34: the game's decision routines for players, teams and computer
 * players as real C functions on the tanks' records (src/tank.h) and the
 * game's data. The round and the turn themselves, and the computer players'
 * aiming, stay translated code: they call the drawing, sound, floating point
 * and dialog code, which C can't call yet (docs/REWRITE_PLAN.md).
 *
 * The second half of the file writes what the original's code leaves where
 * nothing reads it any more: below the stack pointer, and in registers the
 * callers don't use. The game's computer shopper reads leftovers below the
 * stack pointer (2d09:0165), so the rewrites leave them as the original does
 * (scripts/stack-check.sh compares them call by call).
 */
#include "rewrite_impl.h"
#include "game.h"
#include "tank.h"
#include "dg_names.h"

/* the game's data the routines below use */
#define DG_ITEM_FIRST_GUIDANCE 0xd548 /* the item number before the first guidance item */
#define DG_ITEM_LAZY_BOY 0xd552        /* the last guidance item (Lazy Boy) */
#define DG_PALETTE 0xdd5e              /* the colour table: red, green, blue (0 to 63), 3 bytes each */
#define DG_NEAR_COLOUR_COUNT 0x581e    /* how many pixels 2b26:1a20 found near the tank's colour */
#define DG_LINE_CLEAR 0xec8a           /* 0 once 331d:0004 found a tank's colour on the line */
#define DG_LAST_HIT_X 0xe346           /* where the last shot ended (the computer players aim from it) */
#define DG_LAST_HIT_Y 0xe348
#define DG_WALLS 0x5154                /* the walls setting (0 none) */
#define DG_TEAMS 0xe1ec                /* the teams' records, 0x16 bytes each: word 0 its number of tanks, word 2 its kind */
#define DG_TEAMS_IN_PLAY 0x50e8        /* how many teams have tanks */
#define TEAM_SIZE 0x16
#define TANK_COLOURS 0x50              /* the first of the tanks' colours (80) */

/* the tank a far pointer in the game's data points to */
static Tank *tank_far(uint32_t p)
{
	return tank_at(HI16(p), LO16(p));
}

static Tank *tank_number(uint16_t n)
{
	return tank_at(MV_DGSEG, (uint16_t)(DG_TANKS + n * 0xca));
}

static int16_t abs16(int16_t v)
{
	return (int16_t)(v < 0 ? -v : v); /* -32768 stays, as with cwd, xor, sub */
}

/* 2b26:06be: 1 for a computer player, 0 for the kinds 0 and 1 (the
 * dialogs, the lists and the gauges ask it before waiting for a person;
 * that 0 and 1 are people is inferred from those callers) */
int16_t game_tank_is_computer(const Tank *t)
{
	return t->kind != 0 && t->kind != 1;
}

/* 2b26:11f6: a tank's countdown (word 0x98) where it has one (word 0x96 set),
 * else 0; the round queues a routine for each tank that has one (1b5a:2a40) */
int16_t game_tank_countdown(const Tank *t)
{
	return (int16_t)(t->w_96 ? t->w_98 : 0);
}

/* 2b26:15e3: sets it, never below 0 */
void game_tank_set_countdown(Tank *t, int16_t n)
{
	t->w_98 = (uint16_t)(n < 0 ? 0 : n);
}

/* 2b26:198d: whether tanks a and b fight each other: never a tank itself;
 * with no teams everyone; with Standard or Corporate teams tanks of other
 * teams. Vicious teams (3), where everyone fights once one team is left, and
 * a TEAM_MODE out of range (the game's error trap) are the original's:
 * -1 */
int16_t game_tanks_are_enemies(const Tank *a, const Tank *b)
{
	if (a->w_a0 == b->w_a0)
		return 0;
	switch (GV16(DG_CFG_TEAM_MODE)) {
	case 0:
		return 1;
	case 1:
	case 2:
		return a->team != b->team;
	default:
		return -1;
	}
}

/* the pixel at x, y through the game's drawing switch (ds:eef8), where it
 * holds the library's pixel read and the port reads natively; -1 where the
 * original's code has to run */
static int pixel(int16_t x, int16_t y)
{
	if (rw_direct_off || GV16(0xeef8) != 0x0007 || GV16(0xeefa) != 0x4925)
		return -1;
	return game_getpixel(x, y);
}

/* the squared distance of colour c from the current tank's, the 16-bit way
 * the original adds the three squares (each square's low word, wrapping) */
static int16_t colour_distance(int c)
{
	const Tank *t = tank_far(((uint32_t)GV16(DG_CUR_TANK + 2) << 16) | GV16(DG_CUR_TANK));
	uint32_t p = LIN(MV_DGSEG, (uint16_t)(DG_PALETTE + 3 * c));
	int16_t r = (int16_t)(rd8(p) - t->red), g = (int16_t)(rd8(p + 1) - t->green);
	int16_t b = (int16_t)(rd8(p + 2) - t->blue);
	return (int16_t)((uint16_t)(r * r) + (uint16_t)(g * g) + (uint16_t)(b * b));
}

/* 2b26:1a20: a step along a line (182b:0733 calls it for each point): a
 * point in one of the tanks' colours within distance 10 of the current
 * tank's colour is counted (ds:581e). The pixel's colour, or -1 (nothing
 * done) where the original's code has to read it */
int game_count_near_colour(int16_t x, int16_t y)
{
	int c = pixel(x, y);
	if (c < 0)
		return -1;
	if (c >= TANK_COLOURS && colour_distance(c) <= 100)
		SET_GV16(DG_NEAR_COLOUR_COUNT, GV16(DG_NEAR_COLOUR_COUNT) + 1);
	return c;
}

/* 331d:0004: a step along a line for the computer players (331d:0049): a
 * point in the colours 80 to 104 (inferred: the tanks') blocks the line:
 * ds:ec8a 0 and 0 (stop); else 1 (go on). -1 where the original's code has
 * to read the pixel */
int game_line_step(int16_t x, int16_t y)
{
	int c = pixel(x, y);
	if (c < 0)
		return -1;
	if (c >= TANK_COLOURS && c <= 0x68) {
		SET_GV16(DG_LINE_CLEAR, 0);
		return 0;
	}
	return 1;
}

/* 1f60:0ec1: whether an item is a guidance item: the items after
 * ds:d548 up to Lazy Boy (ds:d552) */
int16_t game_is_guidance(int16_t item)
{
	return (int16_t)GV16(DG_ITEM_FIRST_GUIDANCE) < item && item <= (int16_t)GV16(DG_ITEM_LAZY_BOY);
}

/* 3c7b:033c: a computer player's correction after a shot. The shot ended
 * further from it than its target is: less power (word 0x34) by 10.
 * Otherwise more power by 10, and where the target is lower than the shot's
 * end its angle (word 0x32) 2 nearer to between 85 and 95, unless the walls
 * setting at ds:50d8 is on and the middle of ds:ef38 and ef40 isn't above
 * the shot's end */
void game_ai_correct(Tank *t)
{
	const Tank *g = tank_far(((uint32_t)t->w_b0 << 16) | t->w_ae);
	int16_t to_target = abs16((int16_t)(t->w_0e - g->w_0e));
	int16_t to_hit = abs16((int16_t)(t->w_0e - GV16(DG_LAST_HIT_X)));
	int16_t hit_y = (int16_t)GV16(DG_LAST_HIT_Y);

	if (to_hit > to_target) {
		t->w_34 = (uint16_t)(t->w_34 - 10);
		return;
	}
	if ((int16_t)g->w_10 > hit_y &&
	    !(GV16(0x50d8) && (int16_t)(GV16(0xef40) + GV16(0xef38)) / 2 >= hit_y)) {
		if ((int16_t)t->w_32 < 0x55)
			t->w_32 = (uint16_t)(t->w_32 + 2);
		else if ((int16_t)t->w_32 > 0x5f)
			t->w_32 = (uint16_t)(t->w_32 - 2);
	}
	t->w_34 = (uint16_t)(t->w_34 + 10);
}

/* 326d:0241: the step of shark.cpp's computer player (inferred: the Poolshark) with the walls setting 3 or 4 and a target
 * in play. Its distance to the target is worked out from its own place
 * twice, so it is always 0 (the game's own slip). Its try count (word 0x38)
 * goes up, and past 4 it drops the target. A shot that ended away from it
 * turns it 1 more (word 0x32), and at 90 it drops the target; one that ended
 * where it is, with the target not lower than the shot's end, turns it 1
 * back, dropping the target at 0 */
void game_shark_step(Tank *t)
{
	const Tank *g;
	int16_t to_hit;
	uint16_t walls = GV16(DG_WALLS);

	if (walls != 3 && walls != 4)
		return;
	g = tank_far(((uint32_t)t->w_b0 << 16) | t->w_ae);
	if (!g->in_play)
		return;
	to_hit = abs16((int16_t)(t->w_0e - GV16(DG_LAST_HIT_X)));
	t->w_38++;
	if ((int16_t)t->w_38 > 4) {
		t->w_38 = 0;
		t->w_ae = t->w_b0 = 0;
		return;
	}
	if (to_hit > 0) {
		t->w_32++;
		if (t->w_32 == 0x5a)
			t->w_ae = t->w_b0 = 0;
		return;
	}
	if ((int16_t)g->w_10 > (int16_t)GV16(DG_LAST_HIT_Y))
		return;
	if (t->w_32 == 0)
		t->w_ae = t->w_b0 = 0;
	else
		t->w_32--;
}

/* each tank's team, checked as the game checks it: -1 where one is out of
 * 0 to 9 (the game's error trap, the original's to run) */
static int teams_ok(void)
{
	uint16_t n = GV16(DG_CFG_MAXPLAYERS), i;
	for (i = 0; (int16_t)i < (int16_t)n; i++)
		if ((int16_t)tank_number(i)->team < 0 || (int16_t)tank_number(i)->team >= 10)
			return 0;
	return 1;
}

/* 3b5c:0008: whether the round goes on for the teams: more than one team has
 * tanks, or the one that has is of kind 3 (word 2 of its record). The
 * number of each team's tanks go in counts (a team at most MAXPLAYERS),
 * the last team with tanks in *last. -1 where the original's code has to run
 * (its error trap: a team out of range, or none with tanks) */
int16_t game_teams_go_on(int16_t counts[10], int16_t *last)
{
	int16_t n = (int16_t)GV16(DG_CFG_MAXPLAYERS), i, teams = 0;

	if (!teams_ok())
		return -1;
	for (i = 0; i < n && i < 10; i++)
		counts[i] = 0;
	for (i = 0; i < n; i++) {
		int16_t k = (int16_t)tank_number((uint16_t)i)->team;
		if (k < n)
			counts[k]++;
	}
	for (i = 0; i < n && i < 10; i++)
		if (counts[i]) {
			*last = i;
			teams++;
		}
	if (teams < 1)
		return -1;
	return GV16((uint16_t)(DG_TEAMS + 2 + TEAM_SIZE * *last)) == 3 || teams > 1;
}

/* 3b5c:018c: each team's number of tanks (word 0 of its record) and the
 * number of teams that have any (ds:50e8). -1 where the original's code has
 * to run (its error trap: a team out of range) */
int game_count_teams(void)
{
	int16_t n = (int16_t)GV16(DG_CFG_MAXPLAYERS), i;
	uint16_t c = 0;

	if (!teams_ok())
		return -1;
	for (i = 0; i < n; i++)
		SET_GV16(DG_TEAMS + TEAM_SIZE * i, 0);
	for (i = 0; i < n; i++) {
		uint16_t a = (uint16_t)(DG_TEAMS + TEAM_SIZE * tank_number((uint16_t)i)->team);
		SET_GV16(a, GV16(a) + 1);
	}
	for (i = 0; i < n; i++)
		if (GV16(DG_TEAMS + TEAM_SIZE * i))
			c++;
	SET_GV16(DG_TEAMS_IN_PLAY, c);
	return 0;
}

/* ---- what the original's code leaves -------------------------------------- */

/* a word below the stack pointer sp0 the call was made with (its return
 * address): at sp0 - below */
static void put(uint16_t sp0, int below, uint16_t v)
{
	wrs16(SSA((uint16_t)(sp0 - below)), v);
}

static uint16_t got(uint16_t sp0, int below)
{
	return rds16(SSA((uint16_t)(sp0 - below)));
}

/* bp, pushed first by each of them */
void game_logic_bp_stack(uint16_t sp0)
{
	put(sp0, 2, rBP);
}

/* bp and si */
void game_logic_bp_si_stack(uint16_t sp0)
{
	put(sp0, 2, rBP);
	put(sp0, 4, rSI);
}

/* 2b26:1a20 and 331d:0004 (with pushed si, di for 1a20): the pixel read's
 * two words, its return address (cs, ip) and its frame (bp) */
void game_logic_pixel_stack(uint16_t sp0, int16_t x, int16_t y, uint16_t cs, uint16_t ip, int di)
{
	int b = di ? 6 : 4; /* the pushed registers: si (and di) */
	put(sp0, 2, rBP);
	put(sp0, 4, rSI);
	if (di)
		put(sp0, 6, rDI);
	put(sp0, b + 2, (uint16_t)y);
	put(sp0, b + 4, (uint16_t)x);
	put(sp0, b + 6, cs);
	put(sp0, b + 8, ip);
	put(sp0, b + 10, (uint16_t)(sp0 - 2)); /* the pixel read's bp: theirs */
}

/* 3c7b:033c, before it runs: its frame (bp and the four locals: the two
 * distances, then the two differences) and the AX and DX it leaves */
void game_ai_correct_leaves(uint16_t sp0, const Tank *t, uint16_t *ax, uint16_t *dx)
{
	const Tank *g = tank_far(((uint32_t)t->w_b0 << 16) | t->w_ae);
	int16_t d1 = (int16_t)(t->w_0e - g->w_0e), d2 = (int16_t)(t->w_0e - GV16(DG_LAST_HIT_X));
	int16_t a1 = abs16(d1), a2 = abs16(d2), hit_y = (int16_t)GV16(DG_LAST_HIT_Y);

	put(sp0, 2, rBP);
	put(sp0, 4, (uint16_t)a1);
	put(sp0, 6, (uint16_t)a2);
	put(sp0, 8, (uint16_t)d1);
	put(sp0, 10, (uint16_t)d2);
	*ax = (uint16_t)a2;
	*dx = d2 < 0 ? 0xffff : 0;
	if (a2 > a1)
		return;
	*ax = g->w_10;
	if ((int16_t)g->w_10 > hit_y && GV16(0x50d8)) {
		int16_t s = (int16_t)(GV16(0xef40) + GV16(0xef38));
		*dx = s < 0 ? 0xffff : 0;
		*ax = (uint16_t)(s / 2);
	}
}

/* 326d:0241, before it runs: what it leaves (its frame, AX, DX), on the
 * path it takes */
void game_shark_step_leaves(uint16_t sp0, const Tank *t, uint16_t *ax, uint16_t *dx)
{
	const Tank *g;
	uint16_t walls = GV16(DG_WALLS);
	int16_t d2, a2;

	put(sp0, 2, rBP);
	if (walls != 3 && walls != 4)
		return;
	g = tank_far(((uint32_t)t->w_b0 << 16) | t->w_ae);
	if (!g->in_play)
		return;
	d2 = (int16_t)(t->w_0e - GV16(DG_LAST_HIT_X));
	a2 = abs16(d2);
	put(sp0, 4, 0); /* the distance from itself to itself, and the difference */
	put(sp0, 6, (uint16_t)a2);
	put(sp0, 8, 0);
	put(sp0, 10, (uint16_t)d2);
	*dx = d2 < 0 ? 0xffff : 0;
	*ax = (uint16_t)a2;
	if ((int16_t)(t->w_38 + 1) > 4)
		return;
	if (a2 > 0) {
		*ax = (uint16_t)a2;
		return;
	}
	*ax = g->w_10;
}

/* 2b26:1a20 with a pixel in the tanks' colours: the AX and DX its sum of
 * squares leaves (the last square's low word, the sum) */
void game_near_colour_leaves(int c, uint16_t *ax, uint16_t *dx)
{
	const Tank *t = tank_far(((uint32_t)GV16(DG_CUR_TANK + 2) << 16) | GV16(DG_CUR_TANK));
	int16_t b = (int16_t)(rd8(LIN(MV_DGSEG, (uint16_t)(DG_PALETTE + 3 * c + 2))) - t->blue);
	*ax = (uint16_t)(b * b);
	*dx = (uint16_t)colour_distance(c);
}

/* 3b5c:0008: its frame: bp, the counts (a word for each team below
 * MAXPLAYERS, from bp - 22), the last team with tanks (bp - 2), si and di.
 * A team at MAXPLAYERS or above is counted in a word the original never
 * cleared: one more than it held */
void game_teams_go_on_stack(uint16_t sp0, const int16_t counts[10], int16_t last)
{
	int16_t n = (int16_t)GV16(DG_CFG_MAXPLAYERS), i;
	put(sp0, 2, rBP);
	for (i = 0; i < n && i < 10; i++)
		put(sp0, 24 - 2 * i, (uint16_t)counts[i]);
	for (i = 0; i < n; i++) {
		int16_t k = (int16_t)tank_number((uint16_t)i)->team;
		if (k >= n)
			put(sp0, 24 - 2 * k, (uint16_t)(got(sp0, 24 - 2 * k) + 1));
	}
	put(sp0, 4, (uint16_t)last);
	put(sp0, 26, rSI);
	put(sp0, 28, rDI);
}
