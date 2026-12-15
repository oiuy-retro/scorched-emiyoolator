/*
 * Debug: a map of where the game touches the emulated PC (SCORCH_HWMAP=file,
 * interpreter runs). Counts port reads and writes, video memory reads and
 * writes, INT instructions and far calls, each by the address of the
 * instruction, and writes them at exit as "kind detail cs:ip count".
 */
#include "machine.h"
#include "hwmap.h"

#include <stdlib.h>
#include <string.h>

int hwmap_on;
uint16_t hwmap_cs, hwmap_ip;
static const char *hwmap_path;

typedef struct {
	uint32_t key_hi;  /* kind << 24 | detail */
	uint32_t key_lo;  /* cs << 16 | ip */
	uint64_t n;
} Ent;

#define HBITS 18
static Ent *tab;

void hwmap_init(void)
{
	hwmap_path = getenv("SCORCH_HWMAP");
	if (!hwmap_path || !*hwmap_path)
		return;
	tab = calloc((size_t)1 << HBITS, sizeof(Ent));
	hwmap_on = tab != NULL;
}

void hwmap_note(int kind, uint32_t detail)
{
	uint32_t hi = (uint32_t)kind << 24 | (detail & 0xFFFFFF);
	uint32_t lo = (uint32_t)hwmap_cs << 16 | hwmap_ip;
	uint32_t h = (hi * 2654435761u) ^ (lo * 40503u);
	for (;;) {
		Ent *e = &tab[h & ((1u << HBITS) - 1)];
		if (!e->n) {
			e->key_hi = hi;
			e->key_lo = lo;
			e->n = 1;
			return;
		}
		if (e->key_hi == hi && e->key_lo == lo) {
			e->n++;
			return;
		}
		h++;
	}
}

void hwmap_call(uint16_t cs, uint16_t ip)
{
	/* recorded under the target, with the calling segment as the detail */
	uint16_t ccs = hwmap_cs, cip = hwmap_ip;
	hwmap_cs = cs;
	hwmap_ip = ip;
	hwmap_note('C', ccs);
	hwmap_cs = ccs;
	hwmap_ip = cip;
}

void hwmap_write(void)
{
	FILE *f;
	if (!hwmap_on || !(f = fopen(hwmap_path, "w")))
		return;
	for (size_t i = 0; i < (size_t)1 << HBITS; i++)
		if (tab[i].n)
			fprintf(f, "%c %06x %04x:%04x %llu\n", (char)(tab[i].key_hi >> 24),
				tab[i].key_hi & 0xFFFFFF, tab[i].key_lo >> 16, tab[i].key_lo & 0xFFFF,
				(unsigned long long)tab[i].n);
	fclose(f);
	hwmap_on = 0;
}
