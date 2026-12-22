/*
 * The x87 FPU for the game's functions rewritten as plain C (src/rw_*.c).
 *
 * The game does its floating point on the x87. The port keeps the x87's
 * eight registers as C doubles (src/fpu.c), and its replays and recordings
 * are defined by that: so a rewrite does its floating point through these
 * calls, on the same registers and with the same rounding, and gets the same
 * results to the last bit as the translated code (both are checked against
 * each other call by call: the FPU's whole state is in --rewrite-check and in
 * every line of --rewrite-trace). Each call is one x87 instruction:
 *
 *   x87_fld_m64(a)        fld qword [a]          push
 *   x87_fild_m16(a)       fild word [a]
 *   x87_op_m64(X87_MUL,a) fmul qword [a]         st0 = st0 * m
 *   x87_fst_m64(a, 1)     fstp qword [a]         (0: fst, no pop)
 *   x87_reg(6, 0xc1)      faddp st(1), st        the register forms by esc and modrm
 *   x87_fstsw_m(a)        fstsw [a]
 */
#ifndef X87_H
#define X87_H

#include <stdint.h>

enum { X87_ADD, X87_MUL, X87_COM, X87_COMP, X87_SUB, X87_SUBR, X87_DIV, X87_DIVR };

void x87_fld(double v);
double x87_st(int i);
double x87_pop(void);
void x87_fld_m32(uint32_t a);
void x87_fld_m64(uint32_t a);
void x87_fld_m80(uint32_t a);
void x87_fstp_m80(uint32_t a);
void x87_fild_m16(uint32_t a);
void x87_fild_m32(uint32_t a);
void x87_fst_m32(uint32_t a, int and_pop);
void x87_fst_m64(uint32_t a, int and_pop);
void x87_fist_m16(uint32_t a, int and_pop);
void x87_fist_m32(uint32_t a, int and_pop);
void x87_op_m32(int op, uint32_t a);
void x87_op_m64(int op, uint32_t a);
void x87_op_i16(int op, uint32_t a);
void x87_op_i32(int op, uint32_t a);
void x87_fstsw_m(uint32_t a);
void x87_fldcw_m(uint32_t a);
void x87_fstcw_m(uint32_t a);
int x87_reg(int esc, int modrm);

#endif
