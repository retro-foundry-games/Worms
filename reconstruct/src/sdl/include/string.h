/* SPDX-License-Identifier: GPL-2.0-or-later */
/* <string.h> with the names Watcom's has beside the standard ones. */
#ifndef SDL_PORT_STRING_H
#define SDL_PORT_STRING_H

#include_next <string.h>
#include <strings.h>

#define stricmp strcasecmp
#define strnicmp strncasecmp
char *strupr(char *string);

#endif
