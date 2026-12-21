/*
 * What the rewritten functions (rewrite.c, rw_*.c) share: how they reach the
 * simulated machine while callers are still translated code.
 *
 * A rewrite leaves everything exactly as the original did: registers, the
 * stack (also the bytes below the stack pointer), flags, the FPU and the
 * instruction count. It counts each instruction of the original's path, and
 * it reaches the same state at the two places where anything outside it can
 * look in:
 *   - a call to another function (CALLF and friends), where the callee and,
 *     if the callee gives up and hands over to the interpreter, the
 *     original's code after the call carry on from that state;
 *   - a backward jump of a loop (LOOP), where the original lets a waiting
 *     interrupt in (compiled_checkpoint), and the interrupt handler sees it.
 * The flags use the same helpers (alu_*) with the same live-flag masks as
 * the translated code, so they come out the same where they are looked at.
 */
#ifndef REWRITE_IMPL_H
#define REWRITE_IMPL_H

#include "rewrite.h"
#include "cpu.h"
#include "ops.h"
#include "machine.h"
#include "gen.h"
#include "mv.h"

/* every memory access of the rewrites (but the stack's) finds a moved
 * variable's native copy (mv.h); the Miyoo build moves none */
#ifdef NATIVE_HEAP
#define rd8(a) mv_rd8(a)
#define rd16(a) mv_rd16(a)
#define rd32(a) mv_rd32(a)
#define wr8(a, v) mv_wr8((a), (v))
#define wr16(a, v) mv_wr16((a), (v))
#define wr32(a, v) mv_wr32((a), (v))
#endif

#define SSA(o) LIN(sSS, (uint16_t)(o))
#define DSA(o) LIN(sDS, (uint16_t)(o))

/* the game's variables in its data segment */
#define DGW(o) rd16(DSA(o))
#define SET_DGW(o, v) wr16(DSA(o), (uint16_t)(v))
/* a word of the current stack frame (BP-relative) */
#define BPW(o) rds16(SSA(rBP + (o)))
#define SET_BPW(o, v) wrs16(SSA(rBP + (o)), (uint16_t)(v))

#define IC(n) (cpu.icount += (n))

/* after a call: did it come back here? (RETURNED in gen.h) If not, the
 * interpreter has taken over and the rewrite returns at once (1: done). */
static inline int came_back(uint16_t cs, uint16_t ip)
{
	if (unlikely(cpu.bail | (cpu.ip != ip) | (sCS != cs))) {
		cpu.bail = 1;
		return 0;
	}
	return 1;
}

/* call far cs:ip from the rewrite's own code at ret (the original's next
 * instruction); its segment is sCS */
#define CALLF(cs, ip, ret)                                                          \
	do {                                                                        \
		uint16_t rcs_ = sCS;                                                \
		push16(rcs_);                                                       \
		push16(ret);                                                        \
		call_any((cs), (ip), rcs_, (ret));                                  \
		if (!came_back(rcs_, (ret)))                                        \
			return 1;                                                   \
	} while (0)

/* call far dword ds:[o] */
#define CALLF_PTR(o, ret)                                                           \
	do {                                                                        \
		uint32_t a_ = DSA(o);                                               \
		uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2);                        \
		CALLF(ts_, to_, ret);                                               \
	} while (0)

/* call far dword ds:[bx + o] (a C++ method from its class's table at bx) */
#define CALLF_DSBX(o, ret)                                                          \
	do {                                                                        \
		uint32_t a_ = LIN(sDS, (uint16_t)(rBX + (o)));                      \
		uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2);                        \
		CALLF(ts_, to_, ret);                                               \
	} while (0)

/* call far dword es:[bx + o] (a function pointer in a record) */
#define CALLF_ESBX(o, ret)                                                          \
	do {                                                                        \
		uint32_t a_ = LIN(sES, (uint16_t)(rBX + (o)));                      \
		uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2);                        \
		CALLF(ts_, to_, ret);                                               \
	} while (0)

/* the backward jump of a loop to ip: a waiting interrupt comes in here */
#define LOOP(ip)                                                                    \
	do {                                                                        \
		if (unlikely(cpu.icount >= cpu.deadline)) {                         \
			compiled_checkpoint(ip);                                    \
			if (unlikely(cpu.bail))                                     \
				return 1;                                           \
		}                                                                   \
	} while (0)

/* hand over to the interpreter at the original's ip (as BAIL in gen.h) */
#define BAIL_RW(ip_)                                                                \
	do {                                                                        \
		cpu.ip = (ip_);                                                     \
		cpu.bail = 1;                                                       \
		return 1;                                                           \
	} while (0)

/* the stack check that starts each of the game's own functions
 * ("cmp [519a], sp; ja ok; call far stack_overflow"), next instruction at ok */
#define STACK_CHECK(n_before, ok)                                                   \
	do {                                                                        \
		(void)alu_sub(rd16(DSA(0x519a)), rSP, 0, 2, 0x3f);                  \
		IC(n_before);                                                       \
		if (!cond(7)) {                                                     \
			IC(1);                                                      \
			CALLF(0x0110, 0xa2ce, ok);                                  \
		}                                                                   \
	} while (0)

/* return far: pop IP and CS */
static inline int retf(void)
{
	cpu.ip = pop16();
	sCS = pop16();
	return 1;
}

/* enter n, 0 */
static inline void enter(uint16_t n)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)(rSP - n);
}

static inline void leave(void)
{
	rSP = rBP;
	rBP = pop16();
}

/* les bx, dword ss:[bp + o] */
static inline void les_bx(uint16_t o)
{
	uint32_t a = SSA(rBP + o);
	rBX = rd16(a);
	sES = rd16(a + 2);
}

/* les bx, dword es:[bx + o] */
static inline void les_bx_es(uint16_t o)
{
	uint32_t a = LIN(sES, (uint16_t)(rBX + o));
	rBX = rd16(a);
	sES = rd16(a + 2);
}

/* les bx, dword ds:[o] */
static inline void les_bx_ds(uint16_t o)
{
	uint32_t a = DSA(o);
	rBX = rd16(a);
	sES = rd16(a + 2);
}

/* a word at es:[bx + o] */
#define ESW(o) rd16(LIN(sES, (uint16_t)(rBX + (o))))
#define SET_ESW(o, v) wr16(LIN(sES, (uint16_t)(rBX + (o))), (uint16_t)(v))

/* "push cs; call ip" to a function of the rewrite's own segment */
#define CALL_OWN(ip, ret)                                                           \
	do {                                                                        \
		uint16_t cs_ = sCS;                                                 \
		push16(cs_);                                                        \
		push16(ret);                                                        \
		call_any(cs_, (ip), cs_, (ret));                                    \
		if (!came_back(cs_, (ret)))                                         \
			return 1;                                                   \
	} while (0)

/* "jmp word cs:[table + bx]" to a place the rewrite doesn't handle: on to
 * the translated code there, as the translated jump does (JUMP_ANY in
 * gen.h), or to the interpreter where there is none */
static inline int jump_any(uint16_t cs, uint16_t ip)
{
	CompiledFn f = compiled_lookup(cs, ip);
	sCS = cs;
	cpu.ip = ip;
	if (f)
		f();
	else
		cpu.bail = 1;
	return 1;
}

/* "call ip": a near call to the rewrite's own segment (the return address
 * only on the stack) */
#define CALL_NEAR(ip, ret)                                                          \
	do {                                                                        \
		uint16_t cs_ = sCS;                                                 \
		push16(ret);                                                        \
		call_any(cs_, (ip), cs_, (ret));                                    \
		if (!came_back(cs_, (ret)))                                         \
			return 1;                                                   \
	} while (0)

#define RW(name, cs, ip, sig) int rw_##name(void);
#include "rewrite_list.h"
#undef RW

#endif
