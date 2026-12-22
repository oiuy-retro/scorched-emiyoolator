/*
 * The game's random numbers, Borland's rand(), long multiply, division and
 * shifts and float to long as real C functions (src/game.h). They give the same numbers as the
 * game's own, which --rewrite-check compares on every call.
 */
#include <math.h>
#include "rewrite_impl.h"
#include "game.h"

/* The game's random numbers: a table of 250 words filled by rand() as a game
 * starts, and the R250 generator over it, each new number the XOR of the
 * entries 147 apart; the index of the next one after the table. */
#define R250_TABLE 0xea12
#define R250_INDEX 0xec06

uint16_t game_r250(void)
{
	int16_t i = (int16_t)GV16(R250_INDEX);
	int16_t j = i >= 147 ? (int16_t)(i - 147) : (int16_t)(i + 103);
	uint16_t v = (uint16_t)(GV16(R250_TABLE + 2 * i) ^ GV16(R250_TABLE + 2 * j));

	SET_GV16(R250_TABLE + 2 * i, v);
	SET_GV16(R250_INDEX, i >= 249 ? 0 : i + 1);
	return v;
}

uint16_t game_random(uint16_t n)
{
	return n ? (uint16_t)(game_r250() % n) : 0;
}

/* Borland's: a 32-bit state times 0x015A4E35 plus one, bits 16 to 30 */
#define RAND_STATE 0xc2e6

uint16_t game_rand(void)
{
	uint32_t s = ((uint32_t)GV16(RAND_STATE + 2) << 16 | GV16(RAND_STATE)) * 0x015A4E35u + 1;

	SET_GV16(RAND_STATE, s);
	SET_GV16(RAND_STATE + 2, s >> 16);
	return (uint16_t)((s >> 16) & 0x7fff);
}

uint32_t game_lxmul(uint32_t a, uint32_t b)
{
	return a * b;
}

uint32_t game_ftol(double v)
{
	double t = trunc(v);

	if (!(t >= -9223372036854775808.0 && t < 9223372036854775808.0))
		return 0; /* the low half of 0x8000000000000000 */
	return (uint32_t)(uint64_t)(int64_t)t;
}

uint32_t game_ldiv(uint32_t a, uint32_t b, int how)
{
	int na, nb;
	uint32_t r;

	if (how & GAME_LUNSIGNED)
		return how & GAME_LMOD ? a % b : a / b;
	na = (int32_t)a < 0;
	nb = (int32_t)b < 0;
	if (na)
		a = 0u - a;
	if (nb)
		b = 0u - b;
	if (how & GAME_LMOD) {
		r = a % b;
		return na ? 0u - r : r;
	}
	r = a / b;
	return na != nb ? 0u - r : r;
}

/* the original pushes BP, SI and DI, and on its long way (divisor or
 * dividend 65536 and up, as 32-bit numbers) a word of how plus the signs */
void game_ldiv_stack(uint16_t sp0, int how, uint32_t a, uint32_t b)
{
	wrs16(SSA((uint16_t)(sp0 - 2)), rBP);
	wrs16(SSA((uint16_t)(sp0 - 4)), rSI);
	wrs16(SSA((uint16_t)(sp0 - 6)), rDI);
	if (b >> 16 || a >> 16) {
		uint16_t w = (uint16_t)how;
		if (!(how & GAME_LUNSIGNED)) {
			if ((int32_t)a < 0)
				w |= 0xc;
			if ((int32_t)b < 0)
				w ^= 4;
		}
		wrs16(SSA((uint16_t)(sp0 - 8)), w);
	}
}

uint32_t game_lshl(uint32_t v, uint8_t n)
{
	uint8_t m;

	if (n < 16)
		return v << n;
	m = (uint8_t)((n - 16) & 0x1f);
	return m < 16 ? (uint32_t)(uint16_t)((uint16_t)v << m) << 16 : 0;
}

uint32_t game_lsar(uint32_t v, uint8_t n)
{
	int16_t hi = (int16_t)(v >> 16);
	uint8_t m;

	if (n < 16)
		return (uint32_t)((int32_t)v >> n);
	m = (uint8_t)((n - 16) & 0x1f);
	return ((uint32_t)(uint16_t)(hi >> (m < 16 ? m : 15))) | (hi < 0 ? 0xffff0000u : 0);
}

uint32_t game_lshr(uint32_t v, uint8_t n)
{
	uint8_t m;

	if (n < 16)
		return v >> n;
	m = (uint8_t)((n - 16) & 0x1f);
	return m < 16 ? (uint16_t)((uint16_t)(v >> 16) >> m) : 0;
}
