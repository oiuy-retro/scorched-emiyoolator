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
