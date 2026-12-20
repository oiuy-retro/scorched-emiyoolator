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
/* the ground and the tanks falling (1a85, rw_dirt.c) */
RW(dirt_settle, 0x1a85, 0x0008, "c8 20 00 00 56 57 39 26 9a 51 77 05 9a ce a2 10 01 c7 46 fe 00 00 c7 46")
RW(tank_fall_damage, 0x1a85, 0x01a6, "c8 36 00 00 56 57 39 26 9a 51 77 05 9a ce a2 10 01 c7 46 f6 00 00 c4 5e")
RW(tanks_unsupported, 0x1a85, 0x0318, "c8 32 00 00 56 57 39 26 9a 51 77 05 9a ce a2 10 01 c7 46 fe 00 00 33 f6")
RW(tank_fall_step, 0x1a85, 0x048c, "c8 7a 00 00 56 57 39 26 9a 51 77 05 9a ce a2 10 01 33 ff c7 46 f4 00 00")
/* the mountain files (2d54, rw_mtn.c) */
RW(mtn_land, 0x2d54, 0x0004, "c8 44 00 00 56 57 39 26 9a 51 77 05 9a ce a2 10 01 c7 46 f4 00 00 c7 46")
RW(mtn_set_name, 0x2d54, 0x056a, "55 8b ec 39 26 9a 51 77 05 9a ce a2 10 01 c4 5e 06 26 ff 77 0c 26 ff 77")
RW(mtn_pick, 0x2d54, 0x05d6, "55 8b ec 39 26 9a 51 77 05 9a ce a2 10 01 83 3e 54 5f 00 7d 08 6a ff 90")
RW(mtn_destroy, 0x2d54, 0x061e, "55 8b ec 56 8b 76 0a 39 26 9a 51 77 05 9a ce a2 10 01 36 83 2e 10 00 01")
RW(find_mtn_file, 0x2d54, 0x0676, "c8 4a 00 00 56 57 39 26 9a 51 77 05 9a ce a2 10 01 c7 46 fe 00 00 6a 00")
RW(mtn_count, 0x2d54, 0x07ec, "55 8b ec 39 26 9a 51 77 05 9a ce a2 10 01 83 3e 54 5f 00 7d 07 6a ff 0e")
/* the sky (33d2, rw_sky.c) */
RW(sky_mark_field, 0x33d2, 0x0008, "c8 0c 00 00 56 39 26 9a 51 77 05 9a ce a2 10 01 a1 40 ef 03 46 08 8b f0")
RW(sky_mark, 0x33d2, 0x006d, "c8 0c 00 00 56 57 8b 76 08 39 26 9a 51 77 05 9a ce a2 10 01 3b 36 bc ec")
RW(screen_type_restore, 0x33d2, 0x00da, "55 8b ec 39 26 9a 51 77 05 9a ce a2 10 01 83 3e 3c 62 00 74 0c a1 4e 62")
RW(set_colour, 0x33d2, 0x0a26, "55 8b ec 56 8b 76 06 39 26 9a 51 77 05 9a ce a2 10 01 8b de 6b db 03 8a")
RW(sky_palette_show, 0x33d2, 0x0a79, "55 8b ec 56 57 39 26 9a 51 77 05 9a ce a2 10 01 a1 10 51 3d 06 00 74 03")
RW(sky_point, 0x33d2, 0x1519, "c8 1a 00 00 56 57 8b 7e 06 8b 76 08 39 26 9a 51 77 05 9a ce a2 10 01 8b")
RW(sky_extras, 0x33d2, 0x1789, "55 8b ec 39 26 9a 51 77 05 9a ce a2 10 01 83 7e 06 02 75 02 eb 4a a1 10")
RW(sky_free, 0x33d2, 0x17eb, "55 8b ec 56 39 26 9a 51 77 05 9a ce a2 10 01 a1 46 62 0b 06 48 62 74 41")
RW(screen_save_drawing, 0x33d2, 0x187f, "55 8b ec 39 26 9a 51 77 05 9a ce a2 10 01 8b 16 fe 22 a1 fc 22 89 16 1e")
/* the shots in flight (1b5a, rw_shot.c) */
RW(shots_step, 0x1b5a, 0x0b1f, "c8 1c 00 00 56 57 39 26 9a 51 77 05 9a ce a2 10 01 83 3e 78 1c 00 75 03")
RW(shot_pixel, 0x1b5a, 0x1349, "c8 08 00 00 56 57 8b 76 06 8b 7e 08 39 26 9a 51 77 05 9a ce a2 10 01 3b")
RW(shot_plot, 0x1b5a, 0x1f5a, "c8 06 00 00 56 57 8b 76 06 39 26 9a 51 77 05 9a ce a2 10 01 8b 1e da e4")
/* the line walker and the explosions (182b, rw_explode.c) */
RW(path_follow, 0x182b, 0x0733, "c8 16 00 00 56 57 39 26 9a 51 77 05 9a ce a2 10 01 8b 46 06 89 46 fe 8b")
RW(explode_flash, 0x182b, 0x03b5, "c8 02 00 00 56 57 39 26 9a 51 77 05 9a ce a2 10 01 be e8 03 33 ff eb 43")
RW(explode_dot, 0x182b, 0x0427, "55 8b ec 56 57 8b 76 06 8b 7e 08 39 26 9a 51 77 05 9a ce a2 10 01 3b 3e")
RW(explode_dots4, 0x182b, 0x04a3, "55 8b ec 56 57 8b 76 06 8b 7e 08 39 26 9a 51 77 05 9a ce a2 10 01 a1 36")
RW(explode_undot, 0x182b, 0x050e, "55 8b ec 56 57 8b 76 06 8b 7e 08 39 26 9a 51 77 05 9a ce a2 10 01 57 56")
RW(explode_rays, 0x182b, 0x0543, "c8 1a 00 00 56 57 8b 7e 06 39 26 9a 51 77 05 9a ce a2 10 01 c7 46 fe 00")
RW(tank_death, 0x182b, 0x0005, "c8 08 00 00 56 57 39 26 9a 51 77 05 9a ce a2 10 01 83 3e 88 51 00 74 07")
RW(death_drop, 0x182b, 0x081b, "c8 06 00 00 39 26 9a 51 77 05 9a ce a2 10 01 ff 76 08 ff 76 06 9a e5 19")
/* the round's sky (33d2, rw_sky.c) */
RW(sky_new, 0x33d2, 0x00ff, "c8 2a 00 00 56 57 39 26 9a 51 77 05 9a ce a2 10 01 a1 10 51 89 46 fe a1")
/* the graphics library and the keyboard (rw_gfx.c) */
RW(getpixel, 0x4925, 0x0007, "55 8b ec 8b 56 06 8b 46 08 8e 06 48 9a 8b 1e ee 99 2e ff a7 bb 01 8b da")
RW(point, 0x49e8, 0x000d, "55 8b ec 8b 46 06 3b 06 06 9a 7c 24 3b 06 08 9a 7f 1e 8b d0 8b 46 08 3b")
RW(set_colour_fg, 0x4acb, 0x0009, "55 8b ec 8b 46 06 8b 1e ee 99 2e ff a7 d9 00 a2 cc 99 a2 c9 99 e9 b4 00")
RW(draw_point, 0x3f8e, 0x0217, "55 8b ec ff 76 0a 9a 09 00 cb 4a 59 ff 76 08 ff 76 06 9a 0d 00 e8 49 83")
RW(key_check, 0x22f6, 0x0220, "c8 04 00 00 56 39 26 9a 51 77 05 9a ce a2 10 01 a1 b2 d0 89 46 fc 83 3e")
