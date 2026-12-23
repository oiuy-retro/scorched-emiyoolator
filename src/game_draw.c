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
#include "hal.h"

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

/*
 * Stage 28: the graphics library's colour, point and pixel read, and the
 * game's point in a colour, as C functions. The library picks the code for
 * the screen mode from a table in its code segment (the mode's entry at
 * DGROUP 99ee); for the 256-colour modes the port draws natively (Mode X and
 * VESA, src/hal.c) they do the work here, and give -1 for any other mode, the
 * checking mode or the bigger pieces, where the original's code runs.
 */
#define FG_MODE 0x99ee  /* the screen mode's entry in the library's tables */
#define FG_COLOR 0x99c9 /* byte: the colour */
#define FG_CLIP 0x9a06  /* the clip box: left, right, top, bottom */

/* dx as the library's code leaves it, where it changes it (game_dx_set): its
 * C callers never read it, but traced code it returns to may pass it on */
int game_dx_set;
uint16_t game_dx;

static void dx_is(uint16_t v)
{
	game_dx = v;
	game_dx_set = 1;
}

static uint16_t fg_code(uint16_t seg, uint16_t table)
{
	return rd16(LIN(seg, (uint16_t)(GV16(FG_MODE) + table)));
}

/* 4acb:0009 set_colour(c): the colour for points and lines */
int game_set_colour(uint16_t c)
{
	if (fg_code(0x4acb, 0xd9) != 0x00c8)
		return -1;
	wr8(LIN(MV_DGSEG, 0x99cc), (uint8_t)c);
	wr8(LIN(MV_DGSEG, FG_COLOR), (uint8_t)c);
	SET_GV16(0x99ca, (uint16_t)((c & 0xff) << 8 | (c & 0xff)));
	return 0;
}

/* 49e8:000d point(x, y): a point in the colour if it is inside the clip box */
int game_point(int16_t x, int16_t y)
{
	uint16_t t;

	game_dx_set = 0;
	if (x < (int16_t)GV16(FG_CLIP) || x > (int16_t)GV16(FG_CLIP + 2))
		return 0;
	if (y < (int16_t)GV16(FG_CLIP + 4) || y > (int16_t)GV16(FG_CLIP + 6)) {
		dx_is((uint16_t)x);
		return 0;
	}
	t = fg_code(0x49e8, 0x1f5);
	if ((t != 0x0177 && t != 0x01b6) || !hal_c_point(t == 0x01b6, (uint16_t)x, (uint16_t)y))
		return -1;
	dx_is(hal_c_dx);
	return 0;
}

/* 4925:0007 getpixel(x, y): the colour at (x, y) */
int game_getpixel(int16_t x, int16_t y)
{
	uint16_t t = fg_code(0x4925, 0x1bb);
	int c;

	game_dx_set = 0;
	if (t != 0x0145 && t != 0x0182)
		return -1;
	c = hal_c_getpixel(t == 0x0182, (uint16_t)x, (uint16_t)y);
	if (c >= 0)
		dx_is(hal_c_dx);
	return c;
}

/* 3f8e:0217 draw_point(x, y, c): the game's point in a colour. In the
 * 256-colour modes the port draws natively both calls are C; -1 (nothing
 * done) where either would run the original's code */
int game_draw_point(int16_t x, int16_t y, uint16_t c)
{
	uint16_t t = fg_code(0x49e8, 0x1f5);

	game_dx_set = 0;
	if (fg_code(0x4acb, 0xd9) != 0x00c8 || (t != 0x0177 && t != 0x01b6) || !hal_c_can_point(t == 0x01b6))
		return -1;
	game_set_colour(c);
	return game_point(x, y);
}

/* 4a7d:0006 fg_rect(x1, x2, y1, y2): a filled box in the colour, the corners
 * included, already clipped */
static int rect_vesa(void)
{
	uint16_t t = fg_code(0x4a7d, 0x4ad);
	return t == 0x022c ? 0 : t == 0x029a ? 1 : -1;
}

int game_fg_rect(int16_t x1, int16_t x2, int16_t y1, int16_t y2)
{
	int k = rect_vesa();
	game_dx_set = 0;
	if (k < 0 || !hal_c_rect(k, (uint16_t)x1, (uint16_t)x2, (uint16_t)y1, (uint16_t)y2))
		return -1;
	dx_is(hal_c_dx);
	return 0;
}

/* 3f8e:011d draw_box(x1, y1, x2, y2, c): the game's filled box in a colour,
 * its corners in either order; -1 (nothing done) where the original's code
 * has to run */
int game_draw_box(int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint16_t c)
{
	int k = rect_vesa();
	int16_t t;

	if (k < 0 || fg_code(0x4acb, 0xd9) != 0x00c8 || !hal_c_can_rect(k))
		return -1;
	if (x1 > x2)
		t = x1, x1 = x2, x2 = t;
	if (y1 > y2)
		t = y1, y1 = y2, y2 = t;
	if (x2 < x1 || y2 < y1) /* never, after the swaps */
		return -1;
	game_set_colour(c);
	hal_c_rect(k, (uint16_t)x1, (uint16_t)x2, (uint16_t)y1, (uint16_t)y2);
	dx_is(hal_c_dx);
	return 0;
}
