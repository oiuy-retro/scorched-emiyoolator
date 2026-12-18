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
