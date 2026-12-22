/*
 * The game's helpers for its round shapes as real C functions (src/game.h):
 * the aspect that squashes circles into ellipses (3edc:0019) and a point
 * around a centre with it (3edc:00ce and 3d80:0a4e, the same code for two
 * centres). The shapes' drawing loops call them for every point.
 */
#include <math.h>
#include <string.h>
#include "rewrite_impl.h"
#include "game.h"

#define ASPECT 0x6e5a     /* double: the aspect last set */
#define ASPECT_X 0xef34   /* x offsets times this / 65536, where not 0 */
#define ASPECT_Y 0xef36   /* y offsets times this / 65536, where not 0 */
#define ASPECT_ONE 0x6b62 /* float: the scale's 1 */

void game_set_aspect(double r)
{
	double a = fabs(r);
	uint32_t one_bits = rd32(LIN(MV_DGSEG, ASPECT_ONE));
	float one;
	uint64_t rb;

	memcpy(&one, &one_bits, 4);
	memcpy(&rb, &r, 8);
	wr32(LIN(MV_DGSEG, ASPECT), (uint32_t)rb);
	wr32(LIN(MV_DGSEG, ASPECT + 4), (uint32_t)(rb >> 32));
	SET_GV16(ASPECT_X, 0);
	SET_GV16(ASPECT_Y, 0);
	if (a == 1.0 || isnan(a))
		return;
	if (a < 1.0)
		SET_GV16(ASPECT_X, game_ftol((double)one * a));
	else
		SET_GV16(ASPECT_Y, game_ftol((double)one / a));
}

/* the high word of a 16-bit offset times a scale (the long multiply of the
 * offset, sign extended, by the scale as an unsigned word) */
static int16_t scaled(int16_t v, uint16_t s)
{
	return (int16_t)(game_lxmul((uint32_t)(int32_t)v, s) >> 16);
}

GamePoint game_aspect_point(int16_t cx, int16_t cy, int16_t x, int16_t y)
{
	uint16_t sx = GV16(ASPECT_X), sy = GV16(ASPECT_Y);
	GamePoint p;

	p.x = (int16_t)(sx ? scaled(x, sx) + cx : x + cx);
	p.y = (int16_t)(!sx && sy ? scaled(y, sy) + cy : y + cy);
	return p;
}

void aspect_point_far(uint16_t c, uint16_t sp)
{
	int16_t x = (int16_t)rds16(SSA((uint16_t)(sp + 4))), y = (int16_t)rds16(SSA((uint16_t)(sp + 6)));
	uint16_t sx = GV16(0xef34), sy = GV16(0xef36);
	GamePoint p = game_aspect_point((int16_t)GV16(c), (int16_t)GV16(c + 2), x, y);

	wr16(LIN(rds16(SSA((uint16_t)(sp + 10))), rds16(SSA((uint16_t)(sp + 8)))), (uint16_t)p.x);
	wr16(LIN(rds16(SSA((uint16_t)(sp + 14))), rds16(SSA((uint16_t)(sp + 12)))), (uint16_t)p.y);
	if (sx) {
		rAX = (uint16_t)p.y;
		rDX = (uint16_t)p.x;
	} else if (sy) {
		rAX = (uint16_t)game_lxmul((uint32_t)(int32_t)y, sy);
		rDX = (uint16_t)p.y;
	} else {
		rAX = (uint16_t)p.y;
	}
}
