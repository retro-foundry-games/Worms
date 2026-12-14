/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Watcom's <process.h>, the part the units use. */
#ifndef SDL_PORT_PROCESS_H
#define SDL_PORT_PROCESS_H

#define P_WAIT 0

int spawnlp(int mode, const char *path, const char *arg0, ...);

#endif
