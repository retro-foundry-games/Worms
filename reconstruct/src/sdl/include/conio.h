/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Watcom's <conio.h>, the part the units use. */
#ifndef SDL_PORT_CONIO_H
#define SDL_PORT_CONIO_H

int inp(int port);
int outp(int port, int value);
unsigned int inpw(int port);
unsigned int outpw(int port, unsigned int value);
int kbhit(void);
int getch(void);

#endif
