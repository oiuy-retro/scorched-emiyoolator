/*
 * The game's random numbers, Borland's rand(), long multiply and float to
 * long as real C functions (src/game.h). They give the same numbers as the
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
