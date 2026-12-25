/*
 * The game's functions as real C functions (stage 26): C arguments and C
 * results, the work done on the game's data where it lives (src/mv.h), with
 * no simulated registers, stack or instruction count. src/game_math.c has
 * them; the rewrites call them directly (GAME_STACK, tools/lib_calls.py),
 * and the translated code reaches them through the rewrites' adapters in
 * src/rewrite.c, which put the arguments in and the result where the game's
 * calling convention wants it.
 */
#ifndef GAME_H
#define GAME_H
#include <stdint.h>
#include "libc_game.h"

/* the game's data segment, a word at offset o (where it lives: src/mv.h) */
#define GV16(o) rd16(LIN(MV_DGSEG, (uint16_t)(o)))
#define SET_GV16(o, v) wr16(LIN(MV_DGSEG, (uint16_t)(o)), (uint16_t)(v))

/* the game's random numbers (2d09:0099, 2d09:048b) and Borland's rand()
 * (0110:1fa5), which fills their table as a game starts */
uint16_t game_r250(void);
uint16_t game_random(uint16_t n); /* r250() modulo n, 0 for n = 0 */
uint16_t game_rand(void);         /* 0 to 0x7fff */
/* Borland's long multiply (F_LXMUL@): the low 32 bits of a times b */
uint32_t game_lxmul(uint32_t a, uint32_t b);
/* Borland's float to long (0110:14df): v with the fraction chopped; the
 * 64-bit "integer indefinite" (low word 0) where it doesn't fit */
uint32_t game_ftol(double v);
/* Borland's long division (LDIV@, LUDIV@, LMOD@, LUMOD@ at 0110:1816, 181d,
 * 1825, 182d): a by b, which isn't 0; how: GAME_LUNSIGNED and GAME_LMOD.
 * As C does it: the quotient chopped towards 0, the remainder with a's sign,
 * wrapping on 32 bits. game_ldiv_stack() writes the words the original
 * leaves below the stack pointer sp0 it was called with (its pushes). */
#define GAME_LUNSIGNED 1
#define GAME_LMOD 2
uint32_t game_ldiv(uint32_t a, uint32_t b, int how);
void game_ldiv_stack(uint16_t sp0, int how, uint32_t a, uint32_t b);
/* Borland's long shifts (LXLSH@, LXRSH@, LXURSH@ at 0110:18c4, 18e5, 1905):
 * v by n bits as the 16-bit original does them, also for n of 32 and up
 * (where C's shifts are undefined) */
uint32_t game_lshl(uint32_t v, uint8_t n);
uint32_t game_lsar(uint32_t v, uint8_t n);
uint32_t game_lshr(uint32_t v, uint8_t n);

/* the round shapes' aspect (3edc:0019, src/game_draw.c): r (or 1 / r)
 * becomes the scale of x (or of y) offsets, none for 1 */
void game_set_aspect(double r);
/* a point at (x, y) from the centre (cx, cy), its x or y offset scaled by
 * the aspect (3edc:00ce, 3d80:0a4e) */
typedef struct {
	int16_t x, y;
} GamePoint;
GamePoint game_aspect_point(int16_t cx, int16_t cy, int16_t x, int16_t y);
/* the rewrites' adapter (src/game_draw.c): x, y and the two far pointers at
 * sp + 4 on (as the game's call left them), the centre at c, c + 2; AX and
 * DX as the original leaves them */
void aspect_point_far(uint16_t c, uint16_t sp);
/* the graphics library's colour, point and pixel read, where the port draws
 * natively (src/game_draw.c); -1 where the original's code has to run */
int game_set_colour(uint16_t c);
/* dx as the original's code leaves it, where it changes it */
extern int game_dx_set;
extern uint16_t game_dx;
#define GAME_DX() do { if (game_dx_set) rDX = game_dx; } while (0)
int game_point(int16_t x, int16_t y);
int game_getpixel(int16_t x, int16_t y);
int game_draw_point(int16_t x, int16_t y, uint16_t c);
int game_fg_rect(int16_t x1, int16_t x2, int16_t y1, int16_t y2);
int game_draw_box(int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint16_t c);
int game_moveto(int16_t x, int16_t y);
int game_lineto(int16_t x, int16_t y);
int game_draw_hline(int16_t x1, int16_t x2, int16_t y, uint16_t c);
int game_draw_vline(int16_t x, int16_t y1, int16_t y2, uint16_t c);
int game_getimage(farptr buf, uint16_t w, uint16_t h, uint16_t sp);
int game_putimage(farptr buf, uint16_t w, uint16_t h, uint16_t sp);
int game_save_picture(int16_t x1, int16_t y1, int16_t x2, int16_t y2, farptr buf, uint16_t sp);
int game_put_picture(int16_t x, int16_t y, farptr buf, uint16_t sp);
/* what the original's code leaves below the stack pointer (src/game_draw.c) */
void game_moveto_stack(uint16_t sp);
void game_lineto_stack(uint16_t sp);
void game_line_stack(uint16_t sp, int vline);
void game_frame_stack(uint16_t sp);
void game_draw_point_stack(uint16_t sp);
void game_fg_rect_stack(uint16_t sp);
void game_draw_box_stack(uint16_t sp);

/* the players' routines (src/game_player.c) on the tanks' records (tank.h) */
struct Tank;
int16_t game_next_tank(farptr i, farptr t);
int16_t game_next_tank_in_play(farptr i, farptr t);
int16_t game_tank_fuel(const struct Tank *t);
void game_tank_burn_fuel(struct Tank *t, int16_t n);
int16_t game_shown_angle(void);
/* the players', teams' and computer players' decision routines (src/game_logic.c);
 * -1 where the original's code has to run */
int16_t game_tank_is_computer(const struct Tank *t);
int16_t game_tank_countdown(const struct Tank *t);
void game_tank_set_countdown(struct Tank *t, int16_t n);
int16_t game_tanks_are_enemies(const struct Tank *a, const struct Tank *b);
int game_count_near_colour(int16_t x, int16_t y);
int game_line_step(int16_t x, int16_t y);
int16_t game_is_guidance(int16_t item);
void game_ai_correct(struct Tank *t);
void game_shark_step(struct Tank *t);
int16_t game_teams_go_on(int16_t counts[10], int16_t *last);
int game_count_teams(void);
/* what their original code leaves (src/game_logic.c): below the stack
 * pointer sp0 they were called with, and in AX and DX */
void game_logic_bp_stack(uint16_t sp0);
void game_logic_bp_si_stack(uint16_t sp0);
void game_logic_pixel_stack(uint16_t sp0, int16_t x, int16_t y, uint16_t cs, uint16_t ip, int di);
void game_near_colour_leaves(int c, uint16_t *ax, uint16_t *dx);
void game_ai_correct_leaves(uint16_t sp0, const struct Tank *t, uint16_t *ax, uint16_t *dx);
void game_shark_step_leaves(uint16_t sp0, const struct Tank *t, uint16_t *ax, uint16_t *dx);
void game_teams_go_on_stack(uint16_t sp0, const int16_t counts[10], int16_t last);
/* stage 35: the play of a round in simultaneous play (src/game_turn.c), C
 * functions that call translated code (src/game_call.h): in the original's
 * frame f, after its prologue; 0 where the interpreter took over in a callee
 * (the original's code carries on) */
struct GameFrame;
int game_round_play(struct GameFrame *f);
int game_keys_play(struct GameFrame *f);
int game_key_action(struct GameFrame *f);
int game_computer_step(struct GameFrame *f);
int game_round_countdowns(struct GameFrame *f);

/* Borland's low-level files, its search for files and its date and time
 * (src/game_io.c), on the port's files and clock (src/dos.c); an error sets
 * errno and gives -1 */
int16_t game_ioerror(int16_t code);
int16_t game_read(uint16_t fd, farptr buf, uint16_t n);
int16_t game_write(uint16_t fd, farptr buf, uint16_t n);
int32_t game_lseek(uint16_t fd, int32_t offset, uint16_t how);
int16_t game_close(uint16_t fd);
int16_t game_open(farptr path, uint16_t oflag);
int16_t game_creat(farptr path, uint16_t attr);
int16_t game_unlink(farptr path);
int16_t game_rename(farptr from, farptr to);
int16_t game_chmod(farptr path, uint16_t func, uint16_t attr);
int16_t game_findfirst(farptr path, farptr ffblk, uint16_t attr);
int16_t game_findnext(farptr ffblk);
void game_getdate(farptr d);
void game_gettime(farptr t);

/*
 * A rewrite's direct call of one of them: the n argument words a_[0..n-1]
 * and the return address ret (in the rewrite's segment) are written below
 * the stack pointer, where the original call left them and the stack pointer
 * isn't moved. The game reads that dead stack in one place (the weights of a
 * computer player's choice in the shop, 2d09:0165, an array its caller fills
 * only in part), and what it finds there decides a pick.
 */
#define GAME_STACK(n, ret)                                                          \
	do {                                                                        \
		int k_;                                                             \
		for (k_ = 0; k_ < (n); k_++)                                        \
			wrs16(SSA(rSP - 2 * ((n) - k_)), a_[k_]);                   \
		wrs16(SSA(rSP - 2 * (n) - 2), sCS);                                 \
		wrs16(SSA(rSP - 2 * (n) - 4), (ret));                               \
	} while (0)
/* the same where the caller pushed the words itself */
#define GAME_STACK_PUSHED(ret)                                                      \
	do {                                                                        \
		wrs16(SSA(rSP - 2), sCS);                                           \
		wrs16(SSA(rSP - 4), (ret));                                         \
	} while (0)
#endif
