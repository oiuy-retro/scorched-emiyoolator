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
