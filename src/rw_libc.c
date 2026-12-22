/*
 * The game's C runtime routines on the host's C library (stages 24 and 25).
 *
 * The game carries its own copy of the Borland C runtime (0110). Its string
 * and memory routines and its sprintf were rewritten in stages 14 to 18 as
 * the same instructions in C (src/rw_crt*.c, now named rwo_crt_*). Here they
 * are real C functions (src/libc_game.h): far pointers in, the result out,
 * and the work done by the host's library (strlen, memcpy, memset, memcmp,
 * memchr, toupper, snprintf) on the game's memory where it lives (the 1 MB
 * area, the native heap, the moved data segment). The rewrites call them
 * directly (LIB_CALL); the translated code reaches them through the adapters
 * at the end of this file, which read the arguments the caller pushed.
 *
 * What a C caller can see stays what Borland's routines gave: the result in
 * AX (and DX), and SI, DI, BP, DS and the memory as they were. The checks
 * compare that much (src/rewrite.c); BX, CX, ES, the flags and the dead
 * stack below the stack pointer are the routines' own, and no check counts
 * instructions any more.
 *
 * Strings and buffers in one piece of plain memory go to the host's library;
 * one across the end of a segment or of the moved data segment, or in the VGA
 * window, is done byte by byte through the machine's accessors. On the poll
 * clock (the test runs) a call goes to the original while an interrupt is
 * due (lib_due): the original takes it at its loop's backward jump, and the
 * runs must take it in the same place.
 */
#include <string.h>
#include <ctype.h>
#include <stdio.h>
#include "rewrite_impl.h"
#include "nheap.h"
#include "libc_game.h"

int rwo_crt_5902(void);
int rwo_crt_584d(void);
int rwo_crt_579f(void);
int rwo_crt_581d(void);
int rwo_crt_58c1(void);
int rwo_crt_57de(void);
int rwo_crt_4d07(void);
int rwo_crt_4d2b(void);
int rwo_crt_4d51(void);
int rwo_crt_21b2(void);
int rwo_crt_21e2(void);
int rwo_crt_5754(void);
int rwo_crt_577a(void);

/* how many calls each did on the host and how many went to the original
 * (logged at the end of a run with the rewrites' counts) */
static const char *const lib_name[L_N] = { "strlen", "strcpy", "strcat", "strcmp", "strchr", "stricmp",
	                                    "memcpy", "setmem", "memset", "tolower", "toupper", "sprintf" };
static uint64_t lib_host[L_N], lib_orig[L_N];

void rw_libc_stats(void)
{
	int i;
	for (i = 0; i < L_N; i++)
		if (lib_host[i] + lib_orig[i])
			LOG("host C library: %-8s %llu calls done by the host's, %llu by the original's rewrite", lib_name[i],
			    (unsigned long long)lib_host[i], (unsigned long long)lib_orig[i]);
}

int lib_due(void)
{
	return poll_on && cpu.deadline < cpu.icount + (1u << 20); /* due, or past due */
}

/* only the originals with a loop of their own take an interrupt inside:
 * strchr, stricmp and the printf engine; the others' copies, scans and
 * compares are single string instructions */
int lib_host_printf;
int rw_checking(void);
#define DUE(i) ((i) == L_STRCHR || (i) == L_STRICMP || (i) == L_SPRINTF ? lib_due() || ((i) == L_SPRINTF && !lib_host_printf && !rw_checking()) : 0)

int lib_go(int i)
{
	if (!DUE(i))
		return 1;
	lib_orig[i]++;
	return 0;
}

int64_t lib_done(int i, int64_t r)
{
	if (r < 0)
		lib_orig[i]++;
	else
		lib_host[i]++;
	return r;
}

/* ---- the game's memory from C ------------------------------------------------------------ */

/* Host bytes for the far pointer p, and in *avail how many follow it in one
 * piece: not past the end of the segment, the ends of the moved data segment
 * (mv.h), the VGA window or the memory there is. NULL where p itself isn't
 * plain memory. */
static uint8_t *lib_at(farptr p, uint32_t *avail)
{
	uint16_t off = FP_OFF(p);
	uint32_t a = LIN(FP_SEG(p), off), end, n;
	uint8_t *h;

#ifdef NATIVE_HEAP
	if (a - MV_DGLIN < mv_lim) {
		h = mv_mem + (a - MV_DGLIN);
		end = MV_DGLIN + mv_lim;
	} else
#endif
	if (a < 0xA0000u) {
		h = mem + a;
		end = 0xA0000u;
#ifdef NATIVE_HEAP
		if (a < MV_DGLIN && mv_lim)
			end = MV_DGLIN;
#endif
	} else if (a >= 0xC0000u && a < nheap_top()) {
		h = mem + a;
		end = (uint32_t)nheap_top();
	} else {
		return NULL;
	}
	n = end - a;
	if (n > 0x10000u - off)
		n = 0x10000u - off;
	*avail = n;
	return h;
}

/* whether reading n bytes there would count as a look at the test clock
 * (machine.c's poll_watch): such reads go through the accessors */
static int lib_watched(farptr p, uint32_t n)
{
#ifdef NATIVE_HEAP
	uint32_t a = LIN(FP_SEG(p), FP_OFF(p)), i;
	if (!poll_on || a >= POLL_WATCH_END)
		return 0;
	for (i = 0; i < n && a + i < POLL_WATCH_END; i++)
		if (poll_watch[a + i])
			return 1;
#else
	(void)p, (void)n;
#endif
	return 0;
}

/* n bytes there in one piece of plain memory, or NULL */
static uint8_t *lib_buf(farptr p, uint32_t n, int rd)
{
	uint32_t avail;
	uint8_t *h = lib_at(p, &avail);
	if (!h || avail < n || (rd && lib_watched(p, n)))
		return NULL;
	return h;
}

/* byte i of the string or buffer at p, as the CPU reaches it (the offset
 * wraps inside the segment) */
static uint8_t g_rd(farptr p, uint32_t i)
{
	return rd8(LIN(FP_SEG(p), (uint16_t)(FP_OFF(p) + i)));
}

static void g_wr(farptr p, uint32_t i, uint8_t v)
{
	wr8(LIN(FP_SEG(p), (uint16_t)(FP_OFF(p) + i)), v);
}

static farptr fp_add(farptr p, uint32_t n)
{
	return FP(FP_SEG(p), FP_OFF(p) + n);
}

/* n bytes from s to d, forward one by one as the CPU's copy does (so an
 * overlap repeats bytes the way the original's does) */
static void g_copy(farptr d, farptr s, uint32_t n)
{
	uint8_t *hd = lib_buf(d, n, 0), *hs = lib_buf(s, n, 1);
	uint32_t i;
	if (hd && hs && (hd + n <= hs || hs + n <= hd)) {
		memcpy(hd, hs, n);
		return;
	}
	for (i = 0; i < n; i++)
		g_wr(d, i, g_rd(s, i));
}

/* ---- the routines ------------------------------------------------------------------------ */

/* the length of the string at s (at most 0xffff, where the original's scan stops) */
static uint32_t g_strlen(farptr s)
{
	uint32_t avail, n;
	uint8_t *h = lib_at(s, &avail), *z;
	if (h && (z = memchr(h, 0, avail)) && !lib_watched(s, (uint32_t)(z - h) + 1))
		return (uint32_t)(z - h);
	for (n = 0; n < 0xffff && g_rd(s, n); n++)
		;
	return n;
}

int64_t lib_strlen(farptr s)
{
	if (!s)
		return LIB_KEEP_DX;
	return LIB_KEEP_DX | g_strlen(s);
}

int64_t lib_strcpy(farptr d, farptr s)
{
	g_copy(d, s, g_strlen(s) + 1);
	return d;
}

int64_t lib_strcat(farptr d, farptr s)
{
	g_copy(fp_add(d, g_strlen(d)), s, g_strlen(s) + 1);
	return d;
}

/* the original compares up to the end of b, its zero included, and gives
 * the difference of the first bytes that differ */
int64_t lib_strcmp(farptr a, farptr b)
{
	uint32_t n = g_strlen(b) + 1, k;
	uint8_t *ha = lib_buf(a, n, 1), *hb = lib_buf(b, n, 1);
	if (ha && hb) {
		if (!memcmp(ha, hb, n))
			return LIB_DX_DS;
		for (k = 0; ha[k] == hb[k]; k++)
			;
		return LIB_DX_DS | (uint16_t)(ha[k] - hb[k]);
	}
	for (k = 0; k < n; k++) {
		uint8_t x = g_rd(a, k), y = g_rd(b, k);
		if (x != y)
			return LIB_DX_DS | (uint16_t)(x - y);
	}
	return LIB_DX_DS;
}

/* letters compared as capitals; at the end of a, the original gives 0 minus
 * b's byte as it is */
int64_t lib_stricmp(farptr a, farptr b)
{
	uint32_t i;
	for (i = 0;; i++) {
		uint8_t x = g_rd(a, i), y = g_rd(b, i);
		if (!x)
			return LIB_DX_DS | (uint16_t)(0 - y);
		if (x == y)
			continue;
		x = (uint8_t)toupper(x);
		y = (uint8_t)toupper(y);
		if (x != y)
			return LIB_DX_DS | (uint16_t)(x - y);
	}
}

int64_t lib_strchr(farptr s, uint16_t c)
{
	uint32_t n = g_strlen(s), i;
	uint8_t *h = lib_buf(s, n + 1, 1), *q;
	c &= 0xff;
	if (h) {
		q = c ? memchr(h, c, n) : h + n;
		return q ? (int64_t)fp_add(s, (uint32_t)(q - h)) : 0;
	}
	for (i = 0; i <= n; i++)
		if (g_rd(s, i) == c)
			return fp_add(s, i);
	return 0;
}

int64_t lib_memcpy(farptr d, farptr s, uint16_t n)
{
	g_copy(d, s, n);
	return d;
}

/* setmem(d, n, v), which memset calls: AX left as v twice */
int64_t lib_setmem(farptr d, uint16_t n, uint8_t v)
{
	uint8_t *h = lib_buf(d, n, 0);
	uint32_t i;
	if (h)
		memset(h, v, n);
	else
		for (i = 0; i < n; i++)
			g_wr(d, i, v);
	return LIB_KEEP_DX | (uint16_t)(v * 0x101);
}

int64_t lib_memset(farptr d, uint16_t c, uint16_t n)
{
	lib_setmem(d, n, (uint8_t)c);
	return d;
}

/* tolower and toupper: the low byte, by Borland's table, which marks A to Z
 * and a to z as the host's C locale does; EOF as itself; DX left as c */
int64_t lib_tolower(uint16_t c)
{
	return ((int64_t)c << 16) | (c == 0xffff ? 0xffff : (uint16_t)tolower(c & 0xff));
}

int64_t lib_toupper(uint16_t c)
{
	return ((int64_t)c << 16) | (c == 0xffff ? 0xffff : (uint16_t)toupper(c & 0xff));
}

/* ---- sprintf ----------------------------------------------------------------------------- */

/*
 * Borland's printf engine (0110:279a) by the host's snprintf, one conversion
 * at a time: flags (- + space # 0), a width and a precision (digits or *),
 * the sizes F, N, h and l, and the conversions d i u o x X c s f and %. In the
 * large model an int is 16 bits, a long 32, %s takes a far pointer (N: near,
 * in the data segment) and prints "(null)" for a null one, and %f a double.
 * The arguments after the format are in the stack segment, from ap. Anything
 * else (%e, %g, %p, %n, a long double) is left to the original: the whole
 * format is read first, before anything is written.
 */
static char spr_out[0x10000];

static int spr_supported(farptr fmt)
{
	uint32_t i = 0, n = g_strlen(fmt);
	while (i < n) {
		uint8_t ch = g_rd(fmt, i++);
		if (ch != '%')
			continue;
		while (i < n && strchr("-+ #0", g_rd(fmt, i)))
			i++;
		while (i < n && (isdigit(g_rd(fmt, i)) || g_rd(fmt, i) == '*' || g_rd(fmt, i) == '.'))
			i++;
		while (i < n && strchr("FNhl", g_rd(fmt, i)))
			i++;
		if (i >= n || !strchr("diuoxXcsf%", g_rd(fmt, i)))
			return 0;
		i++;
	}
	return 1;
}

int64_t lib_vsprintf(farptr buf, farptr fmt, uint16_t ap)
{
	static char str[0x10000];
	uint32_t n = g_strlen(fmt), i = 0, len = 0;
	uint8_t *hb;

#define ARG16() (ap = (uint16_t)(ap + 2), rds16(LIN(sSS, (uint16_t)(ap - 2))))
	if (!spr_supported(fmt))
		return -1;
	while (i < n) {
		char spec[48], piece[512];
		int sl = 0, width, prec = -1, star_w = 0, star_p = 0, l = 0, near = 0, k;
		uint8_t ch = g_rd(fmt, i++), conv;
		if (ch != '%') {
			spr_out[len++] = (char)ch;
			if (len >= sizeof spr_out - 1)
				return -1;
			continue;
		}
		spec[sl++] = '%';
		while (sl < 8 && strchr("-+ #0", g_rd(fmt, i)))
			spec[sl++] = (char)g_rd(fmt, i++);
		if (g_rd(fmt, i) == '*') {
			star_w = 1;
			i++;
		} else {
			while (isdigit(g_rd(fmt, i)) && sl < 16)
				spec[sl++] = (char)g_rd(fmt, i++);
		}
		if (g_rd(fmt, i) == '.') {
			i++;
			if (g_rd(fmt, i) == '*') {
				star_p = 1;
				i++;
			} else {
				prec = 0;
				while (isdigit(g_rd(fmt, i)))
					prec = prec * 10 + (g_rd(fmt, i++) - '0');
			}
		}
		for (;;) {
			uint8_t m = g_rd(fmt, i);
			if (m == 'l')
				l = 1;
			else if (m == 'N')
				near = 1;
			else if (m != 'F' && m != 'h')
				break;
			i++;
		}
		conv = g_rd(fmt, i++);
		if (conv == '%') {
			spr_out[len++] = '%';
			continue;
		}
		if (star_w) {
			width = (int16_t)ARG16();
			if (width < 0) {
				spec[sl++] = '-';
				width = -width;
			}
			sl += sprintf(spec + sl, "%d", width);
		}
		if (star_p) {
			prec = (int16_t)ARG16();
			if (prec < 0)
				prec = -1;
		}
		if (prec >= 0)
			sl += sprintf(spec + sl, ".%d", prec > 400 ? 400 : prec);
		switch (conv) {
		case 'd':
		case 'i': {
			long v;
			if (l) {
				uint16_t lo = ARG16(), hi = ARG16();
				v = (int32_t)((uint32_t)hi << 16 | lo);
			} else {
				v = (int16_t)ARG16();
			}
			spec[sl++] = 'l';
			spec[sl++] = (char)conv;
			spec[sl] = 0;
			k = snprintf(piece, sizeof piece, spec, v);
			break;
		}
		case 'u':
		case 'o':
		case 'x':
		case 'X': {
			unsigned long v;
			if (l) {
				uint16_t lo = ARG16(), hi = ARG16();
				v = (uint32_t)hi << 16 | lo;
			} else {
				v = ARG16();
			}
			spec[sl++] = 'l';
			spec[sl++] = (char)conv;
			spec[sl] = 0;
			k = snprintf(piece, sizeof piece, spec, v);
			break;
		}
		case 'c':
			spec[sl++] = 'c';
			spec[sl] = 0;
			k = snprintf(piece, sizeof piece, spec, (int)(uint8_t)ARG16());
			break;
		case 's': {
			farptr s;
			uint32_t sn, q;
			if (near) {
				s = FP(sDS, ARG16());
			} else {
				uint16_t o = ARG16(), g = ARG16();
				s = FP(g, o);
			}
			if (!s) {
				strcpy(str, "(null)");
			} else {
				sn = g_strlen(s);
				if (prec >= 0 && (uint32_t)prec < sn)
					sn = (uint32_t)prec; /* no further than it prints */
				for (q = 0; q < sn; q++)
					str[q] = (char)g_rd(s, q);
				str[sn] = 0;
			}
			spec[sl++] = 's';
			spec[sl] = 0;
			k = snprintf(piece, sizeof piece, spec, str);
			break;
		}
		default: { /* f: a double */
			double v;
			uint8_t b[8];
			int q;
			for (q = 0; q < 8; q += 2) {
				uint16_t w = ARG16();
				b[q] = (uint8_t)w;
				b[q + 1] = (uint8_t)(w >> 8);
			}
			memcpy(&v, b, 8);
			spec[sl++] = 'f';
			spec[sl] = 0;
			k = snprintf(piece, sizeof piece, spec, v);
			break;
		}
		}
		if (k < 0 || k >= (int)sizeof piece || len + (uint32_t)k >= sizeof spr_out - 1)
			return -1;
		memcpy(spr_out + len, piece, (size_t)k);
		len += (uint32_t)k;
	}
#undef ARG16
	spr_out[len] = 0;
	if ((hb = lib_buf(buf, len + 1, 0)))
		memcpy(hb, spr_out, len + 1);
	else
		for (i = 0; i <= len; i++)
			g_wr(buf, i, (uint8_t)spr_out[i]);
	return len; /* and DX 0, as the engine leaves it */
}

/* ---- what the checks compare ------------------------------------------------------------ */

/* Where the routine about to run writes, for the check against the original
 * from the same state (rewrite.c's rw_check): its destination, as long as it
 * writes there and 64 bytes more, which catch the original writing further.
 * sprintf's length isn't known before it runs: 2 KB. 0 for the ones that
 * write nothing. The arguments are at the stack pointer + 4, as below. */
int lib_check_window(int what, uint16_t *seg, uint16_t *off, uint32_t *len)
{
#define CW(k) rds16(SSA(rSP + 4 + 2 * (k)))
#define CP(k) FP(CW((k) + 1), CW(k))
	farptr d = CP(0);
	uint32_t n;
	switch (what) {
	case 1: /* strcpy */
		n = g_strlen(CP(2)) + 1;
		break;
	case 2: /* strcat */
		n = g_strlen(d) + g_strlen(CP(2)) + 1;
		break;
	case 3: /* memcpy */
		n = CW(4);
		break;
	case 4: /* setmem, memset */
		n = CW(2);
		break;
	case 5: /* sprintf, vsprintf */
		n = 0x800;
		break;
	default:
		return 0;
	}
#undef CW
#undef CP
	n += 64;
	if (n > 0x10000u - FP_OFF(d))
		n = 0x10000u - FP_OFF(d);
	*seg = FP_SEG(d);
	*off = FP_OFF(d);
	*len = n;
	return 1;
}

/* ---- the adapters: the translated code's calls --------------------------------------------- */

/* the caller's arguments: words from the stack pointer + 4 (past the far
 * return address) */
#define W(k) rds16(SSA(rSP + 4 + 2 * (k)))
#define P(k) FP(W((k) + 1), W(k))

static int lib_ret(int i, int64_t r)
{
	lib_host[i]++;
	rAX = (uint16_t)r;
	if (r & LIB_DX_DS)
		rDX = sDS;
	else if (!(r & LIB_KEEP_DX))
		rDX = (uint16_t)(r >> 16);
	return retf();
}

#define ADAPT(i, orig, expr)                                                        \
	do {                                                                        \
		int64_t r_;                                                         \
		if (DUE(i) || (r_ = (expr)) < 0) {                                  \
			lib_orig[i]++;                                              \
			return orig();                                              \
		}                                                                   \
		return lib_ret(i, r_);                                              \
	} while (0)

int rw_crt_5902(void) { ADAPT(L_STRLEN, rwo_crt_5902, lib_strlen(P(0))); }
int rw_crt_584d(void) { ADAPT(L_STRCPY, rwo_crt_584d, lib_strcpy(P(0), P(2))); }
int rw_crt_579f(void) { ADAPT(L_STRCAT, rwo_crt_579f, lib_strcat(P(0), P(2))); }
int rw_crt_581d(void) { ADAPT(L_STRCMP, rwo_crt_581d, lib_strcmp(P(0), P(2))); }
int rw_crt_58c1(void) { ADAPT(L_STRICMP, rwo_crt_58c1, lib_stricmp(P(0), P(2))); }
int rw_crt_57de(void) { ADAPT(L_STRCHR, rwo_crt_57de, lib_strchr(P(0), W(2))); }
int rw_crt_4d07(void) { ADAPT(L_MEMCPY, rwo_crt_4d07, lib_memcpy(P(0), P(2), W(4))); }
int rw_crt_4d2b(void) { ADAPT(L_SETMEM, rwo_crt_4d2b, lib_setmem(P(0), W(2), (uint8_t)W(3))); }
int rw_crt_4d51(void) { ADAPT(L_MEMSET, rwo_crt_4d51, lib_memset(P(0), W(2), W(3))); }
int rw_crt_21b2(void) { ADAPT(L_TOLOWER, rwo_crt_21b2, lib_tolower(W(0))); }
int rw_crt_21e2(void) { ADAPT(L_TOUPPER, rwo_crt_21e2, lib_toupper(W(0))); }
/* sprintf(buf, fmt, ...) and vsprintf(buf, fmt, args) */
int rw_crt_5754(void) { ADAPT(L_SPRINTF, rwo_crt_5754, lib_vsprintf(P(0), P(2), (uint16_t)(rSP + 12))); }
int rw_crt_577a(void) { ADAPT(L_SPRINTF, rwo_crt_577a, lib_vsprintf(P(0), P(2), W(4))); }
