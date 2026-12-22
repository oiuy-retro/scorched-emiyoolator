/*
 * Borland's low-level file routines, its search for files and its date and
 * time as real C functions (src/game.h), on the port's own files and clock (src/dos.c)
 * without the simulated INT 21h. What they leave in the game's data is
 * Borland's: the file's flags in _openfd[], errno and _doserrno on an error.
 */
#include "rewrite_impl.h"
#include "game.h"

#define OPENFD 0xc200    /* unsigned _openfd[]: each handle's O_* flags */
#define DOSERRNO 0xc22e  /* int _doserrno */
#define ERRNO 0x007e     /* int errno */
#define DOSERR_TO_SV 0xc230 /* signed char _dosErrorToSV[]: errno for a DOS error */
#define SYS_NERR 0xc6b2  /* int _sys_nerr */

#define O_RDONLY_ 0x0001
#define O_WRONLY_ 0x0002
#define O_EOF_ 0x0200
#define O_CHANGED_ 0x1000

/* __IOerror (0110:1983): a DOS error (or minus an errno) into errno and
 * _doserrno; -1 */
int16_t game_ioerror(int16_t code)
{
	int16_t e;

	if (code < 0 && -code <= (int16_t)GV16(SYS_NERR)) {
		SET_GV16(DOSERRNO, 0xffff);
		e = (int16_t)-code;
	} else {
		if (code < 0 || code > 0x58)
			code = 0x57;
		SET_GV16(DOSERRNO, code);
		e = (int8_t)rd8(LIN(MV_DGSEG, (uint16_t)(DOSERR_TO_SV + code)));
	}
	SET_GV16(ERRNO, e);
	return -1;
}

/* _rtl_read (0110:1fce) */
int16_t game_read(uint16_t fd, farptr buf, uint16_t n)
{
	int32_t r;

	if (GV16(OPENFD + 2 * fd) & O_WRONLY_)
		return game_ioerror(5);
	r = dos_file_read(fd, FP_SEG(buf), FP_OFF(buf), n);
	return r < 0 ? game_ioerror((int16_t)-r) : (int16_t)r;
}

/* _rtl_write (0110:5f94) */
int16_t game_write(uint16_t fd, farptr buf, uint16_t n)
{
	int32_t r;

	if (GV16(OPENFD + 2 * fd) & O_RDONLY_)
		return game_ioerror(5);
	r = dos_file_write(fd, FP_SEG(buf), FP_OFF(buf), n);
	if (r < 0)
		return game_ioerror((int16_t)-r);
	SET_GV16(OPENFD + 2 * fd, GV16(OPENFD + 2 * fd) | O_CHANGED_);
	return (int16_t)r;
}

/* lseek (0110:1abc) */
int32_t game_lseek(uint16_t fd, int32_t offset, uint16_t how)
{
	int64_t r;

	SET_GV16(OPENFD + 2 * fd, GV16(OPENFD + 2 * fd) & ~O_EOF_);
	r = dos_file_seek(fd, offset, (uint8_t)how);
	return r < 0 ? game_ioerror((int16_t)-r) : (int32_t)r;
}

/* _rtl_close (0110:4020) */
int16_t game_close(uint16_t fd)
{
	dos_file_close(fd);
	SET_GV16(OPENFD + 2 * fd, 0);
	return 0;
}

/* a file name in the game's memory (as INT 21h reads one) */
static void name_at(farptr p, char *out, int max)
{
	int i;
	for (i = 0; i < max - 1; i++) {
		char c = (char)rd8(LIN(FP_SEG(p), (uint16_t)(FP_OFF(p) + i)));
		if (!c)
			break;
		out[i] = c;
	}
	out[i] = 0;
}

/* _rtl_open (0110:4fb5): the DOS mode from O_WRONLY (2) or O_RDWR (4), else
 * read only, and the sharing bits (0xf0); the handle's flags in _openfd[] */
int16_t game_open(farptr path, uint16_t oflag)
{
	char name[256];
	uint8_t mode = (uint8_t)((oflag & 2 ? 1 : oflag & 4 ? 2 : 0) | (oflag & 0xf0));
	int32_t h;

	name_at(path, name, sizeof(name));
	h = dos_file_open(name, mode);
	if (h < 0)
		return game_ioerror((int16_t)-h);
	SET_GV16(OPENFD + 2 * h, (oflag & 0xb8ff) | 0x8000);
	return (int16_t)h;
}

/* the runtime's create (0110:4dea, called by _rtl_creat and creat): attr
 * as INT 21h 3Ch takes it, which the port's files don't keep */
int16_t game_creat(farptr path, uint16_t attr)
{
	char name[256];
	int32_t h;

	name_at(path, name, sizeof(name));
	h = dos_file_create(name, 0);
	return h < 0 ? game_ioerror((int16_t)-h) : (int16_t)h;
}

/* unlink (0110:2212) */
int16_t game_unlink(farptr path)
{
	char name[256];
	int r;

	name_at(path, name, sizeof(name));
	r = dos_file_delete(name);
	return r < 0 ? game_ioerror((int16_t)-r) : 0;
}

/* rename (0110:55cf) */
int16_t game_rename(farptr from, farptr to)
{
	char a[256], b[256];
	int r;

	name_at(from, a, sizeof(a));
	name_at(to, b, sizeof(b));
	r = dos_file_rename(a, b);
	return r < 0 ? game_ioerror((int16_t)-r) : 0;
}

/* _rtl_chmod (0110:3fd3): func 0 gives the file's attributes, 1 sets attr
 * (and gives it back) */
int16_t game_chmod(farptr path, uint16_t func, uint16_t attr)
{
	char name[256];
	int32_t r;

	name_at(path, name, sizeof(name));
	r = dos_file_attr(name, (func & 0xff) != 0, attr);
	return r < 0 ? game_ioerror((int16_t)-r) : (int16_t)r;
}

/* findfirst (0110:42fb) and findnext (0110:4332): the match into the
 * struct ffblk (the DTA's layout); the original sets the DTA to it for the
 * search and back after, which leaves it as it was */
int16_t game_findfirst(farptr path, farptr ffblk, uint16_t attr)
{
	char name[256];
	int r;

	name_at(path, name, sizeof(name));
	r = dos_find_first(name, (uint8_t)attr, FP_SEG(ffblk), FP_OFF(ffblk));
	return r < 0 ? game_ioerror((int16_t)-r) : 0;
}

int16_t game_findnext(farptr ffblk)
{
	int r = dos_find_next(FP_SEG(ffblk), FP_OFF(ffblk));
	return r < 0 ? game_ioerror((int16_t)-r) : 0;
}

/* getdate (0110:17bd): struct date { int da_year; char da_day, da_mon; } */
void game_getdate(farptr d)
{
	DosDate t = dos_date();
	wr16(LIN(FP_SEG(d), FP_OFF(d)), t.year);
	wr16(LIN(FP_SEG(d), (uint16_t)(FP_OFF(d) + 2)), (uint16_t)(t.month << 8 | t.day));
}

/* gettime (0110:17d4): struct time { unsigned char ti_min, ti_hour, ti_hund, ti_sec; } */
void game_gettime(farptr tp)
{
	DosTime t = dos_time();
	wr16(LIN(FP_SEG(tp), FP_OFF(tp)), (uint16_t)(t.hour << 8 | t.minute));
	wr16(LIN(FP_SEG(tp), (uint16_t)(FP_OFF(tp) + 2)), (uint16_t)(t.second << 8 | t.hundredth));
}
