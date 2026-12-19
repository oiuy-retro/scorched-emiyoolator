/*
 * The game's functions rewritten as plain C (see rewrite.h).
 */
#include "rewrite.h"
#include "cpu.h"
#include "ops.h"
#include "machine.h"
#include "nheap.h"
#include "gen.h"

#include <stdlib.h>
#include <string.h>

int rw_on;

/* ---- the rewritten functions ------------------------------------------------------------- */

#define DG 0x5048 /* the game's data segment */

/* int rand(void), Borland's: a 32-bit state times 0x015A4E35 plus one,
 * returning bits 16 to 30. Registers, the stack below the return address
 * and the instruction count are left as the original leaves them: SI and
 * DI pushed, then the near call to the long multiply (N_LXMUL) and its SI. */
#define RAND_LO 0xc2e6
#define RAND_HI 0xc2e8
static void rw_rand(void)
{
	uint32_t sp = rSP, state;
	uint16_t lo = rd16(LIN(sDS, RAND_LO)), hi = rd16(LIN(sDS, RAND_HI));
	uint16_t ret_ip = rd16(LIN(sSS, sp)), ret_cs = rd16(LIN(sSS, (uint16_t)(sp + 2)));

	wr16(LIN(sSS, (uint16_t)(sp - 2)), rSI);
	wr16(LIN(sSS, (uint16_t)(sp - 4)), rDI);
	wr16(LIN(sSS, (uint16_t)(sp - 6)), 0x1fb8); /* the call's return address */
	wr16(LIN(sSS, (uint16_t)(sp - 8)), rSI);    /* N_LXMUL's push si */
	state = ((uint32_t)hi << 16 | lo) * 0x015A4E35u + 1;
	wr16(LIN(sDS, RAND_LO), (uint16_t)state);
	wr16(LIN(sDS, RAND_HI), (uint16_t)(state >> 16));
	/* N_LXMUL leaves CX at the low word of 0x015A * lo when hi is not 0 */
	rCX = hi ? (uint16_t)(0x015Au * lo) : 0;
	rBX = lo;
	rDX = (uint16_t)(state >> 16);
	rAX = (uint16_t)((state >> 16) & 0x7fff);
	alu_logic(rAX, 2, 0x3f); /* the flags of "and ax, 0x7fff" */
	cpu.icount += hi ? 31 : 28;
	rSP = (uint16_t)(sp + 4);
	cpu.ip = ret_ip;
	sCS = ret_cs;
}

/* ---- the table ------------------------------------------------------------------------------ */

static const struct {
	const char *name;
	uint16_t cs, ip;
	const char *sig;
	void (*fn)(void);
} rw_tab[RW_COUNT] = {
#define RW(name, cs, ip, sig) { #name, cs, ip, sig, rw_##name },
#include "rewrite_list.h"
#undef RW
};

static uint8_t rw_ok[RW_COUNT];
static uint64_t rw_calls[RW_COUNT], rw_checked[RW_COUNT], rw_bad[RW_COUNT];
static int rw_inside, check_every;
static uint64_t check_n;

static int sig_ok(uint16_t cs, uint16_t ip, const char *sig)
{
	uint32_t a = LIN(cs, ip);
	char *end;
	while (*sig) {
		unsigned long b = strtoul(sig, &end, 16);
		if (end == sig || mem[a++] != (uint8_t)b)
			return 0;
		sig = end;
		while (*sig == ' ')
			sig++;
	}
	return 1;
}

void rw_init(int on, int check)
{
	int i, n = 0;
	for (i = 0; i < RW_COUNT; i++) {
		rw_ok[i] = (uint8_t)sig_ok(rw_tab[i].cs, rw_tab[i].ip, rw_tab[i].sig);
		if (rw_ok[i])
			n++;
		else
			LOG("rewrite: %s at %04x:%04x does not match this SCORCH.EXE, left to the original code",
			    rw_tab[i].name, rw_tab[i].cs, rw_tab[i].ip);
	}
	check_every = check > 0 ? check : 0;
	rw_on = on && n > 0;
	LOG("rewritten functions: %s (%d of %d usable)%s", rw_on ? "on" : "off", n, RW_COUNT,
	    rw_on && check_every ? ", checked against the original" : "");
}

void rw_stats(void)
{
	int i;
	for (i = 0; i < RW_COUNT; i++)
		if (rw_calls[i])
			LOG("rewrite %-12s %llu calls, %llu checked against the original, %llu different", rw_tab[i].name,
			    (unsigned long long)rw_calls[i], (unsigned long long)rw_checked[i],
			    (unsigned long long)rw_bad[i]);
}

/* ---- checking against the original ----------------------------------------------------------- */

void *vga_native_state(size_t *n);
void poll_state(uint64_t *ns, uint64_t *looks, int restore);

static uint8_t *mem_a, *mem_b, *vga_a, *vga_b;
static size_t mem_cap;

#define BAD(...)                                                                          \
	do {                                                                                  \
		if (rw_bad[id] < 20)                                                              \
			LOG(__VA_ARGS__);                                                             \
		bad = 1;                                                                          \
	} while (0)

static uint16_t flags_of(const Cpu *c)
{
	Cpu t = cpu;
	uint16_t f;
	cpu = *c;
	f = flags_get();
	cpu = t;
	return f;
}

static int rw_check(int id)
{
	size_t vn, n = nheap_top(), i;
	uint8_t *vs = vga_native_state(&vn);
	Cpu cpu_a, cpu_b;
	uint64_t ns_a, looks_a, ns_b, looks_b, ns_c, looks_c, deadline;
	CompiledFn orig = compiled_lookup(rw_tab[id].cs, rw_tab[id].ip);
	int r, bad = 0;

	if (!orig)
		return 0;
	if (n > mem_cap) {
		free(mem_a);
		free(mem_b);
		mem_a = malloc(n);
		mem_b = malloc(n);
		mem_cap = n;
	}
	if (!vga_a) {
		vga_a = malloc(vn);
		vga_b = malloc(vn);
	}
	/* the state before; then the rewrite's result */
	memcpy(mem_a, mem, n);
	memcpy(vga_a, vs, vn);
	cpu_a = cpu;
	poll_state(&ns_a, &looks_a, 0);
	rw_tab[id].fn();
	memcpy(mem_b, mem, n);
	memcpy(vga_b, vs, vn);
	cpu_b = cpu;
	poll_state(&ns_b, &looks_b, 0);
	/* back to the state before, and the original from there, with no
	 * interrupts until it returns (the rewrite took none either) */
	memcpy(mem, mem_a, n);
	memcpy(vs, vga_a, vn);
	cpu = cpu_a;
	poll_state(&ns_a, &looks_a, 1);
	deadline = cpu.deadline;
	cpu.deadline = UINT64_MAX;
	rw_inside = 1;
	orig();
	rw_inside = 0;
	cpu.deadline = deadline < cpu.icount ? deadline : cpu.icount;
	rw_checked[id]++;
	if (cpu.bail) {
		LOG("rewrite check %s: the original handed over to the interpreter, not compared", rw_tab[id].name);
		return 1;
	}
	poll_state(&ns_c, &looks_c, 0);
	for (r = 0; r < 8; r++)
		if (cpu.r[r].w != cpu_b.r[r].w)
			BAD("rewrite check %s: register %d is %04x, the rewrite left %04x", rw_tab[id].name, r, cpu.r[r].w,
			    cpu_b.r[r].w);
	for (r = 0; r < 6; r++)
		if (cpu.s[r] != cpu_b.s[r])
			BAD("rewrite check %s: segment %d is %04x, the rewrite left %04x", rw_tab[id].name, r, cpu.s[r],
			    cpu_b.s[r]);
	if (cpu.ip != cpu_b.ip)
		BAD("rewrite check %s: returns to %04x, the rewrite to %04x", rw_tab[id].name, cpu.ip, cpu_b.ip);
	if ((flags_get() & 0x8d5) != (flags_of(&cpu_b) & 0x8d5))
		BAD("rewrite check %s: the flags are %03x, the rewrite left %03x", rw_tab[id].name, flags_get() & 0x8d5,
		    flags_of(&cpu_b) & 0x8d5);
	if (cpu.icount != cpu_b.icount)
		BAD("rewrite check %s: %llu instructions, the rewrite counted %llu", rw_tab[id].name,
		    (unsigned long long)(cpu.icount - cpu_a.icount), (unsigned long long)(cpu_b.icount - cpu_a.icount));
	if (looks_c != looks_b || ns_c != ns_b)
		BAD("rewrite check %s: %llu looks at the time, the rewrite made %llu", rw_tab[id].name,
		    (unsigned long long)(looks_c - looks_a), (unsigned long long)(looks_b - looks_a));
	for (i = 0; i < n; i++)
		if (mem[i] != mem_b[i]) {
			BAD("rewrite check %s: memory %05lx is %02x, the rewrite left %02x", rw_tab[id].name, (unsigned long)i,
			    mem[i], mem_b[i]);
			break;
		}
	for (i = 0; i < vn; i++)
		if (vs[i] != vga_b[i]) {
			BAD("rewrite check %s: picture state byte %lu is %02x, the rewrite left %02x", rw_tab[id].name,
			    (unsigned long)i, vs[i], vga_b[i]);
			break;
		}
	if (bad)
		rw_bad[id]++;
	return 1;
}

int rw_run(int id)
{
	if (!rw_ok[id] || rw_inside)
		return 0;
	rw_calls[id]++;
	if (unlikely(check_every) && ++check_n % (uint64_t)check_every == 0)
		return rw_check(id);
	rw_tab[id].fn();
	return 1;
}
