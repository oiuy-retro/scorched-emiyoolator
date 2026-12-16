/* unpacking the built-in game files (embedded.h) */
#include "embedded.h"
#include "machine.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#ifdef _WIN32
#include <direct.h>
#define make_dir(p) _mkdir(p)
#define SEP "\\"
#else
#define make_dir(p) mkdir(p, 0755)
#define SEP "/"
#endif

static int exists(const char *path)
{
	FILE *f = fopen(path, "rb");
	if (!f)
		return 0;
	fclose(f);
	return 1;
}

/* the file at path holds exactly these bytes */
static int same(const char *path, const EmbeddedFile *e)
{
	FILE *f = fopen(path, "rb");
	size_t got = 0, n;
	unsigned char buf[16384];
	int ok = 1;
	if (!f)
		return 0;
	while ((n = fread(buf, 1, sizeof(buf), f)) > 0) {
		if (got + n > e->size || memcmp(buf, e->data + got, n)) {
			ok = 0;
			break;
		}
		got += n;
	}
	fclose(f);
	return ok && got == e->size;
}

static int make_dirs(char *p)
{
	char *s;
	for (s = p + 1; *s; s++) {
		if (*s != '/' && *s != '\\')
			continue;
		if (s > p && s[-1] == ':')
			continue; /* C:\ */
		*s = 0;
		make_dir(p);
		*s = SEP[0];
	}
	return make_dir(p) == 0 || errno == EEXIST ? 0 : -1;
}

int embedded_unpack(char *dir, size_t n)
{
	const char *base;
	int i;

	if (embedded_count <= 0)
		return 0;
#ifdef _WIN32
	base = getenv("APPDATA");
	if (!base || !*base)
		return 0;
	snprintf(dir, n, "%s\\Scorched eMiYoolator", base);
#else
	base = getenv("XDG_DATA_HOME");
	if (base && *base) {
		snprintf(dir, n, "%s/scorched-emiyoolator", base);
	} else {
		base = getenv("HOME");
		if (!base || !*base)
			return 0;
		snprintf(dir, n, "%s/.local/share/scorched-emiyoolator", base);
	}
#endif
	if (make_dirs(dir) != 0) {
		LOG("cannot make %s", dir);
		return 0;
	}
	for (i = 0; i < embedded_count; i++) {
		const EmbeddedFile *e = &embedded_files[i];
		char path[1200];
		FILE *f;
		int exe = !strcmp(e->name, "SCORCH.EXE") || !strcmp(e->name, "scorch.exe");
		snprintf(path, sizeof(path), "%s" SEP "%s", dir, e->name);
		/* data files the game may change are written once; its code always matches */
		if (exe ? same(path, e) : exists(path))
			continue;
		f = fopen(path, "wb");
		if (!f || fwrite(e->data, 1, e->size, f) != e->size) {
			LOG("cannot write %s", path);
			if (f)
				fclose(f);
			return 0;
		}
		fclose(f);
		LOG("unpacked %s", path);
	}
	return 1;
}
