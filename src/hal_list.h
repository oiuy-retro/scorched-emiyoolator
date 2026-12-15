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
