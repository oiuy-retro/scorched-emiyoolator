/*
 * The native heap (see nheap.h).
 *
 * Host memory is one reserved range: the game's 1 MB + 64 KB first, exactly
 * as before, then the heap's blocks above it, committed as the heap grows.
 * Every block gets a segment of its own from a range the game never uses
 * otherwise (D000-EFFF, where a PC has no memory of its own here); the
 * segment table (seg_base) points that segment at the block, with the
 * Borland block header the runtime keeps at seg:0000 and the data at
 * seg:0004, where the game expects them.
 *
 * Blocks are reused by size (16-byte steps), freed memory is never handed
 * back to the system, and everything happens in the same order in the
 * recompiled code and the interpreter, so test runs stay reproducible.
 */
#include "nheap.h"
#include "cpu.h"
#include "machine.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int nheap_on;

#ifdef NATIVE_HEAP

#ifdef _WIN32
#include <windows.h>
#else
#include <sys/mman.h>
#endif

uint8_t *mem;
uint32_t seg_base[0x10000];

#define ARENA_START 0x120000u /* above the 1 MB + 64 KB, on a 64 KB boundary */
#define SEL_FIRST 0xD000u
#define SEL_COUNT 0x2000u
#define PARAS(size) (((size) + 19) >> 4) /* as Borland's heap rounds: header + data */
#define CLASSES (PARAS(NHEAP_MAX) + 1)

static uint32_t reserved, committed, top = ARENA_START;
static uint32_t free_head[CLASSES];                 /* freed blocks by size class */
static uint32_t sel_start[SEL_COUNT], sel_size[SEL_COUNT];
static uint16_t sel_free[SEL_COUNT], sel_nfree, sel_next;
static uint64_t n_alloc, n_free, n_decline;
static uint32_t live_blocks, live_bytes, peak_blocks, peak_bytes;

static int commit_to(uint32_t end)
{
	if (end <= committed)
		return 1;
	if (end > reserved)
		return 0;
	end = (end + 0xFFFFFu) & ~0xFFFFFu; /* 1 MB steps */
	if (end > reserved)
		end = reserved;
#ifdef _WIN32
	if (!VirtualAlloc(mem + committed, end - committed, MEM_COMMIT, PAGE_READWRITE))
		return 0;
#endif
	committed = end;
	return 1;
}

void nheap_init(void)
{
	uint32_t want = sizeof(void *) >= 8 ? 1024u << 20 : 256u << 20;
	uint32_t i;

	for (; want >= 16u << 20; want /= 2) {
#ifdef _WIN32
		mem = VirtualAlloc(NULL, want, MEM_RESERVE, PAGE_NOACCESS);
#else
		mem = mmap(NULL, want, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
		if (mem == MAP_FAILED)
			mem = NULL;
#endif
		if (mem)
			break;
	}
	if (!mem) {
		fprintf(stderr, "cannot reserve memory for the game\n");
		exit(1);
	}
	reserved = want;
	if (!commit_to(ARENA_START)) {
		fprintf(stderr, "cannot commit memory for the game\n");
		exit(1);
	}
	for (i = 0; i < 0x10000u; i++)
		seg_base[i] = i << 4;
}

void nheap_enable(int on)
{
	nheap_on = on;
	LOG("native heap: %s (%u MB of address space)", on ? "on" : "off", reserved >> 20);
}

int nheap_owns(uint16_t seg)
{
	uint32_t k = (uint32_t)seg - SEL_FIRST;
	return k < SEL_COUNT && sel_start[k];
}

uint32_t nheap_size(uint16_t seg)
{
	return nheap_owns(seg) ? sel_size[seg - SEL_FIRST] : 0;
}

int nheap_alloc(uint32_t size, uint16_t *seg)
{
	uint32_t cls, start, k;

	if (!nheap_on || size == 0 || size > NHEAP_MAX)
		goto decline;
	if (sel_nfree)
		k = sel_free[--sel_nfree];
	else if (sel_next < SEL_COUNT)
		k = sel_next++;
	else
		goto decline;
	/* the same size as Borland's heap would give: whole paragraphs, the
	 * 4-byte header included, so a write a little past the size the game
	 * asked for lands in the block's own slack, as it does on DOS */
	cls = PARAS(size);
	if (free_head[cls]) {
		start = free_head[cls];
		memcpy(&free_head[cls], mem + start, 4);
	} else {
		start = top;
		if (!commit_to(top + cls * 16)) {
			sel_free[sel_nfree++] = (uint16_t)k;
			goto decline;
		}
		top += cls * 16;
	}
	/* the header Borland's heap keeps at seg:0 (the size in paragraphs),
	 * then the data, cleared */
	memset(mem + start, 0, cls * 16);
	mem[start] = (uint8_t)cls;
	mem[start + 1] = (uint8_t)(cls >> 8);
	sel_start[k] = start;
	sel_size[k] = size;
	*seg = (uint16_t)(SEL_FIRST + k);
	seg_base[*seg] = start;
	n_alloc++;
	live_blocks++;
	live_bytes += cls * 16;
	if (live_blocks > peak_blocks)
		peak_blocks = live_blocks;
	if (live_bytes > peak_bytes)
		peak_bytes = live_bytes;
	return 1;
decline:
	n_decline++;
	return 0;
}

void nheap_free(uint16_t seg)
{
	uint32_t k = (uint32_t)seg - SEL_FIRST, cls, start;
	if (!nheap_owns(seg))
		return;
	start = sel_start[k];
	cls = PARAS(sel_size[k]);
	memcpy(mem + start, &free_head[cls], 4);
	free_head[cls] = start;
	sel_start[k] = 0;
	sel_size[k] = 0;
	seg_base[seg] = (uint32_t)seg << 4;
	sel_free[sel_nfree++] = (uint16_t)k;
	n_free++;
	live_blocks--;
	live_bytes -= cls * 16;
}

#ifdef NHEAP_CHECK
static uint64_t n_bad, n_slack;

uint32_t nheap_lin(uint16_t seg, uint16_t off)
{
	uint32_t k = (uint32_t)seg - SEL_FIRST;
	if (k < SEL_COUNT) {
		if (!sel_start[k] || off < 4 || off >= PARAS(sel_size[k]) * 16) {
			if (n_bad++ < 20)
				LOG("native heap check: %04x:%04x (from code near %04x:%04x) is %s", seg, off,
				    cpu.s[S_CS], cpu.ip, !sel_start[k] ? "not a live block" : "outside its block");
		} else if (off >= 4 + sel_size[k] && n_slack++ < 5) {
			LOG("native heap check: %04x:%04x (from code near %04x:%04x) is past the %u bytes asked "
			    "for, inside the block's rounding (as on DOS)",
			    seg, off, cpu.s[S_CS], cpu.ip, sel_size[k]);
		}
	}
	return seg_base[seg] + off;
}
#endif

/* the end of the memory in use: the game's 1 MB + 64 KB and the heap's blocks */
size_t nheap_top(void)
{
	return top;
}

/* --state-log: the live blocks' sizes and contents, by segment (the same
 * calls in the same order give the same segments), as one hash */
uint32_t nheap_hash(uint32_t *blocks)
{
	uint32_t h = 2166136261u, k, i, n = 0;
	for (k = 0; k < sel_next; k++) {
		if (!sel_start[k])
			continue;
		n++;
		h = (h ^ k ^ sel_size[k] << 16) * 16777619u;
		for (i = 0; i < sel_size[k]; i++)
			h = (h ^ mem[sel_start[k] + 4 + i]) * 16777619u;
	}
	*blocks = n;
	return h;
}

void nheap_stats(void)
{
#ifdef NHEAP_CHECK
	LOG("native heap check: %llu bad addresses, %llu inside a block's rounding", (unsigned long long)n_bad,
	    (unsigned long long)n_slack);
#endif
	if (!nheap_on)
		return;
	LOG("native heap: %llu blocks given, %llu freed, %llu left to the DOS heap; at most %u blocks, %u KB at once",
	    (unsigned long long)n_alloc, (unsigned long long)n_free, (unsigned long long)n_decline, peak_blocks,
	    peak_bytes >> 10);
}

#else /* the Miyoo build: the game's own heap, as on DOS */

uint32_t nheap_hash(uint32_t *blocks) { *blocks = 0; return 0; }
size_t nheap_top(void) { return MEM_SIZE; }
void nheap_init(void) {}
void nheap_enable(int on) { nheap_on = 0; }
int nheap_alloc(uint32_t size, uint16_t *seg) { return 0; }
int nheap_owns(uint16_t seg) { return 0; }
uint32_t nheap_size(uint16_t seg) { return 0; }
void nheap_free(uint16_t seg) {}
void nheap_stats(void) {}

#endif
