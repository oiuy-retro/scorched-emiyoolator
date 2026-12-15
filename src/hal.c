/*
 * Native replacements for the game's hardware routines: see hal.h and the
 * list in hal_list.h. Each one does what the original routine does to memory,
 * registers and the devices, leaves CS:IP where the original would, and adds
 * roughly the original's instruction count, so the game keeps its pace.
 */
#include "hal.h"
#include "machine.h"

#include <stdlib.h>
#include <string.h>

int hal_on;

enum {
#define HAL(name, cs, ip, resume, sig) HAL_##name,
#include "hal_list.h"
#undef HAL
	HAL_COUNT
};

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
static uint64_t hal_runs[HAL_COUNT], hal_fallbacks[HAL_COUNT];

/* devices (pit.c, vga.c) */
int speaker_native_on(uint16_t reload);
void speaker_native_off(void);
uint16_t pit_native_ch0_up(void);
uint64_t pit_native_delay_end_ns(uint16_t hi, uint16_t lo, uint16_t prev);
void vga_native_dac_get(int i, uint8_t rgb[3]);
void vga_native_dac_set(int i, const uint8_t rgb[3]);
void vga_native_dac_ptr(int write, uint8_t index);
uint64_t vga_native_next_retrace_ns(void);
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
}

int hal_interp(uint16_t cs, uint16_t ip)
{
	int i;
	for (i = 0; i < HAL_COUNT; i++) {
		if (hal_tab[i].ip != ip || hal_tab[i].cs != cs)
			continue;
		if (!hal_tab[i].fn())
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

/* ---- sound and the timer -------------------------------------------------------------- */

/* void far sound(unsigned hz) */
int hal_sound(void)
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
int hal_nosound(void)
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
int hal_delay(void)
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
int hal_pal_read(void)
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
int hal_pal_rotate(void)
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
int hal_pal_write(void)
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
