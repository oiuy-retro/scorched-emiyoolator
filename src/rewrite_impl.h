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
#include "libc_game.h"
#include "game.h"
#include "x87.h"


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

/* stage 28: point(x, y, c) and getpixel(x, y) through the drawing switch
 * (ds:eef4, ds:eef8), the caller's words pushed: where the switch holds the
 * game's own routines (3f8e:0217, 4925:0007) and the port draws natively,
 * the C functions (src/game_draw.c), with the return address left where the
 * call puts it; otherwise the call */
#define POINT_PTR(ret)                                                              \
	do {                                                                        \
		if (!rw_direct_off && rd16(DSA(0xeef4)) == 0x0217 && rd16(DSA(0xeef6)) == 0x3f8e &&   \
		    game_draw_point((int16_t)rds16(SSA(rSP)), (int16_t)rds16(SSA((uint16_t)(rSP + 2))), \
		                    rds16(SSA((uint16_t)(rSP + 4)))) == 0) {         \
			game_draw_point_stack(rSP);                                 \
			GAME_STACK_PUSHED(ret);                                     \
			GAME_DX();                                                  \
			rAX = 0;                                                    \
		} else                                                              \
			CALLF_PTR(0xeef4, ret);                                     \
	} while (0)
#define GETPIXEL_PTR(ret)                                                           \
	do {                                                                        \
		int c_;                                                             \
		if (!rw_direct_off && rd16(DSA(0xeef8)) == 0x0007 && rd16(DSA(0xeefa)) == 0x4925 &&   \
		    (c_ = game_getpixel((int16_t)rds16(SSA(rSP)), (int16_t)rds16(SSA((uint16_t)(rSP + 2))))) >= 0) { \
			game_frame_stack(rSP);                                      \
			GAME_STACK_PUSHED(ret);                                     \
			GAME_DX();                                                  \
			rAX = (uint16_t)c_;                                         \
		} else                                                              \
			CALLF_PTR(0xeef8, ret);                                     \
	} while (0)

/* and the filled box, draw_box(x1, y1, x2, y2, c) at ds:ef14 (3f8e:011d);
 * they return 0 */
#define BOX_PTR(ret)                                                                \
	do {                                                                        \
		if (!rw_direct_off && rd16(DSA(0xef14)) == 0x011d && rd16(DSA(0xef16)) == 0x3f8e &&   \
		    game_draw_box((int16_t)rds16(SSA(rSP)), (int16_t)rds16(SSA((uint16_t)(rSP + 2))), \
		                  (int16_t)rds16(SSA((uint16_t)(rSP + 4))),         \
		                  (int16_t)rds16(SSA((uint16_t)(rSP + 6))), rds16(SSA((uint16_t)(rSP + 8)))) == 0) { \
			game_draw_box_stack(rSP);                                   \
			GAME_STACK_PUSHED(ret);                                     \
			GAME_DX();                                                  \
			rAX = 0;                                                    \
		} else                                                              \
			CALLF_PTR(0xef14, ret);                                     \
	} while (0)

/* stage 29: the lines across and down (ds:ef0c, ef10) and the saved
 * pictures (ds:ef18 saves, ef1c puts back) the same way */
#define HLINE_PTR(ret)                                                                     \
	do {                                                                        \
		if (!rw_direct_off && !lib_due() && rd16(DSA(0xef0c)) == 0x00c7 && rd16(DSA(0xef0e)) == 0x3f8e &&   \
		    game_draw_hline((int16_t)rds16(SSA(rSP)), (int16_t)rds16(SSA((uint16_t)(rSP + 2))), (int16_t)rds16(SSA((uint16_t)(rSP + 4))), rds16(SSA((uint16_t)(rSP + 6)))) == 0) {                                                       \
			game_line_stack(rSP, 0);                                   \
			GAME_STACK_PUSHED(ret);                                     \
			GAME_DX();                                                  \
			rAX = 0;                                                    \
		} else                                                              \
			CALLF_PTR(0xef0c, ret);                                     \
	} while (0)

#define VLINE_PTR(ret)                                                                     \
	do {                                                                        \
		if (!rw_direct_off && !lib_due() && rd16(DSA(0xef10)) == 0x00f2 && rd16(DSA(0xef12)) == 0x3f8e &&   \
		    game_draw_vline((int16_t)rds16(SSA(rSP)), (int16_t)rds16(SSA((uint16_t)(rSP + 2))), (int16_t)rds16(SSA((uint16_t)(rSP + 4))), rds16(SSA((uint16_t)(rSP + 6)))) == 0) {                                                       \
			game_line_stack(rSP, 1);                                   \
			GAME_STACK_PUSHED(ret);                                     \
			GAME_DX();                                                  \
			rAX = 0;                                                    \
		} else                                                              \
			CALLF_PTR(0xef10, ret);                                     \
	} while (0)

#define SAVE_PICTURE_PTR(ret)                                                                     \
	do {                                                                        \
		if (!rw_direct_off && !lib_due() && rd16(DSA(0xef18)) == 0x0168 && rd16(DSA(0xef1a)) == 0x3f8e &&   \
		    game_save_picture((int16_t)rds16(SSA(rSP)), (int16_t)rds16(SSA((uint16_t)(rSP + 2))), (int16_t)rds16(SSA((uint16_t)(rSP + 4))), (int16_t)rds16(SSA((uint16_t)(rSP + 6))), FP(rds16(SSA((uint16_t)(rSP + 10))), rds16(SSA((uint16_t)(rSP + 8)))), rSP) == 0) {                                                       \
			GAME_STACK_PUSHED(ret);                                     \
			GAME_DX();                                                  \
			rAX = 0;                                                    \
		} else                                                              \
			CALLF_PTR(0xef18, ret);                                     \
	} while (0)

#define PUT_PICTURE_PTR(ret)                                                                     \
	do {                                                                        \
		if (!rw_direct_off && !lib_due() && rd16(DSA(0xef1c)) == 0x01dc && rd16(DSA(0xef1e)) == 0x3f8e &&   \
		    game_put_picture((int16_t)rds16(SSA(rSP)), (int16_t)rds16(SSA((uint16_t)(rSP + 2))), FP(rds16(SSA((uint16_t)(rSP + 6))), rds16(SSA((uint16_t)(rSP + 4)))), rSP) == 0) {                                                       \
			GAME_STACK_PUSHED(ret);                                     \
			GAME_DX();                                                  \
			rAX = 0;                                                    \
		} else                                                              \
			CALLF_PTR(0xef1c, ret);                                     \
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
