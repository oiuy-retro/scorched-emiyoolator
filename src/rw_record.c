/*
 * Rewritten functions that the sessions added in stage 31 reach
 * (tests/inventory.txt: a player's battle inventory, every item clicked in
 * turn, shields turned on from it, its Enter key and the R key's question;
 * tests/battle_keys.txt: the keys of a turn on the game's default settings).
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
