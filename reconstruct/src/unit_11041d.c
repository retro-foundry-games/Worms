/* WRMS.EXE (Worms, Team17, 1995), code object, 0x11041d-0x110477. */
#include <stdint.h>

#include "worms.h"

extern void sub_12a334(void);

/* 0x11041d */
void sub_11041d(void)
{
    dat_33551c = dat_33706a;
}

/* 0x110437 */
void sub_110437(void)
{
    dat_33706a = dat_33551c;
    sub_12a334();
}

/* 0x110456 */
void sub_110456(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        dat_33706a.field_0f98[i].field_00 = 0;
        dat_33706a.field_0f98[i].field_04 = 0;
        dat_33706a.field_0f98[i].field_08 = 0;
    }
}
