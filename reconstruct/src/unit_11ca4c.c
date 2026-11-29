/* WRMS.EXE (Worms, Team17, 1995), code object, 0x11ca4c-0x11da8d. It
 * continues the translation unit of unit_11bfa1.c: 0x11cfe9, 0x11d67a and
 * 0x11d980 end in jumps to the epilogue in 0x118413. */
#include <stdint.h>
#include <stdlib.h>

#include "worms.h"

extern int32_t dat_171b80, dat_171b8c;

extern void sub_11e41c(int worm);
extern void sub_11f494(int worm, int damage);
/* One step of a flight from (old_x, old_y) towards (*x, *y), inferred: both
 * move *x and *y and return whether something was hit. */
extern int sub_12a406(int worm, int *x, int *y, int old_x, int old_y,
                      int *out1, int *out0);
extern int sub_12b02a(int *x, int *y, int old_x, int old_y, int *out1,
                      int *out0);
extern void sub_12b335(int x, int y, int arg2, int arg3, int arg4);
extern void sub_12f526(const uint8_t *src, uint8_t *dst, int x, int y,
                       int width, int height, int src_pitch, int dst_pitch);
extern void sub_130edd(int x, int y, int worm);

/* 0x11ca4c: what a flying worm at (x, y) in pixels does about the landscape:
 * it grunts when it starts up against a ceiling, bounces off a wall, and with
 * `landed` set comes down, leaving its body drawn into the landscape if it was
 * thrown and is slow. It then stops or slows the slides. The abs() around a
 * comparison is the original's. The original allocates the landscape tests'
 * registers differently and is 3 bytes longer. */
void sub_11ca4c(int worm, int landed, int x, int y)
{
    int bounced, column;

    sub_11c78b(worm);
    bounced = 0;
    dat_33706a.field_1864 = 0;
    if (SOLID(x, y - 8) && dat_33706a.field_04d8[worm].field_14 < 0) {
        if (dat_33706a.field_19de == 0)
            dat_33706a.field_04d8[worm].field_14 =
                -dat_33706a.field_04d8[worm].field_14;
        if (abs(dat_33706a.field_04d8[worm].field_14 > 64))
            sub_13b472(sub_128021(0, 2) + 3, sub_118357(worm), 255, worm);
    }
    if ((SOLID(x - 3, y - 4)
         && dat_33706a.field_04d8[worm].field_10 < 0)
        || (SOLID(x + 4, y - 4)
            && dat_33706a.field_04d8[worm].field_10 > 0)) {
        bounced = 1;
        dat_33706a.field_04d8[worm].field_10 =
            dat_33706a.field_04d8[worm].field_10 * -60 / 100;
        dat_33706a.field_04d8[worm].field_18 =
            (dat_33706a.field_04d8[worm].field_18 & 0x1ff) | (x << 9);
        if (dat_33706a.field_04d8[worm].field_38 != 0) {
            dat_33706a.field_04d8[worm].field_30 =
                -dat_33706a.field_04d8[worm].field_30;
            dat_33706a.field_04d8[worm].field_34 =
                dat_33706a.field_04d8[worm].field_30;
        }
    }
    if (landed != 0) {
        bounced = 1;
        if (dat_33706a.field_04d8[worm].field_3c != 0
            && dat_33706a.field_04d8[worm].field_14 > 0x600)
            sub_11c9b8(worm);
        if (dat_33706a.field_04d8[worm].field_38 != 0) {
            if (dat_33706a.field_04d8[worm].field_30 > 0)
                column = dat_33706a.field_04d8[worm].field_20 / 512 - 13
                         - dat_33706a.field_04d8[worm].field_9c;
            else
                column = dat_33706a.field_04d8[worm].field_9c
                         + (dat_33706a.field_04d8[worm].field_20 / 512 - 3);
            sub_12f526(dat_33706a.field_04d8[worm].field_a4, dat_2addb0, column,
                       dat_33706a.field_04d8[worm].field_a0
                           + (dat_33706a.field_04d8[worm].field_24 / 512 - 12),
                       16, 16, 320, 960);
            if (abs(dat_33706a.field_04d8[worm].field_10) < 256
                && dat_33706a.field_04d8[worm].field_14 > 0x700) {
                sub_11ca06(worm);
            } else {
                if (dat_33706a.field_04d8[worm].field_14 > 0x200)
                    sub_13b472(sub_128021(0, 2) + 3, sub_118357(worm), 255,
                               worm);
                if (dat_16ddb3 != 0)
                    dat_33706a.field_04d8[worm].field_44 = 1;
            }
        }
        if (dat_33706a.field_04d8[worm].field_04 == 29)
            sub_11c95e(worm);
        dat_33706a.field_04d8[worm].field_14 = 0;
        dat_33706a.field_04d8[worm].field_1c =
            (dat_33706a.field_04d8[worm].field_1c & 0x1ff) | (y << 9);
    }
    if (dat_33706a.field_04d8[worm].field_3c != 0) {
        if (dat_33706a.field_04d8[worm].field_10 == 0
            || dat_33706a.field_04d8[worm].field_14 == 0)
            dat_33706a.field_19fe++;
        if ((abs(dat_33706a.field_04d8[worm].field_10) < 0x380
             && dat_33706a.field_04d8[worm].field_14 == 0)
            || dat_33706a.field_19fe > 4)
            sub_11c928(worm);
    }
    if (dat_33706a.field_04d8[worm].field_38 != 0) {
        if ((SOLID(x, y) || SOLID(x, y + 1) || bounced != 0)
            && abs(dat_33706a.field_04d8[worm].field_10) < 102
            && abs(dat_33706a.field_04d8[worm].field_14) < 102)
            sub_11c982(worm);
    }
    if (dat_33706a.field_04d8[worm].field_14 == 0)
        dat_33706a.field_04d8[worm].field_10 =
            dat_33706a.field_04d8[worm].field_10 * dat_33706a.field_1956 / 256;
}

/* 0x11cfe9: one tick of the worms' movement. One worm a tick, in turn, falls
 * if nothing is under it, and the current one if it is at rest. Then every worm
 * that is moving moves: it is lifted out of the landscape, falls, flies by
 * 0x12a406 or 0x12b02a, and is taken out if it has left the landscape. Ours
 * keeps the cell half of the test after the mask is cleared, a 0, in a 4 bytes
 * larger frame, loads the operands of two tests in the other order, and ends in
 * an epilogue of its own where the original jumps to 0x118413's. */
void sub_11cfe9(void)
{
    int worm, x, y, old_x, old_y, hit, out1, out0;

    dat_33706a.field_1864 = 0;
    dat_33706a.field_19f2++;
    dat_33706a.field_19f2 &= 15;
    worm = dat_33706a.field_19f2;
    if (worm != dat_33706a.field_1876
        && dat_33706a.field_04d8[worm].field_18 != 0
        && dat_33706a.field_04d8[worm].field_38 == 0
        && !SOLID(dat_33706a.field_04d8[dat_33706a.field_19f2].field_18 / 512,
                  dat_33706a.field_04d8[dat_33706a.field_19f2].field_1c
                      / 512)) {
        dat_33706a.field_04d8[dat_33706a.field_19f2].field_14 += 0x200;
    } else if (worm == dat_33706a.field_1876 && WORM.field_18 != 0
               && WORM.field_38 == 0 && WORM.field_14 == 0
               && WORM.field_50 == 0 && WORM.field_3c == 0
               && !SOLID(
                   dat_33706a.field_04d8[dat_33706a.field_19f2].field_18 / 512,
                   dat_33706a.field_04d8[dat_33706a.field_19f2].field_1c
                       / 512)) {
        dat_33706a.field_04d8[dat_33706a.field_19f2].field_14 += 0x80;
    }
    for (worm = 0; worm < 16; worm++) {
        if (dat_33706a.field_04d8[worm].field_18 != 0
            && (dat_33706a.field_04d8[worm].field_10 != 0
                || dat_33706a.field_04d8[worm].field_14 != 0
                || dat_33706a.field_04d8[worm].field_28 != 0
                || dat_33706a.field_04d8[worm].field_04 != 0
                || dat_33706a.field_04d8[worm].field_40 != 0
                || dat_33706a.field_04d8[worm].field_38 != 0)) {
            if (dat_33706a.field_04d8[worm].field_28 != 0
                || dat_33706a.field_04d8[worm].field_10 != 0
                || dat_33706a.field_04d8[worm].field_38 != 0
                || dat_33706a.field_04d8[worm].field_04 != 0)
                dat_33706a.field_04d8[worm].field_60 = 1;
            dat_33706a.field_04d8[worm].field_18 +=
                dat_33706a.field_04d8[worm].field_28;
            dat_33706a.field_04d8[worm].field_28 = 0;
            if (worm == dat_33706a.field_1876 && dat_33706a.field_18da != 0
                && dat_33706a.field_04d8[worm].field_48 == 20
                && !SOLID(dat_33706a.field_04d8[worm].field_18 / 512,
                          dat_33706a.field_04d8[worm].field_1c / 512 + 5)) {
                if (dat_33706a.field_1a76++ % 3 == 0)
                    sub_11e41c(worm);
                dat_33706a.field_04d8[worm].field_1c += 0x400;
            }
            if (worm != dat_33706a.field_1876
                || (dat_33706a.field_18da == 0 && dat_33706a.field_191e == 0
                    && dat_33706a.field_04d8[worm].field_04 != 24
                    && dat_33706a.field_18fa == 0)) {
                x = dat_33706a.field_04d8[worm].field_18 / 512;
                y = dat_33706a.field_04d8[worm].field_1c / 512;
                if (y > 8) {
                    while (dat_2addb0[y * 960 + x] != 128) {
                        y--;
                        dat_33706a.field_04d8[worm].field_1c = y << 9;
                        dat_33706a.field_04d8[worm].field_14 = 0;
                    }
                }
                dat_33706a.field_04d8[worm].field_18 +=
                    dat_33706a.field_04d8[worm].field_10;
                dat_33706a.field_04d8[worm].field_1c +=
                    dat_33706a.field_04d8[worm].field_14;
                dat_33706a.field_1864 = 0;
                old_x = x;
                old_y = y;
                if (!SOLID(x, y + 1) || y < 8)
                    dat_33706a.field_04d8[worm].field_14 +=
                        dat_33706a.field_1952;
                x = dat_33706a.field_04d8[worm].field_18 / 512;
                y = dat_33706a.field_04d8[worm].field_1c / 512;
                if (dat_33706a.field_18fa == 0) {
                    if (worm == dat_33706a.field_1876
                        && dat_33706a.field_04d8[worm].field_3c != 0
                        && dat_33706a.field_04d8[worm].field_14 < 0)
                        hit = sub_12b02a(&x, &y, old_x, old_y, &out1, &out0);
                    else
                        hit = sub_12a406(worm, &x, &y, old_x, old_y, &out1,
                                         &out0);
                    dat_33706a.field_1864 = 0;
                } else {
                    hit = sub_12b02a(&x, &y, old_x, old_y, &out1, &out0);
                }
                if (y > 8
                    && (worm != dat_33706a.field_1876
                        || dat_33706a.field_19d2 == 0
                        || dat_33706a.field_04d8[worm].field_14 >= 0))
                    sub_11ca4c(worm, hit, x, y);
                if (dat_33706a.field_04d8[worm].field_3c > 65) {
                    dat_33706a.field_04d8[worm].field_1c = y << 9;
                    dat_33706a.field_04d8[worm].field_14 = 0;
                }
                if (dat_33706a.field_04d8[worm].field_14 > 0x800) {
                    if (worm == dat_33706a.field_1876
                        && dat_33706a.field_1a6a == 0) {
                        dat_33706a.field_18ce = 0;
                        if (dat_171b8c != 0 && dat_33706a.field_1b3e == 0) {
                            dat_33706a.field_1b3e = 1;
                            sub_11f494(worm,
                                       dat_33706a.field_04d8[worm].field_14
                                               / 512
                                           + sub_128021(-1, 2));
                        }
                    }
                    dat_33706a.field_04d8[worm].field_38 = 1;
                    dat_33706a.field_04d8[worm].field_3c = 0;
                }
                if (worm == dat_33706a.field_1876 && hit != 0)
                    dat_33706a.field_1a6a = 0;
                if (dat_33706a.field_04d8[worm].field_18 < 0
                    || dat_33706a.field_04d8[worm].field_18 > 960 * 512
                    || y > 382) {
                    dat_16f6bc++;
                    sub_11849f(worm);
                }
            }
        }
    }
}

/* 0x11d67a: puts a worm's picture back when a move ends, and returns a number
 * the cases leave in one local. With field_04 at 10 the worm is first drawn
 * out and its position cleared. With dat_171b80 set, a weapon whose picture
 * was in its last stage starts field_1b46. Only the end differs: the original
 * jumps to the epilogue in 0x118413. */
int sub_11d67a(int worm)
{
    int n, old, found;

    if (dat_33706a.field_04d8[worm].field_04 == 10) {
        if (dat_33706a.field_04d8[worm].field_30 > 0)
            n = -8;
        else
            n = 2;
        sub_12b335(dat_33706a.field_04d8[worm].field_18 - ((n + 12) << 9),
                   dat_33706a.field_04d8[worm].field_1c - 0x3000, 25, 30, 10);
        if ((uint32_t)dat_33706a.field_04d8[worm].field_18 < 960 * 512
            && dat_33706a.field_04d8[worm].field_1c < 382 * 512)
            sub_130edd(dat_33706a.field_04d8[worm].field_18,
                       dat_33706a.field_04d8[worm].field_1c, worm);
        dat_33706a.field_04d8[worm].field_18 = 0;
    }
    dat_33706a.field_04d8[worm].field_78 = 2;
    if (dat_33706a.field_18da != 0
        && (dat_33706a.field_04d8[worm].field_48 == 16
            || dat_33706a.field_04d8[worm].field_48 == 20)) {
        if (dat_33706a.field_1a66 != 0)
            dat_33706a.field_18da = 1;
        else
            dat_33706a.field_18da--;
        n = dat_33706a.field_04d8[worm].field_04;
        dat_33706a.field_04d8[worm].field_00 = (dat_16e1dc[n].field_00 + 6)
                                               << 4;
        dat_33706a.field_04d8[worm].field_1c += dat_33706a.field_1902;
        if (dat_33706a.field_04d8[worm].field_30 == 1)
            dat_33706a.field_04d8[worm].field_18 += dat_33706a.field_18fe;
        else
            dat_33706a.field_04d8[worm].field_18 -= dat_33706a.field_18fe;
        dat_33706a.field_04d8[worm].field_20 =
            dat_33706a.field_04d8[worm].field_18;
        dat_33706a.field_04d8[worm].field_24 =
            dat_33706a.field_04d8[worm].field_1c;
    } else if (dat_33706a.field_04d8[worm].field_04 >= 25
               && dat_33706a.field_04d8[worm].field_04 <= 29) {
        if (dat_33706a.field_04d8[worm].field_14 < -102)
            n = 27;
        if (abs(dat_33706a.field_04d8[worm].field_14) <= 102)
            n = 28;
        if (dat_33706a.field_04d8[worm].field_14 > 102)
            n = 29;
        dat_33706a.field_04d8[worm].field_04 = n;
        dat_33706a.field_04d8[worm].field_00 = dat_16e1dc[n].field_00 << 4;
    } else {
        old = dat_33706a.field_04d8[worm].field_04;
        dat_33706a.field_04d8[worm].field_04 = 0;
        n = dat_33706a.field_04d8[worm].field_48;
        dat_33706a.field_04d8[worm].field_9c = dat_16e1dc[n].field_0c;
        dat_33706a.field_04d8[worm].field_a0 = dat_16e1dc[n].field_10;
        dat_33706a.field_04d8[worm].field_00 = dat_16e1dc[n].field_00 << 4;
        if (dat_171b80 != 0) {
            found = 0;
            switch ((unsigned)n) {
            case 0:
                if (old >= 1 && old <= 3)
                    found = 1;
                break;
            case 43:
                if (old >= 44 && old <= 46)
                    found = 1;
                break;
            case 4:
                if (old == 5)
                    found = 1;
                break;
            case 36:
                if (old == 37)
                    found = 1;
                break;
            case 54:
                if (old == 55)
                    found = 1;
                break;
            case 67:
                if (old == 68)
                    found = 1;
                break;
            case 25:
                if (old == 30)
                    found = 1;
                break;
            case 34:
                if (old == 35)
                    found = 1;
                break;
            case 39:
                if (old >= 40 && old <= 42)
                    found = 1;
                break;
            }
            if (found != 0) {
                dat_33706a.field_1b12 = 50;
                dat_33706a.field_1b46 = dat_171b80 * 50;
            }
        }
    }
    return n;
}

/* 0x11d980: the sprite of a worm in flight, and its offset from the worm in
 * field_9c and field_a0: rolling if it was thrown, somersaulting after a jump
 * otherwise (the pictures' meaning inferred). Only the end differs: the
 * original jumps to the epilogue in 0x118413. */
int sub_11d980(int worm)
{
    int frame;

    dat_33706a.field_1b12 = 50;
    if (dat_33706a.field_04d8[worm].field_38 != 0) {
        dat_33706a.field_04d8[worm].field_3c = 0;
        if (dat_33706a.field_04d8[worm].field_44 != 0) {
            dat_33706a.field_04d8[worm].field_00 =
                (dat_33706a.field_04d8[worm].field_00 + 2) & 63;
            frame = dat_33706a.field_04d8[worm].field_00 / 16 + 311;
            dat_33706a.field_04d8[worm].field_9c = -4;
            dat_33706a.field_04d8[worm].field_a0 = -2;
        } else {
            dat_33706a.field_04d8[worm].field_00 =
                (dat_33706a.field_04d8[worm].field_00 + 4) & 127;
            frame = dat_33706a.field_04d8[worm].field_00 / 16 + 303;
            dat_33706a.field_04d8[worm].field_9c = -4;
            dat_33706a.field_04d8[worm].field_a0 = -2;
        }
    } else {
        dat_33706a.field_04d8[worm].field_3c -= 4;
        if (dat_33706a.field_04d8[worm].field_3c <= 1)
            dat_33706a.field_04d8[worm].field_3c += 64;
        frame = 9 - (dat_33706a.field_04d8[worm].field_3c - 1) / 16 + 530;
        dat_33706a.field_04d8[worm].field_9c = -3;
        dat_33706a.field_04d8[worm].field_a0 = 0;
    }
    return frame;
}
