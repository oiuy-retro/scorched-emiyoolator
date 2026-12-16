/*
 * Game files built into the program, for a single scorch.exe: make with
 * GAME=folder (tools/embed.c writes them into build/gen/gamedata.c). Without
 * it the list is empty and the program reads the game folder as before.
 */
#ifndef EMBEDDED_H
#define EMBEDDED_H

#include <stddef.h>

typedef struct {
	const char *name;
	const unsigned char *data;
	size_t size;
} EmbeddedFile;

extern const EmbeddedFile embedded_files[];
extern const int embedded_count;

/*
 * With built-in files: makes the program's data folder (Windows:
 * %APPDATA%\Scorched eMiYoolator; else $XDG_DATA_HOME/scorched-emiyoolator
 * or ~/.local/share/scorched-emiyoolator), writes the built-in files that are
 * missing there or, for SCORCH.EXE, different, and returns 1 with its path.
 * The game's settings and saves are written there too and are kept.
 */
int embedded_unpack(char *dir_out, size_t n);

#endif
