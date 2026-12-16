/*
 * Platform layer: one 640x480 screen, a button pad (Miyoo) or keyboard and
 * mouse (desktop), and one audio stream.
 *
 * Backends: platform_sdl.c (desktop, SDL2, or headless for tests) and
 * platform_miyoo.c (/dev/fb0, evdev buttons, MI_AO audio).
 * Pixels are XRGB8888.
 */
#ifndef PLATFORM_H
#define PLATFORM_H

#include <stdint.h>

/* Linux input.h defines BTN_* macros: our button bits are PAD_* */
enum {
	PAD_UP, PAD_DOWN, PAD_LEFT, PAD_RIGHT,
	PAD_A, PAD_B, PAD_X, PAD_Y,
	PAD_L1, PAD_R1, PAD_L2, PAD_R2,
	PAD_SELECT, PAD_START, PAD_MENU,
	PAD_COUNT
};

#define PAD_BIT(b) (1u << (b))

typedef struct {
	uint32_t *pixels;
	int w, h;
	int pitch; /* in pixels */
} Framebuffer;

typedef void (*AudioCallback)(int16_t *out, int frames, void *user);

/* desktop input goes straight to the emulated PC */
typedef struct {
	void (*key)(int xt_scancode, int down);  /* 0xE0xx for extended keys */
	void (*mouse_abs)(int x, int y, int w, int h); /* pixel (x, y) of a w x h game picture */
	void (*mouse_buttons)(int mask);
} PlatInput;

int plat_init(int headless, int pad_mode);
void plat_shutdown(void);
void plat_alert(const char *msg);
Framebuffer *plat_framebuffer(void);
int plat_resize(int w, int h); /* 1 if the framebuffer size changed. Windows keeps a 4:3 window. */
void plat_present(void);
/* desktop window: a display thread shows the frames, at its own rate. The
 * emulation hands it each finished picture and never waits for the screen. */
int plat_display_threaded(void);
void plat_publish_frame(int picture_changed, int ui_changed);
/* for the game's own Display dialog (gamemenu.c), from the emulation thread:
 * the screen's modes ([0] is 0,0,0: the desktop's), the window sizes that
 * fit it, the desktop size, and a request to apply changed settings */
int plat_fullscreen_modes(int (*out)[3], int max);
int plat_window_sizes(int (*out)[2], int max);
void plat_desktop_size(int *w, int *h);
void plat_display_changed(void);
/* returns the held pad buttons (Miyoo, or the desktop's pad emulation) */
uint32_t plat_poll(const PlatInput *in);
int plat_quit_requested(void);
int plat_audio_open(int rate, AudioCallback cb, void *user);
int plat_audio_rate(void); /* rate the device actually opened */
void plat_audio_close(void);

#endif
