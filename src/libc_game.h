/*
 * The game's C runtime routines as real C functions (stage 25, src/rw_libc.c):
 * their arguments are C values (far pointers as segment << 16 | offset), and
 * the work is done by the host's C library. The rewrites call them directly
 * (LIB_CALL); the translated code reaches them through the adapters there.
 */
#ifndef LIBC_GAME_H
#define LIBC_GAME_H
#include <stdint.h>

typedef uint32_t farptr;
#define FP(seg, off) (((farptr)(uint16_t)(seg) << 16) | (uint16_t)(off))
#define FP_SEG(p) ((uint16_t)((p) >> 16))
#define FP_OFF(p) ((uint16_t)(p))

/* Each returns what the routine leaves in DX:AX (DX << 16 | AX): the result,
 * and in DX what the game's own routine left there, or with LIB_KEEP_DX that
 * it leaves DX as it was, with LIB_DX_DS that it leaves the data segment in
 * it. vsprintf returns -1 for a format it leaves to the original (a long
 * double, %n, %p, %e, %g). */
#define LIB_KEEP_DX ((int64_t)1 << 32)
#define LIB_DX_DS ((int64_t)1 << 33)
int64_t lib_strlen(farptr s);
int64_t lib_strcpy(farptr d, farptr s);
int64_t lib_strcat(farptr d, farptr s);
int64_t lib_strcmp(farptr a, farptr b);
int64_t lib_stricmp(farptr a, farptr b);
int64_t lib_strchr(farptr s, uint16_t c);
int64_t lib_memcpy(farptr d, farptr s, uint16_t n);
int64_t lib_memset(farptr d, uint16_t c, uint16_t n);
int64_t lib_tolower(uint16_t c);
int64_t lib_toupper(uint16_t c);
int64_t lib_setmem(farptr d, uint16_t n, uint8_t v);
/* the arguments after the format are in the stack segment at ap */
int64_t lib_vsprintf(farptr buf, farptr fmt, uint16_t ap);

/* On the poll clock (the test runs) a call goes to the original when an
 * interrupt is due: the original takes it at its loop's backward jump, and
 * the runs must take it at the same place. */
int lib_due(void);

/* the routines by number, for the counts and lib_go */
enum { L_STRLEN, L_STRCPY, L_STRCAT, L_STRCMP, L_STRCHR, L_STRICMP, L_MEMCPY, L_SETMEM, L_MEMSET,
       L_TOLOWER, L_TOUPPER, L_SPRINTF, L_N };
/* 0 where routine i goes to the original now (lib_due, for the ones with a
 * loop of their own); lib_done counts how a call went and passes r on */
int lib_go(int i);
/* sprintf and vsprintf on the host in play (--host-printf; 0 by default):
 * the game reads what Borland's printf leaves on the stack below it, as the
 * weights of a computer player's choice in the shop (2d09:0165, whose array
 * its caller fills only in part), so the host's, which leaves nothing there,
 * can change a match. Where --rewrite-check runs them against the game's own
 * they are on the host either way, and compared. */
extern int lib_host_printf;
int64_t lib_done(int i, int64_t r);
#define LIB_RUN(i, expr) (lib_go(i) ? lib_done((i), (int64_t)(expr)) : -1)

/* the result in AX, and DX as LIB_KEEP_DX / LIB_DX_DS say */
#define LIB_RESULT(r)                                                               \
	do {                                                                        \
		rAX = (uint16_t)(r);                                                \
		if ((r) & LIB_DX_DS)                                                \
			rDX = sDS;                                                  \
		else if (!((r) & LIB_KEEP_DX))                                      \
			rDX = (uint16_t)((r) >> 16);                                \
	} while (0)

/*
 * A rewrite's call of routine i: expr is the C call, with the arguments in
 * a_[] (a_[0] the first word) as the rewrite worked them out. The original
 * call (call, a statement: CALLF or CALL_OWN) runs where lib_go says so or
 * expr gives -1.
 *
 * LIB_CALL: the arguments are not on the game's stack; the fallback pushes
 * the n words and takes them off again. Where the host does the call, the
 * words and the return address (ret, in the rewrite's segment) are still
 * written below the stack pointer, where the original call left them: the
 * game reads that dead stack in one place (the weights of a computer
 * player's choice in the shop, 2d09:0165, an array its caller fills only in
 * part), and what it finds there decides a pick.
 * LIB_CALL_PUSHED: the rewrite pushed them (the caller takes them off later,
 * with another call's).
 */
#define LIB_CALL(n, i, call, ret, expr)                                             \
	do {                                                                        \
		int64_t r_ = LIB_RUN(i, expr);                                      \
		int k_;                                                             \
		if (r_ < 0) {                                                       \
			for (k_ = (n) - 1; k_ >= 0; k_--)                           \
				push16(a_[k_]);                                     \
			call;                                                       \
			rSP = (uint16_t)(rSP + 2 * (n));                            \
		} else {                                                            \
			for (k_ = 0; k_ < (n); k_++)                                \
				wrs16(SSA(rSP - 2 * ((n) - k_)), a_[k_]);           \
			wrs16(SSA(rSP - 2 * (n) - 2), sCS);                         \
			wrs16(SSA(rSP - 2 * (n) - 4), (ret));                       \
			LIB_RESULT(r_);                                             \
		}                                                                   \
	} while (0)
#define LIB_CALL_PUSHED(i, call, ret, expr)                                         \
	do {                                                                        \
		int64_t r_ = LIB_RUN(i, expr);                                      \
		if (r_ < 0) {                                                       \
			call;                                                       \
		} else {                                                            \
			wrs16(SSA(rSP - 2), sCS);                                   \
			wrs16(SSA(rSP - 4), (ret));                                 \
			LIB_RESULT(r_);                                             \
		}                                                                   \
	} while (0)

#endif
