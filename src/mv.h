/*
 * The game's variables that only rewritten code uses, moved out of the DOS data
 * segment (DGROUP) into native memory (docs/REWRITE_PLAN.md, chunk 10).
 *
 * src/mv_list.h lists them, one MV(name, offset, bytes, "what it is") line for
 * each variable or table, by its place in DGROUP. tools/mv_pick.py chooses
 * them (see there): bytes that the rewrites (src/rw_*.c) use and nothing else
 * touched in any recording, that no function still translated names by a
 * fixed address, and that the port's native code doesn't know of.
 * The rewrites reach memory through mv_rd16() and the others (below, in place
 * of rd16() and the others): an address in a moved variable or table finds its
 * native copy, wherever the address came from (a fixed offset, a table index,
 * a far pointer).
 *
 * They move when the game's main() starts (after the runtime's start-up code
 * has set up the data segment), and move back when it returns: mv_start()
 * copies each from DGROUP into mv_mem, mv_stop() copies them back. In
 * between, DGROUP's copy is left as it was and nothing should use it. If
 * anything else does touch those bytes (translated code, the interpreter, the
 * native parts of the port), the variable or table is given back first: its
 * bytes go back into DGROUP and stay there, so the game is right whatever the
 * choice was (src/cpu.h MV_TOUCH; the stack's accesses and the translated
 * code's fixed DS offsets skip that check, which the choice allows for). Each
 * time that happens is a variable that shouldn't have been moved: --mv-watch
 * FILE logs it, and scripts/equivalence.sh runs every recorded session that
 * way and expects none.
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
#include <string.h>

enum {
#define MV(name, o, n, what) MV_I_##name,
#include "mv_list.h"
#undef MV
	MV_LISTED
};

extern int mv_on;              /* main() is running with rewrites: moved */
extern uint8_t mv_mem[0x10000 + 4]; /* the moved bytes, at their offsets in DGROUP */
extern uint16_t mv_reg[0x10000 + 4]; /* byte o of DGROUP: 1 + its moved variable while moved, else 0 */
#define MV_DGSEG (LOAD_SEG + 0x4F38) /* the game's data segment */

void mv_start(void);
void mv_stop(void);
void mv_view_begin(void);
void mv_view_end(void);
void mv_watch_open(const char *path);
void mv_watch_close(void);
void mv_profile_open(const char *list, const char *out);
uint32_t mv_rdx(uint32_t a, int n);
void mv_wrx(uint32_t a, int n, uint32_t v);

/* The rewrites' memory accesses (rewrite_impl.h puts these in place of rd8 ...
 * wr32 for them): a byte of a moved variable is its native copy; the rest is
 * memory as before, without the guard (nothing moved there). */
extern int mv_profiling;
/* both ends in one moved variable (and not counting for --mv-profile): its
 * native copy, else byte by byte (mv_rdx, mv_wrx) */
#define MV_ONE(d, n) (mv_reg[d] == mv_reg[(d) + (n) - 1] && mv_reg[d] && !mv_profiling)
static inline uint8_t mv_rd8(uint32_t a)
{
	uint32_t d = a - MV_DGLIN;
	if (__builtin_expect(d < 0x10000u && mv_reg[d], 0))
		return (uint8_t)mv_rdx(a, 1);
	return rd8_ng(a);
}
static inline uint16_t mv_rd16(uint32_t a)
{
	uint32_t d = a - MV_DGLIN;
	if (__builtin_expect(d < 0x10000u && (mv_reg[d] | mv_reg[d + 1]), 0)) {
		uint16_t v;
		if (MV_ONE(d, 2)) {
			memcpy(&v, mv_mem + d, 2);
			return v;
		}
		return (uint16_t)mv_rdx(a, 2);
	}
	return rd16_ng(a);
}
static inline uint32_t mv_rd32(uint32_t a)
{
	uint32_t d = a - MV_DGLIN;
	if (__builtin_expect(d < 0x10000u && (mv_reg[d] | mv_reg[d + 1] | mv_reg[d + 2] | mv_reg[d + 3]), 0)) {
		uint32_t v;
		if (MV_ONE(d, 4)) {
			memcpy(&v, mv_mem + d, 4);
			return v;
		}
		return mv_rdx(a, 4);
	}
	return rd32_ng(a);
}
static inline void mv_wr8(uint32_t a, uint8_t v)
{
	uint32_t d = a - MV_DGLIN;
	if (__builtin_expect(d < 0x10000u && mv_reg[d], 0))
		mv_wrx(a, 1, v);
	else
		wr8_ng(a, v);
}
static inline void mv_wr16(uint32_t a, uint16_t v)
{
	uint32_t d = a - MV_DGLIN;
	if (__builtin_expect(d < 0x10000u && (mv_reg[d] | mv_reg[d + 1]), 0)) {
		if (MV_ONE(d, 2))
			memcpy(mv_mem + d, &v, 2);
		else
			mv_wrx(a, 2, v);
	} else {
		wr16_ng(a, v);
	}
}
static inline void mv_wr32(uint32_t a, uint32_t v)
{
	uint32_t d = a - MV_DGLIN;
	if (__builtin_expect(d < 0x10000u && (mv_reg[d] | mv_reg[d + 1] | mv_reg[d + 2] | mv_reg[d + 3]), 0)) {
		if (MV_ONE(d, 4))
			memcpy(mv_mem + d, &v, 4);
		else
			mv_wrx(a, 4, v);
	} else {
		wr32_ng(a, v);
	}
}

#endif
