/* WRMS.EXE (Worms, Team17, 1995), code object, 0x1204e4-0x12118d: the palette's
 * fades. 0x120510 and 0x12056c jump into 0x1204f8, so they share a translation
 * unit, and 0x1205b1 ends in a jump to 0x12118d. */
#include <stdint.h>

#include "worms.h"

extern int32_t dat_171ce8, dat_171cec;

void sub_1204e4(int target);

/* 0x1204e4: starts a fade towards `target`: the level, dat_171cd4, goes there
 * from where it is. */
void sub_1204e4(int target)
{
    int time;

    time = dat_33706a.field_1b1a;
    dat_171cd8 = target;
    dat_171ce0 = time;
}

/* 0x1204f8 */
void sub_1204f8(void)
{
    dat_171ce0 = dat_33706a.field_1b1a;
    dat_171cd8 = 80;
}

/* 0x120510 */
void sub_120510(void)
{
    dat_171ce0 = dat_33706a.field_1b1a;
    dat_171cd8 = 0;
}

/* 0x12051a: makes the palette as shown, dat_3575bc, the one to fade, and
 * starts all of it fading to black from the full level. */
void sub_12051a(void)
{
    int i;

    for (i = 0; i < 0x400; i++)
        dat_3350b0[i] = dat_3575bc[i];
    dat_171cd4 = 255;
    dat_171ce0 = dat_33706a.field_1b1a;
    dat_171cdc = 256;
    dat_171cd8 = 0;
    dat_171ce4 = 1;
}

/* 0x12056c */
void sub_12056c(void)
{
    dat_171ce0 = dat_33706a.field_1b1a;
    dat_171cd8 = 255;
}

/* 0x120579: starts a fade from the palette at dat_3350b0 to `palette`. */
void sub_120579(uint8_t *palette)
{
    dat_171cd0 = palette;
    dat_171cd4 = 0;
    sub_1204e4(255);
}

/* 0x120593: loads the palette into the VGA if a fade step has changed it. */
void sub_120593(void)
{
    if (dat_171ce8 != 0) {
        dat_171ce8 = 0;
        sub_120453(dat_3575bc);
    }
}

/* 0x1205b1: one step of a fade, by the time since the last one: moves the level
 * towards its target and computes dat_3575bc from the first dat_171cdc colours
 * of dat_3350b0, either scaled by the level out of 255 or moved that far
 * towards the palette at dat_171cd0. At the target, a fade to a palette makes
 * what is shown the one at dat_3350b0. The original reloads a global between
 * the arms, which ours does only with -ox, the flag its translation unit looks
 * compiled with (docs/units.md; no function in this file needs it to match),
 * and jumps to 0x12118d at the end. */
void sub_1205b1(void)
{
    int step, i;

    dat_171cec = 0;
    step = (int)(dat_33706a.field_1b1a - dat_171ce0) * 288 / 50;
    if (step != 0 && dat_171cd4 != dat_171cd8) {
        dat_171ce0 = dat_33706a.field_1b1a;
        if (dat_171cd4 != dat_171cd8) {
            if (dat_171cd4 > dat_171cd8) {
                dat_171cd4 -= step;
                if (dat_171cd4 < dat_171cd8)
                    dat_171cd4 = dat_171cd8;
            } else {
                dat_171cd4 += step;
                if (dat_171cd4 > dat_171cd8)
                    dat_171cd4 = dat_171cd8;
            }
            if (dat_171cd0 == 0) {
                for (i = 0; i < dat_171cdc * 4; i++)
                    dat_3575bc[i] = dat_3350b0[i] * dat_171cd4 / 255;
            } else {
                for (i = 0; i < dat_171cdc * 4; i++)
                    dat_3575bc[i] = (dat_171cd0[i] - dat_3350b0[i])
                                    * dat_171cd4 / 255 + dat_3350b0[i];
            }
            dat_171cec = 1;
            dat_171ce8 = 1;
        }
        if (dat_171cd4 == dat_171cd8) {
            if (dat_171cd0 != 0) {
                for (i = 0; i < 0x400; i++)
                    dat_3350b0[i] = dat_3575bc[i];
            }
            dat_171cdc = 0xb0;
            dat_171cd0 = 0;
        }
    }
}
