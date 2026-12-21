/*
 * The game's data segment moved out of the DOS memory (mv.h).
 */
#include <string.h>
#include "cpu.h"
#include "machine.h"
#include "mv.h"

uint32_t mv_lim; /* bytes of the data segment in mv_mem, 0 when not moved */
uint8_t mv_mem[0x10000 + 8];

#define DG (mem + MV_DGLIN)

int hal_check_active(void);

void mv_start(void)
{
#ifdef NATIVE_HEAP
	uint32_t lim = 0x10000, ss = LIN(sSS, 0);
	if (mv_lim || hal_check_active())
		return;
	/* the stack segment's part stays where its accessors look */
	if (ss + 0x10000u > MV_DGLIN && ss < MV_DGLIN + lim)
		lim = ss > MV_DGLIN ? ss - MV_DGLIN : 0;
	if (!lim)
		return;
	memcpy(mv_mem, DG, lim);
	mv_lim = lim;
	LOG("moved the data segment out of the DOS memory (%u bytes)", (unsigned)lim);
#endif
}

void mv_stop(void)
{
	uint32_t lim = mv_lim;
	if (!lim)
		return;
	mv_lim = 0;
	memcpy(DG, mv_mem, lim);
}

/* an access that crosses one of the moved part's ends (cpu.h), byte by byte
 * (the test clock has already seen it; neither end is near the VGA window) */
static uint8_t *at(uint32_t b)
{
	return b - MV_DGLIN < mv_lim ? mv_mem + (b - MV_DGLIN) : mem + b;
}

uint32_t mv_rdx(uint32_t a, int n)
{
	uint32_t v = 0;
	int k;
	for (k = n - 1; k >= 0; k--)
		v = (v << 8) | *at(a + (uint32_t)k);
	return v;
}

void mv_wrx(uint32_t a, int n, uint32_t v)
{
	int k;
	for (k = 0; k < n; k++, v >>= 8)
		*at(a + (uint32_t)k) = (uint8_t)v;
}

const uint8_t *mv_bytes(uint32_t a, uint32_t n, uint8_t *tmp)
{
	uint32_t lo = MV_DGLIN, hi = MV_DGLIN + mv_lim, b, e;
	if (!mv_lim || a + n <= lo || a >= hi)
		return mem + a;
	memcpy(tmp, mem + a, n);
	b = a > lo ? a : lo;
	e = a + n < hi ? a + n : hi;
	memcpy(tmp + (b - a), mv_mem + (b - lo), e - b);
	return tmp;
}
