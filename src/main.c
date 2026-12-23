/*
 * Scorched Earth eMiYoolator: the original SCORCH.EXE (v1.5), statically
 * recompiled to native code, on a tiny emulated DOS PC.
 *
 *   scorch [options]
 *     --dir DIR        the game folder (SCORCH.EXE, *.MTN, TALK*.CFG); default "."
 *     --exe FILE       the executable (default DIR/SCORCH.EXE)
 *     --args "..."     DOS command line (e.g. a config file name)
 *     --headless       no window (tests); implies --virtual
 *     --virtual        deterministic virtual time (25 MIPS) instead of the clock
 *     --mips N         virtual CPU speed (with --pace: the real-time speed)
 *     --pace           real time on the game's own clock at --mips N (default 20;
 *                      always on in the Windows build)
 *     --ms N           stop after N ms of emulated time
 *     --script FILE    timed input (see script.c)
 *     --shot-at MS:FILE  screenshot at a time (repeatable)
 *     --pad            desktop: the keyboard acts as the Miyoo's buttons
 *     --interp         interpreter only (no compiled code)
 *     --native         run the game's sound, timer, palette and drawing routines as
 *                      native code (default with --pace); --no-native: simulate
 *                      the hardware under them (SCORCH_NATIVE=0/1 does the same)
 *     --no-native-heap the game's malloc/new in its own 640 KB, as on DOS, instead
 *                      of host memory (with the native routines; desktop builds)
 *     --frame-log FILE write a checksum of every new picture (comparing runs)
 *     --frame-log-all F the same for every frame, settled or not
 *     --sound-log FILE  write every change of the speaker's tone, with its time
 *     --state-log FILE  write a record of the game's data each second of game time
 *     --no-rewrite     the translated code for every function, also those rewritten
 *                      as plain C (src/rewrite.c; SCORCH_REWRITE=0 does the same)
 *     --rewrite-check N  test runs: every call of a rewritten function runs the
 *                      original too, from the same state, and logs any difference
 *                      (all memory compared on every Nth; SCORCH_REWRITE_CHECK=N)
 *     --rewrite-trace FILE  test runs: the machine's state as each rewritten function
 *                      that calls others starts and returns; with --no-rewrite the
 *                      same for the originals, and the two files must be the same
 *     --stack-check NAMES  test runs: what the functions
 *                      named leave on the stack below the stack pointer, logged
 *     --stack-log FILE  where (scripts/stack-check.sh compares two runs' logs)
 *     --host-printf    sprintf and vsprintf by the host's C library (src/rw_libc.c)
 *                      in play too, not only where --rewrite-check compares them
 *                      with the game's own: the game reads what its printf leaves
 *                      on the stack in one place, so a match can go otherwise
 *     --poll-clock     test runs: time moves only when the game looks at it, so
 *                      runs do not depend on how many instructions code takes
 *     --trace          log every interpreted instruction
 *     --log FILE       log file (default stderr)
 *     --entries-out F  write the entry points the interpreter ran to F
 *
 *   Display (desktop window; saved in scorch-display.ini, F12 in the game):
 *     --display windowed|borderless|fullscreen
 *     --window-size WxH        window size
 *     --fullscreen-mode desktop|WxH[@HZ]   screen mode for exclusive fullscreen
 *     --vsync on|off           in step with the monitor, or frames at once
 *     --max-fps N              frames shown per second at most (0: no limit)
 *     --scaling fit|integer|stretch
 *     --aspect 4:3|square
 *     --filter sharp|smooth|blocky
 *     --show-fps on|off
 *     --picture-scale auto|1|2|3|4   modes above 1024x768: drawn at 1/n, enlarged
 *     --scale-style picture|pieces   enlarge the whole picture, or the pieces
 *     --settings FILE          another settings file
 */
#include "machine.h"
#include "hwmap.h"
#include "hal.h"
#include "platform.h"
#include "ui.h"
#include "settings.h"
#include "embedded.h"
#include "nheap.h"
#include "rewrite.h"
#include "libc_game.h"
#include "mv.h"

#include <signal.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shellapi.h>
#endif

#define AUDIO_RATE 48000

static int headless, pad_mode;
static const char *entries_out;
static const char *dump_mem;
static uint64_t frames;
static char exe_path[1024];

void script_load(const char *path);
void script_poll(uint64_t now_ms);
void script_shot_at(uint64_t ms, const char *file);
uint32_t script_pad_state(void);
long long machine_interp_count(void);

/* ---- input from the desktop ----------------------------------------------------------- */

static void on_key(int xt, int down)
{
	kbd_key(xt, down);
}

/* the window gives pixel (x, y) of the w x h picture it shows */
static void on_mouse_abs(int x, int y, int w, int h)
{
	int gw = vga_mode_width(), gh = vga_mode_height();
	if (w > 0 && h > 0 && gw > 0 && gh > 0 && (w != gw || h != gh)) {
		x = x * gw / w;
		y = y * gh / h;
	}
	mouse_set_pos(x, y);
}

static void on_mouse_buttons(int mask)
{
	mouse_buttons(mask);
}

static const PlatInput input_hooks = { on_key, on_mouse_abs, on_mouse_buttons };

void frontend_poll(void)
{
	static uint64_t menu_since;
	uint32_t pad = plat_poll(&input_hooks) | script_pad_state();
	if (plat_quit_requested()) {
		LOG("quit requested");
		machine_exit(0);
	}
	/* holding MENU for two seconds always leaves the game */
	if (pad & PAD_BIT(PAD_MENU)) {
		if (!menu_since)
			menu_since = time_us() + 1;
		else if (time_us() - menu_since > 2000000) {
			LOG("MENU held: quitting");
			machine_exit(0);
		}
	} else {
		menu_since = 0;
	}
	ui_update(pad, time_us());
	script_poll(time_us() / 1000);
}

/* ---- frames ------------------------------------------------------------------------------ */

void write_ppm(const char *path)
{
	Framebuffer *fb = plat_framebuffer();
	FILE *f = fopen(path, "wb");
	int x, y;
	if (!f) {
		LOG("cannot write %s", path);
		return;
	}
	fprintf(f, "P6\n%d %d\n255\n", fb->w, fb->h);
	for (y = 0; y < fb->h; y++) {
		for (x = 0; x < fb->w; x++) {
			uint32_t p = fb->pixels[y * fb->pitch + x];
			fputc((p >> 16) & 255, f);
			fputc((p >> 8) & 255, f);
			fputc(p & 255, f);
		}
	}
	fclose(f);
	LOG("screenshot %s", path);
}

/*
 * Frames. On the Mini a second thread (the SSD202D has two cores) scales,
 * draws the overlay and flips the page, so the emulation never waits for
 * the display: frontend_frame() only copies the picture when it changed.
 * Elsewhere (desktop, headless tests) rendering stays on this thread.
 */
#include <pthread.h>

static int render_threaded;
static pthread_t render_thread;
static pthread_mutex_t render_mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t render_cond = PTHREAD_COND_INITIALIZER;
static Picture shared_pic, render_pic;
static int render_request, render_quit;
static unsigned shared_seq, render_seq;

static void *render_main(void *arg)
{
	Framebuffer *fb = plat_framebuffer();
	(void)arg;
	for (;;) {
		pthread_mutex_lock(&render_mutex);
		while (!render_request && !render_quit)
			pthread_cond_wait(&render_cond, &render_mutex);
		if (render_quit) {
			pthread_mutex_unlock(&render_mutex);
			break;
		}
		render_request = 0;
		if (render_seq != shared_seq) {
			uint8_t *keep = render_pic.pic;
			render_pic = shared_pic;
			render_pic.pic = keep;
			if (shared_pic.sw > 0 && shared_pic.sh > 0)
				memcpy(render_pic.pic, shared_pic.pic, (size_t)shared_pic.sw * shared_pic.sh);
			render_seq = shared_seq;
		}
		pthread_mutex_unlock(&render_mutex);
		vga_render_picture(&render_pic, fb->pixels, fb->w, fb->h, fb->pitch);
		ui_draw(fb);
		plat_present();
	}
	return NULL;
}

static __attribute__((unused)) void render_start(void)
{
	shared_pic.pic = calloc(PIC_MAX, 1);
	render_pic.pic = calloc(PIC_MAX, 1);
	if (!shared_pic.pic || !render_pic.pic)
		return;
	if (pthread_create(&render_thread, NULL, render_main, NULL) == 0)
		render_threaded = 1;
}

static void render_stop(void)
{
	if (!render_threaded)
		return;
	pthread_mutex_lock(&render_mutex);
	render_quit = 1;
	pthread_cond_signal(&render_cond);
	pthread_mutex_unlock(&render_mutex);
	pthread_join(render_thread, NULL);
	render_threaded = 0;
}

/* --frame-log: a checksum of each picture that stays on screen for a few
 * frames, once per change, so runs that differ only in timing compare */
static FILE *frame_log, *frame_all; /* --frame-log, --frame-log-all */
static Picture frame_pic;
static uint32_t frame_last, frame_logged;
static int frame_same;

static FILE *frame_log_open(const char *path)
{
	FILE *f = fopen(path, "w");
	if (!f)
		fprintf(stderr, "cannot write %s\n", path);
	if (!frame_pic.pic)
		frame_pic.pic = calloc(1, PIC_MAX);
	return f;
}

static void frame_log_picture(void)
{
	uint32_t h = 2166136261u;
	int i, n;
	vga_snapshot(&frame_pic);
	n = frame_pic.sw * frame_pic.sh;
	if (n > PIC_MAX)
		n = PIC_MAX;
	for (i = 0; i < n; i++)
		h = (h ^ frame_pic.pic[i]) * 16777619u;
	for (i = 0; i < 256; i++)
		h = (h ^ frame_pic.pal[i]) * 16777619u;
	h = (h ^ (uint32_t)frame_pic.sw ^ (uint32_t)frame_pic.sh << 16) * 16777619u;
	if (frame_all) /* every frame, with its time */
		fprintf(frame_all, "%dx%d %08x at %llu us\n", frame_pic.sw, frame_pic.sh, h,
		        (unsigned long long)time_us());
	if (!frame_log)
		return;
	if (h != frame_last) {
		frame_last = h;
		frame_same = 0;
		return;
	}
	if (++frame_same == 3 && h != frame_logged) {
		frame_logged = h;
		fprintf(frame_log, "%dx%d %08x at %llu ms\n", frame_pic.sw, frame_pic.sh, h, (unsigned long long)(time_us() / 1000));
	}
}

/*
 * --state-log: a text record of the game's data once a second of game time,
 * to compare runs where a picture would not show the difference. The named
 * values are the ones found so far in the game's data segment (DGROUP); the
 * rest is there as hashes: the tanks' records one by one, the whole segment,
 * and the native heap's blocks (the ground's columns live there). The names
 * grow as the rewrite finds what each variable is (docs/REWRITE_PLAN.md).
 */
static FILE *state_log;
static uint64_t state_next_us;
#define DG_WIND 0x515A       /* int: the wind, as the status line shows it */
#define DG_ANGLE 0xD59A      /* int: the first tank's aim being worked on (its record's */
#define DG_POWER 0xD59C      /* +0x32 and +0x34, the status line's angle and power while it aims) */
/* The tanks' records start at 0xD568 (src/dg_names.h, DG_TANKS and TANK_*,
 * found in stage 24); this record began 8 bytes earlier, so its windows and
 * offsets are the records' less 8. They stay so that the logs of every run
 * still compare with the ones recorded before. */
#define DG_TANKS 0xD560      /* 8 bytes before the tanks' records, TANK_SIZE bytes each */
#define TANK_SIZE 0xCA
#define TANK_ANGLE 0x9A      /* in that window: the tank's angle (TANK_ANGLE 0x92), */
#define TANK_POWER 0xA6      /* its power (0x9e) */
#define TANK_MAXPOWER 0xA4   /* and the most power it can have (0x9c) */
#define TANK_SLOTS 10        /* the game's most players */

static uint32_t fnv(uint32_t a, uint32_t n)
{
	static uint8_t tmp[0x10000];
	const uint8_t *m = mv_bytes(a, n, tmp); /* the data segment where it is (mv.h) */
	uint32_t h = 2166136261u, i;
	for (i = 0; i < n; i++)
		h = (h ^ m[i]) * 16777619u;
	return h;
}

static void state_record(void)
{
	uint32_t dg = LIN(LOAD_SEG + 0x4F38, 0), blocks, heap, k;
	heap = nheap_hash(&blocks);
	static uint32_t last[TANK_SLOTS];
	fprintf(state_log, "t=%llu.%03us wind=%d aim=%d/%d dgroup=%08x heap=%u:%08x\n",
	        (unsigned long long)(time_us() / 1000000), (unsigned)(time_us() / 1000 % 1000),
	        (int16_t)rd16(dg + DG_WIND), (int16_t)rd16(dg + DG_ANGLE), (int16_t)rd16(dg + DG_POWER),
	        fnv(dg, 0x10000), blocks, heap);
	for (k = 0; k < TANK_SLOTS; k++) { /* the tanks whose record changed */
		uint32_t t = dg + DG_TANKS + k * TANK_SIZE, h = fnv(t, TANK_SIZE);
		if (h == last[k])
			continue;
		last[k] = h;
		fprintf(state_log, "  tank %u: angle=%d power=%d/%d record=%08x\n", k,
		        (int16_t)rd16(t + TANK_ANGLE), (int16_t)rd16(t + TANK_POWER),
		        (int16_t)rd16(t + TANK_MAXPOWER), h);
	}
}


void frontend_frame(void)
{
	Framebuffer *fb;
	int changed, uidirty;
	int sw = vga_mode_width(), sh = vga_mode_height();
	int resized = plat_resize(sw, sh);

	fb = plat_framebuffer();
	changed = vga_present_due(time_us());
	uidirty = ui_needs_redraw();

	frames++;
	if (frame_log || frame_all)
		frame_log_picture();
	if (state_log && time_us() >= state_next_us) {
		state_record();
		state_next_us = (time_us() / 1000000 + 1) * 1000000;
	}
	if (!changed && !uidirty && !resized)
		return;
	if (plat_display_threaded()) {
		/* the desktop window: hand the picture over, do not wait for the screen */
		plat_publish_frame(changed || resized, uidirty);
		return;
	}
	if (!render_threaded) {
		vga_render(fb->pixels, fb->w, fb->h, fb->pitch);
		ui_draw(fb);
		plat_present();
		return;
	}
	pthread_mutex_lock(&render_mutex);
	if (changed) {
		vga_snapshot(&shared_pic);
		shared_seq++;
	}
	render_request = 1;
	pthread_cond_signal(&render_cond);
	pthread_mutex_unlock(&render_mutex);
}

/* ---- exit ------------------------------------------------------------------------------- */

void machine_exit(int code)
{
	static int exiting;
	if (exiting)
		_exit(code);
	exiting = 1;
	hwmap_write();
	hal_stats();
	nheap_stats();
	poll_stats();
	rw_stats();
	LOG("exit %d after %llu instructions (%lld interpreted), %.1f s emulated, %llu frames, at %04x:%04x",
	    code, (unsigned long long)cpu.icount, machine_interp_count(), time_us() / 1e6,
	    (unsigned long long)frames, sCS, cpu.ip);
	if (mcfg.realtime && time_us() > 0) {
		extern uint64_t slept_us, sleeps, sleep_max_us;
		double secs = time_us() / 1e6, busy = secs - slept_us / 1e6;
		extern uint64_t pace_lost_ns;
		extern uint64_t irq0_count, pit_dropped, spk_drops, spk_queued, spk_samples, spk_audible, spk_loud;
		extern uint64_t spk_edge_first, spk_edge_last, spk_w61, spk_w42, spk_w43;
		extern uint32_t spk_peak, spk_collapsed;
		extern uint16_t spk_reload_min, spk_reload_max;
		extern uint8_t spk_port61_last, spk_ch2_mode;
		LOG("speed: %.1f MIPS effective, %.1f while busy, idle %.0f%% of the time (%llu sleeps, %.0f us each, "
		    "longest %llu), timer %.0f/s (%llu ticks dropped), speaker edges %llu drops %llu, audible %llu/%llu samples",
		    cpu.icount / secs / 1e6, busy > 0 ? cpu.icount / busy / 1e6 : 0.0, 100.0 * slept_us / 1e6 / secs,
		    (unsigned long long)sleeps, sleeps ? (double)slept_us / sleeps : 0.0,
		    (unsigned long long)sleep_max_us, irq0_count / secs, (unsigned long long)pit_dropped,
		    (unsigned long long)spk_queued, (unsigned long long)spk_drops,
		    (unsigned long long)spk_audible, (unsigned long long)spk_samples);
		LOG("speaker peak %u loud %llu span %.0f ms reload %u..%u collapsed %u, pace let go %.0f ms",
		    spk_peak, (unsigned long long)spk_loud,
		    spk_edge_last > spk_edge_first ? (spk_edge_last - spk_edge_first) / 1e6 : 0.0,
		    spk_reload_min, spk_reload_max, spk_collapsed, pace_lost_ns / 1e6);
		LOG("speaker ports 61=%llu 42=%llu 43=%llu last61=%02x ch2mode=%u",
		    (unsigned long long)spk_w61, (unsigned long long)spk_w42, (unsigned long long)spk_w43,
		    spk_port61_last, spk_ch2_mode);
	}
	if (dump_mem) {
		FILE *f = fopen(dump_mem, "wb");
		if (f) {
			fwrite(mem, 1, MEM_SIZE, f);
			fclose(f);
		}
	}
	if (entries_out) {
		uncompiled_write(entries_out);
#ifndef _WIN32
	} else if (!mcfg.no_compiled && compiled_image_sum) {
		char path[1100];
		snprintf(path, sizeof(path), "%s/uncompiled.txt", mcfg.game_dir);
		uncompiled_write(path);
#endif
	}
	dos_shutdown();
	render_stop();
	plat_shutdown();
	if (log_file)
		fclose(log_file);
	exit(code);
}

static void on_signal(int sig)
{
	(void)sig;
	machine_exit(130);
}

/* ---- audio ------------------------------------------------------------------------------- */

static void audio_cb(int16_t *out, int frames_, void *user)
{
	int rate = plat_audio_rate();
	(void)user;
	speaker_render(out, frames_, rate > 0 ? rate : AUDIO_RATE);
}

/* ---- main ------------------------------------------------------------------------------- */

static void say(const char *msg)
{
	fprintf(stderr, "%s\n", msg);
	if (!headless)
		plat_alert(msg);
}

#ifdef _WIN32
/* a readable SCORCH.EXE that is not this program (which may be called scorch.exe too) */
static int game_exe_at(const char *path, const char *self)
{
	return _stricmp(path, self) != 0 && access(path, R_OK) == 0;
}

static int exe_dir_game(char *dir_out, size_t dir_n)
{
	char self[1024], exe[1024], *slash;
	char probe[1100];

	if (!GetModuleFileNameA(NULL, self, sizeof(self)))
		return 0;
	snprintf(exe, sizeof(exe), "%s", self);
	slash = strrchr(exe, '\\');
	if (!slash)
		slash = strrchr(exe, '/');
	if (!slash)
		return 0;
	*slash = 0;
	snprintf(probe, sizeof(probe), "%s\\game\\SCORCH.EXE", exe);
	if (game_exe_at(probe, self)) {
		snprintf(dir_out, dir_n, "%s\\game", exe);
		return 1;
	}
	snprintf(probe, sizeof(probe), "%s\\SCORCH.EXE", exe);
	if (game_exe_at(probe, self)) {
		snprintf(dir_out, dir_n, "%s", exe);
		return 1;
	}
	return 0;
}
#endif

/* the display options take the settings file's names with - for _ */
static int display_option(const char *name)
{
	static const char *const names[] = { "display", "window-size", "fullscreen-mode", "vsync", "max-fps",
	                                     "inbetween-frames", "scaling", "aspect", "filter", "show-fps", "monitor",
	                                     "picture-scale", "scale-style" };
	unsigned i;
	for (i = 0; i < sizeof(names) / sizeof(names[0]); i++)
		if (!strcmp(name, names[i]))
			return 1;
	return 0;
}

/* the settings file: next to the program on Windows, else in the game folder
 * (also on Windows when the game files are built into the program) */
static void settings_setup(const char *file, const char *dir, int in_dir)
{
	char p[1100];
	if (file) {
		snprintf(p, sizeof(p), "%s", file);
	} else if (in_dir) {
		snprintf(p, sizeof(p), "%s/scorch-display.ini", dir);
	} else {
#ifdef _WIN32
		char exe[1024], *slash;
		(void)dir;
		if (GetModuleFileNameA(NULL, exe, sizeof(exe)) && (slash = strrchr(exe, '\\')) != NULL) {
			*slash = 0;
			snprintf(p, sizeof(p), "%s\\scorch-display.ini", exe);
		} else {
			snprintf(p, sizeof(p), "scorch-display.ini");
		}
#else
		snprintf(p, sizeof(p), "%s/scorch-display.ini", dir);
#endif
	}
	settings_set_path(p);
	settings_load();
}

int main(int argc, char **argv)
{
	const char *dir = ".", *exe = NULL, *script = NULL;
	int i, dir_set = 0, mips_set = 0, pace_set = 0, native_opt = -1, native_heap = 1, poll_clock = 0;
	int rewrite = 1, rewrite_check = 0;
	const char *rewrite_trace = NULL;
	const char *stack_check = NULL, *stack_log = NULL;
	const char *settings_file = NULL, *display_opts[32][2];
	int n_display_opts = 0, unpacked = 0;
	static char auto_dir[1024];

	nheap_init();

	for (i = 1; i < argc; i++) {
		const char *a = argv[i];
		const char *v = i + 1 < argc ? argv[i + 1] : NULL;
		if (!strcmp(a, "--dir") && v) {
			dir = v;
			dir_set = 1;
			i++;
		} else if (!strcmp(a, "--exe") && v) {
			exe = v;
			i++;
		} else if (!strcmp(a, "--args") && v) {
			mcfg.args = v;
			i++;
		} else if (!strcmp(a, "--headless")) {
			headless = 1;
			if (mcfg.realtime != 2)
				mcfg.realtime = 0;
		} else if (!strcmp(a, "--virtual")) {
			mcfg.realtime = 0;
		} else if (!strcmp(a, "--no-rewrite")) {
			rewrite = 0;
		} else if (!strcmp(a, "--rewrite-trace") && i + 1 < argc) {
			rewrite_trace = argv[++i];
		} else if (!strcmp(a, "--stack-check") && i + 1 < argc) {
			stack_check = argv[++i];
		} else if (!strcmp(a, "--stack-log") && i + 1 < argc) {
			stack_log = argv[++i];
		} else if (!strcmp(a, "--rewrite-check") && i + 1 < argc) {
			rewrite_check = atoi(argv[++i]);
		} else if (!strcmp(a, "--host-printf")) {
			lib_host_printf = 1;
		} else if (!strcmp(a, "--poll-clock")) {
			poll_clock = 1;
		} else if (!strcmp(a, "--mips") && v) {
			mcfg.mips = atof(v);
			mips_set = 1;
			i++;
		} else if (!strcmp(a, "--ms") && v) {
			mcfg.max_ms = strtoull(v, NULL, 10);
			i++;
		} else if (!strcmp(a, "--script") && v) {
			script = v;
			i++;
		} else if (!strcmp(a, "--shot-at") && v) {
			const char *colon = strchr(v, ':');
			if (colon)
				script_shot_at(strtoull(v, NULL, 10), colon + 1);
			i++;
		} else if (!strcmp(a, "--realtime")) {
			mcfg.realtime = 2; /* even when headless */
		} else if (!strcmp(a, "--pace")) {
			pace_set = 1;
		} else if (!strcmp(a, "--fps") && v) {
			mcfg.fps = atoi(v);
			i++;
		} else if (!strcmp(a, "--pad")) {
			pad_mode = 1;
		} else if (!strcmp(a, "--native")) {
			native_opt = 1;
		} else if (!strcmp(a, "--no-native-heap")) {
			native_heap = 0;
		} else if (!strcmp(a, "--frame-log") && v) {
			frame_log = frame_log_open(v);
			i++;
		} else if (!strcmp(a, "--state-log") && v) {
			state_log = fopen(v, "w");
			if (!state_log)
				fprintf(stderr, "cannot write %s\n", v);
			i++;
		} else if (!strcmp(a, "--sound-log") && v) {
			sound_log = fopen(v, "w");
			if (!sound_log)
				fprintf(stderr, "cannot write %s\n", v);
			i++;
		} else if (!strcmp(a, "--frame-log-all") && v) {
			frame_all = frame_log_open(v);
			i++;
		} else if (!strcmp(a, "--no-native")) {
			native_opt = 0;
		} else if (!strcmp(a, "--interp")) {
			mcfg.no_compiled = 1;
		} else if (!strcmp(a, "--trace")) {
			mcfg.trace = 1;
		} else if (!strcmp(a, "--trace-cs") && v) {
			mcfg.trace = (int)strtol(v, NULL, 16);
			i++;
		} else if (!strcmp(a, "--trace-events") && v) {
			extern FILE *event_trace;
			event_trace = fopen(v, "w");
			i++;
		} else if (!strcmp(a, "--dump-mem") && v) {
			dump_mem = v;
			i++;
		} else if (!strcmp(a, "--entries-out") && v) {
			entries_out = v;
			i++;
		} else if (!strcmp(a, "--log-io")) {
			mcfg.log_io = 1;
		} else if (!strcmp(a, "--log") && v) {
			log_file = fopen(v, "w");
			i++;
		} else if (!strcmp(a, "--settings") && v) {
			settings_file = v;
			i++;
		} else if (!strncmp(a, "--", 2) && v && display_option(a + 2)) {
			if (n_display_opts < 32) {
				display_opts[n_display_opts][0] = a + 2;
				display_opts[n_display_opts][1] = v;
				n_display_opts++;
			}
			i++;
		} else {
			fprintf(stderr, "unknown option %s\n", a);
			return 2;
		}
	}
#ifdef _WIN32
	if (!dir_set && exe_dir_game(auto_dir, sizeof(auto_dir))) {
		dir = auto_dir;
	} else if (!dir_set && embedded_unpack(auto_dir, sizeof(auto_dir))) {
		dir = auto_dir;
		unpacked = 1;
	} else if (!dir_set && !headless) {
		say(embedded_count ? "Could not write the game files to the AppData folder."
		                   : "Could not find SCORCH.EXE. Put the game files in a game folder next to this program.");
		return 1;
	}
	/* A desktop PC runs the recompiled game far above a 1995 machine.
	 * 20 MIPS is the speed DOSBox users settled on (cycles=20000). */
	if (mcfg.realtime && !headless) {
		mcfg.cpu_pace = 1;
		if (!mips_set)
			mcfg.mips = 20.0;
	}
	if (!pad_mode)
		mouse_use_os_cursor(1);
#endif
#ifndef _WIN32
	/* game files built into the program: used when the folder has none */
	if (!dir_set && embedded_count && access("SCORCH.EXE", R_OK) != 0 && access("scorch.exe", R_OK) != 0 &&
	    embedded_unpack(auto_dir, sizeof(auto_dir))) {
		dir = auto_dir;
		unpacked = 1;
	}
#endif
	/* --pace: real time on the game's own clock at --mips (the Windows default) */
	if (pace_set && mcfg.realtime) {
		mcfg.cpu_pace = 1;
		if (!mips_set)
			mcfg.mips = 20.0;
	}
	mcfg.game_dir = dir;
#ifdef PLATFORM_MIYOO
	if (!mcfg.fps)
		mcfg.fps = 30; /* enough for Scorch, and half the copying */
#endif
	if (!exe) {
		snprintf(exe_path, sizeof(exe_path), "%s/SCORCH.EXE", dir);
		if (access(exe_path, R_OK) != 0)
			snprintf(exe_path, sizeof(exe_path), "%s/scorch.exe", dir);
		exe = exe_path;
	}
	mcfg.exe = exe;
	mcfg.headless = headless;
	settings_defaults();
	if (!headless)
		settings_setup(settings_file, dir, unpacked);
	for (i = 0; i < n_display_opts; i++) {
		char key[32];
		char *k;
		snprintf(key, sizeof(key), "%s", display_opts[i][0]);
		for (k = key; *k; k++)
			if (*k == '-')
				*k = '_';
		if (!settings_apply(key, display_opts[i][1])) {
			fprintf(stderr, "bad value for --%s: %s\n", display_opts[i][0], display_opts[i][1]);
			return 2;
		}
	}

	signal(SIGINT, on_signal);
	signal(SIGTERM, on_signal);
	if (plat_init(headless, pad_mode) != 0) {
		say("Could not open the Scorched Earth window.");
		return 1;
	}
	machine_init();
	compiled_init();
	LOG("%s", compiled_info);
	if (dos_load(exe, mcfg.args) != 0) {
		say("Could not load SCORCH.EXE from the game folder.");
		plat_shutdown();
		return 1;
	}
	if (compiled_image_sum && dos_image_checksum() != compiled_image_sum) {
		LOG("this SCORCH.EXE (%08x) is not the one the code was compiled from (%08x): "
		    "running it in the interpreter", dos_image_checksum(), compiled_image_sum);
		compiled_disable();
	}
	/* native routines in place of the simulated hardware: on by default when
	 * the game runs on its own clock (the Windows build), where it changes
	 * nothing about the pace; SCORCH_NATIVE=0/1 or --native/--no-native */
	if (native_opt < 0 && getenv("SCORCH_NATIVE"))
		native_opt = atoi(getenv("SCORCH_NATIVE")) != 0;
	hal_init(native_opt < 0 ? time_paced : native_opt);
	hal_big_modes(mcfg.game_dir);
	if (getenv("SCORCH_NATIVE_HEAP"))
		native_heap = atoi(getenv("SCORCH_NATIVE_HEAP")) != 0;
	nheap_enable(hal_on && native_heap);
	/* the game's functions rewritten as plain C: on in desktop builds (they
	 * do exactly what the original does), off on the Miyoo */
#ifndef NATIVE_HEAP
	rewrite = 0;
#endif
	if (getenv("SCORCH_REWRITE"))
		rewrite = atoi(getenv("SCORCH_REWRITE")) != 0;
	if (getenv("SCORCH_REWRITE_CHECK"))
		rewrite_check = atoi(getenv("SCORCH_REWRITE_CHECK"));
	if (stack_check)
		rw_stack_check(stack_check, stack_log);
	rw_init(rewrite, rewrite_check, rewrite_trace);
	if (poll_clock) {
		if (mcfg.realtime)
			fprintf(stderr, "--poll-clock needs --headless or --virtual; ignored\n");
		else
			poll_clock_start();
	}
	ui_init(pad_mode || PLATFORM_IS_HANDHELD);
	if (script)
		script_load(script);
	if (plat_audio_open(AUDIO_RATE, audio_cb, NULL) != 0)
		LOG("no audio");
	else
		LOG("audio %d Hz", plat_audio_rate());
#ifdef PLATFORM_MIYOO
	if (!headless)
		render_start();
#endif
	machine_run();
	return 0;
}

#ifdef _WIN32
/* Subsystem windows: double-click does not open a command prompt. A launch
 * from an existing console still gets the log. */
int WINAPI WinMain(HINSTANCE inst, HINSTANCE prev, LPSTR cmd, int show)
{
	LPWSTR *wargv;
	char **argv;
	int argc, i, rc;

	(void)inst;
	(void)prev;
	(void)cmd;
	(void)show;
	if (AttachConsole(ATTACH_PARENT_PROCESS)) {
		freopen("CONOUT$", "w", stdout);
		freopen("CONOUT$", "w", stderr);
		freopen("CONIN$", "r", stdin);
	}
	wargv = CommandLineToArgvW(GetCommandLineW(), &argc);
	if (!wargv)
		return 1;
	argv = calloc((size_t)argc + 1, sizeof(char *));
	if (!argv)
		return 1;
	for (i = 0; i < argc; i++) {
		int n = WideCharToMultiByte(CP_UTF8, 0, wargv[i], -1, NULL, 0, NULL, NULL);
		argv[i] = malloc(n > 0 ? (size_t)n : 1);
		if (!argv[i])
			return 1;
		WideCharToMultiByte(CP_UTF8, 0, wargv[i], -1, argv[i], n, NULL, NULL);
	}
	LocalFree(wargv);
	rc = main(argc, argv);
	return rc;
}
#endif
