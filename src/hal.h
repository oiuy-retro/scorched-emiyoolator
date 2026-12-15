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

/* after the game is loaded: check the code at every listed address */
void hal_init(int on);
/* the interpreter reached cs:ip: run the native routine there, if any
 * (returns 1 and leaves CS:IP where the code carries on) */
int hal_interp(uint16_t cs, uint16_t ip);
void hal_stats(void);

#define HAL(name, cs, ip, resume, sig) int hal_##name(void);
#include "hal_list.h"
#undef HAL

#endif
