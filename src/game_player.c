/*
 * The players' small routines as real C functions on the tanks' records
 * (src/tank.h), stage 28: going through the tanks, the fuel a tank has and
 * burns, and the angle its status line shows.
 */
#include "rewrite_impl.h"
#include "game.h"
#include "tank.h"
#include "dg_names.h"

#define ITEM_FUEL 0xd564 /* the item number of the Fuel Tank (46: $10,000 for 10) */

/* 2b26:1606: the tank number *i, while it is below MAXPLAYERS, into *t, and
 * *i on; 0 when there are no more */
int16_t game_next_tank(farptr i, farptr t)
{
	uint32_t ai = LIN(FP_SEG(i), FP_OFF(i));
	uint16_t n = rd16(ai);

	if ((int16_t)n >= (int16_t)GV16(DG_CFG_MAXPLAYERS))
		return 0;
	wr16(LIN(FP_SEG(t), FP_OFF(t)), (uint16_t)(n * 0xca + DG_TANKS));
	wr16(LIN(FP_SEG(t), (uint16_t)(FP_OFF(t) + 2)), sDS); /* the game's data segment, as the code sees it */
	wr16(ai, (uint16_t)(n + 1));
	return 1;
}

/* 2b26:1648: the same, past the tanks out of play (in_play 0) */
int16_t game_next_tank_in_play(farptr i, farptr t)
{
	uint32_t ai = LIN(FP_SEG(i), FP_OFF(i));

	for (;;) {
		uint16_t n = rd16(ai);
		if ((int16_t)n >= (int16_t)GV16(DG_CFG_MAXPLAYERS))
			return 0;
		if (TANK_DS((uint16_t)(n * 0xca))->in_play)
			return game_next_tank(i, t);
		wr16(ai, (uint16_t)(n + 1));
	}
}

/* a tank's count of an item (its list at the far pointer items) */
static uint32_t item_count_at(const Tank *t, uint16_t item)
{
	return LIN(HI16(t->items), (uint16_t)(LO16(t->items) + 2 * item));
}

/* 2b26:06e9: a tank's fuel: ten for each Fuel Tank it has left, and what is
 * left of the one it opened */
int16_t game_tank_fuel(const Tank *t)
{
	return (int16_t)(rd16(item_count_at(t, GV16(ITEM_FUEL))) * 10 + t->fuel);
}

/* 2b26:0718: n of a tank's fuel burnt, opening Fuel Tanks while it runs
 * short and has some; never below 0 */
void game_tank_burn_fuel(Tank *t, int16_t n)
{
	t->fuel = (uint16_t)(t->fuel - n);
	while ((int16_t)t->fuel < 0) {
		uint32_t c = item_count_at(t, GV16(ITEM_FUEL));
		if ((int16_t)rd16(c) <= 0)
			break;
		t->fuel = (uint16_t)(t->fuel + 10);
		wr16(c, (uint16_t)(rd16(c) - 1));
	}
	if ((int16_t)t->fuel < 0)
		t->fuel = 0;
}

/* 3a22:0ad4: the angle the status line shows for the current tank: its
 * angle, or 180 less it where the tank's side is -1 */
int16_t game_shown_angle(void)
{
	const Tank *t = tank_at(GV16(DG_CUR_TANK + 2), GV16(DG_CUR_TANK));
	return (int16_t)(t->side == 0xffff ? 180 - t->angle : t->angle);
}
