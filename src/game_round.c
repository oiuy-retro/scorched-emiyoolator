/*
 * Stage 35: the round's setting up of each tank's countdown as a real C
 * function (round module, 1b5a), calling translated code through
 * src/game_call.h. The round keeps a list of routines to run (ds:1c80); a
 * tank with a countdown has one there that counts it down. 1b5a:2a40, which
 * sets up one tank's, stays translated code: none of the recordings gives a
 * tank a countdown, so its list code would go unchecked as C.
 */
#include "rewrite_impl.h"
#include "game.h"
#include "game_call.h"
#include "tank.h"
#include "dg_names.h"

/* 1b5a:2a0e: each tank's countdown set up for the round (1b5a:2a40 with a
 * far pointer to the tank; the tank number in SI, as the original keeps it).
 * 0 where the interpreter took over */
int game_round_countdowns(GameFrame *f)
{
	uint16_t a[2];

	rSI = 0;
	while (game_cmp(rSI, GV16(DG_CFG_MAXPLAYERS), 0x3f), (int16_t)rSI < (int16_t)GV16(DG_CFG_MAXPLAYERS)) {
		if (!game_loop_end(f, 0x2a21))
			return 0;
		rAX = (uint16_t)alu_add((uint16_t)(rSI * 0xca), DG_TANKS, 0, 2, 0x3f);
		a[0] = rAX;
		a[1] = sDS;
		if (!game_call(f, 0x1b5a, 0x2a40, 0x2a31, 2, a, 0))
			return 0;
		rSI++;
	}
	return 1;
}
