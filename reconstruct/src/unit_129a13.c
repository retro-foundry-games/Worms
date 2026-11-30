/* WRMS.EXE (Worms, Team17, 1995), code object, 0x129a13-0x12a0c2: a landscape
 * made from a number, two plays of the theme's sound, the cell map cleared and
 * a picture entered into it. The compiler's padding ahead of 0x129a13's jump
 * table puts that routine in the translation unit of unit_128258.c
 * (docs/units.md). */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>

#include "worms.h"

/* 320-wide sheets, and the bounds between which a picture's address makes
 * 0x129ee3 read the picture mirrored, from the sheet at 0x201db0. */
extern uint8_t dat_201db0[], dat_26edf0[];

/* 0x129a13: makes the landscape of the number `seed`, which chooses its theme
 * too, of 10 or, without dat_171ba4, of 14; with dat_16f3a8 not below 0, only
 * that theme will do, and dat_16f3a4 is set for another. Then, if the options
 * ask for it and a landscape has been loaded from a file (dat_16dce3, meaning
 * inferred), that one is kept: only its lines are noted again, and part of a
 * line of text is copied into two others. Else the surface, a texture, the
 * pictures of the theme and a bridge are drawn. In both cases the worms and
 * the objects are then put on it. The test of dat_16f3a8's sign is made twice,
 * as in the original. */
void sub_129a13(uint32_t seed)
{
    int i; /* the theme as it was, then the copy's index */

    sub_128003(seed);
    sub_128021(0, 1);
    sub_128021(0, 3);
    sub_128021(0, 3);
    i = dat_3354d0;
    if (dat_171ba4 != 0)
        dat_3354d0 = sub_128021(0, 9);
    else
        dat_3354d0 = sub_128021(0, 13);
    if (dat_16f3a8 < 0 || (dat_16f3a8 >= 0 && dat_16f3a8 == dat_3354d0)) {
        if (dat_171ba0 == 0 || dat_16dce3 == 0 || dat_16dce7 != 0) {
            dat_16dce7 = 0;
            dat_16dce3 = 0;
            sub_110b94();
            sub_1286a7();
            sub_12871f();
            sub_128496();
            sub_128517(dat_1ea290);
            sub_128598(dat_1ea290 + 128 * 320, 129);
            sub_12862b(dat_1ea290 + 128 * 320 + 32, 130);
            dat_33706a.field_1952 = 61;
            switch (dat_3354d0) {
            case 2:
                sub_128258(48, 2, 7, 0);
                sub_128258(128, 4, 3, 8);
                dat_33706a.field_1952 = 40;
                break;
            case 0:
                sub_128258(64, 3, 5, 12);
                sub_128258(12, 4, 5, 18);
                break;
            case 1:
                sub_128258(96, 4, 5, 24);
                sub_128258(12, 5, 5, 30);
                break;
            case 3:
                sub_128258(96, 4, 5, 36);
                sub_128258(12, 5, 5, 42);
                break;
            case 4:
                sub_128258(64, 3, 8, 48);
                sub_128258(12, 4, 5, 57);
                break;
            case 5:
                sub_128258(64, 3, 6, 63);
                sub_128258(12, 4, 1, 70);
                break;
            case 6:
                sub_128258(64, 3, 6, 72);
                sub_128258(12, 4, 1, 79);
                break;
            case 7:
                sub_128258(64, 3, 8, 81);
                sub_128258(12, 4, 2, 90);
                break;
            case 8:
                sub_128258(64, 3, 8, 93);
                sub_128258(12, 4, 2, 102);
                break;
            case 9:
                sub_128258(64, 3, 5, 105);
                sub_128258(12, 4, 1, 111);
                dat_33706a.field_1952 = 40;
                break;
            case 10:
                sub_128258(64, 3, 6, 113);
                sub_128258(48, 4, 3, 120);
                break;
            case 11:
                sub_128258(64, 3, 6, 124);
                sub_128258(12, 4, 3, 131);
                break;
            case 12:
                sub_128258(64, 3, 6, 135);
                sub_128258(48, 4, 3, 142);
                break;
            case 13:
                sub_128258(64, 3, 6, 146);
                sub_128258(12, 4, 3, 153);
                break;
            }
            sub_128a7b();
            sub_129401();
        } else {
            dat_16dce3 = 2;
            sub_129419();
            dat_3354d0 = i;
            sub_110b94();
            for (i = 0; i < 14; i++)
                dat_16433c[i] = dat_164313[i] = dat_164365[i];
        }
        dat_16f3a4 = 0;
        sub_1290fc();
        sub_1292a8();
        sub_1299c9();
        if (dat_16f3a4 != 0 && dat_171ba0 != 0)
            dat_16dce3 = 0;
    } else {
        dat_16f3a4 = 1;
    }
}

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

/* 0x129ee3: notes the 16x16 picture of a 320-wide sheet and its place in entry
 * `bit`, and sets that bit in the cells of the map under its pixels that are
 * not 128, clipped to the landscape's top, bottom and sides. A picture whose
 * address lies from 0x26edf0 up to 0x2ac1f0 is taken from the sheet at
 * 0x201db0 instead, at the same offset from there, each line backwards. */
void sub_129ee3(int bit, const uint8_t *picture, int x, int y)
{
    int i, j, width, height;
    uint16_t mask;
    const uint8_t *row;

    dat_1fce90[bit].used = 1;
    dat_1fce90[bit].picture = picture;
    dat_1fce90[bit].x = x;
    dat_1fce90[bit].y = y;
    mask = 1 << bit;
    height = 16;
    if (y < 0) {
        height += y;
        picture -= y * 320;
        y = 0;
    }
    if (y + height > 400)
        height -= y + height - 400;
    width = 16;
    if (x + 16 > 960)
        width = 16 - (x - 944);
    if (picture >= dat_26edf0 && picture < dat_2ac1f0) {
        if (x < 0) {
            width += x;
            picture += x;
            x = 0;
        }
        row = dat_201db0 + (picture - dat_26edf0);
        for (j = y; j < y + height; j++) {
            for (i = x; i < x + width; i++) {
                if (row[15 - (i - x)] != 128)
                    ((uint16_t *)dat_196350)[j / 2 * 480 + i / 2] |= mask;
            }
            row += 320;
        }
    } else {
        if (x < 0) {
            width += x;
            picture -= x;
            x = 0;
        }
        row = picture;
        for (j = y; j < y + height; j++) {
            for (i = x; i < x + width; i++) {
                if (row[i - x] != 128)
                    ((uint16_t *)dat_196350)[j / 2 * 480 + i / 2] |= mask;
            }
            row += 320;
        }
    }
}
