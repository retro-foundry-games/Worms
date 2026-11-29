/* WRMS.EXE (Worms, Team17, 1995), code object, 0x114de0-0x1152d1. In the same
 * translation unit as unit_11041d.c (docs/units.md). */
#include <stdint.h>
#include <stdlib.h>

#include "worms.h"

extern int32_t dat_16f61c, dat_16f6c8;
extern int32_t dat_1726d4;
/* One per team. */
extern int32_t dat_171d4c[4];

extern void sub_117cb7(void);
extern void sub_1202d9(void);
extern void sub_12b6be(void);
extern void sub_12b76b(void);
extern void sub_12b991(void);
extern void sub_12ba01(void);
extern void sub_12d03b(void);
extern void sub_12e620(void);
extern void sub_12f8e5(void);
extern void sub_1303cb(void);
extern void sub_130914(void);
extern void sub_130da9(void);
extern void sub_131253(void);
extern void sub_131958(void);
extern void sub_132537(void);
extern void sub_134879(void);

/* 0x114de0: one tick of the weapon panel: may open it by itself, then runs it. */
void sub_114de0(void)
{
    int value;
    int moving;

    value = dat_171d4c[dat_33706a.field_1876 / 4];
    if (dat_3354b8 != 0)
        dat_3354b8--;
    if (dat_33706a.field_18ce == 0 || dat_16f390 != 0)
        return;
    moving = abs(dat_33706a.field_04d8[dat_33706a.field_1876].field_14) > 0x200;
    if (dat_3354dc != 0 && dat_3354b8 == 0 && dat_16dccb == 0 && dat_16dd47 == 0
        && dat_16dcc3 == 0 && dat_16f6c8 != 3 && dat_33706a.field_1a9e == 0
        && dat_33706a.field_1a96 == 0 && dat_33706a.field_188a == 16 && dat_17278c == 0
        && dat_1726d4 == 0 && value == 3 && dat_33706a.field_193a != 2
        && dat_33706a.field_191a == 0 && dat_33706a.field_191e == 0 && !moving
        && dat_33706a.field_1926 == 0
        && (dat_33706a.field_1b46 == 0 || dat_33706a.field_1b4a == 0))
        sub_114737();
    if (dat_16dd43 != 0 || dat_16dd47 != 0)
        sub_114ae1();
    if (dat_16dd4b != 132)
        return;
    sub_114c65();
    if (dat_3354e0 != 0 && dat_16dcc3 == 0)
        sub_114847();
    if (dat_33706a.field_1872 == 0) {
        dat_16dd47 = 2;
        dat_16dd43 = 0;
    }
}

/* 0x114f76: draws field_08 of each team's dat_16dcff as a picture, at the two
 * sides of the screen: larger ones with two teams, 9x9 with more. Argument setup in the 9x9
 * arm takes other registers, and the last call is not turned into the jump to
 * the call and epilogue in 0x11162c. */
void sub_114f76(int y)
{
    if (dat_16dcd3 == 2) {
        if (dat_16dcff[0].field_08 != 0)
            sub_118117(dat_201db0[768] + (dat_16dcff[0].field_08 - 1) * 16, dat_25b2f0,
                       2, y, 12, 16, 320, 320);
        if (dat_16dcff[1].field_08 != 0)
            sub_118117(dat_201db0[768] + (dat_16dcff[1].field_08 - 1) * 16, dat_25b2f0,
                       305, y, 12, 16, 320, 320);
    } else if (dat_16dcd3 >= 3) {
        if (dat_16dcff[0].field_08 != 0)
            sub_118117(dat_201db0[148] + 208 + (dat_16dcff[0].field_08 - 1) * 12,
                       dat_25b2f0, 7, y - 1, 9, 9, 320, 320);
        if (dat_16dcff[2].field_08 != 0)
            sub_118117(dat_201db0[148] + 208 + (dat_16dcff[2].field_08 - 1) * 12,
                       dat_25b2f0, 7, y + 7, 9, 9, 320, 320);
        if (dat_16dcff[1].field_08 != 0)
            sub_118117(dat_201db0[148] + 208 + (dat_16dcff[1].field_08 - 1) * 12,
                       dat_25b2f0, 305, y - 1, 9, 9, 320, 320);
        if (dat_16dcd3 == 4 && dat_16dcff[3].field_08 != 0)
            sub_118117(dat_201db0[148] + 208 + (dat_16dcff[3].field_08 - 1) * 12,
                       dat_25b2f0, 305, y + 7, 9, 9, 320, 320);
    }
}

/* 0x1150fc: draws the status line's label. */
void sub_1150fc(void)
{
    if (dat_17206b < 0)
        return;
    if (dat_16f6fc != 0) {
        sub_118117(dat_201db0[599], dat_25b2f0, 125, 10, 76, 8, 320, 320);
    } else if (dat_16dd6b == 0) {
        sub_118117(dat_201db0[599], dat_25b2f0, 73, 10, 128, 8, 320, 320);
        sub_118117(dat_201db0[752] + 224, dat_25b2f0, 201, 10, 46, 8, 320, 320);
    } else {
        sub_118117(dat_201db0[744] + 112, dat_25b2f0, 76, 10, 168, 8, 320, 320);
    }
}

/* 0x1151c1: a blinking 32x8 sign. */
void sub_1151c1(void)
{
    dat_16f61c++;
    dat_16f61c &= 63;
    if (dat_17278c != 0 && dat_16dcc3 == 0 && dat_16dcdb == 0) {
        if (dat_16f61c < 32)
            sub_118117(dat_201db0[64] + 272, dat_25b2f0, 144, 32, 32, 8, 320, 320);
        else
            sub_118117(dat_201db0[72] + 272, dat_25b2f0, 144, 32, 32, 8, 320, 320);
    }
}

/* 0x11524c */
void sub_11524c(void)
{
    dat_3354d8 = 0;
    sub_1110f9();
    sub_1303cb();
    sub_12f8e5();
    sub_12b6be();
    sub_131958();
    sub_12ba01();
    sub_12b76b();
    sub_12b991();
    sub_134879();
    sub_1202d9();
    sub_132537();
    sub_12e620();
    sub_130914();
    sub_130da9();
    sub_12d03b();
    sub_131253();
}

/* 0x1152a7 */
void sub_1152a7(void)
{
    sub_117cb7();
    sub_114de0();
    if (dat_16dccb == 0)
        sub_1123b8(dat_175390, 288);
    sub_1124be();
}
