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
