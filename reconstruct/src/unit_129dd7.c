/* WRMS.EXE (Worms, Team17, 1995), code object, 0x129dd7-0x129ee3: what the
 * keyboard's and the sounds' routines keep cleared, two plays of the theme's
 * sound and the cell map cleared. They end the translation unit of
 * unit_128183.c or start that of unit_129ee3.c (docs/units.md). */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>

#include "worms.h"

/* 0x129dd7: clears what the keyboard's and the sounds' routines keep
 * (inferred) and sets dat_35b8f0 to the place files are read to. */
void sub_129dd7(void)
{
    dat_16f6c8 = 0;
    dat_172244 = 0;
    dat_17223c = 0;
    dat_172248 = 0;
    dat_16f6bc = 0;
    dat_16f6c0 = 0;
    dat_172238 = 0;
    dat_35b8f0 = dat_176350;
    dat_16dd6f = 0;
}

/* 0x129e1b: plays the theme's sound, 65 for theme 2, 64 for theme 3, else 14,
 * for a worm, at its place. */
void sub_129e1b(int worm, int volume)
{
    if (dat_3354d0 == 2)
        sub_13b472(65, sub_118357(worm), volume, worm);
    else if (dat_3354d0 == 3)
        sub_13b472(64, sub_118357(worm), volume, worm);
    else
        sub_13b472(14, sub_118357(worm), volume, worm);
}

/* 0x129e61: the same at a column in 1/512 pixel, for the current worm. */
void sub_129e61(int x, int volume)
{
    if (dat_3354d0 == 2)
        sub_13b472(65, sub_1183b9(x), volume, dat_33706a.field_1876);
    else if (dat_3354d0 == 3)
        sub_13b472(64, sub_1183b9(x), volume, dat_33706a.field_1876);
    else
        sub_13b472(14, sub_1183b9(x), volume, dat_33706a.field_1876);
}

/* 0x129eb7: clears the cell map and the 16 pictures' entries. */
void sub_129eb7(void)
{
    int i;

    for (i = 0; i < 200 * 480; i++)
        ((uint16_t *)dat_196350)[i] = 0;
    for (i = 0; i < 16; i++)
        dat_1fce90[i].used = 0;
}
