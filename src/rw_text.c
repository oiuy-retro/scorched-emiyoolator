/*
 * Rewritten functions of the text drawing (4699, tools/names.txt "text"): every one of its functions
 * that the recordings reach. The hooks of the bigger pieces (hal.c) stay where the
 * translated code has them. See rewrite_impl.h for how they still work on
 * the simulated machine.
 *
 * The functions were drafted from the translated code by
 * tools/rw_from_gen.py (the same instructions, with the game's variables by
 * name and the original's jumps kept as labels named by its addresses) and
 * then read over. The original's names are unknown, so they keep their
 * addresses.
 */
#include "rewrite_impl.h"
#include "hal.h"
#include "x87.h"

/* 4699:0000: a text drawing routine (no calls) */
int rw_text_0000(void)
{
	push16(rBP);
	rBP = rSP;
	(void)alu_sub(DGW(0x94ea), 0x0, 0, 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_000c;
	rBP = pop16();
	IC(2);
	return retf();
L_000c:;
	SET_DGW(0x94ea, 0x1);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(3);
	goto L_0026;
L_0016:;
	rBX = rAX;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xf35c)), sDS);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xf35a)), 0x70e4);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	IC(5);
L_0026:;
	{ (void)alu_sub(rAX, 0x100, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0016);
		goto L_0016;
	}
	SET_DGW(0xf3dc, sDS);
	SET_DGW(0xf3da, 0x70e5);
	SET_DGW(0xf3e0, sDS);
	SET_DGW(0xf3de, 0x7116);
	SET_DGW(0xf3e4, sDS);
	SET_DGW(0xf3e2, 0x7123);
	SET_DGW(0xf3e8, sDS);
	SET_DGW(0xf3e6, 0x7124);
	SET_DGW(0xf3ec, sDS);
	SET_DGW(0xf3ea, 0x7161);
	SET_DGW(0xf3f0, sDS);
	SET_DGW(0xf3ee, 0x719e);
	SET_DGW(0xf3f4, sDS);
	SET_DGW(0xf3f2, 0x71e7);
	SET_DGW(0xf3f8, sDS);
	SET_DGW(0xf3f6, 0x7224);
	SET_DGW(0xf3fc, sDS);
	SET_DGW(0xf3fa, 0x723d);
	SET_DGW(0xf400, sDS);
	SET_DGW(0xf3fe, 0x7262);
	SET_DGW(0xf404, sDS);
	SET_DGW(0xf402, 0x7287);
	SET_DGW(0xf408, sDS);
	SET_DGW(0xf406, 0x72c4);
	SET_DGW(0xf40c, sDS);
	SET_DGW(0xf40a, 0x7301);
	SET_DGW(0xf410, sDS);
	SET_DGW(0xf40e, 0x7326);
	SET_DGW(0xf414, sDS);
	SET_DGW(0xf412, 0x7363);
	SET_DGW(0xf418, sDS);
	SET_DGW(0xf416, 0x737c);
	SET_DGW(0xf41c, sDS);
	SET_DGW(0xf41a, 0x73b9);
	SET_DGW(0xf420, sDS);
	SET_DGW(0xf41e, 0x73f6);
	SET_DGW(0xf424, sDS);
	SET_DGW(0xf422, 0x7427);
	SET_DGW(0xf428, sDS);
	SET_DGW(0xf426, 0x7464);
	SET_DGW(0xf42c, sDS);
	SET_DGW(0xf42a, 0x74a1);
	SET_DGW(0xf430, sDS);
	SET_DGW(0xf42e, 0x74de);
	SET_DGW(0xf434, sDS);
	SET_DGW(0xf432, 0x751b);
	SET_DGW(0xf438, sDS);
	SET_DGW(0xf436, 0x7558);
	SET_DGW(0xf43c, sDS);
	SET_DGW(0xf43a, 0x7595);
	SET_DGW(0xf440, sDS);
	SET_DGW(0xf43e, 0x75d2);
	SET_DGW(0xf444, sDS);
	SET_DGW(0xf442, 0x760f);
	SET_DGW(0xf448, sDS);
	SET_DGW(0xf446, 0x7628);
	SET_DGW(0xf44c, sDS);
	SET_DGW(0xf44a, 0x7641);
	SET_DGW(0xf450, sDS);
	SET_DGW(0xf44e, 0x7672);
	SET_DGW(0xf454, sDS);
	SET_DGW(0xf452, 0x76af);
	SET_DGW(0xf458, sDS);
	SET_DGW(0xf456, 0x76e0);
	SET_DGW(0xf45c, sDS);
	SET_DGW(0xf45a, 0x771d);
	SET_DGW(0xf460, sDS);
	SET_DGW(0xf45e, 0x775a);
	SET_DGW(0xf464, sDS);
	SET_DGW(0xf462, 0x7797);
	SET_DGW(0xf468, sDS);
	SET_DGW(0xf466, 0x77d4);
	SET_DGW(0xf46c, sDS);
	SET_DGW(0xf46a, 0x7811);
	SET_DGW(0xf470, sDS);
	SET_DGW(0xf46e, 0x784e);
	SET_DGW(0xf474, sDS);
	SET_DGW(0xf472, 0x788b);
	SET_DGW(0xf478, sDS);
	SET_DGW(0xf476, 0x78c8);
	SET_DGW(0xf47c, sDS);
	SET_DGW(0xf47a, 0x7905);
	SET_DGW(0xf480, sDS);
	SET_DGW(0xf47e, 0x7942);
	SET_DGW(0xf484, sDS);
	SET_DGW(0xf482, 0x7967);
	SET_DGW(0xf488, sDS);
	SET_DGW(0xf486, 0x79a4);
	SET_DGW(0xf48c, sDS);
	SET_DGW(0xf48a, 0x79e1);
	SET_DGW(0xf490, sDS);
	SET_DGW(0xf48e, 0x7a1e);
	SET_DGW(0xf494, sDS);
	SET_DGW(0xf492, 0x7a5b);
	SET_DGW(0xf498, sDS);
	SET_DGW(0xf496, 0x7a98);
	SET_DGW(0xf49c, sDS);
	SET_DGW(0xf49a, 0x7ad5);
	SET_DGW(0xf4a0, sDS);
	SET_DGW(0xf49e, 0x7b12);
	SET_DGW(0xf4a4, sDS);
	SET_DGW(0xf4a2, 0x7b4f);
	SET_DGW(0xf4a8, sDS);
	SET_DGW(0xf4a6, 0x7b8c);
	SET_DGW(0xf4ac, sDS);
	SET_DGW(0xf4aa, 0x7bc9);
	SET_DGW(0xf4b0, sDS);
	SET_DGW(0xf4ae, 0x7c06);
	SET_DGW(0xf4b4, sDS);
	SET_DGW(0xf4b2, 0x7c43);
	SET_DGW(0xf4b8, sDS);
	SET_DGW(0xf4b6, 0x7c80);
	SET_DGW(0xf4bc, sDS);
	SET_DGW(0xf4ba, 0x7cbd);
	SET_DGW(0xf4c0, sDS);
	SET_DGW(0xf4be, 0x7cfa);
	SET_DGW(0xf4c4, sDS);
	SET_DGW(0xf4c2, 0x7d37);
	SET_DGW(0xf4c8, sDS);
	SET_DGW(0xf4c6, 0x7d74);
	SET_DGW(0xf4cc, sDS);
	SET_DGW(0xf4ca, 0x7d99);
	SET_DGW(0xf4d0, sDS);
	SET_DGW(0xf4ce, 0x7dd6);
	SET_DGW(0xf4d4, sDS);
	SET_DGW(0xf4d2, 0x7dfb);
	SET_DGW(0xf4d8, sDS);
	SET_DGW(0xf4d6, 0x7e38);
	SET_DGW(0xf4dc, sDS);
	SET_DGW(0xf4da, 0x7e75);
	SET_DGW(0xf4e0, sDS);
	SET_DGW(0xf4de, 0x7e9a);
	SET_DGW(0xf4e4, sDS);
	SET_DGW(0xf4e2, 0x7ed7);
	SET_DGW(0xf4e8, sDS);
	SET_DGW(0xf4e6, 0x7f14);
	SET_DGW(0xf4ec, sDS);
	SET_DGW(0xf4ea, 0x7f51);
	SET_DGW(0xf4f0, sDS);
	SET_DGW(0xf4ee, 0x7f8e);
	SET_DGW(0xf4f4, sDS);
	SET_DGW(0xf4f2, 0x7fcb);
	SET_DGW(0xf4f8, sDS);
	SET_DGW(0xf4f6, 0x7ff0);
	SET_DGW(0xf4fc, sDS);
	SET_DGW(0xf4fa, 0x802d);
	SET_DGW(0xf500, sDS);
	SET_DGW(0xf4fe, 0x806a);
	SET_DGW(0xf504, sDS);
	SET_DGW(0xf502, 0x808f);
	SET_DGW(0xf508, sDS);
	SET_DGW(0xf506, 0x80b4);
	SET_DGW(0xf50c, sDS);
	SET_DGW(0xf50a, 0x80e5);
	SET_DGW(0xf510, sDS);
	SET_DGW(0xf50e, 0x810a);
	SET_DGW(0xf514, sDS);
	SET_DGW(0xf512, 0x8147);
	SET_DGW(0xf518, sDS);
	SET_DGW(0xf516, 0x8184);
	SET_DGW(0xf51c, sDS);
	SET_DGW(0xf51a, 0x81c1);
	SET_DGW(0xf520, sDS);
	SET_DGW(0xf51e, 0x81fe);
	SET_DGW(0xf524, sDS);
	SET_DGW(0xf522, 0x823b);
	SET_DGW(0xf528, sDS);
	SET_DGW(0xf526, 0x826c);
	SET_DGW(0xf52c, sDS);
	SET_DGW(0xf52a, 0x82a9);
	SET_DGW(0xf530, sDS);
	SET_DGW(0xf52e, 0x82ce);
	SET_DGW(0xf534, sDS);
	SET_DGW(0xf532, 0x830b);
	SET_DGW(0xf538, sDS);
	SET_DGW(0xf536, 0x8348);
	SET_DGW(0xf53c, sDS);
	SET_DGW(0xf53a, 0x8385);
	SET_DGW(0xf540, sDS);
	SET_DGW(0xf53e, 0x83c2);
	SET_DGW(0xf544, sDS);
	SET_DGW(0xf542, 0x83ff);
	SET_DGW(0xf548, sDS);
	SET_DGW(0xf546, 0x843c);
	SET_DGW(0xf54c, sDS);
	SET_DGW(0xf54a, 0x846d);
	SET_DGW(0xf550, sDS);
	SET_DGW(0xf54e, 0x847a);
	SET_DGW(0xf554, sDS);
	SET_DGW(0xf552, 0x84ab);
	SET_DGW(0xf55c, sDS);
	SET_DGW(0xf55a, 0x84e8);
	SET_DGW(0xf560, sDS);
	SET_DGW(0xf55e, 0x8525);
	SET_DGW(0xf564, sDS);
	SET_DGW(0xf562, 0x8562);
	SET_DGW(0xf568, sDS);
	SET_DGW(0xf566, 0x859f);
	SET_DGW(0xf56c, sDS);
	SET_DGW(0xf56a, 0x85dc);
	SET_DGW(0xf570, sDS);
	SET_DGW(0xf56e, 0x8619);
	SET_DGW(0xf574, sDS);
	SET_DGW(0xf572, 0x8656);
	SET_DGW(0xf578, sDS);
	SET_DGW(0xf576, 0x8693);
	SET_DGW(0xf57c, sDS);
	SET_DGW(0xf57a, 0x86c4);
	SET_DGW(0xf580, sDS);
	SET_DGW(0xf57e, 0x8701);
	SET_DGW(0xf584, sDS);
	SET_DGW(0xf582, 0x873e);
	SET_DGW(0xf588, sDS);
	SET_DGW(0xf586, 0x877b);
	SET_DGW(0xf58c, sDS);
	SET_DGW(0xf58a, 0x87a0);
	SET_DGW(0xf590, sDS);
	SET_DGW(0xf58e, 0x87dd);
	SET_DGW(0xf594, sDS);
	SET_DGW(0xf592, 0x8802);
	SET_DGW(0xf598, sDS);
	SET_DGW(0xf596, 0x883f);
	SET_DGW(0xf59c, sDS);
	SET_DGW(0xf59a, 0x887c);
	SET_DGW(0xf5a0, sDS);
	SET_DGW(0xf59e, 0x88b9);
	SET_DGW(0xf5a4, sDS);
	SET_DGW(0xf5a2, 0x8926);
	SET_DGW(0xf5a8, sDS);
	SET_DGW(0xf5a6, 0x8993);
	SET_DGW(0xf5ac, sDS);
	SET_DGW(0xf5aa, 0x89d0);
	SET_DGW(0xf5b0, sDS);
	SET_DGW(0xf5ae, 0x8a0d);
	SET_DGW(0xf5b4, sDS);
	SET_DGW(0xf5b2, 0x8a4a);
	SET_DGW(0xf5b8, sDS);
	SET_DGW(0xf5b6, 0x8a87);
	SET_DGW(0xf5bc, sDS);
	SET_DGW(0xf5ba, 0x8ac4);
	SET_DGW(0xf5c0, sDS);
	SET_DGW(0xf5be, 0x8b01);
	SET_DGW(0xf5c4, sDS);
	SET_DGW(0xf5c2, 0x8b3e);
	SET_DGW(0xf5c8, sDS);
	SET_DGW(0xf5c6, 0x8b7b);
	SET_DGW(0xf5cc, sDS);
	SET_DGW(0xf5ca, 0x8bb8);
	SET_DGW(0xf5d0, sDS);
	SET_DGW(0xf5ce, 0x8c01);
	SET_DGW(0xf5d4, sDS);
	SET_DGW(0xf5d2, 0x8c56);
	SET_DGW(0xf5d8, sDS);
	SET_DGW(0xf5d6, 0x8cab);
	SET_DGW(0xf5dc, sDS);
	SET_DGW(0xf5da, 0x8d00);
	SET_DGW(0xf5e0, sDS);
	SET_DGW(0xf5de, 0x8d3d);
	SET_DGW(0xf5e4, sDS);
	SET_DGW(0xf5e2, 0x8d62);
	SET_DGW(0xf5e8, sDS);
	SET_DGW(0xf5e6, 0x8d9f);
	SET_DGW(0xf5ec, sDS);
	SET_DGW(0xf5ea, 0x8ddc);
	SET_DGW(0xf5f0, sDS);
	SET_DGW(0xf5ee, 0x8e19);
	SET_DGW(0xf5f4, sDS);
	SET_DGW(0xf5f2, 0x8e56);
	SET_DGW(0xf5f8, sDS);
	SET_DGW(0xf5f6, 0x8e93);
	SET_DGW(0xf5fc, sDS);
	SET_DGW(0xf5fa, 0x8ed0);
	SET_DGW(0xf608, sDS);
	SET_DGW(0xf606, 0x8f0d);
	SET_DGW(0xf60c, sDS);
	SET_DGW(0xf60a, 0x8f56);
	SET_DGW(0xf610, sDS);
	SET_DGW(0xf60e, 0x8f9f);
	SET_DGW(0xf6dc, sDS);
	SET_DGW(0xf6da, 0x8fac);
	SET_DGW(0xf6e0, sDS);
	SET_DGW(0xf6de, 0x8ff5);
	SET_DGW(0xf6e4, sDS);
	SET_DGW(0xf6e2, 0x9032);
	SET_DGW(0xf6e8, sDS);
	SET_DGW(0xf6e6, 0x9063);
	SET_DGW(0xf6ec, sDS);
	SET_DGW(0xf6ea, 0x90ac);
	SET_DGW(0xf6f0, sDS);
	SET_DGW(0xf6ee, 0x90e9);
	SET_DGW(0xf6f4, sDS);
	SET_DGW(0xf6f2, 0x9132);
	SET_DGW(0xf6f8, sDS);
	SET_DGW(0xf6f6, 0x916f);
	SET_DGW(0xf6fc, sDS);
	SET_DGW(0xf6fa, 0x91b8);
	SET_DGW(0xf700, sDS);
	SET_DGW(0xf6fe, 0x91f5);
	SET_DGW(0xf704, sDS);
	SET_DGW(0xf702, 0x9232);
	SET_DGW(0xf708, sDS);
	SET_DGW(0xf706, 0x926f);
	SET_DGW(0xf70c, sDS);
	SET_DGW(0xf70a, 0x92a0);
	SET_DGW(0xf710, sDS);
	SET_DGW(0xf70e, 0x92f5);
	SET_DGW(0xf714, sDS);
	SET_DGW(0xf712, 0x9332);
	SET_DGW(0xf718, sDS);
	SET_DGW(0xf716, 0x9363);
	SET_DGW(0xf720, sDS);
	SET_DGW(0xf71e, 0x93a0);
	SET_DGW(0xf724, sDS);
	SET_DGW(0xf722, 0x93dd);
	SET_DGW(0xf728, sDS);
	SET_DGW(0xf726, 0x941a);
	SET_DGW(0xf73c, sDS);
	SET_DGW(0xf73a, 0x9457);
	SET_DGW(0xf74c, sDS);
	SET_DGW(0xf74a, 0x9488);
	SET_DGW(0xf750, sDS);
	SET_DGW(0xf74e, 0x94c5);
	rBP = pop16();
	IC(324);
	return retf();
}

/* 4699:0679: a text drawing routine (no calls) */
int rw_text_0679(void)
{
	push16(rBP);
	rBP = rSP;
	rAX = BPW(0x6);
	SET_DGW(0xf2d8, rAX);
	rBP = pop16();
	IC(6);
	return retf();
}

/* 4699:0684: a text drawing routine (calls crt_577a, crt_5902, 3f70:000d, 3ebb:000b, 0000; calls through a pointer) */
int rw_text_0684(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	enter(0x14);
	push16(rSI);
	push16(rDI);
	rAX = (uint16_t)((uint16_t)(rBP + 0x000e));
	SET_BPW(-0x10, sSS);
	SET_BPW(-0x12, rAX);
	push16(BPW(-0x10));
	push16(a_[4] = BPW(-0x12));
	push16(a_[3] = BPW(0xc));
	push16(a_[2] = BPW(0xa));
	push16(a_[1] = sDS);
	push16(a_[0] = 0xf2da);
	IC(13);
	LIB_CALL_PUSHED(L_SPRINTF, CALLF(0x0110, 0x577a, 0x06a8), 0x06a8, lib_vsprintf(FP(a_[1], a_[0]), FP(a_[3], a_[2]), a_[4]));
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	a_[1] = sDS;
	a_[0] = 0xf2da;
	IC(4);
	LIB_CALL(2, L_STRLEN, CALLF(0x0110, 0x5902, 0x06b4), 0x06b4, lib_strlen(FP(a_[1], a_[0])));
	{ (void)alu_sub(rAX, 0x80, 0, 2, 0x3f); }
	IC(3);
	if (cond(2))
		goto L_06c8;
	push16(sDS);
	push16(0x94ec);
	IC(3);
	CALLF(0x3f70, 0x000d, 0x06c5);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_06c8:;
	IC(2);
	CALL_OWN(0x0000, 0x06cc);
	rAX = DGW(0x6e2a);
	SET_BPW(-0xc, rAX);
	rAX = BPW(0x6);
	SET_BPW(-0xa, rAX);
	SET_BPW(-0x2, sDS);
	SET_BPW(-0x4, 0xf2da);
	IC(7);
	goto L_084a;
L_06e3:;
	les_bx(-0x4);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAH = (uint8_t)(0x0);
	SET_BPW(-0xe, rAX);
	(void)alu_sub(BPW(-0xe), 0x7e, 0, 2, 0x8);
	IC(6);
	if (cond(5))
		goto L_070c;
	(void)alu_sub(DGW(0x6e2a), 0x98, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_0709;
	(void)alu_sub(DGW(0x70e2), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_0709;
	rAX = DGW(0xf2d8);
	SET_BPW(-0xc, rAX);
	IC(2);
L_0709:;
	IC(1);
	goto L_0847;
L_070c:;
	(void)alu_sub(BPW(-0xe), 0x40, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_0715;
	IC(1);
	goto L_07ca;
L_0715:;
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	les_bx(-0x4);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	SET_BPW(-0xe, rAX);
	rBX = BPW(-0xe);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rDX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xf35c))));
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xf35a))));
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	SET_BPW(-0x6, rDX);
	SET_BPW(-0x8, rAX);
	push16(DGW(0xef28));
	push16(0xe);
	push16(0xe);
	rAX = BPW(0x8);
	rAX = (uint16_t)alu_add(rAX, 0xfffe, 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(-0xa));
	IC(20);
	CALLF(0x3ebb, 0x000b, 0x074e);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	rBX = BPW(-0xe);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xf35a)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rDX = 0xe;
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x0);
	rDX = (uint16_t)alu_shift(26, rDX, 1, 2, 0x0);
	rDX = (uint16_t)alu_add(rDX, BPW(-0xa), 0, 2, 0x0);
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	SET_BPW(-0x14, rDX);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(14);
	goto L_07ab;
L_0771:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(2);
	goto L_0798;
L_0775:;
	les_bx(-0x8);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd8(A), 0x0, 0, 1, 0x8); }
	IC(3);
	if (cond(4))
		goto L_0794;
	push16(BPW(-0xc));
	rAX = BPW(0x8);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0x14);
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x3f);
	push16(rAX);
	IC(7);
	if (unlikely(hal_on) && hal_run(HAL_big_txpt1))
		goto L_0794;
	IC(1);
	CALLF_PTR(0xeef4, 0x0791);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_0794:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_txpt1);
	{ uint32_t A = SSA(rBP - 0x8); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(2);
L_0798:;
	rBX = BPW(-0xe);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xf35a)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	{ (void)alu_sub(rAX, rDI, 0, 2, 0x38); }
	IC(7);
	if (cond(15)) {
		LOOP(0x0775);
		goto L_0775;
	}
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_07ab:;
	{ (void)alu_sub(rSI, 0xc, 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0771);
		goto L_0771;
	}
	{ uint32_t A = SSA(rBP - 0xa); uint32_t r = alu_add(rds16(A), 0x12, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = DGW(0xef3e);
	rAX = (uint16_t)alu_add(rAX, 0xfff6, 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(-0xa), 0, 2, 0x3f); }
	IC(5);
	if (cond(13))
		goto L_07c2;
	IC(1);
	goto L_0858;
L_07c2:;
	rAX = DGW(0x6e2a);
	SET_BPW(-0xc, rAX);
	IC(3);
	goto L_0847;
L_07ca:;
	rBX = BPW(-0xe);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rDX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xf35c))));
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xf35a))));
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	SET_BPW(-0x6, rDX);
	SET_BPW(-0x8, rAX);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(9);
	goto L_081d;
L_07e3:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(2);
	goto L_080a;
L_07e7:;
	les_bx(-0x8);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd8(A), 0x0, 0, 1, 0x8); }
	IC(3);
	if (cond(4))
		goto L_0806;
	push16(BPW(-0xc));
	rAX = BPW(0x8);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0xa);
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x3f);
	push16(rAX);
	IC(7);
	if (unlikely(hal_on) && hal_run(HAL_big_txpt2))
		goto L_0806;
	IC(1);
	CALLF_PTR(0xeef4, 0x0803);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_0806:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_txpt2);
	{ uint32_t A = SSA(rBP - 0x8); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(2);
L_080a:;
	rBX = BPW(-0xe);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xf35a)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	{ (void)alu_sub(rAX, rDI, 0, 2, 0x38); }
	IC(7);
	if (cond(15)) {
		LOOP(0x07e7);
		goto L_07e7;
	}
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_081d:;
	{ (void)alu_sub(rSI, 0xc, 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x07e3);
		goto L_07e3;
	}
	rBX = BPW(-0xe);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xf35a)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0xa); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = DGW(0xef3e);
	rAX = (uint16_t)alu_add(rAX, 0xfff6, 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(-0xa), 0, 2, 0x3f); }
	IC(11);
	if (cond(13))
		goto L_0841;
	IC(1);
	goto L_0858;
L_0841:;
	rAX = DGW(0x6e2a);
	SET_BPW(-0xc, rAX);
	IC(2);
L_0847:;
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(1);
L_084a:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd8(A), 0x0, 0, 1, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_0856;
	IC(1);
	LOOP(0x06e3);
	goto L_06e3;
L_0856:;
	IC(1);
	goto L_0858;
L_0858:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 4699:085c: a text drawing routine (no calls) */
int rw_text_085c(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	rCX = BPW(0x6);
	rSI = BPW(0x8);
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) | (uint32_t)(rCX), 2, 0x30);
	IC(7);
	if (cond(12))
		goto L_086e;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x30);
	IC(2);
	if (cond(13))
		goto L_0870;
L_086e:;
	IC(1);
	goto L_0880;
L_0870:;
	les_bx(0xa);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	{ (void)alu_sub(rAX, rCX, 0, 2, 0x38); }
	IC(5);
	if (cond(14))
		goto L_0880;
	{ (void)alu_sub(rSI, 0xc, 0, 2, 0x30); }
	IC(2);
	if (cond(12))
		goto L_0884;
L_0880:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_089e;
L_0884:;
	les_bx(0xa);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	alu_mul1(1, rSI, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rCX, 0, 2, 0x0);
	sES = BPW(0xc);
	rAX = (uint16_t)alu_add(rAX, BPW(0xa), 0, 2, 0x3f);
	rBX = rAX;
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0001))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	IC(11);
	goto L_089e;
L_089e:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 4699:08a1: a text drawing routine (calls 085c; calls through a pointer) */
int rw_text_08a1(void)
{
	enter(0xc);
	push16(rSI);
	push16(rDI);
	rSI = BPW(0xe);
	rDI = BPW(0x10);
	push16(BPW(0xc));
	push16(BPW(0xa));
	rAX = (uint16_t)((uint16_t)(rDI + 0xffff));
	push16(rAX);
	push16(rSI);
	IC(12);
	CALL_OWN(0x085c, 0x08bc);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	SET_BPW(-0x8, rAX);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(rDI);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	push16(rAX);
	IC(9);
	CALL_OWN(0x085c, 0x08d1);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	SET_BPW(-0x6, rAX);
	push16(BPW(0xc));
	push16(BPW(0xa));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	push16(rAX);
	push16(rSI);
	IC(9);
	CALL_OWN(0x085c, 0x08e6);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	SET_BPW(-0x4, rAX);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(rDI);
	rAX = (uint16_t)((uint16_t)(rSI + 0xffff));
	push16(rAX);
	IC(9);
	CALL_OWN(0x085c, 0x08fb);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	SET_BPW(-0xa, 0x0);
	SET_BPW(-0xc, 0x0);
	IC(5);
	goto L_0923;
L_090d:;
	rBX = BPW(-0xa);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sSS, rBX); (void)alu_sub(rds16(A), 0x0, 0, 2, 0x8); }
	IC(6);
	if (cond(4))
		goto L_0920;
	{ uint32_t A = SSA(rBP - 0xc); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(1);
L_0920:;
	{ uint32_t A = SSA(rBP - 0xa); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(1);
L_0923:;
	(void)alu_sub(BPW(-0xa), 0x4, 0, 2, 0x30);
	IC(2);
	if (cond(12)) {
		LOOP(0x090d);
		goto L_090d;
	}
	(void)alu_sub(BPW(-0xc), 0x2, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0932;
	IC(1);
	goto L_0a1b;
L_0932:;
	(void)alu_sub(BPW(-0x8), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_096d;
	(void)alu_sub(BPW(-0x6), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_096d;
	push16(BPW(0xc));
	push16(BPW(0xa));
	rAX = (uint16_t)((uint16_t)(rDI + 0xffff));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	push16(rAX);
	IC(8);
	CALL_OWN(0x085c, 0x0950);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x9);
	IC(3);
	if (cond(5))
		goto L_096d;
	push16(DGW(0x6e2a));
	push16(BPW(0x8));
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	push16(rAX);
	IC(6);
	CALLF_PTR(0xeef4, 0x0967);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(2);
	goto L_0a19;
L_096d:;
	(void)alu_sub(BPW(-0x6), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_09a9;
	(void)alu_sub(BPW(-0x4), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_09a9;
	push16(BPW(0xc));
	push16(BPW(0xa));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	push16(rAX);
	IC(8);
	CALL_OWN(0x085c, 0x098b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x9);
	IC(3);
	if (cond(5))
		goto L_09a9;
	push16(DGW(0x6e2a));
	rAX = BPW(0x8);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	push16(rAX);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	push16(rAX);
	IC(8);
	CALLF_PTR(0xeef4, 0x09a4);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(2);
	goto L_0a19;
L_09a9:;
	(void)alu_sub(BPW(-0x4), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_09e3;
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_09e3;
	push16(BPW(0xc));
	push16(BPW(0xa));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0xffff));
	push16(rAX);
	IC(8);
	CALL_OWN(0x085c, 0x09c7);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x9);
	IC(3);
	if (cond(5))
		goto L_09e3;
	push16(DGW(0x6e2a));
	rAX = BPW(0x8);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	push16(rAX);
	push16(BPW(0x6));
	IC(6);
	CALLF_PTR(0xeef4, 0x09de);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(2);
	goto L_0a19;
L_09e3:;
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0a19;
	(void)alu_sub(BPW(-0x8), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0a19;
	push16(BPW(0xc));
	push16(BPW(0xa));
	rAX = (uint16_t)((uint16_t)(rDI + 0xffff));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0xffff));
	push16(rAX);
	IC(8);
	CALL_OWN(0x085c, 0x0a01);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_0a19;
	push16(DGW(0x6e2a));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALLF_PTR(0xeef4, 0x0a16);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(1);
L_0a19:;
	IC(1);
	goto L_0a1b;
L_0a1b:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 4699:0a1f: a text drawing routine (calls 0000) */
int rw_text_0a1f(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	rSI = BPW(0x6);
	IC(6);
	CALL_OWN(0x0000, 0x0a2a);
	{ (void)alu_sub(rSI, 0xff, 0, 2, 0x38); }
	IC(2);
	if (cond(14))
		goto L_0a34;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_0a4e;
L_0a34:;
	rBX = rSI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xf35a)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(7);
	if (cond(14))
		goto L_0a4a;
	rAX = 0x1;
	IC(2);
	goto L_0a4c;
L_0a4a:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_0a4c:;
	IC(1);
	goto L_0a4e;
L_0a4e:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 4699:0a51: a text drawing routine (calls 0000, 08a1; calls through a pointer) */
int rw_text_0a51(void)
{
	enter(0xc);
	push16(rSI);
	push16(rDI);
	IC(5);
	CALL_OWN(0x0000, 0x0a5b);
	rAX = BPW(0x6);
	SET_BPW(-0xa, rAX);
	rDX = BPW(0xc);
	rAX = BPW(0xa);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	IC(7);
	goto L_0b75;
L_0a70:;
	les_bx(-0x4);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAH = (uint8_t)(0x0);
	SET_BPW(-0xc, rAX);
	rBX = BPW(-0xc);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rDX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xf35c))));
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xf35a))));
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	SET_BPW(-0x6, rDX);
	SET_BPW(-0x8, rAX);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(13);
	goto L_0b56;
L_0a95:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(2);
	goto L_0b40;
L_0a9a:;
	les_bx(-0x8);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd8(A), 0x0, 0, 1, 0x8); }
	IC(3);
	if (cond(4))
		goto L_0b15;
	push16(DGW(0x6e2a));
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(0x8), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(-0xa), 0, 2, 0x3f);
	push16(rAX);
	IC(10);
	CALLF_PTR(0xeef4, 0x0abb);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0x6e2a));
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(0x8), 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(-0xa), 0, 2, 0x3f);
	push16(rAX);
	IC(12);
	CALLF_PTR(0xeef4, 0x0ad7);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0x6e2a));
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(0x8), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(-0xa), 0, 2, 0x1);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	push16(rAX);
	IC(12);
	CALLF_PTR(0xeef4, 0x0af3);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(DGW(0x6e2a));
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(0x8), 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(-0xa), 0, 2, 0x1);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	push16(rAX);
	IC(13);
	CALLF_PTR(0xeef4, 0x0b10);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(2);
	goto L_0b3c;
L_0b15:;
	push16(rSI);
	push16(rDI);
	rBX = BPW(-0xc);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xf35c)))));
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xf35a)))));
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(0x8), 0, 2, 0x0);
	push16(rAX);
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(-0xa), 0, 2, 0x3f);
	push16(rAX);
	IC(16);
	CALL_OWN(0x08a1, 0x0b39);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	IC(1);
L_0b3c:;
	{ uint32_t A = SSA(rBP - 0x8); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(2);
L_0b40:;
	rBX = BPW(-0xc);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xf35a)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	{ (void)alu_sub(rAX, rDI, 0, 2, 0x38); }
	IC(7);
	if (cond(14))
		goto L_0b55;
	IC(1);
	LOOP(0x0a9a);
	goto L_0a9a;
L_0b55:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0b56:;
	{ (void)alu_sub(rSI, 0xc, 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_0b5e;
	IC(1);
	LOOP(0x0a95);
	goto L_0a95;
L_0b5e:;
	rBX = BPW(-0xc);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xf35a)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0xa); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(9);
L_0b75:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd8(A), 0x0, 0, 1, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_0b81;
	IC(1);
	LOOP(0x0a70);
	goto L_0a70;
L_0b81:;
	IC(1);
	goto L_0b83;
L_0b83:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 4699:0b87: a text drawing routine (calls 0000) */
int rw_text_0b87(void)
{
	enter(0x4);
	push16(rSI);
	push16(rDI);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x3f);
	IC(6);
	CALL_OWN(0x0000, 0x0b93);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	IC(5);
	goto L_0bc3;
L_0ba1:;
	les_bx(-0x4);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAH = (uint8_t)(0x0);
	rDI = rAX;
	{ (void)alu_sub(rDI, 0x7e, 0, 2, 0x8); }
	IC(6);
	if (cond(4))
		goto L_0bc0;
	rBX = rDI;
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xf35a)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rSI = (uint16_t)alu_add(rSI, rAX, 0, 2, 0x0);
	IC(7);
L_0bc0:;
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(1);
L_0bc3:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd8(A), 0x0, 0, 1, 0x3f); }
	IC(3);
	if (cond(5)) {
		LOOP(0x0ba1);
		goto L_0ba1;
	}
	rAX = rSI;
	IC(2);
	goto L_0bd0;
L_0bd0:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 4699:0bd4: a text drawing routine (calls 0000) */
int rw_text_0bd4(void)
{
	enter(0xc);
	push16(rSI);
	push16(rDI);
	IC(5);
	CALL_OWN(0x0000, 0x0bde);
	SET_BPW(-0x6, 0x0);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	IC(6);
	goto L_0c60;
L_0bf1:;
	les_bx(-0x4);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAH = (uint8_t)(0x0);
	SET_BPW(-0x8, rAX);
	rBX = BPW(-0x8);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	rDX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xf35c))));
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xf35a))));
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	SET_BPW(-0xa, rDX);
	SET_BPW(-0xc, rAX);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(13);
	goto L_0c46;
L_0c15:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(2);
	goto L_0c33;
L_0c19:;
	les_bx(-0xc);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd8(A), 0x0, 0, 1, 0x8); }
	IC(3);
	if (cond(4))
		goto L_0c2f;
	push16(rSI);
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_add(rAX, rDI, 0, 2, 0x3f);
	push16(rAX);
	IC(5);
	{ uint32_t a_ = SSA(rBP + 0xa); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x0c2c); }
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_0c2f:;
	{ uint32_t A = SSA(rBP - 0xc); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(2);
L_0c33:;
	rBX = BPW(-0x8);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xf35a)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	{ (void)alu_sub(rAX, rDI, 0, 2, 0x38); }
	IC(7);
	if (cond(15)) {
		LOOP(0x0c19);
		goto L_0c19;
	}
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0c46:;
	{ (void)alu_sub(rSI, 0xc, 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0c15);
		goto L_0c15;
	}
	rBX = BPW(-0x8);
	rBX = (uint16_t)alu_shift(23, rBX, 2, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xf35a)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x6); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(8);
L_0c60:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd8(A), 0x0, 0, 1, 0x3f); }
	IC(3);
	if (cond(5)) {
		LOOP(0x0bf1);
		goto L_0bf1;
	}
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 4699:0c6d: a text drawing routine (calls 3fb1:028f, 0a51) */
int rw_text_0c6d(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	push16(DGW(0xef2c));
	IC(8);
	CALLF(0x3fb1, 0x028f, 0x0c81);
	rCX = pop16();
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(rDI);
	push16(rSI);
	IC(7);
	CALL_OWN(0x0a51, 0x0c8e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xef32));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x0c9a);
	rCX = pop16();
	push16(BPW(0xc));
	push16(BPW(0xa));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0001));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	push16(rAX);
	IC(9);
	CALL_OWN(0x0a51, 0x0cad);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xef24));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x0cb9);
	rCX = pop16();
	push16(BPW(0xc));
	push16(BPW(0xa));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0002));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0002));
	push16(rAX);
	IC(9);
	CALL_OWN(0x0a51, 0x0ccc);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xef2a));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x0cd8);
	rCX = pop16();
	push16(BPW(0xc));
	push16(BPW(0xa));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0003));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0003));
	push16(rAX);
	IC(9);
	CALL_OWN(0x0a51, 0x0ceb);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	push16(DGW(0xef26));
	IC(3);
	CALLF(0x3fb1, 0x028f, 0x0cf7);
	rCX = pop16();
	push16(BPW(0xc));
	push16(BPW(0xa));
	rAX = (uint16_t)((uint16_t)(rDI + 0x0004));
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0004));
	push16(rAX);
	IC(9);
	CALL_OWN(0x0a51, 0x0d0a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_0d0f;
L_0d0f:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}
