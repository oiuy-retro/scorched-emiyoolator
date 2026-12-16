/*
 * The Display dialog in the game's own Hardware menu (desktop window only):
 * see gamemenu.c.
 */
#ifndef GAMEMENU_H
#define GAMEMENU_H

/* entry points in the BIOS segment (bios.c): the Display button's handler,
 * and where the game's toolkit returns to native code */
#define DISPLAY_CB 0x1a0
#define GAMECALL_RET 0x1b0

/* at the game's dialog layout routine (before it runs): adds the Display
 * button when the main menu lays out its Hardware dialog */
void gamemenu_layout_hook(void);
/* the Display button was pressed: run the Display dialog */
void gamemenu_display(void);

#endif
