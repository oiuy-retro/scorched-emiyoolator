/*
 * Stage 35: real C functions that call the game's translated code.
 *
 * A C function in place of one of the game's functions keeps the original's
 * frame on the game's stack (its saved BP, its locals and the registers it
 * saves), so that each call it makes and each loop end where the original
 * lets an interrupt in sees the machine as the original's code would:
 *   - game_call() pushes the arguments and the return address the original
 *     pushes, at the same stack pointer, with BP, SI and DI as the original
 *     has them (the C function sets SI and DI where the original keeps a
 *     variable there), and runs the callee: its compiled code, or the
 *     interpreter. If the interpreter takes over and carries on past the
 *     call, the original's code after the call runs from that state, so the
 *     C function returns at once (game_call() gives 0, f->gone is set).
 *   - game_loop_end() is the original's backward jump at ip: a waiting
 *     interrupt comes in there (compiled_checkpoint), with the registers and
 *     flags the C function left as the original's code leaves them (the
 *     interrupt handler pushes them below the stack pointer).
 * game_cmp() makes the flags a compare of the original makes, with its mask of
 * the flags that are used (the translated code's): what a loop end's interrupt
 * pushes then holds the same flags.
 */
#ifndef GAME_CALL_H
#define GAME_CALL_H
#include <stdint.h>

typedef struct GameFrame {
	uint16_t cs; /* the original's code segment: its return addresses */
	uint16_t bp; /* its frame pointer */
	int gone;    /* the interpreter took over in a callee: the original's code carries on */
} GameFrame;

/* push bp, mov bp, sp, then locals bytes of locals (enter), then SI and
 * DI where the original saves them */
void game_enter(GameFrame *f, uint16_t locals, int save_si, int save_di);
/* the end: DI and SI back where they were saved, then leave */
void game_leave(GameFrame *f, int save_si, int save_di);
/* a local of the frame, at bp + o */
uint16_t game_local(const GameFrame *f, int o);
void game_set_local(const GameFrame *f, int o, uint16_t v);

/* how the original takes a call's arguments off: add sp (with the mask of
 * the flags the add's are used, 0 for none), or pop cx (one argument) */
#define GAME_POP_CX (-1)
/* call seg:off from the original's ip ret (its next instruction), with
 * the n words of a[] as the C arguments (a[0] first: pushed last) */
int game_call(GameFrame *f, uint16_t seg, uint16_t off, uint16_t ret, int n, const uint16_t *a, int after);
/* the same through a far pointer in the game's data segment at o */
int game_call_ptr(GameFrame *f, uint16_t o, uint16_t ret, int n, const uint16_t *a, int after);
/* the original's backward jump at ip: 0 where the interpreter took over */
int game_loop_end(GameFrame *f, uint16_t ip);
/* the flags of the original's cmp a, b (16 bits), as its translated code
 * makes them (m: the flags used) */
void game_cmp(uint16_t a, uint16_t b, int m);
#endif
