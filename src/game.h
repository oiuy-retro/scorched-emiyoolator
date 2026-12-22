/*
 * The game's functions as real C functions (stage 26): C arguments and C
 * results, the work done on the game's data where it lives (src/mv.h), with
 * no simulated registers, stack or instruction count. src/game_math.c has
 * them; the rewrites call them directly (GAME_STACK, tools/lib_calls.py),
 * and the translated code reaches them through the rewrites' adapters in
 * src/rewrite.c, which put the arguments in and the result where the game's
 * calling convention wants it.
 */
#ifndef GAME_H
#define GAME_H
#include <stdint.h>
#include "libc_game.h"

/* the game's data segment, a word at offset o (where it lives: src/mv.h) */
#define GV16(o) rd16(LIN(MV_DGSEG, (uint16_t)(o)))
#define SET_GV16(o, v) wr16(LIN(MV_DGSEG, (uint16_t)(o)), (uint16_t)(v))

/* the game's random numbers (2d09:0099, 2d09:048b) and Borland's rand()
 * (0110:1fa5), which fills their table as a game starts */
uint16_t game_r250(void);
uint16_t game_random(uint16_t n); /* r250() modulo n, 0 for n = 0 */
uint16_t game_rand(void);         /* 0 to 0x7fff */
/* Borland's long multiply (F_LXMUL@): the low 32 bits of a times b */
uint32_t game_lxmul(uint32_t a, uint32_t b);
/* Borland's float to long (0110:14df): v with the fraction chopped; the
 * 64-bit "integer indefinite" (low word 0) where it doesn't fit */
uint32_t game_ftol(double v);

/* Borland's low-level files and its date and time (src/game_io.c), on the
 * port's files and clock (src/dos.c); an error sets errno and gives -1 */
int16_t game_ioerror(int16_t code);
int16_t game_read(uint16_t fd, farptr buf, uint16_t n);
int16_t game_write(uint16_t fd, farptr buf, uint16_t n);
int32_t game_lseek(uint16_t fd, int32_t offset, uint16_t how);
int16_t game_close(uint16_t fd);
void game_getdate(farptr d);
void game_gettime(farptr t);

/*
 * A rewrite's direct call of one of them: the n argument words a_[0..n-1]
 * and the return address ret (in the rewrite's segment) are written below
 * the stack pointer, where the original call left them and the stack pointer
 * isn't moved. The game reads that dead stack in one place (the weights of a
 * computer player's choice in the shop, 2d09:0165, an array its caller fills
 * only in part), and what it finds there decides a pick.
 */
#define GAME_STACK(n, ret)                                                          \
	do {                                                                        \
		int k_;                                                             \
		for (k_ = 0; k_ < (n); k_++)                                        \
			wrs16(SSA(rSP - 2 * ((n) - k_)), a_[k_]);                   \
		wrs16(SSA(rSP - 2 * (n) - 2), sCS);                                 \
		wrs16(SSA(rSP - 2 * (n) - 4), (ret));                               \
	} while (0)
/* the same where the caller pushed the words itself */
#define GAME_STACK_PUSHED(ret)                                                      \
	do {                                                                        \
		wrs16(SSA(rSP - 2), sCS);                                           \
		wrs16(SSA(rSP - 4), (ret));                                         \
	} while (0)
#endif
