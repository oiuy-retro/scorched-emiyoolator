/*
 * Rewritten functions: the game's own functions as plain C (rewrite.c,
 * rewrite_list.h), called in place of their translated code. Each one does
 * exactly what the original did to the game's state, registers, memory and
 * instruction count included, so every test run stays the same with it.
 *
 * SCORCH_REWRITE_CHECK=N runs every Nth call both ways from the same state:
 * the rewrite, then the original translated code, and logs any difference
 * in registers, memory, the picture, the instruction count or the looks at
 * the time (the poll clock). The game goes on with the original's result.
 */
#ifndef REWRITE_H
#define REWRITE_H

#include <stdint.h>

extern int rw_on;

enum {
#define RW(name, cs, ip, sig) RW_##name,
#include "rewrite_list.h"
#undef RW
	RW_COUNT
};

/* at the function's entry (compiled code): 1 if the rewrite ran it */
int rw_run(int id);
/* after the game is loaded: check each function's bytes; on: use them */
void rw_init(int on, int check);
void rw_stats(void);

#endif
