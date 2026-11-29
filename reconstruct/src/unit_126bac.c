/* WRMS.EXE (Worms, Team17, 1995), code object, 0x126bac-0x126f6c: the opening
 * of the front end's screens, and what is set up for a round: the worms' energy,
 * what is counted per worm, and the round's own values. It continues the
 * translation unit of unit_120417.c (docs/units.md). */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>

#include "worms.h"

extern int32_t dat_34366c, dat_343670;
extern int32_t dat_16dd13;
extern int32_t dat_1721c0, dat_1721c4, dat_1721c8, dat_1721cc;
extern int32_t dat_1726d0;

extern void sub_13fe80(int mission);

void sub_126cee(void);

/* 0x126bac: opens the screen dat_171d1d, if it is one that is opened so. Each
 * number is looked at in turn, also after a screen has been opened. */
void sub_126bac(void)
{
    if (dat_171d1d == 1)
        sub_120d73();
    if (dat_171d1d == 2)
        sub_120f49();
    if (dat_171d1d == 3)
        sub_121ead();
    if (dat_171d1d == 4)
        sub_12494c();
    if (dat_171d1d == 5)
        sub_123974();
    if (dat_171d1d == 6)
        sub_122366();
    if (dat_171d1d == 7)
        sub_122670();
    if (dat_171d1d == 8)
        sub_12364a();
    if (dat_171d1d == 9)
        sub_122b0e();
    if (dat_171d1d == 10)
        sub_1213e0();
    if (dat_171d1d == 11)
        sub_125f35();
    if (dat_171d1d == 12)
        sub_122f06();
    if (dat_171d1d == 14)
        sub_1231b4();
    if (dat_171d1d == 15)
        sub_121f16();
    if (dat_171d1d == 16)
        sub_1235c8();
    if (dat_171d1d == 23)
        sub_125cb4();
    if (dat_171d1d == 40)
        sub_122cf0();
    if (dat_171d1d == 41)
        sub_123deb();
    if (dat_171d1d == 42)
        sub_124187();
    if (dat_171d1d == 43)
        sub_1243ec();
    if (dat_171d1d == 44)
        sub_124711();
    if (dat_171d1d == 45)
        sub_124808();
    if (dat_171d1d == 46)
        sub_125ff1();
}

/* 0x126cee: gives each side's worms the value of dat_171d5c as their field_64
 * (energy, inferred). Only the end differs: the original jumps to the epilogue
 * at 0x12118d, in 0x121069. */
void sub_126cee(void)
{
    int i, j, value;

    for (i = 0; i < 4; i++) {
        value = dat_171d5c[i];
        dat_16dcef[i] = value;
        for (j = 0; j < 4; j++) {
            dat_33706a.field_04d8[i * 4 + j].field_64 = value;
            sub_11138d(i * 4 + j);
        }
    }
}

/* 0x126d38: sets up the sides' worms: a worm of a team with a name for it
 * is counted in dat_34369c, any other worm of such a team has three fields
 * cleared; for sides from dat_16dcd3 on, only field_18 of both is cleared.
 * Only the end differs: the original jumps to the epilogue at 0x12118d, in
 * 0x121069. */
void sub_126d38(void)
{
    int i, j;

    sub_122122();
    sub_126cee();
    for (i = 0; i < 4; i++) {
        if (i >= dat_16dcd3) {
            for (j = 0; j < 4; j++) {
                dat_33706a.field_04d8[i * 4 + j].field_18 = 0;
                dat_34369c[i * 4 + j].field_18 = 0;
            }
        } else {
            for (j = 0; j < 4; j++) {
                if (dat_1709e0[dat_171d3c[i]].named[j + 1] != 0) {
                    dat_34369c[i * 4 + j].field_18 = 1;
                    dat_34369c[i * 4 + j].field_00 =
                        dat_33706a.field_04d8[i * 4 + j].field_64;
                } else {
                    dat_33706a.field_04d8[i * 4 + j].field_18 = 0;
                    dat_33706a.field_04d8[i * 4 + j].field_10 = 0;
                    dat_33706a.field_04d8[i * 4 + j].field_14 = 0;
                    dat_34369c[i * 4 + j].field_18 = 0;
                }
            }
        }
    }
}

/* 0x126def: sets up a round: in the challenge mode the mission, then one of
 * 0x1137fb and 0x113896, the sides, the round's values and time, and as many
 * draws from 0x135992 as a first draw of 5 to 10, drawn anew at each test, says;
 * and counts the round. Only the end differs: the original jumps to the
 * epilogue at 0x12118d, in 0x121069. */
void sub_126def(void)
{
    int i;

    if (dat_16f6fc != 0) {
        sub_13fe80(dat_1745f6);
        dat_34366c = 0;
        dat_343670 = 0;
        dat_16dd07 = 0;
        dat_16dd13 = 0;
    }
    dat_16dce3 = 1;
    dat_33706a.field_1b42 = 0;
    if (dat_16dceb != 0) {
        dat_16dceb = 0;
        if (dat_171b90 == 0)
            sub_1137fb();
    } else if (dat_171b90 != 0) {
        sub_113896();
    } else {
        sub_1137fb();
    }
    sub_12174c();
    dat_1721c8 = 0;
    dat_171dbc = 0;
    dat_33706a.field_18d2 = dat_1719c0 * 50;
    for (i = 0; i < sub_135992(5, 10); i++)
        dat_16dd2f += sub_135992(0, 0x7fff);
    dat_33706a.field_18d6 = 1;
    dat_1726d0 = -1;
    dat_16dcbb = 1;
    dat_1721c0 = -1;
    dat_1721c4 = 0;
    dat_1721cc = 0;
    sub_124aec();
    dat_172073 = 0;
    dat_1720ef++;
}

/* 0x126f12: starts what is counted per worm: all 16 count. */
void sub_126f12(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        dat_34369c[i].field_18 = 1;
        dat_34369c[i].field_04 = 0;
        dat_34369c[i].field_1c = 0;
        dat_34369c[i].field_24 = 0;
        dat_34369c[i].field_20 = 0;
        dat_34369c[i].field_08 = 0;
        dat_34369c[i].field_0c = 0;
        dat_34369c[i].field_10 = 0;
        dat_34369c[i].field_14 = 0;
        dat_34369c[i].field_28 = 0;
        dat_34369c[i].field_2c = 0;
    }
}
