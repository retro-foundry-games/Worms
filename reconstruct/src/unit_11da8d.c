/* WRMS.EXE (Worms, Team17, 1995), code object, 0x11da8d-0x11e77f. It
 * continues the translation unit of unit_11ca4c.c: 0x11da8d, 0x11dddb and
 * 0x11e6d6 end in jumps to the epilogue in 0x118413, and 0x11e490 in a jump to
 * the one in 0x11b566. */
#include <stdint.h>
#include <stdlib.h>

#include "worms.h"

/* Where in the sheets the pictures 0x11dbf1 chose start. */
extern uint8_t *dat_16f6d8;
extern int32_t dat_16f6dc, dat_16f6e0, dat_16f6e4, dat_16f6e8;

/* 0x11da8d: returns what it puts in field_08, or 0 for a weapon without. The
 * original keeps the weapon in EDX and the value in EAX from the start. */
int sub_11da8d(int worm)
{
    int sprite;

    sprite = 0;
    switch ((unsigned)dat_33706a.field_04d8[worm].field_48) {
    case 0:
        if (dat_33706a.field_1896 > 16)
            sprite = 3;
        else if (dat_33706a.field_1896 < -16)
            sprite = 2;
        else
            sprite = 1;
        break;
    case 43:
        if (dat_33706a.field_1896 > 16)
            sprite = 46;
        else if (dat_33706a.field_1896 < -16)
            sprite = 45;
        else
            sprite = 44;
        break;
    case 6:
        if (dat_33706a.field_1896 > 16)
            sprite = 9;
        else if (dat_33706a.field_1896 < -16)
            sprite = 8;
        else
            sprite = 7;
        break;
    case 39:
        if (dat_33706a.field_1896 > 16)
            sprite = 42;
        else if (dat_33706a.field_1896 < -16)
            sprite = 41;
        else
            sprite = 40;
        break;
    case 47:
        if (dat_33706a.field_1896 > 16)
            sprite = 50;
        else if (dat_33706a.field_1896 < -16)
            sprite = 49;
        else
            sprite = 48;
        break;
    case 16:
        sprite = 17;
        if (dat_33706a.field_18fe != 0) {
            if (dat_33706a.field_1896 > 16)
                sprite = 19;
            else if (dat_33706a.field_1896 < -16)
                sprite = 18;
        }
        break;
    default:
        return sprite;
    }
    dat_33706a.field_04d8[worm].field_08 = sprite;
    return sprite;
}

/* 0x11dbf1: fills in entry n of the table at 0x16e1dc, and the offsets at
 * 0x16f6dc, for an aim in the direction of (dx, dy): sideways, up, down or
 * diagonal, in the mirrored sheet for a negative dx. The original keeps a
 * second copy of n on the stack, shares other ends of the branches and holds
 * the offsets in other registers. */
void sub_11dbf1(int n, int dx, int dy)
{
    int picture, offset_x, offset_y, part;

    if (dx != 0 && dy == 0) {
        picture = 0x37e;
        if (dx > 0)
            offset_x = -7;
        else
            offset_x = -11;
        part = 32;
        offset_y = 0;
        dat_16f6dc = 0;
        dat_16f6e0 = -2;
        dat_16f6e4 = 0;
        dat_16f6e8 = 0;
    } else if (dx == 0 && dy != 0) {
        if (dy > 0) {
            picture = 0x380;
            if (WORM.field_30 == -1)
                offset_x = 2;
            else
                offset_x = 0;
            offset_y = -9;
            part = 64;
            dat_16f6dc = -5;
            dat_16f6e0 = -2;
            dat_16f6e4 = -14;
            dat_16f6e8 = 6;
        } else {
            picture = 0x37c;
            offset_x = 3;
            offset_y = 10;
            part = 0;
            dat_16f6dc = -4;
            dat_16f6e0 = -2;
            dat_16f6e4 = -11;
            dat_16f6e8 = -4;
        }
    } else if (dx != 0 && dy != 0) {
        if (dy > 0) {
            picture = 0x37f;
            if (dx > 0) {
                dat_16f6e4 = -2;
                offset_x = -1;
            } else {
                offset_x = -5;
                dat_16f6e4 = -6;
            }
            offset_y = -3;
            dat_16f6dc = 0;
            dat_16f6e0 = 0;
            dat_16f6e8 = 10;
            part = 48;
        } else {
            picture = 0x37d;
            if (dx > 0) {
                dat_16f6e4 = 0;
                offset_x = -2;
            } else {
                offset_x = -6;
                dat_16f6e4 = -4;
            }
            offset_y = 3;
            part = 16;
            dat_16f6dc = 0;
            dat_16f6e0 = -7;
            dat_16f6e8 = -6;
        }
    }
    dat_16e1dc[n].field_0c = offset_x;
    dat_16e1dc[n].field_10 = offset_y;
    dat_16e1dc[n].field_00 = picture;
    dat_16e1dc[n].field_04 = picture + 1;
    if (dx < 0)
        dat_16f6d8 = dat_26edf0[384] + 224 + part;
    else
        dat_16f6d8 = dat_201db0[384] + 224 + part;
}

/* 0x11dddb: what the current worm's weapon does when its animation reaches
 * entry n (inferred): most weapons are let go here. The original holds the
 * constants in other registers and so merges the cases' ends differently; ours
 * is 60 bytes longer. */
void sub_11dddb(int n)
{
    int worm, offset, other;

    worm = dat_33706a.field_1876;
    switch ((unsigned)n) {
    case 5:
        sub_12ba66(4);
        dat_33706a.field_188a = 16;
        dat_33706a.field_1b12 = 50;
        dat_33706a.field_18ce--;
        break;
    case 37:
        sub_12ba66(36);
        dat_33706a.field_188a = 16;
        dat_33706a.field_1b12 = 50;
        dat_33706a.field_18ce--;
        break;
    case 68:
        sub_12ba66(67);
        dat_33706a.field_188a = 16;
        dat_33706a.field_1b12 = 50;
        dat_33706a.field_18ce--;
        break;
    case 55:
        sub_12ba66(54);
        dat_33706a.field_188a = 16;
        dat_33706a.field_1b12 = 50;
        dat_33706a.field_18ce--;
        break;
    case 1:
    case 2:
    case 3:
        sub_12d136(0);
        dat_33706a.field_188a = 16;
        dat_33706a.field_1b12 = 50;
        dat_33706a.field_18ce--;
        break;
    case 44:
    case 45:
    case 46:
        sub_12d136(2);
        dat_33706a.field_18de = 0;
        dat_33706a.field_188a = 16;
        dat_33706a.field_1b12 = 50;
        dat_33706a.field_18ce--;
        break;
    case 7:
    case 8:
    case 9:
    case 39:
    case 47:
        sub_12d136(1);
        dat_33706a.field_188a = 16;
        dat_33706a.field_1b12 = 50;
        dat_33706a.field_18ce--;
        break;
    case 22:
        dat_33706a.field_188a = 16;
        dat_33706a.field_04d8[worm].field_18 =
            (dat_33706a.field_18e2 / 4 + 4) << 9;
        dat_33706a.field_04d8[worm].field_1c =
            (dat_33706a.field_18e6 / 4 + 2) << 9;
        dat_33706a.field_04d8[worm].field_20 =
            dat_33706a.field_04d8[worm].field_18;
        dat_33706a.field_04d8[worm].field_24 =
            dat_33706a.field_04d8[worm].field_1c;
        sub_119612();
        dat_33706a.field_1b12 = 50;
        dat_33706a.field_191e = 75;
        break;
    case 26:
        dat_33706a.field_188a = 16;
        sub_11e6d6(worm);
        dat_33706a.field_1a72 = 0;
        dat_33706a.field_19d2 = 1;
        if (sub_12a374(worm, dat_33706a.field_04d8[worm].field_18 / 512,
                       dat_33706a.field_04d8[worm].field_1c / 512 - 4) == 0)
            dat_33706a.field_04d8[worm].field_1c -= 0x800;
        dat_33706a.field_04d8[worm].field_14 = -1535;
        dat_33706a.field_1b12 = 50;
        dat_33706a.field_18ce = 0;
        sub_13b472(52, sub_118357(worm), 255, worm);
        break;
    case 32:
        dat_33706a.field_18fa = 1;
        dat_33706a.field_04d8[worm].field_04 = 33;
        dat_33706a.field_04d8[worm].field_00 = 0;
        if (dat_33706a.field_190e == 0) {
            dat_33706a.field_190e = 1;
            dat_33706a.field_1912 = 0;
        }
        dat_33706a.field_1b12 = 50;
        n++;
        dat_33706a.field_18ce = 0;
        sub_11dbf1(n, dat_33706a.field_188e * 0x8800 / 256,
                   -(dat_33706a.field_1892 * 0x8800 / 256));
        dat_33706a.field_04d8[worm].field_00 = dat_16e1dc[n].field_00 << 4;
        break;
    case 33:
        if (dat_33706a.field_04d8[worm].field_10 == 0
            && abs(dat_33706a.field_04d8[worm].field_14) < 128)
            sub_13b472(37, sub_118357(dat_33706a.field_1876), 255,
                       dat_33706a.field_1876);
        dat_33706a.field_04d8[worm].field_10 =
            dat_33706a.field_188e * 0x8800 / 256;
        dat_33706a.field_04d8[worm].field_14 =
            -(dat_33706a.field_1892 * 0x8800 / 256);
        dat_33706a.field_04d8[worm].field_00 = dat_16e1dc[n].field_00 << 4;
        dat_33706a.field_1b12 = 50;
        break;
    case 35:
        sub_12d136(34);
        dat_33706a.field_188a = 16;
        dat_33706a.field_18ce = 0;
        dat_33706a.field_1b12 = 50;
        break;
    case 53:
        dat_33706a.field_188a = 16;
        dat_33706a.field_18ce = 0;
        dat_33706a.field_1b12 = 50;
        if (dat_33706a.field_04d8[worm].field_30 > 0)
            offset = 0xa00;
        else
            offset = -0xc00;
        if (sub_12d870(dat_33706a.field_04d8[worm].field_18 + offset,
                       dat_33706a.field_04d8[worm].field_1c - 0x800, 0x1000,
                       0x2400)
            != 0) {
            dat_33706a.field_04d8[dat_33706a.field_18be].field_38 = 1;
            dat_33706a.field_04d8[dat_33706a.field_18be].field_00 = 0;
            dat_33706a.field_04d8[dat_33706a.field_18be].field_30 =
                dat_33706a.field_04d8[worm].field_30;
            dat_33706a.field_04d8[dat_33706a.field_18be].field_10 =
                dat_33706a.field_04d8[worm].field_30 << 9;
            dat_33706a.field_04d8[dat_33706a.field_18be].field_14 = 0;
            other = sub_118357(dat_33706a.field_1876);
            sub_13b472(sub_128021(0, 2) + 3, other, 64,
                       dat_33706a.field_1876);
        }
        break;
    case 64:
        dat_33706a.field_04d8[worm].field_04 = 65;
        dat_33706a.field_04d8[worm].field_00 = 0;
        dat_33706a.field_1b12 = 50;
        sub_13b472(46, sub_118357(dat_33706a.field_1876), 255,
                   dat_33706a.field_1876);
        break;
    case 65:
        dat_33706a.field_193e = 3;
        dat_33706a.field_04d8[worm].field_04 = 0;
        dat_33706a.field_04d8[worm].field_00 = 0;
        dat_33706a.field_1b12 = 50;
        break;
    }
}

/* 0x11e41c: draws a piece into the landscape beside where the worm was,
 * facing its way. */
void sub_11e41c(int worm)
{
    const uint8_t *picture;
    int x, y;

    x = dat_33706a.field_04d8[worm].field_20 / 512;
    y = dat_33706a.field_04d8[worm].field_24 / 512 - 3;
    if (dat_33706a.field_04d8[worm].field_30 == 1) {
        picture = dat_201db0[688] + 240;
        x -= 2;
    } else {
        picture = dat_26edf0[688] + 240;
        x -= 14;
    }
    sub_12f526(picture, dat_2addb0, x, y - 2, 16, 8, 320, 960);
}

/* 0x11e490: one tick of a worm that digs (inferred), with entry n of the table
 * at 0x16e1dc its animation: whoever is just ahead is thrown back and hurt by
 * field_70 of the current worm, and when the animation reaches its seventh step
 * the worm digs and drops. The original holds `direction` in EDX and ends in a
 * jump to the epilogue in 0x11b566. */
void sub_11e490(int worm, int n)
{
    int x, y, offset, direction;

    x = dat_33706a.field_04d8[worm].field_20 / 512;
    y = dat_33706a.field_04d8[worm].field_24 / 512;
    if (dat_33706a.field_04d8[worm].field_30 == 1)
        offset = 2;
    else
        offset = -4;
    if (sub_12d870((x + offset) << 9, y << 9, 0x1400, 0x1400) != 0) {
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
        sub_11f494(dat_33706a.field_18be, WORM.field_70);
    }
    dat_33706a.field_18fe = 0;
    if ((dat_16e1dc[n].field_00 + 6) << 4
        == dat_33706a.field_04d8[worm].field_00) {
        if (SOLID(x, y + 4))
            sub_13b472(53, sub_118357(worm), 255, worm);
        dat_33706a.field_1902 = 0x600;
        sub_11e41c(worm);
        if (sub_12a374(worm, x + 8, y + 10) == 0) {
            dat_33706a.field_04d8[worm].field_14 += dat_33706a.field_1952;
            dat_33706a.field_04d8[worm].field_1c +=
                dat_33706a.field_04d8[worm].field_14;
            dat_33706a.field_04d8[worm].field_24 =
                dat_33706a.field_04d8[worm].field_1c;
        } else {
            dat_33706a.field_04d8[worm].field_14 = 0;
        }
    }
    if (y > 376)
        dat_33706a.field_18da = 1;
}

/* 0x11e6d6: every third call, draws another piece into the landscape under a
 * rising worm. The original has `picture` in ESI and `x` in EDI, ours the
 * other way round. */
void sub_11e6d6(int worm)
{
    const uint8_t *picture;
    int x, y;

    if (dat_33706a.field_04d8[worm].field_30 == 1) {
        picture = dat_201db0[688] + 304;
        x = -4;
    } else {
        picture = dat_26edf0[688] + 304;
        x = -12;
    }
    x += dat_33706a.field_04d8[worm].field_20 / 512;
    y = dat_33706a.field_04d8[worm].field_24 / 512 - 15;
    if (dat_33706a.field_1a72 == 0
        && dat_33706a.field_04d8[worm].field_14 < 0)
        sub_12f526(picture, dat_2addb0, x, y, 16, 14, 320, 960);
    dat_33706a.field_1a72 = (dat_33706a.field_1a72 + 1) % 3;
}
