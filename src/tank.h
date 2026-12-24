/*
 * A tank's record in the game's data (stage 27): 0xCA bytes each, from
 * DG_TANKS (src/dg_names.h), as a C struct read and written by field name.
 * The rewrites reach a record through TANK_ES (the record ES:BX points to)
 * or TANK_DS(o) (o = the tank's number times 0xCA), which point into the
 * data segment where it lives (src/mv.h: native memory while main() runs,
 * the DOS memory otherwise); tools/tank_struct.py turned their accesses into
 * these. The fields with names have them in src/dg_names.h too (TANK_*), with
 * the evidence in tools/dg_names.py; w_XX is the word at XX that the code
 * uses for something not yet named. Stage 28 named in_play, side and fuel
 * from the player routines that are C functions now (src/game_player.c). A 32-bit field is reached in halves
 * where the 16-bit code does that (LO16, HI16, SET_LO16, SET_HI16).
 */
#ifndef TANK_H
#define TANK_H
#include <stddef.h>
#include <stdint.h>
#include "cpu.h"
#include "mv.h"

#pragma pack(push, 1)
typedef struct Tank {
	uint16_t kind; /* 00: its kind: 0 and 1 (inferred: people) or a computer player's (2b26:06be) */
	uint8_t pad_02[2];
	uint16_t w_04;
	uint16_t w_06;
	uint8_t pad_08[6];
	uint16_t w_0e;
	uint16_t w_10;
	uint16_t w_12;
	uint16_t w_14;
	uint16_t w_16;
	uint16_t in_play; /* 18: 0 for a tank out of play (2b26:1648 goes past it) */
	uint16_t w_1a;
	uint16_t red; /* 1c: its colour, red (0 to 63) */
	uint16_t green; /* 1e: green */
	uint16_t blue; /* 20: blue */
	uint16_t w_22;
	uint16_t w_24;
	uint16_t w_26; /* not used by the rewrites */
	uint16_t w_28;
	uint16_t w_2a;
	uint16_t w_2c;
	uint16_t w_2e;
	uint16_t team; /* 30: its team, from 0 (the scores screen's "Team %d" is it plus one) */
	uint16_t w_32;
	uint16_t w_34;
	uint16_t w_36;
	uint16_t w_38; /* not used by the rewrites */
	uint16_t w_3a;
	uint16_t w_3c;
	uint8_t pad_3e[84];
	uint16_t angle; /* 92: its angle (the status line's "Angle") */
	uint16_t side; /* 94: -1 where its status line shows 180 less its angle (3a22:0ad4) */
	uint16_t w_96;
	uint16_t w_98; /* not used by the rewrites */
	uint16_t w_9a;
	uint16_t max_power; /* 9c: the most power it can have (1000 at full health) */
	uint16_t power; /* 9e: its power (the status line's "Power") */
	uint16_t w_a0;
	uint16_t w_a2;
	uint16_t w_a4;
	uint16_t w_a6;
	uint16_t w_a8;
	uint16_t fuel; /* aa: what is left of the Fuel Tank it opened (2b26:06e9 adds 10 for each one it has) */
	uint16_t w_ac;
	uint16_t w_ae;
	uint16_t w_b0;
	uint32_t items; /* b2: far pointer (offset low, segment high) to its count of each item, a word each in DG_ITEMS order */
	uint32_t name; /* b6: far pointer to its name */
	uint32_t score; /* ba: its score */
	uint32_t cash; /* be: its cash */
	uint8_t pad_c2[4];
	uint16_t w_c6;
	uint16_t w_c8;
} Tank;
#pragma pack(pop)

#define TANK_AT(f, o) _Static_assert(offsetof(Tank, f) == (o), "tank field " #f)
_Static_assert(sizeof(Tank) == 0xca, "a tank's record is 0xCA bytes");
TANK_AT(kind, 0x00);
TANK_AT(in_play, 0x18);
TANK_AT(red, 0x1c);
TANK_AT(green, 0x1e);
TANK_AT(blue, 0x20);
TANK_AT(team, 0x30);
TANK_AT(angle, 0x92);
TANK_AT(side, 0x94);
TANK_AT(max_power, 0x9c);
TANK_AT(power, 0x9e);
TANK_AT(fuel, 0xaa);
TANK_AT(items, 0xb2);
TANK_AT(name, 0xb6);
TANK_AT(score, 0xba);
TANK_AT(cash, 0xbe);

/* the record at the game's address seg:off, in host memory: the data segment
 * where it lives (mv.h), else the DOS memory */
static inline Tank *tank_at(uint16_t seg, uint16_t off)
{
	uint32_t a = LIN(seg, off);
#ifdef NATIVE_HEAP
	if (MV_IN(a, sizeof(Tank)))
		return (Tank *)(void *)(mv_mem + ((a - MV_DGLIN) & 0xFFFF));
#endif
	return (Tank *)(void *)(mem + a);
}

#define TANK_ES tank_at(sES, rBX)
#define TANK_DS(o) tank_at(sDS, (uint16_t)((o) + 0xd568))

#define LO16(v) ((uint16_t)(v))
#define HI16(v) ((uint16_t)((uint32_t)(v) >> 16))
#define SET_LO16(f, v) ((f) = ((f) & 0xffff0000u) | (uint16_t)(v))
#define SET_HI16(f, v) ((f) = ((f) & 0xffffu) | (uint32_t)(uint16_t)(v) << 16)
#endif
