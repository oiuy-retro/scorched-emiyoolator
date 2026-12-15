#ifndef HWMAP_H
#define HWMAP_H
#include <stdint.h>
/* debug map of hardware use (hwmap.c) */
extern int hwmap_on;
extern uint16_t hwmap_cs, hwmap_ip;  /* the instruction being interpreted */
void hwmap_init(void);
void hwmap_note(int kind, uint32_t detail);
void hwmap_write(void);
void hwmap_call(uint16_t cs, uint16_t ip); /* far call from hwmap_cs:hwmap_ip */
#define HWMAP(kind, detail) do { if (__builtin_expect(hwmap_on, 0)) hwmap_note(kind, detail); } while (0)
#endif
