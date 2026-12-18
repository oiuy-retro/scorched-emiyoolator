/*
 * The game's routines that run as native code instead of through the
 * simulated hardware (hal.c). Included more than once: define HAL first.
 *
 *   HAL(name, cs, ip, resume, signature)
 *
 * cs:ip is the routine's address in the loaded game, resume is where the
 * translated code carries on after the native routine (0: it returned to its
 * caller), and signature is the first 16 bytes of the loaded code there. The
 * recompiler adds a hook only where the bytes match, and the runtime checks
 * them again before using any native routine.
 */

/* Borland C runtime: sound(), delay(); the game's nosound() */
HAL(sound, 0x0110, 0xa281, 0, "55 8b ec 56 57 8b 5e 06 b8 dd 34 ba 12 00 3b d3")
HAL(nosound, 0x4681, 0x0168, 0, "c8 02 00 00 ba 61 00 ec b4 00 89 46 fe 8a 46 fe")
HAL(delay, 0x0110, 0x9af6, 0, "55 8b ec 83 ec 06 56 57 e8 a6 ff 89 46 fa 33 d2")

/* Borland C runtime: the far heap (nheap.c). malloc(unsigned) and
 * farmalloc(unsigned long), free/farfree(void far *), realloc(void far *,
 * unsigned) and farrealloc(void far *, unsigned long); operator new and
 * delete call these */
HAL(malloc, 0x0110, 0x3340, 0, "55 8b ec 33 d2 8b 46 06 eb 09 55 8b ec 8b 56 08")
HAL(farmalloc, 0x0110, 0x334a, 0, "55 8b ec 8b 56 08 8b 46 06 8b c8 0b ca 56 57 2e")
HAL(free, 0x0110, 0x3236, 0, "55 8b ec 56 57 2e 8c 1e fc 30 8b 56 08 0b d2 74")
HAL(realloc, 0x0110, 0x34a7, 0, "55 8b ec 33 d2 eb 06 55 8b ec 8b 56 0c 8b 46 0a")
HAL(farrealloc, 0x0110, 0x34ae, 0, "55 8b ec 8b 56 0c 8b 46 0a 8b 5e 08 56 57 2e 8c")

/* the game's palette routines (buffer at DGROUP:6862) */
HAL(pal_read, 0x3eab, 0x0006, 0, "55 8b ec 56 57 ba da 03 ec 24 08 75 fb ec 24 08")
HAL(pal_rotate, 0x3eab, 0x003b, 0, "55 8b ec 56 57 2a e4 8a 46 08 2b c9 03 c8 03 c8")
HAL(pal_write, 0x3eab, 0x00db, 0, "55 8b ec 56 57 ba da 03 ec 24 08 75 fb ec 24 08")

/* Fastgraph's drawing primitives, at the code for each kind of screen mode
 * (the routine's entry picks it with a jump table): Mode X (the unchained
 * 256-colour modes) and VESA. The entry, the clipping and the return stay. */
HAL(point_x, 0x49e8, 0x0177, 0x01f1, "8b da 8b ca f7 26 64 b9 d1 eb d1 eb 03 d8 ba c4")
HAL(point_v, 0x49e8, 0x01b6, 0x01f1, "8b da 8b 16 64 b9 f7 e2 03 d8 12 16 f0 9f ff 1e")
HAL(getpixel_x, 0x4925, 0x0145, 0x01b7, "8b da 8b ca 8b 16 64 b9 f7 e2 d1 eb d1 eb 03 d8")
HAL(getpixel_v, 0x4925, 0x0182, 0x01b7, "8b da 8b 16 64 b9 f7 e2 03 d8 12 16 f0 9f ff 1e")
HAL(rect_x, 0x4a7d, 0x022c, 0x04a5, "8b c6 8b df f7 26 64 b9 d1 eb d1 eb 03 d8 53 ba")
HAL(rect_v, 0x4a7d, 0x029a, 0x04a5, "8b c6 8b df 8b 16 64 b9 f7 e2 03 f8 12 16 f0 9f")
/* line from the current position to (x, y): the drawing loops, entered with
 * ax = the upper end's y and si = the rows between the ends */
HAL(line_x, 0x4770, 0x0d7e, 0x1491, "f7 26 64 b9 8b 3e fe 99 8b cf d1 ef d1 ef 03 f8")
HAL(line_v, 0x4770, 0x0f38, 0x1491, "8b 3e 64 b9 f7 e7 8b f8 a1 fe 99 03 f8 12 16 f0")
/* getimage(buf, width, height) and putimage(buf, width, height) at the
 * current position: the copy loops between the picture and a buffer */
HAL(getimage_x, 0x48bd, 0x02cb, 0x0590, "8b 56 0a 89 56 dc 8b 16 64 b9 42 89 56 f0 4a f7")
HAL(getimage_v, 0x48bd, 0x033d, 0x0590, "8b 0e 64 b9 f7 e1 03 d8 12 16 f0 9f 88 56 f4 8b")
HAL(putimage_x, 0x4a0b, 0x043b, 0x06e2, "8b 56 0a 89 56 e2 8b 16 64 b9 89 56 f6 f7 e2 d1")
HAL(putimage_v, 0x4a0b, 0x04b6, 0x06e2, "8b 0e 64 b9 f7 e1 03 d8 12 16 f0 9f 88 56 f2 8b")

/* mode changes and start-up probes */
HAL(dac_load, 0x4adc, 0x0533, 0x0552, "ba da 03 80 3e fc 99 00 74 05 ec a8 08 74 fb fa")
HAL(modex_clear, 0x4adc, 0x0108, 0x011c, "b2 c4 b8 02 0f ef b8 00 a0 8e c0 33 c0 8b f8 b9")
HAL(joy_probe, 0x494d, 0x003e, 0x009c, "fa ee ec 83 c1 08 72 56 32 c4 84 c4 74 f4 fb 83")

/* the game's dialog layout routine: not replaced, but the Hardware dialog gets
 * a Display button first (gamemenu.c; desktop window only) */
HAL(dlg_layout, 0x4029, 0x36db, 0, "55 8b ec 56 57 33 c0 8b f8 8b c8 33 d2 eb 63 8b")

/* the game's list of screen modes (DGROUP:6B66, nine records of 44h bytes,
 * the count at DGROUP:6DCA): where the game reads a record by its number.
 * On the desktop the list goes on past the nine with bigger modes, kept
 * outside the game's data (hal.c); for the game's own nine these leave the
 * original code to run */
HAL(modes_names_cfg, 0x13b5, 0x01c1, 0x01c9, "ff b7 68 6b ff b7 66 6b ff 76 fe ff 76 fc")
HAL(modes_names_save, 0x13b5, 0x1650, 0x1658, "ff b7 68 6b ff b7 66 6b 1e 68 c4 07 ff 76")
HAL(modes_names_arg, 0x24b1, 0x00d5, 0x00dd, "ff b7 68 6b ff b7 66 6b 8b c6 c1 e0 02 c4")
HAL(modes_names_menu, 0x35fd, 0x01f2, 0x01fa, "8b 94 68 6b 8b 84 66 6b 36 89 57 02 36 89")
HAL(modes_fgmode, 0x3f8e, 0x000d, 0x0011, "8b bf a8 6b 83 ff 18 7c 2f 6a 00 9a")
HAL(modes_name_err1, 0x3f8e, 0x0029, 0x0031, "ff b7 68 6b ff b7 66 6b 1e 68 7c 6e 9a")
HAL(modes_name_err2, 0x3f8e, 0x005b, 0x0063, "ff b7 68 6b ff b7 66 6b 1e 68 ab 6e 9a")
HAL(modes_width, 0x3f8e, 0x00ac, 0x00b0, "89 87 6a 6b 9a 09 00")
HAL(modes_height, 0x3f8e, 0x00bd, 0x00c1, "89 87 6c 6b eb 00 5f 5e 5d cb 55 8b ec")
HAL(modes_record, 0x3fb1, 0x0026, 0x002c, "8c 5e fe 89 46 fc c4 5e fc 26 8b 57 18 26 8b 47")
/* the sky's colour for each row, (rows down) * 28 or 29 / (sky height), in
 * 16 bits: past 1129 rows the product overflows (hal.c, big modes) */
HAL(wide_sky1, 0x2dd4, 0x68cf, 0x68d3, "6b c0 1d 99 f7 7e e2 05 78 00 8b d7")
HAL(wide_sky2, 0x33d2, 0x037f, 0x0383, "6b c0 1d 99 f7 3e b8 ec 05 78 00 8b")
HAL(wide_sky3, 0x33d2, 0x0436, 0x043a, "6b c0 1d 99 f7 3e b8 ec ba 1e 00 2b")
HAL(wide_sky4, 0x33d2, 0x054c, 0x0550, "6b c0 09 99 f7 3e b8 ec 05 78 00 8b")
HAL(wide_sky5, 0x33d2, 0x07d6, 0x07da, "6b c0 1c 99 f7 3e b8 ec 05 79 00 8b")
HAL(wide_sky6, 0x33d2, 0x08ef, 0x08f3, "6b c0 1d 99 f7 7e e2 05 78 00 8b d7")
HAL(wide_sky7, 0x33d2, 0x09b0, 0x09b4, "6b c0 1d 99 f7 7e e2 05 78 00 8b d7")
HAL(wide_sky8, 0x33d2, 0x09db, 0x09df, "6b c0 1d 99 f7 3e b8 ec 05 78 00 8b")

/* bigger pieces (scale style "pieces", hal.c): the toolkit's drawing */
HAL(big_point, 0x3f8e, 0x0217, 0, "55 8b ec ff 76 0a 9a 09 00")
HAL(big_hline, 0x3f8e, 0x00c7, 0, "55 8b ec 56 8b 76 0a ff 76 0c")
HAL(big_vline, 0x3f8e, 0x00f2, 0, "55 8b ec 56 8b 76 06 ff 76 0c")
HAL(big_box, 0x3f8e, 0x011d, 0, "c8 02 00 00 56 57 8b 76 06 8b")
HAL(big_save, 0x3fe0, 0x000d, 0, "c8 16 00 00 56 57 8b 7e 06 6a")
HAL(big_txpt1, 0x4699, 0x078d, 0x0794, "ff 1e f4 ee 83 c4 06 ff 46 f8 47 8b")
HAL(big_txpt2, 0x4699, 0x07ff, 0x0806, "ff 1e f4 ee 83 c4 06 ff 46 f8 47 8b")
HAL(big_show, 0x4029, 0x019c, 0, "c8 02 00 00 56 57 8b 76 0a 8b")
HAL(big_mouse_x, 0x45f7, 0x054c, 0x054f, "a1 36 70 26 89 07 c4 5e 0a a1")
HAL(big_mouse_y, 0x45f7, 0x0555, 0x0558, "a1 38 70 26 89 07 83 3e 42 6e")
HAL(big_mouse_set, 0x45f7, 0x0585, 0x0591, "8b 46 06 a3 36 70 8b 46 08 a3")
HAL(big_scr1, 0x4029, 0x2bc5, 0x2bcb, "81 3e 3a ef 2c 01 7d 05 b8 11")
HAL(big_scr2, 0x4029, 0x3a87, 0x3a8d, "81 3e 3a ef d2 00 7d 0c c7 06")
HAL(big_scr3, 0x4029, 0x4cb5, 0x4cb9, "3b 06 3e ef 7e 09 a1 3e ef 2b")
HAL(big_scr4, 0x4029, 0x4cbb, 0x4cbe, "a1 3e ef 2b 46 fa 89 46 fe 8b")
HAL(big_scr5, 0x4029, 0x4cca, 0x4cce, "3b 06 3a ef 7e 09 a1 3a ef 2b")
HAL(big_scr6, 0x4029, 0x4cd0, 0x4cd3, "a1 3a ef 2b 46 f8 89 46 fc 39")
HAL(big_menu_x, 0x35fd, 0x1c68, 0x1c6b, "89 46 c6 1e 68 be 63 9a")
HAL(big_setup_bg, 0x2124, 0x0e9a, 0, "9a 0b 00 27 1a 83 c4 08")
HAL(big_field_top, 0x234a, 0x02fb, 0x02fe, "a3 40 ef 90 0e e8 05 00")
HAL(big_status_top, 0x29c5, 0x0cc8, 0x0ccb, "a1 40 ef 05 f8 ff 50 a1")
HAL(big_status_w, 0x29c5, 0x0ccf, 0x0cd2, "a1 3e ef 05 fb ff 50 ff")
HAL(big_wind1, 0x234a, 0x0231, 0x0235, "8b 16 3e ef 2b d0 83 c2")
HAL(big_wind2, 0x234a, 0x0240, 0x0243, "a1 40 ef 05 05 00 a3 e2")
HAL(big_wind3, 0x234a, 0x0270, 0x0273, "a1 3e ef 05 f1 ff 8b f0")
HAL(big_wind4, 0x234a, 0x0283, 0x0286, "a1 40 ef 03 c7 05 0a 00")
HAL(big_wind5, 0x234a, 0x0294, 0x0297, "a1 40 ef 05 0a 00 2b c7")
HAL(big_getpixel, 0x4925, 0x0007, 0, "55 8b ec 8b 56 06 8b 46")
HAL(big_title_on, 0x35fd, 0x1ddb, 0, "81 3e 3a ef c8 00 7d 07")
HAL(big_title_off, 0x35fd, 0x1fcf, 0, "8b 56 cc 8b 46 ca 89 56")
HAL(big_msg_on, 0x33d2, 0x0285, 0, "c7 46 ee 2a 00 ff 36 16")
HAL(big_msg_off, 0x33d2, 0x0323, 0, "8b 1e 10 51 83 fb 06 76")
HAL(big_start_on, 0x24b1, 0x045e, 0, "c7 46 f6 78 00 8b 46 f6")
HAL(big_start_off, 0x24b1, 0x04bb, 0, "90 0e e8 a1 0b 83 3e f6")
HAL(big_footer_h, 0x35fd, 0x1cb4, 0x1cb6, "2b d0 52 a1 3e ef")
HAL(big_footer_w, 0x35fd, 0x1c81, 0x1c83, "3b c2 7e 05 c7 46")
HAL(big_shop_on, 0x2dd4, 0x1304, 0, "1e 68 10 ec 9a ca 01")
HAL(big_shop_off, 0x2dd4, 0x130d, 0, "83 c4 04 8b 46 de")
HAL(big_mclamp1, 0x45f7, 0x00c2, 0x00c5, "a1 3e ef d1 f8 a3")
HAL(big_mclamp2, 0x45f7, 0x00ca, 0x00cd, "a1 3a ef d1 f8 a3")
HAL(big_mclamp3, 0x45f7, 0x030f, 0x0312, "a1 3e ef 2b 06 f2")
HAL(big_mclamp4, 0x45f7, 0x031b, 0x031e, "a1 3e ef 2b 06 f2")
HAL(big_mclamp5, 0x45f7, 0x0325, 0x0328, "a1 3a ef 2b 06 f4")
HAL(big_mclamp6, 0x45f7, 0x0331, 0x0334, "a1 3a ef 2b 06 f4")
HAL(big_mclamp7, 0x45f7, 0x04f7, 0x04fa, "a1 3e ef 2b 06 f2")
HAL(big_mclamp8, 0x45f7, 0x0503, 0x0506, "a1 3e ef 2b 06 f2")
HAL(big_mclamp9, 0x45f7, 0x050d, 0x0510, "a1 3a ef 2b 06 f4")
HAL(big_mclamp10, 0x45f7, 0x0519, 0x051c, "a1 3a ef 2b 06 f4")
HAL(big_mclamp11, 0x45f7, 0x05af, 0x05b2, "a1 3e ef 2b 06 f2")
HAL(big_mclamp12, 0x45f7, 0x05bc, 0x05bf, "a1 3e ef 2b 06 f2")
HAL(big_mclamp13, 0x45f7, 0x05c6, 0x05c9, "a1 3a ef 2b 06 f4")
HAL(big_mclamp14, 0x45f7, 0x05d3, 0x05d6, "a1 3a ef 2b 06 f4")
HAL(big_blast, 0x24b1, 0x10f7, 0x10f9, "33 f6 eb 6e 8b de 6b db 34")
HAL(big_turret, 0x3a22, 0x03ed, 0, "55 8b ec 56 57 8b 76 06 8b 7e 08 39")
HAL(big_sky, 0x33d2, 0x1519, 0, "c8 1a 00 00 56 57 8b 7e 06 8b 76 08")
HAL(big_shield, 0x3d80, 0x026f, 0, "c8 02 00 00 56 57 39 26 9a 51")
HAL(big_shield_l, 0x3a22, 0x097a, 0x097d, "05 fb ff 3b c6 7d")
HAL(big_shield_r, 0x3a22, 0x0989, 0x098c, "05 05 00 3b c6 7e")
HAL(big_shape1, 0x3ae4, 0x0032, 0x003a, "8b 97 40 67 8b 87 3e 67")
HAL(big_shape2, 0x3ae4, 0x0191, 0x0199, "8b 97 40 67 8b 87 3e 67")
HAL(big_shape3, 0x3ae4, 0x0236, 0x023e, "8b 97 40 67 8b 87 3e 67")
HAL(big_shape4, 0x3ae4, 0x0366, 0x036e, "ff b7 40 67 ff b7 3e 67")
HAL(big_shape5, 0x3ae4, 0x064e, 0x0656, "8b 97 40 67 8b 87 3e 67")
HAL(big_turret_iter, 0x182b, 0x0733, 0, "c8 16 00 00 56 57 39 26 9a 51")
HAL(big_preview, 0x3ae4, 0x0113, 0x0118, "9a b3 01 b1 3f 83 c4 08")
