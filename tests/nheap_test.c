/*
 * Checks for the native heap (src/nheap.c) that need no game files, so they
 * run on GitHub Actions: `make test-nheap` builds and runs them. Exits 0
 * when every check holds and prints each one that does not.
 */
#include "cpu.h"
#include "machine.h"
#include "nheap.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

Cpu cpu;

void logf_(const char *fmt, ...)
{
	(void)fmt;
}

static int failures;

#define CHECK(cond)                                                      \
	do {                                                                 \
		if (!(cond)) {                                                   \
			printf("FAILED line %d: %s\n", __LINE__, #cond);             \
			failures++;                                                  \
		}                                                                \
	} while (0)

/* the room a block has from seg:0004, as Borland's heap would round it */
static uint32_t room(uint32_t size) { return ((size + 19) >> 4) * 16 - 4; }

int main(void)
{
	static uint16_t segs[0x2000];
	uint16_t a, b, c, seg;
	uint32_t i, n, s;

	nheap_init();

	/* every segment starts as on the PC: segment * 16 */
	for (s = 0; s < 0x10000; s++)
		CHECK(LIN(s, 0x1234) == (s << 4) + 0x1234);

	/* off: nothing is handed out */
	nheap_enable(0);
	CHECK(!nheap_alloc(100, &a));
	nheap_enable(1);

	/* sizes the native heap leaves to the game's own heap */
	CHECK(!nheap_alloc(0, &a));
	CHECK(!nheap_alloc(NHEAP_MAX + 1, &a));

	/* a block: its own segment, above the game's 1 MB, header and cleared data */
	CHECK(nheap_alloc(100, &a));
	CHECK(nheap_owns(a) && nheap_size(a) == 100);
	CHECK(a >= 0xD000 && a < 0xF000);
	CHECK(LIN(a, 0) >= MEM_SIZE);
	CHECK(LIN(a, 0) % 16 == 0);
	CHECK(mem[LIN(a, 0)] + 256 * mem[LIN(a, 1)] == (100 + 19) >> 4);
	for (i = 4; i < 4 + room(100); i++)
		CHECK(mem[LIN(a, i)] == 0);

	/* blocks never overlap, counting the rounding */
	CHECK(nheap_alloc(1, &b));
	CHECK(nheap_alloc(NHEAP_MAX, &c));
	CHECK(b != a && c != a && c != b);
	CHECK(LIN(b, 0) >= LIN(a, 4 + room(100)) || LIN(a, 0) >= LIN(b, 4 + room(1)));
	CHECK(LIN(c, 0) >= LIN(b, 4 + room(1)) || LIN(b, 0) >= LIN(c, 4 + room(NHEAP_MAX)));
	memset(mem + LIN(c, 4), 0xAB, room(NHEAP_MAX));
	memset(mem + LIN(a, 4), 0x11, room(100));
	CHECK(mem[LIN(c, 4)] == 0xAB && mem[LIN(c, 4 + room(NHEAP_MAX) - 1)] == 0xAB);
	CHECK(mem[LIN(b, 4)] == 0);

	/* freeing gives the segment back to its PC address, and the memory and
	 * segment are reused, cleared */
	nheap_free(a);
	CHECK(!nheap_owns(a) && nheap_size(a) == 0);
	CHECK(LIN(a, 4) == ((uint32_t)a << 4) + 4);
	CHECK(nheap_alloc(100, &seg));
	CHECK(seg == a);
	for (i = 4; i < 4 + room(100); i++)
		CHECK(mem[LIN(seg, i)] == 0);
	nheap_free(seg);
	nheap_free(b);
	nheap_free(c);
	nheap_free(c); /* a second free of the same block does nothing */
	CHECK(!nheap_owns(c));

	/* far more than DOS's 640 KB: 300 blocks of 64 KB (about 19 MB) */
	for (n = 0; n < 300; n++) {
		CHECK(nheap_alloc(NHEAP_MAX, &segs[n]));
		mem[LIN(segs[n], 4)] = (uint8_t)n;
		mem[LIN(segs[n], 4 + NHEAP_MAX - 1)] = (uint8_t)(n + 1);
	}
	for (n = 0; n < 300; n++) {
		CHECK(mem[LIN(segs[n], 4)] == (uint8_t)n);
		CHECK(mem[LIN(segs[n], 4 + NHEAP_MAX - 1)] == (uint8_t)(n + 1));
		nheap_free(segs[n]);
	}

	/* out of segments: the next block is left to the game's own heap, and
	 * a freed segment can be handed out again */
	for (n = 0; n < 0x2000; n++)
		CHECK(nheap_alloc(16, &segs[n]));
	CHECK(!nheap_alloc(16, &seg));
	nheap_free(segs[77]);
	CHECK(nheap_alloc(16, &seg) && seg == segs[77]);
	for (n = 0; n < 0x2000; n++)
		nheap_free(segs[n]);

	/* every segment is back where it started */
	for (s = 0; s < 0x10000; s++)
		CHECK(LIN(s, 0) == s << 4);

	if (failures) {
		printf("native heap checks: %d failed\n", failures);
		return 1;
	}
	printf("native heap checks: all passed\n");
	return 0;
}
