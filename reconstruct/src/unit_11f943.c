/* WRMS.EXE (Worms, Team17, 1995), code object, 0x11f943-0x1202d9. It continues
 * the translation unit of unit_1183b9.c: 0x11fc4a, 0x11fd16 and 0x1200d1 end in
 * jumps to the epilogue in 0x118413. */
#include <stdint.h>

#include "worms.h"

void sub_11f6a8(int worm);
int sub_11f2dd(int worm, int n);
int sub_11ef72(int worm, int n);

/* 0x11f943: when a turn's damage has been dealt, picks the remark about it by
 * the flags 0x11f7e4 and others left (inferred), says it in the current worm's
 * name or that of one of the worms noted, and calls 0x11825b. Some weapons and
 * field_1a1e rule some of the remarks out. */
void sub_11f943(void)
{
    int pick;

    if (dat_17222c > 0)
        sub_11f7e4();
    if (WORM.field_48 == 38 || WORM.field_48 == 36 || WORM.field_48 == 67
        || WORM.field_48 == 54 || WORM.field_48 == 47
        || WORM.field_48 == 39) {
        dat_33706a.field_1ace = 0;
        dat_33706a.field_1aaa = 0;
        dat_33706a.field_1aa2 = 0;
    }
    if (dat_33706a.field_1a1e != 0) {
        dat_33706a.field_1aa2 = 0;
        dat_33706a.field_1ac6 = 0;
        dat_33706a.field_1ad6 = 0;
        dat_33706a.field_1aaa = 0;
    }
    if (dat_33706a.field_1abe == 1) {
        sub_13b472(60, sub_118357(dat_33706a.field_1876), 255,
                   dat_33706a.field_1876);
        dat_33706a.field_1abe = -1;
    } else if (dat_33706a.field_1ab2 != 0 && dat_343658 == 0) {
        sub_13b472(15, sub_118357(dat_33706a.field_1876), 255,
                   dat_33706a.field_1876);
    } else if (dat_33706a.field_1ab6 != 0 && dat_33706a.field_1ab2 == 0) {
        if (sub_128021(0, 1) == 0)
            sub_13b472(2, sub_118357(dat_33706a.field_1876), 255,
                       dat_33706a.field_1876);
        else
            sub_13b472(19, sub_118357(dat_33706a.field_1876), 255,
                       dat_33706a.field_1876);
    } else if (dat_33706a.field_1aa2 != 0) {
        sub_13b472(54, sub_118357(dat_33706a.field_1876), 255,
                   dat_33706a.field_1876);
    } else if (dat_33706a.field_1aae != 0) {
        sub_13b472(38, sub_118357(dat_33706a.field_1876), 255,
                   dat_33706a.field_1876);
    } else if (dat_33706a.field_1aaa != 0) {
        sub_13b472(9, sub_118357(dat_33706a.field_1876), 255,
                   dat_33706a.field_1876);
    } else if (dat_33706a.field_1ad2 != 0) {
        sub_13b472(0, sub_118357(dat_33706a.field_1876), 255,
                   dat_33706a.field_1876);
    } else if (dat_33706a.field_1ac2 != 0) {
        sub_13b472(57, sub_118357(dat_33706a.field_1876), 255,
                   dat_33706a.field_1876);
    } else if (dat_33706a.field_1ad6 != 0) {
        sub_13b472(39, sub_118357(dat_33706a.field_1876), 255, dat_16f6f8);
    } else if (dat_33706a.field_1aca != 0) {
        sub_13b472(24, sub_118357(dat_33706a.field_1876), 255,
                   dat_33706a.field_1876);
    } else if (dat_33706a.field_1ace == 1) {
        sub_13b472(41, sub_118357(dat_33706a.field_1876), 255, dat_16f6f4);
    } else if (dat_33706a.field_1ac6 != 0) {
        pick = sub_128021(0, 2);
        if (pick == 0)
            sub_13b472(27, sub_118357(dat_33706a.field_1876), 255,
                       dat_16f6f0);
        if (pick == 1)
            sub_13b472(35, sub_118357(dat_33706a.field_1876), 255,
                       dat_16f6f0);
        if (pick == 2)
            sub_13b472(36, sub_118357(dat_33706a.field_1876), 255,
                       dat_16f6f0);
    }
    sub_11825b();
}

/* 0x11fc4a: deals out the damage the worms have taken: each one's energy drops
 * by it, to 0 at least, with what 0x11138d and 0x11129c do about that, and
 * field_6c starts the display of it. At the first call field_1b0e is set, which
 * makes later damage that takes a worm's energy finish it (0x11f494), and
 * before that the remark is made. The original loads the damage before
 * clearing field_60, shares the constants among other registers and ends in a
 * jump to the epilogue in 0x118413. */
void sub_11fc4a(void)
{
    int i, lost;

    sub_11f8c7();
    for (i = 0; i < 16; i++) {
        dat_33706a.field_04d8[i].field_60 = 0;
        if (dat_33706a.field_04d8[i].field_68 != 0) {
            if (dat_33706a.field_04d8[i].field_68
                >= dat_33706a.field_04d8[i].field_64) {
                lost = dat_33706a.field_04d8[i].field_64;
                dat_33706a.field_04d8[i].field_64 = 0;
                dat_33706a.field_1a1e = 1;
            } else {
                lost = dat_33706a.field_04d8[i].field_68;
                dat_33706a.field_04d8[i].field_64 -=
                    dat_33706a.field_04d8[i].field_68;
            }
            dat_33706a.field_04d8[i].field_68 = 0;
            sub_11138d(i);
            dat_33706a.field_04d8[i].field_6c = 0x9600;
            sub_11129c(i, lost);
            dat_33706a.field_1b12 = 50;
            dat_16f6a0[i / 4] = 1;
        }
    }
    if (dat_33706a.field_1b0e == 0)
        sub_11f943();
    dat_16f398 = 0;
    dat_33706a.field_1b0e = 1;
    dat_33706a.field_1a82 = 0;
}

/* 0x11fd16: one tick of all 16 worms: says goodbye to one that died, counts
 * down the damage display, starts the death of one without energy and a fall,
 * runs the animation of each that is doing something, moves it and chooses its
 * picture in the two sheets. The original reuses field_04 for the 0 it stores
 * when a worm dies, where ours reuses the value of an earlier test, and sums
 * the picture's offset in EBX. */
void sub_11fd16(void)
{
    int i, n, frame, row_column, dead;

    dead = dat_33706a.field_1a22;
    if (dat_33706a.field_1a62 != 0) {
        if (--dat_33706a.field_1a62 == 0) {
            sub_11825b();
            if (sub_128021(0, 1) == 0)
                sub_13b472(1, sub_118357(dead), 255, dead);
            else
                sub_13b472(47, sub_118357(dead), 255, dead);
        }
    }
    if (WORM.field_50 != 0) {
        if (WORM.field_2c > 0x4000)
            dat_33706a.field_190a = 5;
        if (WORM.field_2c < -0x4000)
            dat_33706a.field_190a = 10;
    } else {
        dat_33706a.field_190a = 0;
    }
    sub_11f765();
    for (i = 0; i < 16; i++) {
        if (dat_33706a.field_04d8[i].field_18 != 0
            && (dat_33706a.field_04d8[i].field_10 != 0
                || dat_33706a.field_04d8[i].field_04 != 0
                || dat_33706a.field_04d8[i].field_3c != 0
                || dat_33706a.field_04d8[i].field_38 != 0
                || dat_33706a.field_04d8[i].field_50 != 0
                || dat_33706a.field_04d8[i].field_14 != 0
                || dat_33706a.field_04d8[i].field_78 != 0
                || dat_33706a.field_04d8[i].field_00 != 0
                || dat_33706a.field_04d8[i].field_6c != 0)) {
            if (dat_33706a.field_04d8[i].field_78 != 0)
                dat_33706a.field_04d8[i].field_78--;
            if (dat_33706a.field_04d8[i].field_6c != 0
                && dat_33706a.field_04d8[i].field_28 == 0
                && dat_33706a.field_04d8[i].field_10 == 0
                && dat_33706a.field_04d8[i].field_38 == 0
                && dat_33706a.field_191e == 0
                && (dat_33706a.field_04d8[i].field_04 == 15
                    || dat_33706a.field_04d8[i].field_04 == 0)) {
                dat_33706a.field_1b12 = 50;
                dat_33706a.field_04d8[i].field_6c -= 0x170;
                if (dat_33706a.field_04d8[i].field_6c <= 0) {
                    dat_33706a.field_04d8[i].field_6c = 0;
                    dat_33706a.field_04d8[i].field_60 = 0;
                }
            }
            if (dat_33706a.field_04d8[i].field_64 == 0
                && dat_33706a.field_04d8[i].field_04 == 0
                && dat_33706a.field_04d8[i].field_10 == 0
                && dat_33706a.field_04d8[i].field_6c == 0
                && dat_33706a.field_1916 == 0) {
                dat_33706a.field_04d8[i].field_00 = 0;
                dat_33706a.field_04d8[i].field_04 = 10;
                dat_33706a.field_1916 = 128;
                sub_11a30c(dat_16419e, i, 50);
                dat_33706a.field_1a22 = i;
                dat_33706a.field_1a62 = 48;
            }
            if (dat_33706a.field_04d8[i].field_3c == 0
                && dat_33706a.field_04d8[i].field_14 > 0x300
                && dat_33706a.field_04d8[i].field_38 == 0
                && dat_33706a.field_04d8[i].field_04 == 0)
                dat_33706a.field_04d8[i].field_3c = 64;
            if (dat_33706a.field_04d8[i].field_3c != 0
                || dat_33706a.field_04d8[i].field_38 != 0) {
                frame = sub_11d980(i);
            } else {
                n = dat_33706a.field_04d8[i].field_04;
                if (n == 0 && dat_33706a.field_04d8[i].field_50 == 0) {
                    dat_33706a.field_04d8[i].field_00 = 0;
                    dat_33706a.field_04d8[i].field_20 =
                        dat_33706a.field_04d8[i].field_18;
                    dat_33706a.field_04d8[i].field_24 =
                        dat_33706a.field_04d8[i].field_1c;
                }
                if (dat_33706a.field_04d8[i].field_10 == 0
                    && dat_33706a.field_04d8[i].field_28 == 0 && n == 0)
                    n = sub_11da8d(i);
                if (n != 0)
                    frame = sub_11ef72(i, n);
                else
                    frame = sub_11f2dd(i, n);
                if (i == dat_33706a.field_1876) {
                    if (dat_33706a.field_19ca != 0
                        && dat_33706a.field_04d8[i].field_04 == 0
                        && dat_33706a.field_04d8[i].field_48 != 6) {
                        dat_33706a.field_04d8[i].field_9c = 0;
                        frame = 0;
                        dat_33706a.field_04d8[i].field_a0 = 0;
                    }
                    if (dat_342bd8[0x39] != 0 && dat_33706a.field_1872 != 0
                        && dat_33706a.field_18ce != 0
                        && dat_33706a.field_04d8[i].field_04 == 0
                        && (dat_33706a.field_04d8[i].field_48 == 4
                            || dat_33706a.field_04d8[i].field_48 == 36)) {
                        dat_33706a.field_04d8[i].field_9c = 0;
                        dat_33706a.field_04d8[i].field_a0 = -3;
                        frame = 500;
                    }
                }
            }
            sub_11f6a8(i);
            row_column = frame / 20 * (16 * 320) + frame % 20 * 16;
            dat_33706a.field_04d8[i].field_a4 =
                (dat_33706a.field_04d8[i].field_30 > 0 ? dat_201db0[0]
                                                       : dat_26edf0[0])
                + row_column;
            sub_12a1eb(i);
            dat_33706a.field_04d8[i].field_a8 = dat_201db0[0] + row_column;
        }
    }
}

/* 0x1200d1: draws what is shown over a worm: its name and its energy, from
 * pictures kept per worm in the sheet at 0x1c6a50, three to a row, and, while
 * field_6c runs, the damage rising above them. Only the end differs: the
 * original jumps to the epilogue in 0x118413. */
void sub_1200d1(int worm)
{
    int rise, width;

    if (dat_33706a.field_04d8[worm].field_6c != 0) {
        rise = 75 - dat_33706a.field_04d8[worm].field_6c / 512;
        if (rise > 40)
            rise = 40;
        sub_118076(dat_1c6a50 + 26 * 320 + 20 + worm / 3 * (12 * 320)
                       + worm % 3 * 100,
                   dat_33706a.field_04d8[worm].field_18 / 512
                       - ((3 - dat_33706a.field_04d8[worm].field_5c) * 5 / 2
                          + 7),
                   dat_33706a.field_04d8[worm].field_1c / 512 - rise - 14,
                   15, 6);
    }
    width = dat_33706a.field_04d8[worm].field_54 * 5;
    sub_118076(dat_1c6a50 + 20 * 320 + worm / 3 * (12 * 320)
                   + worm % 3 * 100,
               dat_33706a.field_04d8[worm].field_18 / 512
                   - width / 2,
               dat_33706a.field_04d8[worm].field_1c / 512 - 20, width, 6);
    sub_118076(dat_1c6a50 + 26 * 320 + worm / 3 * (12 * 320)
                   + worm % 3 * 100,
               dat_33706a.field_04d8[worm].field_18 / 512
                   - ((3 - dat_33706a.field_04d8[worm].field_58) * 5 / 2 + 7),
               dat_33706a.field_04d8[worm].field_1c / 512 - 14, 15, 6);
}
