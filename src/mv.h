/*
 * The game's variables that only rewritten code uses, moved out of the DOS data
 * segment (DGROUP) into native memory (docs/REWRITE_PLAN.md, chunk 10).
 *
 * src/mv_list.h lists them, one MV(offset) line each, by their offset in DGROUP
 * (a word each). tools/mv_pick.py chooses them: every access to them in the
 * rewrites (src/rw_*.c) is a plain DGW(o) or SET_DGW(o, v), in rewrites that are
 * checked by the trace and never hand over to the interpreter, and no function
 * that is still translated names them, or a table or record they could be in.
 * The rewrites reach them through MVW(o) and SET_MVW(o, v) instead.
 *
 * They move when the game's main() starts (after the runtime's start-up code
 * has set up the data segment), and move back when it returns: mv_start()
 * copies each from DGROUP into mv_store, mv_stop() copies them back. In
 * between, DGROUP's copy is left as it was and nothing should use it. If
 * anything else does touch those bytes (translated code, the interpreter, the
 * native parts of the port, the rewrites' other accessors), the variable is
 * given back first: its value goes back into DGROUP and it stays there
 * (mv_live[i] = 0), so the game is right whatever the choice was. Each time
 * that happens is a variable that shouldn't have been moved: --mv-watch FILE
 * logs it, and scripts/equivalence.sh runs every recorded session that way
 * and expects none.
 *
 * Whatever looks at the whole data segment to compare runs (the event trace,
 * the state record, the rewrite trace) sees the moved variables at their place:
 * mv_view_begin() puts the native values there for the look, mv_view_end()
 * puts DGROUP's own bytes back.
 *
 * Only the builds with the native heap (Windows, Linux) move them: the guard
 * is a check on each memory access, which the Miyoo build goes without.
 */
#ifndef MV_H
#define MV_H
#include <stdint.h>

enum {
#define MV(o) MV_I_##o,
#include "mv_list.h"
#undef MV
	MV_COUNT
};

extern int mv_on;                 /* moved: main() is running with rewrites */
extern uint8_t mv_live[MV_COUNT + 1]; /* this one is still moved */
extern uint16_t mv_store[MV_COUNT + 1];
extern const uint16_t mv_offset[MV_COUNT + 1];
#define MV_DGSEG (LOAD_SEG + 0x4F38) /* the game's data segment */

void mv_start(void);
void mv_stop(void);
void mv_view_begin(void);
void mv_view_end(void);
void mv_watch_open(const char *path);
void mv_watch_close(void);

/* the rewrites' accessors: the native copy while moved and DS is the data
 * segment, else (rewrites off, before main, given back, DS elsewhere) the
 * bytes in memory */
#define MVW(o) mv_rd(MV_I_##o, 0x##o)
#define SET_MVW(o, v) mv_wr(MV_I_##o, 0x##o, (uint16_t)(v))
static inline uint16_t mv_rd(int i, uint16_t o)
{
	if (__builtin_expect(mv_live[i] && sDS == MV_DGSEG, 1))
		return mv_store[i];
	return rd16(LIN(sDS, o));
}
static inline void mv_wr(int i, uint16_t o, uint16_t v)
{
	if (__builtin_expect(mv_live[i] && sDS == MV_DGSEG, 1))
		mv_store[i] = v;
	else
		wr16(LIN(sDS, o), v);
}
#endif
