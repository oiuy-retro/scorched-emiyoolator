/*
 * Rewritten functions of the start-up and main loop (24b1) and the title screen (35fd): every function of these parts that the recordings
 * reach. See rewrite_impl.h for how they still work on the simulated machine.
 *
 * The functions were drafted from the translated code by
 * tools/rw_from_gen.py (the same instructions, with the game's variables by
 * name and the original's jumps kept as labels named by its addresses) and
 * then read over. The original's names are unknown, so they keep their
 * addresses. Hooks of the native routines and the bigger pieces (hal.c) stay
 * where the translated code has them.
 */
#include "rewrite_impl.h"
#include "tank.h"
#include "dg_names.h"
#include "hal.h"
#include "x87.h"

/* 24b1:001d: a start-up and main loop routine (calls crt_4c6f, crt_581d, 1e1b:0043, crt_1c2c, 3c69:0063, 0110:50b2 and more; calls through a pointer) */
int rw_main_001d(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0xa);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x002e);
	SET_BPW(-0x2, 0x1);
	push16(sDS);
	push16(0x51aa);
	IC(4);
	CALLF(0x0110, 0x4c6f, 0x003c);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x8, rDX);
	SET_BPW(-0xa, rAX);
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0x8)), 2, 0x3f);
	IC(6);
	if (cond(4))
		goto L_0063;
	a_[3] = sDS;
	a_[2] = 0x51b1;
	a_[1] = BPW(-0x8);
	a_[0] = BPW(-0xa);
	IC(5);
	LIB_CALL(4, L_STRCMP, CALLF(0x0110, 0x581d, 0x005c), 0x005c, lib_strcmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0069;
L_0063:;
	SET_DGW(0x6e64, 0x0);
	IC(1);
L_0069:;
	a_[3] = sDS;
	a_[2] = 0x51bb;
	a_[1] = BPW(-0x8);
	a_[0] = BPW(-0xa);
	IC(5);
	LIB_CALL(4, L_STRCMP, CALLF(0x0110, 0x581d, 0x0078), 0x0078, lib_strcmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0085;
	SET_DGW(0x6e64, 0x2);
	IC(1);
L_0085:;
	SET_BPW(-0x4, sDS);
	SET_BPW(-0x6, 0x51c4);
	IC(3);
	CALLF(0x1e1b, 0x0043, 0x0092);
	push16(0x4025);
	push16(0x4);
	IC(3);
	CALLF(0x0110, 0x1c2c, 0x009d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(0xc8);
	IC(3);
	CALLF(0x3c69, 0x0063, 0x00a8);
	rCX = pop16();
	push16(sDS);
	push16(0x51fd);
	push16(DGW(0x206e));
	push16(DGW(0x206c));
	push16(sDS);
	push16(0x51cf);
	IC(8);
	CALLF(0x0110, 0x50b2, 0x00be);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rSI = 0x1;
	IC(3);
	goto L_0189;
L_00c7:;
	SET_BPW(-0x8, 0x0);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(3);
	goto L_010b;
L_00d0:;
	rBX = rDI;
	rBX = (uint16_t)alu_imul(rBX, 0x44, 2, 0x0);
	IC(2);
	if (unlikely(hal_on) && hal_run(HAL_modes_names_arg))
		goto L_00dd;
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6b68)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6b66)))));
	IC(2);
L_00dd:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_modes_names_arg);
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	IC(7);
	CALLF(0x0110, 0x58c1, 0x00f3);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_010a;
	SET_DGW(DG_CFG_GRAPHICS_MODE, rDI);
	SET_BPW(-0x2, 0x0);
	SET_BPW(-0x8, 0x1);
	IC(4);
	goto L_0111;
L_010a:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(1);
L_010b:;
	{ (void)alu_sub(rDI, DGW(DG_MODE_COUNT), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x00d0);
		goto L_00d0;
	}
L_0111:;
	(void)alu_sub(BPW(-0x8), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_0119;
	IC(1);
	goto L_0188;
L_0119:;
	a_[3] = sDS;
	a_[2] = 0x5202;
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	a_[1] = ESW(0x2);
	a_[0] = (uint16_t)(rd16(LIN(sES, rBX)));
	IC(9);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x0133), 0x0133, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_0142;
	SET_DGW(0x50f2, 0x1);
	IC(2);
	goto L_0188;
L_0142:;
	a_[3] = sDS;
	a_[2] = 0x5209;
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	a_[1] = ESW(0x2);
	a_[0] = (uint16_t)(rd16(LIN(sES, rBX)));
	IC(9);
	LIB_CALL(4, L_STRICMP, CALLF(0x0110, 0x58c1, 0x015c), 0x015c, lib_stricmp(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_016b;
	SET_DGW(0x1c84, 0x1);
	IC(2);
	goto L_0188;
L_016b:;
	(void)alu_sub(BPW(-0x8), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_0188;
	rAX = rSI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rDX = ESW(0x2);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	SET_BPW(-0x4, rDX);
	SET_BPW(-0x6, rAX);
	IC(8);
L_0188:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0189:;
	{ (void)alu_sub(rSI, BPW(0x6), 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_0191;
	IC(1);
	LOOP(0x00c7);
	goto L_00c7;
L_0191:;
	push16(sDS);
	push16(0x5211);
	IC(3);
	CALLF(0x3f70, 0x000d, 0x019a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	CALLF(0x45f7, 0x074d, 0x01a2);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(BPW(-0x6));
	IC(4);
	CALLF(0x13b5, 0x0005, 0x01b0);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	(void)alu_sub(DGW(0x5198), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_01c1;
	IC(3);
	CALL_OWN(0x0fe5, 0x01bf);
	IC(1);
	goto L_01d1;
L_01c1:;
	push16(DGW(0x23a2));
	push16(DGW(0x23a0));
	IC(3);
	CALLF(0x0110, 0x549f, 0x01ce);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_01d1:;
	push16(0);
	push16(0);
	IC(3);
	CALLF(0x0110, 0x2150, 0x01da);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(rAX);
	IC(3);
	CALLF(0x2d09, 0x0004, 0x01e3);
	rCX = pop16();
	push16(0x24b1);
	push16(0x4);
	IC(4);
	CALLF(0x0110, 0x160f, 0x01ef);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	CALLF(0x1b5a, 0x000d, 0x01f7);
	IC(1);
	CALLF(0x2d54, 0x07ec, 0x01fc);
	SET_DGW(0xe1ea, rAX);
	IC(2);
	CALLF(0x3fb1, 0x0003, 0x0204);
	push16(0x24b1);
	push16(0x1241);
	IC(3);
	CALLF(0x22f6, 0x0006, 0x020f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	(void)alu_sub(DGW(0x6e2c), 0x100, 0, 2, 0x3f);
	IC(3);
	if (cond(13))
		goto L_0220;
	SET_DGW(DG_CFG_SKY, 0x0);
	IC(1);
L_0220:;
	SET_DGW(0xef2a, 0x97);
	SET_DGW(0xef2c, 0x98);
	SET_DGW(0xef24, 0x99);
	SET_DGW(0xef26, 0x9b);
	SET_DGW(0xef32, 0x9c);
	SET_DGW(0xef30, 0x9e);
	SET_DGW(0xef2e, 0x9f);
	SET_DGW(0xef20, 0xa2);
	rAX = DGW(0xef2c);
	SET_DGW(0xef22, rAX);
	rAX = DGW(0xef2a);
	SET_DGW(0xef28, rAX);
	push16(0);
	push16(0);
	push16(0);
	push16(DGW(0xef2c));
	IC(17);
	CALLF(0x467b, 0x0005, 0x026b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xef2c));
	IC(3);
	CALLF(0x467b, 0x003f, 0x0277);
	rCX = pop16();
	push16(0x14);
	push16(0x3f);
	push16(0x14);
	push16(0x50);
	IC(6);
	CALLF(0x467b, 0x0005, 0x0285);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x5);
	push16(0x5);
	push16(0x5);
	push16(DGW(0xef30));
	IC(6);
	CALLF(0x467b, 0x0005, 0x0297);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0xf);
	push16(0xf);
	push16(0xf);
	push16(DGW(0xef32));
	IC(6);
	CALLF(0x467b, 0x0005, 0x02a9);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x1e);
	push16(0x1e);
	push16(0x1e);
	push16(DGW(0xef24));
	IC(6);
	CALLF(0x467b, 0x0005, 0x02bb);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x2d);
	push16(0x2d);
	push16(0x2d);
	push16(DGW(0xef2a));
	IC(6);
	CALLF(0x467b, 0x0005, 0x02cd);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x37);
	push16(0x37);
	push16(0x37);
	push16(DGW(0xef2e));
	IC(6);
	CALLF(0x467b, 0x0005, 0x02df);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x3f);
	push16(0x3f);
	push16(0x3f);
	push16(DGW(0xef26));
	IC(6);
	CALLF(0x467b, 0x0005, 0x02f1);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x1f);
	push16(0x9);
	push16(0x9);
	push16(0x78);
	IC(6);
	CALLF(0x467b, 0x0005, 0x0301);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x3f);
	push16(0x28);
	push16(0x28);
	push16(0x9a);
	IC(6);
	CALLF(0x467b, 0x0005, 0x0312);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x3f);
	push16(0x28);
	push16(0x28);
	push16(0x57);
	IC(6);
	CALLF(0x467b, 0x0005, 0x0322);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x32);
	push16(0x32);
	push16(0x32);
	push16(0x96);
	IC(6);
	CALLF(0x467b, 0x0005, 0x0333);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x32);
	push16(0x32);
	push16(0x32);
	push16(0x9d);
	IC(6);
	CALLF(0x467b, 0x0005, 0x0344);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0x3f);
	push16(0x3f);
	push16(0xa);
	push16(0xa1);
	IC(6);
	CALLF(0x467b, 0x0005, 0x0355);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(0xa1);
	IC(3);
	CALLF(0x4699, 0x0679, 0x0360);
	rCX = pop16();
	IC(2);
	CALLF(0x2b26, 0x18d0, 0x0366);
	push16(DGW(0xef2c));
	push16(0x1c2);
	push16(0x130);
	IC(4);
	CALLF_PTR(0xeef4, 0x0374);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef2c));
	push16(0x1c2);
	push16(0x131);
	IC(5);
	CALLF_PTR(0xeef4, 0x0385);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef2c));
	push16(0x1c2);
	push16(0x132);
	IC(5);
	CALLF_PTR(0xeef4, 0x0396);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(DGW(0xef2c));
	push16(0x1c2);
	push16(0x133);
	IC(5);
	CALLF_PTR(0xeef4, 0x03a7);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_POINTER), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_03c1;
	IC(1);
	CALLF(0x45f7, 0x069c, 0x03b6);
	{ (void)alu_sub(rAX, 0x4, 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_03c1;
	SET_DGW(DG_CFG_BIOS_KEYBOARD, 0x1);
	IC(1);
L_03c1:;
	push16(DGW(0xef2a));
	push16(DGW(0xef32));
	push16(DGW(0xef30));
	push16(DGW(0xef2e));
	push16(DGW(0xef24));
	push16(DGW(0xef26));
	IC(7);
	CALLF(0x45f7, 0x0009, 0x03de);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	IC(2);
	CALLF(0x22f6, 0x03f3, 0x03e6);
	IC(1);
	CALLF(0x45f7, 0x00bf, 0x03eb);
	SET_DGW(0x50f6, 0x0);
	IC(1);
L_03f1:;
	SET_DGW(0x519e, 0x0);
	SET_DGW(0x51a0, 0x0);
	(void)alu_sub(DGW(0x50f6), 0x0, 0, 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_0418;
	push16(DGW(0xef3a));
	push16(DGW(0xef3e));
	push16(0);
	push16(0);
	IC(5);
	CALLF(0x1a27, 0x000b, 0x0415);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_0418:;
	SET_DGW(0xef42, 0x0);
	SET_DGW(0xef40, 0x0);
	rAX = DGW(0xef3e);
	SET_DGW(0xef3c, rAX);
	rAX = DGW(0xef3a);
	SET_DGW(0xef38, rAX);
	(void)alu_sub(DGW(0x50f6), 0x2, 0, 2, 0x3f);
	IC(8);
	if (cond(5))
		goto L_043a;
	IC(1);
	goto L_04db;
L_043a:;
	SET_DGW(0x50f6, 0x0);
	IC(2);
	CALLF(0x35fd, 0x1870, 0x0445);
	SET_DGW(0x51a0, 0x1);
	push16(DGW(0x21f2));
	push16(DGW(0x21f0));
	IC(4);
	CALLF(0x4699, 0x0b87, 0x0458);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x8, rAX);
	IC(2);
	if (unlikely(hal_on) && hal_run(HAL_big_start_on))
		return 1;
	SET_BPW(-0xa, 0x78);
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x8), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x0);
	{ (void)alu_sub(rAX, DGW(0xef3e), 0, 2, 0x38); }
	IC(6);
	if (cond(14))
		goto L_047e;
	rAX = DGW(0xef3e);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x8), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfff1, 0, 2, 0x0);
	SET_BPW(-0xa, rAX);
	IC(4);
L_047e:;
	push16(DGW(0xef28));
	push16(0x16);
	rAX = BPW(-0x8);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x3f);
	push16(rAX);
	push16(0x6e);
	push16(BPW(-0xa));
	IC(8);
	CALLF(0x3ebb, 0x000b, 0x0495);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(DGW(0xef22));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x04a1);
	rCX = pop16();
	push16(DGW(0x21f2));
	push16(DGW(0x21f0));
	push16(0x73);
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	IC(8);
	CALLF(0x4699, 0x0684, 0x04b8);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(1);
	if (unlikely(hal_on) && hal_run(HAL_big_start_off))
		return 1;
	IC(3);
	CALL_OWN(0x1061, 0x04c0);
	(void)alu_sub(DGW(0x50f6), 0x2, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_04d2;
	IC(1);
	CALLF(0x2124, 0x00d2, 0x04cc);
	SET_DGW(0xe342, 0x0);
	IC(1);
L_04d2:;
	(void)alu_sub(DGW(0x50f6), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_04db;
	IC(1);
	goto L_0537;
L_04db:;
	SET_DGW(0x519e, 0x1);
	SET_DGW(0x51a0, 0x1);
	SET_DGW(0x50f6, 0x0);
	IC(4);
	CALLF(0x234a, 0x02bd, 0x04f2);
	(void)alu_sub(DGW(DG_CFG_INITIAL_CASH + 2), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(12))
		goto L_0525;
	IC(1);
	if (cond(15))
		goto L_0503;
	(void)alu_sub(DGW(DG_CFG_INITIAL_CASH), 0xbb8, 0, 2, 0x3f);
	IC(2);
	if (cond(6))
		goto L_0525;
L_0503:;
	IC(1);
	CALLF(0x2124, 0x1a52, 0x0508);
	push16(DGW(0xef38));
	push16(DGW(0xef3c));
	push16(DGW(0xef40));
	push16(DGW(0xef42));
	IC(5);
	CALLF(0x1a27, 0x000b, 0x051d);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	CALLF(0x0ecc, 0x0306, 0x0525);
L_0525:;
	(void)alu_sub(DGW(0x50f6), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0531;
	IC(3);
	CALL_OWN(0x05ee, 0x0531);
L_0531:;
	SET_DGW(0x50f4, 0x0);
	IC(1);
L_0537:;
	(void)alu_sub(DGW(0x50f6), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0541;
	IC(1);
	LOOP(0x03f1);
	goto L_03f1;
L_0541:;
	IC(3);
	CALL_OWN(0x054a, 0x0546);
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 24b1:05ee: a start-up and main loop routine (calls play_096e, 29c5:067b, round_field, sky_palette_show, 3359:000f, 3965:000e and more) */
int rw_main_05ee(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x05fc);
	IC(1);
	goto L_0696;
L_05ff:;
	rAX = DGW(DG_CFG_DIE_COMMENTS);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0612;
	{ (void)alu_sub(rAX, 0x1, 0, 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_0619;
	{ (void)alu_sub(rAX, 0x2, 0, 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_0612;
	IC(1);
	goto L_0620;
L_0612:;
	IC(1);
	CALLF(0x29c5, 0x096e, 0x0617);
	IC(1);
	goto L_0620;
L_0619:;
	IC(1);
	CALLF(0x29c5, 0x067b, 0x061e);
	IC(1);
	goto L_0620;
L_0620:;
	IC(1);
	CALLF(0x234a, 0x04de, 0x0625);
	IC(3);
	CALL_OWN(0x0a43, 0x062a);
	SET_DGW(0x50e2, 0x1);
	push16(0);
	IC(3);
	CALLF(0x33d2, 0x0a79, 0x0637);
	rCX = pop16();
	IC(4);
	CALL_OWN(0x0f25, 0x063d);
	rAX = DGW(DG_CFG_DIE_COMMENTS);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0663;
	{ (void)alu_sub(rAX, 0x1, 0, 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_0650;
	{ (void)alu_sub(rAX, 0x2, 0, 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_0657;
	IC(1);
	goto L_066a;
L_0650:;
	IC(1);
	CALLF(0x3359, 0x000f, 0x0655);
	IC(1);
	goto L_066a;
L_0657:;
	push16(DGW(0xe4f4));
	IC(2);
	CALLF(0x3965, 0x000e, 0x0660);
	rCX = pop16();
	IC(2);
	goto L_066a;
L_0663:;
	IC(3);
	CALL_OWN(0x06eb, 0x0668);
	IC(1);
	goto L_066a;
L_066a:;
	IC(1);
	CALLF(0x31a8, 0x00f3, 0x066f);
	(void)alu_sub(DGW(0x50f6), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0678;
	IC(1);
	goto L_06a2;
L_0678:;
	SET_DGW(0x50f8, 0x0);
	SET_DGW(0x50e2, 0x0);
	{ uint32_t A = DSA(0xe342); uint32_t r = alu_inc(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	IC(4);
	CALLF(0x2dd4, 0x0983, 0x068d);
	(void)alu_sub(DGW(0x50f6), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0696;
	IC(1);
	goto L_06a2;
L_0696:;
	rAX = DGW(0xe342);
	{ (void)alu_sub(rAX, DGW(DG_CFG_MAXROUNDS), 0, 2, 0x3f); }
	IC(3);
	if (cond(13))
		goto L_06a2;
	IC(1);
	LOOP(0x05ff);
	goto L_05ff;
L_06a2:;
	SET_DGW(0x50e2, 0x0);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 24b1:06eb: a start-up and main loop routine (calls round_2a0e, key_check, play_0c62, aicom_0003, 29c5:0000, sky_extras and more) */
int rw_main_06eb(void)
{
	enter(0x4);
	push16(rSI);
	STACK_CHECK(4, 0x06fb);
	SET_DGW(0xe1e2, 0x0);
	rSI = DGW(0xe4f4);
	IC(3);
	goto L_07d5;
L_0708:;
	IC(1);
	CALLF(0x1b5a, 0x2a0e, 0x070d);
	IC(1);
	CALLF(0x22f6, 0x0220, 0x0712);
	(void)alu_sub(DGW(DG_CFG_FAST_COMPUTERS), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0729;
	IC(2);
	CALL_OWN(0x06aa, 0x071d);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_0729;
	SET_DGW(0x50f0, 0x1);
	IC(2);
	goto L_072f;
L_0729:;
	SET_DGW(0x50f0, 0x0);
	IC(1);
L_072f:;
	(void)alu_sub(DGW(0xe1e2), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_073e;
	IC(3);
	CALL_OWN(0x0e84, 0x073b);
	IC(1);
	goto L_07ef;
L_073e:;
	(void)alu_sub(DGW(0x50f6), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0748;
	IC(1);
	goto L_07ef;
L_0748:;
	IC(1);
	goto L_0755;
L_074a:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	rAX = rSI;
	{ (void)alu_sub(rAX, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_0755;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(1);
L_0755:;
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rDX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe4f8))));
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe4f6))));
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0018)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(9);
	if (cond(4)) {
		LOOP(0x074a);
		goto L_074a;
	}
	SET_DGW(0x50ec, 0x0);
	SET_DGW(0x50d6, 0x1);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(5);
	CALLF(0x29c5, 0x0c62, 0x0789);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0022)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(4);
	if (cond(14))
		goto L_079d;
	IC(1);
	CALLF(0x12c5, 0x0003, 0x079b);
	IC(1);
	goto L_07a2;
L_079d:;
	IC(1);
	CALLF(0x29c5, 0x0000, 0x07a2);
L_07a2:;
	SET_DGW(0x5184, 0x0);
	SET_DGW(DG_CUR_TANK, 0x0);
	SET_DGW(0x50d6, 0x0);
	(void)alu_sub(DGW(0xe1e2), 0x0, 0, 2, 0x8);
	IC(5);
	if (cond(5))
		goto L_07ca;
	(void)alu_sub(DGW(0x50f6), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_07ca;
	push16(0x1);
	IC(2);
	CALLF(0x33d2, 0x1789, 0x07c9);
	rCX = pop16();
	IC(1);
L_07ca:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	rAX = rSI;
	{ (void)alu_sub(rAX, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_07d5;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x3f);
	IC(1);
L_07d5:;
	IC(3);
	CALL_OWN(0x0ff5, 0x07da);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_07e1;
	IC(1);
	LOOP(0x0708);
	goto L_0708;
L_07e1:;
	SET_DGW(0x5184, 0x0);
	SET_DGW(DG_CUR_TANK, 0x0);
	IC(3);
	goto L_07ef;
L_07ef:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* 24b1:07f2: a start-up and main loop routine (calls sky_point; calls through a pointer) */
int rw_main_07f2(void)
{
	enter(0x2c);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0803);
	les_bx(0x6);
	rAX = DGW(0xef40);
	SET_ESW(0x10, rAX);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(5);
	goto L_08dc;
L_0812:;
	rDI = 0x1;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0010)); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x0);
	rSI = rAX;
	IC(8);
	goto L_088c;
L_0829:;
	les_bx(0x6);
	rAX = ESW(0x10);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0xe);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x3f);
	push16(rAX);
	IC(9);
	CALLF_PTR(0xeef8, 0x0840);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	(void)alu_sub(BPW(-0x2), 0x50, 0, 2, 0x30);
	IC(4);
	if (cond(12))
		goto L_0857;
	(void)alu_sub(BPW(-0x2), 0x68, 0, 2, 0x38);
	IC(2);
	if (cond(15))
		goto L_0857;
	rAX = 0x1;
	IC(2);
	goto L_0859;
L_0857:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_0859:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_0876;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	les_bx(0x6);
	rBX = ESW(0x8);
	rBX = (uint16_t)alu_add(rBX, rSI, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd4));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	wrs16(LIN(sSS, rBX), 0x0);
	IC(9);
	goto L_088b;
L_0876:;
	les_bx(0x6);
	rBX = ESW(0x8);
	rBX = (uint16_t)alu_add(rBX, rSI, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd4));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	wrs16(LIN(sSS, rBX), 0x1);
	IC(7);
L_088b:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_088c:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0008)); (void)alu_sub(rd16(A), rSI, 0, 2, 0x30); }
	IC(3);
	if (cond(13)) {
		LOOP(0x0829);
		goto L_0829;
	}
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_08dc;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_08cf;
L_089d:;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd4));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sSS, rBX); (void)alu_sub(rds16(A), 0x0, 0, 2, 0x8); }
	IC(6);
	if (cond(4))
		goto L_08ce;
	les_bx(0x6);
	rAX = ESW(0x10);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	push16(rAX);
	les_bx(0x6);
	rAX = ESW(0xe);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x0);
	les_bx(0x6);
	rAX = (uint16_t)alu_sub(rAX, ESW(0x8), 0, 2, 0x3f);
	push16(rAX);
	IC(11);
	CALLF(0x33d2, 0x1519, 0x08cb);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_08ce:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_08cf:;
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	{ (void)alu_sub(rAX, rSI, 0, 2, 0x30); }
	IC(5);
	if (cond(13)) {
		LOOP(0x089d);
		goto L_089d;
	}
L_08dc:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_08e3;
	IC(1);
	LOOP(0x0812);
	goto L_0812;
L_08e3:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 24b1:08e7: a start-up and main loop routine (calls sky_point, ground_point; calls through a pointer) */
int rw_main_08e7(void)
{
	enter(0xa);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x08f8);
	rAX = DGW(0xef40);
	rAX = (uint16_t)alu_add(rAX, DGW(0xef38), 0, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	SET_BPW(-0x4, rAX);
	rSI = DGW(0xef38);
	IC(8);
	goto L_0939;
L_090d:;
	push16(rSI);
	les_bx(0x6);
	push16(ESW(0xe));
	IC(4);
	CALLF_PTR(0xeef8, 0x0919);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x6, rAX);
	(void)alu_sub(BPW(-0x6), 0x50, 0, 2, 0x30);
	IC(4);
	if (cond(12))
		goto L_0930;
	(void)alu_sub(BPW(-0x6), 0x68, 0, 2, 0x38);
	IC(2);
	if (cond(15))
		goto L_0930;
	rAX = 0x1;
	IC(2);
	goto L_0932;
L_0930:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_0932:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_0938;
	IC(1);
	goto L_093e;
L_0938:;
	rSI = (uint16_t)alu_dec(rSI, 2, 0x0);
	IC(1);
L_0939:;
	{ (void)alu_sub(rSI, BPW(-0x4), 0, 2, 0x3f); }
	IC(2);
	if (cond(13)) {
		LOOP(0x090d);
		goto L_090d;
	}
L_093e:;
	les_bx(0x6);
	SET_ESW(0x10, rSI);
	SET_BPW(-0x2, 0x1);
	les_bx(0x6);
	rSI = ESW(0x10);
	IC(6);
	goto L_09b4;
L_0953:;
	SET_BPW(-0x2, 0x0);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x0);
	rDI = rAX;
	IC(6);
	goto L_09aa;
L_0965:;
	push16(rSI);
	les_bx(0x6);
	rAX = ESW(0xe);
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x3f);
	push16(rAX);
	IC(6);
	CALLF_PTR(0xeef8, 0x0974);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x8, rAX);
	(void)alu_sub(BPW(-0x8), 0x50, 0, 2, 0x30);
	IC(4);
	if (cond(12))
		goto L_098b;
	(void)alu_sub(BPW(-0x8), 0x68, 0, 2, 0x38);
	IC(2);
	if (cond(15))
		goto L_098b;
	rAX = 0x1;
	IC(2);
	goto L_098d;
L_098b:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_098d:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_09a9;
	SET_BPW(-0x2, 0x1);
	push16(rSI);
	les_bx(0x6);
	rAX = ESW(0xe);
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x3f);
	push16(rAX);
	IC(7);
	CALLF(0x33d2, 0x1519, 0x09a6);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_09a9:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(1);
L_09aa:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0008)); (void)alu_sub(rd16(A), rDI, 0, 2, 0x30); }
	IC(3);
	if (cond(13)) {
		LOOP(0x0965);
		goto L_0965;
	}
	rSI = (uint16_t)alu_dec(rSI, 2, 0x0);
	IC(1);
L_09b4:;
	{ (void)alu_sub(rSI, BPW(-0x4), 0, 2, 0x30); }
	IC(2);
	if (cond(12))
		goto L_09bf;
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5)) {
		LOOP(0x0953);
		goto L_0953;
	}
L_09bf:;
	SET_BPW(-0x2, 0x1);
	les_bx(0x6);
	rAX = ESW(0x10);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rSI = rAX;
	IC(6);
	goto L_0a31;
L_09d0:;
	SET_BPW(-0x2, 0x0);
	les_bx(0x6);
	rAX = ESW(0x8);
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x0);
	rDI = rAX;
	IC(6);
	goto L_0a27;
L_09e2:;
	push16(rSI);
	les_bx(0x6);
	rAX = ESW(0xe);
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x3f);
	push16(rAX);
	IC(6);
	CALLF_PTR(0xeef8, 0x09f1);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0xa, rAX);
	(void)alu_sub(BPW(-0xa), 0x50, 0, 2, 0x30);
	IC(4);
	if (cond(12))
		goto L_0a08;
	(void)alu_sub(BPW(-0xa), 0x68, 0, 2, 0x38);
	IC(2);
	if (cond(15))
		goto L_0a08;
	rAX = 0x1;
	IC(2);
	goto L_0a0a;
L_0a08:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_0a0a:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_0a26;
	push16(rSI);
	les_bx(0x6);
	rAX = ESW(0xe);
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x3f);
	push16(rAX);
	IC(6);
	CALLF(0x234a, 0x0c20, 0x0a1e);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0x2, 0x1);
	IC(2);
L_0a26:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(1);
L_0a27:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0008)); (void)alu_sub(rd16(A), rDI, 0, 2, 0x30); }
	IC(3);
	if (cond(13)) {
		LOOP(0x09e2);
		goto L_09e2;
	}
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0a31:;
	{ (void)alu_sub(rSI, DGW(0xef38), 0, 2, 0x3f); }
	IC(2);
	if (cond(15))
		goto L_0a3d;
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5)) {
		LOOP(0x09d0);
		goto L_09d0;
	}
L_0a3d:;
	IC(1);
	goto L_0a3f;
L_0a3f:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 24b1:0a43: a start-up and main loop routine (calls random, shop_0184, menu_1a52, player_0245, crt_1421, ftol and more; floating point; calls through a pointer) */
int rw_main_0a43(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x40);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0a54);
	rBX = DGW(DG_CFG_PLAY_ORDER);
	{ (void)alu_sub(rBX, 0x3, 0, 2, 0x3f); }
	IC(3);
	if (cond(6))
		goto L_0a60;
	IC(1);
	goto L_0d23;
L_0a60:;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	IC(2);
	{ uint16_t t = rd16(LIN(sCS, (uint16_t)(rBX + 0xe7c)));
	switch (t) {
	case 0x0a67:
		goto L_0a67;
	case 0x0c2b:
		goto L_0c2b;
	case 0x0cab:
		goto L_0cab;
	case 0x0b19:
		goto L_0b19;
	default: break;
	}
	return jump_any(0x24b1, t); }
L_0a67:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0a82;
L_0a6b:;
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x0);
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xe4f8)), sDS);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xe4f6)), rAX);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(8);
L_0a82:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0a6b);
		goto L_0a6b;
	}
	push16(0x2);
	IC(2);
	CALLF(0x2d09, 0x048b, 0x0a8f);
	rCX = pop16();
	rSI = rAX;
	IC(3);
	goto L_0b04;
L_0a94:;
	push16(DGW(DG_CFG_MAXPLAYERS));
	IC(2);
	CALLF(0x2d09, 0x048b, 0x0a9d);
	rCX = pop16();
	rDI = rAX;
	IC(2);
L_0aa0:;
	a_[0] = DGW(DG_CFG_MAXPLAYERS);
	IC(2);
	GAME_STACK(1, 0x0aa9); rAX = game_random(a_[0]);
	rCX = a_[0];
	SET_BPW(-0x6, rAX);
	{ (void)alu_sub(rDI, BPW(-0x6), 0, 2, 0x3f); }
	IC(4);
	if (cond(4)) {
		LOOP(0x0aa0);
		goto L_0aa0;
	}
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xe4f6, 0, 2, 0x0);
	SET_BPW(-0x10, sDS);
	SET_BPW(-0x12, rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xe4f6, 0, 2, 0x0);
	SET_BPW(-0x14, sDS);
	SET_BPW(-0x16, rAX);
	les_bx(-0x16);
	rDX = ESW(0x2);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	SET_BPW(-0x18, rDX);
	SET_BPW(-0x1a, rAX);
	les_bx(-0x12);
	rDX = ESW(0x2);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	les_bx(-0x16);
	SET_ESW(0x2, rDX);
	wr16(LIN(sES, rBX), rAX);
	les_bx(-0x12);
	rDX = BPW(-0x18);
	rAX = BPW(-0x1a);
	SET_ESW(0x2, rDX);
	wr16(LIN(sES, rBX), rAX);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(27);
L_0b04:;
	{ (void)alu_sub(rSI, 0x32, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0a94);
		goto L_0a94;
	}
	push16(DGW(DG_CFG_MAXPLAYERS));
	IC(2);
	CALLF(0x2d09, 0x048b, 0x0b12);
	rCX = pop16();
	SET_DGW(0xe4f4, rAX);
	IC(3);
	goto L_0d23;
L_0b19:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0b34;
L_0b1d:;
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x0);
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xe4f8)), sDS);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xe4f6)), rAX);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(8);
L_0b34:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0b1d);
		goto L_0b1d;
	}
	push16(0x2);
	IC(2);
	CALLF(0x2d09, 0x048b, 0x0b41);
	rCX = pop16();
	rSI = rAX;
	IC(3);
	goto L_0bb6;
L_0b46:;
	push16(DGW(DG_CFG_MAXPLAYERS));
	IC(2);
	CALLF(0x2d09, 0x048b, 0x0b4f);
	rCX = pop16();
	rDI = rAX;
	IC(2);
L_0b52:;
	a_[0] = DGW(DG_CFG_MAXPLAYERS);
	IC(2);
	GAME_STACK(1, 0x0b5b); rAX = game_random(a_[0]);
	rCX = a_[0];
	SET_BPW(-0x6, rAX);
	{ (void)alu_sub(rDI, BPW(-0x6), 0, 2, 0x3f); }
	IC(4);
	if (cond(4)) {
		LOOP(0x0b52);
		goto L_0b52;
	}
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xe4f6, 0, 2, 0x0);
	SET_BPW(-0x1c, sDS);
	SET_BPW(-0x1e, rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xe4f6, 0, 2, 0x0);
	SET_BPW(-0x20, sDS);
	SET_BPW(-0x22, rAX);
	les_bx(-0x22);
	rDX = ESW(0x2);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	SET_BPW(-0x24, rDX);
	SET_BPW(-0x26, rAX);
	les_bx(-0x1e);
	rDX = ESW(0x2);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	les_bx(-0x22);
	SET_ESW(0x2, rDX);
	wr16(LIN(sES, rBX), rAX);
	les_bx(-0x1e);
	rDX = BPW(-0x24);
	rAX = BPW(-0x26);
	SET_ESW(0x2, rDX);
	wr16(LIN(sES, rBX), rAX);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(27);
L_0bb6:;
	{ (void)alu_sub(rSI, 0x32, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0b46);
		goto L_0b46;
	}
	(void)alu_sub(DGW(0x51a4), 0xffff, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0bd1;
	push16(DGW(DG_CFG_MAXPLAYERS));
	IC(2);
	CALLF(0x2d09, 0x048b, 0x0bcb);
	rCX = pop16();
	SET_DGW(0xe4f4, rAX);
	IC(3);
	goto L_0c15;
L_0bd1:;
	rAX = DGW(0x51a4);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	SET_DGW(0xe4f4, rAX);
	rAX = DGW(0xe4f4);
	{ (void)alu_sub(rAX, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x30); }
	IC(6);
	if (cond(12))
		goto L_0be7;
	SET_DGW(0xe4f4, 0x0);
	IC(1);
L_0be7:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0c0f;
L_0beb:;
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rAX = DGW(0xe4f4);
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rDX = sDS;
	rAX = (uint16_t)alu_add(rAX, 0xd568, 0, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xe4f8)); (void)alu_sub(rd16(A), rDX, 0, 2, 0x8); }
	IC(8);
	if (cond(5))
		goto L_0c0e;
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xe4f6)); (void)alu_sub(rd16(A), rAX, 0, 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_0c0e;
	SET_DGW(0xe4f4, rSI);
	IC(2);
	goto L_0c15;
L_0c0e:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0c0f:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0beb);
		goto L_0beb;
	}
L_0c15:;
	rBX = DGW(0xe4f4);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x3f);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xe4f6)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xa0);
	SET_DGW(0x51a4, rAX);
	IC(6);
	goto L_0d23;
L_0c2b:;
	a_[0] = DGW(DG_CFG_MAXPLAYERS);
	IC(2);
	GAME_STACK(1, 0x0c34); rAX = game_random(a_[0]);
	rCX = a_[0];
	SET_DGW(0xe4f4, rAX);
	push16(0x1);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffc0));
	push16(rAX);
	IC(7);
	CALLF(0x2dd4, 0x0184, 0x0c44);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(3);
	goto L_0ca3;
L_0c4b:;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, DGW(0xe4f4), 0, 2, 0x0);
	{ (void)alu_sub(rAX, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x30); }
	IC(4);
	if (cond(13))
		goto L_0c76;
	rBX = DGW(DG_CFG_MAXPLAYERS);
	rBX = (uint16_t)alu_sub(rBX, rSI, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffbe));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rds16(LIN(sSS, rBX)));
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x0);
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, DGW(0xe4f4), 0, 2, 0x0);
	IC(11);
	goto L_0c97;
L_0c76:;
	rBX = DGW(DG_CFG_MAXPLAYERS);
	rBX = (uint16_t)alu_sub(rBX, rSI, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffbe));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rds16(LIN(sSS, rBX)));
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x0);
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, DGW(0xe4f4), 0, 2, 0x0);
	rBX = (uint16_t)alu_sub(rBX, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x0);
	IC(11);
L_0c97:;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xe4f8)), sDS);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xe4f6)), rAX);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(4);
L_0ca3:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0c4b);
		goto L_0c4b;
	}
	IC(1);
	goto L_0d23;
L_0cab:;
	a_[0] = DGW(DG_CFG_MAXPLAYERS);
	IC(2);
	GAME_STACK(1, 0x0cb4); rAX = game_random(a_[0]);
	rCX = a_[0];
	SET_DGW(0xe4f4, rAX);
	push16(0x1);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffc0));
	push16(rAX);
	IC(7);
	CALLF(0x2dd4, 0x0184, 0x0cc4);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(3);
	goto L_0d1b;
L_0ccb:;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, DGW(0xe4f4), 0, 2, 0x0);
	{ (void)alu_sub(rAX, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x30); }
	IC(4);
	if (cond(13))
		goto L_0cf2;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffc0));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rds16(LIN(sSS, rBX)));
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x0);
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, DGW(0xe4f4), 0, 2, 0x0);
	IC(10);
	goto L_0d0f;
L_0cf2:;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffc0));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rds16(LIN(sSS, rBX)));
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DG_TANKS, 0, 2, 0x0);
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, DGW(0xe4f4), 0, 2, 0x0);
	rBX = (uint16_t)alu_sub(rBX, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x0);
	IC(10);
L_0d0f:;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xe4f8)), sDS);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xe4f6)), rAX);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(4);
L_0d1b:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0ccb);
		goto L_0ccb;
	}
	IC(1);
	goto L_0d23;
L_0d23:;
	IC(1);
	CALLF(0x2124, 0x1a52, 0x0d28);
	rAX = DGW(DG_CFG_MAXPLAYERS);
	SET_DGW(0xe340, rAX);
	rAX = DGW(0xef3c);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xef42), 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, DGW(0xe340), 2))) { IC(6); BAIL_RW(0x0d37); }
	SET_BPW(-0xc, rAX);
	rAX = BPW(-0xc);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, DGW(0xef42), 0, 2, 0x0);
	SET_BPW(-0xe, rAX);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(16);
	goto L_0e6c;
L_0d52:;
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x3f);
	rDX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe4f8))));
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe4f6))));
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(9);
	CALLF(0x2b26, 0x0245, 0x0d70);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	les_bx(-0x4);
	rAX = BPW(-0xe);
	SET_ESW(0xe, rAX);
	rAX = BPW(-0xc);
	{ uint32_t A = SSA(rBP - 0xe); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	(void)alu_sub(DGW(0x50d8), 0x0, 0, 2, 0x3f);
	IC(8);
	if (cond(4))
		goto L_0d96;
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(4);
	CALL_OWN(0x08e7, 0x0d94);
	IC(1);
	goto L_0da0;
L_0d96:;
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(4);
	CALL_OWN(0x07f2, 0x0da0);
L_0da0:;
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = DGW(0xef3e);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	les_bx(-0x4);
	rAX = (uint16_t)alu_sub(rAX, ESW(0xe), 0, 2, 0x0);
	SET_BPW(-0x28, rAX);
	x87_fild_m16(SSA(rBP - 0x28));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x4c), 1);
	les_bx(-0x4);
	rAX = ESW(0x10);
	rAX = (uint16_t)alu_sub(rAX, DGW(0xef40), 0, 2, 0x0);
	SET_BPW(-0x28, rAX);
	x87_fild_m16(SSA(rBP - 0x28));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x54), 1);
	IC(21);
	CALLF(0x0110, 0x1421, 0x0de2);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	x87_op_m64(X87_MUL, DSA(0x5248));
	IC(3);
	GAME_STACK_PUSHED(0x0def); { uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }
	SET_BPW(-0x8, rAX);
	(void)alu_sub(BPW(-0x8), 0x5a, 0, 2, 0x3f);
	IC(3);
	if (cond(14))
		goto L_0e08;
	rAX = 0xb4;
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x8), 0, 2, 0x3f);
	SET_BPW(-0x8, rAX);
	SET_BPW(-0xa, 0xffff);
	IC(5);
	goto L_0e0d;
L_0e08:;
	SET_BPW(-0xa, 0x1);
	IC(1);
L_0e0d:;
	push16(BPW(-0x8));
	push16(BPW(-0xa));
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(5);
	CALLF(0x2b26, 0x135d, 0x0e1e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(4);
	CALLF(0x3a22, 0x021f, 0x0e2c);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_BPW(-0x2a, rDX);
	SET_BPW(-0x2c, rAX);
	push16(0);
	push16(0x1);
	push16(BPW(-0x2a));
	push16(BPW(-0x2c));
	IC(10);
	CALLF(0x3a22, 0x0007, 0x0e4a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_DGW(0x5184, rDX);
	SET_DGW(DG_CUR_TANK, rAX);
	IC(6);
	CALLF(0x2b26, 0x1ad8, 0x0e5f);
	SET_DGW(0x5184, 0x0);
	SET_DGW(DG_CUR_TANK, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(3);
L_0e6c:;
	{ (void)alu_sub(rSI, DGW(DG_CFG_MAXPLAYERS), 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_0e75;
	IC(1);
	LOOP(0x0d52);
	goto L_0d52;
L_0e75:;
	IC(1);
	goto L_0e77;
L_0e77:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 24b1:0f25: a start-up and main loop routine (calls 18b8:0930, player_1606) */
int rw_main_0f25(void)
{
	enter(0x8);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0f36);
	SET_BPW(-0x6, 0x0);
	SET_DGW(0x5108, 0x1);
	IC(3);
	goto L_0fc0;
L_0f43:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd562);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(7);
	if (cond(4))
		goto L_0fc0;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0022)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_0fc0;
	SET_BPW(-0x8, 0x0);
	rDI = 0x1;
	IC(3);
	goto L_0f8d;
L_0f6c:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rSI = rDI;
	rSI = (uint16_t)alu_shift(23, rSI, 4, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rSI + 0x617a))));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(9);
	if (cond(4))
		goto L_0f8c;
	SET_BPW(-0x8, 0x1);
	IC(1);
L_0f8c:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(1);
L_0f8d:;
	{ (void)alu_sub(rDI, DGW(0x61e4), 0, 2, 0x38); }
	IC(2);
	if (cond(14)) {
		LOOP(0x0f6c);
		goto L_0f6c;
	}
	(void)alu_sub(BPW(-0x8), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0fc0;
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_DGW(0x5184, rDX);
	SET_DGW(DG_CUR_TANK, rAX);
	les_bx_ds(DG_CUR_TANK);
	rDX = TANK_ES->w_c8;
	rAX = TANK_ES->w_c6;
	SET_DGW(0xe1e0, rDX);
	SET_DGW(0xe1de, rAX);
	IC(10);
	CALLF(0x18b8, 0x0930, 0x0fc0);
L_0fc0:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	IC(7);
	CALLF(0x2b26, 0x1606, 0x0fcf);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0fd9;
	IC(1);
	LOOP(0x0f43);
	goto L_0f43;
L_0fd9:;
	SET_DGW(0x5108, 0x0);
	IC(2);
	goto L_0fe1;
L_0fe1:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 24b1:0fe5: a start-up and main loop routine (no calls) */
int rw_main_0fe5(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0ff3);
	rBP = pop16();
	IC(2);
	return retf();
}

/* 24b1:0ff5: a start-up and main loop routine (calls player_1648) */
int rw_main_0ff5(void)
{
	enter(0x6);
	push16(rSI);
	STACK_CHECK(4, 0x1005);
	SET_BPW(-0x6, 0x0);
	(void)alu_sub(DGW(DG_CFG_TEAM_MODE), 0x0, 0, 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_1018;
	(void)alu_sub(DGW(DG_CFG_TEAM_MODE), 0x3, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_1023;
L_1018:;
	(void)alu_sub(DGW(0xe340), 0x1, 0, 2, 0x3f);
	IC(2);
	if (cond(15))
		goto L_1021;
	IC(1);
	goto L_1059;
L_1021:;
	IC(1);
	goto L_103f;
L_1023:;
	rSI = 0xffff;
	IC(2);
	goto L_1043;
L_1028:;
	{ (void)alu_sub(rSI, 0xffff, 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_1036;
	les_bx(-0x4);
	rSI = ESW(0x30);
	IC(3);
	goto L_1043;
L_1036:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0030)); (void)alu_sub(rd16(A), rSI, 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_1043;
L_103f:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_105e;
L_1043:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	IC(7);
	CALLF(0x2b26, 0x1648, 0x1052);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5)) {
		LOOP(0x1028);
		goto L_1028;
	}
L_1059:;
	rAX = 0x1;
	IC(2);
	goto L_105e;
L_105e:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* 24b1:1061: a start-up and main loop routine (calls 17c3:00a4, ftol, coord_00a1, crt_164f, 2979:0081; floating point) */
int rw_main_1061(void)
{
	enter(0xa);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x1072);
	(void)alu_sub(DGW(DG_CFG_BOMB_ICON), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_1087;
	SET_DGW(0x1c8c, 0x1b5a);
	SET_DGW(0x1c8a, 0x1a3b);
	IC(3);
	goto L_1093;
L_1087:;
	SET_DGW(0x1c8c, 0x1b5a);
	SET_DGW(0x1c8a, 0x1b74);
	IC(2);
L_1093:;
	IC(1);
	CALLF(0x17c3, 0x00a4, 0x1098);
	x87_reg(1, 0xe8);
	x87_fst_m64(DSA(0x50da), 1);
	rAX = DGW(0xef3e);
	{ (void)alu_sub(rAX, 0x13f, 0, 2, 0x8); }
	IC(6);
	if (cond(4))
		goto L_10ac;
	IC(1);
	goto L_10d1;
L_10ac:;
	rAX = DGW(DG_CFG_EXPLOSION_SCALE);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_10ba;
	{ (void)alu_sub(rAX, 0x1, 0, 2, 0x8); }
	IC(2);
	if (cond(4))
		goto L_10c1;
	IC(1);
	goto L_10cf;
L_10ba:;
	x87_fld_m32(DSA(0x5250));
	IC(2);
	goto L_10c6;
L_10c1:;
	x87_fld_m32(DSA(0x5254));
	IC(1);
L_10c6:;
	x87_fst_m64(DSA(0x50da), 1);
	IC(3);
	goto L_10cf;
L_10cf:;
	IC(1);
	goto L_10f7;
L_10d1:;
	rAX = DGW(DG_CFG_EXPLOSION_SCALE);
	{ (void)alu_sub(rAX, 0x1, 0, 2, 0x8); }
	IC(3);
	if (cond(4))
		goto L_10e0;
	{ (void)alu_sub(rAX, 0x2, 0, 2, 0x8); }
	IC(2);
	if (cond(4))
		goto L_10e7;
	IC(1);
	goto L_10f5;
L_10e0:;
	x87_fld_m32(DSA(0x5258));
	IC(2);
	goto L_10ec;
L_10e7:;
	x87_fld_m32(DSA(0x525c));
	IC(1);
L_10ec:;
	x87_fst_m64(DSA(0x50da), 1);
	IC(3);
	goto L_10f5;
L_10f5:;
	IC(1);
	goto L_10f7;
L_10f7:;
	if (unlikely(hal_on) && hal_run(HAL_big_blast))
		goto L_10f9;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(1);
L_10f9:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_blast);
	IC(1);
	goto L_1169;
L_10fb:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1202)); (void)alu_sub(rd16(A), 0x30cd, 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_1110;
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1200)); (void)alu_sub(rd16(A), 0x3, 0, 2, 0x1e); }
	IC(2);
	if (cond(4))
		goto L_113a;
L_1110:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1202)); (void)alu_sub(rd16(A), 0x3e2e, 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_1125;
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1200)); (void)alu_sub(rd16(A), 0x21, 0, 2, 0x1e); }
	IC(2);
	if (cond(4))
		goto L_113a;
L_1125:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1202)); (void)alu_sub(rd16(A), 0x3086, 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_1156;
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0x1200)); (void)alu_sub(rd16(A), 0x3bd, 0, 2, 0x1e); }
	IC(2);
	if (cond(5))
		goto L_1156;
L_113a:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x21);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1204))));
	SET_BPW(-0xa, rAX);
	x87_fild_m16(SSA(rBP - 0xa));
	x87_op_m64(X87_MUL, DSA(0x50da));
	IC(7);
	CALLF(0x0110, 0x14df, 0x1154);
	IC(1);
	goto L_115f;
L_1156:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x1204))));
	IC(3);
L_115f:;
	rBX = rSI;
	rBX = (uint16_t)alu_imul(rBX, 0x34, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x120e)), rAX);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(4);
L_1169:;
	{ (void)alu_sub(rSI, DGW(0xe4f0), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x10fb);
		goto L_10fb;
	}
	rDI = DGW(0x12aa);
	{ (void)alu_sub(rDI, DGW(0x51a6), 0, 2, 0x8); }
	IC(3);
	if (cond(5))
		goto L_117c;
	IC(1);
	goto L_1209;
L_117c:;
	(void)alu_sub(DGW(DG_CFG_LOWMEM), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_1186;
	IC(1);
	goto L_1209;
L_1186:;
	(void)alu_sub(DGW(0x6e2c), 0x100, 0, 2, 0x30);
	IC(2);
	if (cond(12))
		goto L_1209;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffe));
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x3f);
	push16(rAX);
	push16(0x64);
	push16(0x64);
	IC(15);
	CALLF(0x3edc, 0x00a1, 0x11ab);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffa));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(rDI);
	push16(rDI);
	push16(0x64);
	push16(0x64);
	IC(12);
	CALLF(0x3edc, 0x00a1, 0x11c3);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x0);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x2), 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	SET_DGW(0xe51e, rAX);
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x8), 0, 2, 0x1);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	SET_DGW(0xe520, rAX);
	push16(DGW(0x5106));
	push16(DGW(0x5104));
	IC(12);
	CALLF(0x0110, 0x164f, 0x11e7);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(0x28);
	push16(DGW(0xe520));
	push16(DGW(0xe51e));
	IC(5);
	CALLF(0x2979, 0x0081, 0x11f9);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	SET_DGW(0x5106, rDX);
	SET_DGW(0x5104, rAX);
	SET_DGW(0x51a6, rDI);
	IC(5);
	goto L_123b;
L_1209:;
	(void)alu_sub(DGW(DG_CFG_LOWMEM), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_123b;
	rAX = DGW(0x5104);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0x5106)), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_123b;
	push16(DGW(0x5106));
	push16(DGW(0x5104));
	IC(3);
	CALLF(0x0110, 0x164f, 0x1226);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	SET_DGW(0x5106, 0x0);
	SET_DGW(0x5104, 0x0);
	SET_DGW(0x51a6, 0xffff);
	IC(4);
L_123b:;
	IC(1);
	goto L_123d;
L_123d:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 24b1:1241: a start-up and main loop routine (calls 39a1:01e8) */
int rw_main_1241(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(8, 0x1257);
	(void)alu_sub(DGW(0x51a8), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_1260;
	IC(1);
	goto L_12af;
L_1260:;
	SET_DGW(0x51a8, 0x1);
	{ (void)alu_sub(rSI, 0x3b, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_1275;
	IC(1);
	CALLF(0x39a1, 0x01e8, 0x1270);
	rSI = 0x80;
	IC(2);
	goto L_12a9;
L_1275:;
	{ (void)alu_sub(rSI, 0x1f, 0, 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_1291;
	{ (void)alu_logic((uint32_t)(rDI) & (uint32_t)(0x8), 2, 0x8); }
	IC(2);
	if (cond(4))
		goto L_1291;
	(void)alu_sub(DGW(0x1c16), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_1291;
	IC(1);
	CALLF(0x39a1, 0x01e8, 0x128c);
	rSI = 0x80;
	IC(2);
	goto L_12a9;
L_1291:;
	{ (void)alu_logic((uint32_t)(rDI) & (uint32_t)(0x4), 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_12a9;
	{ (void)alu_sub(rSI, 0x2e, 0, 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_12a1;
	{ (void)alu_sub(rSI, 0x10, 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_12a9;
L_12a1:;
	IC(1);
	CALLF(0x39a1, 0x01e8, 0x12a6);
	rSI = 0x80;
	IC(1);
L_12a9:;
	SET_DGW(0x51a8, 0x0);
	IC(1);
L_12af:;
	rAX = rSI;
	IC(2);
	goto L_12b3;
L_12b3:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 24b1:12de: a start-up and main loop routine (calls crt_2d25, crt_24bf) */
int rw_main_12de(void)
{
	enter(0x1e);
	STACK_CHECK(3, 0x12ed);
	rAX = 0x24b1;
	rBX = 0x12d0;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x12f8);
	push16(0x2b26);
	push16(0x5);
	push16(0x5);
	push16(0);
	push16(0xa);
	push16(0xca);
	push16(sDS);
	push16(0xd568);
	IC(9);
	CALLF(0x0110, 0x24bf, 0x1310);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	SET_BPW(-0x12, 0x6);
	push16(0x3b5c);
	push16(0x961);
	push16(0x5);
	push16(0);
	push16(0xa);
	push16(0x16);
	push16(sDS);
	push16(0xe1ec);
	IC(11);
	CALLF(0x0110, 0x24bf, 0x132f);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	rAX = BPW(-0x1e);
	wrs16(LIN(sSS, 0x0014), rAX);
	leave();
	IC(5);
	return retf();
}

/* 35fd:0090: a title screen routine (calls ftol, dlg_37bc; floating point) */
int rw_title_0090(void)
{
	enter(0x6);
	push16(rSI);
	STACK_CHECK(4, 0x00a0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x20);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0024)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	rAX = DGW(DG_CFG_MAXPLAYERS);
	SET_BPW(-0x6, rAX);
	x87_fild_m16(SSA(rBP - 0x6));
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x6));
	rAX = BPW(-0x6);
	exec_sahf();
	IC(17);
	if (cond(4))
		goto L_00ea;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0024)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	IC(4);
	CALLF(0x0110, 0x14df, 0x00e4);
	SET_DGW(DG_CFG_MAXPLAYERS, rAX);
	rSI = 0x1;
	IC(2);
L_00ea:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0028)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	rAX = DGW(DG_CFG_MAXROUNDS);
	SET_BPW(-0x6, rAX);
	x87_fild_m16(SSA(rBP - 0x6));
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x6));
	rAX = BPW(-0x6);
	exec_sahf();
	IC(12);
	if (cond(4))
		goto L_0126;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0028)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x26)));
	IC(4);
	CALLF(0x0110, 0x14df, 0x0120);
	SET_DGW(DG_CFG_MAXROUNDS, rAX);
	rSI = 0x1;
	IC(2);
L_0126:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_0145;
	(void)alu_sub(DGW(0x6314), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0145;
	SET_DGW(0x6314, 0x1);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALLF(0x4029, 0x37bc, 0x0142);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_0145:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_0149;
L_0149:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* 35fd:014c: a title screen routine (no calls) */
int rw_title_014c(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x015a);
	rAX = 0x1;
	rBP = pop16();
	IC(3);
	return retf();
}

/* 35fd:16ec: a title screen routine (no calls) */
int rw_title_16ec(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x16fa);
	rAX = DGW(0x6314);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 35fd:1870: a title screen routine (calls crt_2d25, dlg_00e2, dlg_2a9b, dlg_2cd1, text_0b87, 3ebb:000b and more; floating point) */
int rw_title_1870(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x68);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x1881);
	rAX = 0x35fd;
	rBX = 0x1862;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x188c);
	SET_BPW(-0x3e, 0x0);
	(void)alu_sub(DGW(0xef3a), 0xc8, 0, 2, 0x3f);
	IC(3);
	if (cond(15))
		goto L_18b7;
	SET_DGW(0xed58, 0x1);
	SET_DGW(0xecd4, 0x4);
	SET_DGW(0xecd6, 0x0);
	SET_BPW(-0x38, 0x5);
	SET_BPW(-0x30, 0x5);
	IC(6);
	goto L_18d3;
L_18b7:;
	SET_DGW(0xed58, 0x0);
	SET_BPW(-0x38, 0xc);
	SET_DGW(0xecd4, 0x5);
	SET_DGW(0xecd6, 0x4);
	SET_BPW(-0x30, 0xf);
	IC(5);
L_18d3:;
	rAX = DGW(DG_CFG_GRAPHICS_MODE);
	SET_DGW(0x6312, rAX);
	push16(DGW(0xef3a));
	push16(0x64);
	push16(0);
	push16(0);
	IC(7);
	CALLF(0x4029, 0x00e2, 0x18e8);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	SET_BPW(-0x34, rDX);
	SET_BPW(-0x36, rAX);
	les_bx(-0x36);
	SET_ESW(0xe, 0x0);
	rDX = BPW(-0x34);
	rAX = BPW(-0x36);
	SET_BPW(-0x40, rDX);
	SET_BPW(-0x42, rAX);
	les_bx(-0x42);
	SET_ESW(0x1a, 0x35fd);
	SET_ESW(0x18, 0x90);
	push16(0x35fd);
	push16(0x14c);
	push16(0x1);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x212e));
	push16(DGW(0x212c));
	push16(0xffff);
	push16(0x50);
	push16(BPW(-0x30));
	push16(BPW(-0x38));
	push16(BPW(-0x34));
	push16(BPW(-0x36));
	IC(26);
	CALLF(0x4029, 0x2a9b, 0x1940);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x0);
	push16(0);
	x87_reg(1, 0xe8);
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x76), 1);
	x87_fld_m32(DSA(0x636c));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x7e), 1);
	x87_fld_m32(DSA(0x6380));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x86), 1);
	rAX = DGW(DG_CFG_MAXPLAYERS);
	SET_BPW(-0x44, rAX);
	x87_fild_m16(SSA(rBP - 0x44));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x8e), 1);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x2132));
	push16(DGW(0x2130));
	rBX = DGW(0xed58);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6316))));
	rAX = (uint16_t)alu_add(rAX, BPW(-0x30), 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(-0x38));
	push16(BPW(-0x34));
	push16(BPW(-0x36));
	IC(31);
	CALLF(0x4029, 0x2cd1, 0x19a8);
	rSP = (uint16_t)alu_add(rSP, 0x32, 0, 2, 0x0);
	push16(0);
	x87_fld_m32(DSA(0x633c));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x76), 1);
	x87_fld_m32(DSA(0x634c));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x7e), 1);
	x87_fld_m32(DSA(0x633c));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x86), 1);
	rAX = DGW(DG_CFG_MAXROUNDS);
	SET_BPW(-0x44, rAX);
	x87_fild_m16(SSA(rBP - 0x44));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x8e), 1);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x2136));
	push16(DGW(0x2134));
	rBX = DGW(0xed58);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6316))));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x30), 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(-0x38));
	push16(BPW(-0x34));
	push16(BPW(-0x36));
	IC(32);
	CALLF(0x4029, 0x2cd1, 0x1a14);
	rSP = (uint16_t)alu_add(rSP, 0x32, 0, 2, 0x0);
	push16(0x35fd);
	push16(0x1af);
	push16(0);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x213a));
	push16(DGW(0x2138));
	push16(0xffff);
	push16(0xffff);
	rBX = DGW(0xed58);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6316))));
	rAX = (uint16_t)alu_imul(rAX, 0x3, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x30), 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(-0x38));
	push16(BPW(-0x34));
	push16(BPW(-0x36));
	IC(20);
	CALLF(0x4029, 0x2a9b, 0x1a50);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x0);
	push16(0x35fd);
	push16(0x1af);
	push16(0x1);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x213e));
	push16(DGW(0x213c));
	push16(0xffff);
	push16(0xffff);
	rBX = DGW(0xed58);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6316))));
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x30), 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(-0x38));
	push16(BPW(-0x34));
	push16(BPW(-0x36));
	IC(20);
	CALLF(0x4029, 0x2a9b, 0x1a8c);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x0);
	push16(0x35fd);
	push16(0x1af);
	push16(0x2);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x2142));
	push16(DGW(0x2140));
	push16(0xffff);
	push16(0xffff);
	rBX = DGW(0xed58);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6316))));
	rAX = (uint16_t)alu_imul(rAX, 0x5, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x30), 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(-0x38));
	push16(BPW(-0x34));
	push16(BPW(-0x36));
	IC(20);
	CALLF(0x4029, 0x2a9b, 0x1ac8);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x0);
	push16(0x35fd);
	push16(0x1af);
	push16(0x3);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x214a));
	push16(DGW(0x2148));
	push16(0xffff);
	push16(0xffff);
	rBX = DGW(0xed58);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6316))));
	rAX = (uint16_t)alu_imul(rAX, 0x6, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x30), 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(-0x38));
	push16(BPW(-0x34));
	push16(BPW(-0x36));
	IC(20);
	CALLF(0x4029, 0x2a9b, 0x1b04);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x0);
	push16(0x35fd);
	push16(0x1af);
	push16(0x4);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x2146));
	push16(DGW(0x2144));
	push16(0xffff);
	push16(0xffff);
	rBX = DGW(0xed58);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6316))));
	rAX = (uint16_t)alu_imul(rAX, 0x7, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x30), 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(-0x38));
	push16(BPW(-0x34));
	push16(BPW(-0x36));
	IC(20);
	CALLF(0x4029, 0x2a9b, 0x1b40);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x0);
	push16(0x35fd);
	push16(0x1af);
	push16(0x5);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x214e));
	push16(DGW(0x214c));
	push16(0xffff);
	push16(0xffff);
	rBX = DGW(0xed58);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6316))));
	rAX = (uint16_t)alu_shift(23, rAX, 3, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x30), 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(-0x38));
	push16(BPW(-0x34));
	push16(BPW(-0x36));
	IC(20);
	CALLF(0x4029, 0x2a9b, 0x1b7c);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x0);
	push16(0x35fd);
	push16(0x1af);
	push16(0x6);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x2152));
	push16(DGW(0x2150));
	push16(0xffff);
	push16(0xffff);
	rBX = DGW(0xed58);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6316))));
	rAX = (uint16_t)alu_imul(rAX, 0x9, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x30), 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(-0x38));
	push16(BPW(-0x34));
	push16(BPW(-0x36));
	IC(20);
	CALLF(0x4029, 0x2a9b, 0x1bb8);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x0);
	push16(0x35fd);
	push16(0x161);
	push16(0x1);
	push16(0x35fd);
	push16(0x16ec);
	push16(DGW(0x2156));
	push16(DGW(0x2154));
	push16(0xffff);
	push16(0xffff);
	rBX = DGW(0xed58);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x6316))));
	rAX = (uint16_t)alu_imul(rAX, 0xa, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x30), 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(-0x38));
	push16(BPW(-0x34));
	push16(BPW(-0x36));
	IC(20);
	CALLF(0x4029, 0x2a9b, 0x1bf4);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x0);
	SET_BPW(-0x32, 0x0);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(4);
	goto L_1c43;
L_1c00:;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-0x36);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x9, 0, 2, 0x8); }
	IC(7);
	if (cond(5))
		goto L_1c16;
	IC(1);
	goto L_1c42;
L_1c16:;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-0x36);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4c);
	{ (void)alu_sub(rAX, BPW(-0x32), 0, 2, 0x38); }
	IC(8);
	if (cond(14))
		goto L_1c42;
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-0x36);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4c);
	SET_BPW(-0x32, rAX);
	IC(7);
L_1c42:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(1);
L_1c43:;
	les_bx(-0x36);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0008)); (void)alu_sub(rd16(A), rDI, 0, 2, 0x38); }
	IC(3);
	if (cond(15)) {
		LOOP(0x1c00);
		goto L_1c00;
	}
	les_bx(-0x36);
	push16(sES);
	{ uint32_t A = SSA(rBP - 0x36); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rAX = (uint16_t)(rd16(LIN(sES, rSI)));
	rAX = (uint16_t)alu_add(rAX, BPW(-0x32), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x38), 0, 2, 0x3f);
	sES = pop16();
	SET_ESW(0x4, rAX);
	les_bx(-0x36);
	rAX = ESW(0x4);
	IC(10);
	if (unlikely(hal_on) && hal_run(HAL_big_menu_x))
		goto L_1c6b;
	SET_BPW(-0x3a, rAX);
	IC(1);
L_1c6b:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_menu_x);
	push16(sDS);
	push16(0x63be);
	IC(3);
	CALLF(0x4699, 0x0b87, 0x1c74);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDX = DGW(0xef3e);
	rDX = (uint16_t)alu_sub(rDX, BPW(-0x3a), 0, 2, 0x0);
	rDX = (uint16_t)alu_add(rDX, 0xfff6, 0, 2, 0x0);
	IC(4);
	if (unlikely(hal_on) && hal_run(HAL_big_footer_w))
		goto L_1c83;
	{ (void)alu_sub(rAX, rDX, 0, 2, 0x3f); }
	IC(1);
L_1c83:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_footer_w);
	IC(1);
	if (cond(14))
		goto L_1c8a;
	SET_BPW(-0x3e, 0x1);
	IC(1);
L_1c8a:;
	push16(DGW(0xef28));
	push16(DGW(0xef3a));
	push16(DGW(0xef3e));
	push16(0);
	push16(0);
	IC(6);
	CALLF(0x3ebb, 0x000b, 0x1c9f);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	(void)alu_sub(BPW(-0x3e), 0x0, 0, 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_1cad;
	rAX = 0x32;
	IC(2);
	goto L_1cb0;
L_1cad:;
	rAX = 0x24;
	IC(1);
L_1cb0:;
	rDX = DGW(0xef3a);
	IC(1);
	if (unlikely(hal_on) && hal_run(HAL_big_footer_h))
		goto L_1cb6;
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x0);
	IC(1);
L_1cb6:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_footer_h);
	push16(rDX);
	rAX = DGW(0xef3e);
	rAX = (uint16_t)alu_add(rAX, 0xfffa, 0, 2, 0x3f);
	push16(rAX);
	push16(0x6);
	push16(BPW(-0x3a));
	IC(7);
	CALLF(0x3ebb, 0x0180, 0x1cc8);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	SET_BPW(-0x20, 0x6);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff2));
	push16(rAX);
	IC(6);
	CALLF(0x234a, 0x07f5, 0x1cda);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	SET_BPW(-0xe, 0x5078);
	SET_BPW(-0x2, 0x0);
	SET_BPW(-0x4, 0x0);
	{ uint32_t A = LIN(sSS, 0x0010); uint32_t r = alu_add(rds16(A), 0x1, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = LIN(sSS, 0x0012); uint32_t r = alu_add(rds16(A), 0x0, cpu.cf, 2, 0x3f); wrs16(A, (uint16_t)(r)); }
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xff98));
	push16(rAX);
	IC(10);
	CALLF(0x234a, 0x0b6b, 0x1d02);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	(void)alu_sub(DGW(0xe1ea), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_1d24;
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff2));
	SET_BPW(-0x4e, sSS);
	SET_BPW(-0x50, rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff2));
	push16(rAX);
	IC(7);
	CALLF(0x2d54, 0x05d6, 0x1d1f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_1d3a;
L_1d24:;
	rAX = (uint16_t)((uint16_t)(rBP + 0xff98));
	SET_BPW(-0x4e, sSS);
	SET_BPW(-0x50, rAX);
	IC(4);
	CALLF(0x234a, 0x049c, 0x1d32);
	push16(0);
	IC(2);
	CALLF(0x234a, 0x0bcb, 0x1d39);
	rCX = pop16();
	IC(1);
L_1d3a:;
	rAX = DGW(DG_CFG_LAND1);
	SET_BPW(-0x52, rAX);
	rAX = DGW(DG_CFG_LAND2);
	SET_BPW(-0x54, rAX);
	rAX = DGW(DG_CFG_FLATLAND);
	SET_BPW(-0x56, rAX);
	SET_DGW(DG_CFG_LAND1, 0x14);
	SET_DGW(DG_CFG_LAND2, 0x14);
	SET_DGW(DG_CFG_FLATLAND, 0x1);
	rAX = DGW(DG_CFG_SKY);
	SET_BPW(-0x58, rAX);
	(void)alu_sub(DGW(0x6e2c), 0x100, 0, 2, 0x30);
	IC(13);
	if (cond(12))
		goto L_1d72;
	SET_DGW(DG_CFG_SKY, 0x4);
	IC(1);
L_1d72:;
	SET_DGW(0x6310, 0x1);
	push16(0x7);
	rAX = DGW(0xef3e);
	rAX = (uint16_t)alu_add(rAX, 0xfff9, 0, 2, 0x0);
	push16(rAX);
	(void)alu_sub(BPW(-0x3e), 0x0, 0, 2, 0x8);
	IC(7);
	if (cond(4))
		goto L_1d8c;
	rAX = 0x33;
	IC(2);
	goto L_1d8f;
L_1d8c:;
	rAX = 0x25;
	IC(1);
L_1d8f:;
	rDX = DGW(0xef3a);
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x1);
	push16(rDX);
	rAX = BPW(-0x3a);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	push16(rAX);
	push16(BPW(-0x4e));
	push16(BPW(-0x50));
	IC(9);
	CALLF(0x234a, 0x083f, 0x1da6);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	rAX = BPW(-0x52);
	SET_DGW(DG_CFG_LAND1, rAX);
	rAX = BPW(-0x54);
	SET_DGW(DG_CFG_LAND2, rAX);
	rAX = BPW(-0x56);
	SET_DGW(DG_CFG_FLATLAND, rAX);
	rAX = BPW(-0x58);
	SET_DGW(DG_CFG_SKY, rAX);
	SET_DGW(0x6310, 0x0);
	IC(11);
	CALLF(0x33d2, 0x00da, 0x1dcc);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff2));
	push16(rAX);
	IC(5);
	CALLF(0x2d54, 0x061e, 0x1dd8);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
	if (unlikely(hal_on) && hal_run(HAL_big_title_on))
		return 1;
	(void)alu_sub(DGW(0xef3a), 0xc8, 0, 2, 0x3f);
	IC(2);
	if (cond(13))
		goto L_1dea;
	SET_BPW(-0x2e, 0x2);
	IC(2);
	goto L_1def;
L_1dea:;
	SET_BPW(-0x2e, 0xb);
	IC(1);
L_1def:;
	push16(DGW(0x206e));
	push16(DGW(0x206c));
	IC(3);
	CALLF(0x4699, 0x0b87, 0x1dfc);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x4, 0, 2, 0x0);
	rDI = rAX;
	push16(DGW(0x206e));
	push16(DGW(0x206c));
	push16(BPW(-0x2e));
	rAX = DGW(0xef3e);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x3a), 0, 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x3a), 0, 2, 0x3f);
	push16(rAX);
	IC(16);
	CALLF(0x4699, 0x0c6d, 0x1e27);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	(void)alu_sub(DGW(0xef3a), 0xd2, 0, 2, 0x3f);
	IC(3);
	if (cond(13))
		goto L_1e39;
	SET_BPW(-0x2e, 0x1b);
	IC(2);
	goto L_1e3e;
L_1e39:;
	SET_BPW(-0x2e, 0x29);
	IC(1);
L_1e3e:;
	push16(DGW(0x2072));
	push16(DGW(0x2070));
	IC(3);
	CALLF(0x4699, 0x0b87, 0x1e4b);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDI = rAX;
	push16(DGW(0x2072));
	push16(DGW(0x2070));
	push16(BPW(-0x2e));
	rAX = DGW(0xef3e);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x3a), 0, 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x3a), 0, 2, 0x3f);
	push16(rAX);
	IC(14);
	CALLF(0x4699, 0x0684, 0x1e71);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	(void)alu_sub(DGW(0xef3a), 0xd2, 0, 2, 0x3f);
	IC(3);
	if (cond(13))
		goto L_1e83;
	SET_BPW(-0x2e, 0x34);
	IC(2);
	goto L_1e88;
L_1e83:;
	SET_BPW(-0x2e, 0x47);
	IC(1);
L_1e88:;
	push16(sDS);
	push16(0x63e5);
	IC(3);
	CALLF(0x4699, 0x0b87, 0x1e91);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDI = rAX;
	push16(sDS);
	push16(0x63fd);
	push16(BPW(-0x2e));
	rAX = DGW(0xef3e);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x3a), 0, 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x3a), 0, 2, 0x3f);
	push16(rAX);
	IC(14);
	CALLF(0x4699, 0x0684, 0x1eb3);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xef2c));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x1ebf);
	rCX = pop16();
	rAX = DGW(0xef3a);
	rAX = (uint16_t)alu_add(rAX, 0xffec, 0, 2, 0x3f);
	SET_BPW(-0x2e, rAX);
	a_[3] = sDS;
	a_[2] = 0x6415;
	a_[1] = sDS;
	a_[0] = 0xe05e;
	IC(9);
	LIB_CALL(4, L_STRCPY, CALLF(0x0110, 0x584d, 0x1ed6), 0x1ed6, lib_strcpy(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	(void)alu_add((uint16_t)(rSP - 0x8), 0x8, 0, 2, 0x3f);
	push16(sDS);
	push16(0xe05e);
	IC(4);
	CALLF(0x4699, 0x0b87, 0x1ee2);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDI = rAX;
	rAX = DGW(0xef3e);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x3a), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfff6, 0, 2, 0x0);
	{ (void)alu_sub(rAX, rDI, 0, 2, 0x30); }
	IC(7);
	if (cond(13))
		goto L_1f61;
	{ uint32_t A = SSA(rBP - 0x2e); uint32_t r = alu_sub(rds16(A), 0xd, 0, 2, 0x3f); wrs16(A, (uint16_t)(r)); }
	a_[3] = sDS;
	a_[2] = 0x643c;
	a_[1] = sDS;
	a_[0] = 0xe05e;
	IC(6);
	LIB_CALL(4, L_STRCPY, CALLF(0x0110, 0x584d, 0x1f05), 0x1f05, lib_strcpy(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	(void)alu_add((uint16_t)(rSP - 0x8), 0x8, 0, 2, 0x3f);
	push16(sDS);
	push16(0xe05e);
	IC(4);
	CALLF(0x4699, 0x0b87, 0x1f11);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDI = rAX;
	push16(sDS);
	push16(0xe05e);
	push16(BPW(-0x2e));
	rAX = DGW(0xef3e);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x3a), 0, 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x3a), 0, 2, 0x3f);
	push16(rAX);
	IC(14);
	CALLF(0x4699, 0x0684, 0x1f33);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	a_[3] = sDS;
	a_[2] = 0x6454;
	a_[1] = sDS;
	a_[0] = 0xe05e;
	IC(6);
	LIB_CALL(4, L_STRCPY, CALLF(0x0110, 0x584d, 0x1f43), 0x1f43, lib_strcpy(FP(a_[1], a_[0]), FP(a_[3], a_[2])));
	(void)alu_add((uint16_t)(rSP - 0x8), 0x8, 0, 2, 0x3f);
	push16(sDS);
	push16(0xe05e);
	IC(4);
	CALLF(0x4699, 0x0b87, 0x1f4f);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDI = rAX;
	push16(sDS);
	push16(0xe05e);
	rAX = BPW(-0x2e);
	rAX = (uint16_t)alu_add(rAX, 0xd, 0, 2, 0x0);
	push16(rAX);
	IC(8);
	goto L_1f68;
L_1f61:;
	push16(sDS);
	push16(0xe05e);
	push16(BPW(-0x2e));
	IC(3);
L_1f68:;
	rAX = DGW(0xef3e);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x3a), 0, 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x3a), 0, 2, 0x3f);
	push16(rAX);
	IC(9);
	CALLF(0x4699, 0x0684, 0x1f7e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x2e); uint32_t r = alu_sub(rds16(A), 0xd, 0, 2, 0x3f); wrs16(A, (uint16_t)(r)); }
	push16(sDS);
	push16(0x6469);
	push16(DGW(0x23fe));
	push16(DGW(0x23fc));
	push16(sDS);
	push16(0x6463);
	push16(sDS);
	push16(0xe05e);
	IC(11);
	CALLF(0x0110, 0x5754, 0x1f9e);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(sDS);
	push16(0xe05e);
	IC(4);
	CALLF(0x4699, 0x0b87, 0x1faa);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDI = rAX;
	push16(sDS);
	push16(0xe05e);
	push16(BPW(-0x2e));
	rAX = DGW(0xef3e);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x3a), 0, 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, rDI, 0, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_shift(26, rAX, 1, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x3a), 0, 2, 0x3f);
	push16(rAX);
	IC(14);
	CALLF(0x4699, 0x0684, 0x1fcc);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(1);
	if (unlikely(hal_on) && hal_run(HAL_big_title_off))
		return 1;
	rDX = BPW(-0x34);
	rAX = BPW(-0x36);
	SET_BPW(-0x46, rDX);
	SET_BPW(-0x48, rAX);
	les_bx(-0x48);
	SET_ESW(0xc, 0x1);
	rDX = BPW(-0x34);
	rAX = BPW(-0x36);
	SET_BPW(-0x4a, rDX);
	SET_BPW(-0x4c, rAX);
	les_bx(-0x4c);
	SET_ESW(0xa, 0x1);
	push16(0x1);
	IC(14);
	CALLF(0x22f6, 0x0039, 0x2000);
	rCX = pop16();
	SET_BPW(-0x3c, rAX);
	push16(0);
	push16(BPW(-0x34));
	push16(BPW(-0x36));
	IC(6);
	CALLF(0x4029, 0x045d, 0x2011);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(BPW(-0x3c));
	IC(3);
	CALLF(0x22f6, 0x0039, 0x201c);
	rCX = pop16();
	push16(BPW(-0x34));
	push16(BPW(-0x36));
	IC(4);
	CALLF(0x4029, 0x024c, 0x2028);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	(void)alu_sub(DGW(DG_CFG_SOUND), 0x0, 0, 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_2038;
	SET_DGW(DG_CFG_FLY_SOUND, 0x0);
	IC(1);
L_2038:;
	(void)alu_sub(DGW(DG_CFG_BOMB_ICON), 0x2, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_204b;
	SET_DGW(DG_CFG_BOMB_ICON, 0x0);
	SET_DGW(0x514e, 0x1);
	IC(2);
L_204b:;
	rAX = BPW(-0x2c);
	wrs16(LIN(sSS, 0x0014), rAX);
	IC(3);
	goto L_2054;
L_2054:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 35fd:2058: a title screen routine (no calls) */
int rw_title_2058(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x2066);
	rDX = DGW(0x20ca);
	rAX = DGW(0x20c8);
	SET_DGW(0x6282, rDX);
	SET_DGW(0x6280, rAX);
	rDX = DGW(0x20ce);
	rAX = DGW(0x20cc);
	SET_DGW(0x6286, rDX);
	SET_DGW(0x6284, rAX);
	rDX = DGW(0x20d2);
	rAX = DGW(0x20d0);
	SET_DGW(0x628a, rDX);
	SET_DGW(0x6288, rAX);
	rDX = DGW(0x210e);
	rAX = DGW(0x210c);
	SET_DGW(0x628e, rDX);
	SET_DGW(0x628c, rAX);
	rDX = DGW(0x20d6);
	rAX = DGW(0x20d4);
	SET_DGW(0x6292, rDX);
	SET_DGW(0x6290, rAX);
	rDX = DGW(0x2286);
	rAX = DGW(0x2284);
	SET_DGW(0x6296, rDX);
	SET_DGW(0x6294, rAX);
	rDX = DGW(0x20e2);
	rAX = DGW(0x20e0);
	SET_DGW(0x629a, rDX);
	SET_DGW(0x6298, rAX);
	rDX = DGW(0x20e6);
	rAX = DGW(0x20e4);
	SET_DGW(0x629e, rDX);
	SET_DGW(0x629c, rAX);
	rDX = DGW(0x20ea);
	rAX = DGW(0x20e8);
	SET_DGW(0x62a2, rDX);
	SET_DGW(0x62a0, rAX);
	rDX = DGW(0x20ee);
	rAX = DGW(0x20ec);
	SET_DGW(0x62a6, rDX);
	SET_DGW(0x62a4, rAX);
	rDX = DGW(0x20f2);
	rAX = DGW(0x20f0);
	SET_DGW(0x62aa, rDX);
	SET_DGW(0x62a8, rAX);
	rDX = DGW(0x20de);
	rAX = DGW(0x20dc);
	SET_DGW(0x62ae, rDX);
	SET_DGW(0x62ac, rAX);
	rDX = DGW(0x20da);
	rAX = DGW(0x20d8);
	SET_DGW(0x62b2, rDX);
	SET_DGW(0x62b0, rAX);
	rDX = DGW(0x20ca);
	rAX = DGW(0x20c8);
	SET_DGW(0x62b6, rDX);
	SET_DGW(0x62b4, rAX);
	rDX = DGW(0x2112);
	rAX = DGW(0x2110);
	SET_DGW(0x62ba, rDX);
	SET_DGW(0x62b8, rAX);
	rDX = DGW(0x2116);
	rAX = DGW(0x2114);
	SET_DGW(0x62be, rDX);
	SET_DGW(0x62bc, rAX);
	rDX = DGW(0x20f6);
	rAX = DGW(0x20f4);
	SET_DGW(0x62c2, rDX);
	SET_DGW(0x62c0, rAX);
	rDX = DGW(0x20fa);
	rAX = DGW(0x20f8);
	SET_DGW(0x62c6, rDX);
	SET_DGW(0x62c4, rAX);
	rDX = DGW(0x20fe);
	rAX = DGW(0x20fc);
	SET_DGW(0x62ca, rDX);
	SET_DGW(0x62c8, rAX);
	rDX = DGW(0x2102);
	rAX = DGW(0x2100);
	SET_DGW(0x62ce, rDX);
	SET_DGW(0x62cc, rAX);
	rDX = DGW(0x2106);
	rAX = DGW(0x2104);
	SET_DGW(0x62d2, rDX);
	SET_DGW(0x62d0, rAX);
	rDX = DGW(0x210a);
	rAX = DGW(0x2108);
	SET_DGW(0x62d6, rDX);
	SET_DGW(0x62d4, rAX);
	rDX = DGW(0x20ca);
	rAX = DGW(0x20c8);
	SET_DGW(0x62da, rDX);
	SET_DGW(0x62d8, rAX);
	rDX = DGW(0x22be);
	rAX = DGW(0x22bc);
	SET_DGW(0x62de, rDX);
	SET_DGW(0x62dc, rAX);
	rDX = DGW(0x22c2);
	rAX = DGW(0x22c0);
	SET_DGW(0x62e2, rDX);
	SET_DGW(0x62e0, rAX);
	rDX = DGW(0x20de);
	rAX = DGW(0x20dc);
	SET_DGW(0x62e6, rDX);
	SET_DGW(0x62e4, rAX);
	rDX = DGW(0x22b2);
	rAX = DGW(0x22b0);
	SET_DGW(0x62ea, rDX);
	SET_DGW(0x62e8, rAX);
	rDX = DGW(0x22b6);
	rAX = DGW(0x22b4);
	SET_DGW(0x62ee, rDX);
	SET_DGW(0x62ec, rAX);
	rDX = DGW(0x22ba);
	rAX = DGW(0x22b8);
	SET_DGW(0x62f2, rDX);
	SET_DGW(0x62f0, rAX);
	rDX = DGW(0x2122);
	rAX = DGW(0x2120);
	SET_DGW(0x62f6, rDX);
	SET_DGW(0x62f4, rAX);
	rDX = DGW(0x2126);
	rAX = DGW(0x2124);
	SET_DGW(0x62fa, rDX);
	SET_DGW(0x62f8, rAX);
	rDX = DGW(0x212a);
	rAX = DGW(0x2128);
	SET_DGW(0x62fe, rDX);
	SET_DGW(0x62fc, rAX);
	rDX = DGW(0x2286);
	rAX = DGW(0x2284);
	SET_DGW(0x6302, rDX);
	SET_DGW(0x6300, rAX);
	rDX = DGW(0x210e);
	rAX = DGW(0x210c);
	SET_DGW(0x6306, rDX);
	SET_DGW(0x6304, rAX);
	rDX = DGW(0x211a);
	rAX = DGW(0x2118);
	SET_DGW(0x630a, rDX);
	SET_DGW(0x6308, rAX);
	rDX = DGW(0x211e);
	rAX = DGW(0x211c);
	SET_DGW(0x630e, rDX);
	SET_DGW(0x630c, rAX);
	rBP = pop16();
	IC(146);
	return retf();
}
