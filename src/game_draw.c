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

/*
 * Stage 29: lines and saved pictures. The library keeps a current position
 * (ds:99fe, 9a00): moveto sets it, lineto draws from it, clipped to the clip
 * box, and leaves it at the line's end; the pictures are copied with their
 * lower left corner there.
 */
#define FG_POS_X 0x99fe
#define FG_POS_Y 0x9a00

/* 2777:07c1 moveto(x, y) */
int game_moveto(int16_t x, int16_t y)
{
	game_dx_set = 0;
	SET_GV16(FG_POS_X, (uint16_t)x);
	SET_GV16(FG_POS_Y, (uint16_t)y);
	return 0;
}

static int line_vesa(void)
{
	uint16_t t = fg_code(0x4770, 0x149f);
	return t == 0x0d7e ? 0 : t == 0x0f38 ? 1 : -1;
}

/* the clip box's outcode of a point, as 4770:0007 builds it: the sign of
 * each 16-bit difference (bottom, right, top, left from bit 3 down) */
static unsigned outcode(uint16_t x, uint16_t y)
{
	return ((int16_t)(uint16_t)(GV16(FG_CLIP + 6) - y) < 0) << 3 | ((int16_t)(uint16_t)(GV16(FG_CLIP + 2) - x) < 0) << 2 |
	       ((int16_t)(uint16_t)(y - GV16(FG_CLIP + 4)) < 0) << 1 | ((int16_t)(uint16_t)(x - GV16(FG_CLIP)) < 0);
}

/* imul then idiv of 4770:0007's clipping: 0 where the idiv would fault */
static int muldiv(uint16_t a, uint16_t b, uint16_t c, uint16_t *q)
{
	int32_t n = (int32_t)(int16_t)a * (int16_t)b, r;
	if (!c || (n == INT32_MIN && (int16_t)c == -1))
		return 0;
	r = n / (int16_t)c;
	if (r < -32768 || r > 32767)
		return 0;
	*q = (uint16_t)r;
	return 1;
}

/* the line from (x0, y0) to (x1, y1) clipped as 4770:0007 clips it:
 * *draw 0 where nothing is left of it; 0 where its division would fault */
typedef struct {
	int draw;
	uint16_t x0, y0, x1, y1; /* what is left, as the code holds it */
} LinePlan;

static int line_plan(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, LinePlan *p)
{
	int n;
	for (n = 0; n < 64; n++) {
		unsigned c1 = outcode(x1, y1), c0 = outcode(x0, y0);
		uint16_t q, t;
		if (!(c0 | c1)) {
			p->draw = 1;
			break;
		}
		if (c0 & c1) {
			p->draw = 0;
			break;
		}
		if (!c0) { /* the end outside: the two swap */
			t = x0, x0 = x1, x1 = t;
			t = y0, y0 = y1, y1 = t;
			c0 = c1;
		}
		if (c0 & 1) {
			if (!muldiv((uint16_t)(y1 - y0), (uint16_t)(GV16(FG_CLIP) - x0), (uint16_t)(x1 - x0), &q))
				return 0;
			y0 = (uint16_t)(y0 + q);
			x0 = GV16(FG_CLIP);
		} else if (c0 & 2) {
			if (!muldiv((uint16_t)(x1 - x0), (uint16_t)(GV16(FG_CLIP + 4) - y0), (uint16_t)(y1 - y0), &q))
				return 0;
			x0 = (uint16_t)(x0 + q);
			y0 = GV16(FG_CLIP + 4);
		} else if (c0 & 4) {
			if (!muldiv((uint16_t)(y1 - y0), (uint16_t)(GV16(FG_CLIP + 2) - x0), (uint16_t)(x1 - x0), &q))
				return 0;
			y0 = (uint16_t)(y0 + q);
			x0 = GV16(FG_CLIP + 2);
		} else {
			if (!muldiv((uint16_t)(x1 - x0), (uint16_t)(GV16(FG_CLIP + 6) - y0), (uint16_t)(y1 - y0), &q))
				return 0;
			x0 = (uint16_t)(x0 + q);
			y0 = GV16(FG_CLIP + 6);
		}
	}
	if (n == 64)
		return 0;
	p->x0 = x0, p->y0 = y0, p->x1 = x1, p->y1 = y1;
	return 1;
}

/* lineto's own arguments as its clipping leaves them (it swaps the ends
 * there), and the end it was given */
static uint16_t arg_x, arg_y, end_x, end_y;

/* the line of a plan, and the position left at (x, y) */
static void line_do(int k, const LinePlan *p, uint16_t x, uint16_t y)
{
	arg_x = p->x1;
	arg_y = p->y1;
	end_x = x;
	end_y = y;
	if (p->draw) {
		uint16_t si = (uint16_t)(p->y1 - p->y0);
		if ((int16_t)si < 0)
			arg_x = p->x0;
		if ((int16_t)si >= 0) {
			SET_GV16(FG_POS_X, p->x0);
			hal_c_line(k, p->x1, p->y0, si);
		} else {
			SET_GV16(FG_POS_X, p->x1);
			hal_c_line(k, p->x0, p->y1, (uint16_t)-si);
		}
		dx_is(hal_c_dx);
	} else {
		dx_is(p->y0);
	}
	SET_GV16(FG_POS_X, x);
	SET_GV16(FG_POS_Y, y);
}

static int line_ready(LinePlan *p, uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1)
{
	int k = line_vesa();
	if (k < 0 || !hal_c_can_line(k) || !line_plan(x0, y0, x1, y1, p))
		return -1;
	return k;
}

/* 4770:0007 lineto(x, y) */
int game_lineto(int16_t x, int16_t y)
{
	LinePlan p;
	int k;
	game_dx_set = 0;
	if ((k = line_ready(&p, GV16(FG_POS_X), GV16(FG_POS_Y), (uint16_t)x, (uint16_t)y)) < 0)
		return -1;
	line_do(k, &p, (uint16_t)x, (uint16_t)y);
	return 0;
}

/* 3f8e:00c7 draw_hline(x1, x2, y, c) and 3f8e:00f2 draw_vline(x, y1, y2, c):
 * the colour, moveto and lineto */
static int draw_line(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint16_t c)
{
	LinePlan p;
	int k;
	game_dx_set = 0;
	if (fg_code(0x4acb, 0xd9) != 0x00c8 ||
	    (k = line_ready(&p, (uint16_t)x0, (uint16_t)y0, (uint16_t)x1, (uint16_t)y1)) < 0)
		return -1;
	game_set_colour(c);
	line_do(k, &p, (uint16_t)x1, (uint16_t)y1);
	return 0;
}

int game_draw_hline(int16_t x1, int16_t x2, int16_t y, uint16_t c)
{
	return draw_line(x1, y, x2, y, c);
}

int game_draw_vline(int16_t x, int16_t y1, int16_t y2, uint16_t c)
{
	return draw_line(x, y1, x, y2, c);
}

/* 48bd:000b getimage(buf, w, h) and 4a0b:0001 putimage(buf, w, h): w by h
 * bytes between the buffer and the picture, its lower left corner at the
 * current position */
static int image_vesa(int put)
{
	uint16_t t = put ? fg_code(0x4a0b, 0x6ea) : fg_code(0x48bd, 0x598);
	if (t == (put ? 0x043b : 0x02cb))
		return 0;
	return t == (put ? 0x04b6 : 0x033d) ? 1 : -1;
}

static void stk(uint16_t at, uint16_t v)
{
	wrs16(SSA(at), v);
}

static void stk8(uint16_t at, uint8_t v)
{
	wr8(SSA(at), v);
}

/* the copy, and what the original leaves on the stack around its frame
 * (b its bp; bp, si and di what its code finds in them): its pushes, the
 * locals it keeps its loops' last values in, the width argument it counts
 * down, and (hal.c) its VESA bank switches */
static int image(int put, farptr buf, uint16_t w, uint16_t h, uint16_t b, uint16_t bp, uint16_t si, uint16_t di)
{
	int k = image_vesa(put);
	uint16_t pitch = GV16(0xb964);
	game_dx_set = 0;
	if (k < 0 ||
	    !hal_c_image(k, put, GV16(FG_POS_X), GV16(FG_POS_Y), FP_OFF(buf), FP_SEG(buf), w, h, b))
		return -1;
	dx_is(hal_c_dx);
	stk(b, bp);
	stk((uint16_t)(b - (put ? 0x20 : 0x26)), di);
	stk((uint16_t)(b - (put ? 0x22 : 0x28)), si);
	if (!k && !put) {
		stk((uint16_t)(b - 0x24), 0);
		stk((uint16_t)(b - 0x10), (uint16_t)(pitch + 1));
		stk((uint16_t)(b - 0x18), hal_c_img_si0);
		stk8((uint16_t)(b - 0x20), hal_c_img_plane);
		stk((uint16_t)(b - 0x1c), hal_c_img_di0);
		stk((uint16_t)(b - 0x2a), sDS);
		stk((uint16_t)(b + 10), (uint16_t)(w - 1));
	} else if (!k) {
		stk((uint16_t)(b - 0x1e), 0);
		stk((uint16_t)(b - 0x0a), pitch);
		stk((uint16_t)(b - 0x12), hal_c_img_di0);
		stk8((uint16_t)(b - 0x1a), hal_c_img_plane);
		stk8((uint16_t)(b - 0x18), (uint8_t)(1 << hal_c_img_plane));
		stk((uint16_t)(b - 0x16), hal_c_img_si0);
		stk((uint16_t)(b - 0x24), sDS);
		stk((uint16_t)(b + 10), (uint16_t)(w - 1));
	} else if (!put) {
		stk8((uint16_t)(b - 0x0c), (uint8_t)hal_c_img_bank);
		stk((uint16_t)(b - 0x08), sDS);
	} else {
		stk8((uint16_t)(b - 0x0e), (uint8_t)hal_c_img_bank);
		stk((uint16_t)(b - 0x04), sDS);
	}
	return 0;
}

/* sp: where the caller's words start */
int game_getimage(farptr buf, uint16_t w, uint16_t h, uint16_t sp)
{
	return image(0, buf, w, h, (uint16_t)(sp - 6), rBP, rSI, rDI);
}

int game_putimage(farptr buf, uint16_t w, uint16_t h, uint16_t sp)
{
	return image(1, buf, w, h, (uint16_t)(sp - 6), rBP, rSI, rDI);
}

/* 3f8e:0168 save_picture(x1, y1, x2, y2, buf): the box's width and height in
 * the buffer's first two words, the picture after them; sp as above */
int game_save_picture(int16_t x1, int16_t y1, int16_t x2, int16_t y2, farptr buf, uint16_t sp)
{
	int k = image_vesa(0);
	int16_t t, xs = 0, ys = 0;
	uint16_t w, h, bp0 = (uint16_t)(sp - 6);
	uint32_t b = LIN(FP_SEG(buf), FP_OFF(buf));

	game_dx_set = 0;
	if (x1 > x2)
		xs = 1;
	if (y1 > y2)
		ys = 1;
	w = (uint16_t)((xs ? x1 : x2) - (xs ? x2 : x1) + 1);
	h = (uint16_t)((ys ? y1 : y2) - (ys ? y2 : y1) + 1);
	if (k < 0 || !hal_c_can_image(k, 0) || !w || !h || !hal_c_buffer_ok(FP_SEG(buf)))
		return -1;
	/* its swaps, through its local and its argument words */
	if (xs) {
		stk((uint16_t)(sp - 8), (uint16_t)x2);
		stk((uint16_t)(sp + 4), (uint16_t)x1);
		t = x1, x1 = x2, x2 = t;
	}
	if (ys) {
		stk((uint16_t)(sp - 8), (uint16_t)y2);
		stk((uint16_t)(sp + 2), (uint16_t)y2);
		t = y1, y1 = y2, y2 = t;
	}
	game_moveto(x1, y2);
	wr16(b, w);
	wr16(LIN(FP_SEG(buf), (uint16_t)(FP_OFF(buf) + 2)), h);
	stk((uint16_t)(sp - 6), rBP);
	stk((uint16_t)(sp - 10), rSI);
	stk((uint16_t)(sp - 12), rDI);
	stk((uint16_t)(sp - 14), h);
	stk((uint16_t)(sp - 16), w);
	stk((uint16_t)(sp - 18), FP_SEG(buf));
	stk((uint16_t)(sp - 20), (uint16_t)(FP_OFF(buf) + 4));
	stk((uint16_t)(sp - 22), 0x3f8e);
	stk((uint16_t)(sp - 24), 0x01d5);
	/* getimage's bp, and its si and di: the box's left and bottom */
	return image(0, FP(FP_SEG(buf), (uint16_t)(FP_OFF(buf) + 4)), w, h, (uint16_t)(sp - 26), bp0,
	             (uint16_t)x1, (uint16_t)y2);
}

/* 3f8e:01dc put_picture(x, y, buf): a picture saved as above, its upper left
 * corner at (x, y) */
int game_put_picture(int16_t x, int16_t y, farptr buf, uint16_t sp)
{
	int k = image_vesa(1);
	uint16_t w = rd16(LIN(FP_SEG(buf), FP_OFF(buf))), h = rd16(LIN(FP_SEG(buf), (uint16_t)(FP_OFF(buf) + 2)));

	game_dx_set = 0;
	if (k < 0 || !hal_c_can_image(k, 1) || !w || !h || !hal_c_buffer_ok(FP_SEG(buf)))
		return -1;
	game_moveto(x, (int16_t)(h + y - 1));
	stk((uint16_t)(sp - 6), rBP);
	stk((uint16_t)(sp - 8), h);
	stk((uint16_t)(sp - 10), w);
	stk((uint16_t)(sp - 12), FP_SEG(buf));
	stk((uint16_t)(sp - 14), (uint16_t)(FP_OFF(buf) + 4));
	stk((uint16_t)(sp - 16), 0x3f8e);
	stk((uint16_t)(sp - 18), 0x0212);
	return image(1, FP(FP_SEG(buf), (uint16_t)(FP_OFF(buf) + 4)), w, h, (uint16_t)(sp - 20),
	             (uint16_t)(sp - 6), rSI, rDI);
}

/*
 * What the original's code leaves on the stack below the stack pointer: its
 * frames and the words it pushes. The game's computer shopper (2d09:0165)
 * reads a list on the stack that it never fills, so the leftovers there
 * decide what it buys, and a C function has to leave them as the original
 * did. sp is where the caller's words start (its first argument).
 */
static void put(uint16_t sp, int below, uint16_t v)
{
	wrs16(SSA((uint16_t)(sp - below)), v);
}

/* moveto: its bp */
void game_moveto_stack(uint16_t sp)
{
	put(sp, 6, rBP);
}

/* lineto: bp, di, si and the end it was given, and its two arguments as its
 * clipping left them */
void game_lineto_stack(uint16_t sp)
{
	put(sp, 6, rBP);
	put(sp, 8, rDI);
	put(sp, 10, rSI);
	put(sp, 12, end_x);
	put(sp, 14, end_y);
	put(sp, 0, arg_x);
	put(sp, -2, arg_y);
}

/* draw_hline and draw_vline: bp and si, then lineto's call from them (its
 * words, its return address in 3f8e and its frame), which covers what the
 * calls of the colour and moveto left before it */
void game_line_stack(uint16_t sp, int vline)
{
	put(sp, 6, rBP);
	put(sp, 8, rSI);
	put(sp, 10, arg_y);
	put(sp, 12, arg_x);
	put(sp, 14, 0x3f8e);
	put(sp, 16, vline ? 0x0117 : 0x00ec);
	put(sp, 18, (uint16_t)(sp - 6));
	put(sp, 20, rDI);
	put(sp, 22, rds16(SSA((uint16_t)(sp + (vline ? 0 : 4))))); /* its si: x, or y */
	put(sp, 24, end_x);
	put(sp, 26, end_y);
}

/*
 * Stage 30: what the stage 28 functions leave below the stack pointer, as
 * the original's code does (above): with the port drawing natively, none of
 * their routines pushes more than these, and the bank switch is native.
 */

/* set_colour, point and getpixel: their bp */
void game_frame_stack(uint16_t sp)
{
	put(sp, 6, rBP);
}

/* draw_point: bp, then its calls of set_colour and point (their words,
 * return addresses in 3f8e and frames) */
void game_draw_point_stack(uint16_t sp)
{
	put(sp, 6, rBP);
	put(sp, 8, rds16(SSA((uint16_t)(sp + 2))));
	put(sp, 10, rds16(SSA(sp)));
	put(sp, 12, 0x3f8e);
	put(sp, 14, 0x022e);
	put(sp, 16, (uint16_t)(sp - 6));
}

/* fg_rect, its frame b (its bp): bp, di, si, and the local its mode's loop
 * keeps; bp, si and di what its code finds in them */
static void fg_rect_frame(uint16_t b, uint16_t bp, uint16_t si, uint16_t di)
{
	stk(b, bp);
	stk((uint16_t)(b - 8), di);
	stk((uint16_t)(b - 10), si);
	if (rect_vesa())
		stk8((uint16_t)(b - 6), (uint8_t)hal_c_rect_local);
	else
		stk((uint16_t)(b - 4), hal_c_rect_local);
}

void game_fg_rect_stack(uint16_t sp)
{
	fg_rect_frame((uint16_t)(sp - 6), rBP, rSI, rDI);
}

/* draw_box: bp, its local and argument words its swaps go through, si, di,
 * and its call of fg_rect (the box's corners in order) */
void game_draw_box_stack(uint16_t sp)
{
	int16_t x1 = (int16_t)rds16(SSA(sp)), y1 = (int16_t)rds16(SSA((uint16_t)(sp + 2)));
	int16_t x2 = (int16_t)rds16(SSA((uint16_t)(sp + 4))), y2 = (int16_t)rds16(SSA((uint16_t)(sp + 6)));
	int16_t t;
	put(sp, 6, rBP);
	put(sp, 10, rSI);
	put(sp, 12, rDI);
	/* set_colour's words and frame go under fg_rect's call */
	if (x1 > x2) {
		put(sp, 8, (uint16_t)x2);
		put(sp, -4, (uint16_t)x1);
		t = x1, x1 = x2, x2 = t;
	}
	if (y1 > y2) {
		put(sp, 8, (uint16_t)y2);
		put(sp, -6, (uint16_t)y1);
		t = y1, y1 = y2, y2 = t;
	}
	put(sp, 14, (uint16_t)y2);
	put(sp, 16, (uint16_t)y1);
	put(sp, 18, (uint16_t)x2);
	put(sp, 20, (uint16_t)x1);
	put(sp, 22, 0x3f8e);
	put(sp, 24, 0x0161);
	fg_rect_frame((uint16_t)(sp - 26), (uint16_t)(sp - 6), (uint16_t)x1, (uint16_t)y1);
}
