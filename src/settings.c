/*
 * scorch-display.ini: one "key = value" per line, ';' or '#' starts a comment.
 * See settings.h. Unknown keys and bad values are ignored with a log line.
 */
#include "settings.h"
#include "machine.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

DisplaySettings dset;
int settings_found;
static char path[1100];

void settings_defaults(void)
{
	memset(&dset, 0, sizeof(dset));
	dset.display = DISP_WINDOWED;
	dset.win_w = 1280;
	dset.win_h = 960;
	dset.vsync = 0;
	dset.max_fps = 0;
	dset.scaling = SCALE_FIT;
	dset.aspect = ASPECT_4_3;
	dset.filter = FILTER_SHARP;
}

void settings_set_path(const char *p)
{
	snprintf(path, sizeof(path), "%s", p);
}

static int is(const char *a, const char *b)
{
	for (; *a && *b; a++, b++)
		if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
			return 0;
	return !*a && !*b;
}

static int on_off(const char *v, int *out)
{
	if (is(v, "on") || is(v, "yes") || is(v, "true") || is(v, "1"))
		*out = 1;
	else if (is(v, "off") || is(v, "no") || is(v, "false") || is(v, "0"))
		*out = 0;
	else
		return 0;
	return 1;
}

/* "1280x960", "1920x1080@144" */
static int size(const char *v, int *w, int *h, int *hz)
{
	int a = 0, b = 0, c = 0, n;
	n = sscanf(v, "%dx%d@%d", &a, &b, &c);
	if (n < 2 || a < 160 || b < 120 || a > 16384 || b > 16384)
		return 0;
	*w = a;
	*h = b;
	if (hz)
		*hz = n == 3 && c > 0 && c < 1000 ? c : 0;
	return 1;
}

int settings_apply(const char *key, const char *v)
{
	int x;

	if (is(key, "display")) {
		if (is(v, "windowed") || is(v, "window"))
			dset.display = DISP_WINDOWED;
		else if (is(v, "borderless"))
			dset.display = DISP_BORDERLESS;
		else if (is(v, "fullscreen") || is(v, "exclusive"))
			dset.display = DISP_FULLSCREEN;
		else
			return 0;
	} else if (is(key, "window_size") || is(key, "window")) {
		return size(v, &dset.win_w, &dset.win_h, NULL);
	} else if (is(key, "fullscreen_mode")) {
		if (is(v, "desktop"))
			dset.fs_w = dset.fs_h = dset.fs_hz = 0;
		else
			return size(v, &dset.fs_w, &dset.fs_h, &dset.fs_hz);
	} else if (is(key, "vsync")) {
		return on_off(v, &dset.vsync);
	} else if (is(key, "max_fps")) {
		if (is(v, "off") || is(v, "none") || is(v, "unlimited")) {
			dset.max_fps = 0;
			return 1;
		}
		x = atoi(v);
		if (x < 0 || x > 1000 || (x == 0 && strcmp(v, "0")))
			return 0;
		dset.max_fps = x;
	} else if (is(key, "inbetween_frames")) {
		return on_off(v, &dset.inbetween);
	} else if (is(key, "scaling")) {
		if (is(v, "fit"))
			dset.scaling = SCALE_FIT;
		else if (is(v, "integer"))
			dset.scaling = SCALE_INTEGER;
		else if (is(v, "stretch"))
			dset.scaling = SCALE_STRETCH;
		else
			return 0;
	} else if (is(key, "aspect")) {
		if (is(v, "4:3"))
			dset.aspect = ASPECT_4_3;
		else if (is(v, "square"))
			dset.aspect = ASPECT_SQUARE;
		else
			return 0;
	} else if (is(key, "filter")) {
		if (is(v, "sharp"))
			dset.filter = FILTER_SHARP;
		else if (is(v, "smooth"))
			dset.filter = FILTER_SMOOTH;
		else if (is(v, "blocky"))
			dset.filter = FILTER_BLOCKY;
		else
			return 0;
	} else if (is(key, "show_fps")) {
		return on_off(v, &dset.show_fps);
	} else if (is(key, "picture_scale")) {
		if (is(v, "auto")) {
			dset.picture_scale = 0;
			return 1;
		}
		x = atoi(v);
		if (x < 1 || x > 4 || v[1])
			return 0;
		dset.picture_scale = x;
	} else if (is(key, "scale_style")) {
		if (is(v, "picture"))
			dset.scale_style = SCALE_STYLE_PICTURE;
		else if (is(v, "pieces"))
			dset.scale_style = SCALE_STYLE_PIECES;
		else
			return 0;
	} else if (is(key, "monitor")) {
		x = atoi(v);
		if (x < 0 || x > 16)
			return 0;
		dset.monitor = x;
	} else {
		return 0;
	}
	return 1;
}

void settings_value(const char *key, char *out, int n)
{
	static const char *const disp[] = { "windowed", "borderless", "fullscreen" };
	static const char *const scl[] = { "fit", "integer", "stretch" };
	static const char *const asp[] = { "4:3", "square" };
	static const char *const flt[] = { "sharp", "smooth", "blocky" };

	out[0] = 0;
	if (is(key, "display"))
		snprintf(out, (size_t)n, "%s", disp[dset.display]);
	else if (is(key, "window_size"))
		snprintf(out, (size_t)n, "%dx%d", dset.win_w, dset.win_h);
	else if (is(key, "fullscreen_mode")) {
		if (!dset.fs_w)
			snprintf(out, (size_t)n, "desktop");
		else if (dset.fs_hz)
			snprintf(out, (size_t)n, "%dx%d@%d", dset.fs_w, dset.fs_h, dset.fs_hz);
		else
			snprintf(out, (size_t)n, "%dx%d", dset.fs_w, dset.fs_h);
	} else if (is(key, "vsync"))
		snprintf(out, (size_t)n, "%s", dset.vsync ? "on" : "off");
	else if (is(key, "max_fps"))
		snprintf(out, (size_t)n, "%d", dset.max_fps);
	else if (is(key, "inbetween_frames"))
		snprintf(out, (size_t)n, "%s", dset.inbetween ? "on" : "off");
	else if (is(key, "scaling"))
		snprintf(out, (size_t)n, "%s", scl[dset.scaling]);
	else if (is(key, "aspect"))
		snprintf(out, (size_t)n, "%s", asp[dset.aspect]);
	else if (is(key, "filter"))
		snprintf(out, (size_t)n, "%s", flt[dset.filter]);
	else if (is(key, "show_fps"))
		snprintf(out, (size_t)n, "%s", dset.show_fps ? "on" : "off");
	else if (is(key, "monitor"))
		snprintf(out, (size_t)n, "%d", dset.monitor);
	else if (is(key, "scale_style"))
		snprintf(out, (size_t)n, "%s", dset.scale_style == SCALE_STYLE_PIECES ? "pieces" : "picture");
	else if (is(key, "picture_scale")) {
		if (dset.picture_scale)
			snprintf(out, (size_t)n, "%d", dset.picture_scale);
		else
			snprintf(out, (size_t)n, "auto");
	}
}

int settings_picture_scale(int w, int h)
{
	int n = dset.picture_scale ? dset.picture_scale : h / 768;
	if (n < 1)
		n = 1;
	/* never below the game's 640x480 */
	while (n > 1 && (w / n < 640 || h / n < 480))
		n--;
	return n;
}

static char *trim(char *s)
{
	char *e;
	while (isspace((unsigned char)*s))
		s++;
	e = s + strlen(s);
	while (e > s && isspace((unsigned char)e[-1]))
		*--e = 0;
	return s;
}

int settings_load(void)
{
	FILE *f;
	char line[256];

	if (!path[0])
		return 0;
	f = fopen(path, "r");
	if (!f)
		return 0;
	while (fgets(line, sizeof(line), f)) {
		char *s = line, *eq, *c;
		if ((c = strpbrk(s, ";#")) != NULL)
			*c = 0;
		eq = strchr(s, '=');
		if (!eq)
			continue;
		*eq = 0;
		if (!settings_apply(trim(s), trim(eq + 1)))
			LOG("%s: ignored %s", path, trim(s));
	}
	fclose(f);
	LOG("display settings from %s", path);
	settings_found = 1;
	return 1;
}

static const struct {
	const char *key, *help;
} keys[] = {
	{ "display", "windowed, borderless (fullscreen window on the desktop) or fullscreen (exclusive)" },
	{ "window_size", "window size in windowed mode, e.g. 1280x960" },
	{ "fullscreen_mode", "screen mode for exclusive fullscreen: desktop, or e.g. 1920x1080@144" },
	{ "vsync", "on: show frames in step with the monitor; off: show them as soon as they are ready" },
	{ "max_fps", "frames shown per second at most; 0 = no limit" },
	{ "inbetween_frames", "on: also show the game's drawing between screen refreshes (more steps, may show half-drawn pictures)" },
	{ "scaling", "fit (largest that fits), integer (whole multiples only) or stretch (fill the screen)" },
	{ "aspect", "4:3 (as on a 1990s monitor) or square (one game pixel = one square block)" },
	{ "filter", "sharp (crisp, even pixels), smooth (soft) or blocky (nearest pixel)" },
	{ "show_fps", "on: frame rate in the top left corner" },
	{ "monitor", "which monitor, 0 = the first" },
	{ "picture_scale", "Graphics Modes above 1024x768: auto (the game draws at a share of the size and the picture is enlarged, so text and tanks stay big: 2 at 4K), 1 (every pixel, smallest text) or 2, 3, 4 (that share); restart the game after changing it" },
	{ "scale_style", "what picture_scale enlarges: picture (the whole picture, the game as at the smaller size) or pieces (every pixel drawn, with the text, menus, tanks and weapons enlarged; tanks are bigger targets then)" },
};

int settings_save(void)
{
	FILE *f;
	unsigned i;

	if (!path[0])
		return -1;
	f = fopen(path, "w");
	if (!f) {
		LOG("cannot write %s", path);
		return -1;
	}
	fprintf(f, "; Scorched Earth display settings. The game's menu changes them too:\n"
	           "; Hardware, then Display. Ctrl+F12 opens them at any time.\n"
	           "; They only change how the picture is shown. The game's own picture size\n"
	           "; is its Graphics Mode, in the game's Hardware menu (restart after saving).\n\n");
	for (i = 0; i < sizeof(keys) / sizeof(keys[0]); i++) {
		char v[64];
		settings_value(keys[i].key, v, sizeof(v));
		fprintf(f, "; %s\n%s = %s\n\n", keys[i].help, keys[i].key, v);
	}
	fclose(f);
	return 0;
}
