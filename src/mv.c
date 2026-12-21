/*
 * The variables moved out of the data segment (mv.h, mv_list.h).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cpu.h"
#include "machine.h"
#include "mv.h"

struct mv_var {
	uint16_t off, len;
	const char *name, *what;
};
static const struct mv_var listed[MV_LISTED + 1] = {
#define MV(name, o, n, what) { (o), (n), #name, what },
#include "mv_list.h"
#undef MV
	{ 0, 0, NULL, NULL }
};
static const struct mv_var *var = listed; /* the ones moved this run */
static int nvar = MV_LISTED;
static uint8_t *live;

int mv_on, mv_guard, mv_profiling;
uint8_t mv_mem[0x10000 + 4];
uint16_t mv_reg[0x10000 + 4];
uint8_t mv_page[0x41];               /* cpu.h MV_TOUCH */

static uint8_t dg_bytes[0x10000];    /* DGROUP's own bytes, during a view */
static int viewing;

static FILE *watch_f;
static unsigned long given_back;

/* --mv-profile: every word of a list moves, and the run counts how often the
 * rewrites used each and what else touched it (tools/mv_pick.py profile) */
static FILE *prof_f;
static uint32_t *prof_used;
static uint32_t *prof_other;
static uint32_t *prof_who; /* the first rewrite to use it: its CS:IP then */

#define DG(o) (mem + LIN(MV_DGSEG, (o)))

static void prof_use(int i)
{
	if (!prof_used[i]++)
		prof_who[i] = (uint32_t)sCS << 16 | cpu.ip;
}

/* MV_TOUCH (cpu.h) looks at mv_page for the 1 KB page of an access's start + 3:
 * an access that starts up to 3 bytes before a moved byte k reaches it, so k
 * counts for the pages of k and of k + 3 */
static uint32_t page_n[0x41];

static void count(uint32_t k, int d)
{
	uint32_t p = k >> 10, q = (k + 3) >> 10;
	page_n[p] += (uint32_t)d;
	mv_page[p] = page_n[p] != 0;
	if (q != p) {
		page_n[q] += (uint32_t)d;
		mv_page[q] = page_n[q] != 0;
	}
}

static void mark(int i, int v)
{
	uint32_t k;
	for (k = var[i].off; k < (uint32_t)var[i].off + var[i].len && k < 0x10000; k++) {
		if (!mv_reg[k] == !v)
			continue;
		mv_reg[k] = v ? (uint16_t)(i + 1) : 0;
		count(k, v ? 1 : -1);
	}
}

void mv_start(void)
{
#ifdef NATIVE_HEAP
	int i, moved = 0;
	if (mv_on || !nvar)
		return;
	live = calloc((size_t)nvar + 1, 1);
	for (i = 0; i < nvar; i++) {
		uint32_t a = MV_DGLIN + var[i].off;
		/* the stack's accesses skip the guard (cpu.h): what SS could reach
		 * stays in the data segment */
		if (a + var[i].len > LIN(sSS, 0) && a < LIN(sSS, 0) + 0x10000u)
			continue;
		memcpy(mv_mem + var[i].off, DG(var[i].off), var[i].len);
		live[i] = 1;
		mark(i, 1);
		moved++;
	}
	mv_on = mv_guard = 1;
	LOG("moved %d variables out of the data segment", moved);
#endif
}

static int runs_ok;

static void give_back(int i)
{
	memcpy(DG(var[i].off), mv_mem + var[i].off, var[i].len);
	live[i] = 0;
	mark(i, 0);
	runs_ok = 0;
}

void mv_stop(void)
{
	int i;
	if (!mv_on)
		return;
	mv_guard = 0;
	for (i = 0; i < nvar; i++)
		if (live[i])
			give_back(i);
	mv_on = 0;
}

/* the rewrites' access to a moved byte or more (mv.h) */
uint32_t mv_rdx(uint32_t a, int n)
{
	uint32_t v = 0, d = a - MV_DGLIN;
	int k;
	for (k = n - 1; k >= 0; k--) {
		uint32_t b = d + (uint32_t)k;
		uint8_t x;
		if (b < 0x10000u && mv_reg[b]) {
			x = mv_mem[b];
			if (prof_used)
				prof_use(mv_reg[b] - 1);
		} else {
			x = rd8_ng(a + (uint32_t)k);
		}
		v = (v << 8) | x;
	}
	return v;
}

void mv_wrx(uint32_t a, int n, uint32_t v)
{
	uint32_t d = a - MV_DGLIN;
	int k;
	for (k = 0; k < n; k++, v >>= 8) {
		uint32_t b = d + (uint32_t)k;
		if (b < 0x10000u && mv_reg[b]) {
			mv_mem[b] = (uint8_t)v;
			if (prof_used)
				prof_use(mv_reg[b] - 1);
		} else {
			wr8_ng(a + (uint32_t)k, (uint8_t)v);
		}
	}
}

/* something else touches bytes [a, a + n) (cpu.h MV_TOUCH): give back each
 * moved variable there */
void mv_touch(uint32_t a, uint32_t n, int write)
{
	uint32_t k;
	if (viewing)
		return; /* the look of mv_view_begin, at the native values already */
	for (k = 0; k < n; k++) {
		uint32_t d = a + k - MV_DGLIN;
		int i;
		if (d >= 0x10000u || !mv_reg[d])
			continue;
		i = mv_reg[d] - 1;
		give_back(i);
		given_back++;
		if (prof_other)
			prof_other[i]++;
		if (watch_f)
			fprintf(watch_f, "%s %04x (%s) by %04x:%04x\n", write ? "write" : "read", (unsigned)d,
			        var[i].name, sCS, cpu.ip);
	}
}

/* the moved bytes as runs [a, b) of offsets, for the views: built at the
 * first view, again after something was given back */
static uint32_t (*runs)[2];
static int nruns;

static void make_runs(void)
{
	uint32_t k = 0;
	if (!runs)
		runs = malloc(sizeof(*runs) * 0x8000);
	nruns = 0;
	while (k < 0x10000) {
		uint32_t b;
		if (!mv_reg[k]) {
			k++;
			continue;
		}
		for (b = k; b < 0x10000 && mv_reg[b]; b++)
			;
		runs[nruns][0] = k;
		runs[nruns][1] = b;
		nruns++;
		k = b;
	}
	runs_ok = 1;
}

void mv_view_begin(void)
{
	int i;
	if (!mv_on || viewing++)
		return;
	if (!runs_ok)
		make_runs();
	for (i = 0; i < nruns; i++) {
		uint32_t a = runs[i][0], n = runs[i][1] - a;
		memcpy(dg_bytes + a, DG(a), n);
		memcpy(DG(a), mv_mem + a, n);
	}
}

void mv_view_end(void)
{
	int i;
	if (!viewing || --viewing || !mv_on)
		return;
	for (i = 0; i < nruns; i++)
		memcpy(DG(runs[i][0]), dg_bytes + runs[i][0], runs[i][1] - runs[i][0]);
}

void mv_watch_open(const char *path)
{
	watch_f = fopen(path, "w");
	if (!watch_f)
		perror(path);
}

void mv_watch_close(void)
{
	if (prof_f) {
		int i;
		for (i = 0; i < nvar; i++)
			if (prof_used[i] || prof_other[i])
				fprintf(prof_f, "%04x %u %u %04x:%04x\n", var[i].off, prof_used[i], prof_other[i],
				        prof_who[i] >> 16, prof_who[i] & 0xffff);
		fclose(prof_f);
		prof_f = NULL;
	}
	if (!watch_f)
		return;
	fprintf(watch_f, "moved variables: %d, given back: %lu\n", nvar, given_back);
	fclose(watch_f);
	watch_f = NULL;
}

/* list: one offset (hex) a line, each a word to move instead of src/mv_list.h;
 * out: for each that anything used, "offset rewrite-accesses other-touches
 * CS:IP" (CS:IP: where the first rewrite to use it was called from, or its
 * last call) */
void mv_profile_open(const char *list, const char *out)
{
	static struct mv_var v[0x8000];
	FILE *f = fopen(list, "r");
	unsigned o;
	int n = 0;
	if (!f) {
		perror(list);
		return;
	}
	while (n < 0x8000 && fscanf(f, "%x", &o) == 1)
		v[n++] = (struct mv_var){ (uint16_t)o, 2, "profiled", "" };
	fclose(f);
	prof_f = fopen(out, "w");
	if (!prof_f) {
		perror(out);
		return;
	}
	var = v;
	nvar = n;
	mv_profiling = 1;
	prof_used = calloc((size_t)n + 1, sizeof(uint32_t));
	prof_other = calloc((size_t)n + 1, sizeof(uint32_t));
	prof_who = calloc((size_t)n + 1, sizeof(uint32_t));
}
