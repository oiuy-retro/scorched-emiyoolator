/*
 * The game's data segment (DGROUP) moved out of the DOS memory into native
 * memory (docs/REWRITE_PLAN.md, chunk 10).
 *
 * When the game's main() starts (after the runtime's start-up code has set up
 * the data segment), mv_start() copies the segment into mv_mem, a native array,
 * and from then on every memory access of the game finds it there: the
 * accessors of src/cpu.h (rd8 ... wr32) send any address in it, whatever
 * segment and offset it came from, to mv_mem. Its copy in the DOS memory is
 * left as it was and nothing reads it. Only the part the stack segment can't
 * reach moves (mv_lim bytes): the stack's own accessors (rds16 ...) don't look.
 * When main() returns, mv_stop() copies it back.
 *
 * What reads the DOS memory directly instead of through the accessors must
 * know: the comparisons of runs (the event trace, the state record, the
 * rewrite trace) take their bytes through mv_bytes(), the fill of ops.c
 * str_stos looks itself, and the rest (loading the program, the PSP, the
 * BIOS, the heap's own blocks, the code the interpreter decodes) is never in
 * the data segment. The checks that compare all of memory (--rewrite-check,
 * SCORCH_NATIVE_CHECK) run with it in place.
 *
 * src/dg_names.h names the variables in it that are known (tools/dg_names.py).
 */
#ifndef MV_H
#define MV_H
#include <stdint.h>

#define MV_DGSEG (LOAD_SEG + 0x4F38) /* the game's data segment */

void mv_start(void);
void mv_stop(void);
/* the n bytes at linear address a as the game sees them: a pointer into the
 * DOS memory, or, where they touch the moved segment, into tmp (n bytes) */
const uint8_t *mv_bytes(uint32_t a, uint32_t n, uint8_t *tmp);
#endif
