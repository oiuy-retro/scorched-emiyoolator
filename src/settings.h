/*
 * Display settings of the desktop build: window or fullscreen, output size,
 * scaling, vsync and a frame rate limit. Read from scorch-display.ini, changed
 * by command-line options, by the Display dialog in the game's own Hardware
 * menu (gamemenu.c) and by the Ctrl+F12 overlay, which save them back.
 *
 * None of this reaches the game: it only changes how the finished picture is
 * shown. The game's own picture size is its Graphics Mode (Hardware menu).
 */
#ifndef SETTINGS_H
#define SETTINGS_H

enum { DISP_WINDOWED, DISP_BORDERLESS, DISP_FULLSCREEN };
enum { SCALE_FIT, SCALE_INTEGER, SCALE_STRETCH };
enum { ASPECT_4_3, ASPECT_SQUARE };
enum { FILTER_SHARP, FILTER_SMOOTH, FILTER_BLOCKY };

typedef struct {
	int display;            /* DISP_* */
	int win_w, win_h;       /* window size (windowed) */
	int fs_w, fs_h, fs_hz;  /* exclusive fullscreen mode; 0: the desktop's */
	int vsync;              /* wait for the monitor's refresh */
	int max_fps;            /* 0: no limit */
	int inbetween;          /* show the game's drawing between its retraces too */
	int scaling;            /* SCALE_* */
	int aspect;             /* ASPECT_* */
	int filter;             /* FILTER_* */
	int show_fps;
	int monitor;            /* display index */
} DisplaySettings;

extern DisplaySettings dset;
extern int settings_found; /* the file existed */

void settings_defaults(void);
/* where the file lives; load reads it if it exists (missing keys keep defaults) */
void settings_set_path(const char *path);
int settings_load(void);
int settings_save(void);
/* one setting by its file name, e.g. ("vsync", "off"); 0 if not understood */
int settings_apply(const char *key, const char *value);
/* the value as written to the file */
void settings_value(const char *key, char *out, int n);

#endif
