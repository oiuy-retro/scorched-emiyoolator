/*
 * Native replacements for the game's hardware routines: see hal.h and the
 * list in hal_list.h. Each one does what the original routine does to memory,
 * registers and the devices, leaves CS:IP where the original would, and adds
 * roughly the original's instruction count, so the game keeps its pace.
 */
#include "hal.h"
#include "gamemenu.h"
#include "nheap.h"
#include "machine.h"
#include "platform.h"
#include "settings.h"
#include "ops.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int hal_on;

#define HAL(name, cs, ip, resume, sig) static int hal_##name(void);
#include "hal_list.h"
#undef HAL

static const struct {
	const char *name;
	uint16_t cs, ip, resume;
	const char *sig;
	int (*fn)(void);
} hal_tab[HAL_COUNT] = {
#define HAL(name, cs, ip, resume, sig) { #name, cs, ip, resume, sig, hal_##name },
#include "hal_list.h"
#undef HAL
};

static uint8_t hal_ok[HAL_COUNT];
uint8_t hal_ips[0x10000 / 8];
/* Fastgraph's VESA bank switch that the drawing code calls (see vesa_bank) */
#define BANK_SIG "53 88 16 f3 9f 88 16 f4 9f a1 6c bc f6 e2 50 33"
static int bank_fn_ok;
static uint64_t hal_runs[HAL_COUNT], hal_fallbacks[HAL_COUNT];

/* checking mode (SCORCH_NATIVE_CHECK=N) */
int hal_checking;
static int check_every, check_id = -1;

/* the whole-memory comparison of SCORCH_NATIVE_CHECK wants the data segment
 * in place (mv.c) */
int hal_check_active(void);
static const char *check_only; /* SCORCH_NATIVE_CHECK_ONLY: names containing this */
static uint64_t check_n[HAL_COUNT], check_runs[HAL_COUNT], check_bad[HAL_COUNT];


/* devices (pit.c, vga.c) */
int speaker_native_on(uint16_t reload);
void speaker_native_off(void);
uint16_t pit_native_ch0_up(void);
uint64_t pit_native_delay_end_ns(uint16_t hi, uint16_t lo, uint16_t prev);
void vga_native_dac_get(int i, uint8_t rgb[3]);
void vga_native_dac_set(int i, const uint8_t rgb[3]);
void vga_native_dac_ptr(int write, uint8_t index);
uint64_t vga_native_next_retrace_ns(void);
uint64_t vga_native_retrace_ns(void);
uint8_t *vga_native_modex(void);
uint8_t *vga_native_vesa(uint32_t *bank);
uint32_t vga_native_vram_mask(void);
void vga_native_set_bank(uint16_t dx);
void vga_native_seq(uint8_t index, uint8_t v);
void vga_native_gc(uint8_t index, uint8_t v);
void vga_native_latch(uint32_t off);
void vga_native_drawn(uint32_t writes);
extern int interp_xfer_kind;
uint32_t port_in(uint16_t port, int size);

static int sig_matches(uint16_t cs, uint16_t ip, const char *sig)
{
	uint32_t a = LIN(cs, ip);
	char *end;
	while (*sig) {
		unsigned long b = strtoul(sig, &end, 16);
		if (end == sig)
			return 0;
		if (mem[a++] != (uint8_t)b)
			return 0;
		sig = end;
		while (*sig == ' ')
			sig++;
	}
	return 1;
}

void hal_init(int on)
{
	int i, n = 0;
	for (i = 0; i < HAL_COUNT; i++) {
		hal_ok[i] = (uint8_t)sig_matches(hal_tab[i].cs, hal_tab[i].ip, hal_tab[i].sig);
		if (hal_ok[i])
			n++;
		else
			LOG("native: %s at %04x:%04x does not match this SCORCH.EXE, left to the original code",
			    hal_tab[i].name, hal_tab[i].cs, hal_tab[i].ip);
	}
	for (i = 0; i < HAL_COUNT; i++)
		if (hal_ok[i])
			hal_ips[hal_tab[i].ip >> 3] |= (uint8_t)(1 << (hal_tab[i].ip & 7));
	bank_fn_ok = sig_matches(0x4b31, 0x10be, BANK_SIG);
	if (getenv("SCORCH_NATIVE_CHECK"))
		check_every = atoi(getenv("SCORCH_NATIVE_CHECK"));
	check_only = getenv("SCORCH_NATIVE_CHECK_ONLY");
	hal_on = on && n > 0;
	LOG("native routines: %s (%d of %d usable)", hal_on ? "on" : "off", n, HAL_COUNT);
}

void hal_stats(void)
{
	int i;
	if (!hal_on)
		return;
	for (i = 0; i < HAL_COUNT; i++)
		if (hal_runs[i] || hal_fallbacks[i])
			LOG("native %-12s %llu runs, %llu left to the original", hal_tab[i].name,
			    (unsigned long long)hal_runs[i], (unsigned long long)hal_fallbacks[i]);
	for (i = 0; i < HAL_COUNT; i++)
		if (check_runs[i])
			LOG("native check %-12s %llu compared, %llu different", hal_tab[i].name,
			    (unsigned long long)check_runs[i], (unsigned long long)check_bad[i]);
}

/* ---- checking against the original ------------------------------------------------- */

static uint8_t *mem_a, *mem_b, *vga_a, *vga_b;
static Cpu cpu_a, cpu_b;
static uint64_t check_deadline;

void *vga_native_state(size_t *n);

static void check_start(int id)
{
	size_t vn;
	uint8_t *vs = vga_native_state(&vn);
	if (!mem_a) {
		mem_a = malloc(MEM_SIZE);
		mem_b = malloc(MEM_SIZE);
		vga_a = malloc(vn);
		vga_b = malloc(vn);
	}
	memcpy(mem_a, mem, MEM_SIZE);
	memcpy(vga_a, vs, vn);
	cpu_a = cpu;
	if (!hal_tab[id].fn())
		return; /* declined, nothing changed: just the original */
	memcpy(mem_b, mem, MEM_SIZE);
	memcpy(vga_b, vs, vn);
	cpu_b = cpu;
	memcpy(mem, mem_a, MEM_SIZE);
	memcpy(vs, vga_a, vn);
	cpu = cpu_a;
	/* no interrupts until the original is through, so both see the same */
	check_deadline = cpu.deadline;
	cpu.deadline = UINT64_MAX;
	check_id = id;
	hal_checking = 1;
	check_runs[id]++;
}

int hal_check_active(void)
{
	return check_every > 0;
}

void hal_check_done(int id)
{
	size_t vn, i;
	uint8_t *vs = vga_native_state(&vn);
	int r, bad = 0;

	if (!hal_checking || id != check_id)
		return;
	hal_checking = 0;
	check_id = -1;
	cpu.deadline = cpu.icount;
	for (r = 0; r < 8; r++)
		if (cpu.r[r].d != cpu_b.r[r].d) {
			if (check_bad[id] < 20)
				LOG("native check %s: register %d is %04x, native left %04x", hal_tab[id].name, r,
				    cpu.r[r].w, cpu_b.r[r].w);
			bad = 1;
		}
	for (r = 0; r < 6; r++)
		if (cpu.s[r] != cpu_b.s[r]) {
			if (check_bad[id] < 20)
				LOG("native check %s: segment %d is %04x, native left %04x", hal_tab[id].name, r,
				    cpu.s[r], cpu_b.s[r]);
			bad = 1;
		}
	/* what the original pushed and popped below the stack is not compared */
	{
		uint32_t sp = LIN(sSS, rSP);
		memcpy(mem_b + sp - 256, mem + sp - 256, 256);
	}
	for (i = 0; i < MEM_SIZE; i++)
		if (mem[i] != mem_b[i]) {
			if (check_bad[id] < 20)
				LOG("native check %s: memory %05lx is %02x, native left %02x", hal_tab[id].name, (unsigned long)i,
				    mem[i], mem_b[i]);
			bad = 1;
			break;
		}
	for (i = 0; i < vn; i++)
		if (vs[i] != vga_b[i]) {
			if (check_bad[id] < 20)
				LOG("native check %s: picture state byte %lu is %02x, native left %02x", hal_tab[id].name,
				    (unsigned long)i, vs[i], vga_b[i]);
			bad = 1;
			break;
		}
	if (bad)
		check_bad[id]++;
}

int hal_run(int id)
{
	if (!hal_ok[id])
		return 0;
	if (unlikely(check_every) && hal_tab[id].resume && !hal_checking && strncmp(hal_tab[id].name, "modes_", 6) && strncmp(hal_tab[id].name, "wide_", 5) && strncmp(hal_tab[id].name, "big_", 4) &&
	    (!check_only || strstr(hal_tab[id].name, check_only)) && ++check_n[id] % check_every == 0) {
		check_start(id);
		return 0;
	}
	return hal_tab[id].fn();
}

int hal_interp(uint16_t cs, uint16_t ip)
{
	int i;
	if (unlikely(hal_checking) && cs == hal_tab[check_id].cs && ip == hal_tab[check_id].resume)
		hal_check_done(check_id);
	for (i = 0; i < HAL_COUNT; i++) {
		if (hal_tab[i].ip != ip || hal_tab[i].cs != cs)
			continue;
		if (!hal_run(i))
			return 0;
		if (hal_tab[i].resume)
			cpu.ip = hal_tab[i].resume;
		return 1;
	}
	return 0;
}

/* ---- helpers ------------------------------------------------------------------------ */

#define RUN(id)                         \
	do {                            \
		if (!hal_ok[HAL_##id])  \
			return 0;       \
	} while (0)
#define DONE(id) (hal_runs[HAL_##id]++, 1)
#define DECLINE(id) (hal_fallbacks[HAL_##id]++, 0)

/* the k-th word argument of a far C function, at its entry */
static uint16_t arg(int k)
{
	return rd16(LIN(sSS, (uint16_t)(rSP + 4 + 2 * k)));
}

/* RETF (the caller removes the arguments) */
static void ret_far(void)
{
	cpu.ip = pop16();
	sCS = pop16();
	interp_xfer_kind = 2;
}

/*
 * Wait on the game's clock until t_ns, as the original's polling loop did:
 * interrupts are delivered on the way (the timer, the keyboard, the mouse),
 * returning to cs:ip, the native routine's entry, which is where the loop
 * would have been.
 */
static void wait_until_ns(uint64_t t_ns, uint16_t ip)
{
	for (;;) {
		uint64_t now = time_ns(), stop = t_ns, irq;
		if (now >= t_ns)
			break;
		irq = pit_next_irq_us() * 1000;
		if (irq > now && irq < stop)
			stop = irq;
		if (stop > now + 5000000)
			stop = now + 5000000;
		time_sleep_until_us((stop + 999) / 1000);
		compiled_checkpoint(ip);
	}
}

/* ---- the far heap (nheap.c) ------------------------------------------------------------ */

/* the runtime's heap routines keep the caller's DS at cs:30fc */
static void heap_ret(uint16_t seg, uint16_t off, int icount)
{
	wr16(LIN(sCS, 0x30fc), sDS);
	rDX = seg;
	rAX = off;
	cpu.icount += (uint64_t)icount;
	ret_far();
}

/* a new block of size bytes for malloc, farmalloc and realloc: 0 when the
 * native heap cannot give one (left to the runtime's own heap) */
static int heap_new(uint32_t size, uint16_t *seg)
{
	return nheap_on && size > 0 && size <= NHEAP_MAX && nheap_alloc(size, seg);
}

/* void far *malloc(unsigned size) */
static int hal_malloc(void)
{
	uint16_t seg;
	RUN(malloc);
	if (!heap_new(arg(0), &seg))
		return DECLINE(malloc);
	heap_ret(seg, 4, 60);
	return DONE(malloc);
}

/* void far *farmalloc(unsigned long size) */
static int hal_farmalloc(void)
{
	uint16_t seg;
	RUN(farmalloc);
	if (!heap_new(arg(0) | (uint32_t)arg(1) << 16, &seg))
		return DECLINE(farmalloc);
	heap_ret(seg, 4, 60);
	return DONE(farmalloc);
}

/* void far free(void far *block): blocks from the DOS heap go to the runtime */
static int hal_free(void)
{
	uint16_t seg = arg(1);
	RUN(free);
	if (!nheap_owns(seg))
		return DECLINE(free);
	nheap_free(seg);
	wr16(LIN(sCS, 0x30fc), sDS);
	rDX = seg;
	cpu.icount += 40;
	ret_far();
	return DONE(free);
}

/* realloc and farrealloc: a new block, the old one's data, the old one freed */
static int heap_realloc(int id, uint32_t size)
{
	uint16_t off = arg(0), seg = arg(1), nseg;
	uint32_t n;

	if (!nheap_on || (seg && !nheap_owns(seg)))
		return 0; /* the runtime's own block */
	if (!seg) { /* realloc(NULL, size) is malloc(size) */
		if (!heap_new(size, &nseg))
			return 0;
		heap_ret(nseg, 4, 60);
		return 1;
	}
	if (size == 0) { /* realloc(block, 0) frees it */
		nheap_free(seg);
		heap_ret(0, 0, 40);
		return 1;
	}
	if (!heap_new(size, &nseg)) { /* no larger block: the old one stays */
		heap_ret(0, 0, 40);
		return 1;
	}
	n = nheap_size(seg) + 4 - off;
	if (n > size)
		n = size;
	memcpy(mem + LIN(nseg, 4), mem + LIN(seg, off), n);
	nheap_free(seg);
	heap_ret(nseg, 4, 100 + n / 2);
	return 1;
}

/* void far *realloc(void far *block, unsigned size) */
static int hal_realloc(void)
{
	RUN(realloc);
	return heap_realloc(HAL_realloc, arg(2)) ? DONE(realloc) : DECLINE(realloc);
}

/* void far *farrealloc(void far *block, unsigned long size) */
static int hal_farrealloc(void)
{
	RUN(farrealloc);
	return heap_realloc(HAL_farrealloc, arg(2) | (uint32_t)arg(3) << 16) ? DONE(farrealloc)
	                                                                       : DECLINE(farrealloc);
}

/* ---- sound and the timer -------------------------------------------------------------- */

/* void far sound(unsigned hz) */
static int hal_sound(void)
{
	uint16_t f = arg(0);
	RUN(sound);
	if (f > 0x12) {
		uint16_t q = (uint16_t)(0x1234DDu / f);
		if (!speaker_native_on(q))
			return DECLINE(sound);
		rDX = (uint16_t)(0x1234DDu % f);
		rBX = q;
		rAX = (uint16_t)((q & 0xFF00) | (q >> 8));
		cpu.icount += 18;
	} else {
		rAX = 0x34DD;
		rDX = 0x12;
		rBX = f;
		cpu.icount += 11;
	}
	ret_far();
	return DONE(sound);
}

/* void far nosound(void) */
static int hal_nosound(void)
{
	uint8_t v;
	RUN(nosound);
	v = (uint8_t)port_in(0x61, 1);
	speaker_native_off();
	/* enter 2,0 left these below the stack */
	wr16(LIN(sSS, (uint16_t)(rSP - 2)), rBP);
	wr16(LIN(sSS, (uint16_t)(rSP - 4)), v);
	rAX = (uint16_t)(v & 0xFC);
	rDX = 0x61;
	cpu.icount += 11;
	ret_far();
	return DONE(nosound);
}

/* void far delay(unsigned ms): Borland's, timed by channel 0's count */
static int hal_delay(void)
{
	uint16_t ms = arg(0), c0;
	uint32_t k, target;
	uint64_t end;
	RUN(delay);
	k = (uint32_t)rd16(LIN(sDS, 0xc95c)) | (uint32_t)rd16(LIN(sDS, 0xc95e)) << 16;
	c0 = pit_native_ch0_up();
	target = c0 + ms * k;
	end = pit_native_delay_end_ns((uint16_t)(target >> 16), (uint16_t)target, c0);
	cpu.icount += 60;
	wait_until_ns(end, cpu.ip);
	ret_far();
	return DONE(delay);
}

/* ---- the colour table ------------------------------------------------------------------- */

#define PAL_SEG 0x5048
#define PAL_BUF 0x6862

/* void far pal_read(int first, int count): wait for the retrace, read the DAC
 * into the buffer */
static int hal_pal_read(void)
{
	uint8_t first = (uint8_t)arg(0), n = (uint8_t)arg(1), rgb[3] = { 0, 0, 0 };
	int i;
	RUN(pal_read);
	if (n == 0)
		return DECLINE(pal_read);
	wait_until_ns(vga_native_next_retrace_ns(), cpu.ip);
	for (i = 0; i < n; i++) {
		vga_native_dac_get(first + i, rgb);
		wr8(LIN(PAL_SEG, PAL_BUF + 3 * i), rgb[0]);
		wr8(LIN(PAL_SEG, PAL_BUF + 3 * i + 1), rgb[1]);
		wr8(LIN(PAL_SEG, PAL_BUF + 3 * i + 2), rgb[2]);
	}
	vga_native_dac_ptr(0, (uint8_t)(first + n));
	rAL = rgb[2];
	rCX = 0;
	rDX = 0x3C9;
	sES = PAL_SEG;
	cpu.icount += 20 + 7u * n;
	ret_far();
	return DONE(pal_read);
}

static void dac_write_buffer(uint8_t first, uint8_t n)
{
	int i;
	for (i = 0; i < n; i++) {
		uint8_t rgb[3];
		rgb[0] = rd8(LIN(sDS, PAL_BUF + 3 * i));
		rgb[1] = rd8(LIN(sDS, PAL_BUF + 3 * i + 1));
		rgb[2] = rd8(LIN(sDS, PAL_BUF + 3 * i + 2));
		vga_native_dac_set(first + i, rgb);
		rAL = rgb[2];
	}
	vga_native_dac_ptr(1, (uint8_t)(first + n));
	rCX = 0;
	rDX = 0x3C9;
}

/* void far pal_rotate(int first, int count): move the buffer's entries one
 * down (the first to the end), wait for the retrace, write them to the DAC */
static int hal_pal_rotate(void)
{
	uint8_t first = (uint8_t)arg(0), n = (uint8_t)arg(1), b0, b1, b2, b3;
	uint32_t a = LIN(sDS, PAL_BUF);
	int i;
	RUN(pal_rotate);
	if (n < 2)
		return DECLINE(pal_rotate);
	b0 = rd8(a);
	b1 = rd8(a + 1);
	b2 = rd8(a + 2);
	b3 = rd8(a + 3);
	for (i = 0; i < 3 * (n - 1); i++)
		wr8(a + i, rd8(a + i + 3));
	wr8(a + 3 * (n - 1), b0);
	wr8(a + 3 * (n - 1) + 1, b1);
	wr8(a + 3 * (n - 1) + 2, b2);
	wait_until_ns(vga_native_next_retrace_ns(), cpu.ip);
	rAH = b1;
	rBX = (uint16_t)(b2 | b3 << 8);
	sES = sDS;
	dac_write_buffer(first, n);
	cpu.icount += 40 + 7u * n;
	ret_far();
	return DONE(pal_rotate);
}

/* void far pal_write(int first, int count): wait for the retrace, write the
 * buffer to the DAC */
static int hal_pal_write(void)
{
	uint8_t first = (uint8_t)arg(0), n = (uint8_t)arg(1);
	RUN(pal_write);
	if (n == 0)
		return DECLINE(pal_write);
	wait_until_ns(vga_native_next_retrace_ns(), cpu.ip);
	dac_write_buffer(first, n);
	cpu.icount += 20 + 7u * n;
	ret_far();
	return DONE(pal_write);
}

/* ---- drawing ----------------------------------------------------------------------------- */

/* Fastgraph's state, in DGROUP */
#define FG_COLOR 0x99c9   /* byte: the colour */
#define FG_COLORW 0x99ca  /* word: the colour twice (VESA fills) */
#define FG_PITCH 0xb964   /* bytes per row */
#define FG_BANK0 0x9ff0   /* VESA: first bank of the page drawn on */
#define FG_WBANK 0x9fdc   /* far pointer: switch the bank for writing */
#define FG_RBANK 0x9fd4   /* far pointer: switch the bank for reading */

#define DS16(a) rd16(LIN(sDS, (a)))
#define DS8(a) rd8(LIN(sDS, (a)))
#define BP16(d) rd16(LIN(sSS, (uint16_t)(rBP + (d))))

/* Mode X with the picture at A000 (es), plain writes: the planes, or NULL */
static uint8_t *modex(void)
{
	return sES == 0xA000 ? vga_native_modex() : NULL;
}

/* a byte of plane p at offset o */
#define PLANE(v, o, p) (v)[((uint32_t)(uint16_t)(o) << 2) | (p)]

/* ---- mode changes and start-up probes ------------------------------------------------------ */

/* Fastgraph's colour table load (near, bl first entry, cx entries from ds:si):
 * if ds:99fc is set, wait for a retrace; then write the DAC. Checking mode
 * holds interrupts while the original runs, so there the timer ticks of the
 * wait show as a difference in the timer's counters (ds:ee74, ds:ee78) */
static int hal_dac_load(void)
{
	uint16_t n = rCX, i;
	uint8_t first = rBL;
	RUN(dac_load);
	if (n == 0 || n > 256)
		return DECLINE(dac_load);
	rDX = 0x3DA;
	if (DS8(0x99fc))
		wait_until_ns(vga_native_retrace_ns(), cpu.ip);
	for (i = 0; i < n; i++) {
		uint8_t rgb[3];
		rgb[0] = rd8(LIN(sDS, (uint16_t)(rSI + 3 * i)));
		rgb[1] = rd8(LIN(sDS, (uint16_t)(rSI + 3 * i + 1)));
		rgb[2] = rd8(LIN(sDS, (uint16_t)(rSI + 3 * i + 2)));
		vga_native_dac_set((uint8_t)(first + i), rgb);
		rAL = rgb[2];
	}
	vga_native_dac_ptr(1, (uint8_t)(first + n));
	rSI = (uint16_t)(rSI + 3 * n);
	rCX = 0;
	rDX = 0x3C9;
	cpu.icount += 10 + 9u * n;
	return DONE(dac_load);
}

/* Mode X set-up: all four planes on, then rep stosw clears the 256 KB */
static int hal_modex_clear(void)
{
	uint8_t *v;
	RUN(modex_clear);
	v = vga_native_modex();
	if (!v)
		return DECLINE(modex_clear);
	vga_native_seq(2, 0x0F);
	memset(v, 0, 0x40000);
	vga_native_drawn(0x8000);
	sES = 0xA000;
	rAX = 0;
	rDI = 0;
	rCX = 0;
	rDX = 0x3C4;
	cpu.icount += 7 + 0x8000;
	return DONE(modex_clear);
}

/* the joystick check: the port is pulsed, then read until an axis bit drops
 * or the count runs out. There is no game port: every bit stays high, so the
 * count runs out, as on a PC with none */
static int hal_joy_probe(void)
{
	RUN(joy_probe);
	if (rCX != 0)
		return DECLINE(joy_probe);
	cpu.ifl = 0;
	rAL = 0xFF;
	rCX = 0;
	cpu.icount += 2 + 6u * 8191 + 3;
	return DONE(joy_probe);
}

/* the bank switch the code would call through ds:ptr: the one Fastgraph
 * installs for a VESA BIOS, calling the BIOS's window function */
static int bank_fn(uint16_t ptr)
{
	return bank_fn_ok && DS16(ptr) == 0x10be && DS16(ptr + 2) == 0x4b31 && DS16(0xbc68) == 0x0180 &&
	       DS16(0xbc6a) == 0xF000;
}

/* that call, with what it leaves: the bank remembered, window A moved,
 * the window function's answer for window B */
static void vesa_bank(uint8_t bank)
{
	uint16_t pos = (uint16_t)((DS16(0xbc6c) & 0xFF) * bank);
	wr8(LIN(sDS, 0x9ff3), bank);
	wr8(LIN(sDS, 0x9ff4), bank);
	vga_native_set_bank(pos);
	rDX = pos;
	rAX = 0x014F;
	cpu.icount += 16;
}

/* VESA: the picture with the window at A000 (es), or NULL */
static uint8_t *vesa(void)
{
	uint32_t bank;
	return sES == 0xA000 ? vga_native_vesa(&bank) : NULL;
}

static uint32_t vesa_addr(uint16_t off)
{
	uint32_t bank;
	vga_native_vesa(&bank);
	return (bank + off) & vga_native_vram_mask();
}

/* point(x, y) after clipping: dx = x, ax = y */
static int hal_point_x(void)
{
	uint8_t *v = modex();
	uint16_t x = rDX, o;
	RUN(point_x);
	if (!v)
		return DECLINE(point_x);
	o = (uint16_t)(rAX * DS16(FG_PITCH) + (x >> 2));
	vga_native_seq(2, (uint8_t)(1 << (x & 3)));
	PLANE(v, o, x & 3) = DS8(FG_COLOR);
	vga_native_drawn(1);
	rBX = o;
	rCX = (uint16_t)((x & 0xFF00) | (x & 3));
	rDX = 0x3C4;
	rAX = (uint16_t)((1 << (x & 3)) << 8 | DS8(FG_COLOR));
	cpu.icount += 12;
	return DONE(point_x);
}

static int hal_point_v(void)
{
	uint8_t *v = vesa();
	uint32_t p;
	uint16_t o;
	RUN(point_v);
	if (!v || !bank_fn(FG_WBANK))
		return DECLINE(point_v);
	p = (uint32_t)rAX * DS16(FG_PITCH);
	o = (uint16_t)(rDX + p);
	vesa_bank((uint8_t)((p >> 16) + DS8(FG_BANK0) + ((uint32_t)(uint16_t)p + rDX > 0xFFFF)));
	v[vesa_addr(o)] = DS8(FG_COLOR);
	vga_native_drawn(1);
	rBX = o;
	rAL = DS8(FG_COLOR);
	cpu.icount += 9;
	return DONE(point_v);
}

/* getpixel(x, y): dx = x, ax = y; the colour in al */
static int hal_getpixel_x(void)
{
	uint8_t *v = modex();
	uint16_t x = rDX, o;
	RUN(getpixel_x);
	if (!v)
		return DECLINE(getpixel_x);
	o = (uint16_t)(rAX * DS16(FG_PITCH) + (x >> 2));
	vga_native_gc(4, x & 3);
	vga_native_latch(o);
	rAL = PLANE(v, o, x & 3);
	rAH = x & 3;
	rBX = o;
	rCX = x;
	rDX = 0x3CE;
	cpu.icount += 13;
	return DONE(getpixel_x);
}

static int hal_getpixel_v(void)
{
	uint8_t *v = vesa();
	uint32_t p;
	uint16_t o;
	RUN(getpixel_v);
	if (!v || !bank_fn(FG_RBANK))
		return DECLINE(getpixel_v);
	p = (uint32_t)rAX * DS16(FG_PITCH);
	o = (uint16_t)(rDX + p);
	vesa_bank((uint8_t)((p >> 16) + DS8(FG_BANK0) + ((uint32_t)(uint16_t)p + rDX > 0xFFFF)));
	rAL = v[vesa_addr(o)];
	rBX = o;
	cpu.icount += 9;
	return DONE(getpixel_v);
}

/* the C functions' point and pixel read (hal.h): the same work as the four
 * routines above, on arguments, in the game's data segment, without the
 * registers those leave to the code after them */
#define DG16(a) rd16(LIN(LOAD_SEG + 0x4F38, (a)))
#define DG8(a) rd8(LIN(LOAD_SEG + 0x4F38, (a)))
static int pk, tk_k; /* the pieces' scales, below */
uint16_t hal_c_dx;
static int c_plain(void)
{
	return hal_on && !hal_checking && pk == 1 && tk_k <= 1 && DG16(0x9a48) == 0xA000;
}

static int c_vesa_bank(uint16_t ptr, uint16_t x, uint16_t y, uint16_t *o)
{
	uint32_t p = (uint32_t)y * DG16(FG_PITCH);
	uint16_t pos;
	uint8_t bank;
	if (!(bank_fn_ok && DG16(ptr) == 0x10be && DG16(ptr + 2) == 0x4b31 && DG16(0xbc68) == 0x0180 &&
	      DG16(0xbc6a) == 0xF000))
		return 0;
	*o = (uint16_t)(x + p);
	bank = (uint8_t)((p >> 16) + DG8(FG_BANK0) + ((uint32_t)(uint16_t)p + x > 0xFFFF));
	pos = (uint16_t)((DG16(0xbc6c) & 0xFF) * bank);
	hal_c_dx = pos; /* what the bank switch leaves in dx */
	wr8(LIN(LOAD_SEG + 0x4F38, 0x9ff3), bank);
	wr8(LIN(LOAD_SEG + 0x4F38, 0x9ff4), bank);
	vga_native_set_bank(pos);
	return 1;
}

int hal_c_can_point(int vesa)
{
	uint32_t bank;
	if (!c_plain())
		return 0;
	if (!vesa)
		return hal_ok[HAL_point_x] && vga_native_modex();
	return hal_ok[HAL_point_v] && vga_native_vesa(&bank) && bank_fn_ok && DG16(FG_WBANK) == 0x10be &&
	       DG16(FG_WBANK + 2) == 0x4b31 && DG16(0xbc68) == 0x0180 && DG16(0xbc6a) == 0xF000;
}

int hal_c_point(int vesa, uint16_t x, uint16_t y)
{
	uint32_t bank;
	uint8_t *v;
	uint16_t o;
	if (!c_plain())
		return 0;
	if (!vesa) {
		if (!hal_ok[HAL_point_x] || !(v = vga_native_modex()))
			return 0;
		o = (uint16_t)(y * DG16(FG_PITCH) + (x >> 2));
		vga_native_seq(2, (uint8_t)(1 << (x & 3)));
		PLANE(v, o, x & 3) = DG8(FG_COLOR);
		vga_native_drawn(1);
		hal_runs[HAL_point_x]++;
		hal_c_dx = 0x3C4;
		return 1;
	}
	if (!hal_ok[HAL_point_v] || !(v = vga_native_vesa(&bank)) || !c_vesa_bank(FG_WBANK, x, y, &o))
		return 0;
	v[vesa_addr(o)] = DG8(FG_COLOR);
	vga_native_drawn(1);
	hal_runs[HAL_point_v]++;
	return 1; /* hal_c_dx: c_vesa_bank's */
}

int hal_c_getpixel(int vesa, uint16_t x, uint16_t y)
{
	uint32_t bank;
	uint8_t *v;
	uint16_t o;
	if (!c_plain())
		return -1;
	if (!vesa) {
		if (!hal_ok[HAL_getpixel_x] || !(v = vga_native_modex()))
			return -1;
		o = (uint16_t)(y * DG16(FG_PITCH) + (x >> 2));
		vga_native_gc(4, x & 3);
		vga_native_latch(o);
		hal_runs[HAL_getpixel_x]++;
		hal_c_dx = 0x3CE;
		return PLANE(v, o, x & 3);
	}
	if (!hal_ok[HAL_getpixel_v] || !(v = vga_native_vesa(&bank)) || !c_vesa_bank(FG_RBANK, x, y, &o))
		return -1;
	hal_runs[HAL_getpixel_v]++;
	return v[vesa_addr(o)];
}

/* rect(x1, x2, y1, y2), corners included, already clipped: di = x1, si = y1 */
static int hal_rect_x(void)
{
	uint8_t *v = modex();
	uint16_t x1 = rDI, x2 = BP16(8), y2 = BP16(12), pitch = DS16(FG_PITCH);
	uint16_t o, cols, rows, r;
	uint8_t c = DS8(FG_COLOR), lm, rm;
	RUN(rect_x);
	if (!v || (int16_t)x2 < (int16_t)x1 || (int16_t)y2 < (int16_t)rSI)
		return DECLINE(rect_x);
	o = (uint16_t)(rSI * pitch + (x1 >> 2));
	lm = DS8((uint16_t)(0x9b6e + (x1 & 3)));
	rm = DS8((uint16_t)(0x9b72 + (x2 & 3)));
	cols = (uint16_t)(x2 - (x1 & 0xFFFC)) >> 2;
	if (!cols)
		lm &= rm;
	rows = (uint16_t)(y2 - rSI + 1);
	for (r = 0; r < rows; r++, o = (uint16_t)(o + pitch)) {
		uint16_t k;
		int p;
		for (p = 0; p < 4; p++)
			if (lm & (1 << p))
				PLANE(v, o, p) = c;
		if (!cols)
			continue;
		for (k = 1; k < cols; k++) {
			uint8_t *d = &PLANE(v, o + k, 0);
			d[0] = d[1] = d[2] = d[3] = c;
		}
		for (p = 0; p < 4; p++)
			if (rm & (1 << p))
				PLANE(v, o + cols, p) = c;
	}
	vga_native_seq(2, cols ? rm : lm);
	vga_native_drawn((uint32_t)rows * (cols + 1u));
	wr16(LIN(sSS, (uint16_t)(rBP - 4)), (uint16_t)(pitch - cols - 1));
	rAX = (uint16_t)(c << 8 | c);
	rSI = 0;
	rDI = o;
	rBX = (uint16_t)(lm << 8 | rm);
	rCX = cols;
	rDX = 0x3C5;
	cpu.icount += 30 + (uint64_t)rows * (cols > 1 ? 18 : cols ? 15 : 10);
	return DONE(rect_x);
}

/* VESA: fill a run of n bytes at the window offset o with the colour word,
 * as rep stosw / rep stosb do */
static void vesa_run(uint8_t *v, uint16_t o, uint16_t n, uint16_t w)
{
	uint16_t i;
	for (i = 0; i < n; i++)
		v[vesa_addr((uint16_t)(o + i))] = (uint8_t)((i & 1) ? w >> 8 : w);
}

static int hal_rect_v(void)
{
	uint8_t *v = vesa();
	uint16_t x1 = rDI, x2 = BP16(8), y2 = BP16(12), pitch = DS16(FG_PITCH), w = DS16(FG_COLORW);
	uint16_t o, width, rows, r, skip;
	uint32_t p;
	uint8_t bank;
	RUN(rect_v);
	if (!v || !bank_fn(FG_WBANK) || (int16_t)x2 < (int16_t)x1 || (int16_t)y2 < (int16_t)rSI)
		return DECLINE(rect_v);
	p = (uint32_t)rSI * pitch;
	o = (uint16_t)(x1 + p);
	bank = (uint8_t)((p >> 16) + DS8(FG_BANK0) + ((uint32_t)(uint16_t)p + x1 > 0xFFFF));
	vesa_bank(bank);
	rows = (uint16_t)(y2 - rSI + 1);
	width = (uint16_t)(x2 + 1 - x1);
	skip = (uint16_t)(pitch - width);
	for (r = 0; r < rows; r++) {
		if ((uint32_t)o + width > 0xFFFF) {
			/* the row crosses into the next bank */
			uint16_t first = (uint16_t)(0x10000u - o);
			vesa_run(v, o, first, w);
			vesa_bank(++bank);
			vesa_run(v, 0, (uint16_t)(width - first), w);
			o = (uint16_t)(width - first + skip);
			cpu.icount += 20;
		} else {
			vesa_run(v, o, width, w);
			if ((uint32_t)o + width + skip > 0xFFFF)
				vesa_bank(++bank);
			o = (uint16_t)(o + width + skip);
		}
	}
	vga_native_drawn((uint32_t)rows * width);
	wr8(LIN(sSS, (uint16_t)(rBP - 6)), bank);
	rAX = w;
	rSI = 0;
	rDI = o;
	rBX = skip;
	rCX = 0;
	rDX = width;
	cpu.icount += 25 + (uint64_t)rows * 13;
	return DONE(rect_v);
}

/* the C functions' filled box (hal.h): the work of rect_x and rect_v above on
 * arguments, (x1, y1) to (x2, y2) with the corners, already clipped */
static void c_bank(uint8_t bank)
{
	wr8(LIN(LOAD_SEG + 0x4F38, 0x9ff3), bank);
	wr8(LIN(LOAD_SEG + 0x4F38, 0x9ff4), bank);
	vga_native_set_bank((uint16_t)((DG16(0xbc6c) & 0xFF) * bank));
}

uint16_t hal_c_rect_local;

int hal_c_can_rect(int vesa)
{
	uint32_t bank;
	if (!c_plain())
		return 0;
	if (!vesa)
		return hal_ok[HAL_rect_x] && vga_native_modex();
	return hal_ok[HAL_rect_v] && vga_native_vesa(&bank) && bank_fn_ok && DG16(FG_WBANK) == 0x10be &&
	       DG16(FG_WBANK + 2) == 0x4b31 && DG16(0xbc68) == 0x0180 && DG16(0xbc6a) == 0xF000;
}

int hal_c_rect(int vesa, uint16_t x1, uint16_t x2, uint16_t y1, uint16_t y2)
{
	uint16_t pitch = DG16(FG_PITCH), o, rows, r;
	uint32_t bank32;
	uint8_t *v;
	if (!hal_c_can_rect(vesa) || (int16_t)x2 < (int16_t)x1 || (int16_t)y2 < (int16_t)y1)
		return 0;
	rows = (uint16_t)(y2 - y1 + 1);
	if (!vesa) {
		uint16_t cols;
		uint8_t c = DG8(FG_COLOR), lm, rm;
		v = vga_native_modex();
		o = (uint16_t)(y1 * pitch + (x1 >> 2));
		lm = DG8((uint16_t)(0x9b6e + (x1 & 3)));
		rm = DG8((uint16_t)(0x9b72 + (x2 & 3)));
		cols = (uint16_t)(x2 - (x1 & 0xFFFC)) >> 2;
		if (!cols)
			lm &= rm;
		for (r = 0; r < rows; r++, o = (uint16_t)(o + pitch)) {
			uint16_t k;
			int p;
			for (p = 0; p < 4; p++)
				if (lm & (1 << p))
					PLANE(v, o, p) = c;
			if (!cols)
				continue;
			for (k = 1; k < cols; k++) {
				uint8_t *d = &PLANE(v, o + k, 0);
				d[0] = d[1] = d[2] = d[3] = c;
			}
			for (p = 0; p < 4; p++)
				if (rm & (1 << p))
					PLANE(v, o + cols, p) = c;
		}
		vga_native_seq(2, cols ? rm : lm);
		vga_native_drawn((uint32_t)rows * (cols + 1u));
		hal_runs[HAL_rect_x]++;
		hal_c_dx = 0x3C5;
		hal_c_rect_local = (uint16_t)(pitch - cols - 1);
		return 1;
	} else {
		uint16_t w = DG16(FG_COLORW), width = (uint16_t)(x2 + 1 - x1), skip = (uint16_t)(pitch - width);
		uint32_t p = (uint32_t)y1 * pitch;
		uint8_t bank;
		v = vga_native_vesa(&bank32);
		o = (uint16_t)(x1 + p);
		bank = (uint8_t)((p >> 16) + DG8(FG_BANK0) + ((uint32_t)(uint16_t)p + x1 > 0xFFFF));
		c_bank(bank);
		for (r = 0; r < rows; r++) {
			if ((uint32_t)o + width > 0xFFFF) {
				uint16_t first = (uint16_t)(0x10000u - o);
				vesa_run(v, o, first, w);
				c_bank(++bank);
				vesa_run(v, 0, (uint16_t)(width - first), w);
				o = (uint16_t)(width - first + skip);
			} else {
				vesa_run(v, o, width, w);
				if ((uint32_t)o + width + skip > 0xFFFF)
					c_bank(++bank);
				o = (uint16_t)(o + width + skip);
			}
		}
		vga_native_drawn((uint32_t)rows * width);
		hal_runs[HAL_rect_v]++;
		hal_c_dx = width;
		hal_c_rect_local = bank;
		return 1;
	}
}

/* Fastgraph's line: the two ends are sorted so the line runs downwards, from
 * ([99fe], ax) to ([bp+6], ax + si). The loops below follow the original's
 * step by step (Bresenham, stepping across when the error term is not
 * negative), so the same pixels are drawn and the registers end the same. */
#define FG_X0 0x99fe
#define FG_PLANES 0xbb20 /* Mode X: map mask for each set of planes */

/* stage 29: the line routines with their inputs as arguments (x1 the end's x,
 * ax the start's row, si the rows down, bp what the line's own code finds in
 * bp), for the C functions too (regs 0: no registers left) */
static int line_x(uint16_t x1_, uint16_t ax_, uint16_t si_, uint16_t bp_, int regs)
{
	uint8_t *v = regs ? modex() : vga_native_modex();
	uint16_t pitch = DS16(FG_PITCH), x0 = DS16(FG_X0), x1, bx, cx, si = si_, di, bp = bp_;
	uint8_t color = DS8(FG_COLORW), ah, al, mask = 0;
	uint32_t writes = 0;
	uint64_t steps = 0;
	int left;
	if (!v)
		return 0;
	x1 = x1_;
	/* out 3c5 with the map mask for planes m, then stosb with the colour */
#define LX_MASK(m) (mask = DS8((uint16_t)(FG_PLANES + ((m) & 0xF))))
#define LX_PUT()                                                \
	do {                                                    \
		for (int p_ = 0; p_ < 4; p_++)                  \
			if (mask & (1 << p_))                   \
				PLANE(v, di, p_) = color;       \
		writes++;                                       \
	} while (0)
#define LX_WRITE(m) do { LX_MASK(m); LX_PUT(); } while (0)
	di = (uint16_t)((x0 >> 2) + (uint16_t)(ax_ * pitch));
	ah = (uint8_t)(0x88 >> (x0 & 3));
	bx = (uint16_t)(x1 - x0);
	left = (int16_t)bx < 0;
	if (left)
		bx = (uint16_t)-bx;
	/* the plane bit moves to the next (or previous) one, and to the next
	 * byte when it wraps; returns that carry */
#define LX_STEP() (left ? (ah = (uint8_t)(ah << 1 | ah >> 7), ah & 1) : (ah = (uint8_t)(ah >> 1 | ah << 7), ah >> 7))
	if (bx >= si) {
		/* mostly across: gather the planes of one byte, write them once */
		al = ah;
		cx = bx;
		if (cx) {
			si = (uint16_t)(si << 1);
			bp = (uint16_t)(si - bx);
			bx = (uint16_t)(bx << 1);
			si = (uint16_t)(si - bx);
			bx = (uint16_t)(bx + si);
			do {
				steps++;
				if ((int16_t)bp >= 0) {
					LX_WRITE(al);
					di = (uint16_t)(di + pitch);
					bp = (uint16_t)(bp + si);
					if (LX_STEP())
						di = (uint16_t)(left ? di - 1 : di + 1);
					al = ah;
				} else {
					bp = (uint16_t)(bp + bx);
					if (LX_STEP()) {
						LX_WRITE(al);
						di = (uint16_t)(left ? di - 1 : di + 1);
						al = 0;
					}
					al |= ah;
				}
			} while (--cx);
		}
		al &= 0xF;
		bx = al;
		LX_WRITE(al);
		di++;
		al = color;
	} else {
		/* mostly down: one pixel per row */
		LX_WRITE(ah);
		cx = si;
		if (cx) {
			bx = (uint16_t)(bx << 1);
			bp = (uint16_t)(bx - si);
			si = (uint16_t)(si << 1);
			bx = (uint16_t)(bx - si);
			si = (uint16_t)(si + bx);
			do {
				steps++;
				if ((int16_t)bp < 0) {
					bp = (uint16_t)(bp + si);
				} else {
					if (LX_STEP())
						di = (uint16_t)(left ? di - 1 : di + 1);
					LX_MASK(ah);
					bp = (uint16_t)(bp + bx);
				}
				di = (uint16_t)(di + pitch);
				LX_PUT();
			} while (--cx);
		}
		al = color;
	}
#undef LX_MASK
#undef LX_PUT
#undef LX_WRITE
#undef LX_STEP
	vga_native_seq(2, mask);
	vga_native_drawn(writes);
	if (!regs)
		return 1;
	rAH = ah;
	rAL = al;
	rBX = bx;
	rCX = 0;
	rDX = 0x3C5;
	rSI = si;
	rDI = di;
	rBP = bp;
	cpu.icount += 20 + steps * 14;
	return 1;
}

static int hal_line_x(void)
{
	RUN(line_x);
	if (!line_x(BP16(6), rAX, rSI, rBP, 1))
		return DECLINE(line_x);
	return DONE(line_x);
}

#define FG_LBANK 0xbb31 /* VESA: the line's current bank */

static int line_v(uint16_t x1_, uint16_t ax_, uint16_t si_, uint16_t bp_, int regs)
{
	uint32_t vb_;
	uint8_t *v = regs ? vesa() : vga_native_vesa(&vb_);
	uint16_t pitch = DS16(FG_PITCH), x0 = DS16(FG_X0), bx, cx, si = si_, di, bp = bp_;
	uint8_t color = DS8(FG_COLORW), ah;
	uint32_t p, writes = 0, lb = LIN(sDS, FG_LBANK);
	uint64_t steps = 0;
	int c;
	if (!v || !bank_fn(FG_WBANK))
		return 0;
	p = (uint32_t)ax_ * pitch;
	di = (uint16_t)((uint16_t)p + x0);
	c = (uint32_t)(uint16_t)p + x0 > 0xFFFF;
	wr8(lb, (uint8_t)((p >> 16) + DS8(FG_BANK0) + c));
	vesa_bank(rd8(lb));
	ah = rAH; /* what the bank switch left */
	/* stosb, and the bank moving on or back while the line runs */
#define LV_PUT() (v[vesa_addr(di)] = color, writes++)
#define LV_NEXT() (wr8(lb, (uint8_t)(rd8(lb) + 1)), vesa_bank(rd8(lb)))
#define LV_PREV() (wr8(lb, (uint8_t)(rd8(lb) - 1)), vesa_bank(rd8(lb)))
#define ADD_DI(n) (c = (uint32_t)di + (n) > 0xFFFF, di = (uint16_t)(di + (n)), c)
	bx = (uint16_t)(x1_ - x0);
	if ((int16_t)bx >= 0) {
		if (bx >= si) {
			/* down and right, mostly across */
			cx = bx;
			if (cx) {
				si = (uint16_t)(si << 1);
				bp = (uint16_t)(si - bx);
				bx = (uint16_t)(bx << 1);
				si = (uint16_t)(si - bx);
				bx = (uint16_t)(bx + si);
				do {
					steps++;
					if ((int16_t)bp >= 0) {
						LV_PUT();
						if (ADD_DI(pitch))
							LV_NEXT();
						bp = (uint16_t)(bp + si);
					} else {
						bp = (uint16_t)(bp + bx);
						LV_PUT();
					}
					if (!++di)
						LV_NEXT();
				} while (--cx);
			}
			LV_PUT();
			di++;
		} else {
			/* down and right, mostly down */
			LV_PUT();
			cx = si;
			if (cx) {
				bx = (uint16_t)(bx << 1);
				bp = (uint16_t)(bx - si);
				si = (uint16_t)(si << 1);
				bx = (uint16_t)(bx - si);
				si = (uint16_t)(si + bx);
				do {
					steps++;
					if ((int16_t)bp < 0) {
						bp = (uint16_t)(bp + si);
						if (ADD_DI(pitch))
							LV_NEXT();
					} else if (!++di) {
						LV_NEXT();
						bp = (uint16_t)(bp + bx);
						di = (uint16_t)(di + pitch);
					} else {
						bp = (uint16_t)(bp + bx);
						if (ADD_DI(pitch))
							LV_NEXT();
					}
					LV_PUT();
				} while (--cx);
			}
		}
	} else {
		bx = (uint16_t)-bx;
		if (bx >= si) {
			/* down and left, mostly across */
			cx = bx;
			if (cx) {
				si = (uint16_t)(si << 1);
				bp = (uint16_t)(si - bx);
				bx = (uint16_t)(bx << 1);
				si = (uint16_t)(si - bx);
				bx = (uint16_t)(bx + si);
				do {
					steps++;
					if ((int16_t)bp >= 0) {
						LV_PUT();
						if (ADD_DI(pitch))
							LV_NEXT();
						bp = (uint16_t)(bp + si);
					} else {
						bp = (uint16_t)(bp + bx);
						LV_PUT();
					}
					if (!di--)
						LV_PREV();
				} while (--cx);
			}
			LV_PUT();
			di++;
		} else {
			/* down and left, mostly down */
			LV_PUT();
			cx = si;
			if (cx) {
				bx = (uint16_t)(bx << 1);
				bp = (uint16_t)(bx - si);
				si = (uint16_t)(si << 1);
				bx = (uint16_t)(bx - si);
				si = (uint16_t)(si + bx);
				do {
					steps++;
					if ((int16_t)bp < 0) {
						bp = (uint16_t)(bp + si);
						if (ADD_DI(pitch))
							LV_NEXT();
					} else {
						if (!di--)
							LV_PREV();
						bp = (uint16_t)(bp + bx);
						if (ADD_DI(pitch))
							LV_NEXT();
					}
					LV_PUT();
				} while (--cx);
			}
		}
	}
#undef LV_PUT
#undef LV_NEXT
#undef LV_PREV
#undef ADD_DI
	vga_native_drawn(writes);
	if (!regs)
		return 1;
	rAH = ah;
	rAL = color;
	rBX = bx;
	rCX = 0;
	rDX = pitch;
	rSI = si;
	rDI = di;
	rBP = bp;
	cpu.icount += 22 + steps * 9;
	return 1;
}

static int hal_line_v(void)
{
	RUN(line_v);
	if (!line_v(BP16(6), rAX, rSI, rBP, 1))
		return DECLINE(line_v);
	return DONE(line_v);
}

/* the C functions' line (hal.h): from (ds:99fe, ax) down si rows to x1,
 * already clipped, the start the upper end */
int hal_c_can_line(int vesa)
{
	uint32_t bank;
	if (!c_plain())
		return 0;
	if (!vesa)
		return hal_ok[HAL_line_x] && vga_native_modex();
	return hal_ok[HAL_line_v] && vga_native_vesa(&bank) && bank_fn_ok && DG16(FG_WBANK) == 0x10be &&
	       DG16(FG_WBANK + 2) == 0x4b31 && DG16(0xbc68) == 0x0180 && DG16(0xbc6a) == 0xF000;
}

int hal_c_line(int vesa, uint16_t x1, uint16_t ax, uint16_t si)
{
	if (!hal_c_can_line(vesa))
		return 0;
	if (!vesa) {
		if (!line_x(x1, ax, si, 0, 0))
			return 0;
		hal_runs[HAL_line_x]++;
		hal_c_dx = 0x3C5;
	} else {
		if (!line_v(x1, ax, si, 0, 0))
			return 0;
		hal_runs[HAL_line_v]++;
		hal_c_dx = DG16(FG_PITCH);
	}
	return 1;
}

/* getimage and putimage: the picture segment is DS:[9a48]; the buffer is
 * the far pointer [bp+6], width [bp+10], height [bp+12]. Rows are copied
 * from the current position upwards. */
#define FG_VSEG 0x9a48
#define BP_W(d, v) wr16(LIN(sSS, (uint16_t)(rBP + (d))), (uint16_t)(v))
#define BP_B(d, v) wr8(LIN(sSS, (uint16_t)(rBP + (d))), (uint8_t)(v))

static int image_args(uint16_t *w, uint16_t *h, uint16_t *off, uint16_t *seg)
{
	*off = BP16(6);
	*seg = BP16(8);
	*w = BP16(10);
	*h = BP16(12);
	/* nothing to copy (the loops would wrap) or a buffer in the picture itself */
	return *w && *h && *seg < 0xA000 && DS16(FG_VSEG) == 0xA000;
}

/* stage 29: the picture copies with their inputs as arguments (x, y the
 * corner, bo:bs the buffer, w by h), for the C functions too (regs 0: no
 * registers or frame left) */
static int getimage_x(uint16_t x, uint16_t y, uint16_t bo, uint16_t bs, uint16_t w, uint16_t h, int regs)
{
	uint8_t *v = vga_native_modex();
	uint16_t pitch = DS16(FG_PITCH), si0, di0, si = 0, di = 0, r;
	uint8_t plane, ah;
	uint32_t c, n = 0;
	if (!v)
		return 0;
	if (regs) {
		BP_W(-0x24, 0);
		BP_W(-0x10, pitch + 1);
	}
	ah = (uint8_t)((uint16_t)(y * pitch) >> 8);
	si0 = (uint16_t)(((int16_t)x >> 2) + (uint16_t)(y * pitch));
	plane = x & 3;
	di0 = bo;
	if (regs)
		BP_W(10, w - 1);
	for (c = 0; c < w; c++) {
		vga_native_gc(4, plane);
		si = si0;
		di = di0;
		for (r = 0; r < h; r++) {
			wr8(LIN(bs, di), PLANE(v, si, plane));
			di = (uint16_t)(di + w);
			si = (uint16_t)(si - pitch);
		}
		n += h;
		if (c + 1 == w)
			break;
		plane = (plane + 1) & 3;
		ah = 0;
		if (!plane)
			si0++;
		di0++;
	}
	/* the last byte read is in the latches */
	vga_native_latch((uint16_t)(si + pitch));
	hal_c_img_si0 = si0;
	hal_c_img_di0 = di0;
	hal_c_img_plane = plane;
	if (!regs)
		return 1;
	BP_W(-0x18, si0);
	BP_B(-0x20, plane);
	BP_W(-0x1c, di0);
	sES = bs;
	rAX = (uint16_t)(ah << 8 | plane);
	rBX = (uint16_t)(w - 1);
	rCX = 0;
	rDX = (uint16_t)(pitch + 1);
	rSI = si;
	rDI = di;
	cpu.icount += 25 + (uint64_t)w * 16 + (uint64_t)n * 4;
	return 1;
}

static int hal_getimage_x(void)
{
	uint16_t w, h, bo, bs;
	RUN(getimage_x);
	if (!image_args(&w, &h, &bo, &bs) || !getimage_x(rBX, rAX, bo, bs, w, h, 1))
		return DECLINE(getimage_x);
	return DONE(getimage_x);
}

/* VESA: copy n bytes between the window offset *wo and the buffer bs:*bo */
static void vesa_copy(uint8_t *v, int to_picture, uint16_t *wo, uint16_t bs, uint16_t *bo, uint16_t n)
{
	uint16_t i;
	for (i = 0; i < n; i++) {
		uint32_t a = vesa_addr(*wo), b = LIN(bs, *bo);
		if (to_picture)
			v[a] = rd8(b);
		else
			wr8(b, v[a]);
		(*wo)++;
		(*bo)++;
	}
}

/* the VESA loops, the same for both directions: wo is the window offset
 * (si for getimage, di for putimage), bank in [bp+bankvar] */
static uint8_t c_image_bank; /* the bank a C function's copy starts in */
/* for the C functions (hal_c_image): what the original's VESA copy leaves on
 * the stack below its frame, its pushes and the bank switch's calls (their
 * return addresses, 4b31:10be's bx, its two calls of the BIOS window
 * function at F000:0180, which pushes nothing), written as it would; and the
 * copies' last values that the original keeps in its frame */
static int c_img_stack;         /* 1 while a C function's VESA copy runs */
static uint16_t c_img_s;        /* the stack pointer after its push of ds */
static int c_img_put;           /* putimage's pushes, else getimage's */
static uint16_t c_img_bufseg;   /* what putimage's ds holds in its loop */
uint16_t hal_c_img_si0, hal_c_img_di0, hal_c_img_bank;
uint8_t hal_c_img_plane;

static void c_stk(uint16_t at, uint16_t v)
{
	wr16(LIN(sSS, at), v);
}

/* the bank switch called with the stack pointer at c, from ip */
static void c_img_bank_call(uint16_t c, uint16_t ip, uint16_t bx, uint8_t bank)
{
	c_stk((uint16_t)(c - 2), c_img_put ? 0x4a0b : 0x48bd);
	c_stk((uint16_t)(c - 4), ip);
	(void)bank; /* its ax (the window's position) at c - 8 goes under the second call */
	c_stk((uint16_t)(c - 6), bx);
	c_stk((uint16_t)(c - 12), 0x10d5); /* the first call, with ax pushed */
	c_stk((uint16_t)(c - 8), 0x4b31);  /* the second, after its pop */
	c_stk((uint16_t)(c - 10), 0x10dd);
}

static void vesa_image(uint8_t *v, int to_picture, uint16_t *wo, uint16_t bs, uint16_t *bo, uint16_t w,
		       uint16_t h, uint16_t step, int bankvar)
{
	static uint8_t own; /* the C functions' bank (bankvar 0): no frame */
	uint32_t bl = LIN(sSS, (uint16_t)(rBP + bankvar));
	uint16_t rows = h;
#define BL_RD() (bankvar ? rd8(bl) : own)
#define BL_WR(b) (bankvar ? wr8(bl, (b)) : (void)(own = (b)))
	if (!bankvar)
		own = c_image_bank;
	do {
		if ((uint32_t)*wo + w > 0xFFFF) {
			uint16_t rem = (uint16_t)(*wo + w), first = (uint16_t)(w - rem);
			vesa_copy(v, to_picture, wo, bs, bo, first);
			BL_WR((uint8_t)(BL_RD() + 1));
			if (c_img_stack) {
				uint16_t t = c_img_s;
				if (c_img_put) {
					c_stk((uint16_t)(t - 2), step);
					c_stk((uint16_t)(t - 4), rows);
					c_stk((uint16_t)(t - 6), rem);
					c_stk((uint16_t)(t - 8), c_img_bufseg);
				} else {
					c_stk((uint16_t)(t - 2), rem);
					c_stk((uint16_t)(t - 4), step);
					c_stk((uint16_t)(t - 6), rows);
					c_stk((uint16_t)(t - 8), 0xA000);
				}
				c_img_bank_call((uint16_t)(t - 8), c_img_put ? 0x0516 : 0x039f, w, BL_RD());
			}
			vesa_bank(BL_RD());
			vesa_copy(v, to_picture, wo, bs, bo, rem);
			cpu.icount += 20;
		} else {
			vesa_copy(v, to_picture, wo, bs, bo, w);
		}
		if (*wo < step) {
			BL_WR((uint8_t)(BL_RD() - 1));
			if (c_img_stack) {
				uint16_t t = c_img_s;
				c_stk((uint16_t)(t - 2), step);
				c_stk((uint16_t)(t - 4), rows);
				c_stk((uint16_t)(t - 6), c_img_put ? c_img_bufseg : 0xA000);
				c_img_bank_call((uint16_t)(t - 6), c_img_put ? 0x0534 : 0x03bd, w, BL_RD());
			}
			vesa_bank(BL_RD());
		}
		*wo = (uint16_t)(*wo - step);
	} while (--rows);
	hal_c_img_bank = BL_RD();
#undef BL_RD
#undef BL_WR
}

static int getimage_v(uint16_t x, uint16_t y, uint16_t bo, uint16_t bs, uint16_t w, uint16_t h, int regs)
{
	uint8_t *v = vga_native_vesa(&(uint32_t){0});
	uint16_t pitch = DS16(FG_PITCH), si;
	uint32_t p;
	uint8_t bank;
	if (!v || !bank_fn(FG_RBANK))
		return 0;
	p = (uint32_t)y * pitch;
	si = (uint16_t)(x + (uint16_t)p);
	bank = (uint8_t)((p >> 16) + DS8(FG_BANK0) + ((uint32_t)(uint16_t)p + x > 0xFFFF));
	if (regs)
		BP_B(-0x0c, bank);
	c_image_bank = bank;
	vesa_bank(bank);
	if (c_img_stack) {
		c_img_bank_call((uint16_t)(c_img_s + 2), 0x0352, si, bank);
		c_stk(c_img_s, sDS); /* push ds */
	}
	if (regs)
		BP_W(-0x08, sDS);
	vesa_image(v, 0, &si, bs, &bo, w, h, (uint16_t)(w + pitch), regs ? -0x0c : 0);
	if (!regs)
		return 1;
	sES = bs;
	rAX = (uint16_t)(w + pitch);
	rBX = w;
	rCX = 0;
	rDX = 0;
	rSI = si;
	rDI = bo;
	cpu.icount += 30 + (uint64_t)h * (12 + w / 2);
	return 1;
}

static int hal_getimage_v(void)
{
	uint16_t w, h, bo, bs;
	RUN(getimage_v);
	if (!image_args(&w, &h, &bo, &bs) || !getimage_v(rBX, rAX, bo, bs, w, h, 1))
		return DECLINE(getimage_v);
	return DONE(getimage_v);
}

static int putimage_x(uint16_t x, uint16_t y, uint16_t bo, uint16_t bs, uint16_t w, uint16_t h, int regs)
{
	uint8_t *v = regs ? modex() : vga_native_modex();
	uint16_t pitch = DS16(FG_PITCH), si0, di0, si = 0, di = 0, r;
	uint8_t plane, ah;
	uint32_t c, n = 0;
	if (!v)
		return 0;
	if (regs) {
		BP_W(-0x1e, 0);
		BP_W(-0x0a, pitch);
	}
	ah = (uint8_t)((uint16_t)(y * pitch) >> 8);
	di0 = (uint16_t)(((int16_t)x >> 2) + (uint16_t)(y * pitch));
	plane = x & 3;
	si0 = bo;
	if (regs)
		BP_W(10, w - 1);
	for (c = 0; c < w; c++) {
		si = si0;
		di = di0;
		for (r = 0; r < h; r++) {
			PLANE(v, di, plane) = rd8(LIN(bs, si));
			si = (uint16_t)(si + w);
			di = (uint16_t)(di - pitch);
		}
		n += h;
		if (c + 1 == w)
			break;
		plane = (plane + 1) & 3;
		ah = 0;
		if (!plane)
			di0++;
		si0++;
	}
	vga_native_seq(2, (uint8_t)(1 << plane));
	vga_native_drawn(n);
	hal_c_img_si0 = si0;
	hal_c_img_di0 = di0;
	hal_c_img_plane = plane;
	if (!regs)
		return 1;
	BP_W(-0x12, di0);
	BP_B(-0x1a, plane);
	BP_B(-0x18, 1 << plane);
	BP_W(-0x16, si0);
	rAX = (uint16_t)(ah << 8 | 1 << plane);
	rBX = (uint16_t)(w - 1);
	rCX = 0;
	rDX = pitch;
	rSI = si;
	rDI = di;
	cpu.icount += 25 + (uint64_t)w * 18 + (uint64_t)n * 5;
	return 1;
}

static int hal_putimage_x(void)
{
	uint16_t w, h, bo, bs;
	RUN(putimage_x);
	if (!image_args(&w, &h, &bo, &bs) || !putimage_x(rBX, rAX, bo, bs, w, h, 1))
		return DECLINE(putimage_x);
	return DONE(putimage_x);
}

static int putimage_v(uint16_t x, uint16_t y, uint16_t bo, uint16_t bs, uint16_t w, uint16_t h, int regs)
{
	uint32_t vb_;
	uint8_t *v = regs ? vesa() : vga_native_vesa(&vb_);
	uint16_t pitch = DS16(FG_PITCH), di;
	uint32_t p;
	uint8_t bank;
	if (!v || !bank_fn(FG_WBANK))
		return 0;
	p = (uint32_t)y * pitch;
	di = (uint16_t)(x + (uint16_t)p);
	bank = (uint8_t)((p >> 16) + DS8(FG_BANK0) + ((uint32_t)(uint16_t)p + x > 0xFFFF));
	if (regs)
		BP_B(-0x0e, bank);
	c_image_bank = bank;
	vesa_bank(bank);
	if (c_img_stack) {
		c_img_bank_call((uint16_t)(c_img_s + 2), 0x04cb, di, bank);
		c_stk(c_img_s, sDS); /* push ds */
	}
	if (regs)
		BP_W(-0x04, sDS);
	vesa_image(v, 1, &di, bs, &bo, w, h, (uint16_t)(w + pitch), regs ? -0x0e : 0);
	vga_native_drawn((uint32_t)w * h);
	if (!regs)
		return 1;
	rAX = (uint16_t)(w + pitch);
	rBX = w;
	rCX = 0;
	rDX = 0;
	rSI = bo;
	rDI = di;
	cpu.icount += 30 + (uint64_t)h * (12 + w / 2);
	return 1;
}

static int hal_putimage_v(void)
{
	uint16_t w, h, bo, bs;
	RUN(putimage_v);
	if (!image_args(&w, &h, &bo, &bs) || !putimage_v(rBX, rAX, bo, bs, w, h, 1))
		return DECLINE(putimage_v);
	return DONE(putimage_v);
}

/* the C functions' picture copies (hal.h): w by h from the corner (x, y)
 * upwards, to or from the buffer bs:bo */
int hal_c_can_image(int vesa, int put)
{
	uint32_t bank;
	if (!c_plain())
		return 0;
	if (!vesa)
		return hal_ok[put ? HAL_putimage_x : HAL_getimage_x] && vga_native_modex();
	return hal_ok[put ? HAL_putimage_v : HAL_getimage_v] && vga_native_vesa(&bank) && bank_fn_ok &&
	       DG16(put ? FG_WBANK : FG_RBANK) == 0x10be && DG16((put ? FG_WBANK : FG_RBANK) + 2) == 0x4b31 &&
	       DG16(0xbc68) == 0x0180 && DG16(0xbc6a) == 0xF000;
}

/* a buffer the copies may use: in the game's memory below the picture's, or
 * a block of the native heap (whose segments may be any number; the
 * routines above leave those to the original's code, which reaches them the
 * same way, byte by byte) */
int hal_c_buffer_ok(uint16_t seg)
{
	return seg < 0xA000 || nheap_owns(seg);
}

int hal_c_image(int vesa, int put, uint16_t x, uint16_t y, uint16_t bo, uint16_t bs, uint16_t w, uint16_t h,
                uint16_t frame)
{
	int id = vesa ? (put ? HAL_putimage_v : HAL_getimage_v) : (put ? HAL_putimage_x : HAL_getimage_x);
	uint16_t pitch = DG16(FG_PITCH);
	if (!hal_c_can_image(vesa, put) || !w || !h || !hal_c_buffer_ok(bs))
		return 0;
	/* frame: the original's bp; its stack pointer after its pushes of di and
	 * si is frame - 0x28 (getimage) or frame - 0x22 (putimage), then ds */
	c_img_stack = vesa;
	c_img_put = put;
	c_img_bufseg = bs;
	c_img_s = (uint16_t)(frame - (put ? 0x22 : 0x28) - 2);
	if (!(vesa ? (put ? putimage_v : getimage_v) : (put ? putimage_x : getimage_x))(x, y, bo, bs, w, h, 0)) {
		c_img_stack = 0;
		return 0;
	}
	c_img_stack = 0;
	hal_runs[id]++;
	hal_c_dx = vesa ? 0 : put ? pitch : (uint16_t)(pitch + 1);
	return 1;
}

/* ---- screen modes above 1024x768 (desktop builds) ------------------------------------------- */

/*
 * The game keeps its screen modes in a list of nine records (DGROUP:6B66,
 * 44h bytes each: a far pointer to the name, the size, the colours, the
 * pixel shape, eleven far pointers to the drawing driver, Fastgraph's mode
 * number), with the count at DGROUP:6DCA; its Graphics Mode choice takes up
 * to 20. Fastgraph, its graphics library, stops at 1024x768 (mode 27, VESA
 * 105h): the size of each of its modes is in its own tables (DGROUP:B926 ..
 * BA9A, one word per mode).
 *
 * On the desktop the list goes on past the nine: the extra records live in
 * free space of the fake BIOS ROM, copies of the 1024x768 record with another
 * size and name, and the count says how many there are. The routines above
 * read a record by its number; for a bigger mode they read the extra record
 * instead, and for the game's own nine the original code runs. When the game
 * starts a bigger mode, Fastgraph's mode 27 gets that size in its tables
 * (width, height, bytes per row, text columns and rows, 64 KB banks per
 * page) and the VESA BIOS offers 105h at that size, with picture memory for
 * one page, as 1 MB was for 1024x768. Fastgraph then sets the mode, clips and
 * draws exactly as it does at 1024x768, and the game reads the size back from
 * Fastgraph as it always did.
 *
 * The picture scale setting (settings.c) can have the game draw a bigger mode
 * at a share of its size, which the display then enlarges to the screen: at
 * 3840x2160 and 2x the game draws 1920x1080, so its text, tanks and weapons
 * are twice as big on the screen. The game only ever sees the size it draws.
 */
#define DG 0x5048          /* the game's data segment */
#define MODES 0x6b66       /* its screen modes */
#define MODE_LEN 0x44
#define MODE_COUNT 0x6dca
#define MODES_GAME 9       /* the game's own */
#define MODES_MAX 20       /* what the Graphics Mode choice takes */
#define XM_MAX (MODES_MAX - MODES_GAME)
#define XM_REC 0xe800      /* the extra records, in the fake BIOS ROM */
#define XM_NAME 0xed00     /* and their names */
#define FG_MODE 27         /* Fastgraph's 1024x768 256-colour mode */
#define XM_MAX_BANKS 255   /* Fastgraph keeps the bank in a byte */

static int xm_n;
static uint16_t xm_w[XM_MAX], xm_h[XM_MAX];  /* the size as the list names it */

/* the extra mode for a record offset (number * 44h), or -1 */
static int xm_of(uint16_t r)
{
	int k;
	if (r % MODE_LEN)
		return -1;
	k = r / MODE_LEN;
	return k >= MODES_GAME && k < MODES_GAME + xm_n ? k - MODES_GAME : -1;
}

/* the string at linear address a is s (read through rd8) */
static int far_str_is(uint32_t a, const char *s)
{
	for (;; a++, s++) {
		if (rd8(a) != (uint8_t)*s)
			return 0;
		if (!*s)
			return 1;
	}
}

static uint32_t xm_rec(int i)
{
	return LIN(BIOS_SEG, (uint16_t)(XM_REC + i * MODE_LEN));
}

static int xm_banks(int w, int h)
{
	return (int)(((uint32_t)w * (uint32_t)h + 0xFFFF) >> 16);
}

static inline int xm_valid(int w, int h)
{
	return w >= 1024 && h >= 576 && !(w == 1024 && h == 768) && w <= PIC_MAX_W && h <= PIC_MAX_H &&
	       (w & 7) == 0 && (h & 1) == 0 && xm_banks(w, h) <= XM_MAX_BANKS;
}

#ifndef PLATFORM_MIYOO
static void xm_add(int w, int h)
{
	int i;
	if (!xm_valid(w, h) || xm_n >= XM_MAX)
		return;
	for (i = 0; i < xm_n; i++)
		if (xm_w[i] == w && xm_h[i] == h)
			return;
	/* in order of size, then width, as the game's own list runs */
	for (i = xm_n; i > 0 && ((long)xm_w[i - 1] * xm_h[i - 1] > (long)w * h ||
	                         ((long)xm_w[i - 1] * xm_h[i - 1] == (long)w * h && xm_w[i - 1] > w)); i--) {
		xm_w[i] = xm_w[i - 1];
		xm_h[i] = xm_h[i - 1];
	}
	xm_w[i] = (uint16_t)w;
	xm_h[i] = (uint16_t)h;
	xm_n++;
}

/* the size in the game's settings file (GRAPHICS_MODE=WxH), so a mode chosen
 * before stays in the list on another screen */
static void xm_cfg_size(const char *dir, int *w, int *h)
{
	static const char *names[] = { "SCORCH.CFG", "scorch.cfg", "Scorch.cfg" };
	char path[1100], line[256];
	unsigned i;
	*w = *h = 0;
	for (i = 0; i < sizeof(names) / sizeof(names[0]); i++) {
		FILE *f;
		snprintf(path, sizeof(path), "%s/%s", dir ? dir : ".", names[i]);
		f = fopen(path, "r");
		if (!f)
			continue;
		while (fgets(line, sizeof(line), f))
			if (!strncmp(line, "GRAPHICS_MODE=", 14) && sscanf(line + 14, "%dx%d", w, h) != 2)
				*w = *h = 0;
		fclose(f);
		return;
	}
}

#endif

void hal_big_modes(const char *game_dir)
{
#ifndef PLATFORM_MIYOO
	/* the usual sizes up to the screen's (all of them without a window) */
	static const uint16_t sizes[][2] = {
		{ 1152, 864 }, { 1280, 960 }, { 1280, 1024 }, { 1600, 900 }, { 1600, 1200 },
		{ 1920, 1080 }, { 1920, 1200 }, { 2560, 1440 }, { 3840, 2160 },
	};
	int dw = 0, dh = 0, cw, ch, i, k;
	uint32_t last = LIN(DG, MODES + (MODES_GAME - 1) * MODE_LEN), name;
	char s[16];

	xm_n = 0;
	if (!hal_on || !hal_ok[HAL_modes_fgmode] || !hal_ok[HAL_modes_record])
		return;
	/* the game's list as this code knows it: nine, the last 1024x768 */
	if (rd16(LIN(DG, MODE_COUNT)) != MODES_GAME || rd16(last + 0x42) != FG_MODE ||
	    !far_str_is(LIN(rd16(last + 2), rd16(last)), "1024x768")) {
		LOG("screen modes: the game's list is not as expected, no bigger modes");
		return;
	}
	xm_cfg_size(game_dir, &cw, &ch);
	/* recorded sessions (virtual time) get them only for a bigger size in
	 * SCORCH.CFG: the longer list changes the game's timing, so the other
	 * replays stay exactly as they were */
	if (!mcfg.realtime && !xm_valid(cw, ch))
		return;
	plat_desktop_size(&dw, &dh);
	xm_add(cw, ch);
	if (dw > 0 && dh > 0)
		xm_add(dw & ~7, dh & ~1);
	for (i = 0; i < (int)(sizeof(sizes) / sizeof(sizes[0])); i++)
		if (dw <= 0 || dh <= 0 || (sizes[i][0] <= dw && sizes[i][1] <= dh))
			xm_add(sizes[i][0], sizes[i][1]);
	name = LIN(BIOS_SEG, XM_NAME);
	for (i = 0; i < xm_n; i++) {
		uint32_t r = xm_rec(i);
		for (k = 0; k < MODE_LEN; k++) /* through rd8: the list is in the data segment (mv.c) */
			wr8(r + (uint32_t)k, rd8(last + (uint32_t)k));
		snprintf(s, sizeof(s), "%dx%d", xm_w[i], xm_h[i]);
		memcpy(mem + name, s, strlen(s) + 1);
		wr16(r, (uint16_t)(name - LIN(BIOS_SEG, 0)));
		wr16(r + 2, BIOS_SEG);
		name += 16;
	}
	if (xm_n)
		wr16(LIN(DG, MODE_COUNT), (uint16_t)(MODES_GAME + xm_n));
	LOG("screen modes: %d bigger than 1024x768 in the game's list", xm_n);
#else
	(void)game_dir;
#endif
}

/* Fastgraph's mode 27 at w x h, or (w = 0) as it was */
static const uint16_t fg_tab[] = {
	0xb926, /* page size: 64 KB banks */
	0xb964, /* bytes per row */
	0xb9a2, /* text columns */
	0xba1e, /* text rows */
	0xba5c, /* width */
	0xba9a, /* height */
};
static uint16_t fg_orig[6];
static int fg_saved, fg_patched;
static int pk = 1; /* the pieces' scale (scale style "pieces"), else 1 */
static void big_tanks(int k);

static void fg_mode_size(int w, int h)
{
	uint16_t v[6];
	unsigned i;
	if (!fg_saved) {
		for (i = 0; i < 6; i++)
			fg_orig[i] = DS16((uint16_t)(fg_tab[i] + 2 + 2 * FG_MODE));
		fg_saved = 1;
	}
	if (w) {
		int n = settings_picture_scale(w, h);
		pk = 1;
		if (n > 1 && dset.scale_style == SCALE_STYLE_PIECES) {
			LOG("screen modes: %dx%d with the pieces %d times as big", w, h, n);
			pk = n;
		} else if (n > 1) {
			LOG("screen modes: %dx%d drawn at 1/%d", w, h, n);
			w = (w / n) & ~7;
			h = (h / n) & ~1;
		}
		v[0] = (uint16_t)xm_banks(w, h);
		v[1] = (uint16_t)w;
		v[2] = (uint16_t)(w / 8);
		v[3] = (uint16_t)(h / 16);
		v[4] = (uint16_t)w;
		v[5] = (uint16_t)h;
		vga_big_mode(w, h, v[0]);
		/* the game draws pixel by pixel at the CPU's pace: as fast as at
		 * 1024x768 for the screen as a whole */
		machine_speed((double)w * h / (1024.0 * 768.0));
	} else {
		memcpy(v, fg_orig, sizeof(v));
		pk = 1;
		vga_big_mode(0, 0, 0);
		machine_speed(1.0);
	}
	for (i = 0; i < 6; i++)
		wr16(LIN(sDS, (uint16_t)(fg_tab[i] + 2 + 2 * FG_MODE)), v[i]);
	fg_patched = w != 0;
	big_tanks(pk > 2 ? 2 : pk);
	if (w)
		LOG("screen modes: Fastgraph mode %d at %dx%d (%d banks)", FG_MODE, w, h, v[0]);
}

/* push word ds:[bx+6B68]; push word ds:[bx+6B66]: the name */
static int push_name(uint16_t r)
{
	int i = xm_of(r);
	if (i < 0)
		return 0;
	push16(rd16(xm_rec(i) + 2));
	push16(rd16(xm_rec(i)));
	cpu.icount += 2;
	return 1;
}

static int hal_modes_names_cfg(void)
{
	RUN(modes_names_cfg);
	return push_name(rBX) ? DONE(modes_names_cfg) : DECLINE(modes_names_cfg);
}

static int hal_modes_names_save(void)
{
	RUN(modes_names_save);
	return push_name(rBX) ? DONE(modes_names_save) : DECLINE(modes_names_save);
}

static int hal_modes_names_arg(void)
{
	RUN(modes_names_arg);
	return push_name(rBX) ? DONE(modes_names_arg) : DECLINE(modes_names_arg);
}

static int hal_modes_name_err1(void)
{
	RUN(modes_name_err1);
	return push_name(rBX) ? DONE(modes_name_err1) : DECLINE(modes_name_err1);
}

static int hal_modes_name_err2(void)
{
	RUN(modes_name_err2);
	return push_name(rBX) ? DONE(modes_name_err2) : DECLINE(modes_name_err2);
}

/* mov dx, ds:[si+6B68]; mov ax, ds:[si+6B66]: the names for the choice */
static int hal_modes_names_menu(void)
{
	int i = xm_of(rSI);
	RUN(modes_names_menu);
	if (i < 0)
		return DECLINE(modes_names_menu);
	rDX = rd16(xm_rec(i) + 2);
	rAX = rd16(xm_rec(i));
	cpu.icount += 2;
	return DONE(modes_names_menu);
}

/* mov di, ds:[bx+6BA8]: Fastgraph's mode number, as the driver starts the
 * mode; here Fastgraph's mode 27 gets the size wanted */
static int hal_modes_fgmode(void)
{
	int i = xm_of(rBX);
	RUN(modes_fgmode);
	if (i < 0) {
		if (fg_patched)
			fg_mode_size(0, 0);
		return DECLINE(modes_fgmode);
	}
	fg_mode_size(xm_w[i], xm_h[i]);
	rDI = rd16(xm_rec(i) + 0x42);
	cpu.icount += 1;
	return DONE(modes_fgmode);
}

/* mov ds:[bx+6B6A], ax and mov ds:[bx+6B6C], ax: the size Fastgraph reports */
static int hal_modes_width(void)
{
	int i = xm_of(rBX);
	RUN(modes_width);
	if (i < 0)
		return DECLINE(modes_width);
	wr16(xm_rec(i) + 4, rAX);
	cpu.icount += 1;
	return DONE(modes_width);
}

static int hal_modes_height(void)
{
	int i = xm_of(rBX);
	RUN(modes_height);
	if (i < 0)
		return DECLINE(modes_height);
	wr16(xm_rec(i) + 6, rAX);
	cpu.icount += 1;
	return DONE(modes_height);
}

/* ax = 6B66 + number * 44h; mov [bp-2], ds; mov [bp-4], ax: a far pointer to
 * the current record, which the game copies the driver from */
static int hal_modes_record(void)
{
	int i = xm_of((uint16_t)(rAX - MODES));
	RUN(modes_record);
	if (i < 0)
		return DECLINE(modes_record);
	wr16(LIN(sSS, (uint16_t)(rBP - 2)), BIOS_SEG);
	wr16(LIN(sSS, (uint16_t)(rBP - 4)), (uint16_t)(xm_rec(i) - LIN(BIOS_SEG, 0)));
	cpu.icount += 2;
	return DONE(modes_record);
}

/* imul ax, ax, n; cwd: the game multiplies a row count in 16 bits and
 * divides; on a screen taller than the game knew the product no longer fits.
 * Then the whole product goes to dx:ax for the idiv that follows, as a 32-bit
 * multiply would leave it; while it fits, the original code runs. */
static int wide_muldiv(int id)
{
	uint8_t n = rd8(LIN(hal_tab[id].cs, (uint16_t)(hal_tab[id].ip + 2)));
	int32_t v = (int32_t)(int16_t)rAX * n;
	if (v == (int16_t)v)
		return 0;
	rAX = (uint16_t)v;
	rDX = (uint16_t)((uint32_t)v >> 16);
	cpu.cf = 1;
	cpu.of = 1;
	cpu.icount += 2;
	return 1;
}

#define WIDE(id)                                                     \
	static int hal_##id(void)                                    \
	{                                                            \
		RUN(id);                                             \
		return wide_muldiv(HAL_##id) ? DONE(id) : DECLINE(id);       \
	}
WIDE(wide_sky1)
WIDE(wide_sky2)
WIDE(wide_sky3)
WIDE(wide_sky4)
WIDE(wide_sky5)
WIDE(wide_sky6)
WIDE(wide_sky7)
WIDE(wide_sky8)

/* ---- bigger pieces: the text, menus, tanks and weapons pk times as big ----------------------- */

/*
 * With the scale style "pieces" a mode above 1024x768 is drawn every pixel,
 * and the game's pieces are drawn pk times as big. They only change in such a
 * mode (pk > 1); elsewhere the original code runs.
 *
 * The menus and dialogs: the game's dialog toolkit (segment 4029) works as if
 * the screen were pk times smaller (W/pk x H/pk), with all its sizes as the
 * game made them. Where the toolkit draws (the drawing driver's point, lines
 * and boxes, the text printer, the screen saves under a dialog), what it asks
 * for at (x, y) is drawn pk times as big at (pk x, pk y); where it reads the
 * screen's size or the mouse it gets them divided by pk. So a dialog keeps its
 * layout and only grows, and the clicks land where it is drawn.
 */

/* a box of colour c straight into the picture, clipped as Fastgraph clips */
static void big_fill(int x, int y, int w, int h, uint8_t c)
{
	uint32_t bank, base, mask = vga_native_vram_mask();
	uint8_t *v = vga_native_vesa(&bank);
	int x1 = x, y1 = y, x2 = x + w - 1, y2 = y + h - 1, yy;
	uint16_t pitch = DS16(FG_PITCH);
	if (!v)
		return;
	if (x1 < (int16_t)DS16(0x9a06))
		x1 = (int16_t)DS16(0x9a06);
	if (x2 > (int16_t)DS16(0x9a08))
		x2 = (int16_t)DS16(0x9a08);
	if (y1 < (int16_t)DS16(0x9a0a))
		y1 = (int16_t)DS16(0x9a0a);
	if (y2 > (int16_t)DS16(0x9a0c))
		y2 = (int16_t)DS16(0x9a0c);
	if (x1 > x2 || y1 > y2)
		return;
	base = (uint32_t)DS8(FG_BANK0) << 16;
	for (yy = y1; yy <= y2; yy++) {
		uint32_t o = base + (uint32_t)yy * pitch + (uint32_t)x1;
		if ((o & mask) + (uint32_t)(x2 - x1 + 1) <= mask + 1)
			memset(v + (o & mask), c, (size_t)(x2 - x1 + 1));
	}
	vga_native_drawn((uint32_t)(x2 - x1 + 1) * (uint32_t)(y2 - y1 + 1));
}

/* the colour, as the driver's setcolor leaves it */
static void big_color(uint8_t c)
{
	wr8(LIN(sDS, FG_COLOR), c);
	wr8(LIN(sDS, FG_COLORW), c);
	wr8(LIN(sDS, (uint16_t)(FG_COLORW + 1)), c);
}

#define SP16(d) rd16(LIN(sSS, (uint16_t)(rSP + (d))))
#define SETSP16(d, v) wr16(LIN(sSS, (uint16_t)(rSP + (d))), (uint16_t)(v))
#define SETBP16(d, v) wr16(LIN(sSS, (uint16_t)(rBP + (d))), (uint16_t)(v))

/* the code segments of the game's helpers that draw for their caller: the
 * boxes (3ebb), circles (3edc) and the text printer (4699) */
static int big_helper(uint16_t cs)
{
	return cs == 0x3ebb || cs == 0x3edc || cs == 0x4699;
}

static const uint16_t big_virt_vars[] = { 0xef3e, 0xef3a, 0xef38, 0xef3c, 0xef40, 0xef42 };
#define BIG_NVARS ((int)(sizeof(big_virt_vars) / sizeof(big_virt_vars[0])))
static struct {
	int on, all;
	uint16_t real[BIG_NVARS], bp, v;
	int16_t d;
} big_virt;

/* a screen variable's real value, also inside such a stretch */
static uint16_t big_real(uint16_t a)
{
	int i;
	if (big_virt.on)
		for (i = 0; i < BIG_NVARS; i++)
			if (big_virt_vars[i] == a)
				return big_virt.real[i];
	return DS16(a);
}

/* where the toolkit calls the game's own drawing for a dialog or an item (the
 * dialog's and the items' draw routines): what they draw is the dialog's */
static int big_draw_site(uint16_t ip)
{
	return ip == 0x0409 || ip == 0x0454 || ip == 0x16db || ip == 0x187a || ip == 0x18bf || ip == 0x37d7;
}

/* the game's routines that draw the status line above the battlefield; it
 * is drawn as the toolkit draws, pk times as big (cs, first ip, end ip) */
static const uint16_t big_status[][3] = {
	{ 0x29c5, 0x0c62, 0x0fe1 }, /* the whole line */
	{ 0x2b26, 0x0b6e, 0x0c71 }, /* power and angle */
	{ 0x2b26, 0x0d78, 0x0f44 },
	{ 0x2b26, 0x135d, 0x14e9 },
	{ 0x3823, 0x0000, 0x0400 }, /* the second line */
	{ 0x234a, 0x017d, 0x02bd }, /* the wind */
	{ 0x35fd, 0x1ddb, 0x1fcf }, /* the main screen's title and footer */
	{ 0x33d2, 0x0285, 0x0323 }, /* a message in a box */
	{ 0x24b1, 0x045e, 0x04bb }, /* the start-up message */
};

static int big_in_status(uint16_t cs, uint16_t ip)
{
	unsigned i;
	for (i = 0; i < sizeof(big_status) / sizeof(big_status[0]); i++)
		if (cs == big_status[i][0] && ip > big_status[i][1] && ip <= big_status[i][2])
			return 1;
	return 0;
}

/* who drew, from a far return address cs:ip (into the code that called) and
 * that code's frame bp: past the helpers, the toolkit itself, the game's code
 * that the toolkit called to draw a dialog or item, or the status line;
 * then 1 */
static int big_ui_from(uint16_t cs, uint16_t ip, uint16_t bp)
{
	int n, field;
	for (n = 0; n < 8 && big_helper(cs); n++) {
		cs = rd16(LIN(sSS, (uint16_t)(bp + 4)));
		ip = rd16(LIN(sSS, (uint16_t)(bp + 2)));
		bp = rd16(LIN(sSS, bp));
	}
	if (cs == 0x4029 || big_in_status(cs, ip))
		return 1;
	/* the tanks' own drawing (3a22) that the status line's routines call
	 * (as the turret turns) is the battle's, not the line's */
	field = cs == 0x3a22;
	for (n = 0; n < 7 && bp; n++) {
		uint16_t rcs = rd16(LIN(sSS, (uint16_t)(bp + 4))), rip = rd16(LIN(sSS, (uint16_t)(bp + 2)));
		if (rcs == 0x4029)
			return big_draw_site(rip);
		if (rcs == 0x3a22)
			field = 1;
		else if (!field && big_in_status(rcs, rip))
			return 1;
		bp = rd16(LIN(sSS, bp));
	}
	return 0;
}

/* at a far routine's first instruction: its caller */
static int big_ui_entry(void)
{
	if (pk > 1 && big_virt.all && SP16(2) != 0x45f7)
		return 1;
	return pk > 1 && big_ui_from(SP16(2), SP16(0), rBP);
}

/* inside a far routine with a frame (bp set): its caller */
static int big_ui_frame(void)
{
	if (pk > 1 && big_virt.all && BP16(4) != 0x45f7)
		return 1;
	return pk > 1 && big_ui_from(BP16(4), BP16(2), BP16(0));
}

static int big_k(int v)
{
	return v * pk;
}

/*
 * The tanks and the weapons (stage 3). In such a mode the battle grows with
 * the pieces: the game's own tank shapes and sizes, its turrets, its shots'
 * icons, its shields and its blasts are tk_k times as big, so what the game
 * draws is also what it plays with (it finds a hit tank or shield by the
 * colour of the pixel the shot meets). tk_k is pk, at most 2: the game's own
 * routines that sit a tank on the ground keep a row of at most 21 pixels
 * under it (5 a side at 1x).
 */

/* the screen's pixel at (x, y), or 0 outside it */
static uint8_t *big_px(int x, int y)
{
	uint32_t bank, mask = vga_native_vram_mask();
	uint8_t *v = vga_native_vesa(&bank);
	if (!v || x < 0 || y < 0 || x > (int16_t)big_real(0xef3e) || y > (int16_t)big_real(0xef3a))
		return NULL;
	return v + ((((uint32_t)DS8(FG_BANK0) << 16) + (uint32_t)y * DS16(FG_PITCH) + (uint32_t)x) & mask);
}

/* the sky's colour at (x, y), as the game's sky pixel (33d2:1519) gives it
 * for each kind of sky (ds:5110), or -1 where it draws nothing */
static int big_sky_bit(int x, int y)
{
	uint32_t row = LIN(DS16(0x6248), (uint16_t)(DS16(0x6246) + x * 4));
	return rd8(LIN(rd16(row + 2), (uint16_t)(rd16(row) + (y >> 3)))) & (1 << (y & 7));
}

static int big_sky_tab(uint16_t a, int y)
{
	return (int16_t)rd16(LIN(DS16((uint16_t)(a + 2)), (uint16_t)(DS16(a) + 2 * y)));
}

static int big_sky(int x, int y)
{
	int t;
	switch (DS16(0x5110)) {
	case 0:
		return 0x78;
	case 2:
		if (!big_sky_bit(x, y))
			return 0x78;
		t = (int16_t)(uint16_t)(big_sky_tab(0x623e, y) * x) % 30;
		if (t < 0)
			t = -t;
		t -= big_sky_tab(0x6242, y);
		return t < 1 ? 0x78 : (uint8_t)(t + 0x78);
	case 3:
		if (!big_sky_bit(x, y))
			return (uint8_t)big_sky_tab(0x6242, y);
		t = (int16_t)DS16(0xecbe) ? (int16_t)(y - DS16(0xef40)) / (int16_t)DS16(0xecbe) : 0;
		return (uint8_t)((t > 20 ? 20 : t) + 0x82);
	case 4:
		return big_sky_bit(x, y) ? 0x78 : (uint8_t)big_sky_tab(0x6242, y);
	case 1:
	case 5:
	case 6:
		return (uint8_t)big_sky_tab(0x6242, y);
	}
	return -1;
}

static void big_put_sky(int x, int y)
{
	int c = big_sky(x, y);
	if (c >= 0)
		big_fill(x, y, 1, 1, (uint8_t)c);
}

/* the game's seven kinds of tank (DGROUP:6734, 12h bytes each): the turret's
 * length, its foot (x, y), the half width, the height, the shape (a far
 * pointer to dx, dy, colour bytes, 63h at the end; (0, 0) is the middle of
 * the bottom row) and the name; a tank takes its kind's sizes as it starts.
 * Here the sizes are made tk_k times as big, and the battle's tanks take
 * shapes tk_k times as big (each pixel a tk_k x tk_k block, kept in a block
 * of the native heap) where the game reads a kind's shape; the dialogs,
 * already drawn pk times as big, keep the original shapes. */
#define TK_TAB 0x6734
#define TK_KINDS 7
static uint16_t tk_orig[TK_KINDS][7];
static int tk_saved, tk_k = 1;
static uint16_t tk_seg, tk_off[TK_KINDS];

static void big_tanks(int k)
{
	int t, i, n, w, d;
	uint32_t o;
	if (k == tk_k)
		return;
	if (!tk_saved) {
		for (t = 0; t < TK_KINDS; t++)
			for (i = 0; i < 7; i++)
				tk_orig[t][i] = DS16((uint16_t)(TK_TAB + t * 0x12 + 2 * i));
		tk_saved = 1;
	}
	if (k > 1 && !tk_seg) {
		/* room for every shape at 4x */
		for (t = 0, n = 0; t < TK_KINDS; t++) {
			uint32_t s = LIN(tk_orig[t][6], tk_orig[t][5]);
			for (i = 0; i < 64 && rd8(s + 3 * i) != 0x63; i++)
				;
			n += i * 16 * 3 + 1;
		}
		if (!nheap_alloc((uint32_t)n, &tk_seg)) {
			LOG("pieces: no room for the tanks' shapes, they keep their size");
			tk_seg = 0;
			return;
		}
	}
	tk_k = k;
	o = 4;
	for (t = 0; t < TK_KINDS; t++) {
		uint16_t a = (uint16_t)(TK_TAB + t * 0x12);
		uint32_t s = LIN(tk_orig[t][6], tk_orig[t][5]);
		if (k == 1) {
			for (i = 0; i < 7; i++)
				wr16(LIN(sDS, (uint16_t)(a + 2 * i)), tk_orig[t][i]);
			continue;
		}
		for (i = 0; i < 5; i++)
			wr16(LIN(sDS, (uint16_t)(a + 2 * i)), (uint16_t)((int16_t)tk_orig[t][i] * k));
		tk_off[t] = (uint16_t)o;
		for (i = 0; i < 64 && rd8(s + 3 * i) != 0x63; i++) {
			int dx = (int8_t)rd8(s + 3 * i), dy = (int8_t)rd8(s + 3 * i + 1);
			uint8_t c = rd8(s + 3 * i + 2);
			for (d = 0; d < k; d++)
				for (w = 0; w < k; w++) {
					uint32_t q = LIN(tk_seg, (uint16_t)o);
					wr8(q, (uint8_t)(dx * k - k / 2 + w));
					wr8(q + 1, (uint8_t)(dy * k - d));
					wr8(q + 2, c);
					o += 3;
				}
		}
		wr8(LIN(tk_seg, (uint16_t)o), 0x63);
		o++;
	}
	LOG("pieces: the tanks %d times as big", k);
}

/* where the tank routines (3ae4) read a kind's shape (bx = kind * 12h):
 * the battle's tanks get it tk_k times as big, a dialog the original */
static void big_shape(uint16_t *seg, uint16_t *off)
{
	unsigned t = rBX / 0x12u;
	*seg = DS16((uint16_t)(rBX + 0x6740));
	*off = DS16((uint16_t)(rBX + 0x673e));
	if (tk_k > 1 && t < TK_KINDS && rBX % 0x12u == 0 && !big_ui_frame()) {
		*seg = tk_seg;
		*off = tk_off[t];
	}
}

#define BIG_SHAPE(id)                    \
	static int hal_##id(void)            \
	{                                    \
		RUN(id);                         \
		big_shape(&rDX, &rAX);           \
		cpu.icount += 2;                 \
		return DONE(id);                 \
	}
BIG_SHAPE(big_shape1)
BIG_SHAPE(big_shape2)
BIG_SHAPE(big_shape3)
BIG_SHAPE(big_shape5)

static int hal_big_shape4(void)
{
	uint16_t seg, off;
	RUN(big_shape4);
	big_shape(&seg, &off);
	push16(seg);
	push16(off);
	cpu.icount += 2;
	return DONE(big_shape4);
}

/* 24b1:10f7, as a round starts, past where the game sets its blasts' scale
 * (ds:50da, a double, from the Explosion Scale setting): tk_k times that */
static int hal_big_blast(void)
{
	uint32_t a = LIN(sDS, 0x50da);
	uint64_t b;
	double f;
	RUN(big_blast);
	if (tk_k > 1) {
		b = (uint64_t)rd32(a) | ((uint64_t)rd32(a + 4) << 32);
		memcpy(&f, &b, sizeof(f));
		f *= tk_k;
		memcpy(&b, &f, sizeof(b));
		wr32(a, (uint32_t)b);
		wr32(a + 4, (uint32_t)(b >> 32));
	}
	return DECLINE(big_blast);
}

/* the turret's pixel (3a22:03ed, called for each point of the line from its
 * foot): a tk_k x tk_k block, so the turret is as thick as the tank is big;
 * drawn where the original draws (not over the tanks or the ground), erased
 * where it is the turret's colour */
static int hal_big_turret(void)
{
	int x = (int16_t)SP16(4), y = (int16_t)SP16(6), i, j, h = tk_k / 2;
	int x1 = (int16_t)DS16(0xef42), x2 = (int16_t)DS16(0xef3c);
	uint16_t c = DS16(0xee50);
	uint8_t *p;
	RUN(big_turret);
	if (tk_k < 2 || big_ui_entry())
		return DECLINE(big_turret);
	if (x < x1 || x > x2)
		rAX = 0;
	else {
		for (j = 0; j < tk_k; j++)
			for (i = 0; i < tk_k; i++) {
				int px = x - h + i, py = y - h + j;
				if (px < x1 || px > x2 || !(p = big_px(px, py)))
					continue;
				if (c == 0x78) {
					if (*p == (uint8_t)DS16(0xee4e))
						big_put_sky(px, py);
				} else if (*p > 0x4f && (x != (int16_t)DS16(0xee4a) || y != (int16_t)DS16(0xee4c)))
					big_fill(px, py, 1, 1, (uint8_t)c);
			}
		rAX = 1;
	}
	ret_far();
	cpu.icount += 30;
	return DONE(big_turret);
}

/* the line iterator (182b:0733: x1, y1, x2, y2, then the callback for each
 * point) as it draws or erases a turret (callback 3a22:03ed) in a dialog,
 * drawn pk times as big already: the turret of the original length */
static int hal_big_turret_iter(void)
{
	int x1 = (int16_t)SP16(4), y1 = (int16_t)SP16(6);
	RUN(big_turret_iter);
	if (tk_k < 2 || SP16(14) != 0x3a22 || SP16(12) != 0x03ed || !big_ui_entry())
		return DECLINE(big_turret_iter);
	SETSP16(8, x1 + ((int16_t)SP16(8) - x1) / tk_k);
	SETSP16(10, y1 + ((int16_t)SP16(10) - y1) / tk_k);
	return DECLINE(big_turret_iter);
}

/* 3ae4:0113, the kind's picture (3ae4:0007: its shape at x = si, y = di,
 * then the turret's line x1, y1, x2, y2 on the stack): in a dialog, the
 * turret of the original size */
static int hal_big_preview(void)
{
	int i;
	RUN(big_preview);
	if (tk_k < 2 || !big_ui_frame())
		return DECLINE(big_preview);
	for (i = 0; i < 4; i++) {
		int a = (i & 1) ? (int16_t)rDI : (int16_t)rSI;
		SETSP16(2 * i, a + ((int16_t)SP16(2 * i) - a) / tk_k);
	}
	return DECLINE(big_preview);
}

/* the shot's icon (1b5a): each of its pixels a tk_k x tk_k block. The pixel
 * itself is drawn as the game asked; the rest of the block where it is sky
 * (the icon) or where it is the icon (the trail's colour over it) */
static int big_shot_point(void)
{
	int x = (int16_t)SP16(4), y = (int16_t)SP16(6), i, j, h = tk_k / 2;
	uint8_t c = (uint8_t)SP16(8), *p;
	for (j = 0; j < tk_k; j++)
		for (i = 0; i < tk_k; i++) {
			int px = x - h + i, py = y - h + j;
			if (px == x && py == y)
				big_fill(px, py, 1, 1, c);
			else if ((p = big_px(px, py)) && (c == 0xff ? *p > 0x77 : *p == 0xff))
				big_fill(px, py, 1, 1, c);
		}
	ret_far();
	cpu.icount += 20;
	return DONE(big_point);
}

/* the sky's pixel (33d2:1519) where the shot's icon is erased: the block */
static int hal_big_sky(void)
{
	int x = (int16_t)SP16(4), y = (int16_t)SP16(6), i, j, h = tk_k / 2;
	uint8_t *p;
	RUN(big_sky);
	if (tk_k < 2 || SP16(2) != 0x1b5a)
		return DECLINE(big_sky);
	for (j = 0; j < tk_k; j++)
		for (i = 0; i < tk_k; i++) {
			int px = x - h + i, py = y - h + j;
			if ((px == x && py == y) || ((p = big_px(px, py)) && *p == 0xff))
				big_put_sky(px, py);
		}
	ret_far();
	cpu.icount += 30;
	return DONE(big_sky);
}

/* the circle (3d80:026f: x, y, r, callback) where the tanks' shields are
 * drawn and erased (3a22): around a tank tk_k times as big. A shield of two
 * rings (r, then r - 1) keeps them side by side. */
static int big_ring1;
static int hal_big_shield(void)
{
	int r = (int16_t)SP16(8);
	uint16_t rip = SP16(0);
	RUN(big_shield);
	if (tk_k < 2 || SP16(2) != 0x3a22 || big_ui_entry())
		return DECLINE(big_shield);
	if (rip == 0x0ac7 && big_ring1)
		SETSP16(8, (r + 1) * tk_k - 1);
	else
		SETSP16(8, r * tk_k);
	big_ring1 = rip == 0x0a93;
	return DECLINE(big_shield);
}

/* 3a22:097a / 0989: the shield drawn only within 5 pixels of the tank's
 * middle (x - 5, x + 5): tk_k times that */
static int hal_big_shield_l(void)
{
	RUN(big_shield_l);
	if (tk_k < 2)
		return DECLINE(big_shield_l);
	rAX = (uint16_t)(rAX - 5 * tk_k);
	cpu.icount += 1;
	return DONE(big_shield_l);
}

static int hal_big_shield_r(void)
{
	RUN(big_shield_r);
	if (tk_k < 2)
		return DECLINE(big_shield_r);
	rAX = (uint16_t)(rAX + 5 * tk_k);
	cpu.icount += 1;
	return DONE(big_shield_r);
}

/* the driver (3f8e, called through ds:eef4 and on): point(x, y, c),
 * hline(x1, x2, y, c), vline(x, y1, y2, c), box(x1, y1, x2, y2, c) */
static int hal_big_point(void)
{
	RUN(big_point);
	if (!big_ui_entry()) {
		if (tk_k > 1 && SP16(2) == 0x1b5a)
			return big_shot_point();
		return DECLINE(big_point);
	}
	big_color((uint8_t)SP16(8));
	big_fill(big_k((int16_t)SP16(4)), big_k((int16_t)SP16(6)), pk, pk, (uint8_t)SP16(8));
	ret_far();
	cpu.icount += 20;
	return DONE(big_point);
}

static int hal_big_hline(void)
{
	int x1 = (int16_t)SP16(4), x2 = (int16_t)SP16(6), t;
	RUN(big_hline);
	if (!big_ui_entry())
		return DECLINE(big_hline);
	if (x1 > x2)
		t = x1, x1 = x2, x2 = t;
	big_color((uint8_t)SP16(10));
	big_fill(big_k(x1), big_k((int16_t)SP16(8)), big_k(x2 - x1 + 1), pk, (uint8_t)SP16(10));
	ret_far();
	cpu.icount += 40;
	return DONE(big_hline);
}

static int hal_big_vline(void)
{
	int y1 = (int16_t)SP16(6), y2 = (int16_t)SP16(8), t;
	RUN(big_vline);
	if (!big_ui_entry())
		return DECLINE(big_vline);
	if (y1 > y2)
		t = y1, y1 = y2, y2 = t;
	big_color((uint8_t)SP16(10));
	big_fill(big_k((int16_t)SP16(4)), big_k(y1), pk, big_k(y2 - y1 + 1), (uint8_t)SP16(10));
	ret_far();
	cpu.icount += 40;
	return DONE(big_vline);
}

static int hal_big_box(void)
{
	int x1 = (int16_t)SP16(4), y1 = (int16_t)SP16(6), x2 = (int16_t)SP16(8), y2 = (int16_t)SP16(10), t;
	RUN(big_box);
	if (!big_ui_entry())
		return DECLINE(big_box);
	if (x1 > x2)
		t = x1, x1 = x2, x2 = t;
	if (y1 > y2)
		t = y1, y1 = y2, y2 = t;
	big_color((uint8_t)SP16(12));
	big_fill(big_k(x1), big_k(y1), big_k(x2 - x1 + 1), big_k(y2 - y1 + 1), (uint8_t)SP16(12));
	ret_far();
	cpu.icount += 60;
	return DONE(big_box);
}

/* the screen save under a dialog, save(x1, y1, x2, y2) (3fe0:000d): the area
 * as drawn; its restore puts back what it saved */
static int hal_big_save(void)
{
	RUN(big_save);
	if (!big_ui_entry())
		return DECLINE(big_save);
	SETSP16(4, big_k((int16_t)SP16(4)));
	SETSP16(6, big_k((int16_t)SP16(6)));
	SETSP16(8, big_k((int16_t)SP16(8) + 1) - 1);
	SETSP16(10, big_k((int16_t)SP16(10) + 1) - 1);
	(void)DECLINE(big_save);
	return 0;
}

/* the text printer's pixels (4699:0684, call far [eef4] with x, y, colour):
 * for the toolkit, a block, and the call skipped */
static int big_text_px(void)
{
	uint8_t c = (uint8_t)SP16(4);
	if (!big_ui_frame())
		return 0;
	big_color(c);
	big_fill(big_k((int16_t)SP16(0)), big_k((int16_t)SP16(2)), pk, pk, c);
	rSP = (uint16_t)(rSP + 6);
	cpu.icount += 20;
	return 1;
}

static int hal_big_txpt1(void)
{
	RUN(big_txpt1);
	return big_text_px() ? DONE(big_txpt1) : DECLINE(big_txpt1);
}

static int hal_big_txpt2(void)
{
	RUN(big_txpt2);
	return big_text_px() ? DONE(big_txpt2) : DECLINE(big_txpt2);
}

/* TK_SHOW(dialog, x1, y1, x2, y2), the area to centre a dialog in: the
 * screen's edges as the toolkit sees them */
static int hal_big_show(void)
{
	int i;
	RUN(big_show);
	if (pk < 2 || SP16(2) == 0x4029)
		return DECLINE(big_show);
	for (i = 8; i <= 14; i += 2) {
		uint16_t v = SP16(i);
		if (v == big_real(0xef3e) || v == big_real(0xef3a))
			SETSP16(i, v / pk);
	}
	(void)DECLINE(big_show);
	return 0;
}

/* the mouse for the toolkit (45f7:0533 get, 0575 set) */
static int hal_big_mouse_x(void)
{
	RUN(big_mouse_x);
	if (!big_ui_frame())
		return DECLINE(big_mouse_x);
	rAX = (uint16_t)((int16_t)DS16(0x7036) / pk);
	cpu.icount += 1;
	return DONE(big_mouse_x);
}

static int hal_big_mouse_y(void)
{
	RUN(big_mouse_y);
	if (!big_ui_frame())
		return DECLINE(big_mouse_y);
	rAX = (uint16_t)((int16_t)DS16(0x7038) / pk);
	cpu.icount += 1;
	return DONE(big_mouse_y);
}

static int hal_big_mouse_set(void)
{
	RUN(big_mouse_set);
	if (!big_ui_frame())
		return DECLINE(big_mouse_set);
	wr16(LIN(sDS, 0x7036), (uint16_t)big_k((int16_t)BP16(6)));
	wr16(LIN(sDS, 0x7038), (uint16_t)big_k((int16_t)BP16(8)));
	rAX = DS16(0x7038);
	cpu.icount += 4;
	return DONE(big_mouse_set);
}

/* the status line: the battlefield starts below it (mov [ef40], ax: its
 * rows of 14 pixels and its margins), and the line reads the screen's width
 * and that edge as the toolkit does */
static int hal_big_field_top(void)
{
	RUN(big_field_top);
	if (pk < 2)
		return DECLINE(big_field_top);
	wr16(LIN(sDS, 0xef40), (uint16_t)big_k((int16_t)rAX));
	cpu.icount += 1;
	return DONE(big_field_top);
}

static int hal_big_status_top(void)
{
	RUN(big_status_top);
	if (pk < 2)
		return DECLINE(big_status_top);
	rAX = (uint16_t)((int16_t)big_real(0xef40) / pk);
	cpu.icount += 1;
	return DONE(big_status_top);
}

/*
 * Stretches of the game's code that lay out text or a box from the screen's
 * size: from the first instruction to the last, the screen's size (and the
 * main screen's battlefield edge, a word of the frame) read as the toolkit
 * reads it, divided by pk, and put back after.
 */
/* with n vars: the screen's size (2) or also the battlefield's edges (6) */
static void big_virt_on(int16_t bp_off, int n)
{
	int i;
	if (pk < 2 || big_virt.on)
		return;
	big_virt.on = 1;
	for (i = 0; i < BIG_NVARS; i++)
		big_virt.real[i] = DS16(big_virt_vars[i]);
	for (i = 0; i < n; i++)
		wr16(LIN(sDS, big_virt_vars[i]), (uint16_t)((int16_t)big_virt.real[i] / pk));
	big_virt.d = bp_off;
	if (bp_off) {
		big_virt.bp = rBP;
		big_virt.v = BP16(bp_off);
		SETBP16(bp_off, (int16_t)big_virt.v / pk);
	}
}

static void big_virt_off(void)
{
	int i;
	if (!big_virt.on)
		return;
	big_virt.on = 0;
	big_virt.all = 0;
	for (i = 0; i < BIG_NVARS; i++)
		wr16(LIN(sDS, big_virt_vars[i]), big_virt.real[i]);
	if (big_virt.d)
		wr16(LIN(sSS, (uint16_t)(big_virt.bp + big_virt.d)), big_virt.v);
}

#define BIG_VIRT(on_id, off_id, bp_off)            \
	static int hal_##on_id(void)               \
	{                                          \
		RUN(on_id);                        \
		big_virt_on(bp_off, 2);            \
		return DECLINE(on_id);             \
	}                                          \
	static int hal_##off_id(void)              \
	{                                          \
		RUN(off_id);                       \
		big_virt_off();                    \
		return DECLINE(off_id);            \
	}
BIG_VIRT(big_title_on, big_title_off, -58)
BIG_VIRT(big_msg_on, big_msg_off, 0)
BIG_VIRT(big_start_on, big_start_off, 0)

/* the shop (0ecc:01ca, from 2dd4:1308): a screen of its own, all of it drawn
 * as the toolkit draws, with the battlefield's edges too as it sees them */
static int hal_big_shop_on(void)
{
	RUN(big_shop_on);
	big_virt_on(0, BIG_NVARS);
	big_virt.all = big_virt.on;
	return DECLINE(big_shop_on);
}

static int hal_big_shop_off(void)
{
	RUN(big_shop_off);
	big_virt_off();
	return DECLINE(big_shop_off);
}

/* the mouse module keeping the pointer on the screen: the real screen,
 * also while the shop sees a smaller one (mov ax, [ef3e] / [ef3a]) */
#define BIG_MOUSE(id, a)                                       \
	static int hal_##id(void)                              \
	{                                                      \
		RUN(id);                                       \
		if (!big_virt.on)                              \
			return DECLINE(id);                    \
		rAX = big_real(a);                             \
		cpu.icount += 1;                               \
		return DONE(id);                               \
	}
BIG_MOUSE(big_mclamp1, 0xef3e)
BIG_MOUSE(big_mclamp2, 0xef3a)
BIG_MOUSE(big_mclamp3, 0xef3e)
BIG_MOUSE(big_mclamp4, 0xef3e)
BIG_MOUSE(big_mclamp5, 0xef3a)
BIG_MOUSE(big_mclamp6, 0xef3a)
BIG_MOUSE(big_mclamp7, 0xef3e)
BIG_MOUSE(big_mclamp8, 0xef3e)
BIG_MOUSE(big_mclamp9, 0xef3a)
BIG_MOUSE(big_mclamp10, 0xef3a)
BIG_MOUSE(big_mclamp11, 0xef3e)
BIG_MOUSE(big_mclamp12, 0xef3e)
BIG_MOUSE(big_mclamp13, 0xef3a)
BIG_MOUSE(big_mclamp14, 0xef3a)

/* the wind, at the battlefield's top right: mov ax / dx, [ef3e] / [ef40] */
#define BIG_READ(id, reg, a)                                   \
	static int hal_##id(void)                              \
	{                                                      \
		RUN(id);                                       \
		if (pk < 2)                                    \
			return DECLINE(id);                    \
		reg = (uint16_t)((int16_t)big_real(a) / pk);       \
		cpu.icount += 1;                               \
		return DONE(id);                               \
	}
BIG_READ(big_wind1, rDX, 0xef3e)
BIG_READ(big_wind2, rAX, 0xef40)
BIG_READ(big_wind3, rAX, 0xef3e)
BIG_READ(big_wind4, rAX, 0xef40)
BIG_READ(big_wind5, rAX, 0xef40)

/* getpixel(x, y) (4925:0007, ds:eef8) for what is drawn pk times as big */
static int hal_big_getpixel(void)
{
	uint32_t bank, mask = vga_native_vram_mask();
	uint8_t *v;
	int x, y;
	RUN(big_getpixel);
	if (!big_ui_entry() || !(v = vga_native_vesa(&bank)))
		return DECLINE(big_getpixel);
	x = big_k((int16_t)SP16(4));
	y = big_k((int16_t)SP16(6));
	if (x < 0 || y < 0 || x > (int16_t)big_real(0xef3e) || y > (int16_t)big_real(0xef3a))
		rAX = 0;
	else
		rAX = v[(((uint32_t)DS8(FG_BANK0) << 16) + (uint32_t)y * DS16(FG_PITCH) + (uint32_t)x) & mask];
	ret_far();
	cpu.icount += 20;
	return DONE(big_getpixel);
}

static int hal_big_status_w(void)
{
	RUN(big_status_w);
	if (pk < 2)
		return DECLINE(big_status_w);
	rAX = (uint16_t)((int16_t)big_real(0xef3e) / pk);
	cpu.icount += 1;
	return DONE(big_status_w);
}

/* the main screen's footer (version and copyright, one or two rows): the
 * battlefield's frame ends above it (sub dx, ax: its height), and whether it
 * takes two rows (cmp ax, dx: the copyright's width) */
static int hal_big_footer_h(void)
{
	RUN(big_footer_h);
	if (pk < 2)
		return DECLINE(big_footer_h);
	rDX = (uint16_t)alu_sub(rDX, (uint16_t)big_k((int16_t)rAX), 0, 2, FM_ALL);
	cpu.icount += 1;
	return DONE(big_footer_h);
}

static int hal_big_footer_w(void)
{
	RUN(big_footer_w);
	if (pk < 2)
		return DECLINE(big_footer_w);
	alu_sub((uint16_t)big_k((int16_t)rAX), rDX, 0, 2, FM_ALL);
	cpu.icount += 1;
	return DONE(big_footer_w);
}

/* the main screen: the battlefield starts right of the menu (a toolkit
 * dialog, so its edge is the toolkit's): mov [bp-58], ax */
static int hal_big_menu_x(void)
{
	RUN(big_menu_x);
	if (pk < 2)
		return DECLINE(big_menu_x);
	rAX = (uint16_t)big_k((int16_t)rAX);
	SETBP16(-58, rAX);
	cpu.icount += 1;
	return DONE(big_menu_x);
}

/* the game's own code using a dialog's edges (the toolkit's) to draw: the
 * four words x1, y1, x2, y2 at the stack's top, before a call */
static int big_rect_args(void)
{
	if (pk < 2)
		return 0;
	SETSP16(0, big_k((int16_t)SP16(0)));
	SETSP16(2, big_k((int16_t)SP16(2)));
	SETSP16(4, big_k((int16_t)SP16(4) + 1) - 1);
	SETSP16(6, big_k((int16_t)SP16(6) + 1) - 1);
	return 0;
}

/* the player set-up repainting the background where its dialog was */
static int hal_big_setup_bg(void)
{
	RUN(big_setup_bg);
	big_rect_args();
	return DECLINE(big_setup_bg);
}

/* the toolkit reading the screen's size: cmp word [ef3a], n; cmp ax, [m];
 * mov ax, [m] */
static uint16_t big_scr(uint16_t a)
{
	return (uint16_t)((int16_t)big_real(a) / pk);
}

static int big_cmp_mem_imm(uint16_t a, uint16_t imm)
{
	alu_sub(big_scr(a), imm, 0, 2, FM_ALL);
	cpu.icount += 1;
	return 1;
}

static int hal_big_scr1(void)
{
	RUN(big_scr1);
	if (pk < 2)
		return DECLINE(big_scr1);
	big_cmp_mem_imm(0xef3a, 0x12c);
	return DONE(big_scr1);
}

static int hal_big_scr2(void)
{
	RUN(big_scr2);
	if (pk < 2)
		return DECLINE(big_scr2);
	big_cmp_mem_imm(0xef3a, 0xd2);
	return DONE(big_scr2);
}

static int hal_big_scr3(void)
{
	RUN(big_scr3);
	if (pk < 2)
		return DECLINE(big_scr3);
	alu_sub(rAX, big_scr(0xef3e), 0, 2, FM_ALL);
	cpu.icount += 1;
	return DONE(big_scr3);
}

static int hal_big_scr4(void)
{
	RUN(big_scr4);
	if (pk < 2)
		return DECLINE(big_scr4);
	rAX = big_scr(0xef3e);
	cpu.icount += 1;
	return DONE(big_scr4);
}

static int hal_big_scr5(void)
{
	RUN(big_scr5);
	if (pk < 2)
		return DECLINE(big_scr5);
	alu_sub(rAX, big_scr(0xef3a), 0, 2, FM_ALL);
	cpu.icount += 1;
	return DONE(big_scr5);
}

static int hal_big_scr6(void)
{
	RUN(big_scr6);
	if (pk < 2)
		return DECLINE(big_scr6);
	rAX = big_scr(0xef3a);
	cpu.icount += 1;
	return DONE(big_scr6);
}

/* ---- the game's menus ------------------------------------------------------------------- */

/* the dialog layout routine runs as it was; before it, gamemenu.c may add an item */
static int hal_dlg_layout(void)
{
	RUN(dlg_layout);
	gamemenu_layout_hook();
	return 0;
}
