/* WRMS.EXE (Worms, Team17, 1995), code object, 0x11bfa1-0x11ca4c. It
 * continues unit_1183b9.c's translation unit: 0x11bfa1 and 0x11c78b end in
 * jumps to the epilogue in 0x118413. */
#include <stdint.h>
#include <stdlib.h>

#include "worms.h"

/* "TIME'S UP!" */
extern char dat_16414c[];
extern int32_t dat_16f6d4, dat_171b7c, dat_1726d4;

extern void sub_134a2f(void);

/* 0x11bfa1: one tick of the current worm's turn under the player's hands: the
 * clock and the countdowns, the keys that move, aim, fire, jump (Enter) and
 * pass the view on (Alt with M, inferred). The original has three of the
 * constants it stores in EDX or EAX where ours takes another register, and ends
 * in a jump to the epilogue in 0x118413. */
void sub_11bfa1(void)
{
    int worm, sound, team, i;

    if ((dat_33706a.field_1872 == 0 && dat_33706a.field_1b12 == 0
         && dat_33706a.field_1a7e != 0)
        || (dat_33706a.field_18ce == 0 && dat_33706a.field_1b12 == 0))
        sub_119182();
    if (dat_33706a.field_1872 != 0 && dat_33706a.field_1872 <= 300
        && dat_33706a.field_1872 % 50 == 0 && dat_33706a.field_199e == 0)
        sub_13b472(30, sub_118357(dat_33706a.field_1876), 255,
                   dat_33706a.field_1876);
    worm = dat_33706a.field_1876;
    if (dat_33706a.field_04d8[worm].field_3c != 0)
        sub_11b1ae(worm);
    if (dat_33706a.field_1b46 != 0) {
        dat_33706a.field_18ce = 1;
        dat_33706a.field_1b16 = 0;
        dat_342bd8[0x39] = 0;
        dat_172208 = 1;
        if (--dat_33706a.field_1b46 == 0) {
            dat_33706a.field_18ce = 0;
            dat_33706a.field_1b16 = 1;
        }
    }
    if (dat_33706a.field_1b16 == 0) {
        dat_33706a.field_18c2 = 0;
        if (dat_33706a.field_1872 == 0 && dat_33706a.field_1b12 == 0
            && dat_33706a.field_1a7e == 0) {
            dat_33706a.field_199e = 1;
            dat_33706a.field_1b16 = 1;
            sub_11a30c(dat_16414c, 0, 50);
            dat_33706a.field_1a7e = 1;
            dat_33706a.field_1b12 = 50;
            dat_33706a.field_197a = 0;
            sub_13b472(45, sub_118357(dat_33706a.field_1876), 255,
                       dat_33706a.field_1876);
        }
        if (dat_1719c0 == 70)
            dat_33706a.field_1872 = 3549;
        sub_11b8a1();
        sub_11bafe();
        sub_11bd19();
        sub_11be4d();
        if (dat_33706a.field_193e == 1
            && dat_33706a.field_1208[dat_33706a.field_187a * 22
                                     + dat_33706a.field_197e] != 0)
            sub_134a2f();
        if (dat_342bd8[0x53] != 0 && dat_33706a.field_1b12 == 0)
            sub_11beed();
        if (dat_342bd8[0x39] == 0)
            dat_33706a.field_1a02 = 0;
        if (dat_342bd8[0x2e] != 0)
            sub_119612();
        if (dat_33706a.field_04d8[worm].field_48 == 38
            || dat_33706a.field_04d8[worm].field_48 == 22)
            dat_342bd8[0x39] = 0;
        if (dat_33706a.field_04d8[worm].field_04 == 15
            || (dat_33706a.field_04d8[worm].field_04 == 0
                && dat_33706a.field_04d8[worm].field_3c == 0)) {
            if (dat_33706a.field_18ce != 0 && dat_33706a.field_1872 > 150
                && dat_33706a.field_189e-- <= 0
                && dat_33706a.field_04d8[worm].field_3c == 0) {
                dat_33706a.field_04d8[worm].field_00 = 0;
                dat_33706a.field_04d8[worm].field_04 = 15;
                dat_33706a.field_189e = 500;
            }
            if (dat_342bd8[0x39] != 0 && dat_33706a.field_1a86 != 0)
                sub_11969a();
            if (dat_342bd8[0x39] != 0)
                sub_1182c7();
            if (dat_342bd8[0x39] != 0
                && dat_33706a.field_04d8[worm].field_30 != 0
                && dat_33706a.field_18ce != 0
                && (dat_33706a.field_1208[worm / 4 * 22 + dat_33706a.field_197e]
                        != 0
                    || dat_33706a.field_04d8[worm].field_48 == 52
                    || dat_33706a.field_1a9a != 0)
                && dat_33706a.field_197a == 0 && dat_33706a.field_1872 > 2
                && dat_33706a.field_191a == 0 && dat_33706a.field_191e == 0
                && abs(dat_33706a.field_04d8[worm].field_14) < 256) {
                WORM.field_78 = 1;
                dat_33706a.field_1a02 = 1;
                dat_33706a.field_199e = 1;
                if (dat_33706a.field_04d8[worm].field_48 == 43) {
                    if (dat_33706a.field_192a != 0) {
                        dat_33706a.field_18c2 = 1;
                        dat_33706a.field_1b12 = 50;
                        dat_33706a.field_188a += 2;
                    } else {
                        dat_33706a.field_199e = 0;
                    }
                } else {
                    dat_33706a.field_18c2 = 1;
                    dat_33706a.field_1b12 = 50;
                    if (dat_33706a.field_188a == 16
                        && (dat_33706a.field_04d8[worm].field_48 == 0
                            || dat_33706a.field_04d8[worm].field_48 == 43
                            || dat_33706a.field_04d8[worm].field_48 == 4
                            || dat_33706a.field_04d8[worm].field_48 == 36
                            || dat_33706a.field_04d8[worm].field_48 == 67
                            || dat_33706a.field_04d8[worm].field_48 == 54)) {
                        /* One of three sounds; no other value comes back. */
                        switch (sub_128021(0, 2)) {
                        case 0:
                            sound = 51;
                            break;
                        case 1:
                            sound = 22;
                            break;
                        case 2:
                            sound = 58;
                            break;
                        }
                        sub_13b472(sound, sub_118357(dat_33706a.field_1876), 255,
                                   dat_33706a.field_1876);
                    }
                    dat_33706a.field_188a += 2;
                    if (dat_33706a.field_04d8[worm].field_48 == 6
                        || dat_33706a.field_04d8[worm].field_48 == 34
                        || dat_33706a.field_04d8[worm].field_48 == 25
                        || dat_33706a.field_04d8[worm].field_48 == 31
                        || dat_33706a.field_04d8[worm].field_48 == 51
                        || dat_33706a.field_04d8[worm].field_48 == 47
                        || dat_33706a.field_04d8[worm].field_48 == 52
                        || dat_33706a.field_04d8[worm].field_48 == 16
                        || dat_33706a.field_04d8[worm].field_48 == 20
                        || dat_33706a.field_04d8[worm].field_48 == 56
                        || dat_33706a.field_04d8[worm].field_48 == 62
                        || dat_33706a.field_04d8[worm].field_48 == 39) {
                        dat_33706a.field_188a = 17;
                        dat_342bd8[0x39] = 0;
                    }
                }
            }
            if (dat_33706a.field_193e != 0) {
                dat_33706a.field_188a = 16;
                dat_342bd8[0x39] = 0;
                dat_33706a.field_199e = 0;
            } else if ((dat_33706a.field_19da == 0 && dat_33706a.field_188a != 16
                        && dat_342bd8[0x39] == 0)
                       || dat_33706a.field_188a > 150) {
                sub_11994a();
                dat_342bd8[0x1c] = 0;
            }
            if (dat_33706a.field_18ce != 0
                && (dat_33706a.field_1b4a == 0 || dat_33706a.field_1b46 == 0)) {
                sub_11b6b2();
                if (dat_33706a.field_1a9e == 0 && dat_33706a.field_188a == 16)
                    sub_11aa26();
            }
            dat_33706a.field_04d8[worm].field_28 = 0;
            dat_33706a.field_04d8[worm].field_50 = 0;
            if (dat_342bd8[0x4b] != 0 || dat_342bd8[0x4d] != 0)
                dat_33706a.field_19fa = 1;
            if (dat_33706a.field_04d8[worm].field_14 <= 0x200
                && dat_33706a.field_04d8[worm].field_14 >= 0
                && dat_33706a.field_18ce != 0 && dat_33706a.field_1872 != 0
                && dat_33706a.field_1a02 == 0 && dat_33706a.field_191a == 0
                && dat_33706a.field_191e == 0 && dat_33706a.field_18de == 0) {
                if (dat_342bd8[0x4b] != 0
                    && dat_33706a.field_04d8[worm].field_3c == 0)
                    sub_11b566(worm, -1);
                if (dat_342bd8[0x4d] != 0
                    && dat_33706a.field_04d8[worm].field_3c == 0)
                    sub_11b566(worm, 1);
                if (dat_342bd8[0x1c] != 0
                    && dat_33706a.field_04d8[worm].field_14 == 0
                    && dat_33706a.field_04d8[worm].field_3c == 0
                    && dat_33706a.field_04d8[worm].field_38 == 0
                    && sub_12a374(worm,
                                  dat_33706a.field_04d8[worm].field_18 / 512,
                                  dat_33706a.field_04d8[worm].field_1c / 512 + 1)
                           != 0
                    && dat_342bd8[0x39] == 0) {
                    dat_33706a.field_19fe = 0;
                    dat_33706a.field_18c2 = 1;
                    dat_33706a.field_04d8[worm].field_3c = 0x92;
                    dat_33706a.field_04d8[worm].field_28 = 0;
                    sub_1182c7();
                }
                dat_33706a.field_1864 = 0xffff;
            }
            if (dat_171b7c != 0 && dat_33706a.field_1b4a == 0
                && dat_342bd8[0x38] != 0 && dat_342bd8[0x32] != 0
                && dat_16f6d4 == 0 && dat_1726d4 == 0) {
                team = dat_33706a.field_187a;
                i = 0;
                do {
                    sub_118bed();
                    WORM.field_84 = 0;
                } while (team != dat_33706a.field_187a && i++ < 16);
                dat_33706a.field_18c2 = 0;
                sub_119612();
                dat_16f6d4 = 25;
            }
        }
        if (dat_33706a.field_18c2 != 0) {
            if (dat_33706a.field_1b46 != 0)
                dat_172250 = 25;
            dat_33706a.field_1b4a = 1;
            dat_33706a.field_04d8[worm].field_84 = 1;
            dat_33706a.field_189e = 500;
            if (dat_33706a.field_04d8[worm].field_04 == 15) {
                dat_33706a.field_04d8[worm].field_04 = 0;
                dat_33706a.field_04d8[worm].field_00 = 0;
            }
        }
        if (dat_16f6d4 != 0)
            dat_16f6d4--;
    } else {
        WORM.field_50 = 0;
    }
}

/* 0x11c78b: a worm that was thrown (field_38 set, moving sideways) hits
 * another whose cell is its own, two to a side or four up in the cell map: if
 * that one is at rest it is sent flying at the same speed, with a sound.
 * Returns whether it met one. Only the end differs: the original jumps into
 * 0x118413's, which drops the frame itself. */
int sub_11c78b(int worm)
{
    uint16_t (*row)[480];
    int column, found, other, hit;

    hit = 0;
    if (dat_33706a.field_18fa == 0 && dat_33706a.field_04d8[worm].field_38 != 0
        && dat_33706a.field_04d8[worm].field_10 != 0) {
        dat_33706a.field_1864 = (1 << worm) ^ 0xffff;
        row = &dat_196350[dat_33706a.field_04d8[worm].field_1c / 512 / 2];
        column = dat_33706a.field_04d8[worm].field_18 / 512 / 2;
        found = (row[0][column] & dat_33706a.field_1864) | (row[0][column - 2] & dat_33706a.field_1864)
                | (row[-4][column] & dat_33706a.field_1864) | (row[0][column + 2] & dat_33706a.field_1864);
        if (found != 0) {
            other = 0;
            while ((found & 1) == 0) {
                if (other++ >= 16)
                    break;
                found >>= 1;
            }
            hit = 1;
            if (dat_33706a.field_04d8[other].field_10 == 0
                && dat_33706a.field_04d8[other].field_14 == 0
                && dat_33706a.field_04d8[other].field_04 == 0) {
                dat_33706a.field_04d8[other].field_10 =
                    dat_33706a.field_04d8[worm].field_10;
                dat_33706a.field_04d8[other].field_14 = 0;
                dat_33706a.field_04d8[other].field_38 = 1;
                dat_33706a.field_04d8[other].field_3c = 0;
                if (dat_33706a.field_04d8[worm].field_10 > 0)
                    dat_33706a.field_04d8[other].field_30 = 1;
                else
                    dat_33706a.field_04d8[other].field_30 = -1;
                dat_33706a.field_04d8[other].field_34 =
                    dat_33706a.field_04d8[other].field_30;
                sub_13b472(sub_128021(0, 2) + 6, sub_118357(worm), 255, worm);
            }
        }
    }
    return hit;
}

/* 0x11c928 */
void sub_11c928(int worm)
{
    dat_33706a.field_04d8[worm].field_40 = 0;
    dat_33706a.field_04d8[worm].field_00 = 0;
    dat_33706a.field_04d8[worm].field_78 = 1;
    dat_33706a.field_04d8[worm].field_04 = 0;
    dat_33706a.field_04d8[worm].field_3c = 0;
    dat_33706a.field_04d8[worm].field_10 = 0;
}

/* 0x11c95e */
void sub_11c95e(int worm)
{
    dat_33706a.field_04d8[worm].field_04 = 30;
    dat_33706a.field_04d8[worm].field_00 = 0;
    dat_33706a.field_04d8[worm].field_10 = 0;
}

/* 0x11c982 */
void sub_11c982(int worm)
{
    dat_33706a.field_04d8[worm].field_38 = 0;
    dat_33706a.field_04d8[worm].field_10 = 0;
    dat_33706a.field_04d8[worm].field_14 = 0;
    dat_33706a.field_04d8[worm].field_2c = 0;
    dat_33706a.field_04d8[worm].field_04 = 12;
    dat_33706a.field_04d8[worm].field_00 = 0;
}

/* 0x11c9b8 */
void sub_11c9b8(int worm)
{
    dat_33706a.field_04d8[worm].field_10 = 0;
    dat_33706a.field_04d8[worm].field_14 = 0;
    dat_33706a.field_04d8[worm].field_3c = 0;
    dat_33706a.field_04d8[worm].field_04 = 14;
    dat_33706a.field_04d8[worm].field_00 = 0;
    sub_13b472(25, sub_118357(worm), 255, worm);
}

/* 0x11ca06 */
void sub_11ca06(int worm)
{
    dat_33706a.field_04d8[worm].field_10 = 0;
    dat_33706a.field_04d8[worm].field_14 = 0;
    dat_33706a.field_04d8[worm].field_38 = 0;
    dat_33706a.field_04d8[worm].field_04 = 13;
    dat_33706a.field_04d8[worm].field_00 = 0;
    sub_13b472(20, sub_118357(worm), 255, worm);
}
