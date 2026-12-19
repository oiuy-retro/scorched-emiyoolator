/*
 * The native heap: the game's malloc/new blocks in host memory (nheap.c).
 *
 * The game is a 16-bit DOS program: its heap lived in the 640 KB below the
 * video memory, and how much it needs grows with the screen size (the ground
 * keeps a block per screen column). On desktop builds (NATIVE_HEAP) the C
 * runtime's malloc, farmalloc, realloc and free run natively (hal.c) and hand
 * out blocks from host memory above the game's 1 MB, each one reached through
 * a segment of its own (see LIN in cpu.h). The game keeps its far pointers,
 * segment:0004 as before; only where they lead changes.
 */
#ifndef NHEAP_H
#define NHEAP_H

#include <stddef.h>
#include <stdint.h>

/* the native heap hands out blocks (off: the game's own heap only) */
extern int nheap_on;

/* first thing at start-up: the host memory for the game (desktop) */
void nheap_init(void);
void nheap_enable(int on);

/* a block of size bytes (1 to NHEAP_MAX): its segment, the data at seg:0004;
 * 0 when the native heap cannot (off, too large, out of segments or memory) */
#define NHEAP_MAX 0xFFE0u
int nheap_alloc(uint32_t size, uint16_t *seg);
/* seg is a native heap block's */
int nheap_owns(uint16_t seg);
uint32_t nheap_size(uint16_t seg);
void nheap_free(uint16_t seg);
void nheap_stats(void);
/* the live blocks as one hash, and how many there are (--state-log) */
uint32_t nheap_hash(uint32_t *blocks);
/* the end of the memory in use (MEM_SIZE and the native heap's blocks) */
size_t nheap_top(void);

#endif
