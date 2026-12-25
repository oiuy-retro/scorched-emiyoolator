/*
 * The game's functions rewritten as plain C (see rewrite.h).
 */
#include "rewrite_impl.h"
#include "nheap.h"
#include "game.h"
#include "x87.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int rw_on;

/* ---- the rewritten functions ------------------------------------------------------------- */

/*
 * Each one returns 1 when it did the work, or 0 before changing anything when
 * the call is one it leaves to the original (a case the game does not reach in
 * play, such as the stack running out). For now they still work on the
 * simulated registers and stack, and leave what a caller can see of them as
 * the original did (rw_cconv below); since stage 25 their calls of the C
 * library routines that src/rw_libc.c does are direct C calls (LIB_CALL,
 * src/libc_game.h), whose arguments don't go through the game's stack.
 * Stack accesses go through rds16/wrs16 and data through rd16/wr16, as the
 * translated code does, so the looks at the time (poll clock) are the same.
 */

static void ret_far(uint16_t sp)
{
	cpu.ip = rds16(SSA(sp));
	sCS = rds16(SSA(sp + 2));
	rSP = (uint16_t)(sp + 4);
}

static void ret_near(uint16_t sp)
{
	cpu.ip = rds16(SSA(sp));
	rSP = (uint16_t)(sp + 2);
}

/* the stack check at the start of the game's own functions ("cmp [519a], sp;
 * ja ok"): 1 if it would call the "stack overflow" exit (then the original
 * runs) */
static int stack_low(uint16_t sp)
{
	return !(rd16(DSA(0x519a)) > sp);
}

/* Borland's long multiply (N_LXMUL@, F_LXMUL@): DX:AX times CX:BX, the low
 * 32 bits in DX:AX (game_lxmul); CX and the flags are its own (rw_clobber) */
int rw_lxmul(void)
{
	uint32_t p = game_lxmul((uint32_t)rDX << 16 | rAX, (uint32_t)rCX << 16 | rBX);
	rAX = (uint16_t)p;
	rDX = (uint16_t)(p >> 16);
	ret_far(rSP);
	return 1;
}

int rw_lxmul_near(void)
{
	uint32_t p = game_lxmul((uint32_t)rDX << 16 | rAX, (uint32_t)rCX << 16 | rBX);
	rAX = (uint16_t)p;
	rDX = (uint16_t)(p >> 16);
	ret_near(rSP);
	return 1;
}

/* long shifts, DX:AX by CL (LXLSH@, LXRSH@, LXURSH@: game_lshl, game_lsar,
 * game_lshr); BX, CX and the flags are their own (rw_clobber) */
int rw_lxlsh(void)
{
	uint32_t v = game_lshl((uint32_t)rDX << 16 | rAX, rCL);
	rAX = (uint16_t)v;
	rDX = (uint16_t)(v >> 16);
	ret_far(rSP);
	return 1;
}

int rw_lxrsh(void)
{
	uint32_t v = game_lsar((uint32_t)rDX << 16 | rAX, rCL);
	rAX = (uint16_t)v;
	rDX = (uint16_t)(v >> 16);
	ret_far(rSP);
	return 1;
}

int rw_lxursh(void)
{
	uint32_t v = game_lshr((uint32_t)rDX << 16 | rAX, rCL);
	rAX = (uint16_t)v;
	rDX = (uint16_t)(v >> 16);
	ret_far(rSP);
	return 1;
}

/* long division, its arguments (the dividend, then the divisor) on the stack,
 * which it takes off (LDIV@ 0110:1816, LUDIV@ 181d, LUMOD@ 182d: game_ldiv);
 * BX, CX and the flags are its own (rw_clobber). By 0 the original runs, and
 * its division faults; so does it on the poll clock with an interrupt due
 * (lib_due), which it takes at its loop's backward jump. */
static int long_div(int how)
{
	uint16_t sp0 = rSP;
	uint32_t a = (uint32_t)rds16(SSA((uint16_t)(sp0 + 6))) << 16 | rds16(SSA((uint16_t)(sp0 + 4)));
	uint32_t b = (uint32_t)rds16(SSA((uint16_t)(sp0 + 10))) << 16 | rds16(SSA((uint16_t)(sp0 + 8)));
	uint32_t v;

	if (!b || lib_due())
		return 0;
	game_ldiv_stack(sp0, how, a, b);
	v = game_ldiv(a, b, how);
	rAX = (uint16_t)v;
	rDX = (uint16_t)(v >> 16);
	ret_far(sp0);
	rSP = (uint16_t)(rSP + 8);
	return 1;
}

int rw_crt_1816(void)
{
	return long_div(0);
}

int rw_crt_181d(void)
{
	return long_div(GAME_LUNSIGNED);
}

int rw_crt_182d(void)
{
	return long_div(GAME_LUNSIGNED | GAME_LMOD);
}

/* long ftol(void): ST(0) to a whole number, chopping the fraction, popped
 * (game_ftol); Borland's float-to-int conversion, which the game calls for
 * every pixel of many of its loops. The flags are its own (rw_clobber). */
int rw_ftol(void)
{
	uint32_t v = game_ftol(x87_pop());
	rAX = (uint16_t)v;
	rDX = (uint16_t)(v >> 16);
	ret_far(rSP);
	return 1;
}

/* double sin(double), double cos(double): with a 387 (as the game is told),
 * FSIN/FCOS, otherwise Borland's emulator helper. Arguments too big for them
 * (2^52 and up) go through the math library's error handling: the original. */
static int trig(int is_cos)
{
	uint16_t sp = rSP, bp = (uint16_t)(sp - 2), hi = rds16(SSA(bp + 12)), fpu387;

	if ((uint16_t)(hi & 0x7ff0) >= 0x4340)
		return 0;
	wrs16(SSA(bp), rBP); /* push bp */
	fpu_load_f64(LIN(sSS, (uint16_t)(bp + 6)));
	rAX = (uint16_t)(hi & 0x7ff0);
	fpu387 = rd16(DSA(0xbe30));
	(void)alu_sub(fpu387, 3, 0, 2, 0x3f);
	if ((int16_t)fpu387 >= 3)
		fpu_reg_insn(1, is_cos ? 0xff : 0xfe);
	else
		fpu_shortcut(is_cos ? 0xee : 0xec);
	cpu.icount += 12;
	ret_far(sp);
	return 1;
}

int rw_sin(void)
{
	return trig(0);
}

int rw_cos(void)
{
	return trig(1);
}

/* The game's random numbers, r250() at 2d09:0099 and random(n) at
 * 2d09:048b, and Borland's rand() (game_r250, game_random, game_rand in
 * src/game_math.c): C functions returning an int in AX (rw_ret16). The
 * stack check at their start ("stack overflow" exit) never fires in play;
 * where it would, the original runs. */
int rw_r250(void)
{
	if (stack_low((uint16_t)(rSP - 2)))
		return 0;
	rAX = game_r250();
	ret_far(rSP);
	return 1;
}

int rw_random(void)
{
	uint16_t n = rds16(SSA(rSP + 4));

	if (stack_low((uint16_t)(rSP - 4)) || (n && stack_low((uint16_t)(rSP - 10))))
		return 0;
	rAX = game_random(n);
	ret_far(rSP);
	return 1;
}

int rw_rand(void)
{
	rAX = game_rand();
	ret_far(rSP);
	return 1;
}

/* ---- the table ------------------------------------------------------------------------------ */

static const struct {
	const char *name;
	uint16_t cs, ip;
	const char *sig;
	int (*fn)(void);
} rw_tab[RW_COUNT] = {
#define RW(name, cs, ip, sig) { #name, cs, ip, sig, rw_##name },
#include "rewrite_list.h"
#undef RW
};

static uint8_t rw_ok[RW_COUNT];
static uint64_t rw_calls[RW_COUNT], rw_checked[RW_COUNT], rw_bad[RW_COUNT], rw_back[RW_COUNT], rw_full[RW_COUNT];

/* the functions that call others (not run twice by the check, traced instead) */
static uint8_t rw_calls_out[RW_COUNT] = { /* not const: --stack-check adds to it */
	[RW_wind_point] = 1, [RW_restore_point] = 1, [RW_wind_text_point] = 1, [RW_wind_change] = 1,
	[RW_wind_draw] = 1, [RW_field_frame_inset] = 1, [RW_field_frame_draw] = 1, [RW_pick_sky_colour] = 1,
	[RW_round_field] = 1, [RW_sky_palette] = 1, [RW_land_new] = 1, [RW_land_make] = 1,
	[RW_land_column] = 1, [RW_rolling_draw] = 1, [RW_rolling_new] = 1, [RW_ground_point] = 1,
	[RW_dirt_settle] = 1, [RW_tank_fall_damage] = 1, [RW_tanks_unsupported] = 1, [RW_tank_fall_step] = 1,
	[RW_mtn_land] = 1, [RW_mtn_set_name] = 1, [RW_mtn_pick] = 1, [RW_mtn_destroy] = 1,
	[RW_find_mtn_file] = 1, [RW_mtn_count] = 1,
	[RW_set_colour] = 1, [RW_sky_palette_show] = 1, [RW_sky_point] = 1, [RW_sky_extras] = 1,
	[RW_sky_free] = 1, [RW_shots_step] = 1, [RW_shot_pixel] = 1, [RW_shot_plot] = 1,
	[RW_path_follow] = 1, [RW_explode_flash] = 1, [RW_explode_dot] = 1,
	[RW_explode_dots4] = 1, [RW_explode_undot] = 1, [RW_explode_rays] = 1,
	[RW_tank_death] = 1, [RW_death_drop] = 1, [RW_sky_new] = 1,
	[RW_key_check] = 1, [RW_player_1606] = 1, [RW_player_1648] = 1, [RW_player_0718] = 1, /* write through pointers */
	[RW_fx_002b] = 1, [RW_fx_015c] = 1, [RW_fx_01ed] = 1,
	[RW_fx_026f] = 1, [RW_fx_034c] = 1, [RW_fx_054a] = 1, [RW_fx_0590] = 1,
	[RW_fx_061b] = 1, [RW_fx_07b0] = 1, [RW_fx_07f6] = 1, [RW_fx_0886] = 1,
	[RW_fx_0984] = 1, [RW_fx_09ca] = 1, [RW_snd_0021] = 1, [RW_snd_00ae] = 1,
	[RW_snd_0118] = 1, [RW_snd_015a] = 1, [RW_snd_039f] = 1, [RW_snd_03e3] = 1,
	[RW_tank_0007] = 1, [RW_tank_00f1] = 1, [RW_tank_0126] = 1, [RW_tank_015d] = 1,
	[RW_tank_021f] = 1, [RW_tank_03ed] = 1, [RW_tank_0465] = 1, [RW_tank_04b2] = 1,
	[RW_tank_0526] = 1, [RW_tank_08d5] = 1, [RW_tank_091b] = 1, [RW_tank_09a9] = 1,
	[RW_tshape_0007] = 1, [RW_tshape_0177] = 1, [RW_tshape_0335] = 1, [RW_tshape_037b] = 1,
	[RW_tshape_0463] = 1, [RW_tshape_04d9] = 1, [RW_tshape_05e7] = 1, [RW_tshape_0636] = 1,
	[RW_mouse_00bf] = 1, [RW_mouse_0147] = 1, [RW_mouse_01c5] = 1, [RW_mouse_0213] = 1,
	[RW_mouse_03f9] = 1, [RW_mouse_0533] = 1, [RW_mouse_0575] = 1, [RW_mouse_061c] = 1,
	[RW_mouse_063e] = 1, [RW_mouse_066b] = 1, [RW_mouse_069c] = 1, [RW_mouse_06c0] = 1,
	[RW_mouse_074d] = 1,
	[RW_round_000d] = 1, [RW_round_002d] = 1, [RW_round_00c3] = 1, [RW_measure_mips] = 1,
	[RW_round_02f2] = 1, [RW_round_0763] = 1, [RW_round_1b74] = 1, [RW_round_211c] = 1,
	[RW_round_2228] = 1, [RW_round_2337] = 1, [RW_round_23f8] = 1, [RW_round_2827] = 1,
	[RW_round_2a0e] = 1, [RW_round_2a40] = 1, [RW_kbd_0006] = 1, [RW_kbd_0096] = 1, [RW_kbd_00da] = 1, [RW_kbd_0039] = 1, [RW_kbd_02d1] = 1,
	[RW_kbd_03ab] = 1, [RW_kbd_03f3] = 1, 
	[RW_crt_04dc] = 1, [RW_crt_0fc8] = 1, [RW_crt_1254] = 1, [RW_crt_15b6] = 1,
	[RW_crt_15cd] = 1, [RW_crt_1639] = 1, [RW_crt_17bd] = 1, [RW_crt_17d4] = 1,
	[RW_crt_1a16] = 1, [RW_crt_1c5a] = 1, [RW_crt_201c] = 1, [RW_crt_2150] = 1,
	[RW_crt_279a] = 1, [RW_crt_27b4] = 1, [RW_crt_27ca] = 1, [RW_crt_3688] = 1,
	[RW_crt_36bd] = 1, [RW_crt_3bfb] = 1, [RW_crt_4650] = 1, [RW_crt_476b] = 1,
	[RW_crt_4c6f] = 1, [RW_crt_4d07] = 1, [RW_crt_570f] = 1, [RW_crt_5754] = 1,
	[RW_crt_577a] = 1, [RW_crt_584d] = 1, [RW_crt_5902] = 1, [RW_crt_5aa4] = 1,
	[RW_crt_5b46] = 1, [RW_crt_5d42] = 1, [RW_menu_000e] = 1, [RW_menu_0029] = 1,
	[RW_menu_00d2] = 1, [RW_menu_02fe] = 1, [RW_menu_0330] = 1, [RW_menu_0860] = 1,
	[RW_menu_08d8] = 1, [RW_menu_08f8] = 1, [RW_menu_0ca5] = 1, [RW_menu_0cee] = 1,
	[RW_menu_14cb] = 1, [RW_menu_19e5] = 1, [RW_menu_1a52] = 1, [RW_menu_1b47] = 1,
	[RW_menu_1bb4] = 1, [RW_menu_1bc9] = 1,
	[RW_crt_1421] = 1, [RW_crt_1577] = 1, [RW_crt_164f] = 1,
	[RW_crt_17fe] = 1,
	[RW_crt_19d5] = 1, [RW_crt_19ea] = 1, [RW_crt_1abc] = 1,
	[RW_crt_1c2c] = 1, [RW_crt_1e97] = 1, [RW_crt_1fce] = 1, [RW_crt_21b2] = 1,
	[RW_crt_21e2] = 1, [RW_crt_24bf] = 1, [RW_crt_27c1] = 1,
	[RW_crt_2d25] = 1, [RW_crt_2d82] = 1, [RW_crt_2d88] = 1, [RW_crt_2d8e] = 1,
	[RW_crt_2dfd] = 1, [RW_crt_3236] = 1, [RW_crt_3757] = 1, [RW_crt_3fd3] = 1,
	[RW_crt_3ff4] = 1, [RW_crt_4020] = 1, [RW_crt_40d0] = 1, [RW_crt_4190] = 1,
	[RW_crt_4261] = 1, [RW_crt_42fb] = 1, [RW_crt_4332] = 1, [RW_crt_43af] = 1,
	[RW_crt_4483] = 1, [RW_crt_4555] = 1, [RW_crt_45a2] = 1, [RW_crt_4805] = 1,
	[RW_crt_488e] = 1, [RW_crt_4910] = 1, [RW_crt_4acf] = 1, [RW_crt_4b4a] = 1,
	[RW_crt_4b66] = 1, [RW_crt_4d2b] = 1, [RW_crt_4d51] = 1, [RW_crt_4e1f] = 1,
	[RW_crt_4fb5] = 1, [RW_crt_5500] = 1, [RW_crt_55ee] = 1, [RW_crt_579f] = 1,
	[RW_crt_57de] = 1, [RW_crt_581d] = 1, [RW_crt_58c1] = 1, [RW_crt_98fb] = 1,
	[RW_crt_990d] = 1, [RW_crt_9924] = 1, [RW_crt_997d] = 1, [RW_crt_9aa2] = 1,
	[RW_crt_9aa7] = 1, [RW_crt_a173] = 1, [RW_crt_a2b1] = 1, [RW_list_00cd] = 1,
	[RW_list_0105] = 1, [RW_list_01ca] = 1, [RW_list_0364] = 1, [RW_shop_000f] = 1,
	[RW_shop_0184] = 1, [RW_shop_04d3] = 1, [RW_shop_0523] = 1, [RW_shop_0983] = 1,
	[RW_shop_1666] = 1,
	[RW_dlg_004c] = 1, [RW_dlg_00e2] = 1, [RW_dlg_019c] = 1, [RW_dlg_024c] = 1,
	[RW_dlg_045d] = 1, [RW_dlg_17d0] = 1, [RW_dlg_17da] = 1, [RW_dlg_1951] = 1,
	[RW_dlg_24a1] = 1, [RW_dlg_2535] = 1, [RW_dlg_2577] = 1, [RW_dlg_2862] = 1,
	[RW_dlg_2a9b] = 1, [RW_dlg_2c62] = 1, [RW_dlg_2cd1] = 1, [RW_dlg_30be] = 1,
	[RW_dlg_36db] = 1, [RW_dlg_3781] = 1, [RW_dlg_37bc] = 1, [RW_dlg_3a81] = 1,
	[RW_dlg_3d91] = 1, [RW_dlg_3dfa] = 1, [RW_dlg_3fb1] = 1, [RW_dlg_3ffd] = 1,
	[RW_dlg_43c2] = 1, [RW_dlg_466b] = 1, [RW_dlg_4695] = 1, [RW_dlg_46f1] = 1,
	[RW_dlg_4808] = 1, [RW_dlg_490e] = 1, [RW_dlg_4a2a] = 1, [RW_dlg_4d6a] = 1,
	[RW_dlg_5524] = 1, [RW_dlg_5824] = 1, [RW_dlg_5c8d] = 1, [RW_dlg_5cc4] = 1,
	[RW_text_0000] = 1, [RW_text_0679] = 1, [RW_text_0684] = 1, [RW_text_085c] = 1,
	[RW_text_08a1] = 1, [RW_text_0a1f] = 1, [RW_text_0a51] = 1, [RW_text_0b87] = 1,
	[RW_text_0bd4] = 1, [RW_text_0c6d] = 1,
	[RW_player_0005] = 1, [RW_player_00a3] = 1, [RW_player_0146] = 1, [RW_player_0245] = 1,
	[RW_player_0320] = 1, [RW_player_0819] = 1, [RW_player_09bf] = 1, [RW_player_0abe] = 1,
	[RW_player_0b03] = 1, [RW_player_0b6e] = 1, [RW_player_0c71] = 1, [RW_player_0d78] = 1,
	[RW_player_0f44] = 1, [RW_player_0fe8] = 1, [RW_player_11f6] = 1, [RW_player_121f] = 1,
	[RW_player_12e0] = 1, [RW_player_135d] = 1, [RW_player_14e9] = 1, [RW_player_15e3] = 1,
	[RW_player_1715] = 1, [RW_player_18d0] = 1,
	[RW_player_198d] = 1, [RW_player_1a20] = 1, [RW_player_1ad8] = 1, [RW_play_096e] = 1,
	[RW_play_0c62] = 1, [RW_play_1102] = 1, [RW_play_1298] = 1, [RW_play_13c0] = 1,
	[RW_play_145b] = 1, [RW_shield_0004] = 1, [RW_shield_0034] = 1, [RW_shield_0339] = 1,
	[RW_shield_0455] = 1, [RW_shield_068c] = 1, [RW_shield_06ca] = 1, [RW_tankui_000d] = 1,
	[RW_tankui_005e] = 1, [RW_tankui_00a5] = 1, [RW_tankui_014e] = 1, [RW_tankui_01e7] = 1,
	[RW_tankui_0286] = 1, [RW_aicom_0003] = 1, [RW_aicom_04df] = 1, [RW_aicom_05f7] = 1,
	[RW_aicom_0abc] = 1, [RW_aicom_0b3b] = 1, [RW_aicom_0bab] = 1, [RW_comment_0009] = 1,
	[RW_comment_00c9] = 1, [RW_comment_0110] = 1, [RW_comment_02c7] = 1, [RW_comment_0315] = 1,
	[RW_comment_0361] = 1, [RW_comment_042c] = 1, [RW_comment_04bd] = 1, [RW_comment_05f3] = 1,
	[RW_comment_0667] = 1, [RW_bigint_0000] = 1, [RW_bigint_0089] = 1, [RW_bigint_00e3] = 1,
	[RW_bigint_0153] = 1, [RW_bigint_01bc] = 1, [RW_bigint_02c4] = 1, [RW_bigint_0652] = 1,
	[RW_bigint_0705] = 1, [RW_bigint_08f4] = 1, [RW_bigint_0b3a] = 1, [RW_bigint_1008] = 1,
	[RW_bigint_13cc] = 1, [RW_bigint_16ed] = 1, [RW_bigint_1874] = 1, [RW_bigint_2526] = 1,
	[RW_bigint_25c9] = 1, [RW_bigint_26d0] = 1, [RW_bigint_27d8] = 1, [RW_listh_0038] = 1,
	[RW_listh_0166] = 1, [RW_listh_044d] = 1, [RW_listh_052c] = 1, [RW_listh_090a] = 1,
	[RW_listh_0991] = 1, [RW_listh_0a18] = 1, [RW_ovl_0000] = 1, [RW_ovl_00e9] = 1,
	[RW_ovl_0305] = 1, [RW_ovl_05c2] = 1, [RW_ovl_0840] = 1, [RW_cfg_000b] = 1,
	[RW_cfg_0055] = 1, [RW_cfg_009f] = 1, [RW_cfg_00d4] = 1, [RW_cfg_0470] = 1,
	[RW_main_001d] = 1, [RW_main_05ee] = 1, [RW_main_06eb] = 1, [RW_main_07f2] = 1,
	[RW_main_08e7] = 1, [RW_main_0a43] = 1, [RW_main_0f25] = 1, [RW_main_0fe5] = 1,
	[RW_main_0ff5] = 1, [RW_main_1061] = 1, [RW_main_1241] = 1, [RW_main_12de] = 1,
	[RW_title_0090] = 1, [RW_title_014c] = 1, [RW_title_16ec] = 1, [RW_title_1870] = 1,
	[RW_title_2058] = 1, [RW_coord_0003] = 1,
	[RW_coord_036b] = 1, [RW_coord_06fc] = 1, [RW_coord_0798] = 1,
	[RW_coord_07d3] = 1, [RW_fgx_000a] = 1, [RW_fgx_012c] = 1, [RW_fgx_0141] = 1,
	[RW_fgx_022a] = 1, [RW_fgx_02c5] = 1, [RW_fgx_02cd] = 1, [RW_vga_0005] = 1,
	[RW_vga_0128] = 1, [RW_vga_04a8] = 1, [RW_vga_04b1] = 1, [RW_vga_04de] = 1,
	[RW_vga_0506] = 1, [RW_fxs_000f] = 1, [RW_fxs_00d4] = 1, [RW_fxs_0359] = 1,
	[RW_fxs_03f1] = 1, [RW_fxs_04ec] = 1, [RW_sfx_000c] = 1, [RW_sfx_0078] = 1,
	[RW_sfx_0104] = 1, [RW_sfx_0238] = 1, [RW_sfx_029f] = 1,
	[RW_crt_0178] = 1, [RW_crt_01e8] = 1, [RW_crt_02ed] = 1, [RW_crt_04e9] = 1,
	[RW_crt_050f] = 1, [RW_crt_05cd] = 1, [RW_crt_05ef] = 1, [RW_crt_0b6f] = 1,
	[RW_crt_0bdb] = 1, [RW_crt_0c0f] = 1, [RW_crt_0eca] = 1, [RW_crt_0f93] = 1,
	[RW_crt_160f] = 1, [RW_crt_16aa] = 1, [RW_crt_16bd] = 1, [RW_crt_17eb] = 1,
	[RW_crt_18c1] = 1, [RW_crt_1923] = 1, [RW_crt_1d14] = 1, [RW_crt_1f2b] = 1,
	[RW_crt_1f90] = 1, [RW_crt_206c] = 1, [RW_crt_304c] = 1, [RW_crt_3102] = 1,
	[RW_crt_3165] = 1, [RW_crt_31d6] = 1, [RW_crt_31ff] = 1, [RW_crt_325f] = 1,
	[RW_crt_32c3] = 1, [RW_crt_331d] = 1, [RW_crt_3340] = 1, [RW_crt_3528] = 1,
	[RW_crt_35b6] = 1, [RW_crt_35f9] = 1, [RW_crt_3bc0] = 1, [RW_crt_3f2f] = 1,
	[RW_crt_3f49] = 1, [RW_crt_50b2] = 1, [RW_crt_5294] = 1, [RW_crt_5876] = 1,
	[RW_crt_5e2e] = 1, [RW_crt_5f94] = 1, [RW_crt_6070] = 1, [RW_crt_6295] = 1,
	[RW_crt_98ca] = 1, [RW_crt_999c] = 1, [RW_crt_99bd] = 1, [RW_crt_9ac5] = 1,
	[RW_crt_9af6] = 1, [RW_crt_9b57] = 1, [RW_crt_9c93] = 1, [RW_crt_9d6a] = 1,
	[RW_crt_9d6e] = 1, [RW_crt_a0e0] = 1, [RW_crt_a209] = 1, [RW_crt_a229] = 1,
	[RW_crt_a281] = 1, [RW_fmt_003b] = 1, [RW_list_0002] = 1, [RW_list_0306] = 1,
	[RW_list_069c] = 1, [RW_list_0704] = 1, [RW_list_0874] = 1, [RW_list_0d29] = 1,
	[RW_list_0f12] = 1, [RW_list_124d] = 1, [RW_list_1521] = 1, [RW_list_1536] = 1,
	[RW_list_18f2] = 1, [RW_list_19e1] = 1, [RW_list_1aa8] = 1, [RW_list_2266] = 1,
	[RW_list_23f0] = 1, [RW_list_24ba] = 1, [RW_list_2c4e] = 1, [RW_config_0005] = 1,
	[RW_player_dlg_000a] = 1, [RW_player_dlg_018a] = 1, [RW_player_dlg_03e3] = 1, [RW_player_dlg_0501] = 1,
	[RW_fx_trail_0081] = 1, [RW_misc176a_0005] = 1, [RW_misc176a_0027] = 1, [RW_misc176a_00fb] = 1,
	[RW_misc17aa_0001] = 1, [RW_equip_0002] = 1, [RW_equip_004b] = 1, [RW_equip_00a4] = 1,
	[RW_equip_03d5] = 1, [RW_extras_1131] = 1, [RW_fall_ui_000b] = 1, [RW_fall_ui_019a] = 1,
	[RW_fall_ui_0201] = 1, [RW_sky_ui_0007] = 1, [RW_sky_ui_0059] = 1, [RW_sky_ui_0107] = 1,
	[RW_firewall_0043] = 1, [RW_fx_misc_0005] = 1, [RW_fx_misc_0073] = 1, [RW_fx_misc_00cc] = 1,
	[RW_fx_misc_0258] = 1, [RW_fx_beam_008b] = 1, [RW_fx_beam_01b4] = 1, [RW_fx_beam_05df] = 1,
	[RW_physics_05e9] = 1, [RW_icons_0000] = 1, [RW_icons_00c7] = 1, [RW_icons_0135] = 1,
	[RW_icons_0210] = 1, [RW_keyboard_0451] = 1, [RW_land_0c6e] = 1, [RW_land_0d62] = 1,
	[RW_main_054a] = 1, [RW_market_000a] = 1, [RW_market_0073] = 1, [RW_market_0252] = 1,
	[RW_market_035e] = 1, [RW_fx_263c_0003] = 1, [RW_fx_263c_0047] = 1, [RW_fx_263c_00c9] = 1,
	[RW_misc273c_0241] = 1, [RW_misc273c_02d1] = 1, [RW_misc27f4_0004] = 1,
	[RW_fx_28e2_000b] = 1, [RW_fx_28e2_0392] = 1, [RW_misc2979_0081] = 1, [RW_misc2979_0266] = 1,
	[RW_misc2979_03c1] = 1, [RW_play_0000] = 1, [RW_misc2d03_000b] = 1, [RW_misc2d03_0044] = 1,
	[RW_vector_0004] = 1, [RW_vector_00f7] = 1, [RW_vector_03f4] = 1, [RW_shop_1686] = 1,
	[RW_shop_189e] = 1, [RW_shop_18cf] = 1, [RW_shop_18ef] = 1, [RW_score_00f3] = 1,
	[RW_score_0263] = 1, [RW_score_0308] = 1, [RW_score_0459] = 1, [RW_shark_000c] = 1,
	[RW_shark_0241] = 1, [RW_ai_331d_0004] = 1, [RW_ai_331d_0049] = 1, [RW_ai_331d_007e] = 1,
	[RW_ai_331d_0380] = 1, [RW_fx_3561_000f] = 1, [RW_fx_3561_00f5] = 1, [RW_fx_3561_016f] = 1,
	[RW_ai_35c2_000a] = 1, [RW_ai_35c2_02f3] = 1, [RW_title_0000] = 1, [RW_title_0027] = 1,
	[RW_title_018e] = 1, [RW_title_01af] = 1, [RW_fx_391f_000c] = 1, [RW_fx_391f_0148] = 1,
	[RW_fx_391f_0219] = 1, [RW_fx_391f_0390] = 1, [RW_cfg_text_0001] = 1, [RW_cfg_text_0016] = 1,
	[RW_cfg_text_003d] = 1, [RW_cfg_text_0064] = 1, [RW_cfg_text_0079] = 1, [RW_cfg_text_00a0] = 1,
	[RW_cfg_text_00ba] = 1, [RW_cfg_text_0145] = 1, [RW_cfg_text_01c1] = 1, [RW_cfg_text_01e8] = 1,
	[RW_cfg_text_0561] = 1, [RW_cfg_text_0600] = 1, [RW_cfg_text_062b] = 1, [RW_team_0961] = 1,
	[RW_timer_0063] = 1, [RW_ai_3c7b_0007] = 1, [RW_ai_3c7b_00fe] = 1, [RW_ai_3c7b_033c] = 1,
	[RW_gfx_pal_0006] = 1, [RW_gfx_pal_003b] = 1, [RW_gfx_pal_00a8] = 1, [RW_gfx_pal_00db] = 1,
	[RW_gfx_util_000b] = 1, [RW_gfx_util_0180] = 1, [RW_gfx_3f60_000c] = 1, [RW_gfx_3f60_00a7] = 1,
	[RW_gfx_3f60_00f0] = 1, [RW_debug_000d] = 1, [RW_gfx_mode_0001] = 1, [RW_gfx_state_0003] = 1,
	[RW_gfx_state_0198] = 1, [RW_gfx_state_01b3] = 1, [RW_gfx_state_028f] = 1, [RW_gfx_save_000d] = 1,
	[RW_gfx_save_01f4] = 1, [RW_gfx_4025_000e] = 1, [RW_dialogs_033b] = 1, [RW_dialogs_18c5] = 1,
	[RW_dialogs_298b] = 1, [RW_dialogs_2f39] = 1, [RW_dialogs_348c] = 1, [RW_dialogs_34ff] = 1,
	[RW_dialogs_381d] = 1, [RW_dialogs_38a0] = 1, [RW_dialogs_42c9] = 1, [RW_dialogs_5260] = 1,
	[RW_mouse_0133] = 1, [RW_mouse_05e5] = 1, [RW_gfx_467b_0005] = 1, [RW_gfx_467b_003f] = 1,
	[RW_speaker_0007] = 1, [RW_speaker_0111] = 1, [RW_speaker_0168] = 1, [RW_kbd_low_0013] = 1,
	
	[RW_fg_mode_0004] = 1, [RW_fg_mode_0009] = 1,
	[RW_fg_joy_0005] = 1, 
	[RW_fg_vga_0533] = 1, [RW_fg_svga_0003] = 1,
	[RW_fg_svga_0940] = 1, [RW_fg_svga_0b84] = 1,
	[RW_listh_0714] = 1, [RW_round_06fc] = 1, [RW_kbd_0498] = 1, [RW_kbd_04e8] = 1,
	[RW_kbd_0525] = 1, [RW_misc273c_004e] = 1, [RW_play_067b] = 1, [RW_play_0734] = 1,
	[RW_vector_0165] = 1, [RW_vector_01d5] = 1, [RW_dlg3005_0742] = 1,
	[RW_score_052d] = 1, [RW_turn_000f] = 1, [RW_turn_01ee] = 1, [RW_turn_0255] = 1, [RW_turn_02fe] = 1,
	[RW_turn_03d6] = 1, [RW_turn_05f2] = 1, [RW_turn_0662] = 1, [RW_turn_06b4] = 1,
	[RW_turn_070f] = 1, [RW_ai_35c2_0163] = 1, [RW_gauges_0000] = 1, [RW_gauges_0164] = 1,
	[RW_gauges_0229] = 1, [RW_gauges_0265] = 1, [RW_gauges_032e] = 1, [RW_gauges_036b] = 1,
	[RW_misc3965_000e] = 1, [RW_misc3965_02dd] = 1, [RW_misc3965_0329] = 1, [RW_misc3965_0373] = 1,
	[RW_tank_0b04] = 1, [RW_team_0008] = 1, [RW_team_00d7] = 1, [RW_team_0152] = 1,
	[RW_team_018c] = 1, [RW_team_0221] = 1, [RW_team_03ff] = 1, [RW_team_0646] = 1,
	[RW_team_0cbc] = 1, [RW_gfx_util_01df] = 1, [RW_dlg_333b] = 1, [RW_dlg_4d75] = 1,
	[RW_crt_2212] = 1, [RW_crt_45db] = 1, [RW_crt_4cdf] = 1, [RW_crt_4dea] = 1,
	[RW_crt_50d1] = 1, [RW_crt_50f1] = 1, [RW_crt_55cf] = 1, [RW_crt_598c] = 1,
	[RW_ui_play_0002] = 1, [RW_ui_play_02b1] = 1, [RW_list_05f0] = 1, [RW_list_0a38] = 1,
	[RW_list_0a7b] = 1, [RW_list_0bca] = 1, [RW_list_1f9e] = 1, [RW_list_20d0] = 1,
	[RW_list_277a] = 1, [RW_list_2938] = 1, [RW_list_2aee] = 1, [RW_listh_00de] = 1,
	[RW_config_141a] = 1, [RW_cfg_049d] = 1, [RW_extras_000d] = 1, [RW_extras_004f] = 1,
	[RW_extras_00f2] = 1, [RW_extras_013a] = 1, [RW_extras_0169] = 1, [RW_extras_01c5] = 1,
	[RW_extras_01e9] = 1, [RW_extras_023e] = 1, [RW_extras_0930] = 1, [RW_extras_0e45] = 1,
	[RW_extras_0eb7] = 1, [RW_extras_11d5] = 1, [RW_extras_13dd] = 1, [RW_icons_01a3] = 1,
	[RW_teams_ui_000f] = 1, [RW_teams_ui_0091] = 1, [RW_teams_ui_0123] = 1, [RW_teams_ui_041d] = 1,
	[RW_unused2492_0006] = 1, [RW_msgbox_0004] = 1, [RW_msgbox_02dc] = 1, [RW_play_0fe1] = 1,
	[RW_play_1505] = 1, [RW_play_15a0] = 1, [RW_player_06be] = 1,
	[RW_player_1530] = 1, [RW_score_ui_0005] = 1, [RW_score_ui_0070] = 1, [RW_score_ui_0110] = 1,
	[RW_score_ui_02bc] = 1, [RW_score_ui_0350] = 1, [RW_title_0161] = 1, [RW_inventory_0001] = 1,
	[RW_inventory_01c6] = 1, [RW_inventory_0395] = 1, [RW_inventory_06b5] = 1, [RW_inventory_07db] = 1,
	[RW_land_dlg_0025] = 1, [RW_land_dlg_0230] = 1, [RW_land_dlg_035b] = 1, [RW_land_dlg_0390] = 1,
	[RW_dlg_26c2] = 1,
	[RW_list_132c] = 1, [RW_fx_flight_000a] = 1, [RW_fx_flight_0120] = 1, [RW_fx_flight_014d] = 1,
	[RW_fx_flight_017f] = 1, [RW_fx_flight_02a7] = 1, [RW_fx_flight_0307] = 1, [RW_fx_flight_03f1] = 1,
	[RW_fx_flight_05f8] = 1, [RW_fx_flight_0665] = 1, [RW_fx_trail_0009] = 1, [RW_fx_misc_014e] = 1,
	[RW_fx_beam_0000] = 1, [RW_weapon_fx_0016] = 1, [RW_weapon_fx_00d8] = 1, [RW_weapon_fx_01fe] = 1,
	[RW_weapon_fx_0516] = 1, [RW_fx_26e5_0009] = 1, [RW_fx_26e5_0239] = 1, [RW_fx_26e5_041b] = 1,
	[RW_fx_27f6_000b] = 1, [RW_fx_27f6_007a] = 1, [RW_fx_27f6_013e] = 1, [RW_fx_27f6_01a0] = 1,
	[RW_fx_27f6_0757] = 1, [RW_fx_27f6_076c] = 1, [RW_fx_27f6_0861] = 1, [RW_options_0009] = 1,
	[RW_options_02fd] = 1, [RW_options_03eb] = 1, [RW_options_041d] = 1, [RW_fx_3086_000d] = 1,
	[RW_fx_3086_0111] = 1, [RW_fx_3086_01c1] = 1, [RW_fx_3086_03bd] = 1, [RW_fx30cd_0003] = 1,
	[RW_fx30cd_027b] = 1, [RW_misc3cbc_0000] = 1, [RW_snd_0002] = 1,
	[RW_round_0a90] = 1, [RW_main_0e84] = 1, [RW_sliders_000c] = 1, [RW_sliders_002e] = 1,
	[RW_sliders_00b2] = 1, [RW_sliders_0436] = 1, [RW_sliders_059a] = 1, [RW_sliders_0650] = 1,
	[RW_save_dlg_000f] = 1, [RW_save_dlg_008b] = 1, [RW_save_dlg_00b6] = 1, [RW_save_dlg_0119] = 1,
	[RW_save_dlg_012e] = 1, [RW_save_dlg_033a] = 1, [RW_save_dlg_0686] = 1, [RW_score_0001] = 1,
	[RW_title_0066] = 1, [RW_cfg_text_05c6] = 1, [RW_dlg_39b5] = 1,
	[RW_round_2487] = 1, [RW_land_07c4] = 1, [RW_main_06aa] = 1, [RW_dlg3005_01f0] = 1,
	[RW_dlg3005_024c] = 1, [RW_dlg3005_029a] = 1, [RW_dlg3005_067b] = 1, [RW_dlg3005_06d4] = 1,
	[RW_crt_49f1] = 1, [RW_fmt_039d] = 1, [RW_fmt_0413] = 1,
	[RW_kbd_012e] = 1, [RW_player_04bf] = 1, [RW_player_05a2] = 1, [RW_save_dlg_04ab] = 1,
	[RW_timer_0000] = 1,
	[RW_dlg3005_0031] = 1, [RW_shields_03d4] = 1, [RW_inventory_0283] = 1, [RW_tank_095c] = 1,
	[RW_crt_1701] = 1, [RW_crt_175b] = 1, [RW_crt_1d6f] = 1, [RW_crt_222e] = 1, [RW_crt_231d] = 1, [RW_crt_2cfb] = 1, [RW_crt_5fef] = 1, [RW_crt_6031] = 1, [RW_crt_640b] = 1, [RW_lists_2caa] = 1, [RW_comments_004d] = 1, [RW_comments_06a5] = 1, [RW_extras_067f] = 1, [RW_extras_076e] = 1, [RW_firewall_005f] = 1, [RW_land_0cca] = 1, [RW_main_133b] = 1, [RW_team_09e2] = 1, [RW_timer_0049] = 1, [RW_dlg_4c20] = 1, [RW_overlay_06a8] = 1,
	[RW_round_1a3b] = 1, [RW_physics_099c] = 1, [RW_shop_02f2] = 1, [RW_team_0c02] = 1, [RW_team_0de6] = 1,
};
static int rw_inside, check_every;

/*
 * What a caller can see of a function (stage 25). A function that starts as
 * Borland's C functions do (push bp; mov bp, sp, or enter) follows the C
 * calling convention: its callers see its result in AX (and DX), and SI, DI,
 * BP, SP, DS and SS as they were, the memory, and the FPU's registers in use;
 * BX, CX, ES, the flags, the stack below the stack pointer and the count of
 * instructions it ran are its own. The checks compare that much for those
 * (rw_cconv), and everything for the runtime's helpers that pass values in
 * other registers or in the flags. No check compares instruction counts: the
 * host's C library (src/rw_libc.c) does in its own way what the game's
 * runtime did in its.
 */
static uint8_t rw_cconv[RW_COUNT];
int lib_check_window(int what, uint16_t *seg, uint16_t *off, uint32_t *len);
int lib_due(void);

/* the runtime's routines that src/rw_libc.c does on the host's C library:
 * what the original calls inside them doesn't happen there, so they and what
 * runs inside them are left out of the trace, in both runs, and they are
 * checked against the original from the same state (rw_check) instead */
static uint8_t rw_hostlib[RW_COUNT] = {
	[RW_crt_5902] = 2, [RW_crt_584d] = 4, [RW_crt_579f] = 4, [RW_crt_581d] = 4, [RW_crt_58c1] = 4,
	[RW_crt_57de] = 3, [RW_crt_4d07] = 5, [RW_crt_4d2b] = 4, [RW_crt_4d51] = 4, [RW_crt_21b2] = 1,
	[RW_crt_21e2] = 1, [RW_crt_5754] = 4, [RW_crt_577a] = 5,
}; /* and how many words of arguments they take (before sprintf's own): in C
    * those are the called function's, which Borland's printf engine moves
    * along as it writes, so the checks leave them out */
/* sprintf and vsprintf return an int: the DX Borland's engine leaves is a
 * leftover of its last conversion, which the host's leaves 0 */
/* the bytes of arguments a function reads (tools/rw_args.py): its trace
 * compares those on its start, and not the caller's stack past them, which
 * can hold what the original's C library routines left there or what the
 * caller hasn't written yet (dead) */
static const uint8_t rw_argb[RW_COUNT] = {
#include "rw_args.h"
};
/* AX (1) and DX (2) that a function that isn't a C function sets before it
 * reads them (tools/rw_args.py --in): not compared on its start */
static const uint8_t rw_notin[RW_COUNT] = {
#include "rw_notin.h"
};
/* AX (1) and DX (2) not compared on a return: 0110:15cd and the game's
 * interrupt handlers put back the registers of the code they interrupted,
 * which can be what an earlier routine of the host's C library or of
 * src/game_math.c left there instead of the original's (DX, in the BIOS's
 * keyboard wait) */
static const uint8_t rw_notout[RW_COUNT] = { [RW_crt_15cd] = 2, [RW_timer_0000] = 3, [RW_kbd_012e] = 3 };
/* the same on a start: the game's timer and keyboard interrupt handlers
 * (3c69:0000, 22f6:012e, which the save session reaches) start with the
 * interrupted code's registers and put them back */
static const uint8_t rw_intr[RW_COUNT] = { [RW_timer_0000] = 3, [RW_kbd_012e] = 3 };
/* C functions that return nothing (src/game_io.c, src/game_draw.c): their AX
 * and DX on a return are leftovers, not compared */
static const uint8_t rw_void[RW_COUNT] = { [RW_crt_17bd] = 1, [RW_crt_17d4] = 1, [RW_coord_0019] = 1,
	                                    [RW_player_0718] = 1 };
static uint8_t rw_ret16[RW_COUNT] = { [RW_crt_5754] = 1, [RW_crt_577a] = 1, [RW_r250] = 1, [RW_random] = 1,
	                              [RW_rand] = 1, [RW_crt_4fb5] = 1, [RW_crt_4dea] = 1, [RW_crt_2212] = 1,
	                              [RW_crt_55cf] = 1, [RW_crt_3fd3] = 1, [RW_crt_42fb] = 1, [RW_crt_4332] = 1,
	                              [RW_player_1606] = 1, [RW_player_1648] = 1, [RW_player_06e9] = 1, [RW_tank_0ad4] = 1 };
/* the runtime's helpers done as real C functions (src/game_math.c) that
 * leave registers or flags other than their results as their own: the long
 * multiply its CX (a partial product) and its flags, float to long its flags
 * (bit 1 << register, RW_FLAGS for the flags); for them, as for a C
 * function, the stack below the stack pointer is dead */
#define RW_FLAGS 0x100
static const uint16_t rw_clobber[RW_COUNT] = {
	[RW_lxmul] = 1 << R_CX | RW_FLAGS, [RW_lxmul_near] = 1 << R_CX | RW_FLAGS, [RW_ftol] = RW_FLAGS,
	[RW_lxlsh] = 1 << R_BX | 1 << R_CX | RW_FLAGS, [RW_lxrsh] = 1 << R_BX | 1 << R_CX | RW_FLAGS,
	[RW_lxursh] = 1 << R_BX | 1 << R_CX | RW_FLAGS, [RW_crt_1816] = 1 << R_BX | 1 << R_CX | RW_FLAGS,
	[RW_crt_181d] = 1 << R_BX | 1 << R_CX | RW_FLAGS, [RW_crt_182d] = 1 << R_BX | 1 << R_CX | RW_FLAGS,
};
static int trace_quiet = -1;
int rw_direct_off;
static const char *stack_names;
static FILE *stack_f;
static uint8_t stack_on[RW_COUNT];
#define STACK_SEEN 0x80
static uint8_t stack_before[RW_COUNT][STACK_SEEN + 1];

void rw_stack_check(const char *names, const char *log_file)
{
	stack_names = names;
	if (log_file && !(stack_f = fopen(log_file, "w")))
		fprintf(stderr, "can't write %s\n", log_file);
	rw_direct_off = 1;
}

static int name_listed(const char *list, const char *name)
{
	size_t n = strlen(name);
	const char *p = list;
	while ((p = strstr(p, name))) {
		if ((p == list || p[-1] == ',') && (p[n] == ',' || !p[n]))
			return 1;
		p += n;
	}
	return 0;
}

/* --stack-check: the stack below the stack pointer as a listed function
 * starts (what is there before its call) and as it returns */
static uint64_t stack_n[RW_COUNT];

static void stack_seen(int id, char what)
{
	uint16_t sp;
	int k;
	if (!stack_f || !stack_on[id])
		return;
	if (what == 'E') {
		sp = (uint16_t)(rSP + 4); /* the caller's stack pointer, with its words */
		for (k = 1; k <= STACK_SEEN; k++)
			stack_before[id][k] = rd8(LIN(sSS, (uint16_t)(sp - k)));
		return;
	}
	{
		static const char hex[] = "0123456789abcdef";
		char line[STACK_SEEN * 5 + 8], *p = line;
		uint8_t now[STACK_SEEN + 1];
		for (k = 1; k <= STACK_SEEN; k++)
			now[k] = rd8(LIN(sSS, (uint16_t)(rSP - k)));
		fprintf(stack_f, "%s %llu", rw_tab[id].name, (unsigned long long)++stack_n[id]);
		for (k = 1; k <= STACK_SEEN; k++)
			if (now[k] != stack_before[id][k]) {
				*p++ = ' ';
				if (k > 15)
					*p++ = hex[k >> 4];
				*p++ = hex[k & 15];
			}
		*p++ = ' ', *p++ = '|';
		for (k = 1; k <= STACK_SEEN; k++)
			*p++ = hex[now[k] >> 4], *p++ = hex[now[k] & 15];
		*p++ = '\n';
		fwrite(line, 1, (size_t)(p - line), stack_f);
	}
}
static int rw_in_check; /* a rewrite running in rw_check: what it calls isn't checked again */

int rw_checking(void)
{
	return rw_in_check;
}
static FILE *trace_f;
static uint64_t trace_run = 0xcbf29ce484222325ull, trace_n[RW_COUNT];
static int rw_rewrite = 1, rw_skip;

static int sig_ok(uint16_t cs, uint16_t ip, const char *sig)
{
	uint32_t a = LIN(cs, ip);
	char *end;
	while (*sig) {
		unsigned long b = strtoul(sig, &end, 16);
		if (end == sig || mem[a++] != (uint8_t)b)
			return 0;
		sig = end;
		while (*sig == ' ')
			sig++;
	}
	return 1;
}

void rw_init(int on, int check, const char *trace_file)
{
	int i, n = 0;
	for (i = 0; stack_names && i < RW_COUNT; i++)
		if (name_listed(stack_names, rw_tab[i].name))
			rw_calls_out[i] = stack_on[i] = 1;
	for (i = 0; i < RW_COUNT; i++) {
		rw_ok[i] = (uint8_t)sig_ok(rw_tab[i].cs, rw_tab[i].ip, rw_tab[i].sig);
		rw_cconv[i] = !strncmp(rw_tab[i].sig, "55 8b ec", 8) || !strncmp(rw_tab[i].sig, "c8 ", 3) ||
		              i == RW_rand; /* Borland's rand(), a C function with no frame */
		if (rw_ok[i])
			n++;
		else
			LOG("rewrite: %s at %04x:%04x does not match this SCORCH.EXE, left to the original code",
			    rw_tab[i].name, rw_tab[i].cs, rw_tab[i].ip);
	}
	check_every = check > 0 ? check : 0;
	if (trace_file && !(trace_f = fopen(trace_file, "w")))
		LOG("rewrite: can't write %s", trace_file);
	rw_rewrite = on;
	rw_on = (on || trace_f || stack_f) && n > 0;
	LOG("rewritten functions: %s (%d of %d usable)%s%s", on && n ? "on" : "off", n, RW_COUNT,
	    on && n && check_every ? ", checked against the original" : "", trace_f ? ", traced" : "");
}

void rw_libc_stats(void);
void rw_stats(void)
{
	int i;
	rw_libc_stats();
	for (i = 0; i < RW_COUNT; i++)
		if (rw_calls[i] && rw_calls_out[i] && !rw_hostlib[i])
			LOG("rewrite %-12s %llu calls, %llu left to the original, traced (calls other functions)",
			    rw_tab[i].name, (unsigned long long)rw_calls[i], (unsigned long long)rw_back[i]);
		else if (rw_calls[i])
			LOG("rewrite %-12s %llu calls, %llu left to the original, %llu checked against the original "
			    "(%llu of them over all memory), %llu different",
			    rw_tab[i].name, (unsigned long long)rw_calls[i], (unsigned long long)rw_back[i],
			    (unsigned long long)rw_checked[i], (unsigned long long)rw_full[i], (unsigned long long)rw_bad[i]);
	if (stack_f) {
		fclose(stack_f);
		stack_f = NULL;
	}
	if (trace_f) {
		fprintf(trace_f, "end run %016llx\n", (unsigned long long)trace_run);
		fclose(trace_f);
	}
	trace_f = NULL;
}

/* ---- checking against the original ----------------------------------------------------------- */

void *vga_native_state(size_t *n);
void poll_state(uint64_t *ns, uint64_t *looks, int restore);

static uint8_t *mem_a, *mem_b, *vga_a, *vga_b;
static size_t mem_cap;

#define BAD(...)                                                                          \
	do {                                                                                  \
		if (rw_bad[id] < 20)                                                              \
			LOG(__VA_ARGS__);                                                             \
		bad = 1;                                                                          \
	} while (0)

static uint16_t flags_of(const Cpu *c)
{
	Cpu t = cpu;
	uint16_t f;
	cpu = *c;
	f = flags_get();
	cpu = t;
	return f;
}

/* data in the game's data segment that a function owns (reads and writes
 * besides its stack frame), compared on every checked call */
static const struct {
	uint16_t off, len, off2, len2;
} rw_owns[RW_COUNT] = {
	[RW_rand] = { 0xc2e6, 4 },
	[RW_r250] = { 0xea12, 2 * 250 + 2 },   /* the table and its index at ec06 */
	[RW_random] = { 0xea12, 2 * 250 + 2 },
	[RW_ground_colours] = { 0xd4e4, 2 + 2 * 16 },  /* the count and the colours */
	[RW_sky_mark] = { 0xecbc, 2 },                  /* the lowest row marked */
	[RW_screen_type_restore] = { 0x5110, 2, 0x623c, 0x624e + 2 - 0x623c }, /* the sky type, kept aside */
	[RW_screen_save_drawing] = { 0x621c, 0x20 },
	[RW_fg_line_0007] = { 0x99fe, 4 }, /* the current position, which lineto starts from */
	[RW_fg_line_0d7e] = { 0x99fe, 4 }, /* the same, which its end (shared with lineto) sets */
};

/* the stack around the stack pointer that a call may write: its frame below,
 * the return address and arguments above */
#define STACK_BELOW 256
#define STACK_ABOVE 16

/* up to six runs of bytes in memory (each part of a segment split where its
 * offsets wrap around) */
typedef struct {
	uint32_t addr[6];
	uint16_t len[6];
	int n;
	uint8_t val[STACK_BELOW + STACK_ABOVE + 0x10000 + 2 * 250 + 2];
} Window;

static void win_add(Window *w, uint16_t seg, uint16_t off, uint32_t len)
{
	uint32_t used = 0;
	int k;
	for (k = 0; k < w->n; k++)
		used += w->len[k];
	if (used + len > sizeof w->val) { /* a list entry too big for the buffer */
		fprintf(stderr, "rewrite: owned data of %u bytes too big to check\n", (unsigned)len);
		abort();
	}
	while (len) {
		uint32_t part = 0x10000u - off < len ? 0x10000u - off : len;
		w->addr[w->n] = LIN(seg, off);
		w->len[w->n++] = (uint16_t)part;
		off = (uint16_t)(off + part);
		len -= part;
	}
}

static void win_addrs(Window *w, int id)
{
	w->n = 0;
	if (rw_hostlib[id]) /* the return address and its arguments, which the
	                       * original may move along: put back, not compared */
		win_add(w, sSS, rSP, 4 + 2 * rw_hostlib[id]);
	else if (rw_cconv[id] || rw_clobber[id]) /* a C function's frame below the stack pointer is
	                                           * dead, and so is a real C helper's */
		win_add(w, sSS, rSP, STACK_ABOVE);
	else
		win_add(w, sSS, (uint16_t)(rSP - STACK_BELOW), STACK_BELOW + STACK_ABOVE);
	if (rw_owns[id].len)
		win_add(w, sDS, rw_owns[id].off, rw_owns[id].len);
	if (rw_owns[id].len2)
		win_add(w, sDS, rw_owns[id].off2, rw_owns[id].len2);
	if (rw_hostlib[id]) {
		/* what the host's C library routine writes (src/rw_libc.c) */
		static const uint8_t what[RW_COUNT] = {
			[RW_crt_584d] = 1, [RW_crt_579f] = 2, [RW_crt_4d07] = 3, [RW_crt_4d2b] = 4,
			[RW_crt_4d51] = 4, [RW_crt_5754] = 5, [RW_crt_577a] = 5,
		};
		uint16_t seg, off;
		uint32_t len;
		if (lib_check_window(what[id], &seg, &off, &len))
			win_add(w, seg, off, len);
	}
}

static void win_read(Window *w)
{
	int k, o = 0;
	for (k = 0; k < w->n; o += w->len[k++])
		memcpy(w->val + o, mem + w->addr[k], w->len[k]);
}

static void win_write(const Window *w)
{
	int k, o = 0;
	for (k = 0; k < w->n; o += w->len[k++])
		memcpy(mem + w->addr[k], w->val + o, w->len[k]);
}

/* the first byte where memory differs from the window's copy, or -1 */
static long win_diff(const Window *w, uint32_t *addr)
{
	int k, o = 0;
	uint32_t i;
	for (k = 0; k < w->n; o += w->len[k++])
		for (i = 0; i < w->len[k]; i++)
			if (mem[w->addr[k] + i] != w->val[o + i]) {
				*addr = w->addr[k] + i;
				return o + (long)i;
			}
	return -1;
}

static Window win_a, win_b;

/* Runs the rewrite, then the original from the same state, and compares what
 * a caller can see (rw_cconv): registers, flags, the FPU's registers in use,
 * looks at the time, the stack above the stack pointer and the data the
 * function owns; with full, also all of the
 * memory and the picture. The game goes on from the original's result. */
static int rw_check(int id, int full)
{
	size_t vn = 0, fn_n, n = full ? nheap_top() : 0, i;
	uint8_t *vs = full ? vga_native_state(&vn) : NULL;
	uint8_t *fs = fpu_state(&fn_n);
	static uint8_t fpu_a[256];
	uint64_t fpu_b;
	int c = rw_cconv[id];
	uint32_t dead_lo, dead_hi;
	Cpu cpu_a, cpu_b;
	uint64_t ns_a, looks_a, ns_b, looks_b, ns_c, looks_c, deadline;
	CompiledFn orig = compiled_lookup(rw_tab[id].cs, rw_tab[id].ip);
	int r, bad = 0;

	if (!orig || fn_n > sizeof fpu_a)
		return 0;
	if (n > mem_cap) {
		free(mem_a);
		free(mem_b);
		mem_a = malloc(n);
		mem_b = malloc(n);
		mem_cap = n;
	}
	if (full && !vga_a) {
		vga_a = malloc(vn);
		vga_b = malloc(vn);
	}
	/* the state before; then the rewrite's result */
	win_addrs(&win_a, id);
	win_b.n = win_a.n;
	memcpy(win_b.addr, win_a.addr, sizeof win_a.addr);
	memcpy(win_b.len, win_a.len, sizeof win_a.len);
	win_read(&win_a);
	if (full) {
		memcpy(mem_a, mem, n);
		memcpy(vga_a, vs, vn);
	}
	memcpy(fpu_a, fs, fn_n);
	cpu_a = cpu;
	poll_state(&ns_a, &looks_a, 0);
	rw_in_check++;
	r = rw_tab[id].fn();
	rw_in_check--;
	if (!r)
		return 0; /* left to the original, nothing changed */
	win_read(&win_b);
	if (full) {
		memcpy(mem_b, mem, n);
		memcpy(vga_b, vs, vn);
	}
	fpu_b = fpu_live_hash(!c);
	cpu_b = cpu;
	poll_state(&ns_b, &looks_b, 0);
	/* back to the state before, and the original from there, with no
	 * interrupts until it returns (the rewrite took none either) */
	win_write(&win_a);
	if (full) {
		memcpy(mem, mem_a, n);
		memcpy(vs, vga_a, vn);
	}
	memcpy(fs, fpu_a, fn_n);
	cpu = cpu_a;
	poll_state(&ns_a, &looks_a, 1);
	deadline = cpu.deadline;
	cpu.deadline = UINT64_MAX;
	rw_inside = 1;
	orig();
	rw_inside = 0;
	cpu.deadline = deadline;
	rw_checked[id]++;
	if (full)
		rw_full[id]++;
	if (cpu.bail) {
		LOG("rewrite check %s: the original handed over to the interpreter, not compared", rw_tab[id].name);
		return 1;
	}
	poll_state(&ns_c, &looks_c, 0);
	for (r = 0; r < 8; r++)
		if (cpu.r[r].w != cpu_b.r[r].w && (!c || (r != R_BX && r != R_CX)) && (!rw_ret16[id] || r != R_DX) &&
		    (!rw_void[id] || (r != R_AX && r != R_DX)) &&
		    !(rw_clobber[id] & (1 << r)))
			BAD("rewrite check %s: register %d is %04x, the rewrite left %04x", rw_tab[id].name, r, cpu.r[r].w,
			    cpu_b.r[r].w);
	for (r = 0; r < 6; r++)
		if (cpu.s[r] != cpu_b.s[r] && (!c || r != S_ES))
			BAD("rewrite check %s: segment %d is %04x, the rewrite left %04x", rw_tab[id].name, r, cpu.s[r],
			    cpu_b.s[r]);
	if (cpu.ip != cpu_b.ip)
		BAD("rewrite check %s: returns to %04x, the rewrite to %04x", rw_tab[id].name, cpu.ip, cpu_b.ip);
	if (!c && !(rw_clobber[id] & RW_FLAGS) && (flags_get() & 0x8d5) != (flags_of(&cpu_b) & 0x8d5))
		BAD("rewrite check %s: the flags are %03x, the rewrite left %03x", rw_tab[id].name, flags_get() & 0x8d5,
		    flags_of(&cpu_b) & 0x8d5);
	if (looks_c != looks_b || ns_c != ns_b)
		BAD("rewrite check %s: %llu looks at the time, the rewrite made %llu", rw_tab[id].name,
		    (unsigned long long)(looks_c - looks_a), (unsigned long long)(looks_b - looks_a));
	if (fpu_live_hash(!c) != fpu_b)
		BAD("rewrite check %s: the FPU differs", rw_tab[id].name);
	if (rw_hostlib[id]) /* its arguments are its own: as the original left them */
		memcpy(win_b.val + 4, mem + win_b.addr[0] + 4, 2 * rw_hostlib[id]);
	{
		uint32_t at;
		long k = win_diff(&win_b, &at);
		if (k >= 0)
			BAD("rewrite check %s: memory %05lx is %02x, the rewrite left %02x", rw_tab[id].name, (unsigned long)at,
			    mem[at], win_b.val[k]);
	}
	/* a C function's stack below where it was called is dead */
	dead_lo = c || rw_clobber[id] ? LIN(cpu_a.s[S_SS], 0) : 0;
	dead_hi = c || rw_clobber[id] ? LIN(cpu_a.s[S_SS], cpu_a.r[R_SP].w + (rw_hostlib[id] ? 4 + 2 * rw_hostlib[id] : 0)) : 0;
	for (i = 0; i < n; i++)
		if (mem[i] != mem_b[i] && (i < dead_lo || i >= dead_hi)) {
			BAD("rewrite check %s: memory %05lx is %02x, the rewrite left %02x", rw_tab[id].name, (unsigned long)i,
			    mem[i], mem_b[i]);
			break;
		}
	for (i = 0; i < vn; i++)
		if (vs[i] != vga_b[i]) {
			BAD("rewrite check %s: picture state byte %lu is %02x, the rewrite left %02x", rw_tab[id].name,
			    (unsigned long)i, vs[i], vga_b[i]);
			break;
		}
	if (bad)
		rw_bad[id]++;
	return 1;
}

/* ---- functions that call others: traced, not run twice ------------------------------------ */

/*
 * A rewrite that calls other functions can't be run twice from the same state
 * (the callees draw, play sounds, draw random numbers ...), so it is checked
 * another way: --rewrite-trace FILE writes the machine's state as each such
 * function starts and returns, and the same run with --no-rewrite (where the
 * hooks still write the trace but run the original) has to give the same
 * file, line for line. With --no-rewrite the original runs through rw_skip:
 * its translated code starts with the hook, which then lets it run. A shot's
 * flight calls its functions millions of times, so not every line is written:
 * the running checksum on each line covers all of them before it, and the
 * file's last line all of them.
 */

static uint64_t hash_bytes(uint64_t h, uint32_t a, uint32_t n)
{
	static uint8_t tmp[0x10000];
	const uint8_t *m = mv_bytes(a, n, tmp); /* the data segment where it is (mv.h) */
	uint32_t i;
	for (i = 0; i < n; i++)
		h = (h ^ m[i]) * 0x100000001b3ull;
	return h;
}

static uint64_t hash_seg(uint64_t h, uint16_t seg, uint16_t off, uint32_t n)
{
	while (n) {
		uint32_t part = 0x10000u - off < n ? 0x10000u - off : n;
		h = hash_bytes(h, LIN(seg, off), part);
		off = (uint16_t)(off + part);
		n -= part;
	}
	return h;
}

/* every start and return goes into one running checksum (run); the first
 * TRACE_ALL of each function's starts and returns, and then every
 * TRACE_EVERY-th, are also written out whole */
#define TRACE_ALL 4000
#define TRACE_EVERY 4096

static uint64_t hash_mix(uint64_t h, uint64_t v)
{
	int i;
	for (i = 0; i < 8; i++, v >>= 8)
		h = (h ^ (v & 0xff)) * 0x100000001b3ull;
	return h;
}

static uint16_t ent_sp[256]; /* the stack pointer at each traced start */
static unsigned ent_n;

static void trace(int id, char what)
{
	uint64_t ns, looks, h = 0xcbf29ce484222325ull, f;
	int all, c = rw_cconv[id];
	uint16_t ax, dx;
	uint64_t n;
	stack_seen(id, what);
	if (!trace_f)
		return;
	if (trace_quiet >= 0)
		return;
	poll_state(&ns, &looks, 0);
	/* the stack from the stack pointer up: the return address and the
	 * arguments the function reads (rw_argb; below the stack pointer and
	 * past them is dead), on a return the same arguments; and the FPU's
	 * registers in use */
	if (what == 'E') {
		ent_sp[ent_n++ & 255] = rSP;
		h = hash_seg(h, sSS, rSP, 4 + rw_argb[id]);
	} else {
		uint16_t sp0 = ent_sp[--ent_n & 255];
		if (!c) /* a C function's arguments are its own; a helper can
		         * leave results in its (where they were, whether it
		         * took them off or not) */
			h = hash_seg(h, sSS, (uint16_t)(sp0 + 4), rw_argb[id]);
	}
	f = fpu_live_hash(0);
	trace_run = hash_mix(trace_run, ((uint64_t)id << 8) | (uint8_t)what);
	/* BX, CX, ES and the flags are left out for every function: they can
	 * hold what a routine of the host's C library left, which the original
	 * routine left otherwise, and that code before the call had no use for;
	 * the functions that pass values in them are checked against the
	 * original from the same state instead (rw_check). A C function's AX and
	 * DX on its start are the same kind of leftovers, and so is its DX on
	 * return where it returns an int (only a long or a far pointer has its
	 * high half there, which the trace can't tell). */
	ax = ((what == 'E' ? rw_notin[id] | rw_intr[id] : rw_notout[id]) & 1) ? 0 : rAX;
	dx = ((what == 'E' ? rw_notin[id] | rw_intr[id] : rw_notout[id]) & 2) ? 0 : rDX;
	trace_run = hash_mix(trace_run, ((uint64_t)sCS << 48) | ((uint64_t)cpu.ip << 32) |
	                                        (!c ? ((uint64_t)ax << 16) | dx : what == 'X' && !rw_void[id] ? (uint64_t)rAX << 16 : 0));
	trace_run = hash_mix(trace_run, ((uint64_t)rSI << 48) | ((uint64_t)rDI << 32) | ((uint64_t)rBP << 16) | rSP);
	trace_run = hash_mix(trace_run, ((uint64_t)sDS << 16) | sSS);
	trace_run = hash_mix(trace_run, h);
	trace_run = hash_mix(trace_run, f);
	if (what == 'X')
		trace_run = hash_mix(trace_run, looks);
	n = ++trace_n[id];
	all = n <= TRACE_ALL || n % TRACE_EVERY == 0;
	if (!all)
		return;
	/* on a written return, also the game's data segment */
	if (what == 'X')
		h = hash_seg(h, sDS, 0, 0x10000);
	fprintf(trace_f, "%s %c %llu cs:ip %04x:%04x", rw_tab[id].name, what, (unsigned long long)n, sCS, cpu.ip);
	if (!c)
		fprintf(trace_f, " ax %04x dx %04x", ax, dx);
	else if (what == 'X' && !rw_void[id])
		fprintf(trace_f, " ax %04x", rAX);
	fprintf(trace_f, " si %04x di %04x bp %04x sp %04x ds %04x ss %04x", rSI, rDI, rBP, rSP, sDS, sSS);
	if (what == 'X')
		fprintf(trace_f, " looks %llu", (unsigned long long)looks);
	fprintf(trace_f, " fpu %016llx mem %016llx run %016llx\n", (unsigned long long)f, (unsigned long long)h,
	        (unsigned long long)trace_run);
}


/* run the original's translated code from its hook */
static int run_original(int id)
{
	CompiledFn orig = compiled_lookup(rw_tab[id].cs, rw_tab[id].ip);
	if (!orig)
		return 0;
	rw_skip = id + 1;
	orig();
	return 1;
}

int rw_run(int id)
{
	if (rw_skip == id + 1) {
		rw_skip = 0;
		return 0;
	}
	if (!rw_ok[id] || rw_inside)
		return 0;
	if (rw_hostlib[id]) {
		int q = trace_quiet, r;
		trace_quiet = id;
		rw_calls[id]++;
		if (!rw_rewrite) {
			r = run_original(id);
		} else if (unlikely(check_every) && !rw_in_check) {
			/* with an interrupt due the original runs, which takes it
			 * where it would (rw_check runs the original without) */
			if (lib_due())
				r = run_original(id);
			else
				r = rw_check(id, rw_calls[id] <= 100 || rw_calls[id] % (uint64_t)check_every == 0);
			if (!r)
				rw_back[id]++;
		} else {
			r = rw_tab[id].fn();
			if (!r) {
				rw_back[id]++;
				r = run_original(id);
			}
		}
		trace_quiet = q;
		return r;
	}
	if (!rw_rewrite && !rw_calls_out[id])
		return 0; /* --no-rewrite: nothing to trace */
	if (rw_calls_out[id]) {
		/* traced, not run twice */
		rw_calls[id]++;
		trace(id, 'E');
		if (id == RW_main_001d && rw_rewrite && !check_every) {
			/* the game's main(): its data segment (mv.h) lives natively
			 * while it runs */
			int done;
			mv_start();
			done = rw_tab[id].fn();
			mv_stop();
			if (!done) {
				rw_back[id]++;
				if (!run_original(id))
					return 0;
			}
		} else if (!rw_rewrite || !rw_tab[id].fn()) {
			if (rw_rewrite)
				rw_back[id]++;
			if (!run_original(id))
				return 0;
		}
		if (!cpu.bail)
			trace(id, 'X');
		return 1;
	}
	rw_calls[id]++;
	if (unlikely(check_every)) {
		/* every call checked; the first 100 of each function and then
		 * every Nth also against all of the memory and the picture */
		int r = rw_check(id, rw_calls[id] <= 100 || rw_calls[id] % (uint64_t)check_every == 0);
		if (!r)
			rw_back[id]++;
		return r;
	}
	if (rw_tab[id].fn())
		return 1;
	rw_back[id]++;
	return 0;
}
