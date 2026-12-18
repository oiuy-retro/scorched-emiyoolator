/*
 * Desktop backend (SDL2). With `headless` nothing is opened: frames stay in
 * memory (for screenshots) and there is no input.
 *
 * With a window, a display thread owns the window, the renderer and the
 * events. The game never waits for the screen: at each of its frames
 * (frontend_frame) it hands over a copy of the picture (plat_publish_frame)
 * and carries on, and the display thread shows the newest copy at its own
 * rate: in step with the monitor (vsync), at a chosen limit, or as fast as it
 * can. Input travels the other way through a small queue that the emulation
 * thread empties in plat_poll. The picture is uploaded at the game's own size
 * and scaled by the GPU (settings.h), so 800x600 and 1024x768 keep every line.
 * F12 opens the display settings; Alt+Enter toggles fullscreen.
 *
 * Keyboard and mouse are passed to the emulated PC. With `pad_mode` the
 * keyboard pretends to be the Miyoo's buttons instead, to try the handheld
 * controls: arrows = D-pad, X = A, Z = B, S = X, A = Y, Q/W = L1/R1,
 * 1/2 = L2/R2, Right Shift = SELECT, Enter = START, Esc = MENU.
 */
#include "platform.h"
#include "machine.h"
#include "settings.h"
#include "ui.h"

#define SDL_MAIN_HANDLED
#include <SDL.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <mmsystem.h>
#endif

#define W 640
#define H 480

int script_is_active(void);
extern const uint8_t vga_font_8x16[4096];

static Framebuffer fb;
static int headless, pad_mode;
static volatile int quit;
static SDL_AudioDeviceID audio_dev;
static AudioCallback audio_cb;
static void *audio_user;
static int opened_rate;
#ifdef _WIN32
static int timer_period;
#endif

void plat_alert(const char *msg)
{
#ifdef _WIN32
	MessageBoxA(NULL, msg, "Scorched Earth", MB_OK | MB_ICONWARNING);
#else
	fprintf(stderr, "%s\n", msg);
#endif
}

/* ---- between the threads ------------------------------------------------------------- */

enum { EV_KEY, EV_MOUSE, EV_BUTTONS };
typedef struct {
	int type, a, b, c, d;
} Ev;
#define QN 1024
static Ev queue[QN];
static int q_head, q_tail;
static uint32_t pad;
static pthread_mutex_t q_mx = PTHREAD_MUTEX_INITIALIZER;

static void push(int type, int a, int b, int c, int d)
{
	pthread_mutex_lock(&q_mx);
	if ((q_tail + 1) % QN != q_head) {
		Ev *e = &queue[q_tail];
		e->type = type;
		e->a = a;
		e->b = b;
		e->c = c;
		e->d = d;
		q_tail = (q_tail + 1) % QN;
	}
	pthread_mutex_unlock(&q_mx);
}

/* the newest picture from the game */
static pthread_mutex_t pic_mx = PTHREAD_MUTEX_INITIALIZER;
static Picture shared_pic;
static unsigned shared_seq;
static int shared_ui;

static pthread_t disp_thread;
static int disp_running;
static volatile int disp_stop;
static pthread_mutex_t init_mx = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t init_cv = PTHREAD_COND_INITIALIZER;
static int init_state; /* 0 starting, 1 ready, -1 failed */
static int settings_dirty;

#define MAX_MODES 128
#define MAX_WINS 160
static int modes[MAX_MODES][3], n_modes;
/* window sizes that fit the screen: the 4:3 steps and every mode size */
static int wins[MAX_WINS][2], n_wins;
/* copies for the game's own Display dialog, on the emulation thread */
static pthread_mutex_t list_mx = PTHREAD_MUTEX_INITIALIZER;
static int c_modes[MAX_MODES][3], c_nmodes, c_wins[MAX_WINS][2], c_nwins, c_desk_w, c_desk_h;
static volatile int apply_req;

int plat_display_threaded(void)
{
	return disp_running;
}

int plat_fullscreen_modes(int (*out)[3], int max)
{
	int n;
	pthread_mutex_lock(&list_mx);
	n = c_nmodes < max ? c_nmodes : max;
	memcpy(out, c_modes, (size_t)n * sizeof(out[0]));
	pthread_mutex_unlock(&list_mx);
	return n;
}

int plat_window_sizes(int (*out)[2], int max)
{
	int n;
	pthread_mutex_lock(&list_mx);
	n = c_nwins < max ? c_nwins : max;
	memcpy(out, c_wins, (size_t)n * sizeof(out[0]));
	pthread_mutex_unlock(&list_mx);
	return n;
}

void plat_desktop_size(int *w, int *h)
{
	pthread_mutex_lock(&list_mx);
	*w = c_desk_w;
	*h = c_desk_h;
	pthread_mutex_unlock(&list_mx);
}

void plat_display_changed(void)
{
	apply_req = 1;
}

void plat_publish_frame(int picture_changed, int ui_changed)
{
	if (!disp_running)
		return;
	pthread_mutex_lock(&pic_mx);
	if (picture_changed) {
		vga_snapshot(&shared_pic);
		shared_seq++;
	}
	if (ui_changed)
		shared_ui = 1;
	pthread_mutex_unlock(&pic_mx);
}

/* ---- display thread: window, renderer ---------------------------------------------------- */

static SDL_Window *win;
static SDL_Renderer *ren;
static SDL_Texture *tex, *up, *otex;
static int tex_w, tex_h, up_w, up_h, targets_ok, max_tex = 4096;
static uint32_t *canvas;
static size_t canvas_cap;
static int cw, ch, pic_w, pic_h;   /* canvas and the game picture on it */
static SDL_Rect dst;               /* where the picture is, in output pixels */
static int out_w, out_h;
/* settings menu and messages, drawn over the middle of the output; below them
 * (rows H..OH-1) the frame rate, drawn in the top left corner */
#define OH (H + 24)
static uint32_t ovl[W * OH];
static int ovl_dirty = 1, ovl_used;
static int last_fs_kind = DISP_BORDERLESS;

static void clamp_window_size(int *w, int *h)
{
	SDL_Rect r;
	int d = win ? SDL_GetWindowDisplayIndex(win) : dset.monitor;
	if (d < 0)
		d = 0;
	if (SDL_GetDisplayUsableBounds(d, &r) != 0 || r.w <= 0 || r.h <= 0)
		return;
	if (*w > r.w || *h > r.h - 32) {
		/* keep the shape, fit the usable area (less a title bar) */
		double s = (double)r.w / *w, t = (double)(r.h - 32) / *h;
		if (t < s)
			s = t;
		*w = (int)(*w * s);
		*h = (int)(*h * s);
	}
}

static void apply_window(void)
{
	int d = SDL_GetWindowDisplayIndex(win);
	if (d < 0)
		d = 0;
	if (dset.display == DISP_WINDOWED) {
		int w = dset.win_w, h = dset.win_h;
		SDL_SetWindowFullscreen(win, 0);
		clamp_window_size(&w, &h);
		SDL_SetWindowSize(win, w, h);
		SDL_SetWindowPosition(win, SDL_WINDOWPOS_CENTERED_DISPLAY(d), SDL_WINDOWPOS_CENTERED_DISPLAY(d));
	} else if (dset.display == DISP_BORDERLESS) {
		SDL_SetWindowFullscreen(win, SDL_WINDOW_FULLSCREEN_DESKTOP);
	} else {
		SDL_DisplayMode want, got;
		memset(&want, 0, sizeof(want));
		if (dset.fs_w && dset.fs_h) {
			want.w = dset.fs_w;
			want.h = dset.fs_h;
			want.refresh_rate = dset.fs_hz;
			if (!SDL_GetClosestDisplayMode(d, &want, &got))
				SDL_GetDesktopDisplayMode(d, &got);
		} else {
			SDL_GetDesktopDisplayMode(d, &got);
		}
		SDL_SetWindowFullscreen(win, 0);
		SDL_SetWindowDisplayMode(win, &got);
		SDL_SetWindowFullscreen(win, SDL_WINDOW_FULLSCREEN);
		LOG("fullscreen %d x %d at %d Hz", got.w, got.h, got.refresh_rate);
	}
	if (dset.display != DISP_WINDOWED)
		last_fs_kind = dset.display;
}

static void apply_vsync(void)
{
#if SDL_VERSION_ATLEAST(2, 0, 18)
	SDL_RenderSetVSync(ren, dset.vsync ? 1 : 0);
#endif
}

static void drop_textures(void)
{
	if (tex)
		SDL_DestroyTexture(tex);
	if (up)
		SDL_DestroyTexture(up);
	if (otex)
		SDL_DestroyTexture(otex);
	tex = up = otex = NULL;
	tex_w = tex_h = up_w = up_h = 0;
	ovl_dirty = 1;
}

static int video_init(void)
{
	SDL_RendererInfo info;
	int d = dset.monitor, w = dset.win_w, h = dset.win_h;

	SDL_SetMainReady();
	SDL_SetHint(SDL_HINT_WINDOWS_DPI_AWARENESS, "permonitorv2");
	if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0) {
		fprintf(stderr, "SDL: %s\n", SDL_GetError());
		return -1;
	}
	if (d >= SDL_GetNumVideoDisplays())
		d = 0;
	clamp_window_size(&w, &h);
	win = SDL_CreateWindow("Scorched Earth", SDL_WINDOWPOS_CENTERED_DISPLAY(d), SDL_WINDOWPOS_CENTERED_DISPLAY(d),
	                       w, h, SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIDDEN);
	if (!win)
		return -1;
	SDL_SetWindowMinimumSize(win, 320, 240);
	ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_TARGETTEXTURE |
	                         (dset.vsync ? SDL_RENDERER_PRESENTVSYNC : 0));
	if (!ren)
		ren = SDL_CreateRenderer(win, -1, dset.vsync ? SDL_RENDERER_PRESENTVSYNC : 0);
	if (!ren)
		ren = SDL_CreateRenderer(win, -1, 0);
	if (!ren)
		return -1;
	if (SDL_GetRendererInfo(ren, &info) == 0) {
		targets_ok = (info.flags & SDL_RENDERER_TARGETTEXTURE) != 0;
		if (info.max_texture_width > 0)
			max_tex = info.max_texture_width < info.max_texture_height ? info.max_texture_width :
			          info.max_texture_height;
		LOG("renderer %s, vsync %s, max texture %d", info.name, dset.vsync ? "on" : "off", max_tex);
	}
	if (dset.display != DISP_WINDOWED)
		apply_window();
	SDL_ShowWindow(win);
	SDL_SetCursor(SDL_GetDefaultCursor());
	SDL_ShowCursor(SDL_ENABLE);
	{
		int ww = 0, wh = 0;
		SDL_GetWindowSize(win, &ww, &wh);
		SDL_GetRendererOutputSize(ren, &out_w, &out_h);
		LOG("window %d x %d drawable %d x %d", ww, wh, out_w, out_h);
	}
	return 0;
}

static void video_shutdown(void)
{
	drop_textures();
	if (ren)
		SDL_DestroyRenderer(ren);
	if (win) {
		if (dset.display == DISP_WINDOWED) {
			int d = SDL_GetWindowDisplayIndex(win);
			if (d >= 0 && d != dset.monitor) {
				dset.monitor = d;
				settings_dirty = 1;
			}
		}
		SDL_DestroyWindow(win);
	}
	ren = NULL;
	win = NULL;
	free(canvas);
	canvas = NULL;
}

/* ---- composing ---------------------------------------------------------------------------- */

/* the game's picture on a canvas of whole multiples, with the handheld overlay
 * (on-screen keyboard, pointer, messages) drawn over it as on the Mini */
static void compose_canvas(const Picture *p)
{
	int k, w, h;
	Framebuffer f;

	if (p->sw > 0 && p->sh > 0) {
		k = p->sw < 640 || p->sh < 400 ? 2 : 1;
		w = p->sw * k;
		h = p->sh * k;
	} else {
		w = W;
		h = H;
	}
	if ((size_t)w * h > canvas_cap) {
		free(canvas);
		canvas_cap = (size_t)w * h;
		canvas = malloc(canvas_cap * 4);
		if (!canvas) {
			canvas_cap = 0;
			return;
		}
	}
	cw = w;
	ch = h;
	pic_w = p->sw > 0 ? p->sw : W;
	pic_h = p->sh > 0 ? p->sh : H;
	vga_render_picture(p, canvas, cw, ch, cw);
	f.pixels = canvas;
	f.w = cw;
	f.h = ch;
	f.pitch = cw;
	ui_draw(&f);
	if (!tex || tex_w != cw || tex_h != ch) {
		if (tex)
			SDL_DestroyTexture(tex);
		tex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_XRGB8888, SDL_TEXTUREACCESS_STREAMING, cw, ch);
		tex_w = cw;
		tex_h = ch;
	}
	if (tex)
		SDL_UpdateTexture(tex, NULL, canvas, cw * 4);
}

/* where the picture goes on the output */
static void place(void)
{
	int ow = out_w, oh = out_h, w = 0, h = 0;
	double aw, ah;

	/* the modes above 1024x768 are for today's screens, square pixels */
	if (dset.aspect == ASPECT_4_3 && !vga_big_active()) {
		aw = 4;
		ah = 3;
	} else {
		aw = pic_w;
		ah = pic_h;
	}
	if (dset.scaling == SCALE_STRETCH) {
		w = ow;
		h = oh;
	} else if (dset.scaling == SCALE_INTEGER) {
		int n;
		if (dset.aspect == ASPECT_SQUARE || vga_big_active()) {
			n = ow / pic_w < oh / pic_h ? ow / pic_w : oh / pic_h;
			w = pic_w * n;
			h = pic_h * n;
		} else {
			/* whole multiples of the game's lines; the width follows 4:3 */
			for (n = oh / pic_h; n >= 1; n--) {
				h = pic_h * n;
				w = (int)(h * aw / ah + 0.5);
				if (w <= ow)
					break;
			}
			if (n < 1)
				w = h = 0;
		}
	}
	if (w <= 0 || h <= 0) {
		if (ow * ah >= oh * aw) {
			h = oh;
			w = (int)(oh * aw / ah + 0.5);
		} else {
			w = ow;
			h = (int)(ow * ah / aw + 0.5);
		}
	}
	dst.x = (ow - w) / 2;
	dst.y = (oh - h) / 2;
	dst.w = w;
	dst.h = h;
}

static void draw_picture(void)
{
	SDL_ScaleMode sm_near = SDL_ScaleModeNearest, sm_lin = SDL_ScaleModeLinear;

	if (!tex)
		return;
	if (dset.filter == FILTER_BLOCKY) {
		SDL_SetTextureScaleMode(tex, sm_near);
		SDL_RenderCopy(ren, tex, NULL, &dst);
	} else if (dset.filter == FILTER_SMOOTH) {
		SDL_SetTextureScaleMode(tex, sm_lin);
		SDL_RenderCopy(ren, tex, NULL, &dst);
	} else if (dst.w % cw == 0 && dst.h % ch == 0) {
		/* whole multiples: every pixel the same size already */
		SDL_SetTextureScaleMode(tex, sm_near);
		SDL_RenderCopy(ren, tex, NULL, &dst);
	} else {
		/* sharp: blow up by whole multiples with hard edges, then scale the
		 * rest smoothly, so pixels stay crisp and equally wide */
		int kx = (dst.w + cw - 1) / cw, ky = (dst.h + ch - 1) / ch;
		while (kx > 1 && cw * kx > max_tex)
			kx--;
		while (ky > 1 && ch * ky > max_tex)
			ky--;
		if (!targets_ok || (kx <= 1 && ky <= 1)) {
			SDL_SetTextureScaleMode(tex, sm_lin);
			SDL_RenderCopy(ren, tex, NULL, &dst);
			return;
		}
		if (!up || up_w != cw * kx || up_h != ch * ky) {
			if (up)
				SDL_DestroyTexture(up);
			up = SDL_CreateTexture(ren, SDL_PIXELFORMAT_XRGB8888, SDL_TEXTUREACCESS_TARGET, cw * kx, ch * ky);
			up_w = cw * kx;
			up_h = ch * ky;
		}
		if (!up || SDL_SetRenderTarget(ren, up) != 0) {
			SDL_SetRenderTarget(ren, NULL);
			SDL_SetTextureScaleMode(tex, sm_lin);
			SDL_RenderCopy(ren, tex, NULL, &dst);
			return;
		}
		SDL_SetTextureScaleMode(tex, sm_near);
		SDL_RenderCopy(ren, tex, NULL, NULL);
		SDL_SetRenderTarget(ren, NULL);
		SDL_SetTextureScaleMode(up, sm_lin);
		SDL_RenderCopy(ren, up, NULL, &dst);
	}
}


/* ---- overlay: frame rate and the settings menu ------------------------------------------ */

static void ofill(int x0, int y0, int w, int h, uint32_t argb)
{
	int x, y;
	for (y = y0; y < y0 + h; y++)
		for (x = x0; x < x0 + w; x++)
			if (x >= 0 && y >= 0 && x < W && y < OH)
				ovl[y * W + x] = argb;
}

static void otext(int x, int y, const char *s, uint32_t argb)
{
	for (; *s; s++, x += 8) {
		int cy, cx;
		for (cy = 0; cy < 16; cy++) {
			uint8_t bits = vga_font_8x16[(uint8_t)*s * 16 + cy];
			for (cx = 0; cx < 8; cx++)
				if ((bits & (0x80 >> cx)) && x + cx >= 0 && x + cx < W && y + cy >= 0 && y + cy < OH)
					ovl[(y + cy) * W + x + cx] = argb;
		}
	}
}

enum { M_DISPLAY, M_WINSIZE, M_FSMODE, M_VSYNC, M_MAXFPS, M_INBETWEEN, M_SCALING, M_ASPECT, M_FILTER, M_SHOWFPS,
       M_PICSCALE, M_SCALESTYLE, M_COUNT };
static const char *const m_label[M_COUNT] = {
	"Display", "Window size", "Fullscreen resolution", "VSync", "Frame rate limit", "In-between frames",
	"Scaling", "Aspect ratio", "Filter", "Show frame rate", "Picture scale", "Scale style",
};
static const char *const m_help[M_COUNT][2] = {
	{ "Borderless covers the desktop. Exclusive fullscreen sets the", "monitor to the resolution below. Alt+Enter also toggles." },
	{ "The window's size when windowed. Dragging its edges works too.", "" },
	{ "The monitor's mode in exclusive fullscreen. A higher one makes", "the picture bigger, not more detailed." },
	{ "On: frames in step with the monitor, no tearing.", "Off: frames shown at once, a little less delay, may tear." },
	{ "The most frames shown per second. The game finishes at most", "60 or 70 pictures a second; extra frames repeat them." },
	{ "On: also show the game's drawing between screen refreshes,", "more steps when busy, but sometimes half-drawn pictures." },
	{ "Fit: as big as fits. Whole multiples: every game pixel the", "same size, maybe smaller. Stretch: fills the screen." },
	{ "4:3 shows the picture as a 1990s monitor did. Square pixels", "use the game's own pixel grid, so some modes look squashed." },
	{ "Sharp: crisp, evenly sized pixels. Smooth: soft edges.", "Blocky: nearest pixel, can leave uneven rows and columns." },
	{ "Frames shown per second, and new pictures from the game.", "" },
	{ "Modes above 1024x768: the game draws at a share of the size,", "so text and tanks stay big. Restart the game to apply." },
	{ "Whole picture: drawn smaller and enlarged. Bigger pieces: every", "pixel drawn, menus and text enlarged. Restart to apply." },
};
static int menu_open, menu_sel;
static uint64_t hint_until_ms;
static int fps_now, gfps_now;
static uint32_t apply_quiet_until;

static const int fps_steps[] = { 0, 30, 50, 60, 72, 75, 90, 100, 120, 144, 165, 180, 240, 300, 360, 500 };
static const int win_steps[][2] = {
	{ 640, 480 }, { 800, 600 }, { 960, 720 }, { 1024, 768 }, { 1280, 960 }, { 1440, 1080 },
	{ 1600, 1200 }, { 1920, 1440 }, { 2560, 1920 }, { 2880, 2160 },
};


static void list_modes(void)
{
	int d = SDL_GetWindowDisplayIndex(win), i, j, n;
	if (d < 0)
		d = 0;
	n_modes = 1;
	modes[0][0] = modes[0][1] = modes[0][2] = 0;
	n = SDL_GetNumDisplayModes(d);
	for (i = 0; i < n && n_modes < MAX_MODES; i++) {
		SDL_DisplayMode m;
		int dup = 0;
		if (SDL_GetDisplayMode(d, i, &m) != 0 || m.w < 320 || m.h < 200)
			continue;
		for (j = 1; j < n_modes; j++)
			if (modes[j][0] == m.w && modes[j][1] == m.h && modes[j][2] == m.refresh_rate)
				dup = 1;
		if (dup)
			continue;
		modes[n_modes][0] = m.w;
		modes[n_modes][1] = m.h;
		modes[n_modes][2] = m.refresh_rate;
		n_modes++;
	}
}

static void refresh_lists(void)
{
	int i, j, nsteps = (int)(sizeof(win_steps) / sizeof(win_steps[0]));
	SDL_DisplayMode dm;
	int d = SDL_GetWindowDisplayIndex(win);

	if (d < 0)
		d = 0;
	list_modes();
	n_wins = 0;
	for (i = 0; i < nsteps + n_modes && n_wins < MAX_WINS; i++) {
		int w = i < nsteps ? win_steps[i][0] : modes[i - nsteps][0];
		int h = i < nsteps ? win_steps[i][1] : modes[i - nsteps][1];
		int fw = w, fh = h, dup = 0;
		if (!w)
			continue;
		clamp_window_size(&fw, &fh);
		if (fw != w || fh != h)
			continue;
		for (j = 0; j < n_wins; j++)
			dup |= wins[j][0] == w && wins[j][1] == h;
		if (dup)
			continue;
		/* by size: insert in order of area, then width */
		for (j = n_wins; j > 0 && (wins[j - 1][0] * wins[j - 1][1] > w * h ||
		                           (wins[j - 1][0] * wins[j - 1][1] == w * h && wins[j - 1][0] > w)); j--) {
			wins[j][0] = wins[j - 1][0];
			wins[j][1] = wins[j - 1][1];
		}
		wins[j][0] = w;
		wins[j][1] = h;
		n_wins++;
	}
	pthread_mutex_lock(&list_mx);
	memcpy(c_modes, modes, sizeof(modes));
	c_nmodes = n_modes;
	memcpy(c_wins, wins, sizeof(wins));
	c_nwins = n_wins;
	if (SDL_GetDesktopDisplayMode(d, &dm) == 0) {
		c_desk_w = dm.w;
		c_desk_h = dm.h;
	}
	pthread_mutex_unlock(&list_mx);
}

static void m_value(int item, char *s, size_t n)
{
	switch (item) {
	case M_DISPLAY:
		snprintf(s, n, "%s", dset.display == DISP_WINDOWED ? "Windowed" :
		         dset.display == DISP_BORDERLESS ? "Borderless fullscreen" : "Exclusive fullscreen");
		break;
	case M_WINSIZE:
		snprintf(s, n, "%d x %d", dset.win_w, dset.win_h);
		break;
	case M_FSMODE:
		if (!dset.fs_w) {
			SDL_DisplayMode m;
			int d = SDL_GetWindowDisplayIndex(win);
			if (SDL_GetDesktopDisplayMode(d < 0 ? 0 : d, &m) == 0)
				snprintf(s, n, "Desktop (%d x %d)", m.w, m.h);
			else
				snprintf(s, n, "Desktop");
		} else if (dset.fs_hz) {
			snprintf(s, n, "%d x %d, %d Hz", dset.fs_w, dset.fs_h, dset.fs_hz);
		} else {
			snprintf(s, n, "%d x %d", dset.fs_w, dset.fs_h);
		}
		break;
	case M_VSYNC:
		snprintf(s, n, "%s", dset.vsync ? "On" : "Off");
		break;
	case M_MAXFPS:
		if (dset.max_fps)
			snprintf(s, n, "%d per second", dset.max_fps);
		else
			snprintf(s, n, "No limit");
		break;
	case M_INBETWEEN:
		snprintf(s, n, "%s", dset.inbetween ? "On" : "Off");
		break;
	case M_SCALING:
		snprintf(s, n, "%s", dset.scaling == SCALE_FIT ? "Fit" : dset.scaling == SCALE_INTEGER ?
		         "Whole multiples" : "Stretch");
		break;
	case M_ASPECT:
		snprintf(s, n, "%s", dset.aspect == ASPECT_4_3 ? "4:3 monitor" : "Square pixels");
		break;
	case M_FILTER:
		snprintf(s, n, "%s", dset.filter == FILTER_SHARP ? "Sharp" : dset.filter == FILTER_SMOOTH ?
		         "Smooth" : "Blocky");
		break;
	case M_SHOWFPS:
		snprintf(s, n, "%s", dset.show_fps ? "On" : "Off");
		break;
	case M_SCALESTYLE:
		snprintf(s, n, "%s", dset.scale_style == SCALE_STYLE_PIECES ? "Bigger pieces" : "Whole picture");
		break;
	case M_PICSCALE:
		if (dset.picture_scale)
			snprintf(s, n, "%dx%s", dset.picture_scale, dset.picture_scale == 1 ? ", every pixel" : "");
		else
			snprintf(s, n, "Auto");
		break;
	}
}

static void step_window_size(int dir)
{
	int i = 0, area = dset.win_w * dset.win_h;
	if (!n_wins)
		return;
	while (i < n_wins && wins[i][0] * wins[i][1] < area)
		i++;
	if (dir > 0)
		i += i < n_wins && wins[i][0] == dset.win_w && wins[i][1] == dset.win_h;
	else
		i--;
	if (i < 0)
		i = 0;
	if (i >= n_wins)
		i = n_wins - 1;
	dset.win_w = wins[i][0];
	dset.win_h = wins[i][1];
}

static void menu_change(int dir)
{
	int i, n;
	switch (menu_sel) {
	case M_DISPLAY:
		dset.display = (dset.display + 3 + dir) % 3;
		apply_window();
		break;
	case M_WINSIZE:
		step_window_size(dir);
		if (dset.display == DISP_WINDOWED)
			apply_window();
		break;
	case M_FSMODE:
		refresh_lists();
		for (i = 0; i < n_modes; i++)
			if (modes[i][0] == dset.fs_w && modes[i][1] == dset.fs_h && (!i || modes[i][2] == dset.fs_hz))
				break;
		if (i >= n_modes)
			i = 0;
		i = (i + n_modes + dir) % n_modes;
		dset.fs_w = modes[i][0];
		dset.fs_h = modes[i][1];
		dset.fs_hz = modes[i][2];
		if (dset.display == DISP_FULLSCREEN)
			apply_window();
		break;
	case M_VSYNC:
		dset.vsync = !dset.vsync;
		apply_vsync();
		break;
	case M_MAXFPS:
		n = (int)(sizeof(fps_steps) / sizeof(fps_steps[0]));
		for (i = 0; i < n && fps_steps[i] < dset.max_fps; i++)
			;
		if (dir > 0)
			i += i < n && fps_steps[i] == dset.max_fps;
		else
			i--;
		dset.max_fps = fps_steps[(i + n) % n];
		break;
	case M_INBETWEEN:
		dset.inbetween = !dset.inbetween;
		break;
	case M_SCALING:
		dset.scaling = (dset.scaling + 3 + dir) % 3;
		break;
	case M_ASPECT:
		dset.aspect = !dset.aspect;
		break;
	case M_FILTER:
		dset.filter = (dset.filter + 3 + dir) % 3;
		break;
	case M_SHOWFPS:
		dset.show_fps = !dset.show_fps;
		break;
	case M_PICSCALE:
		dset.picture_scale = (dset.picture_scale + 5 + dir) % 5;
		break;
	case M_SCALESTYLE:
		dset.scale_style = !dset.scale_style;
		break;
	}
	apply_quiet_until = SDL_GetTicks() + 500;
	settings_dirty = 1;
	ovl_dirty = 1;
}

static void build_overlay(void)
{
	char s[96];
	int i;

	memset(ovl, 0, sizeof(ovl));
	ovl_used = 0;
	if (dset.show_fps) {
		snprintf(s, sizeof(s), "%d fps  game %d", fps_now, gfps_now);
		ofill(0, H, (int)strlen(s) * 8 + 12, 24, 0xB0000000);
		otext(6, H + 4, s, 0xFFFFFFA0);
		ovl_used = 1;
	}
	if (hint_until_ms && SDL_GetTicks() < hint_until_ms && !menu_open) {
		const char *h = "Display settings: Hardware, Display (or Ctrl+F12)";
		int w = (int)strlen(h) * 8 + 16;
		ofill((W - w) / 2, 6, w, 22, 0xC0000000);
		otext((W - w) / 2 + 8, 9, h, 0xFFFFFFA0);
		ovl_used = 1;
	}
	if (menu_open) {
		int x0 = 40, y0 = 40, w = W - 80, h = H - 80, y;
		ofill(x0, y0, w, h, 0xE8101820);
		ofill(x0, y0, w, 2, 0xFFE0A020);
		otext(x0 + 16, y0 + 10, "Display settings", 0xFFFFFFFF);
		y = y0 + 40;
		for (i = 0; i < M_COUNT; i++, y += 22) {
			int sel = i == menu_sel;
			if (sel)
				ofill(x0 + 8, y - 3, w - 16, 22, 0xFFE0A020);
			otext(x0 + 20, y, m_label[i], sel ? 0xFF000000 : 0xFFD0D0D0);
			m_value(i, s, sizeof(s) - 4);
			{
				char v[100];
				snprintf(v, sizeof(v), "< %s >", s);
				otext(x0 + 250, y, v, sel ? 0xFF000000 : 0xFFFFFFFF);
			}
		}
		y += 8;
		otext(x0 + 20, y, m_help[menu_sel][0], 0xFFA0C0E0);
		otext(x0 + 20, y + 18, m_help[menu_sel][1], 0xFFA0C0E0);
		y += 46;
		snprintf(s, sizeof(s), "Game picture: %d x %d. More detail: the game's", pic_w, pic_h);
		otext(x0 + 20, y, s, 0xFF90A090);
		otext(x0 + 20, y + 18, "Hardware menu, Graphics Mode, then save and restart.", 0xFF90A090);
		otext(x0 + 20, y0 + h - 26, "Up/Down pick   Left/Right change   Esc close", 0xFF808890);
		ovl_used = 1;
	}
	if (ovl_used) {
		if (!otex) {
			otex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, W, OH);
			if (otex)
				SDL_SetTextureBlendMode(otex, SDL_BLENDMODE_BLEND);
		}
		if (otex)
			SDL_UpdateTexture(otex, NULL, ovl, W * 4);
	}
	ovl_dirty = 0;
}

static void draw_overlay(void)
{
	SDL_Rect src, r;
	double s;

	if (!ovl_used || !otex)
		return;
	s = (double)out_w / W < (double)out_h / H ? (double)out_w / W : (double)out_h / H;
	if (s >= 1.0) {
		s = (int)s;
		SDL_SetTextureScaleMode(otex, SDL_ScaleModeNearest);
	} else {
		SDL_SetTextureScaleMode(otex, SDL_ScaleModeLinear);
	}
	src.x = src.y = 0;
	src.w = W;
	src.h = H;
	r.w = (int)(W * s);
	r.h = (int)(H * s);
	r.x = (out_w - r.w) / 2;
	r.y = (out_h - r.h) / 2;
	SDL_RenderCopy(ren, otex, &src, &r);
	if (dset.show_fps) {
		src.y = H;
		src.w = 160;
		src.h = OH - H;
		r.x = r.y = 0;
		r.w = (int)(src.w * s);
		r.h = (int)(src.h * s);
		SDL_RenderCopy(ren, otex, &src, &r);
	}
}

/* ---- input on the display thread ---------------------------------------------------------- */

static int xt_code(SDL_Scancode s)
{
	static const struct {
		SDL_Scancode s;
		int xt;
	} map[] = {
		{SDL_SCANCODE_ESCAPE, 0x01}, {SDL_SCANCODE_1, 0x02}, {SDL_SCANCODE_2, 0x03}, {SDL_SCANCODE_3, 0x04},
		{SDL_SCANCODE_4, 0x05}, {SDL_SCANCODE_5, 0x06}, {SDL_SCANCODE_6, 0x07}, {SDL_SCANCODE_7, 0x08},
		{SDL_SCANCODE_8, 0x09}, {SDL_SCANCODE_9, 0x0A}, {SDL_SCANCODE_0, 0x0B}, {SDL_SCANCODE_MINUS, 0x0C},
		{SDL_SCANCODE_EQUALS, 0x0D}, {SDL_SCANCODE_BACKSPACE, 0x0E}, {SDL_SCANCODE_TAB, 0x0F},
		{SDL_SCANCODE_Q, 0x10}, {SDL_SCANCODE_W, 0x11}, {SDL_SCANCODE_E, 0x12}, {SDL_SCANCODE_R, 0x13},
		{SDL_SCANCODE_T, 0x14}, {SDL_SCANCODE_Y, 0x15}, {SDL_SCANCODE_U, 0x16}, {SDL_SCANCODE_I, 0x17},
		{SDL_SCANCODE_O, 0x18}, {SDL_SCANCODE_P, 0x19}, {SDL_SCANCODE_LEFTBRACKET, 0x1A},
		{SDL_SCANCODE_RIGHTBRACKET, 0x1B}, {SDL_SCANCODE_RETURN, 0x1C}, {SDL_SCANCODE_LCTRL, 0x1D},
		{SDL_SCANCODE_A, 0x1E}, {SDL_SCANCODE_S, 0x1F}, {SDL_SCANCODE_D, 0x20}, {SDL_SCANCODE_F, 0x21},
		{SDL_SCANCODE_G, 0x22}, {SDL_SCANCODE_H, 0x23}, {SDL_SCANCODE_J, 0x24}, {SDL_SCANCODE_K, 0x25},
		{SDL_SCANCODE_L, 0x26}, {SDL_SCANCODE_SEMICOLON, 0x27}, {SDL_SCANCODE_APOSTROPHE, 0x28},
		{SDL_SCANCODE_GRAVE, 0x29}, {SDL_SCANCODE_LSHIFT, 0x2A}, {SDL_SCANCODE_BACKSLASH, 0x2B},
		{SDL_SCANCODE_Z, 0x2C}, {SDL_SCANCODE_X, 0x2D}, {SDL_SCANCODE_C, 0x2E}, {SDL_SCANCODE_V, 0x2F},
		{SDL_SCANCODE_B, 0x30}, {SDL_SCANCODE_N, 0x31}, {SDL_SCANCODE_M, 0x32}, {SDL_SCANCODE_COMMA, 0x33},
		{SDL_SCANCODE_PERIOD, 0x34}, {SDL_SCANCODE_SLASH, 0x35}, {SDL_SCANCODE_RSHIFT, 0x36},
		{SDL_SCANCODE_KP_MULTIPLY, 0x37}, {SDL_SCANCODE_LALT, 0x38}, {SDL_SCANCODE_SPACE, 0x39},
		{SDL_SCANCODE_CAPSLOCK, 0x3A}, {SDL_SCANCODE_F1, 0x3B}, {SDL_SCANCODE_F2, 0x3C},
		{SDL_SCANCODE_F3, 0x3D}, {SDL_SCANCODE_F4, 0x3E}, {SDL_SCANCODE_F5, 0x3F}, {SDL_SCANCODE_F6, 0x40},
		{SDL_SCANCODE_F7, 0x41}, {SDL_SCANCODE_F8, 0x42}, {SDL_SCANCODE_F9, 0x43}, {SDL_SCANCODE_F10, 0x44},
		{SDL_SCANCODE_NUMLOCKCLEAR, 0x45}, {SDL_SCANCODE_SCROLLLOCK, 0x46}, {SDL_SCANCODE_KP_7, 0x47},
		{SDL_SCANCODE_KP_8, 0x48}, {SDL_SCANCODE_KP_9, 0x49}, {SDL_SCANCODE_KP_MINUS, 0x4A},
		{SDL_SCANCODE_KP_4, 0x4B}, {SDL_SCANCODE_KP_5, 0x4C}, {SDL_SCANCODE_KP_6, 0x4D},
		{SDL_SCANCODE_KP_PLUS, 0x4E}, {SDL_SCANCODE_KP_1, 0x4F}, {SDL_SCANCODE_KP_2, 0x50},
		{SDL_SCANCODE_KP_3, 0x51}, {SDL_SCANCODE_KP_0, 0x52}, {SDL_SCANCODE_KP_PERIOD, 0x53},
		{SDL_SCANCODE_F11, 0x57}, {SDL_SCANCODE_F12, 0x58},
		/* the grey keys send the keypad codes without NumLock (no E0 prefix):
		 * the most compatible form for DOS games */
		{SDL_SCANCODE_HOME, 0x47}, {SDL_SCANCODE_UP, 0x48}, {SDL_SCANCODE_PAGEUP, 0x49},
		{SDL_SCANCODE_LEFT, 0x4B}, {SDL_SCANCODE_RIGHT, 0x4D}, {SDL_SCANCODE_END, 0x4F},
		{SDL_SCANCODE_DOWN, 0x50}, {SDL_SCANCODE_PAGEDOWN, 0x51}, {SDL_SCANCODE_INSERT, 0x52},
		{SDL_SCANCODE_DELETE, 0x53}, {SDL_SCANCODE_KP_ENTER, 0x1C}, {SDL_SCANCODE_RCTRL, 0x1D},
		{SDL_SCANCODE_RALT, 0x38}, {SDL_SCANCODE_KP_DIVIDE, 0x35},
	};
	unsigned i;
	for (i = 0; i < sizeof(map) / sizeof(map[0]); i++)
		if (map[i].s == s)
			return map[i].xt;
	return -1;
}

static int pad_button(SDL_Scancode s)
{
	switch (s) {
	case SDL_SCANCODE_UP: return PAD_UP;
	case SDL_SCANCODE_DOWN: return PAD_DOWN;
	case SDL_SCANCODE_LEFT: return PAD_LEFT;
	case SDL_SCANCODE_RIGHT: return PAD_RIGHT;
	case SDL_SCANCODE_X: return PAD_A;
	case SDL_SCANCODE_Z: return PAD_B;
	case SDL_SCANCODE_S: return PAD_X;
	case SDL_SCANCODE_A: return PAD_Y;
	case SDL_SCANCODE_Q: return PAD_L1;
	case SDL_SCANCODE_W: return PAD_R1;
	case SDL_SCANCODE_1: return PAD_L2;
	case SDL_SCANCODE_2: return PAD_R2;
	case SDL_SCANCODE_RSHIFT: return PAD_SELECT;
	case SDL_SCANCODE_RETURN: return PAD_START;
	case SDL_SCANCODE_ESCAPE: return PAD_MENU;
	default: return -1;
	}
}


static uint8_t key_down[256];
static int buttons;
static int last_mx = -1, last_my = -1, last_pw, last_ph;

static void release_all(void)
{
	int i;
	for (i = 0; i < 256; i++)
		if (key_down[i]) {
			push(EV_KEY, i, 0, 0, 0);
			key_down[i] = 0;
		}
	if (buttons) {
		buttons = 0;
		push(EV_BUTTONS, 0, 0, 0, 0);
	}
	pthread_mutex_lock(&q_mx);
	pad = 0;
	pthread_mutex_unlock(&q_mx);
}

static int map_mouse(int wx, int wy, int *gx, int *gy)
{
	int ww = 0, wh = 0;
	double ox, oy;
	SDL_GetWindowSize(win, &ww, &wh);
	if (ww <= 0 || wh <= 0 || dst.w <= 0 || dst.h <= 0)
		return 0;
	ox = (double)wx * out_w / ww;
	oy = (double)wy * out_h / wh;
	*gx = (int)((ox - dst.x) * pic_w / dst.w);
	*gy = (int)((oy - dst.y) * pic_h / dst.h);
	if (*gx < 0) *gx = 0;
	if (*gy < 0) *gy = 0;
	if (*gx >= pic_w) *gx = pic_w - 1;
	if (*gy >= pic_h) *gy = pic_h - 1;
	return 1;
}

static void send_mouse(int wx, int wy, int periodic)
{
	int gx, gy;
	if (menu_open || !map_mouse(wx, wy, &gx, &gy))
		return;
	if (periodic && gx == last_mx && gy == last_my && pic_w == last_pw && pic_h == last_ph)
		return;
	last_mx = gx;
	last_my = gy;
	last_pw = pic_w;
	last_ph = pic_h;
	push(EV_MOUSE, gx, gy, pic_w, pic_h | (periodic ? 0x10000 : 0));
}

static void toggle_menu(void)
{
	menu_open = !menu_open;
	if (menu_open) {
		release_all();
		hint_until_ms = 0;
	} else if (settings_dirty) {
		settings_save();
		settings_dirty = 0;
	}
	ovl_dirty = 1;
}

static void menu_key(SDL_Scancode s)
{
	switch (s) {
	case SDL_SCANCODE_UP:
		menu_sel = (menu_sel + M_COUNT - 1) % M_COUNT;
		ovl_dirty = 1;
		break;
	case SDL_SCANCODE_DOWN:
		menu_sel = (menu_sel + 1) % M_COUNT;
		ovl_dirty = 1;
		break;
	case SDL_SCANCODE_LEFT:
		menu_change(-1);
		break;
	case SDL_SCANCODE_RIGHT: case SDL_SCANCODE_RETURN: case SDL_SCANCODE_SPACE:
		menu_change(1);
		break;
	case SDL_SCANCODE_ESCAPE: case SDL_SCANCODE_F12:
		toggle_menu();
		break;
	default:
		break;
	}
}

static int textures_lost;

static void handle_events(void)
{
	SDL_Event e;

	while (SDL_PollEvent(&e)) {
		switch (e.type) {
		case SDL_QUIT:
			quit = 1;
			break;
		case SDL_RENDER_DEVICE_RESET:
			textures_lost = 1;
			break;
		case SDL_WINDOWEVENT:
			if (e.window.event == SDL_WINDOWEVENT_SIZE_CHANGED && dset.display == DISP_WINDOWED &&
			    !(SDL_GetWindowFlags(win) & (SDL_WINDOW_FULLSCREEN | SDL_WINDOW_FULLSCREEN_DESKTOP |
			                                 SDL_WINDOW_MAXIMIZED | SDL_WINDOW_MINIMIZED)) &&
			    SDL_TICKS_PASSED(SDL_GetTicks(), apply_quiet_until)) {
				int ww = 0, wh = 0;
				SDL_GetWindowSize(win, &ww, &wh);
				if (ww > 0 && wh > 0 && (ww != dset.win_w || wh != dset.win_h)) {
					dset.win_w = ww;
					dset.win_h = wh;
					settings_dirty = 1;
					if (menu_open)
						ovl_dirty = 1;
				}
			} else if (e.window.event == SDL_WINDOWEVENT_FOCUS_LOST) {
				release_all();
			}
			break;
		case SDL_KEYDOWN: case SDL_KEYUP: {
			int down = e.type == SDL_KEYDOWN;
			SDL_Scancode sc = e.key.keysym.scancode;
			if (down && sc == SDL_SCANCODE_RETURN && (e.key.keysym.mod & KMOD_ALT)) {
				if (!e.key.repeat) {
					dset.display = dset.display == DISP_WINDOWED ? last_fs_kind : DISP_WINDOWED;
					apply_quiet_until = SDL_GetTicks() + 500;
					apply_window();
					settings_dirty = 1;
					ovl_dirty = 1;
				}
				break;
			}
			if (menu_open) {
				if (down)
					menu_key(sc);
				break;
			}
			if (sc == SDL_SCANCODE_F12 && (e.key.keysym.mod & KMOD_CTRL)) {
				if (down && !e.key.repeat)
					toggle_menu();
				break;
			}
			if (e.key.repeat)
				break;
			if (pad_mode) {
				int b = pad_button(sc);
				if (b >= 0) {
					pthread_mutex_lock(&q_mx);
					if (down)
						pad |= PAD_BIT(b);
					else
						pad &= ~PAD_BIT(b);
					pthread_mutex_unlock(&q_mx);
				}
			} else {
				int xt = xt_code(sc);
				if (xt >= 0 && (down || key_down[xt & 255])) {
					key_down[xt & 255] = (uint8_t)down;
					push(EV_KEY, xt, down, 0, 0);
				}
			}
			break;
		}
		case SDL_MOUSEMOTION:
			send_mouse(e.motion.x, e.motion.y, 0);
			break;
		case SDL_MOUSEBUTTONDOWN: case SDL_MOUSEBUTTONUP: {
			int bit = e.button.button == SDL_BUTTON_LEFT ? 1 : e.button.button == SDL_BUTTON_RIGHT ? 2 :
			          e.button.button == SDL_BUTTON_MIDDLE ? 4 : 0;
			if (menu_open)
				break;
			send_mouse(e.button.x, e.button.y, 0);
			if (e.type == SDL_MOUSEBUTTONDOWN)
				buttons |= bit;
			else
				buttons &= ~bit;
			push(EV_BUTTONS, buttons, 0, 0, 0);
			break;
		}
		default:
			break;
		}
	}
	if (!pad_mode && SDL_GetMouseFocus() == win) {
		int mx, my;
		SDL_GetMouseState(&mx, &my);
		send_mouse(mx, my, 1);
	}
}

/* ---- the display loop ------------------------------------------------------------------- */

static void wait_until(uint64_t t)
{
	uint64_t f = SDL_GetPerformanceFrequency();
	for (;;) {
		uint64_t now = SDL_GetPerformanceCounter(), ms;
		if (now >= t || disp_stop)
			return;
		ms = (t - now) * 1000 / f;
		SDL_Delay(ms >= 2 ? (Uint32)(ms - 1) : 0);
	}
}

static void *disp_main(void *arg)
{
	Picture cur;
	unsigned seen = ~0u, seq_mark = 0;
	uint64_t freq, next = 0, mark, start, total = 0;
	unsigned seq0 = 0;
	int shown = 0, have_pic = 0;

	(void)arg;
	memset(&cur, 0, sizeof(cur));
	cur.pic = calloc(PIC_MAX, 1);
	pthread_mutex_lock(&init_mx);
	init_state = cur.pic && video_init() == 0 ? 1 : -1;
	pthread_cond_broadcast(&init_cv);
	pthread_mutex_unlock(&init_mx);
	if (init_state < 0) {
		video_shutdown();
		free(cur.pic);
		return NULL;
	}
	refresh_lists();
	freq = SDL_GetPerformanceFrequency();
	mark = start = SDL_GetPerformanceCounter();
	compose_canvas(&cur);
	while (!disp_stop) {
		int newpic = 0, newui = 0;
		uint64_t now;

		handle_events();
		if (apply_req) {
			/* the game's Display dialog changed the settings */
			apply_req = 0;
			apply_quiet_until = SDL_GetTicks() + 500;
			apply_window();
			apply_vsync();
			refresh_lists();
			ovl_dirty = 1;
		}
		if (textures_lost) {
			drop_textures();
			textures_lost = 0;
			newpic = 1;
		}
		pthread_mutex_lock(&pic_mx);
		if (shared_seq != seen) {
			uint8_t *keep = cur.pic;
			cur = shared_pic;
			cur.pic = keep;
			if (cur.sw > 0 && cur.sh > 0)
				memcpy(cur.pic, shared_pic.pic, (size_t)cur.sw * cur.sh);
			seen = shared_seq;
			newpic = have_pic = 1;
		}
		if (shared_ui) {
			shared_ui = 0;
			newui = 1;
		}
		pthread_mutex_unlock(&pic_mx);
		if (SDL_GetWindowFlags(win) & (SDL_WINDOW_MINIMIZED | SDL_WINDOW_HIDDEN)) {
			SDL_Delay(20);
			continue;
		}
		SDL_GetRendererOutputSize(ren, &out_w, &out_h);
		if (newpic || newui || !tex)
			compose_canvas(&cur);
		place();
		if (hint_until_ms && !SDL_TICKS_PASSED(SDL_GetTicks(), hint_until_ms + 100) &&
		    SDL_TICKS_PASSED(SDL_GetTicks(), hint_until_ms))
			ovl_dirty = 1;
		if (ovl_dirty)
			build_overlay();
		SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
		SDL_RenderClear(ren);
		if (have_pic)
			draw_picture();
		draw_overlay();
		SDL_RenderPresent(ren);
		shown++;
		if (!total++)
			seq0 = seen;

		now = SDL_GetPerformanceCounter();
		if (now - mark >= freq) {
			double secs = (double)(now - mark) / freq;
			int f = (int)(shown / secs + 0.5), g = (int)((seen - seq_mark) / secs + 0.5);
			if (dset.show_fps && (f != fps_now || g != gfps_now))
				ovl_dirty = 1;
			fps_now = f;
			gfps_now = g;
			shown = 0;
			seq_mark = seen;
			mark = now;
		}
		if (dset.max_fps > 0) {
			uint64_t period = freq / (uint64_t)dset.max_fps;
			if (!next || now > next + period)
				next = now;
			next += period;
			wait_until(next);
		} else {
			next = 0;
		}
	}
	{
		double secs = (double)(SDL_GetPerformanceCounter() - start) / freq;
		LOG("display: %llu frames in %.1f s (%.1f a second), %u new pictures from the game (%.1f a second)",
		    (unsigned long long)total, secs, secs > 0 ? total / secs : 0.0, seen - seq0,
		    secs > 0 ? (seen - seq0) / secs : 0.0);
	}
	video_shutdown();
	free(cur.pic);
	return NULL;
}

/* ---- the API on the emulation thread -------------------------------------------------- */

int plat_init(int hl, int pm)
{
	headless = hl;
	pad_mode = pm;
	fb.w = W;
	fb.h = H;
	fb.pitch = W;
	fb.pixels = calloc((size_t)W * H, 4);
	if (!fb.pixels)
		return -1;
	if (headless)
		return 0;
#ifdef _WIN32
	if (timeBeginPeriod(1) == TIMERR_NOERROR)
		timer_period = 1;
#endif
	shared_pic.pic = calloc(PIC_MAX, 1);
	if (!shared_pic.pic)
		return -1;
	if (!settings_found)
		hint_until_ms = 8000;
	init_state = 0;
	if (pthread_create(&disp_thread, NULL, disp_main, NULL) != 0)
		return -1;
	pthread_mutex_lock(&init_mx);
	while (!init_state)
		pthread_cond_wait(&init_cv, &init_mx);
	pthread_mutex_unlock(&init_mx);
	if (init_state < 0) {
		pthread_join(disp_thread, NULL);
		return -1;
	}
	disp_running = 1;
	return 0;
}

void plat_shutdown(void)
{
	plat_audio_close();
	if (disp_running) {
		disp_stop = 1;
		pthread_join(disp_thread, NULL);
		disp_running = 0;
		if (settings_dirty || !settings_found)
			settings_save();
	}
	if (!headless)
		SDL_Quit();
#ifdef _WIN32
	if (timer_period)
		timeEndPeriod(1);
#endif
	free(fb.pixels);
	fb.pixels = NULL;
}

Framebuffer *plat_framebuffer(void)
{
	return &fb;
}

int plat_resize(int w, int h)
{
	/* the window shows any picture size; the in-memory framebuffer (headless
	 * screenshots) stays 640x480 */
	(void)w;
	(void)h;
	return 0;
}

void plat_present(void)
{
	/* frames go to the display thread through plat_publish_frame */
}

uint32_t plat_poll(const PlatInput *in)
{
	Ev evs[QN];
	int n = 0, i;
	uint32_t p;

	if (headless)
		return pad;
	pthread_mutex_lock(&q_mx);
	while (q_head != q_tail) {
		evs[n++] = queue[q_head];
		q_head = (q_head + 1) % QN;
	}
	p = pad;
	pthread_mutex_unlock(&q_mx);
	for (i = 0; i < n; i++) {
		const Ev *e = &evs[i];
		if (!in)
			continue;
		if (e->type == EV_KEY && in->key)
			in->key(e->a, e->b);
		else if (e->type == EV_MOUSE && in->mouse_abs) {
			if ((e->d & 0x10000) && script_is_active())
				continue;
			in->mouse_abs(e->a, e->b, e->c, e->d & 0xFFFF);
		} else if (e->type == EV_BUTTONS && in->mouse_buttons)
			in->mouse_buttons(e->a);
	}
	return p;
}

int plat_quit_requested(void)
{
	return quit;
}

static void sdl_audio(void *user, Uint8 *stream, int len)
{
	(void)user;
	audio_cb((int16_t *)stream, len / 4, audio_user);
}

int plat_audio_open(int rate, AudioCallback cb, void *user)
{
	SDL_AudioSpec want, have;

	if (headless)
		return -1;
	audio_cb = cb;
	audio_user = user;
	memset(&want, 0, sizeof(want));
	want.freq = rate;
	want.format = AUDIO_S16SYS;
	want.channels = 2;
	want.samples = 2048;
	want.callback = sdl_audio;
	audio_dev = SDL_OpenAudioDevice(NULL, 0, &want, &have,
	                                SDL_AUDIO_ALLOW_FREQUENCY_CHANGE | SDL_AUDIO_ALLOW_SAMPLES_CHANGE);
	if (!audio_dev)
		return -1;
	opened_rate = have.freq ? have.freq : rate;
	SDL_PauseAudioDevice(audio_dev, 0);
	LOG("audio %d Hz via %s", opened_rate, SDL_GetCurrentAudioDriver());
	return 0;
}

int plat_audio_rate(void)
{
	return opened_rate;
}

void plat_audio_close(void)
{
	if (audio_dev) {
		SDL_CloseAudioDevice(audio_dev);
		audio_dev = 0;
	}
}
