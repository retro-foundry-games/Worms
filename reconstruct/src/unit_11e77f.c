/* WRMS.EXE (Worms, Team17, 1995), code object, 0x11e77f-0x11f2dd. It continues
 * the translation unit of unit_1183b9.c: 0x11e77f ends in a jump into
 * 0x11cfe9, and 0x11eb40 and 0x11ef72 in jumps to the epilogue in 0x11b566. */
#include <stdint.h>

#include "worms.h"

void sub_11e77f(int worm);
void sub_11eae5(int x, int y);
void sub_11eb40(int worm, int n);

/* 0x11e77f: one tick of a worm that flies sideways across the landscape
 * (inferred): whoever is just ahead is thrown and hurt, once; after it has hit
 * the landscape it blows up; and at the landscape's sides it is taken out. It
 * draws the picture 0x11dbf1 chose along the way. The original keeps a second
 * copy of worm * 0xac on the stack, in a 4 bytes larger frame, holds other
 * values in EDI and EBP, and ends in a jump into 0x11cfe9, which drops that
 * frame. */
void sub_11e77f(int worm)
{
    const uint8_t *picture;
    int x, y, offset;

    offset = 0;
    dat_33706a.field_1864 = 0;
    x = dat_33706a.field_04d8[worm].field_18 / 512;
    y = dat_33706a.field_04d8[worm].field_1c / 512 - 6;
    picture = dat_16f6d8;
    if (dat_33706a.field_04d8[worm].field_30 == -1)
        x -= 12;
    else
        offset = 8;
    if (sub_12d870((x + 5 + dat_33706a.field_04d8[worm].field_30
                              * (dat_16f6e4 + 8)) << 9,
                   (y + 2 + dat_16f6e8) << 9, 0x1400, 0x1400) != 0
        && dat_33706a.field_04d8[dat_33706a.field_18be].field_38 == 0) {
        dat_33706a.field_04d8[dat_33706a.field_18be].field_38 = 1;
        dat_33706a.field_04d8[dat_33706a.field_18be].field_10 =
            dat_33706a.field_04d8[worm].field_30 * 0x600;
        dat_33706a.field_04d8[dat_33706a.field_18be].field_14 = -0xa00;
        dat_33706a.field_04d8[dat_33706a.field_18be].field_30 =
            dat_33706a.field_04d8[worm].field_30;
        dat_33706a.field_04d8[dat_33706a.field_18be].field_1c -= 0x200;
        sub_11f494(dat_33706a.field_18be, 30);
        sub_13b472(11, sub_118357(dat_33706a.field_1876), 0x80,
                   dat_33706a.field_1876);
    }
    if (dat_33706a.field_190e != 0) {
        dat_33706a.field_1912++;
        if (SOLID(x + offset, y + 6)) {
            if (dat_33706a.field_190e > 0)
                dat_33706a.field_190e = 2;
            if (dat_33706a.field_190e <= 0 || dat_33706a.field_1912 > 25) {
                sub_12b335(dat_33706a.field_04d8[worm].field_18 - 0x3000,
                           dat_33706a.field_04d8[worm].field_1c - 0x4000,
                           0x26, 0x32, 0);
                dat_33706a.field_190e = 0;
                dat_33706a.field_18fa = 0;
                dat_33706a.field_04d8[worm].field_18 = 0;
                dat_33706a.field_04d8[worm].field_64 = 0;
                dat_33706a.field_04d8[worm].field_68 = 0;
                dat_33706a.field_188a = 16;
                dat_33706a.field_18ce = 0;
            }
        } else if (dat_33706a.field_190e == 2 && dat_33706a.field_1912 > 25) {
            dat_33706a.field_190e = -dat_33706a.field_190e;
        }
    }
    sub_12ae82(x, y, dat_33706a.field_04d8[worm].field_10,
               dat_33706a.field_04d8[worm].field_14);
    x += dat_16f6dc * dat_33706a.field_04d8[worm].field_30;
    y += dat_16f6e0;
    if (x > 0 && x < 952 && y > 8 && y < 382) {
        sub_12f526(picture, dat_2addb0, x, y - 2, 16, 14, 320, 960);
    } else {
        if (x <= 0)
            sub_12f526(picture, dat_2addb0, -2, y - 2, 16, 14, 320, 960);
        dat_33706a.field_04d8[worm].field_18 = 0x78200;
        sub_11849f(worm);
    }
    dat_33706a.field_1864 = 0xffff;
}

/* 0x11eae5: marks the point of the 320x168 view that shows (x, y) of the
 * landscape. Nothing calls it. */
void sub_11eae5(int x, int y)
{
    x -= dat_33706a.field_1b32 / 4;
    y -= dat_33706a.field_1b36 / 4;
    if (x > 0 && x < 320 && y > 0 && y < 168)
        dat_25b2f0[y * 320 + x] = 1;
}

/* 0x11eb40: one tick of a worm that tunnels along (inferred), level, uphill or
 * downhill by the aim, with entry n of the table at 0x16e1dc its
 * animation: whoever is just ahead is thrown back and hurt by field_70 of the
 * current worm, and at every whole frame from the seventh on it draws into the
 * landscape and the worm drops. The original orders a few loads differently,
 * takes other registers for some constants, and ends in a jump to the epilogue
 * in 0x11b566. */
void sub_11eb40(int worm, int n)
{
    const uint8_t *picture;
    int box_x, box_y, left, frame_row, slope, step_x, step_y, x, y, direction;
    int facing;

    box_y = -3;
    dat_33706a.field_1872++;
    facing = dat_33706a.field_04d8[worm].field_30;
    slope = 0;
    dat_33706a.field_1902 = 0;
    if (facing == 1) {
        picture = dat_201db0[690];
        left = -2;
        box_x = 6;
    } else {
        picture = dat_26edf0[690];
        left = -14;
        box_x = -6;
    }
    frame_row = (dat_33706a.field_04d8[worm].field_00 / 16
                 - dat_16e1dc[n].field_00) * 16 - 96;
    if (facing == 1) {
        step_x = 7;
        step_y = 9;
    } else {
        step_x = 5;
        step_y = 9;
    }
    if (facing == 1
        && dat_33706a.field_1896 <= -16) {
        dat_33706a.field_1902 = 0x400;
        slope = 2;
        frame_row += 80;
        box_y = 0;
        left += facing;
        step_x = 5;
        step_y = 10;
    }
    if (facing == 1
        && dat_33706a.field_1896 >= 16) {
        dat_33706a.field_1902 = -0x400;
        slope = -1;
        box_y = -8;
        frame_row += 160;
        left -= 3;
        step_x = 10;
        step_y = 13;
    }
    if (facing == -1
        && dat_33706a.field_1896 >= 16) {
        dat_33706a.field_1902 = -0x400;
        slope = -1;
        box_y = -8;
        frame_row += 160;
        left += 3;
        step_x = 2;
        step_y = 11;
    }
    if (facing == -1
        && dat_33706a.field_1896 <= -16) {
        dat_33706a.field_1902 = 0x400;
        slope = 2;
        frame_row += 80;
        left--;
        box_y = 0;
        step_x = 8;
        step_y = 11;
    }
    x = dat_33706a.field_04d8[worm].field_20 / 512;
    y = dat_33706a.field_04d8[worm].field_24 / 512;
    if (sub_12d870((x + box_x) << 9, (y + box_y) << 9, 0x600, 0x1400) != 0) {
        dat_33706a.field_04d8[dat_33706a.field_18be].field_38 = 1;
        dat_33706a.field_04d8[dat_33706a.field_18be].field_00 = 0;
        dat_33706a.field_04d8[dat_33706a.field_18be].field_1c -= 0x200;
        if (dat_33706a.field_04d8[dat_33706a.field_18be].field_18
            < WORM.field_18)
            direction = -1;
        else
            direction = 1;
        dat_33706a.field_04d8[dat_33706a.field_18be].field_10 =
            direction * 0x300;
        dat_33706a.field_04d8[dat_33706a.field_18be].field_30 = direction;
        dat_33706a.field_04d8[dat_33706a.field_18be].field_14 = -0x180;
        sub_11f494(dat_33706a.field_18be, WORM.field_70);
        sub_13b472(sub_128021(0, 2) + 3, sub_118357(worm), 255, worm);
    }
    if ((dat_16e1dc[n].field_00 + 6) * 16
        == dat_33706a.field_04d8[worm].field_00)
        sub_13b472(44, sub_118357(worm), 32, worm);
    if ((dat_16e1dc[n].field_00 + 6) * 16
            <= dat_33706a.field_04d8[worm].field_00
        && (dat_33706a.field_04d8[worm].field_00 & 15) == 0) {
        dat_33706a.field_18fe = 0x600;
        x = dat_33706a.field_04d8[worm].field_20 / 512 + left;
        y = dat_33706a.field_04d8[worm].field_24 / 512 - 11 + slope;
        sub_12f526(picture + frame_row, dat_2addb0, x, y, 16, 13, 320, 960);
        x += step_x;
        y += step_y;
        if (slope == 0)
            y += 4;
        if (sub_12a374(worm, x, y) == 0 || y > 382)
            dat_33706a.field_18da = 1;
    }
}

/* 0x11ef72: one tick of the animation of a worm, entry n of the table at
 * 0x16e1dc: runs what the weapons do while it plays, plays their sounds,
 * advances it, goes on to the next at its end (0x11d67a) and lets the weapon
 * act at its frame. Entry 0 stands for the one numbered by the weapon.
 * Returns the frame. Only the end differs: the original jumps to the epilogue
 * in 0x11b566. */
int sub_11ef72(int worm, int n)
{
    int frame;

    if (worm != dat_33706a.field_1876
        || (worm == dat_33706a.field_1876 && WORM.field_04 != 0))
        dat_33706a.field_1b12 = 50;
    if (dat_33706a.field_04d8[worm].field_48 == 16
        && dat_33706a.field_18da != 0
        && dat_33706a.field_04d8[worm].field_00 != 0)
        sub_11eb40(worm, n);
    if (dat_33706a.field_04d8[worm].field_48 == 20
        && dat_33706a.field_18da != 0)
        sub_11e490(worm, n);
    if (dat_33706a.field_19d2 != 0 && WORM.field_14 != 0)
        sub_11e6d6(worm);
    if (dat_33706a.field_04d8[worm].field_48 == 31
        && dat_33706a.field_18fa != 0)
        sub_11e77f(worm);
    if (dat_33706a.field_04d8[worm].field_04 == 13
        && (dat_16e1dc[n].field_00 + 28) * 16
               == dat_33706a.field_04d8[worm].field_00)
        sub_13b472(10, sub_118357(worm), 255, worm);
    if (dat_33706a.field_04d8[worm].field_04 == 25
        && (dat_16e1dc[n].field_00 + 6) * 16
               == dat_33706a.field_04d8[worm].field_00)
        sub_13b472(52, sub_118357(worm), 255, worm);
    if (dat_33706a.field_04d8[worm].field_04 == 15
        && (dat_16e1dc[n].field_00 + 5) * 16
               == dat_33706a.field_04d8[worm].field_00) {
        if (dat_33706a.field_1872 > 500) {
            if (sub_128021(0, 1) == 0)
                sub_13b472(28, sub_118357(worm), 255, worm);
            else
                sub_13b472(48, sub_118357(worm), 255, worm);
        } else if (dat_33706a.field_1872 > 150) {
            sub_13b472(34, sub_118357(worm), 255, worm);
        }
    }
    if (dat_33706a.field_04d8[worm].field_04 == 0) {
        dat_33706a.field_04d8[worm].field_00 +=
            dat_16e1dc[dat_33706a.field_04d8[worm].field_48].field_08;
        dat_33706a.field_04d8[worm].field_9c =
            dat_16e1dc[dat_33706a.field_04d8[worm].field_48].field_0c;
        dat_33706a.field_04d8[worm].field_a0 =
            dat_16e1dc[dat_33706a.field_04d8[worm].field_48].field_10;
    } else {
        dat_33706a.field_04d8[worm].field_00 += dat_16e1dc[n].field_08;
        dat_33706a.field_04d8[worm].field_9c = dat_16e1dc[n].field_0c;
        dat_33706a.field_04d8[worm].field_a0 = dat_16e1dc[n].field_10;
    }
    if (dat_16e1dc[n].field_08 > 0) {
        if (dat_33706a.field_04d8[worm].field_00 < dat_16e1dc[n].field_00 * 16)
            dat_33706a.field_04d8[worm].field_00 = dat_16e1dc[n].field_00 * 16;
        if (dat_33706a.field_04d8[worm].field_00 >= dat_16e1dc[n].field_04 * 16)
            n = sub_11d67a(worm);
    } else {
        if (dat_33706a.field_04d8[worm].field_00 < dat_16e1dc[n].field_04 * 16)
            dat_33706a.field_04d8[worm].field_00 = dat_16e1dc[n].field_00 * 16;
        if (dat_33706a.field_04d8[worm].field_00 - 4
            <= dat_16e1dc[n].field_04 * 16)
            n = sub_11d67a(worm);
    }
    frame = dat_33706a.field_04d8[worm].field_00 / 16;
    if (dat_16e1dc[n].field_14 * 16 <= dat_33706a.field_04d8[worm].field_00
        && dat_33706a.field_188a != 16)
        sub_11dddb(n);
    return frame;
}
