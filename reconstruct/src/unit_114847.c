/* WRMS.EXE (Worms, Team17, 1995), code object, 0x114847: a routine of
 * unit_11041d.c's object, compiled apart from it because its C does not yet
 * match and, built there, changes which function keeps that object's shared
 * epilogue. It goes back at its address once it matches there. */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>

#include "worms.h"

extern int32_t dat_16dd4f, dat_16dd63;

/* 0x114847: takes the entry under the cursor, if it may be taken. Ours saves
 * ESI and EBP besides and has `icon` and `weapon` in other registers. */
void sub_114847(void)
{
    int icon;
    int weapon;

    icon = dat_16f3b4[dat_16dd4f * 12 + dat_16dd63].icon;
    weapon = dat_16f3b4[dat_16dd4f * 12 + dat_16dd63].weapon;
    if (icon < 0 && weapon != -1)
        return;
    if (icon < 0)
        return;
    if (weapon != -1 && dat_33706a.field_1208[dat_33706a.field_187a * 22 + weapon] == 0)
        return;
    if (dat_16f3b4[dat_16dd4f * 12 + dat_16dd63].weapon == 10
        && dat_171b6c * dat_16dcd3 > dat_33706a.field_1b42)
        return;
    if (dat_16f3b4[dat_16dd4f * 12 + dat_16dd63].weapon == 11
        && dat_171b68 * dat_16dcd3 > dat_33706a.field_1b42)
        return;
    if (dat_16f3b4[dat_16dd4f * 12 + dat_16dd63].weapon == 1
        && dat_171b70 * dat_16dcd3 > dat_33706a.field_1b42)
        return;
    dat_16dda7 = 0;
    dat_16dd47 = 2;
    dat_16dd43 = 0;
    dat_33706a.field_1a8e = 50;
    dat_16dd53 = 0;
    dat_33706a.field_188a = 16;
    dat_3354e8 = 1;
    dat_3354e0 = 1;
    dat_342bd8[57] = 0;
    if (dat_16dcc3 != 0) {
        sub_11a51b();
    } else if (dat_16f3b4[dat_16dd4f * 12 + dat_16dd63].icon >= 0) {
        dat_16f3b4[dat_16dd4f * 12 + dat_16dd63].select();
        dat_33706a.field_199e = 0;
    }
    sub_13b472(30, sub_118357(dat_33706a.field_1876), 255, dat_33706a.field_1876);
}
