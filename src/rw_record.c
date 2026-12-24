/*
 * Rewritten functions that the sessions added in stage 31 reach
 * (tests/inventory.txt: a player's battle inventory, every item clicked in
 * turn, shields turned on from it, its Enter key and the R key's question;
 * tests/battle_keys.txt: the keys of a turn on the game's default settings)
 * and in stage 32 (tests/quit.txt: leaving the game for DOS, which runs its
 * exit routines and the C runtime's; tests/defense_panel.txt: the battle's
 * Automatic Defense System panel clicked all over; tests/battle_360.txt: the
 * 360x480 mode's saving and putting back of a picture) and in stage 33
 * (tests/teams_keys.txt, tests/simultaneous.txt, tests/guidance.txt: settings
 * and a guided shot that no other session uses).
 * See rewrite_impl.h for how they still work on the simulated machine.
 *
 * The functions were drafted from the translated code by
 * tools/rw_from_gen.py (the same instructions, with the game's variables by
 * name and the original's jumps kept as labels named by its addresses) and
 * then read over. The original's names are unknown, so they keep their
 * addresses. Hooks of the native routines and the bigger pieces (hal.c) stay
 * where the translated code has them.
 */
#include "rewrite_impl.h"
#include "dg_names.h"
#include "hal.h"
#include "x87.h"

/* ---- 18b8 (extras): the extra items and their dialog ---- */

/* 18b8:00bc: an extras helper that only reads (reached in a battle on the default settings) */
int rw_extras_00bc(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x00ca);
	(void)alu_sub(DGW(0x5108), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_00ec;
	les_bx_ds(0x5182);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = DGW(0xd556);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(7);
	if (cond(14))
		goto L_00ec;
	rAX = 0x1;
	rBP = pop16();
	IC(3);
	return retf();
L_00ec:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* ---- 1f60 (physics): floating point movement ---- */

/* 1f60:0ec1: asked by the battle inventory about an item that is not a shield */
int rw_physics_0ec1(void)
{
	push16(rBP);
	rBP = rSP;
	rDX = BPW(0x6);
	STACK_CHECK(5, 0x0ed2);
	(void)alu_sub(DGW(0xd548), rDX, 0, 2, 0x30);
	IC(2);
	if (cond(13))
		goto L_0ee3;
	{ (void)alu_sub(rDX, DGW(0xd552), 0, 2, 0x3f); }
	IC(2);
	if (cond(15))
		goto L_0ee3;
	rAX = 0x1;
	IC(2);
	goto L_0ee5;
L_0ee3:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_0ee5:;
	rBP = pop16();
	IC(2);
	return retf();
}

/* ---- 234a (land): the playing field ---- */

/* 234a:0dde: returns 0 (reached in a battle on the default settings) */
int rw_land_0dde(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0dec);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rBP = pop16();
	IC(4);
	return retf();
}

/* ---- 3005 (dlg3005): a dialog with drawing ---- */

/* 3005:0031: the "retreating" question a player's R key asks during a turn */
int rw_dlg3005_0031(void)
{
	enter(0x10);
	STACK_CHECK(3, 0x0040);
	push16(0);
	push16(0);
	push16(0);
	push16(0);
	IC(5);
	CALLF(0x4029, 0x00e2, 0x004d);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x23be));
	push16(DGW(0x23bc));
	push16(0x5);
	push16(0);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(12);
	CALLF(0x4029, 0x2577, 0x0073);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x23c2));
	push16(DGW(0x23c0));
	push16(0x13);
	push16(0);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(10);
	CALLF(0x4029, 0x2577, 0x0093);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x23c6));
	push16(DGW(0x23c4));
	push16(0x21);
	push16(0);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(10);
	CALLF(0x4029, 0x2577, 0x00b3);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(0x3005);
	push16(0x6);
	push16(0x1);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x2252));
	push16(DGW(0x2250));
	push16(0xffff);
	push16(0xffff);
	push16(0x31);
	push16(0);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(15);
	CALLF(0x4029, 0x2a9b, 0x00df);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x0);
	SET_BPW(-0x8, rAX);
	push16(0x3005);
	push16(0x6);
	push16(0);
	push16(0x4029);
	push16(0x17d0);
	push16(DGW(0x2256));
	push16(DGW(0x2254));
	push16(0xffff);
	push16(0xffff);
	push16(0x31);
	rAX = BPW(-0x8);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(-0x4);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0x4c);
	rAX = (uint16_t)alu_add(rAX, 0x14, 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(23);
	CALLF(0x4029, 0x2a9b, 0x0123);
	rSP = (uint16_t)alu_add(rSP, 0x1a, 0, 2, 0x3f);
	SET_BPW(-0x6, rAX);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_BPW(-0xa, rDX);
	SET_BPW(-0xc, rAX);
	les_bx(-0xc);
	SET_ESW(0xc, 0x1);
	push16(0xa);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(12);
	CALLF(0x4029, 0x36db, 0x014b);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	SET_BPW(-0xe, rDX);
	SET_BPW(-0x10, rAX);
	push16(DGW(0xef3a));
	push16(DGW(0xef3e));
	push16(0);
	push16(0);
	push16(BPW(-0xe));
	push16(BPW(-0x10));
	IC(12);
	CALLF(0x4029, 0x019c, 0x0171);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	push16(0);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(5);
	CALLF(0x4029, 0x2c62, 0x0181);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x1);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(5);
	CALLF(0x4029, 0x2c62, 0x0191);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(5);
	CALLF(0x4029, 0x2c62, 0x01a1);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(8);
	CALLF(0x4029, 0x4808, 0x01b6);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	push16(0x1);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(5);
	CALLF(0x4029, 0x045d, 0x01c6);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(4);
	CALLF(0x4029, 0x024c, 0x01d4);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	(void)alu_sub(DGW(0xec4a), 0x0, 0, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_01ee;
	push16(DGW(0x5184));
	push16(DGW(0x5182));
	IC(5);
	CALL_OWN(0x029a, 0x01eb);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_01ee:;
	leave();
	IC(2);
	return retf();
}

/* ---- 32a1 (shields): shields ---- */

/* 32a1:03d4: called when the battle inventory turns on a shield */
int rw_shields_03d4(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(8, 0x03ea);
	{ (void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x3f); }
	IC(2);
	if (cond(12))
		goto L_0402;
	{ (void)alu_sub(rSI, DGW(0xef3c), 0, 2, 0x3f); }
	IC(2);
	if (cond(15))
		goto L_0402;
	{ (void)alu_sub(rDI, DGW(0xef40), 0, 2, 0x3f); }
	IC(2);
	if (cond(12))
		goto L_0402;
	{ (void)alu_sub(rDI, DGW(0xef38), 0, 2, 0x3f); }
	IC(2);
	if (cond(14))
		goto L_0404;
L_0402:;
	IC(1);
	goto L_0451;
L_0404:;
	rAX = DGW(0xec7c);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0xec7e)), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0436;
	les_bx_ds(0xec7c);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), rSI, 0, 2, 0x3f); }
	IC(3);
	if (cond(15))
		goto L_0436;
	les_bx_ds(0xec7c);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0004)); (void)alu_sub(rd16(A), rSI, 0, 2, 0x3f); }
	IC(3);
	if (cond(12))
		goto L_0436;
	les_bx_ds(0xec7c);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); (void)alu_sub(rd16(A), rDI, 0, 2, 0x3f); }
	IC(3);
	if (cond(15))
		goto L_0436;
	les_bx_ds(0xec7c);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0006)); (void)alu_sub(rd16(A), rDI, 0, 2, 0x3f); }
	IC(3);
	if (cond(12))
		goto L_0436;
	IC(1);
	goto L_0451;
L_0436:;
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF_PTR(0xeef8, 0x043c);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_sub(rAX, DGW(0xec80), 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_044f;
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF(0x33d2, 0x1519, 0x044c);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_044f:;
	IC(1);
	goto L_0451;
L_0451:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 32a1:079c: whether an item is a shield, asked by the battle inventory */
int rw_shields_079c(void)
{
	push16(rBP);
	rBP = rSP;
	rDX = BPW(0x6);
	STACK_CHECK(5, 0x07ad);
	(void)alu_sub(DGW(0xd558), rDX, 0, 2, 0x38);
	IC(2);
	if (cond(15))
		goto L_07be;
	{ (void)alu_sub(rDX, DGW(0xd560), 0, 2, 0x3f); }
	IC(2);
	if (cond(15))
		goto L_07be;
	rAX = 0x1;
	IC(2);
	goto L_07c0;
L_07be:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_07c0:;
	rBP = pop16();
	IC(2);
	return retf();
}

/* ---- 3865 (inventory): the inventory screen ---- */

/* 3865:0283: the battle inventory's Enter key */
int rw_inventory_0283(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	STACK_CHECK(6, 0x0293);
	rSI = DGW(0xee28);
	rDI = DGW(0xee2a);
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rBX = ESW(0xe);
	rBX = (uint16_t)alu_sub(0, rBX, 0, 2, 0x0);
	rBX = (uint16_t)alu_sub(rBX, 0x147, 0, 2, 0x0);
	{ (void)alu_sub(rBX, 0xa, 0, 2, 0x9); }
	IC(12);
	if (cond(7))
		goto L_02e9;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	IC(2);
	{ uint16_t t = rd16(LIN(sCS, (uint16_t)(rBX + 0x37f)));
	switch (t) {
	case 0x02cc:
		goto L_02cc;
	case 0x02c6:
		goto L_02c6;
	case 0x02d8:
		goto L_02d8;
	case 0x02e9:
		goto L_02e9;
	case 0x02c0:
		goto L_02c0;
	case 0x02c3:
		goto L_02c3;
	case 0x02d0:
		goto L_02d0;
	case 0x02c9:
		goto L_02c9;
	case 0x02dc:
		goto L_02dc;
	default: break;
	}
	return jump_any(0x3865, t); }
L_02c0:;
	rSI = (uint16_t)alu_dec(rSI, 2, 0x0);
	IC(2);
	goto L_0302;
L_02c3:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
	goto L_0302;
L_02c6:;
	rDI = (uint16_t)alu_dec(rDI, 2, 0x0);
	IC(2);
	goto L_0302;
L_02c9:;
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(2);
	goto L_0302;
L_02cc:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0302;
L_02d0:;
	rAX = DGW(0x6482);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rSI = rAX;
	IC(4);
	goto L_0302;
L_02d8:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(2);
	goto L_0302;
L_02dc:;
	rAX = DGW(0xee2c);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, DGW(0x6482), 2))) { IC(3); BAIL_RW(0x02e1); }
	rDI = rAX;
	IC(6);
	goto L_0302;
L_02e9:;
	rAX = rDI;
	alu_mul1(1, DGW(0x6482), 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rSI, 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(9);
	CALL_OWN(0x07db, 0x02fd);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(2);
	goto L_037a;
L_0302:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x30);
	IC(2);
	if (cond(13))
		goto L_030c;
	rAX = DGW(0x6482);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rSI = rAX;
	IC(3);
L_030c:;
	rAX = DGW(0x6482);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	{ (void)alu_sub(rAX, rSI, 0, 2, 0x30); }
	IC(4);
	if (cond(13))
		goto L_0316;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(1);
L_0316:;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(rDI), 2, 0x30);
	IC(2);
	if (cond(13))
		goto L_0325;
	rAX = DGW(0xee2c);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, DGW(0x6482), 2))) { IC(3); BAIL_RW(0x031f); }
	rDI = rAX;
	IC(5);
L_0325:;
	rAX = DGW(0xee2c);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	if (unlikely(alu_div(1, DGW(0x6482), 2))) { IC(3); BAIL_RW(0x032a); }
	{ (void)alu_sub(rAX, rDI, 0, 2, 0x30); }
	IC(6);
	if (cond(13))
		goto L_0334;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(1);
L_0334:;
	{ (void)alu_sub(rSI, DGW(0xee28), 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_0340;
	{ (void)alu_sub(rDI, DGW(0xee2a), 0, 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_0376;
L_0340:;
	push16(0x1);
	push16(DGW(0xee2a));
	push16(DGW(0xee28));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(7);
	CALL_OWN(0x01c6, 0x0354);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	SET_DGW(0xee28, rSI);
	SET_DGW(0xee2a, rDI);
	push16(0);
	push16(DGW(0xee2a));
	push16(DGW(0xee28));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(10);
	CALL_OWN(0x01c6, 0x0373);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	IC(1);
L_0376:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_037a;
L_037a:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* ---- 3a22 (tank): drawing tanks ---- */

/* 3a22:095c: draws a shield around a tank, through the drawing switch */
int rw_tank_095c(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(8, 0x0972);
	les_bx_ds(0xee56);
	rAX = ESW(0xe);
	IC(2);
	if (unlikely(hal_on) && hal_run(HAL_big_shield_l))
		goto L_097d;
	rAX = (uint16_t)alu_add(rAX, 0xfffb, 0, 2, 0x0);
	IC(1);
L_097d:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_shield_l);
	{ (void)alu_sub(rAX, rSI, 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_09a3;
	les_bx_ds(0xee56);
	rAX = ESW(0xe);
	IC(2);
	if (unlikely(hal_on) && hal_run(HAL_big_shield_r))
		goto L_098c;
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x0);
	IC(1);
L_098c:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_shield_r);
	{ (void)alu_sub(rAX, rSI, 0, 2, 0x3f); }
	IC(2);
	if (cond(14))
		goto L_09a3;
	les_bx_ds(0xee56);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0010)); (void)alu_sub(rd16(A), rDI, 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_09a3;
	push16(rDI);
	push16(rSI);
	IC(3);
	CALLF_PTR(0xee52, 0x09a0);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_09a3:;
	IC(1);
	goto L_09a5;
L_09a5:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* ---- stage 32 ---- */

/* ---- 0110 (crt): Borland C++ runtime: startup, heap, files, strings, printf, maths, the stack check ---- */

/* 0110:1701 */
int rw_crt_1701(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	(void)alu_sub(BPW(0x8), 0x0, 0, 2, 0x3f);
	IC(6);
	if (cond(5))
		goto L_172e;
	IC(1);
	goto L_171e;
L_170e:;
	{ uint32_t A = DSA(0xc060); uint32_t r = alu_dec(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	rBX = DGW(0xc060);
	rCL = (uint8_t)(0x2);
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	rBX = (uint16_t)alu_shift(23, rBX, n, 2, 0x3f); }
	IC(5);
	{ uint32_t a_ = LIN(sDS, (uint16_t)(rBX - 0x8a6)); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x171e); }
L_171e:;
	(void)alu_sub(DGW(0xc060), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5)) {
		LOOP(0x170e);
		goto L_170e;
	}
	IC(3);
	CALL_OWN(0x0146, 0x172a);
	IC(1);
	CALLF_PTR(0xc062, 0x172e);
L_172e:;
	IC(3);
	CALL_OWN(0x01bb, 0x1733);
	IC(3);
	CALL_OWN(0x0159, 0x1738);
	(void)alu_sub(BPW(0x6), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_1755;
	(void)alu_sub(BPW(0x8), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_174c;
	IC(1);
	CALLF_PTR(0xc066, 0x1748);
	IC(1);
	CALLF_PTR(0xc06a, 0x174c);
L_174c:;
	push16(BPW(0x4));
	IC(4);
	CALL_OWN(0x015a, 0x1754);
	rCX = pop16();
	IC(1);
L_1755:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	cpu.ip = pop16(); rSP += 0x6; return 1;
}

/* 0110:175b */
int rw_crt_175b(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	push16(rAX);
	push16(rAX);
	push16(BPW(0x6));
	IC(9);
	CALL_NEAR(0x1701, 0x176a);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 0110:1d6f */
int rw_crt_1d6f(void)
{
	push16(rSI);
	push16(rDI);
	IC(5);
	CALL_OWN(0x2d82, 0x1d76);
	rBX = rAX;
	sES = rDX;
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_sub(rd16(A), 0x1, 0, 2, 0x1); wr16(A, (uint16_t)(r)); }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); uint32_t r = alu_sub(rd16(A), 0x0, cpu.cf, 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	push16(rAX);
	push16(sDS);
	rAX = 0xc294;
	push16(rAX);
	IC(12);
	CALL_OWN(0x640b, 0x1d90);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rDI = pop16();
	rSI = pop16();
	IC(4);
	return retf();
}

/* 0110:222e */
int rw_crt_222e(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x18, 0, 2, 0x0);
	push16(rSI);
	push16(rDI);
	SET_BPW(-0xc, 0x1);
	SET_BPW(-0x10, 0x0);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x8)), 2, 0x8);
	IC(10);
	if (cond(5))
		goto L_224b;
	IC(1);
	goto L_2475;
L_224b:;
	rAX = (uint16_t)((uint16_t)(rBP + 0x0012));
	SET_BPW(-0x2, sSS);
	SET_BPW(-0x4, rAX);
	{ uint32_t A = SSA(rBP + 0x10); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x1), 1, 0x8); }
	IC(5);
	if (cond(4))
		goto L_2276;
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_add(rds16(A), 0x4, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	les_bx(-0x4);
	rDX = ESW(0xfffe);
	rAX = ESW(0xfffc);
	SET_BPW(-0x8, rDX);
	SET_BPW(-0xa, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0x8)), 2, 0x8);
	IC(8);
	if (cond(5))
		goto L_228f;
	IC(1);
	goto L_228a;
L_2276:;
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_add(rds16(A), 0x2, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	les_bx(-0x4);
	rAX = ESW(0xfffe);
	SET_BPW(-0x6, rAX);
	(void)alu_sub(BPW(-0x6), 0x0, 0, 2, 0x8);
	IC(6);
	if (cond(5))
		goto L_228f;
L_228a:;
	SET_BPW(-0xc, 0x0);
	IC(1);
L_228f:;
	{ uint32_t A = SSA(rBP + 0x10); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x10), 1, 0x8); }
	IC(2);
	if (cond(4))
		goto L_22a6;
	les_bx(0x6);
	rDX = ESW(0xfffe);
	rAX = ESW(0xfffc);
	SET_BPW(0xe, rDX);
	SET_BPW(0xc, rAX);
	IC(5);
L_22a6:;
	(void)alu_sub(BPW(-0xc), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_22af;
	IC(1);
	goto L_2419;
L_22af:;
	rAX = BPW(0x10);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) & (uint32_t)(0x1a7), 2, 0x0);
	SET_BPW(-0x14, rAX);
	{ uint32_t A = SSA(rBP - 0x14); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x80), 1, 0x8); }
	IC(5);
	if (cond(4))
		goto L_22c3;
	{ uint32_t A = SSA(rBP - 0x14); uint32_t r = alu_logic((uint32_t)(rds16(A)) & (uint32_t)(0xfeff), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(1);
L_22c3:;
	rBX = BPW(0xa);
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) ^ (uint32_t)(rCX), 2, 0x0);
	rDX = BPW(0xe);
	rAX = BPW(0xc);
	rAX = (uint16_t)alu_sub(rAX, 0x1, 0, 2, 0x1);
	rDX = (uint16_t)alu_sub(rDX, 0x0, cpu.cf, 2, 0x3f);
	IC(7);
	CALL_NEAR(0x1f14, 0x22d7);
	rAX = (uint16_t)alu_add(rAX, BPW(0x6), 0, 2, 0x1);
	rDX = (uint16_t)alu_add(rDX, 0x0, cpu.cf, 2, 0x0);
	rCX = 0xc;
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	rDX = (uint16_t)alu_shift(23, rDX, n, 2, 0x0); }
	rDX = (uint16_t)alu_add(rDX, BPW(0x8), 0, 2, 0x0);
	SET_BPW(-0x16, rDX);
	SET_BPW(-0x18, rAX);
	IC(8);
	goto L_23fb;
L_22ee:;
	rAX = BPW(-0x14);
	SET_BPW(-0x12, rAX);
	rCX = 0x10;
	rBX = 0x247f;
	IC(4);
L_22fa:;
	rAX = (uint16_t)(rd16(LIN(sCS, rBX)));
	{ (void)alu_sub(rAX, BPW(-0x12), 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_230a;
	rBX = (uint16_t)alu_add(rBX, 0x2, 0, 2, 0x3f);
	IC(2);
	if (--rCX != 0) {
		LOOP(0x22fa);
		goto L_22fa;
	}
	IC(1);
	goto L_23e3;
L_230a:;
	IC(1);
	{ uint16_t t = rd16(LIN(sCS, (uint16_t)(rBX + 0x20)));
	return jump_any(0x0110, t); }
L_23e3:;
	IC(3);
	CALL_OWN(0x1563, 0x23e8);
	rAX = BPW(0xa);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x18); uint32_t r = alu_sub(rds16(A), rAX, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	rDX = (uint16_t)alu_sub(rDX, 0x0, cpu.cf, 2, 0x0);
	rCX = 0xc;
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	rDX = (uint16_t)alu_shift(23, rDX, n, 2, 0x0); }
	{ uint32_t A = SSA(rBP - 0x16); uint32_t r = alu_add(rds16(A), rDX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(7);
L_23fb:;
	rAX = BPW(0xe);
	rDX = BPW(0xc);
	{ uint32_t A = SSA(rBP + 0xc); uint32_t r = alu_sub(rds16(A), 0x1, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP + 0xe); uint32_t r = alu_sub(rds16(A), 0x0, cpu.cf, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x9);
	IC(6);
	if (cond(6))
		goto L_2410;
	IC(1);
	LOOP(0x22ee);
	goto L_22ee;
L_2410:;
	IC(1);
	if (cond(5))
		goto L_2419;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(rDX), 2, 0x9);
	IC(2);
	if (cond(6))
		goto L_2419;
	IC(1);
	LOOP(0x22ee);
	goto L_22ee;
L_2419:;
	{ uint32_t A = SSA(rBP + 0x10); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x10), 1, 0x8); }
	IC(2);
	if (cond(4))
		goto L_2424;
	SET_BPW(-0x10, 0x4);
	IC(1);
L_2424:;
	{ uint32_t A = SSA(rBP + 0x10); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x40), 1, 0x8); }
	IC(2);
	if (cond(4))
		goto L_2449;
	{ uint32_t A = SSA(rBP - 0x10); uint32_t r = alu_add(rds16(A), 0x2, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	les_bx(0x6);
	rBX = (uint16_t)alu_sub(rBX, BPW(-0x10), 0, 2, 0x0);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	SET_BPW(-0xe, rAX);
	rAX = BPW(0x8);
	rDX = BPW(-0xe);
	SET_BPW(0x8, rAX);
	SET_BPW(0x6, rDX);
	IC(11);
	goto L_2458;
L_2449:;
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x10), 0, 2, 0x0);
	SET_BPW(0x8, rDX);
	SET_BPW(0x6, rAX);
	IC(5);
L_2458:;
	{ uint32_t A = SSA(rBP + 0x10); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x8), 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_246d;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALL_OWN(0x164f, 0x2469);
	rCX = pop16();
	rCX = pop16();
	IC(3);
	goto L_2475;
L_246d:;
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	IC(3);
	goto L_2479;
L_2475:;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
L_2479:;
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(5);
	return retf();
}

/* 0110:231d */
int rw_crt_231d(void)
{
	goto L_231d;
L_22ee:;
	rAX = BPW(-0x14);
	SET_BPW(-0x12, rAX);
	rCX = 0x10;
	rBX = 0x247f;
	IC(4);
L_22fa:;
	rAX = (uint16_t)(rd16(LIN(sCS, rBX)));
	{ (void)alu_sub(rAX, BPW(-0x12), 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_230a;
	rBX = (uint16_t)alu_add(rBX, 0x2, 0, 2, 0x3f);
	IC(2);
	if (--rCX != 0) {
		LOOP(0x22fa);
		goto L_22fa;
	}
	IC(1);
	goto L_23e3;
L_230a:;
	IC(1);
	{ uint16_t t = rd16(LIN(sCS, (uint16_t)(rBX + 0x20)));
	return jump_any(0x0110, t); }
L_231d:;
	rAX = 0x2;
	push16(rAX);
	push16(BPW(-0x16));
	push16(BPW(-0x18));
	IC(5);
	{ uint32_t a_ = SSA(rBP - 0xa); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x232a); }
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(2);
	goto L_23e8;
L_23e3:;
	IC(3);
	CALL_OWN(0x1563, 0x23e8);
L_23e8:;
	rAX = BPW(0xa);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x18); uint32_t r = alu_sub(rds16(A), rAX, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	rDX = (uint16_t)alu_sub(rDX, 0x0, cpu.cf, 2, 0x0);
	rCX = 0xc;
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	rDX = (uint16_t)alu_shift(23, rDX, n, 2, 0x0); }
	{ uint32_t A = SSA(rBP - 0x16); uint32_t r = alu_add(rds16(A), rDX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = BPW(0xe);
	rDX = BPW(0xc);
	{ uint32_t A = SSA(rBP + 0xc); uint32_t r = alu_sub(rds16(A), 0x1, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP + 0xe); uint32_t r = alu_sub(rds16(A), 0x0, cpu.cf, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x9);
	IC(13);
	if (cond(6))
		goto L_2410;
	IC(1);
	LOOP(0x22ee);
	goto L_22ee;
L_2410:;
	IC(1);
	if (cond(5))
		goto L_2419;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(rDX), 2, 0x9);
	IC(2);
	if (cond(6))
		goto L_2419;
	IC(1);
	LOOP(0x22ee);
	goto L_22ee;
L_2419:;
	{ uint32_t A = SSA(rBP + 0x10); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x10), 1, 0x8); }
	IC(2);
	if (cond(4))
		goto L_2424;
	SET_BPW(-0x10, 0x4);
	IC(1);
L_2424:;
	{ uint32_t A = SSA(rBP + 0x10); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x40), 1, 0x8); }
	IC(2);
	if (cond(4))
		goto L_2449;
	{ uint32_t A = SSA(rBP - 0x10); uint32_t r = alu_add(rds16(A), 0x2, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	les_bx(0x6);
	rBX = (uint16_t)alu_sub(rBX, BPW(-0x10), 0, 2, 0x0);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	SET_BPW(-0xe, rAX);
	rAX = BPW(0x8);
	rDX = BPW(-0xe);
	SET_BPW(0x8, rAX);
	SET_BPW(0x6, rDX);
	IC(11);
	goto L_2458;
L_2449:;
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x10), 0, 2, 0x0);
	SET_BPW(0x8, rDX);
	SET_BPW(0x6, rAX);
	IC(5);
L_2458:;
	{ uint32_t A = SSA(rBP + 0x10); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x8), 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_246d;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALL_OWN(0x164f, 0x2469);
	rCX = pop16();
	rCX = pop16();
	IC(3);
	goto L_2475;
L_246d:;
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	IC(3);
	goto L_2479;
L_2475:;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
L_2479:;
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(5);
	return retf();
}

/* 0110:2cfb */
int rw_crt_2cfb(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x2, 0, 2, 0x0);
	push16(rSI);
	push16(rDI);
	SET_BPW(-0x2, 0x2);
	IC(7);
	goto L_2d16;
L_2d0a:;
	push16(BPW(-0x2));
	IC(4);
	CALL_OWN(0x3ff4, 0x2d12);
	rCX = pop16();
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(2);
L_2d16:;
	rAX = BPW(-0x2);
	{ (void)alu_sub(rAX, DGW(0xc1fe), 0, 2, 0x3f); }
	IC(3);
	if (cond(2)) {
		LOOP(0x2d0a);
		goto L_2d0a;
	}
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(5);
	return retf();
}

/* 0110:5fef */
int rw_crt_5fef(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x6, 0, 2, 0x0);
	push16(rSI);
	push16(rDI);
	SET_BPW(-0x6, 0x0);
	SET_BPW(-0x2, sDS);
	SET_BPW(-0x4, 0xc06e);
	IC(9);
	goto L_6022;
L_6006:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x3), 1, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_601b;
	push16(BPW(-0x2));
	push16(rBX);
	IC(5);
	CALL_OWN(0x40d0, 0x6019);
	rCX = pop16();
	rCX = pop16();
	IC(2);
L_601b:;
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_add(rds16(A), 0x14, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x6); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(2);
L_6022:;
	rAX = BPW(-0x6);
	{ (void)alu_sub(rAX, DGW(0xc1fe), 0, 2, 0x3f); }
	IC(3);
	if (cond(2)) {
		LOOP(0x6006);
		goto L_6006;
	}
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(5);
	return retf();
}

/* 0110:6031 */
int rw_crt_6031(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x6, 0, 2, 0x0);
	push16(rSI);
	push16(rDI);
	SET_BPW(-0x6, 0x4);
	SET_BPW(-0x2, sDS);
	SET_BPW(-0x4, 0xc06e);
	IC(9);
	goto L_6064;
L_6048:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x3), 1, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_605d;
	push16(BPW(-0x2));
	push16(rBX);
	IC(5);
	CALL_OWN(0x4190, 0x605b);
	rCX = pop16();
	rCX = pop16();
	IC(2);
L_605d:;
	{ uint32_t A = SSA(rBP - 0x6); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_add(rds16(A), 0x14, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(2);
L_6064:;
	(void)alu_sub(BPW(-0x6), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5)) {
		LOOP(0x6048);
		goto L_6048;
	}
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(5);
	return retf();
}

/* 0110:640b */
int rw_crt_640b(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	IC(7);
	CALL_OWN(0x2d82, 0x6415);
	rBX = rAX;
	sES = rDX;
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_sub(rd16(A), 0x1, 0, 2, 0x1); wr16(A, (uint16_t)(r)); }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); uint32_t r = alu_sub(rd16(A), 0x0, cpu.cf, 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x8)), 2, 0x3f);
	IC(7);
	if (cond(4))
		goto L_6465;
	IC(3);
	CALL_OWN(0x2d82, 0x642f);
	rBX = rAX;
	sES = rDX;
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_add(rd16(A), 0x1, 0, 2, 0x1); wr16(A, (uint16_t)(r)); }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); uint32_t r = alu_add(rd16(A), 0x0, cpu.cf, 2, 0x3f); wr16(A, (uint16_t)(r)); }
	rAX = 0x3;
	push16(rAX);
	les_bx(0x6);
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	IC(10);
	CALLF(0x4f83, 0x0305, 0x644f);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	{ uint32_t A = SSA(rBP + 0xa); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x1), 1, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_6465;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(5);
	CALL_OWN(0x1639, 0x6463);
	rCX = pop16();
	rCX = pop16();
	IC(2);
L_6465:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* ---- 0ecc (lists): ? lists for the shop and inventory screens ("$%ld/%d", "%s:") ---- */

/* 0ecc:2caa */
int rw_lists_2caa(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x2cb8);
	push16(0x2);
	push16(sDS);
	push16(0xcc7a);
	IC(4);
	CALLF(0x0c07, 0x00e3, 0x2cc3);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sDS);
	push16(0xcc76);
	IC(5);
	CALLF(0x0c07, 0x00e3, 0x2cd1);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* ---- 1254 (comments): source file comments.cpp: what tanks say (talk1.cfg, talk2.cfg) ---- */

/* 1254:004d */
int rw_comments_004d(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0xa);
	STACK_CHECK(7, 0x0060);
	{ uint32_t A = LIN(sSS, 0x0010); uint32_t r = alu_sub(rds16(A), 0x1, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = LIN(sSS, 0x0012); uint32_t r = alu_sub(rds16(A), 0x0, cpu.cf, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x8)), 2, 0x3f);
	IC(5);
	if (cond(4))
		goto L_00c5;
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	IC(2);
	goto L_0096;
L_0078:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = rDI;
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	push16(ESW(0x2));
	push16((uint16_t)(rd16(LIN(sES, rBX))));
	IC(8);
	CALLF(0x0110, 0x1639, 0x0092);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	IC(2);
L_0096:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), rDI, 0, 2, 0x3f); }
	IC(3);
	if (cond(15)) {
		LOOP(0x0078);
		goto L_0078;
	}
	les_bx(0x6);
	push16(ESW(0x4));
	push16(ESW(0x2));
	IC(4);
	CALLF(0x0110, 0x1639, 0x00ae);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	{ (void)alu_logic((uint32_t)(rSI) & (uint32_t)(0x1), 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_00c5;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x0110, 0x1639, 0x00c2);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_00c5:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 1254:06a5 */
int rw_comments_06a5(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x06b3);
	push16(0x2);
	push16(sDS);
	push16(0xcc94);
	IC(5);
	CALL_OWN(0x004d, 0x06bd);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sDS);
	push16(0xcc8e);
	IC(6);
	CALL_OWN(0x004d, 0x06ca);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* ---- 18b8 (extras): source file extras.cpp: the extra items and their dialog ---- */

/* 18b8:067f */
int rw_extras_067f(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x068e);
	rAX = DGW(0xce42);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	les_bx_ds(0x5182);
	{ (void)alu_sub(rAX, ESW(0x2a), 0, 2, 0x3f); }
	IC(9);
	if (cond(4))
		goto L_06b3;
	push16(0x1);
	IC(4);
	CALL_OWN(0x0e45, 0x06b2);
	rCX = pop16();
	IC(1);
L_06b3:;
	rAX = DGW(0xce3c);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(sES);
	{ uint32_t A = DSA(0x5182); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rAX = (uint16_t)(rd16(LIN(sES, (uint16_t)(rSI + 0x009a))));
	rAX = (uint16_t)alu_sub(rAX, DGW(0xd548), 0, 2, 0x0);
	sES = pop16();
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x000e)); (void)alu_sub(rd16(A), rAX, 0, 2, 0x8); }
	IC(12);
	if (cond(4))
		goto L_06ff;
	rAX = DGW(0xce3c);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	rAX = (uint16_t)alu_add(rAX, DGW(0xd548), 0, 2, 0x3f);
	push16(rAX);
	push16(DGW(0x5184));
	push16(DGW(0x5182));
	IC(11);
	CALLF(0x2b26, 0x14e9, 0x06fc);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_06ff:;
	rAX = DGW(0xce3e);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	les_bx_ds(0xe1de);
	{ (void)alu_sub(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x8); }
	IC(9);
	if (cond(4))
		goto L_0767;
	rAX = DGW(0xce3e);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = ESW(0xe);
	rAX = (uint16_t)alu_shift(23, rAX, 4, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x616c, 0, 2, 0x0);
	SET_DGW(0xe1e0, sDS);
	SET_DGW(0xe1de, rAX);
	(void)alu_sub(DGW(0x5108), 0x0, 0, 2, 0x3f);
	IC(12);
	if (cond(5))
		goto L_0759;
	(void)alu_sub(DGW(0x5142), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0759;
	push16(DGW(0x5184));
	push16(DGW(0x5182));
	IC(3);
	CALLF(0x3823, 0x0000, 0x0756);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_0759:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x4029, 0x37bc, 0x0764);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_0767:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_076b;
L_076b:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* 18b8:076e */
int rw_extras_076e(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	STACK_CHECK(5, 0x077d);
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rBX = ESW(0xe);
	rBX = (uint16_t)alu_dec(rBX, 2, 0x0);
	{ (void)alu_sub(rBX, 0x3, 0, 2, 0x9); }
	IC(9);
	if (cond(6))
		goto L_0799;
	IC(1);
	goto L_0921;
L_0799:;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	IC(2);
	{ uint16_t t = rd16(LIN(sCS, (uint16_t)(rBX + 0x928)));
	switch (t) {
	case 0x07a0:
		goto L_07a0;
	case 0x07a9:
		goto L_07a9;
	case 0x08f8:
		goto L_08f8;
	case 0x07c0:
		goto L_07c0;
	default: break;
	}
	return jump_any(0x18b8, t); }
L_07a0:;
	push16(0x1);
	IC(4);
	CALL_OWN(0x13dd, 0x07a7);
	IC(1);
	goto L_07bc;
L_07a9:;
	push16(0x14);
	push16(0x64);
	IC(3);
	CALLF(0x4681, 0x0007, 0x07b2);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(0x1);
	IC(5);
	CALL_OWN(0x11d5, 0x07bc);
L_07bc:;
	rCX = pop16();
	IC(2);
	goto L_0921;
L_07c0:;
	IC(2);
	CALL_OWN(0x004f, 0x07c4);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_07cb;
	IC(1);
	goto L_08f6;
L_07cb:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(DGW(0xe1e0));
	push16(DGW(0xe1de));
	push16(DGW(0x5184));
	push16(DGW(0x5182));
	IC(7);
	CALLF(0x32a1, 0x0455, 0x07e6);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	push16(DGW(0xef28));
	les_bx_ds(0xce4c);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_add(rAX, 0x48, 0, 2, 0x0);
	push16(rAX);
	les_bx_ds(0xce4c);
	rAX = ESW(0x4);
	rAX = (uint16_t)alu_add(rAX, 0xfffb, 0, 2, 0x0);
	push16(rAX);
	les_bx_ds(0xce4c);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_add(rAX, 0x3e, 0, 2, 0x0);
	push16(rAX);
	les_bx_ds(0xce4c);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x3f);
	push16(rAX);
	IC(19);
	CALLF_PTR(0xef14, 0x0820);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x3f);
	IC(4);
	CALL_OWN(0x0eb7, 0x0828);
	les_bx_ds(0xe1de);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x000e)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(13))
		goto L_0836;
	IC(1);
	goto L_08e8;
L_0836:;
	les_bx_ds(0x5182);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x00b2)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(sES);
	{ uint32_t A = DSA(0xe1de); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rAX = (uint16_t)(rd16(LIN(sES, (uint16_t)(rSI + 0x000e))));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	sES = pop16();
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(10);
	if (cond(14))
		goto L_0856;
	IC(1);
	goto L_08e8;
L_0856:;
	les_bx(0x6);
	rAX = ESW(0x2);
	rDX = DGW(0xce3e);
	rDX = (uint16_t)alu_shift(23, rDX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rDX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)alu_add(rAX, ESW(0x4e), 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xfff9, 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xce3e);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001e)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	push16(rAX);
	rAX = DGW(0xce3e);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x001e)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	push16(sES);
	{ uint32_t A = DSA(0xe1de); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rAX = (uint16_t)(rd16(LIN(sES, rSI)));
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	sES = pop16();
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	les_bx(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x3f);
	push16(rAX);
	IC(38);
	CALLF(0x4029, 0x3fb1, 0x08c2);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rAX = DGW(0xce3e);
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0xe, 0x0);
	rDX = DGW(0x61ce);
	rAX = DGW(0x61cc);
	SET_DGW(0xe1e0, rDX);
	SET_DGW(0xe1de, rAX);
	IC(11);
L_08e8:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x4029, 0x37bc, 0x08f3);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_08f6:;
	IC(1);
	goto L_0921;
L_08f8:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x4029, 0x033b, 0x0903);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	CALLF(0x3a22, 0x0465, 0x090b);
	SET_DGW(0x1c16, 0x0);
	SET_DGW(0x1c18, 0x0);
	IC(3);
	CALLF(0x2777, 0x0004, 0x091c);
	rAX = 0x2;
	IC(2);
	goto L_0925;
L_0921:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_0925;
L_0925:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* ---- 1e1b (firewall): the game's error trap ("### FIREWALL", scorch.dbg) ---- */

/* 1e1b:005f */
int rw_firewall_005f(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x006d);
	rAX = DGW(0x1d76);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(DGW(0x1d78)), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0086;
	push16(DGW(0x1d78));
	push16(DGW(0x1d76));
	IC(3);
	CALLF(0x0110, 0x40d0, 0x0083);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_0086:;
	(void)alu_sub(DGW(0x1d7a), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_00d6;
	push16(sDS);
	push16(0x1d8b);
	push16(sDS);
	push16(0xc096);
	IC(5);
	CALLF(0x0110, 0x45db, 0x009a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	(void)alu_sub(DGW(0x1d7a), 0x1, 0, 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_00ab;
	rDX = sDS;
	rAX = 0x1dd2;
	IC(3);
	goto L_00b0;
L_00ab:;
	rDX = sDS;
	rAX = 0x1dd7;
	IC(2);
L_00b0:;
	push16(rDX);
	push16(rAX);
	push16(DGW(0x1d7a));
	push16(sDS);
	push16(0x1db5);
	push16(sDS);
	push16(0xc096);
	IC(8);
	CALLF(0x0110, 0x45db, 0x00c3);
	rSP = (uint16_t)alu_add(rSP, 0xe, 0, 2, 0x3f);
	push16(sDS);
	push16(0x1dde);
	push16(sDS);
	push16(0xc096);
	IC(6);
	CALLF(0x0110, 0x45db, 0x00d3);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(1);
L_00d6:;
	rBP = pop16();
	IC(2);
	return retf();
}

/* ---- 234a (land): ? the playing field: the ground (rolling hills, columns), sky colours, the frame, the wind indicator ---- */

/* 234a:0cca */
int rw_land_0cca(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0cd8);
	push16(0x2);
	push16(sDS);
	push16(0xd4ce);
	IC(4);
	CALLF(0x2d54, 0x061e, 0x0ce3);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* ---- 24b1 (main): start-up and the main loop: title, "<<Press any key>>", the copyright ---- */

/* 24b1:133b */
int rw_main_133b(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x1349);
	push16(0x3b5c);
	push16(0x9e2);
	push16(0x5);
	push16(0);
	push16(0xa);
	push16(0x16);
	push16(sDS);
	push16(0xe1ec);
	IC(9);
	CALLF(0x0110, 0x222e, 0x1360);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(0x2b26);
	push16(0xa3);
	push16(0x5);
	push16(0);
	push16(0xa);
	push16(0xca);
	push16(sDS);
	push16(0xd568);
	IC(10);
	CALLF(0x0110, 0x222e, 0x137b);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* ---- 3b5c (team): source file team.cpp: teams ---- */

/* 3b5c:09e2 */
int rw_team_09e2(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	rSI = BPW(0xa);
	STACK_CHECK(6, 0x09f4);
	{ uint32_t A = LIN(sSS, 0x0010); uint32_t r = alu_sub(rds16(A), 0x1, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = LIN(sSS, 0x0012); uint32_t r = alu_sub(rds16(A), 0x0, cpu.cf, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x8)), 2, 0x3f);
	IC(5);
	if (cond(4))
		goto L_0a6b;
	les_bx(0x6);
	push16(ESW(0x8));
	push16(ESW(0x6));
	IC(4);
	CALLF(0x0110, 0x164f, 0x0a18);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	push16(0x2);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0x12, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x00e3, 0x0a2c);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(0x2);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0xe, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x00e3, 0x0a40);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	push16(0x2);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x00e3, 0x0a54);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	{ (void)alu_logic((uint32_t)(rSI) & (uint32_t)(0x1), 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_0a6b;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x0110, 0x1639, 0x0a68);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(1);
L_0a6b:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* ---- 3c69 (timer): the timer handler (INT 8) and its tick count ---- */

/* 3c69:0049 */
int rw_timer_0049(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x0057);
	push16(0);
	IC(4);
	CALL_OWN(0x0063, 0x005e);
	rCX = pop16();
	rBP = pop16();
	IC(3);
	return retf();
}

/* ---- 4029 (dialogs): the dialog and menu system ("Bad arg to MenuSlider") ---- */

/* 4029:4c20 */
int rw_dlg_4c20(void)
{
	enter(0x8);
	push16(rSI);
	push16(rDI);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x000c)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(6);
	if (cond(4))
		goto L_4c33;
	IC(1);
	goto L_4d66;
L_4c33:;
	push16(DGW(0xef26));
	IC(2);
	CALLF(0x3fb1, 0x028f, 0x4c3c);
	rCX = pop16();
	les_bx(0x6);
	rSI = (uint16_t)(rd16(LIN(sES, rBX)));
	les_bx(0x6);
	rDI = ESW(0x2);
	les_bx(0x6);
	rAX = ESW(0x4);
	les_bx(0x6);
	rAX = (uint16_t)alu_sub(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	SET_BPW(-0x6, rAX);
	les_bx(0x6);
	rAX = ESW(0x6);
	les_bx(0x6);
	rAX = (uint16_t)alu_sub(rAX, ESW(0x2), 0, 2, 0x3f);
	SET_BPW(-0x8, rAX);
	IC(16);
	CALLF(0x45f7, 0x01c5, 0x4c70);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(4);
	CALL_OWN(0x033b, 0x4c7a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, BPW(-0x8), 0, 2, 0x0);
	push16(rAX);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, BPW(-0x6), 0, 2, 0x3f);
	push16(rAX);
	push16(rDI);
	push16(rSI);
	IC(11);
	CALL_OWN(0x4a99, 0x4c8f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_4d08;
L_4c94:;
	IC(1);
	CALLF(0x45f7, 0x03f9, 0x4c99);
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x30);
	IC(2);
	if (cond(13))
		goto L_4ca4;
	SET_BPW(-0x2, 0x0);
	IC(1);
L_4ca4:;
	(void)alu_sub(BPW(-0x4), 0x0, 0, 2, 0x30);
	IC(2);
	if (cond(13))
		goto L_4caf;
	SET_BPW(-0x4, 0x0);
	IC(1);
L_4caf:;
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x6), 0, 2, 0x0);
	IC(2);
	if (unlikely(hal_on) && hal_run(HAL_big_scr3))
		goto L_4cb9;
	{ (void)alu_sub(rAX, DGW(0xef3e), 0, 2, 0x38); }
	IC(1);
L_4cb9:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_scr3);
	IC(1);
	if (cond(14))
		goto L_4cc4;
	if (unlikely(hal_on) && hal_run(HAL_big_scr4))
		goto L_4cbe;
	rAX = DGW(0xef3e);
	IC(1);
L_4cbe:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_scr4);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x6), 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	IC(2);
L_4cc4:;
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x8), 0, 2, 0x0);
	IC(2);
	if (unlikely(hal_on) && hal_run(HAL_big_scr5))
		goto L_4cce;
	{ (void)alu_sub(rAX, DGW(0xef3a), 0, 2, 0x38); }
	IC(1);
L_4cce:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_scr5);
	IC(1);
	if (cond(14))
		goto L_4cd9;
	if (unlikely(hal_on) && hal_run(HAL_big_scr6))
		goto L_4cd3;
	rAX = DGW(0xef3a);
	IC(1);
L_4cd3:;
	if (unlikely(hal_checking))
		hal_check_done(HAL_big_scr6);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x8), 0, 2, 0x0);
	SET_BPW(-0x4, rAX);
	IC(2);
L_4cd9:;
	(void)alu_sub(BPW(-0x2), rSI, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_4ce3;
	(void)alu_sub(BPW(-0x4), rDI, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_4d08;
L_4ce3:;
	IC(2);
	CALL_OWN(0x4bdb, 0x4ce7);
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x8), 0, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x6), 0, 2, 0x3f);
	push16(rAX);
	push16(BPW(-0x4));
	push16(BPW(-0x2));
	IC(10);
	CALL_OWN(0x4a99, 0x4cff);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rSI = BPW(-0x2);
	rDI = BPW(-0x4);
	IC(3);
L_4d08:;
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffe));
	push16(rAX);
	IC(7);
	CALLF(0x45f7, 0x0533, 0x4d17);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_4d21;
	IC(1);
	LOOP(0x4c94);
	goto L_4c94;
L_4d21:;
	IC(2);
	CALL_OWN(0x4bdb, 0x4d25);
	les_bx(0x6);
	wr16(LIN(sES, rBX), rSI);
	les_bx(0x6);
	SET_ESW(0x2, rDI);
	les_bx(0x6);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, BPW(-0x6), 0, 2, 0x0);
	SET_ESW(0x4, rAX);
	les_bx(0x6);
	rAX = rDI;
	rAX = (uint16_t)alu_add(rAX, BPW(-0x8), 0, 2, 0x3f);
	SET_ESW(0x6, rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(16);
	CALL_OWN(0x17da, 0x4d54);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_4d59;
L_4d59:;
	IC(1);
	CALLF_PTR(0x6ff6, 0x4d5d);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(5)) {
		LOOP(0x4d59);
		goto L_4d59;
	}
	IC(1);
	CALLF(0x45f7, 0x0147, 0x4d66);
L_4d66:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* ---- 4f83 (overlay): ? runtime helpers with malloc and free ---- */

/* 4f83:06a8 */
int rw_overlay_06a8(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x1e, 0, 2, 0x3f);
	push16(rSI);
	push16(rDI);
	rAX = 0x110;
	rBX = 0xa526;
	IC(8);
	CALLF(0x0110, 0x2d8e, 0x06bb);
	IC(1);
	CALLF(0x0110, 0x2d82, 0x06c0);
	rBX = rAX;
	sES = rDX;
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_sub(rd16(A), 0x1, 0, 2, 0x1); wr16(A, (uint16_t)(r)); }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); uint32_t r = alu_sub(rd16(A), 0x0, cpu.cf, 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x8)), 2, 0x3f);
	IC(7);
	if (cond(4))
		goto L_06fa;
	les_bx(0x6);
	push16(ESW(0x4));
	push16(ESW(0x2));
	IC(4);
	CALLF(0x0110, 0x3236, 0x06e5);
	rCX = pop16();
	rCX = pop16();
	{ uint32_t A = SSA(rBP + 0xa); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x1), 1, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_06fa;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALLF(0x0110, 0x1639, 0x06f8);
	rCX = pop16();
	rCX = pop16();
	IC(2);
L_06fa:;
	push16(BPW(-0x1e));
	IC(2);
	CALLF(0x0110, 0x2dfd, 0x0702);
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(5);
	return retf();
}

/* ---- 3e7e (gfx_text): the 360-wide unchained VGA mode (0x5A bytes to a row) ---- */

/* 3e7e:013e: saves a box of the 360x480 picture to a buffer (the mode's getimage) */
int rw_gfx_text_013e(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	push16(sDS);
	rAX = 0xa000;
	sDS = rAX;
	rAX = BPW(0x10);
	sES = rAX;
	rAX = BPW(0xe);
	rDI = rAX;
	rAX = 0x5a;
	rCX = BPW(0x8);
	alu_mul1(0, rCX, 2, 0x0);
	rCX = (uint16_t)alu_sub(rCX, BPW(0xc), 0, 2, 0x1);
	IC(16);
	if (cond(3))
		goto L_0162;
	rCX = (uint16_t)alu_sub(0, rCX, 0, 2, 0x0);
	IC(1);
L_0162:;
	rCX = (uint16_t)alu_inc(rCX, 2, 0x0);
	rBX = rCX;
	rSI = BPW(0x6);
	rSI = (uint16_t)alu_shift(24, rSI, 1, 2, 0x0);
	rSI = (uint16_t)alu_shift(24, rSI, 1, 2, 0x0);
	rSI = (uint16_t)alu_add(rSI, rAX, 0, 2, 0x0);
	rCX = BPW(0xa);
	rCX = (uint16_t)alu_sub(rCX, BPW(0x6), 0, 2, 0x1);
	IC(9);
	if (cond(3))
		goto L_0178;
	rCX = (uint16_t)alu_sub(0, rCX, 0, 2, 0x0);
	IC(1);
L_0178:;
	rCX = (uint16_t)alu_inc(rCX, 2, 0x0);
	rAX = rCX;
	str_stos(2, 0x0);
	rAX = rBX;
	str_stos(2, 0x0);
	rAH = (uint8_t)(rds8(SSA(rBP + 0x6)));
	{ uint32_t r = alu_logic((uint32_t)(rAH) & (uint32_t)(0x3), 1, 0x0); rAH = (uint8_t)(r); }
	rDX = 0x3ce;
	rAL = (uint8_t)(0x4);
	cpu.df = 0;
	IC(10);
L_018b:;
	port_out(rDX, rAX, 2);
	push16(rCX);
	push16(rSI);
	rCX = rBX;
	IC(4);
L_0190:;
	str_movs(1, 3, 0x0);
	rSI = (uint16_t)alu_add(rSI, 0x59, 0, 2, 0x0);
	IC(3);
	if (--rCX != 0) {
		LOOP(0x0190);
		goto L_0190;
	}
	rSI = pop16();
	rCX = pop16();
	{ uint32_t r = alu_inc(rAH, 1, 0x0); rAH = (uint8_t)(r); }
	{ (void)alu_logic((uint32_t)(rAH) & (uint32_t)(0x4), 1, 0x3f); }
	IC(5);
	if (cond(4))
		goto L_01a2;
	rAH = (uint8_t)(0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x3e);
	IC(2);
L_01a2:;
	IC(1);
	if (--rCX != 0) {
		LOOP(0x018b);
		goto L_018b;
	}
	sDS = pop16();
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(5);
	return retf();
}

/* 3e7e:01a9: puts a saved box back (the mode's putimage) */
int rw_gfx_text_01a9(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	push16(sDS);
	rAX = 0xa000;
	sES = rAX;
	rAX = BPW(0xc);
	sDS = rAX;
	rAX = BPW(0xa);
	rSI = rAX;
	str_lods(2, 3, 0x0);
	rCX = rAX;
	str_lods(2, 3, 0x0);
	rBX = rAX;
	push16(rCX);
	rAX = 0x5a;
	rCX = BPW(0x8);
	alu_mul1(0, rCX, 2, 0x0);
	rDI = BPW(0x6);
	rDI = (uint16_t)alu_shift(24, rDI, 1, 2, 0x0);
	rDI = (uint16_t)alu_shift(24, rDI, 1, 2, 0x0);
	rDI = (uint16_t)alu_add(rDI, rAX, 0, 2, 0x0);
	rCL = (uint8_t)(rds8(SSA(rBP + 0x6)));
	{ uint32_t r = alu_logic((uint32_t)(rCL) & (uint32_t)(0x3), 1, 0x0); rCL = (uint8_t)(r); }
	rAH = (uint8_t)(0x1);
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	{ uint32_t r = alu_shift(23, rAH, n, 1, 0x0); rAH = (uint8_t)(r); } }
	rCX = pop16();
	rDX = 0x3c4;
	rAL = (uint8_t)(0x2);
	cpu.df = 0;
	IC(31);
L_01e7:;
	port_out(rDX, rAX, 2);
	push16(rCX);
	push16(rDI);
	rCX = rBX;
	IC(4);
L_01ec:;
	str_movs(1, 3, 0x0);
	rDI = (uint16_t)alu_add(rDI, 0x59, 0, 2, 0x0);
	IC(3);
	if (--rCX != 0) {
		LOOP(0x01ec);
		goto L_01ec;
	}
	rDI = pop16();
	rCX = pop16();
	{ uint32_t r = alu_shift(23, rAH, 1, 1, 0x0); rAH = (uint8_t)(r); }
	{ (void)alu_logic((uint32_t)(rAH) & (uint32_t)(0x10), 1, 0x3f); }
	IC(5);
	if (cond(4))
		goto L_01fe;
	rAH = (uint8_t)(0x1);
	rDI = (uint16_t)alu_inc(rDI, 2, 0x3e);
	IC(2);
L_01fe:;
	IC(1);
	if (--rCX != 0) {
		LOOP(0x01e7);
		goto L_01e7;
	}
	sDS = pop16();
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(5);
	return retf();
}

/* ---- stage 33 ---- */

/* 1b5a:1a3b (round): draws the shot in flight when the bomb icon is Small (BOMB_ICON=Small) */
int rw_round_1a3b(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rSI = BPW(0x6);
	rDI = BPW(0x8);
	STACK_CHECK(8, 0x1a51);
	(void)alu_sub(BPW(0xa), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_1a5a;
	IC(1);
	goto L_1b17;
L_1a5a:;
	{ (void)alu_sub(rDI, DGW(0xef40), 0, 2, 0x30); }
	IC(2);
	if (cond(12))
		goto L_1a7f;
	{ (void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x30); }
	IC(2);
	if (cond(12))
		goto L_1a7f;
	{ (void)alu_sub(rSI, DGW(0xef3c), 0, 2, 0x38); }
	IC(2);
	if (cond(15))
		goto L_1a7f;
	(void)alu_sub(DGW(0x514e), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_1a7f;
	push16(0xff);
	push16(rDI);
	push16(rSI);
	IC(4);
	CALLF_PTR(0xeef4, 0x1a7c);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_1a7f:;
	rAX = DGW(0xe4da);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0048)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(6);
	if (cond(4))
		goto L_1ad6;
	(void)alu_sub(DGW(0xe4ec), 0x78, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_1ab7;
	rBX = DGW(0xe4da);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe412)))));
	rBX = DGW(0xe4da);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe34a)))));
	IC(7);
	CALLF(0x33d2, 0x1519, 0x1ab2);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(2);
	goto L_1ad6;
L_1ab7:;
	push16(DGW(0xe4ec));
	rBX = DGW(0xe4da);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe412)))));
	rBX = DGW(0xe4da);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe34a)))));
	IC(8);
	CALLF_PTR(0xeef4, 0x1ad3);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_1ad6:;
	{ (void)alu_sub(rDI, DGW(0xef40), 0, 2, 0x30); }
	IC(2);
	if (cond(12))
		goto L_1b03;
	{ (void)alu_sub(rSI, DGW(0xef42), 0, 2, 0x30); }
	IC(2);
	if (cond(12))
		goto L_1b03;
	{ (void)alu_sub(rSI, DGW(0xef3c), 0, 2, 0x38); }
	IC(2);
	if (cond(15))
		goto L_1b03;
	(void)alu_sub(DGW(0x514e), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_1b03;
	rAX = DGW(0xe4da);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	SET_ESW(0x48, 0x1);
	IC(6);
	goto L_1b15;
L_1b03:;
	rAX = DGW(0xe4da);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	SET_ESW(0x48, 0x0);
	IC(5);
L_1b15:;
	IC(1);
	goto L_1b6e;
L_1b17:;
	rAX = DGW(0xe4da);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0048)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(6);
	if (cond(4))
		goto L_1b6e;
	(void)alu_sub(DGW(0xe4ec), 0x78, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_1b4f;
	rBX = DGW(0xe4da);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe412)))));
	rBX = DGW(0xe4da);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe34a)))));
	IC(7);
	CALLF(0x33d2, 0x1519, 0x1b4a);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	goto L_1b6e;
L_1b4f:;
	push16(DGW(0xe4ec));
	rBX = DGW(0xe4da);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe412)))));
	rBX = DGW(0xe4da);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	push16((uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xe34a)))));
	IC(8);
	CALLF_PTR(0xeef4, 0x1b6b);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	IC(1);
L_1b6e:;
	IC(1);
	goto L_1b70;
L_1b70:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 1f60:099c (physics): moves a shot with Vert Guidance (the callback the round sets for it) */
int rw_physics_099c(void)
{
	enter(0x32);
	push16(rSI);
	STACK_CHECK(4, 0x09ac);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	rAX = DGW(0xe4da);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x14)));
	x87_fst_m64(SSA(rBP - 0x10), 1);
	rAX = DGW(0xe4da);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x1c)));
	x87_fst_m64(SSA(rBP - 0x18), 1);
	rAX = DGW(0xe4da);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = ESW(0x44);
	SET_BPW(-0x32, rAX);
	x87_fild_m16(SSA(rBP - 0x32));
	x87_op_m64(X87_SUB, SSA(rBP - 0x10));
	x87_fst_m64(SSA(rBP - 0x20), 1);
	rAX = DGW(0xe4da);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = ESW(0x46);
	SET_BPW(-0x32, rAX);
	x87_fild_m16(SSA(rBP - 0x32));
	x87_op_m64(X87_SUBR, SSA(rBP - 0x18));
	x87_fst_m64(SSA(rBP - 0x28), 1);
	rAX = DGW(0xe4da);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0066)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(41);
	if (cond(4))
		goto L_0a8b;
	x87_fld_m64(SSA(rBP - 0x20));
	x87_reg(1, 0xee);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x32));
	rAX = BPW(-0x32);
	exec_sahf();
	IC(8);
	if (cond(6))
		goto L_0a5f;
	rAX = DGW(0xe4da);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0066)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x30); }
	IC(6);
	if (cond(13))
		goto L_0a5f;
	rSI = 0x1;
	IC(2);
	goto L_0a8b;
L_0a5f:;
	x87_fld_m64(SSA(rBP - 0x20));
	x87_reg(1, 0xee);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x32));
	rAX = BPW(-0x32);
	exec_sahf();
	IC(8);
	if (cond(3))
		goto L_0a8b;
	rAX = DGW(0xe4da);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0066)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x38); }
	IC(6);
	if (cond(14))
		goto L_0a8b;
	rSI = 0x1;
	IC(1);
L_0a8b:;
	rAX = DGW(0xe4da);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0068)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(6);
	if (cond(4))
		goto L_0af8;
	x87_fld_m64(SSA(rBP - 0x28));
	x87_reg(1, 0xee);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x32));
	rAX = BPW(-0x32);
	exec_sahf();
	IC(8);
	if (cond(6))
		goto L_0acc;
	rAX = DGW(0xe4da);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0068)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x38); }
	IC(6);
	if (cond(14))
		goto L_0acc;
	rSI = 0x1;
	IC(2);
	goto L_0af8;
L_0acc:;
	x87_fld_m64(SSA(rBP - 0x28));
	x87_reg(1, 0xee);
	x87_reg(6, 0xd9);
	x87_fstsw_m(SSA(rBP - 0x32));
	rAX = BPW(-0x32);
	exec_sahf();
	IC(8);
	if (cond(3))
		goto L_0af8;
	rAX = DGW(0xe4da);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0068)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x30); }
	IC(6);
	if (cond(13))
		goto L_0af8;
	rSI = 0x1;
	IC(1);
L_0af8:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x28);
	IC(2);
	if (cond(4))
		goto L_0b5a;
	rAX = DGW(0xe4da);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x006a)); (void)alu_sub(rd16(A), 0x1, 0, 2, 0x3f); }
	IC(6);
	if (cond(5))
		goto L_0b3f;
	IC(1);
	CALLF(0x1b5a, 0x211c, 0x0b14);
	x87_fld_m64(SSA(rBP - 0x18));
	IC(2);
	CALLF(0x0110, 0x14df, 0x0b1d);
	push16(rAX);
	x87_fld_m64(SSA(rBP - 0x10));
	IC(3);
	CALLF(0x0110, 0x14df, 0x0b27);
	push16(rAX);
	IC(2);
	CALLF(0x1b5a, 0x2228, 0x0b2d);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	push16(DGW(0xe4da));
	IC(3);
	CALLF(0x1b5a, 0x2827, 0x0b39);
	rCX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	goto L_0c2d;
L_0b3f:;
	rAX = DGW(0xe4da);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	SET_ESW(0x4e, 0x0);
	SET_ESW(0x4c, 0x0);
	IC(7);
	goto L_0c28;
L_0b5a:;
	x87_fld_m64(SSA(rBP - 0x20));
	x87_op_m64(X87_MUL, SSA(rBP - 0x20));
	x87_fld_m64(SSA(rBP - 0x28));
	x87_op_m64(X87_MUL, SSA(rBP - 0x28));
	x87_reg(6, 0xc1);
	x87_fst_m64(SSA(rBP - 0x8), 1);
	x87_fld_m64(SSA(rBP - 0x8));
	x87_op_m64(X87_COMP, DSA(0x321c));
	x87_fstsw_m(SSA(rBP - 0x32));
	rAX = BPW(-0x32);
	exec_sahf();
	IC(13);
	if (cond(3))
		goto L_0b89;
	IC(1);
	goto L_0c28;
L_0b89:;
	x87_fld_m64(SSA(rBP - 0x8));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x3c), 1);
	IC(5);
	CALLF(0x0110, 0x0fc8, 0x0b9b);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	x87_fst_m64(SSA(rBP - 0x8), 1);
	x87_fld_m64(SSA(rBP - 0x8));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x3c), 1);
	IC(7);
	CALLF(0x0110, 0x0fc8, 0x0bb4);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	x87_fld_m32(DSA(0x3224));
	x87_op_m64(X87_MUL, DSA(0xceac));
	x87_reg(6, 0xf1);
	x87_fst_m64(SSA(rBP - 0x30), 1);
	rAX = DGW(0xe4da);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0x4)));
	x87_fld_m64(SSA(rBP - 0x30));
	x87_op_m64(X87_MUL, SSA(rBP - 0x20));
	x87_reg(6, 0xc1);
	rAX = DGW(0xe4da);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fst_m64(LIN(sES, (uint16_t)(rBX + 0x4)), 1);
	rAX = DGW(0xe4da);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	x87_fld_m64(LIN(sES, (uint16_t)(rBX + 0xc)));
	x87_fld_m64(SSA(rBP - 0x30));
	x87_op_m64(X87_MUL, SSA(rBP - 0x28));
	x87_reg(6, 0xc1);
	rAX = DGW(0xe4da);
	rAX = (uint16_t)alu_imul(rAX, 0x6c, 2, 0x0);
	les_bx_ds(0xceb8);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x3f);
	x87_fst_m64(LIN(sES, (uint16_t)(rBX + 0xc)), 1);
	IC(34);
L_0c28:;
	rAX = 0x1;
	IC(2);
	goto L_0c2d;
L_0c2d:;
	rSI = pop16();
	leave();
	IC(3);
	return retf();
}

/* 2124:0899 (menus): a step of the player setup in simultaneous play (PLAY_MODE=Simultaneous) */
int rw_menus_0899(void)
{
	push16(rBP);
	rBP = rSP;
	STACK_CHECK(4, 0x08a7);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	IC(2);
	goto L_08cc;
L_08ab:;
	rBX = rDX;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0xd08e))));
	rAX = (uint16_t)alu_shift(23, rAX, 2, 2, 0x0);
	les_bx_ds(0xd0a4);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0020)); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x000e)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(9);
	if (cond(5))
		goto L_08cb;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
L_08cb:;
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	IC(1);
L_08cc:;
	{ (void)alu_sub(rDX, 0x6, 0, 2, 0x3f); }
	IC(2);
	if (cond(12)) {
		LOOP(0x08ab);
		goto L_08ab;
	}
	rAX = 0x1;
	rBP = pop16();
	IC(3);
	return retf();
}

/* 2dd4:02f2 (shop): the rankings' team lines (TEAM_MODE not None) */
int rw_shop_02f2(void)
{
	enter(0x30);
	push16(rSI);
	push16(rDI);
	STACK_CHECK(5, 0x0303);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_0324;
L_0307:;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe4));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	wrs16(LIN(sSS, rBX), 0x0);
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd0));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	wrs16(LIN(sSS, rBX), 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(11);
L_0324:;
	{ (void)alu_sub(rSI, DGW(0x50d4), 0, 2, 0x30); }
	IC(2);
	if (cond(12)) {
		LOOP(0x0307);
		goto L_0307;
	}
	SET_BPW(-0x4, 0x0);
	IC(2);
	goto L_03ea;
L_0332:;
	rDI = 0xffff;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(3);
	goto L_03c3;
L_033a:;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe4));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sSS, rBX); (void)alu_sub(rds16(A), 0x0, 0, 2, 0x8); }
	IC(6);
	if (cond(4))
		goto L_034b;
	IC(1);
	goto L_03c2;
L_034b:;
	{ (void)alu_sub(rDI, 0xffff, 0, 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_0354;
	rDI = rSI;
	IC(2);
	goto L_03c2;
L_0354:;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd0));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sSS, rBX); (void)alu_sub(rds16(A), 0x0, 0, 2, 0x8); }
	IC(6);
	if (cond(4))
		goto L_0365;
	IC(1);
	goto L_03c2;
L_0365:;
	SET_BPW(-0x2, 0x0);
	IC(2);
	goto L_037e;
L_036c:;
	rBX = BPW(-0x2);
	rBX = (uint16_t)alu_imul(rBX, 0xca, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xd598)); (void)alu_sub(rd16(A), rSI, 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_037b;
	IC(1);
	goto L_0387;
L_037b:;
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(1);
L_037e:;
	rAX = BPW(-0x2);
	{ (void)alu_sub(rAX, DGW(0x50d4), 0, 2, 0x30); }
	IC(3);
	if (cond(12)) {
		LOOP(0x036c);
		goto L_036c;
	}
L_0387:;
	rAX = BPW(-0x2);
	{ (void)alu_sub(rAX, DGW(0x50d4), 0, 2, 0x8); }
	IC(3);
	if (cond(5))
		goto L_03a0;
	rBX = rSI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd0));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	wrs16(LIN(sSS, rBX), 0x1);
	IC(6);
	goto L_03c2;
L_03a0:;
	push16(sDS);
	rAX = rSI;
	rAX = (uint16_t)alu_imul(rAX, 0x16, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xe1ec, 0, 2, 0x0);
	push16(rAX);
	push16(sDS);
	rAX = rDI;
	rAX = (uint16_t)alu_imul(rAX, 0x16, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xe1ec, 0, 2, 0x3f);
	push16(rAX);
	IC(11);
	CALLF(0x3b5c, 0x0de6, 0x03b9);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x30);
	IC(3);
	if (cond(13))
		goto L_03c2;
	rDI = rSI;
	IC(1);
L_03c2:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_03c3:;
	{ (void)alu_sub(rSI, DGW(0x50d4), 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_03cc;
	IC(1);
	LOOP(0x033a);
	goto L_033a;
L_03cc:;
	rAX = BPW(-0x4);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	wr16(LIN(sES, rBX), rDI);
	rBX = rDI;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffe4));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	wrs16(LIN(sSS, rBX), 0x1);
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(11);
L_03ea:;
	rAX = BPW(-0x4);
	{ (void)alu_sub(rAX, DGW(0x50d4), 0, 2, 0x8); }
	IC(3);
	if (cond(4))
		goto L_03f6;
	IC(1);
	LOOP(0x0332);
	goto L_0332;
L_03f6:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(2);
	goto L_04c2;
L_03fb:;
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rBX = (uint16_t)(rd16(LIN(sES, rBX)));
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)((uint16_t)(rBP + 0xffd0));
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	{ uint32_t A = LIN(sSS, rBX); (void)alu_sub(rds16(A), 0x0, 0, 2, 0x3f); }
	IC(10);
	if (cond(4))
		goto L_0417;
	IC(1);
	goto L_04cd;
L_0417:;
	push16(sDS);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_imul(rAX, 0x16, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xe1ec, 0, 2, 0x0);
	push16(rAX);
	push16(sDS);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_imul(rAX, 0x16, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xe1ec, 0, 2, 0x3f);
	push16(rAX);
	IC(19);
	CALLF(0x3b5c, 0x0de6, 0x0445);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_04c1;
	SET_BPW(-0x6, rSI);
	IC(2);
	goto L_0452;
L_0451:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_0452:;
	rAX = DGW(0x50d4);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	{ (void)alu_sub(rAX, rSI, 0, 2, 0x38); }
	IC(4);
	if (cond(14))
		goto L_0491;
	push16(sDS);
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xd568, 0, 2, 0x0);
	push16(rAX);
	push16(sDS);
	rAX = rSI;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	les_bx(0x6);
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_imul(rAX, 0xca, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xd568, 0, 2, 0x3f);
	push16(rAX);
	IC(19);
	CALLF(0x2b26, 0x0c71, 0x048a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(4)) {
		LOOP(0x0451);
		goto L_0451;
	}
L_0491:;
	rAX = DGW(0x50d4);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	{ (void)alu_sub(rAX, rSI, 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_049e;
	SET_BPW(-0x8, rSI);
	IC(2);
	goto L_04a4;
L_049e:;
	rAX = (uint16_t)((uint16_t)(rSI + 0x0001));
	SET_BPW(-0x8, rAX);
	IC(2);
L_04a4:;
	rAX = BPW(-0x8);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x6), 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	push16(rAX);
	rAX = BPW(-0x6);
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rDX = BPW(0x6);
	rDX = (uint16_t)alu_add(rDX, rAX, 0, 2, 0x3f);
	push16(BPW(0x8));
	push16(rDX);
	IC(12);
	CALL_OWN(0x0128, 0x04be);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_04c1:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(1);
L_04c2:;
	rAX = DGW(0x50d4);
	rAX = (uint16_t)alu_dec(rAX, 2, 0x0);
	{ (void)alu_sub(rAX, rSI, 0, 2, 0x3f); }
	IC(4);
	if (cond(14))
		goto L_04cd;
	IC(1);
	LOOP(0x03fb);
	goto L_03fb;
L_04cd:;
	IC(1);
	goto L_04cf;
L_04cf:;
	rDI = pop16();
	rSI = pop16();
	leave();
	IC(4);
	return retf();
}

/* 3b5c:0c02 (team): a team's total for the rankings */
int rw_team_0c02(void)
{
	enter(0x1e);
	STACK_CHECK(3, 0x0c11);
	rAX = 0x3b5c;
	rBX = 0xbf4;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x0c1c);
	(void)alu_sub(DGW(0x5148), 0x2, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_0c23;
L_0c23:;
	SET_BPW(-0x12, 0x6);
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_add(rAX, 0xa, 0, 2, 0x3f);
	push16(BPW(0xc));
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(8);
	CALLF(0x0c07, 0x0089, 0x0c3d);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBX = rAX;
	sES = rDX;
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	rBX = BPW(-0x1e);
	wrs16(LIN(sSS, 0x0014), rBX);
	leave();
	IC(9);
	return retf();
}

/* 3b5c:0de6 (team): compares two teams for the rankings' order */
int rw_team_0de6(void)
{
	enter(0x2e);
	STACK_CHECK(3, 0x0df5);
	rAX = 0x3b5c;
	rBX = 0xdd8;
	IC(3);
	CALLF(0x0110, 0x2d25, 0x0e00);
	(void)alu_sub(DGW(0x5148), 0x2, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_0e2f;
	les_bx(0x6);
	rAX = ESW(0x4);
	les_bx(0xa);
	{ (void)alu_sub(rAX, ESW(0x4), 0, 2, 0x3f); }
	IC(5);
	if (cond(4))
		goto L_0e2f;
	les_bx(0x6);
	rAX = ESW(0x4);
	les_bx(0xa);
	rAX = (uint16_t)alu_sub(rAX, ESW(0x4), 0, 2, 0x3f);
	rDX = BPW(-0x2e);
	wrs16(LIN(sSS, 0x0014), rDX);
	leave();
	IC(8);
	return retf();
L_0e2f:;
	SET_BPW(-0x22, 0x6);
	push16(0);
	push16(0);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x01bc, 0x0e42);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBX = rAX;
	sES = rDX;
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(sSS);
	push16(rAX);
	push16(sSS);
	push16(sSS);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(15);
	CALL_OWN(0x0c02, 0x0e5f);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	push16(sSS);
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(11);
	CALL_OWN(0x0c02, 0x0e76);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	IC(7);
	CALLF(0x0c07, 0x1008, 0x0e87);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	IC(4);
	CALLF(0x0c07, 0x25c9, 0x0e93);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0e9f;
	rAX = 0xffff;
	IC(2);
	goto L_0ea2;
L_0e9f:;
	rAX = 0x1;
	IC(1);
L_0ea2:;
	push16(rAX);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x0eaf);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff0));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x0ebe);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff8));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x0ecd);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	push16(0x2);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfff4));
	push16(rAX);
	IC(6);
	CALLF(0x0c07, 0x00e3, 0x0edc);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rAX = BPW(-0x2e);
	wrs16(LIN(sSS, 0x0014), rAX);
	rAX = pop16();
	leave();
	IC(6);
	return retf();
}

/* 476a:0003 (kbd_low): a key read through the BIOS (BIOS_KEYBOARD=On) */
int rw_kbd_low_0003(void)
{
	push16(rBP);
	rBP = rSP;
	rBX = BPW(0x6);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	rAX = (uint16_t)(rd16(LIN(sDS, (uint16_t)(rBX + 0x9510))));
	rBP = pop16();
	IC(7);
	return retf();
}
