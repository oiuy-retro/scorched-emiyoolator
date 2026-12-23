/*
 * Native replacements for the game's hardware routines (hal_list.h).
 *
 * The game drives the PC's hardware from a handful of small routines: the
 * speaker and the timer through sound(), nosound() and delay(), the colour
 * table, and Fastgraph's drawing primitives. With hal_on, those run as native
 * code on the same state the simulated hardware keeps (the picture memory,
 * the colour table, the speaker), instead of one simulated port or memory
 * access at a time. Everything else in the game, and its logic, stays as it
 * was. A native routine returns 0, having changed nothing, whenever the
 * hardware is in a state it does not handle; the original code then runs.
 */
#ifndef HAL_H
#define HAL_H

#include <stdint.h>

extern int hal_on;
extern int hal_checking;

enum {
#define HAL(name, cs, ip, resume, sig) HAL_##name,
#include "hal_list.h"
#undef HAL
	HAL_COUNT
};

/* run native routine id at its address (compiled code and the interpreter);
 * 0: the original code runs */
int hal_run(int id);
/* SCORCH_NATIVE_CHECK=N: every Nth call of a drawing routine runs both the
 * native routine and the original, and compares what they leave; this is
 * where the original reaches the routine's resume address */
void hal_check_done(int id);

/* stage 28: the native point and pixel read for the game's C functions
 * (src/game_draw.c), with the picture state left as the routines above leave
 * it: vesa 0 for Mode X, 1 for VESA, (x, y) already clipped; the colour is the
 * one set (DGROUP 99c9). 0 / -1 where they can't (no native picture, the
 * checking mode, the bigger pieces), and the original's code runs */
/* what the routine leaves in dx, for code after it that reads it on (a leftover
 * the checks compare) */
extern uint16_t hal_c_dx;
int hal_c_point(int vesa, uint16_t x, uint16_t y);
int hal_c_can_point(int vesa); /* hal_c_point would draw */
int hal_c_rect(int vesa, uint16_t x1, uint16_t x2, uint16_t y1, uint16_t y2);
int hal_c_can_rect(int vesa);
/* the local rect_x keeps (its pitch less the box's bytes) or rect_v's bank */
extern uint16_t hal_c_rect_local;
int hal_c_line(int vesa, uint16_t x1, uint16_t ax, uint16_t si);
int hal_c_can_line(int vesa);
/* frame: the bp the original's code would have (it writes the stack below it
 * as the original's VESA copy does); the copy's last values, which the
 * original keeps in its frame */
int hal_c_image(int vesa, int put, uint16_t x, uint16_t y, uint16_t bo, uint16_t bs, uint16_t w, uint16_t h,
                uint16_t frame);
extern uint16_t hal_c_img_si0, hal_c_img_di0, hal_c_img_bank;
extern uint8_t hal_c_img_plane;
int hal_c_can_image(int vesa, int put);
int hal_c_buffer_ok(uint16_t seg);
int hal_c_getpixel(int vesa, uint16_t x, uint16_t y);

/* after the game is loaded: check the code at every listed address */
void hal_init(int on);
/* one bit per offset that some native routine starts at (in any segment):
 * the interpreter stops there inside a block too, to look for one */
extern uint8_t hal_ips[0x10000 / 8];
#define hal_ip_maybe(ip) (hal_ips[(uint16_t)(ip) >> 3] & (1 << ((ip) & 7)))
/* the interpreter reached cs:ip: run the native routine there, if any
 * (returns 1 and leaves CS:IP where the code carries on) */
int hal_interp(uint16_t cs, uint16_t ip);
void hal_stats(void);
/* desktop builds, after hal_init: add screen modes bigger than 1024x768 to
 * the game's list (up to the screen's size, and the one in the game folder's
 * SCORCH.CFG) */
void hal_big_modes(const char *game_dir);

#endif
