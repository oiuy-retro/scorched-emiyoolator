/*
 * The game's functions rewritten as plain C (src/rewrite.c), one line each:
 * RW(name, cs, ip, sig). The recompiler calls the rewrite at the function's
 * entry in place of the translated code; sig is the function's first bytes,
 * checked before it is used. See docs/REWRITE_PLAN.md, chunk 2.
 */
/* Borland C runtime: maths */
RW(ftol, 0x0110, 0x14df, "55 8b ec 83 ec 0a cd 35 7e fe cd 3d 8a 46 ff 80")
RW(lxmul, 0x0110, 0x17a6, "56 96 92 85 c0 74 02 f7 e3 e3 05 91 f7 e6 03 c1")
RW(lxmul_near, 0x0110, 0x1f14, "56 96 92 85 c0 74 02 f7 e3 e3 05 91 f7 e6 03 c1")
RW(lxlsh, 0x0110, 0x18c4, "80 f9 10 73 10 8b d8 d3 e0 d3 e2 f6 d9 80 c1 10")
RW(lxrsh, 0x0110, 0x18e5, "80 f9 10 73 10 8b da d3 e8 d3 fa f6 d9 80 c1 10")
RW(lxursh, 0x0110, 0x1905, "80 f9 10 73 10 8b da d3 e8 d3 ea f6 d9 80 c1 10")
RW(sin, 0x0110, 0x1204, "55 8b ec cd 39 46 06 b8 f0 7f 23 46 0c 3d 40 43 73 11 83 3e 30 be 03 7c 04 d9 fe 5d cb cd 3e ec")
RW(cos, 0x0110, 0x13d1, "55 8b ec cd 39 46 06 b8 f0 7f 23 46 0c 3d 40 43 73 11 83 3e 30 be 03 7c 04 d9 ff 5d cb cd 3e ee")
/* Borland C runtime: random numbers */
RW(rand, 0x0110, 0x1fa5, "56 57 8b 0e e8 c2 8b 1e e6 c2 ba 5a 01 b8 35 4e")
/* the game's random numbers (R250 over a table that rand fills) */
RW(r250, 0x2d09, 0x0099, "55 8b ec 39 26 9a 51 77 05 9a ce a2 10 01 81 3e")
RW(random, 0x2d09, 0x048b, "55 8b ec 56 8b 76 06 39 26 9a 51 77 05 9a ce a2")
/* the playing field (234a, rw_land.c) */
RW(wind_point, 0x234a, 0x0004, "c8 02 00 00 56 57 8b 76 06 8b 7e 08 39 26 9a 51 77 05 9a ce a2 10 01 57")
RW(restore_point, 0x234a, 0x0052, "c8 02 00 00 56 57 8b 76 06 8b 7e 08 39 26 9a 51 77 05 9a ce a2 10 01 57")
RW(wind_text_point, 0x234a, 0x00a3, "c8 02 00 00 56 57 8b 76 06 8b 7e 08 39 26 9a 51 77 05 9a ce a2 10 01 03")
RW(wind_change, 0x234a, 0x00f9, "55 8b ec 56 57 39 26 9a 51 77 05 9a ce a2 10 01 8b 36 5a 51 6a 0b 9a 8b")
RW(wind_draw, 0x234a, 0x017d, "c8 04 00 00 56 57 39 26 9a 51 77 05 9a ce a2 10 01 6a 3f 6a 28 6a 28 6a")
RW(field_frame_inset, 0x234a, 0x02bd, "55 8b ec 56 39 26 9a 51 77 05 9a ce a2 10 01 be 01 00 83 3e 44 51 00 74")
RW(field_frame_draw, 0x234a, 0x0308, "c8 14 00 00 56 57 39 26 9a 51 77 05 9a ce a2 10 01 ff 36 28 ef a1 40 ef")
RW(pick_sky_colour, 0x234a, 0x049c, "55 8b ec 56 39 26 9a 51 77 05 9a ce a2 10 01 6a 06 9a 8b 04 09 2d 59 8b")
RW(round_field, 0x234a, 0x04de, "c8 16 00 00 56 57 39 26 9a 51 77 05 9a ce a2 10 01 0e e8 a9 ff 83 3e 50")
RW(sky_palette, 0x234a, 0x0765, "55 8b ec 39 26 9a 51 77 05 9a ce a2 10 01 8b 1e 54 51 83 fb 05 77 38 03")
RW(land_new, 0x234a, 0x07f5, "55 8b ec 39 26 9a 51 77 05 9a ce a2 10 01 8b 46 06 0b 46 08 75 12 6a 0a")
RW(land_make, 0x234a, 0x083f, "55 8b ec 56 57 8b 76 0c 8b 7e 10 39 26 9a 51 77 05 9a ce a2 10 01 c4 5e")
RW(land_column, 0x234a, 0x0980, "55 8b ec 56 57 8b 76 0c 39 26 9a 51 77 05 9a ce a2 10 01 c4 5e 06 26 39")
RW(rolling_draw, 0x234a, 0x0a68, "c8 04 00 00 56 57 39 26 9a 51 77 05 9a ce a2 10 01 33 f6 8b 46 0c 2b 46")
RW(rolling_new, 0x234a, 0x0b6b, "55 8b ec 39 26 9a 51 77 05 9a ce a2 10 01 8b 46 06 0b 46 08 75 12 6a 10")
RW(ground_colours, 0x234a, 0x0bcb, "55 8b ec 56 8b 4e 06 39 26 9a 51 77 05 9a ce a2 10 01 c7 06 e4 d4 00 00")
RW(ground_point, 0x234a, 0x0c20, "55 8b ec 39 26 9a 51 77 05 9a ce a2 10 01 ff 36 e4 d4 9a 8b 04 09 2d 59")
RW(land_none, 0x234a, 0x0dca, "55 8b ec 39 26 9a 51 77 05 9a ce a2 10 01 33 c0 5d cb 5d cb 55 8b ec 39")
