/*
 * The game's functions rewritten as plain C (src/rewrite.c), one line each:
 * RW(name, cs, ip, sig). The recompiler calls the rewrite at the function's
 * entry in place of the translated code; sig is the function's first bytes,
 * checked before it is used. See docs/REWRITE_PLAN.md, chunk 2.
 */
RW(rand, 0x0110, 0x1fa5, "56 57 8b 0e e8 c2 8b 1e e6 c2 ba 5a 01 b8 35 4e")
