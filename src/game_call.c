/*
 * Stage 35: the calls of real C functions into the game's translated code
 * (src/game_call.h).
 */
#include "rewrite_impl.h"
#include "game_call.h"

void game_enter(GameFrame *f, uint16_t locals, int save_si, int save_di)
{
	f->cs = sCS;
	f->gone = 0;
	push16(rBP);
	rBP = rSP;
	f->bp = rBP;
	rSP = (uint16_t)(rSP - locals);
	if (save_si)
		push16(rSI);
	if (save_di)
		push16(rDI);
}

void game_leave(GameFrame *f, int save_si, int save_di)
{
	/* the stack pointer is at the saved registers (game_call() takes each
	 * call's arguments off again) */
	if (save_di)
		rDI = pop16();
	if (save_si)
		rSI = pop16();
	rSP = f->bp;
	rBP = pop16();
}

uint16_t game_local(const GameFrame *f, int o)
{
	return rds16(SSA((uint16_t)(f->bp + o)));
}

void game_set_local(const GameFrame *f, int o, uint16_t v)
{
	wrs16(SSA((uint16_t)(f->bp + o)), v);
}

int game_call(GameFrame *f, uint16_t seg, uint16_t off, uint16_t ret, int n, const uint16_t *a, int after)
{
	int k;
	for (k = n; k-- > 0;)
		push16(a[k]);
	cpu.icount++; /* the call (see game_loop_end) */
	push16(f->cs);
	push16(ret);
	call_any(seg, off, f->cs, ret);
	if (!came_back(f->cs, ret)) {
		f->gone = 1;
		return 0;
	}
	if (after == GAME_POP_CX)
		rCX = pop16();
	else if (n)
		rSP = (uint16_t)alu_add(rSP, (uint32_t)(2 * n), 0, 2, after);
	return 1;
}

int game_call_ptr(GameFrame *f, uint16_t o, uint16_t ret, int n, const uint16_t *a, int after)
{
	return game_call(f, rd16(DSA((uint16_t)(o + 2))), rd16(DSA(o)), ret, n, a, after);
}

int game_loop_end(GameFrame *f, uint16_t ip)
{
	/* The C function doesn't count the original's instructions, but time
	 * has to move on by at least one between two of these: on the poll
	 * clock what falls due comes in at the first checkpoint after the
	 * instruction it fell due at (machine.c: the deadline is the count then,
	 * or one more), which the original always reaches after one or more */
	cpu.icount++;
	if (unlikely(cpu.icount >= cpu.deadline)) {
		compiled_checkpoint(ip);
		if (unlikely(cpu.bail)) {
			f->gone = 1;
			return 0;
		}
	}
	return 1;
}

void game_cmp(uint16_t a, uint16_t b, int m)
{
	(void)alu_sub(a, b, 0, 2, m);
}
