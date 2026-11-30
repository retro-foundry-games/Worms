/* WRMS.EXE (Worms, Team17, 1995), code object, 0x1354cc-0x135974: the start of
 * the translation unit whose code begins at 0x135490, with the initial values
 * of automatic arrays of 0x136c28 and later routines (docs/units.md): a square
 * root, and how near to a point the nearest of several things is, in squared
 * pixels. -ox is the unit before's: under -oax 0x1357f1 and 0x135887 differ in
 * 4 bytes each. The code map lists neither 0x1356bd, 0x13575a, 0x135887 nor
 * 0x135974, which follows this file; bytematch.py has the four in UNLISTED. */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>

#include "worms.h"

int sub_135572(int x, int y);
int sub_135635(int x, int y, int mask);

/* 0x1354cc: the whole square root of n, of -n below 0: bit by bit from bit 14
 * down, from 0x8000, each bit added or taken away by whether the square so far
 * is below n, until it is n. Differs in the end only: the original jumps to the
 * epilogue at 0x138449, in a later routine, where ours has its own. */
int sub_1354cc(int n)
{
    int root, square, bit;

    if (n == 0)
        return 0;
    if (n < 0)
        n = -n;
    bit = 14;
    root = 0x8000;
    square = 0x40000000;
    while (bit >= 0 && n != square) {
        if (n < square) {
            square -= root << (bit + 1);
            root -= 1 << bit;
        } else {
            square += root << (bit + 1);
            root += 1 << bit;
        }
        square += 1 << (bit * 2);
        bit--;
    }
    return root;
}

/* 0x13555c: calls 0x12a747 and clears dat_3354e0 and dat_3354dc. */
void sub_13555c(void)
{
    sub_12a747();
    dat_3354e0 = 0;
    dat_3354dc = 0;
}

/* 0x135572: to the nearest entry of field_0118 from (x, y); 0x7fffffff if
 * there is none. */
int sub_135572(int x, int y)
{
    int i, dx, dy, d, nearest = 0x7fffffff;

    for (i = 0; i < 24; i++) {
        if (dat_33706a.field_0118[i].field_00 != 0) {
            dx = x - dat_33706a.field_0118[i].field_00 / 512;
            dy = y - dat_33706a.field_0118[i].field_04 / 512;
            d = dx * dx + dy * dy;
            if (d < nearest)
                nearest = d;
        }
    }
    return nearest;
}

/* 0x1355d6: as 0x135572, to the crates of field_1154. */
int sub_1355d6(int x, int y)
{
    int i, dx, dy, d, nearest = 0x7fffffff;

    for (i = 0; i < 5; i++) {
        if (dat_33706a.field_1154[i].field_00 != 0) {
            dx = x - dat_33706a.field_1154[i].field_00 / 512;
            dy = y - dat_33706a.field_1154[i].field_04 / 512;
            d = dx * dx + dy * dy;
            if (d < nearest)
                nearest = d;
        }
    }
    return nearest;
}

/* 0x135635: as 0x135572, to the worms whose bit is set in mask and whose x is
 * not 0. */
int sub_135635(int x, int y, int mask)
{
    int i, dx, dy, d, nearest = 0x7fffffff;

    i = 0;
    while (i < 16) {
        if ((mask & (1 << i)) && dat_33706a.field_04d8[i].field_18 != 0) {
            dx = x - dat_33706a.field_04d8[i].field_18 / 512;
            dy = y - dat_33706a.field_04d8[i].field_1c / 512;
            d = dx * dx + dy * dy;
            if (d < nearest)
                nearest = d;
        }
        i++;
    }
    return nearest;
}

/* 0x1356bd: as 0x135635, to the worms of every team but dat_1726d0's, a team
 * being a worm's number over 4. No caller was found. */
int sub_1356bd(int x, int y)
{
    int i, dx, dy, d, nearest = 0x7fffffff;

    for (i = 0; i < 16; i++) {
        if (i / 4 != dat_1726d0 / 4 && dat_33706a.field_04d8[i].field_18 != 0) {
            dx = x - dat_33706a.field_04d8[i].field_18 / 512;
            dy = y - dat_33706a.field_04d8[i].field_1c / 512;
            d = dx * dx + dy * dy;
            if (d < nearest)
                nearest = d;
        }
    }
    return nearest;
}

/* 0x13575a: as 0x1356bd, to the worms of dat_1726d0's own team. No caller was
 * found. */
int sub_13575a(int x, int y)
{
    int i, dx, dy, d, nearest = 0x7fffffff;

    for (i = 0; i < 16; i++) {
        if (i / 4 == dat_1726d0 / 4 && dat_33706a.field_04d8[i].field_18 != 0) {
            dx = x - dat_33706a.field_04d8[i].field_18 / 512;
            dy = y - dat_33706a.field_04d8[i].field_1c / 512;
            d = dx * dx + dy * dy;
            if (d < nearest)
                nearest = d;
        }
    }
    return nearest;
}

/* 0x1357f1: field_64 of the first worm of a team but dat_1726d0's whose
 * squared distance from (x, y) is below range; 0 if none. */
int sub_1357f1(int x, int y, int range)
{
    int i, dx, dy, d;

    i = 0;
    for (; i < 16; i++) {
        if (i / 4 != dat_1726d0 / 4 && dat_33706a.field_04d8[i].field_18 != 0) {
            dx = x - dat_33706a.field_04d8[i].field_18 / 512;
            dy = y - dat_33706a.field_04d8[i].field_1c / 512;
            d = dx * dx + dy * dy;
            if (d < range)
                return dat_33706a.field_04d8[i].field_64;
        }
    }
    return 0;
}

/* 0x135887: as 0x1357f1, of dat_1726d0's own team. No caller was found. */
int sub_135887(int x, int y, int range)
{
    int i, dx, dy, d;

    i = 0;
    for (; i < 16; i++) {
        if (i / 4 == dat_1726d0 / 4 && dat_33706a.field_04d8[i].field_18 != 0) {
            dx = x - dat_33706a.field_04d8[i].field_18 / 512;
            dy = y - dat_33706a.field_04d8[i].field_1c / 512;
            d = dx * dx + dy * dy;
            if (d < range)
                return dat_33706a.field_04d8[i].field_64;
        }
    }
    return 0;
}

/* 0x13591b: the nearest from (x, y) of 0x135635's worms for mask, 0x135572's
 * entries, the landscape's left and right edges at 0 and 960 and the line
 * 382. */
int sub_13591b(int x, int y, int mask)
{
    int d, dx, dy, nearest = 0x7fffffff;

    d = sub_135635(x, y, mask);
    if (d < nearest)
        nearest = d;
    d = sub_135572(x, y);
    if (d < nearest)
        nearest = d;
    if (x * x < nearest)
        nearest = x * x;
    dx = 960 - x;
    dx *= dx;
    if (dx < nearest)
        nearest = dx;
    dy = 382 - y;
    dy *= dy;
    if (dy < nearest)
        nearest = dy;
    return nearest;
}
