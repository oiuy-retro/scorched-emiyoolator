/*
 * The variables moved out of the data segment (mv.h, mv_list.h).
 */
#include <stdio.h>
#include <string.h>
#include "cpu.h"
#include "machine.h"
#include "mv.h"

int mv_on, mv_guard;
uint8_t mv_live[MV_COUNT + 1];
uint16_t mv_store[MV_COUNT + 1];
const uint16_t mv_offset[MV_COUNT + 1] = {
#define MV(o) 0x##o,
#include "mv_list.h"
#undef MV
	0
};
uint8_t mv_page[0x41];               /* cpu.h MV_TOUCH */
static uint16_t mv_index[0x10000];   /* byte o: 1 + the variable it is part of */

static uint8_t dg_bytes[(MV_COUNT + 1) * 2]; /* DGROUP's own bytes, during a view */
static int viewing;

static FILE *watch_f;
static unsigned long given_back;

#define DG(o) (mem + LIN(MV_DGSEG, (o)))

static void mark(int i, int v)
{
	uint16_t o = mv_offset[i];
	uint32_t k;
	mv_index[o] = mv_index[(uint16_t)(o + 1)] = v ? (uint16_t)(i + 1) : 0;
	/* an access that starts at o - 3 up to o + 1 touches it: MV_TOUCH looks at
	 * the page of its start + 3 */
	for (k = o; k <= (uint32_t)o + 4; k++)
		if (v)
			mv_page[k >> 10] = 1;
	if (!v) { /* clear the pages that none still moved needs */
		int j;
		memset(mv_page, 0, sizeof(mv_page));
		for (j = 0; j < MV_COUNT; j++)
			if (mv_live[j] && j != i)
				for (k = mv_offset[j]; k <= (uint32_t)mv_offset[j] + 4; k++)
					mv_page[k >> 10] = 1;
	}
}

void mv_start(void)
{
#ifdef NATIVE_HEAP
	int i;
	if (mv_on || !MV_COUNT)
		return;
	for (i = 0; i < MV_COUNT; i++) {
		memcpy(&mv_store[i], DG(mv_offset[i]), 2);
		mv_live[i] = 1;
		mark(i, 1);
	}
	mv_on = mv_guard = 1;
	LOG("moved %d variables out of the data segment", MV_COUNT);
#endif
}

void mv_stop(void)
{
	int i;
	if (!mv_on)
		return;
	mv_guard = 0;
	for (i = 0; i < MV_COUNT; i++) {
		if (!mv_live[i])
			continue;
		memcpy(DG(mv_offset[i]), &mv_store[i], 2);
		mv_live[i] = 0;
		mark(i, 0);
	}
	mv_on = 0;
}

/* something else touches bytes [a, a + n): give back each moved variable there */
void mv_touch(uint32_t a, uint32_t n, int write)
{
	uint32_t k;
	if (viewing)
		return; /* the look of mv_view_begin, at the native values already */
	for (k = 0; k < n; k++) {
		uint32_t d = a + k - MV_DGLIN;
		int i;
		if (d >= 0x10000u || !mv_index[d])
			continue;
		i = mv_index[d] - 1;
		memcpy(DG(mv_offset[i]), &mv_store[i], 2);
		mv_live[i] = 0;
		mark(i, 0);
		given_back++;
		if (watch_f)
			fprintf(watch_f, "%s %04x by %04x:%04x\n", write ? "write" : "read", (unsigned)d, sCS,
			        cpu.ip);
	}
}

void mv_view_begin(void)
{
	int i;
	if (!mv_on || viewing++)
		return;
	for (i = 0; i < MV_COUNT; i++) {
		if (!mv_live[i])
			continue;
		memcpy(&dg_bytes[i * 2], DG(mv_offset[i]), 2);
		memcpy(DG(mv_offset[i]), &mv_store[i], 2);
	}
}

void mv_view_end(void)
{
	int i;
	if (!viewing || --viewing || !mv_on)
		return;
	for (i = 0; i < MV_COUNT; i++)
		if (mv_live[i])
			memcpy(DG(mv_offset[i]), &dg_bytes[i * 2], 2);
}

void mv_watch_open(const char *path)
{
	watch_f = fopen(path, "w");
	if (!watch_f)
		perror(path);
}

void mv_watch_close(void)
{
	if (!watch_f)
		return;
	fprintf(watch_f, "moved variables: %d, given back: %lu\n", MV_COUNT, given_back);
	fclose(watch_f);
	watch_f = NULL;
}
