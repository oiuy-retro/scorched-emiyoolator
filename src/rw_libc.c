/*
 * The game's string and memory routines on the host's C library (stage 24).
 *
 * The game carries its own copy of the Borland C runtime (0110). Its string
 * and memory routines were rewritten in stages 14 to 18 as the same
 * instructions in C (src/rw_crt*.c, now named rwo_crt_*). Here they are done
 * by the host's library instead: strlen, memcpy, memset, strcmp and strchr do
 * the work on the game's memory where it lives (the 1 MB area, the native
 * heap, the moved data segment), and Borland's loops are gone.
 *
 * What stays from the original is what its callers can see: the result, and
 * the registers, flags and stack bytes it leaves, and the count of
 * instructions it would have run (the test clock of the recordings is counted
 * in instructions, so the same game needs the same count). --rewrite-check
 * runs each of these and the original from the same state and compares all
 * of that, on every call for the first hundred and then every Nth.
 *
 * A call whose strings or buffers aren't plain memory in one piece (across
 * the end of a segment or of the moved data segment, in the VGA window, over
 * a byte whose reading counts as a look at the test clock) goes to the
 * rewritten original, which does it byte by byte through the machine's
 * accessors. So do the two routines with loops (strchr, stricmp) when an
 * interrupt could fall due inside the loop: the original takes it at its
 * backward jump, so it runs then.
 */
#include <string.h>
#include <ctype.h>
#include "rewrite_impl.h"
#include "nheap.h"

int rwo_crt_5902(void);
int rwo_crt_584d(void);
int rwo_crt_579f(void);
int rwo_crt_581d(void);
int rwo_crt_58c1(void);
int rwo_crt_57de(void);
int rwo_crt_4d07(void);
int rwo_crt_4d2b(void);
int rwo_crt_21b2(void);
int rwo_crt_21e2(void);

/* how many calls each did on the host and how many went to the original
 * (logged at the end of a run with the rewrites' counts) */
enum { L_STRLEN, L_STRCPY, L_STRCAT, L_STRCMP, L_STRCHR, L_STRICMP, L_MEMCPY, L_SETMEM, L_TOLOWER, L_TOUPPER, L_N };
static const char *const lib_name[L_N] = { "strlen", "strcpy", "strcat", "strcmp", "strchr",
	                                    "stricmp", "memcpy", "setmem", "tolower", "toupper" };
static uint64_t lib_host[L_N], lib_orig[L_N];
#define BACK(i, f) return (lib_orig[i]++, f())
#define HOST(i) (lib_host[i]++)

void rw_libc_stats(void)
{
	int i;
	for (i = 0; i < L_N; i++)
		if (lib_host[i] + lib_orig[i])
			LOG("host C library: %-8s %llu calls done by the host's, %llu by the original's rewrite", lib_name[i],
			    (unsigned long long)lib_host[i], (unsigned long long)lib_orig[i]);
}

/* Host bytes for seg:off, and in *avail how many follow it in one piece:
 * not past the end of the segment, the ends of the moved data segment
 * (mv.h), the VGA window or the memory there is. NULL where seg:off itself
 * isn't plain memory. */
static uint8_t *lib_at(uint16_t seg, uint16_t off, uint32_t *avail)
{
	uint32_t a = LIN(seg, off), end, n;
	uint8_t *p;

#ifdef NATIVE_HEAP
	if (a - MV_DGLIN < mv_lim) {
		p = mv_mem + (a - MV_DGLIN);
		end = MV_DGLIN + mv_lim;
	} else
#endif
	if (a < 0xA0000u) {
		p = mem + a;
		end = 0xA0000u;
#ifdef NATIVE_HEAP
		if (a < MV_DGLIN && mv_lim)
			end = MV_DGLIN;
#endif
	} else if (a >= 0xC0000u && a < nheap_top()) {
		p = mem + a;
		end = (uint32_t)nheap_top();
	} else {
		return NULL;
	}
	n = end - a;
	if (n > 0x10000u - off)
		n = 0x10000u - off;
	*avail = n;
	return p;
}

/* whether reading n bytes from linear a would count as a look at the test
 * clock (machine.c's poll_watch): those reads go through the accessors */
static int lib_watched(uint16_t seg, uint16_t off, uint32_t n)
{
#ifdef NATIVE_HEAP
	uint32_t a = LIN(seg, off), i;
	if (!poll_on || a >= POLL_WATCH_END)
		return 0;
	for (i = 0; i < n && a + i < POLL_WATCH_END; i++)
		if (poll_watch[a + i])
			return 1;
#else
	(void)seg, (void)off, (void)n;
#endif
	return 0;
}

/* a string at seg:off in one piece: its host bytes, its length in *len */
static uint8_t *lib_str(uint16_t seg, uint16_t off, uint32_t *len)
{
	uint32_t avail;
	uint8_t *p = lib_at(seg, off, &avail), *z;
	if (!p || !(z = memchr(p, 0, avail)))
		return NULL;
	*len = (uint32_t)(z - p);
	if (lib_watched(seg, off, *len + 1))
		return NULL;
	return p;
}

/* n bytes at seg:off in one piece, read (rd) or written */
static uint8_t *lib_buf(uint16_t seg, uint16_t off, uint32_t n, int rd)
{
	uint32_t avail;
	uint8_t *p = lib_at(seg, off, &avail);
	if (!p || avail < n || (rd && lib_watched(seg, off, n)))
		return NULL;
	return p;
}

static int lib_overlap(const uint8_t *a, uint32_t na, const uint8_t *b, uint32_t nb)
{
	return a < b + nb && b < a + na;
}

/* a far pointer argument, at the caller's stack pointer + o (before the
 * routine's own pushes) */
#define ARG_OFF(o) rds16(SSA(rSP + (o)))
#define ARG_SEG(o) rds16(SSA(rSP + (o) + 2))

/* the frame every one of them opens and closes */
#define OPEN()                                                                      \
	do {                                                                        \
		push16(rBP);                                                        \
		rBP = rSP;                                                          \
		push16(rSI);                                                        \
		push16(rDI);                                                        \
	} while (0)
#define CLOSE()                                                                     \
	do {                                                                        \
		rDI = pop16();                                                      \
		rSI = pop16();                                                      \
		rBP = pop16();                                                      \
	} while (0)

/* 0110:5902: strlen(s) */
int rw_crt_5902(void)
{
	uint16_t off = ARG_OFF(4), seg = ARG_SEG(4);
	uint32_t n;
	if (!(seg | off) || !lib_str(seg, off, &n) || n + 1 > 0xffff)
		BACK(L_STRLEN, rwo_crt_5902);
	HOST(L_STRLEN);
	OPEN();
	rDI = off;
	sES = seg;
	rAX = 0;
	cpu.df = 0;
	IC(8 + (seg ? 0 : 2) + 6 + 4);
	(void)alu_sub(0, 0, 0, 1, 0x3f); /* the scan's last compare, on the zero */
	rCX = 0;                         /* from AX, swapped */
	rAX = (uint16_t)alu_dec(n + 1, 2, 0x3e);
	CLOSE();
	return retf();
}

/* 0110:584d: strcpy(dst, src) */
int rw_crt_584d(void)
{
	uint16_t doff = ARG_OFF(4), dseg = ARG_SEG(4), soff = ARG_OFF(8), sseg = ARG_SEG(8);
	uint32_t n;
	uint8_t *s = lib_str(sseg, soff, &n), *d;
	if (!s || n + 1 > 0xffff || !(d = lib_buf(dseg, doff, n + 1, 0)) || lib_overlap(d, n + 1, s, n + 1))
		BACK(L_STRCPY, rwo_crt_584d);
	HOST(L_STRCPY);
	OPEN();
	cpu.df = 0;
	rAL = 0;
	(void)alu_sub(0, 0, 0, 1, 0x3f);
	push16(sDS);
	(void)pop16();
	memcpy(d, s, n + 1);
	rCX = 0;
	sES = dseg;
	rDX = dseg;
	rAX = doff;
	CLOSE();
	IC(23);
	return retf();
}

/* 0110:579f: strcat(dst, src) */
int rw_crt_579f(void)
{
	uint16_t doff = ARG_OFF(4), dseg = ARG_SEG(4), soff = ARG_OFF(8), sseg = ARG_SEG(8);
	uint32_t dn, sn, cx;
	uint8_t *d = lib_str(dseg, doff, &dn), *s = lib_str(sseg, soff, &sn), *to;
	int odd;
	if (!d || !s || dn + 1 > 0xffff || sn + 1 > 0xffff || !(to = lib_buf(dseg, (uint16_t)(doff + dn), sn + 1, 0)) ||
	    (uint32_t)doff + dn + sn + 1 > 0x10000u || lib_overlap(to, sn + 1, s, sn + 1))
		BACK(L_STRCAT, rwo_crt_579f);
	HOST(L_STRCAT);
	OPEN();
	cpu.df = 0;
	push16(sDS);
	push16(dseg);
	push16(sseg);
	(void)pop16();
	(void)pop16();
	memcpy(to, s, sn + 1);
	odd = soff & 1;
	cx = sn + 1 - odd;
	rCX = (uint16_t)alu_shift(24, cx, 1, 2, 0x3f); /* the count of words; CF its odd byte */
	rCX = 0;
	IC(24 + (odd ? 2 : 0) + 3 + (cx & 1) + 7);
	rAL = 0;
	rDX = dseg;
	rAX = doff;
	sES = dseg;
	sDS = pop16();
	CLOSE();
	return retf();
}

/* 0110:581d: strcmp(a, b): the difference of the first bytes that differ */
int rw_crt_581d(void)
{
	uint16_t aoff = ARG_OFF(4), aseg = ARG_SEG(4), boff = ARG_OFF(8), bseg = ARG_SEG(8);
	uint32_t bn, k;
	uint8_t *b = lib_str(bseg, boff, &bn), *a;
	if (!b || bn + 1 > 0xffff || !(a = lib_buf(aseg, aoff, bn + 1, 1)))
		BACK(L_STRCMP, rwo_crt_581d);
	/* the original compares up to b's end, the zero included */
	if (memcmp(a, b, bn + 1) == 0)
		k = bn + 1;
	else
		for (k = 1; a[k - 1] == b[k - 1]; k++)
			;
	HOST(L_STRCMP);
	OPEN();
	rDX = sDS;
	cpu.df = 0;
	rBX = b[k - 1];
	rCX = (uint16_t)(bn + 1 - k);
	sES = bseg;
	rAX = (uint16_t)alu_sub(a[k - 1], rBX, 0, 2, 0x3f);
	CLOSE();
	IC(25);
	return retf();
}

/* 0110:57de: strchr(s, c) (a loop) */
int rw_crt_57de(void)
{
	uint16_t off = ARG_OFF(4), seg = ARG_SEG(4);
	uint8_t c = (uint8_t)rds16(SSA(rSP + 8));
	uint32_t n, p, ic, avail;
	uint8_t *s = lib_str(seg, off, &n), *q;
	int odd = off & 1, found, ah;

	if (!s || !lib_at(seg, off, &avail) || n + 2 > avail)
		BACK(L_STRCHR, rwo_crt_57de);
	q = (uint8_t *)strchr((char *)s, c);
	p = q ? (uint32_t)(q - s) : n; /* where the scan stops: c, or the zero */
	found = s[p] == c;
	if (lib_watched(seg, off, p + 2))
		BACK(L_STRCHR, rwo_crt_57de);
	/* the count: 10 to start; a first odd byte alone (3, then 2 more if it
	 * isn't c); then words (3 for the low byte, 2 more if it isn't c, 2 to
	 * test it for the end, 2 for the high byte, 2 more if not c) */
	ic = 10;
	ah = 0;
	if (odd && p == 0) {
		ic += 3 + (found ? 0 : 2);
		ah = 1; /* taken as the byte that ends a word */
	} else {
		uint32_t i = odd ? 1 : 0;
		if (odd)
			ic += 3 + 2;
		while (p >= i + 2) { /* whole words before the one with p */
			ic += 3 + 2 + 2 + 2;
			i += 2;
		}
		if (p == i) {
			ic += 3 + (found ? 0 : 2);
		} else {
			ic += 3 + 2 + 2 + (found ? 0 : 2);
			ah = 1;
		}
	}
	ic += found ? (ah ? 1 : 0) + 3 + 4 : 4 + 4;
	if (cpu.icount + ic > cpu.deadline)
		BACK(L_STRCHR, rwo_crt_57de); /* an interrupt could come in at its loop */

	HOST(L_STRCHR);
	OPEN();
	cpu.df = 0;
	push16(sDS);
	rBL = c;
	if (found) {
		/* the last compare, equal; after the high byte of a word (or the
		 * odd first byte) the pointer's increment sets all but CF */
		(void)alu_sub(c, c, 0, 1, ah ? 0x9 : 0x3f);
		if (ah)
			(void)alu_inc((uint16_t)(off + p + 1), 2, 0x3e);
		rAX = (uint16_t)(off + p);
		rDX = seg;
	} else {
		rDX = 0;
		rAX = (uint16_t)alu_logic(0, 2, 0x3f);
	}
	sDS = pop16();
	CLOSE();
	IC(ic);
	return retf();
}

/* 0110:58c1: stricmp(a, b) (a loop): letters compared as capitals */
int rw_crt_58c1(void)
{
	uint16_t aoff = ARG_OFF(4), aseg = ARG_SEG(4), boff = ARG_OFF(8), bseg = ARG_SEG(8);
	uint32_t an, i, avail, ic = 11;
	uint8_t *a = lib_str(aseg, aoff, &an), *b, ca = 0, cb = 0;

	if (!a || !(b = lib_at(bseg, boff, &avail)) || avail < an + 1 || lib_watched(bseg, boff, an + 1))
		BACK(L_STRICMP, rwo_crt_58c1);
	for (i = 0;; i++) {
		ca = a[i];
		cb = b[i];
		ic += 4;
		if (!ca)
			break;
		ic += 2;
		if (ca == cb)
			continue;
		ic += 2;
		if (ca >= 'a') {
			ic += 2;
			if (ca <= 'z') {
				ca = (uint8_t)toupper(ca);
				ic += 1;
			}
		}
		ic += 2;
		if (cb >= 'a') {
			ic += 2;
			if (cb <= 'z') {
				cb = (uint8_t)toupper(cb);
				ic += 1;
			}
		}
		ic += 2;
		if (ca != cb)
			break;
	}
	ic += 6;
	if (cpu.icount + ic > cpu.deadline)
		BACK(L_STRICMP, rwo_crt_58c1);

	HOST(L_STRICMP);
	OPEN();
	rDX = sDS;
	cpu.df = 0;
	sES = bseg;
	rBX = cb;
	rCX = 0x617a;
	rAH = 0;
	rAX = (uint16_t)alu_sub(ca, cb, 0, 2, 0x3f);
	CLOSE();
	IC(ic);
	return retf();
}

/* 0110:4d07: memcpy(dst, src, n) */
int rw_crt_4d07(void)
{
	uint16_t doff = ARG_OFF(4), dseg = ARG_SEG(4), soff = ARG_OFF(8), sseg = ARG_SEG(8);
	uint16_t n = rds16(SSA(rSP + 12));
	uint8_t *d = lib_buf(dseg, doff, n, 0), *s = lib_buf(sseg, soff, n, 1);
	if (!d || !s || (n && lib_overlap(d, n, s, n)))
		BACK(L_MEMCPY, rwo_crt_4d07);
	HOST(L_MEMCPY);
	OPEN();
	if (n)
		memcpy(d, s, n);
	(void)alu_shift(24, n, 1, 2, 0x3f);
	cpu.df = 0;
	rCX = 0;
	sES = dseg;
	rDX = dseg;
	rAX = doff;
	CLOSE();
	IC(12 + (n & 1) + 7);
	return retf();
}

/* 0110:4d2b: setmem(dst, n, value) (memset calls it) */
int rw_crt_4d2b(void)
{
	uint16_t off = ARG_OFF(4), seg = ARG_SEG(4), n = rds16(SSA(rSP + 8));
	uint8_t v = rds8(SSA(rSP + 10));
	uint8_t *d = lib_buf(seg, off, n, 0);
	int odd = off & 1;
	if (!d)
		BACK(L_SETMEM, rwo_crt_4d2b);
	HOST(L_SETMEM);
	OPEN();
	if (n)
		memset(d, v, n);
	cpu.df = 0;
	sES = seg;
	rAL = v;
	rAH = v;
	if (odd && !n) {
		(void)alu_logic(1, 2, 0x3f); /* test di,1 */
		IC(11 + 1 + 4);
	} else {
		uint16_t cx = (uint16_t)(n - odd);
		(void)alu_shift(24, cx, 1, 2, 0x3f);
		IC(11 + (odd ? 3 : 0) + 3 + (cx & 1) + 4);
	}
	rCX = 0;
	CLOSE();
	return retf();
}

/* 0110:21b2 and 21e2: tolower(c) and toupper(c), EOF as itself; Borland's
 * table marks the letters A to Z and a to z, as the host's C locale does */
static int lib_case(int up)
{
	uint16_t c = rds16(SSA(rSP + 4));
	uint8_t t = rd8(DSA(0xc2eb + (c & 0xff)));
	int is = up ? islower(c & 0xff) : isupper(c & 0xff);
	if (c == 0xffff || (!(t & (up ? 8 : 4))) != !is || (c & 0xff) >= 0x80)
		{
		lib_orig[up ? L_TOUPPER : L_TOLOWER]++;
		return up ? rwo_crt_21e2() : rwo_crt_21b2();
	}
	HOST(up ? L_TOUPPER : L_TOLOWER);
	OPEN();
	rDX = c;
	if (is) {
		IC(7 + 5 + 4 + 4);
		rAX = (uint16_t)alu_add(c & 0xff, up ? 0xffe0 : 0x20, 0, 2, 0x3f);
		rBX = c & 0xff;
	} else {
		/* the test of the table, false */
		(void)alu_logic(t & (up ? 8 : 4), 1, 0x3f);
		IC(7 + 5 + 2 + 4);
		rAX = c & 0xff;
		rBX = c & 0xff;
	}
	if (is)
		rAX = (uint16_t)(up ? toupper(c & 0xff) : tolower(c & 0xff));
	CLOSE();
	return retf();
}

int rw_crt_21b2(void) { return lib_case(0); }
int rw_crt_21e2(void) { return lib_case(1); }
