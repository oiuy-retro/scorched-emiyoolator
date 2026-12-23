/*
 * Rewritten functions: the game's own functions as plain C (rewrite.c,
 * rewrite_list.h), called in place of their translated code. Each one does
 * exactly what the original did to the game's state, registers, memory and
 * instruction count included, so every test run stays the same with it.
 *
 * --rewrite-check N (SCORCH_REWRITE_CHECK=N) runs every call both ways from
 * the same state: the rewrite, then the original translated code, and logs
 * any difference in registers, flags, the FPU, the instruction count, the
 * looks at the time (the poll clock), the stack around the call and the data
 * the function owns; the first 100 calls of each function and every Nth one
 * also over all of the memory and the picture. The game goes on with the
 * original's result. Rewrites that call other functions are not run twice:
 * --rewrite-trace FILE writes the machine's state as each starts and returns,
 * and the same run with --no-rewrite (the originals, traced the same way)
 * must give the same file.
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
void rw_init(int on, int check, const char *trace_file);
/* test runs (--stack-check NAMES with --stack-log FILE, before rw_init): the
 * functions named (a comma-separated list) are traced, the rewrites call
 * them through their addresses only (rw_direct_off), and on each return what
 * they left on the stack below the stack pointer goes to the log: which of
 * the 128 bytes there the call changed, and all 128; scripts/stack-check.sh
 * compares the log of a run with the rewrites with one of the originals as
 * both run (tools/stack_cmp.py) */
void rw_stack_check(const char *names, const char *log_file);
extern int rw_direct_off;
void rw_stats(void);

#endif
