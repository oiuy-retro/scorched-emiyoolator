/*
 * Display settings of the desktop build: window or fullscreen, output size,
 * scaling, vsync and a frame rate limit. Read from scorch-display.ini, changed
 * by command-line options, by the Display dialog in the game's own Hardware
 * menu (gamemenu.c) and by the Ctrl+F12 overlay, which save them back.
 *
 * None of this reaches the game but picture_scale: the rest only changes how
 * the finished picture is shown. The game's own picture size is its Graphics
 * Mode (Hardware menu); for a mode above 1024x768 picture_scale says at what
 * share of that size the game draws (hal.c), the display enlarging it back.
 */
#ifndef SETTINGS_H
#define SETTINGS_H

enum { DISP_WINDOWED, DISP_BORDERLESS, DISP_FULLSCREEN };
enum { SCALE_FIT, SCALE_INTEGER, SCALE_STRETCH };
enum { ASPECT_4_3, ASPECT_SQUARE };
enum { FILTER_SHARP, FILTER_SMOOTH, FILTER_BLOCKY };
/* the whole picture drawn at 1/n and enlarged, or every pixel drawn with the
 * text, menus, tanks and weapons n times as big */
enum { SCALE_STYLE_PICTURE, SCALE_STYLE_PIECES };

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
	int picture_scale;      /* screens above 1024x768: 0 auto, else n (settings_picture_scale) */
	int scale_style;        /* SCALE_STYLE_*: what picture_scale enlarges */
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

/* the factor for a w x h screen mode above 1024x768 */
int settings_picture_scale(int w, int h);

#endif
