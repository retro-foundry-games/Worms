/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Watcom's <dos.h>, the part the units use. */
#ifndef SDL_PORT_DOS_H
#define SDL_PORT_DOS_H

#include <i86.h>

struct find_t {
    char reserved[21];
    char attrib;
    unsigned short wr_time, wr_date;
    unsigned long size;
    char name[13];
};
struct dostime_t { unsigned char hour, minute, second, hsecond; };

unsigned _dos_findfirst(const char *path, unsigned attributes, struct find_t *found);
unsigned _dos_findnext(struct find_t *found);
unsigned _dos_findclose(struct find_t *found);
void _dos_gettime(struct dostime_t *time);
void (*_dos_getvect(unsigned vector))(void);
void _dos_setvect(unsigned vector, void (*handler)(void));
void _chain_intr(void (*handler)(void));

#endif
