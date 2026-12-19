/*
 * 8253/8254 timer (ports 40h-43h), port 61h and the PC speaker.
 *
 * Channel 0 drives IRQ 0 at its programmed rate. Ticks that pass while an
 * earlier one is still pending are owed and delivered back to back, so the
 * game's tick counters keep pace with real time.
 *
 * The speaker is channel 2's square wave gated by port 61h bits 0-1. Every
 * change is time-stamped on the game's clock (the timer ticks it has been
 * given) and queued; the audio thread plays the queue back on its own steady
 * clock a fixed latency behind. So when the emulation falls behind and then
 * catches up in a burst of owed ticks, the sound keeps its tempo instead of
 * rushing and stalling with the bursts, and the audio clock only leans a few
 * percent towards the game's to stay in step (pitch never changes).
 */
#include "machine.h"

#include <math.h>
#include <stdlib.h>

#define PIT_HZ 1193182.0

typedef struct {
	uint16_t reload;  /* 0 means 65536 */
	uint8_t mode, rw, bcd;
	uint8_t write_hi; /* next write is the high byte */
	uint8_t read_hi;
	uint8_t latched;
	uint16_t latch;
	uint64_t start_ns; /* when the count was loaded */
} Channel;

static Channel ch[3];
static uint8_t port61;
static uint64_t next_irq_ns;
static int owed;
uint64_t pit_dropped; /* real time: ticks given up (statistics) */

int pic_requested(int irq);

static double period_ns(int c)
{
	uint32_t r = ch[c].reload ? ch[c].reload : 65536u;
	return r * 1e9 / PIT_HZ;
}

static uint16_t current_count(int c)
{
	uint32_t r = ch[c].reload ? ch[c].reload : 65536u;
	uint64_t elapsed = (uint64_t)((double)(time_ns() - ch[c].start_ns) * PIT_HZ / 1e9);
	uint32_t ph = (uint32_t)(elapsed % r);
	if (ch[c].mode == 3) {
		/* square wave: counts down by two, twice per period */
		uint32_t half = r / 2 ? r / 2 : 1;
		return (uint16_t)((r - 2 * (ph % half)) & ~1u);
	}
	return (uint16_t)(r - ph);
}

/* ---- the game's clock --------------------------------------------------------------- */

/*
 * Game time, as the audio thread follows it. Paced (the Windows build): the
 * game's own clock (machine.c), published as it goes. Otherwise: one timer
 * period for every IRQ 0 the game has taken, so ticks owed after a stall and
 * taken back to back still space what the game did between them as the game
 * saw it. Either way the audio thread adds the wall time since the last
 * update, but only a little (`ahead_ns`): a game held up longer than that
 * has stalled, and the audio waits for it. Written by the emulation thread,
 * read by the audio thread (seqlock).
 */
static uint64_t gclk_ns, gclk_wall_ns, gclk_ahead_ns = 2 * 54925400ull;
static volatile unsigned gclk_seq;

static uint64_t gclk_at(uint64_t g, uint64_t wall_at, uint64_t ahead, uint64_t wall_now)
{
	uint64_t d = wall_now > wall_at ? wall_now - wall_at : 0;
	return g + (d < ahead ? d : ahead);
}

static void gclk_set(uint64_t g, uint64_t ahead)
{
	__atomic_add_fetch(&gclk_seq, 1, __ATOMIC_SEQ_CST);
	gclk_ns = g;
	gclk_wall_ns = wall_ns();
	gclk_ahead_ns = ahead;
	__atomic_add_fetch(&gclk_seq, 1, __ATOMIC_SEQ_CST);
}

/* the emulation thread: IRQ 0 was delivered to the game */
void pit_tick_taken(void)
{
	uint64_t p = (uint64_t)period_ns(0);

	if (time_paced)
		pit_clock_now();
	else
		gclk_set(gclk_ns + p, 2 * p);
}

/* paced: the game's clock is time_ns(); between updates it runs at most
 * 5 ms on (the game naps about 3 ms at a time when it is ahead) */
void pit_clock_now(void)
{
	gclk_set(time_ns(), 5000000ull);
}

/* the game's clock for a speaker edge (emulation thread) */
static uint64_t game_clock_emu(void)
{
	if (time_paced)
		return time_ns();
	return gclk_at(gclk_ns, gclk_wall_ns, gclk_ahead_ns, wall_ns());
}

static uint64_t game_clock_audio(void)
{
	uint64_t g, w, a;
	unsigned s1, s2;
	do {
		s1 = __atomic_load_n(&gclk_seq, __ATOMIC_SEQ_CST);
		g = gclk_ns;
		w = gclk_wall_ns;
		a = gclk_ahead_ns;
		s2 = __atomic_load_n(&gclk_seq, __ATOMIC_SEQ_CST);
	} while ((s1 & 1) || s1 != s2);
	return gclk_at(g, w, a, wall_ns());
}

/* ---- speaker events --------------------------------------------------------------- */

typedef struct {
	uint64_t t;      /* game clock */
	uint16_t reload;
	uint8_t on;
} SpkEvent;

#define SPK_Q 16384
static SpkEvent spk_q[SPK_Q];
static volatile unsigned spk_head, spk_tail; /* written by emulation / audio thread */
static uint16_t spk_reload = 0;
static uint8_t spk_on;
static uint64_t spk_last_t, spk_on_t;
uint64_t spk_drops; /* edges that could not be queued */
uint64_t spk_queued;
uint64_t spk_samples, spk_audible; /* audio thread: samples played, of which non-zero */
uint64_t spk_loud;                /* samples loud enough to hear (|v| >= 1000) */
uint32_t spk_peak;
uint16_t spk_reload_min = 65535, spk_reload_max;
uint64_t spk_edge_first, spk_edge_last;
uint64_t spk_w61, spk_w42, spk_w43; /* raw port writes, before the speaker gate */
uint32_t spk_collapsed;             /* samples that ate more than one edge */
uint8_t spk_port61_last, spk_ch2_mode;

static FILE *spk_wav;

/* SCORCH_WAV=file: also write what the audio thread plays (raw 16-bit stereo) */
static void spk_wav_write(const int16_t *out, int frames)
{
	const char *p;
	if (!spk_wav) {
		static int tried;
		if (tried)
			return;
		tried = 1;
		p = getenv("SCORCH_WAV");
		if (!p || !p[0])
			return;
		spk_wav = fopen(p, "wb");
		if (!spk_wav)
			return;
	}
	fwrite(out, 4, (size_t)frames, spk_wav);
}

/*
 * The game makes some sounds last exactly as long as its own drawing takes:
 * the explosion crackle turns the speaker on for a few microseconds (5 us at
 * 25 MIPS, 3 us on the Mini, under 1 us on a desktop), shorter than one
 * sample, so how loud it came out, or whether it came out at all, depended
 * on the speed of the machine. Every pulse lasts at least this long.
 */
#define MIN_PULSE_NS 40000ull

FILE *sound_log;

static void speaker_changed(void)
{
	uint8_t on = (port61 & 3) == 3 && ch[2].mode == 3;
	uint16_t r = ch[2].reload;
	unsigned next;
	uint64_t t;

	spk_port61_last = port61;
	spk_ch2_mode = ch[2].mode;
	if (on == spk_on && (!on || r == spk_reload))
		return;
	if (sound_log) { /* --sound-log: each change of the tone, on the game's clock */
		if (on)
			fprintf(sound_log, "%llu us %.1f Hz\n", (unsigned long long)time_us(),
			        1193182.0 / (r ? r : 65536));
		else
			fprintf(sound_log, "%llu us off\n", (unsigned long long)time_us());
	}
	/* Never wait for the audio thread here: it plays on the game's clock
	 * now, so the queue only fills if the audio stopped. A wait would stall
	 * the game, and the stall is what made the sound stutter. */
	next = (spk_head + 1) % SPK_Q;
	if (next == spk_tail) {
		spk_drops++;
		return;
	}
	t = game_clock_emu();
	if (t < spk_last_t)
		t = spk_last_t;
	if (!on && spk_on && t < spk_on_t + MIN_PULSE_NS)
		t = spk_on_t + MIN_PULSE_NS;
	if (on && !spk_on)
		spk_on_t = t;
	spk_on = on;
	spk_reload = r;
	spk_queued++;
	if (on) {
		if (r < spk_reload_min)
			spk_reload_min = r;
		if (r > spk_reload_max)
			spk_reload_max = r;
	}
	if (!spk_edge_first)
		spk_edge_first = t;
	spk_edge_last = t;
	spk_last_t = t;
	spk_q[spk_head].t = t;
	spk_q[spk_head].reload = r;
	spk_q[spk_head].on = on;
	__atomic_store_n(&spk_head, next, __ATOMIC_RELEASE);
}

/* audio thread state */
static struct {
	double t;        /* game clock (ns) the output has reached */
	uint16_t reload;
	uint8_t on;
	double phase;    /* square wave phase, 0..1 */
	double lp;       /* low-pass state */
} aud;

#define LATENCY_NS 50e6   /* behind the game clock */
#define HOLD_NS 10e6      /* stop this close to the game clock (the game stalled) */
#define LEAN_NS 500e6     /* 5% faster when 25 ms behind, slower when ahead */
#define RESYNC_NS 250e6   /* further off than this: jump */
#define LEAN 0.05         /* at most 5% faster or slower to stay in step */

/* integral of the square wave (+1 then -1) over phase 0..x, x in [0,1) */
static double sq_int(double x)
{
	return x < 0.5 ? x : 1.0 - x;
}

/* the speaker's average over `out_ns` of real output time, from the
 * current state; advances the phase */
static double segment(double out_ns)
{
	double f, d, p0, p1, v;

	if (!aud.on || out_ns <= 0)
		return 0.0;
	f = PIT_HZ / (aud.reload ? aud.reload : 65536);
	if (f >= 18000)
		return 0.0; /* inaudible: the cone just sits there */
	d = f * out_ns / 1e9; /* periods */
	p0 = aud.phase;
	p1 = p0 + d;
	/* whole periods average to nothing */
	v = sq_int(p1 - floor(p1)) - sq_int(p0);
	aud.phase = p1 - floor(p1);
	return v / f * 1e9; /* ns-weighted level */
}

static void apply_event(const SpkEvent *e)
{
	/* writing the count or raising the gate restarts channel 2 with its
	 * output high, so every tone starts the same way */
	if (e->on)
		aud.phase = 0.0;
	aud.reload = e->reload;
	aud.on = e->on;
}

void speaker_render(int16_t *out, int frames, int rate)
{
	double dt = 1e9 / rate, target, err, speed, gnow = 0;
	unsigned tail = spk_tail;
	int i;

	target = (double)game_clock_audio() - LATENCY_NS;
	err = target - aud.t;
	if (err > RESYNC_NS || err < -RESYNC_NS) {
		/* far off (start, or a long stall): jump, keeping the state */
		while (tail != __atomic_load_n(&spk_head, __ATOMIC_ACQUIRE) && (double)spk_q[tail].t <= target) {
			apply_event(&spk_q[tail]);
			tail = (tail + 1) % SPK_Q;
		}
		aud.t = target;
		err = 0;
	}
	/* lean towards the game clock; hold when about to pass it */
	speed = 1.0 + err / LEAN_NS;
	if (speed > 1.0 + LEAN)
		speed = 1.0 + LEAN;
	if (speed < 1.0 - LEAN)
		speed = 1.0 - LEAN;
	for (i = 0; i < frames; i++) {
		double s = 0, t1, cur = aud.t;
		int ate = 0;
		if ((i & 31) == 0)
			gnow = (double)game_clock_audio();
		if (aud.t + HOLD_NS >= gnow) {
			/* the game stalled: keep sounding what it last set */
			s = segment(dt);
		} else {
			t1 = aud.t + dt * speed;
			while (tail != __atomic_load_n(&spk_head, __ATOMIC_ACQUIRE) && (double)spk_q[tail].t <= t1) {
				double et = (double)spk_q[tail].t;
				if (et > cur) {
					s += segment((et - cur) / speed);
					cur = et;
				}
				apply_event(&spk_q[tail]);
				tail = (tail + 1) % SPK_Q;
				ate++;
			}
			if (ate > 1)
				spk_collapsed++;
			s += segment((t1 - cur) / speed);
			aud.t = t1;
		}
		s /= dt;
		/* the speaker cone is no brick wall: soften the edges a little */
		aud.lp += (s - aud.lp) * 0.45;
		{
			int v = (int)(aud.lp * 7000);
			out[i * 2] = (int16_t)v;
			out[i * 2 + 1] = (int16_t)v;
			spk_samples++;
			if (v)
				spk_audible++;
			if (v >= 1000 || v <= -1000)
				spk_loud++;
			if ((uint32_t)(v < 0 ? -v : v) > spk_peak)
				spk_peak = (uint32_t)(v < 0 ? -v : v);
		}
	}
	spk_tail = tail;
	spk_wav_write(out, frames);
}

/* ---- timer --------------------------------------------------------------------------- */

static uint8_t pit_in(uint16_t port)
{
	int c = port & 3;
	uint16_t v;

	if (port == 0x61) {
		/* bit 4 toggles with memory refresh (15 us), bit 5 is channel 2's output */
		uint8_t r = port61 & 0x0F;
		uint64_t t = time_ns();
		if ((t / 15085) & 1)
			r |= 0x10;
		if (ch[2].mode == 3) {
			double p = period_ns(2);
			if (fmod((double)(t - ch[2].start_ns), p) < p / 2)
				r |= 0x20;
		}
		return r;
	}
	if (c == 3)
		return 0xFF;
	if (ch[c].latched) {
		v = ch[c].latch;
	} else {
		v = current_count(c);
	}
	if (ch[c].rw == 1) {
		ch[c].latched = 0;
		return (uint8_t)v;
	}
	if (ch[c].rw == 2) {
		ch[c].latched = 0;
		return (uint8_t)(v >> 8);
	}
	if (!ch[c].read_hi) {
		ch[c].read_hi = 1;
		if (ch[c].latched)
			return (uint8_t)v;
		ch[c].latch = v;
		ch[c].latched = 1;
		return (uint8_t)v;
	}
	ch[c].read_hi = 0;
	ch[c].latched = 0;
	return (uint8_t)(v >> 8);
}

static void reload_done(int c)
{
	ch[c].start_ns = time_ns();
	if (c == 0) {
		next_irq_ns = ch[0].start_ns + (uint64_t)period_ns(0);
		if (ch[0].reload != 0)
			LOG("pit: channel 0 at %.2f Hz", PIT_HZ / ch[0].reload);
	}
	if (c == 2)
		speaker_changed();
}

static void pit_out(uint16_t port, uint8_t v)
{
	int c = port & 3;

	if (port == 0x61) {
		spk_w61++;
		port61 = v;
		speaker_changed();
		return;
	}
	if (c == 3) {
		if (port == 0x43)
			spk_w43++;
		int sc = v >> 6, rw = (v >> 4) & 3;
		if (sc == 3)
			return; /* read-back */
		if (rw == 0) {
			ch[sc].latch = current_count(sc);
			ch[sc].latched = 1;
			ch[sc].read_hi = 0;
			return;
		}
		ch[sc].rw = (uint8_t)rw;
		ch[sc].mode = (v >> 1) & 7;
		if (ch[sc].mode > 5)
			ch[sc].mode -= 4;
		ch[sc].bcd = v & 1;
		ch[sc].write_hi = 0;
		ch[sc].read_hi = 0;
		ch[sc].latched = 0;
		if (sc == 2)
			speaker_changed();
		return;
	}
	if (port == 0x42)
		spk_w42++;
	switch (ch[c].rw) {
	case 1:
		ch[c].reload = v;
		reload_done(c);
		break;
	case 2:
		ch[c].reload = (uint16_t)(v << 8);
		reload_done(c);
		break;
	default:
		if (!ch[c].write_hi) {
			ch[c].reload = (uint16_t)((ch[c].reload & 0xFF00) | v);
			ch[c].write_hi = 1;
		} else {
			ch[c].reload = (uint16_t)((ch[c].reload & 0x00FF) | (v << 8));
			ch[c].write_hi = 0;
			reload_done(c);
		}
		break;
	}
}

static void advance(uint64_t now_us, int limit)
{
	uint64_t now = now_us * 1000;
	uint64_t p = (uint64_t)period_ns(0);
	int add = 0;

	if (mcfg.realtime && now > next_irq_ns + 1000000000ull) {
		pit_dropped += (now - next_irq_ns) / p;
		next_irq_ns = now; /* far behind (the device slept): skip ahead */
	}
	while (now >= next_irq_ns) {
		add++;
		next_irq_ns += p;
	}
	/* in real time, new ticks beyond `limit` owed are dropped; virtual time
	 * delivers every one (runs stay reproducible). The poll clock keeps none
	 * beyond the one waiting, as the PIC does: a tick that falls due while
	 * the last one waits is lost, so the timer can never shut out the
	 * keyboard when the game looks at the time often between checkpoints */
	if (poll_on)
		limit = pic_requested(0) ? 0 : 1;
	if ((mcfg.realtime || poll_on) && owed + add > limit) {
		int keep = owed < limit ? limit - owed : 0;
		pit_dropped += (uint64_t)(add - keep);
		add = keep;
	}
	owed += add;
	if (owed > 0 && !pic_requested(0)) {
		pic_raise(0);
		owed--;
	}
}

/* a machine that cannot keep up drops ticks (beyond 8 owed) instead of storming.
 * The paced Windows build has the spare time: keep up to 100 ms of ticks so
 * the game's 3648 Hz clock stays on the wall clock. */
void pit_update(uint64_t now_us)
{
	int limit = 8;

	if (mcfg.cpu_pace) {
		limit = (int)(100000000.0 / period_ns(0));
		if (limit < 8)
			limit = 8;
	}
	advance(now_us, limit);
}

/* after a sleep in real time: every tick that fell due meanwhile is owed, up to
 * 100 ms of them. A kernel may round a 0.2 ms sleep up to its 10 ms tick; with
 * the cap of 8 that lost most ticks (0.3.1 on the Mini: timer at 36%). */
void pit_update_slept(uint64_t now_us)
{
	int limit = (int)(100000000.0 / period_ns(0));
	advance(now_us, limit > 8 ? limit : 8);
}

uint64_t pit_next_irq_us(void)
{
	if (owed > 0)
		return time_us();
	return next_irq_ns / 1000;
}

void pit_init(void)
{
	int c;
	for (c = 0; c < 3; c++) {
		ch[c].reload = 0;
		ch[c].mode = 3;
		ch[c].rw = 3;
	}
	ch[1].reload = 18;
	ch[2].reload = 1331;
	ch[0].start_ns = 0;
	next_irq_ns = (uint64_t)period_ns(0);
	port_register(0x40, 0x43, pit_in, pit_out);
	port_register(0x61, 0x61, pit_in, pit_out);
}


/* ---- native sound and timing (hal.c) ---------------------------------------------------
 *
 * The replaced sound(), nosound() and delay() set the tone and read the clock
 * here directly instead of through ports 42h, 43h and 61h. The speaker state
 * below is kept as the port writes would have left it, so code that still
 * reads port 61h sees the same thing.
 */

/* sound(): tone on at PIT_HZ / reload, as one change (the port writes made
 * up to three, the first with the old count). Returns 0, changing nothing,
 * when channel 2 is in a state the port writes would treat differently. */
int speaker_native_on(uint16_t reload)
{
	if (port61 & 3) {
		if (ch[2].rw != 3 || ch[2].write_hi)
			return 0;
	} else {
		port61 |= 3;
		ch[2].rw = 3;
		ch[2].mode = 3;
		ch[2].bcd = 0;
		ch[2].latched = 0;
		ch[2].read_hi = 0;
	}
	ch[2].write_hi = 0;
	ch[2].reload = reload;
	ch[2].start_ns = time_ns();
	speaker_changed();
	return 1;
}

/* nosound() */
void speaker_native_off(void)
{
	port61 &= (uint8_t)~3;
	speaker_changed();
}

/* channel 0's count as the game reads it for delay(): latched, both bytes,
 * inverted so that it counts up */
uint16_t pit_native_ch0_up(void)
{
	return (uint16_t)~current_count(0);
}

/* the count (inverted, as above) after e input clocks of channel 0 */
static uint16_t ch0_up_at(uint64_t e)
{
	uint32_t r = ch[0].reload ? ch[0].reload : 65536u;
	uint32_t ph = (uint32_t)(e % r);
	if (ch[0].mode == 3) {
		uint32_t half = r / 2 ? r / 2 : 1;
		return (uint16_t)~((r - 2 * (ph % half)) & ~1u);
	}
	return (uint16_t)~(r - ph);
}

/* the next clock after e where the count may jump back up: the start of the
 * next half (square wave: halves of r / 2 clocks, plus one clock when r is
 * odd) or of the next period */
static uint64_t ch0_next_run(uint64_t e)
{
	uint32_t r = ch[0].reload ? ch[0].reload : 65536u;
	uint32_t ph = (uint32_t)(e % r);
	uint64_t base = e - ph;
	if (ch[0].mode == 3) {
		uint32_t half = r / 2 ? r / 2 : 1;
		if (ph < half)
			return base + half;
		if (ph < 2 * half && 2 * half < r)
			return base + 2 * half;
	}
	return base + r;
}

/*
 * When Borland's delay() returns, on the game's clock. It reads the counter
 * (inverted, so counting up) in a loop; the target is 32 bits, the high word
 * counting the wraps still to come. With hi = 0 it stops once the count
 * reaches lo, or at the next wrap. Between wraps the count climbs steadily
 * (by 2 a clock in the square-wave mode), so this goes from wrap to wrap
 * instead of reading the counter for every clock. prev is the count the
 * routine read first.
 */
uint64_t pit_native_delay_end_ns(uint16_t hi, uint16_t lo, uint16_t prev)
{
	uint32_t step = ch[0].mode == 3 ? 2 : 1;
	uint64_t now = time_ns(), e, end;
	int guard = 0;

	e = now > ch[0].start_ns ? (uint64_t)((double)(now - ch[0].start_ns) * PIT_HZ / 1e9) : 0;
	for (;;) {
		uint16_t c = ch0_up_at(e);
		uint64_t next;
		if (hi == 0 && c >= lo)
			break;
		if (c < prev) {
			if (hi == 0)
				break;
			hi--;
			if (hi == 0 && c >= lo) {
				e++; /* the next read ends it */
				break;
			}
		}
		prev = c;
		next = ch0_next_run(e);
		if (e + 1 < next && ch0_up_at(e + 1) < c)
			next = e + 1; /* a count of 65536 reads as 0, then falls */
		if (hi == 0) {
			uint64_t k = ((uint64_t)(lo - c) + step - 1) / step;
			if (e + k < next) {
				e += k;
				break;
			}
		}
		if (next - 1 > e)
			prev = ch0_up_at(next - 1);
		e = next;
		if (++guard > 10000000)
			break;
	}
	end = ch[0].start_ns + (uint64_t)ceil((double)e * 1e9 / PIT_HZ);
	return end > now ? end : now;
}

