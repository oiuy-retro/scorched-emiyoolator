/*
 * The Display dialog in the game's own menu (desktop window only).
 *
 * The game builds its option dialogs with a small toolkit of its own (code
 * segment 4029): make a dialog, add choice, check box and button items, lay
 * it out, run it, read the items back. When the main menu lays out its
 * Hardware dialog, a native hook (hal_list.h, dlg_layout) adds one more
 * button, "Display...". Its handler is an entry point in the BIOS segment
 * (bios.c), which builds the Display dialog with the same toolkit, so it
 * looks and works like the game's other dialogs, then applies and saves the
 * display settings (settings.h). The game's own code and data are unchanged:
 * the strings and lists live in free space of the fake BIOS ROM.
 *
 * Nothing here runs in headless runs, recorded test sessions or on the Miyoo:
 * there is no display thread there, and the Hardware dialog stays as it was.
 */
#include "gamemenu.h"
#include "machine.h"
#include "ops.h"
#include "platform.h"
#include "settings.h"

#include <stdio.h>
#include <string.h>

int script_is_active(void);

#define DG 0x5048        /* the game's data segment */
#define TK 0x4029        /* its dialog toolkit */
#define TK_NOP 0x17d0    /* the toolkit's do-nothing item callback */
/* the toolkit's routines (far, the caller removes the arguments) */
#define TK_NEW 0x00e2    /* (x1, y1, x2, y2) -> dialog */
#define TK_SHOW 0x019c   /* (dialog, 100, 0, where the menu puts dialogs) */
#define TK_FREE 0x024c   /* (dialog) */
#define TK_DONE 0x045d   /* (dialog, 1) */
#define TK_BUTTON 0x2a9b /* (dialog, x, y, -1, -1, label, callback, id, handler) */
#define TK_CHECK 0x2f39  /* (dialog, x, y, label, callback, value) */
#define TK_CHOICE 0x34ff /* (dialog, x, y, label, callback, value, count, list) */
#define TK_LAYOUT 0x36db /* (dialog, margin) */
#define TK_RUN 0x38a0    /* (dialog) */
#define TK_PRESS 0x5260  /* (dialog, item, pressed) */
/* where the main menu lays out its option dialogs, and its row height */
#define MENU_CS 0x35fd
#define MENU_LAYOUT_RET 0x0de2
#define MENU_HARDWARE 1
#define ROW 15

/* free space in the fake BIOS ROM for the strings and lists */
#define LABEL_OFF 0x3f00
#define STR_BASE 0x4000
#define STR_END 0xe000

static uint16_t str_at;

static int active(void)
{
	return plat_display_threaded() && !script_is_active();
}

static uint16_t put_str_at(uint16_t off, const char *s)
{
	size_t n = strlen(s) + 1;
	memcpy(mem + LIN(BIOS_SEG, off), s, n);
	return off;
}

static uint16_t put_str(const char *s)
{
	size_t n = strlen(s) + 1;
	uint16_t at = str_at;
	if (str_at + n > STR_END)
		return STR_END; /* an empty string there */
	put_str_at(at, s);
	str_at = (uint16_t)(str_at + n);
	return at;
}

/* a list of far pointers to strings, as the choice item takes it */
static uint16_t put_list(char (*names)[24], int n)
{
	uint16_t ptrs[256];
	uint16_t at;
	int i;
	for (i = 0; i < n; i++)
		ptrs[i] = put_str(names[i]);
	str_at = (uint16_t)((str_at + 1) & ~1);
	at = str_at;
	if (str_at + 4 * n > STR_END)
		return STR_END;
	for (i = 0; i < n; i++) {
		wr16(LIN(BIOS_SEG, (uint16_t)(at + 4 * i)), ptrs[i]);
		wr16(LIN(BIOS_SEG, (uint16_t)(at + 4 * i + 2)), BIOS_SEG);
	}
	str_at = (uint16_t)(at + 4 * n);
	return at;
}

/* ---- calling the game's toolkit from native code ------------------------------------------- */

typedef struct {
	Reg r[8];
	uint16_t s[6], ip;
	uint8_t f[9];
} Regs;

static void save_regs(Regs *g)
{
	memcpy(g->r, cpu.r, sizeof(g->r));
	memcpy(g->s, cpu.s, sizeof(g->s));
	g->ip = cpu.ip;
	memcpy(g->f, &cpu.cf, sizeof(g->f));
}

static void restore_regs(const Regs *g)
{
	memcpy(cpu.r, g->r, sizeof(g->r));
	memcpy(cpu.s, g->s, sizeof(g->s));
	cpu.ip = g->ip;
	memcpy(&cpu.cf, g->f, sizeof(g->f));
	cpu.bail = 0;
}

/* call TK:ip with the word arguments, as the game's own code does; returns DX:AX */
static uint32_t tk(uint16_t ip, int n, const uint16_t *a)
{
	int i;
	sDS = DG;
	for (i = n - 1; i >= 0; i--)
		push16(a[i]);
	push16(BIOS_SEG);
	push16(GAMECALL_RET);
	compiled_call_far(TK, ip, BIOS_SEG, GAMECALL_RET);
	rSP = (uint16_t)(rSP + 2 * n);
	sDS = DG;
	return (uint32_t)rDX << 16 | rAX;
}
#define TK_CALL(ip, ...)                                                        \
	do {                                                                      \
		const uint16_t a_[] = { __VA_ARGS__ };                            \
		tk(ip, (int)(sizeof(a_) / sizeof(a_[0])), a_);                     \
	} while (0)

static uint16_t far_word(uint16_t off, uint16_t seg, uint16_t at)
{
	return rd16(LIN(seg, (uint16_t)(off + at)));
}

/* item i of a dialog: its far pointer */
static void item_ptr(uint16_t d_off, uint16_t d_seg, int i, uint16_t *off, uint16_t *seg)
{
	*off = far_word(d_off, d_seg, (uint16_t)(0x20 + 4 * i));
	*seg = far_word(d_off, d_seg, (uint16_t)(0x22 + 4 * i));
}

/* ---- the hook: the Display button in the Hardware dialog --------------------------------------- */

void gamemenu_layout_hook(void)
{
	uint16_t ret_ip, ret_cs, d_off, d_seg, m_off, m_seg, idx, i_off, i_seg, n, row;
	Regs g;

	if (!active())
		return;
	ret_ip = rd16(LIN(sSS, rSP));
	ret_cs = rd16(LIN(sSS, (uint16_t)(rSP + 2)));
	if (ret_cs != MENU_CS || ret_ip != MENU_LAYOUT_RET)
		return;
	d_off = rd16(LIN(sSS, (uint16_t)(rSP + 4)));
	d_seg = rd16(LIN(sSS, (uint16_t)(rSP + 6)));
	/* the main menu's handler(menu, item): which of its buttons this is */
	m_off = rd16(LIN(sSS, (uint16_t)(rBP + 6)));
	m_seg = rd16(LIN(sSS, (uint16_t)(rBP + 8)));
	idx = rd16(LIN(sSS, (uint16_t)(rBP + 10)));
	if (idx > 32)
		return;
	item_ptr(m_off, m_seg, idx, &i_off, &i_seg);
	if (far_word(i_off, i_seg, 14) != MENU_HARDWARE)
		return;
	n = far_word(d_off, d_seg, 8);
	row = rd16(LIN(sSS, (uint16_t)(rBP - 10)));
	if (n == 0 || n > 20 || row == 0 || row > 40)
		return;
	save_regs(&g);
	put_str_at(LABEL_OFF, "Displa~y...");
	TK_CALL(TK_BUTTON, d_off, d_seg, 10, (uint16_t)(5 + n * row), 0xffff, 0xffff, LABEL_OFF, BIOS_SEG, TK_NOP, TK,
	        0, DISPLAY_CB, BIOS_SEG);
	restore_regs(&g);
	LOG("game menu: Display button added to the Hardware dialog");
}

/* ---- the Display dialog --------------------------------------------------------------------- */

enum { I_DISPLAY, I_WINDOW, I_FULL, I_VSYNC, I_MAXFPS, I_INBETWEEN, I_SCALING, I_ASPECT, I_FILTER, I_SHOWFPS, I_PICSCALE,
       I_SCALESTYLE, I_COUNT };

static const int fps_list[] = { 0, 30, 50, 60, 70, 72, 75, 90, 100, 120, 144, 165, 180, 200, 240, 280, 300, 360, 480, 500 };
#define N_FPS ((int)(sizeof(fps_list) / sizeof(fps_list[0])))
#define MAXL 200

static char names[MAXL][24];
static int wins[MAXL][2], modes[MAXL][3], fpsv[N_FPS + 1];

void gamemenu_display(void)
{
	uint16_t p_off, p_seg, idx, d_off, d_seg, i_off, i_seg;
	uint16_t lists[I_COUNT], counts[I_COUNT], vals[I_COUNT];
	int nw, nm, i, k, changed = 0, apply = 0;
	uint32_t d;
	Regs g;
	DisplaySettings old = dset;

	save_regs(&g);
	/* handler(dialog, item): the Hardware dialog and this button */
	p_off = rd16(LIN(sSS, (uint16_t)(rSP + 4)));
	p_seg = rd16(LIN(sSS, (uint16_t)(rSP + 6)));
	idx = rd16(LIN(sSS, (uint16_t)(rSP + 8)));
	str_at = STR_BASE;
	memset(lists, 0, sizeof(lists));
	memset(counts, 0, sizeof(counts));
	memset(vals, 0, sizeof(vals));

	/* the lists, each with the current setting in it */
	k = 0;
	snprintf(names[k++], 24, "Windowed");
	snprintf(names[k++], 24, "Borderless");
	snprintf(names[k++], 24, "Full Screen");
	lists[I_DISPLAY] = put_list(names, k);
	counts[I_DISPLAY] = (uint16_t)k;
	vals[I_DISPLAY] = (uint16_t)dset.display;

	nw = plat_window_sizes(wins, MAXL - 1);
	for (i = 0; i < nw && (wins[i][0] != dset.win_w || wins[i][1] != dset.win_h); i++)
		;
	if (i == nw) {
		/* a size of its own (the window was dragged): keep it in the list */
		for (i = 0; i < nw && wins[i][0] * wins[i][1] < dset.win_w * dset.win_h; i++)
			;
		memmove(wins[i + 1], wins[i], (size_t)(nw - i) * sizeof(wins[0]));
		wins[i][0] = dset.win_w;
		wins[i][1] = dset.win_h;
		nw++;
	}
	vals[I_WINDOW] = (uint16_t)i;
	for (k = 0; k < nw; k++)
		snprintf(names[k], 24, "%dx%d", wins[k][0], wins[k][1]);
	lists[I_WINDOW] = put_list(names, nw);
	counts[I_WINDOW] = (uint16_t)nw;

	nm = plat_fullscreen_modes(modes, MAXL - 1);
	if (nm < 1) {
		nm = 1;
		modes[0][0] = modes[0][1] = modes[0][2] = 0;
	}
	vals[I_FULL] = 0;
	for (i = 1; i < nm; i++)
		if (modes[i][0] == dset.fs_w && modes[i][1] == dset.fs_h && modes[i][2] == dset.fs_hz)
			vals[I_FULL] = (uint16_t)i;
	if (dset.fs_w && !vals[I_FULL] && nm < MAXL) {
		/* a mode from the settings file that this screen does not list */
		modes[nm][0] = dset.fs_w;
		modes[nm][1] = dset.fs_h;
		modes[nm][2] = dset.fs_hz;
		vals[I_FULL] = (uint16_t)nm++;
	}
	{
		int dw, dh;
		plat_desktop_size(&dw, &dh);
		if (dw > 0)
			snprintf(names[0], 24, "Desktop %dx%d", dw, dh);
		else
			snprintf(names[0], 24, "Desktop");
	}
	for (k = 1; k < nm; k++) {
		if (modes[k][2])
			snprintf(names[k], 24, "%dx%d %dHz", modes[k][0], modes[k][1], modes[k][2]);
		else
			snprintf(names[k], 24, "%dx%d", modes[k][0], modes[k][1]);
	}
	lists[I_FULL] = put_list(names, nm);
	counts[I_FULL] = (uint16_t)nm;

	vals[I_VSYNC] = (uint16_t)dset.vsync;
	/* frame rate limits, with one from the settings file put in its place */
	k = 0;
	for (i = 0; i <= N_FPS; i++) {
		int v = i < N_FPS ? fps_list[i] : 1 << 30;
		if (dset.max_fps > 0 && dset.max_fps < v && (k == 0 || fpsv[k - 1] < dset.max_fps))
			fpsv[k++] = dset.max_fps;
		if (i < N_FPS)
			fpsv[k++] = v;
	}
	for (i = 0; i < k; i++) {
		if (fpsv[i] == dset.max_fps)
			vals[I_MAXFPS] = (uint16_t)i;
		if (fpsv[i])
			snprintf(names[i], 24, "%d", fpsv[i]);
		else
			snprintf(names[i], 24, "Unlimited");
	}
	lists[I_MAXFPS] = put_list(names, k);
	counts[I_MAXFPS] = (uint16_t)k;
	vals[I_INBETWEEN] = (uint16_t)dset.inbetween;

	k = 0;
	snprintf(names[k++], 24, "Fit");
	snprintf(names[k++], 24, "Whole Multiples");
	snprintf(names[k++], 24, "Stretch");
	lists[I_SCALING] = put_list(names, k);
	counts[I_SCALING] = (uint16_t)k;
	vals[I_SCALING] = (uint16_t)dset.scaling;
	k = 0;
	snprintf(names[k++], 24, "4:3");
	snprintf(names[k++], 24, "Square Pixels");
	lists[I_ASPECT] = put_list(names, k);
	counts[I_ASPECT] = (uint16_t)k;
	vals[I_ASPECT] = (uint16_t)dset.aspect;
	k = 0;
	snprintf(names[k++], 24, "Sharp");
	snprintf(names[k++], 24, "Smooth");
	snprintf(names[k++], 24, "Blocky");
	lists[I_FILTER] = put_list(names, k);
	counts[I_FILTER] = (uint16_t)k;
	vals[I_FILTER] = (uint16_t)dset.filter;
	vals[I_SHOWFPS] = (uint16_t)dset.show_fps;
	k = 0;
	snprintf(names[k++], 24, "Auto");
	snprintf(names[k++], 24, "1x, Every Pixel");
	snprintf(names[k++], 24, "2x");
	snprintf(names[k++], 24, "3x");
	snprintf(names[k++], 24, "4x");
	lists[I_PICSCALE] = put_list(names, k);
	counts[I_PICSCALE] = (uint16_t)k;
	vals[I_PICSCALE] = (uint16_t)dset.picture_scale;
	k = 0;
	snprintf(names[k++], 24, "Whole Picture");
	snprintf(names[k++], 24, "Bigger Pieces");
	lists[I_SCALESTYLE] = put_list(names, k);
	counts[I_SCALESTYLE] = (uint16_t)k;
	vals[I_SCALESTYLE] = (uint16_t)dset.scale_style;

	/* the dialog, as the main menu makes its own */
	TK_CALL(TK_PRESS, p_off, p_seg, idx, 1);
	{
		const uint16_t a[] = { 0x6e, 0x32, 0x136, 0x8c };
		d = tk(TK_NEW, 4, a);
	}
	d_off = (uint16_t)d;
	d_seg = (uint16_t)(d >> 16);
	if (!d_seg && !d_off) {
		TK_CALL(TK_PRESS, p_off, p_seg, idx, 0);
		restore_regs(&g);
		return;
	}
	{
		static const char *const label[I_COUNT] = {
			"~Display:", "~Window Size:", "~Full Screen:", "~VSync", "~Max Frame Rate:", "~In-between Frames",
			"~Scaling:", "~Aspect:", "Fil~ter:", "Show Frame ~Rate", "~Picture Scale:", "Scale St~yle:",
		};
		for (i = 0; i < I_COUNT; i++) {
			uint16_t l = put_str(label[i]), y = (uint16_t)(5 + i * ROW);
			if (i == I_VSYNC || i == I_INBETWEEN || i == I_SHOWFPS)
				TK_CALL(TK_CHECK, d_off, d_seg, 10, y, l, BIOS_SEG, TK_NOP, TK, vals[i]);
			else
				TK_CALL(TK_CHOICE, d_off, d_seg, 10, y, l, BIOS_SEG, TK_NOP, TK, vals[i], counts[i], lists[i],
				        BIOS_SEG);
		}
	}
	TK_CALL(TK_LAYOUT, d_off, d_seg, 10);
	TK_CALL(TK_SHOW, d_off, d_seg, 100, 0, rd16(LIN(DG, 0xef3e)), rd16(LIN(DG, 0xef3a)));
	TK_CALL(TK_RUN, d_off, d_seg);
	wr16(LIN(d_seg, (uint16_t)(d_off + 12)), 1);
	TK_CALL(TK_DONE, d_off, d_seg, 1);
	for (i = 0; i < I_COUNT; i++) {
		item_ptr(d_off, d_seg, i, &i_off, &i_seg);
		vals[i] = far_word(i_off, i_seg, 14);
	}
	TK_CALL(TK_FREE, d_off, d_seg);
	TK_CALL(TK_PRESS, p_off, p_seg, idx, 0);
	restore_regs(&g);

	/* what changed */
	if (vals[I_DISPLAY] < 3)
		dset.display = vals[I_DISPLAY];
	if (vals[I_WINDOW] < nw) {
		dset.win_w = wins[vals[I_WINDOW]][0];
		dset.win_h = wins[vals[I_WINDOW]][1];
	}
	if (vals[I_FULL] < nm) {
		dset.fs_w = modes[vals[I_FULL]][0];
		dset.fs_h = modes[vals[I_FULL]][1];
		dset.fs_hz = modes[vals[I_FULL]][2];
	}
	dset.vsync = vals[I_VSYNC] != 0;
	if (vals[I_MAXFPS] < counts[I_MAXFPS])
		dset.max_fps = fpsv[vals[I_MAXFPS]];
	dset.inbetween = vals[I_INBETWEEN] != 0;
	if (vals[I_SCALING] < 3)
		dset.scaling = vals[I_SCALING];
	if (vals[I_ASPECT] < 2)
		dset.aspect = vals[I_ASPECT];
	if (vals[I_FILTER] < 3)
		dset.filter = vals[I_FILTER];
	dset.show_fps = vals[I_SHOWFPS] != 0;
	if (vals[I_PICSCALE] < 5)
		dset.picture_scale = vals[I_PICSCALE];
	if (vals[I_SCALESTYLE] < 2)
		dset.scale_style = vals[I_SCALESTYLE];

	changed = memcmp(&old, &dset, sizeof(dset)) != 0;
	apply = old.display != dset.display || old.win_w != dset.win_w || old.win_h != dset.win_h ||
	        old.fs_w != dset.fs_w || old.fs_h != dset.fs_h || old.fs_hz != dset.fs_hz || old.vsync != dset.vsync ||
	        old.show_fps != dset.show_fps;
	if (changed) {
		settings_save();
		if (apply)
			plat_display_changed();
		LOG("game menu: display settings changed and saved");
	}
}
