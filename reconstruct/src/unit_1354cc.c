/* WRMS.EXE (Worms, Team17, 1995), code object, 0x1354cc-0x13974d: the
 * translation unit whose code begins at 0x135490, with the initial values of
 * automatic arrays of 0x136c28 and later routines (docs/units.md). A square
 * root, how near to a point the nearest of several things is, in squared
 * pixels, the random numbers, and, inferred, the computer player: pressing its
 * keys, judging targets, picking what to throw at whom, its shots, its walking
 * and the weapons that need no flight to be found, and its turn. -ox is the
 * unit before's: under -oax 0x1357f1 and 0x135887 differ in 4 bytes each, and
 * more of the later ones do. Many routines end in jumps into epilogues of
 * others, up to the one at 0x138449, in 0x1383eb. The tables of 0x138ecc's
 * switch, 30 words of values from 0x138e14 and 31 dwords from 0x138e50, lie
 * ahead of it. The unit ends at 0x13974d: the 34 bytes there are the initial
 * value of an automatic array of 0x13b326, which start the next object. The
 * code map lists neither 0x1356bd, 0x13575a, 0x135887, 0x135974, 0x13615e,
 * 0x1383c2 nor 0x13896e; bytematch.py has them in UNLISTED, and the 63 bytes
 * from 0x138e11 and the 34 from 0x13974d in DATA. */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>
#include <stdlib.h>

#include "worms.h"

/* 0x1354cc: the whole square root of n, of -n below 0: bit by bit from bit 14
 * down, from 0x8000, each bit added or taken away by whether the square so far
 * is below n, until it is n. */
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

/* 0x135974: seeds 0x135992's numbers from the two halves of seed. No caller
 * was found. */
void sub_135974(unsigned seed)
{
    dat_1726e0 = seed & 0xffff;
    dat_1726e4 = (seed >> 16) & 0xffff;
}

/* 0x135992: a number from low to high: the next of dat_1726e0, from 0 to
 * 0xffff, scaled to the range. */
int sub_135992(int low, int high)
{
    dat_1726e0 = (dat_1726e0 * 0x6255 + 0x3619 + dat_1726e4) & 0xffff;
    return low + ((high - low + 1) * dat_1726e0 >> 16);
}

/* 0x1359c6: a step of aiming and firing by the keys (inferred): unless hold is
 * set, presses left or right until the worm faces facing, then up or down
 * until the aim is angle, then space until the power gets to power. 1 once it
 * has, or at once with the space for weapons 6 and 0x27. */
int sub_1359c6(int angle, int facing, int power, int hold)
{
    if (!hold) {
        if (dat_35ba58 == 6 || dat_35ba58 == 0x27)
            power = 17;
        if (power < 17)
            power = 17;
        if (power > 150)
            power = 149;
        if (dat_33706a.field_04d8[dat_1726d0].field_30 != facing) {
            if (facing < 0)
                dat_342bd8[0x4b] = 1;
            else
                dat_342bd8[0x4d] = 1;
            dat_35ba18 = 3;
        }
        dat_35ba18 &= 3;
        if (dat_35ba18 == 0) {
            if (angle == dat_33706a.field_1896) {
                if (power <= dat_33706a.field_188a)
                    return 1;
                dat_342bd8[0x39] = 1;
                if (dat_35ba58 == 6 || dat_35ba58 == 0x27)
                    return 1;
            } else {
                if (angle > dat_33706a.field_1896)
                    dat_342bd8[0x48] = 1;
                if (angle < dat_33706a.field_1896)
                    dat_342bd8[0x50] = 1;
            }
        }
        if (dat_35ba18 != 0)
            dat_35ba18--;
    }
    return 0;
}

/* 0x135aa3: a step of choosing weapon by the keys (inferred): 1 once the
 * current worm holds it, for weapons 4 and 0x24 with fuse and bounce set as
 * asked. Else, every 16th call, presses the function key of the weapon's row
 * and, for 4 and 0x24, a number key for the fuse and - or = for the bounce.
 * Nothing below 50 in dat_35ba0c. */
int sub_135aa3(int weapon, int fuse, int bounce)
{
    int rem;

    if (dat_35ba0c >= 50) {
        rem = fuse % 50;
        fuse -= rem;
        if (rem > 25)
            fuse += 50;
        if (fuse < 50)
            fuse = 50;
        if (fuse > 250)
            fuse = 250;
        if ((fuse == dat_33706a.field_189a && bounce == dat_33706a.field_199a)
            || (weapon != 0x24 && weapon != 4)) {
            if (weapon == dat_33706a.field_04d8[dat_1726d0].field_48
                || (weapon == 0x24
                    && dat_33706a.field_04d8[dat_1726d0].field_48 == 0x36)
                || (weapon == 0x27
                    && dat_33706a.field_04d8[dat_1726d0].field_48 == 0x2f)
                || (weapon == 0x33
                    && dat_33706a.field_04d8[dat_1726d0].field_48 == 0x3e)) {
                dat_1726e8 = 0;
                return 1;
            }
        }
        dat_1726e8++;
        if ((dat_1726e8 & 0xf) == 0) {
            switch (weapon) {
            case 0:
            case 0x2b:
                dat_342bd8[0x3b] = 1;
                break;
            case 4:
            case 0x24:
                dat_342bd8[0x3c] = 1;
                break;
            case 6:
            case 0x27:
                dat_342bd8[0x3d] = 1;
                break;
            case 0x19:
            case 0x22:
                dat_342bd8[0x3e] = 1;
                break;
            case 0xb:
            case 0x33:
                dat_342bd8[0x3f] = 1;
                break;
            case 0x16:
            case 0x26:
                dat_342bd8[0x40] = 1;
                break;
            case 0x10:
            case 0x14:
                dat_342bd8[0x41] = 1;
                break;
            case 0x3d:
                dat_342bd8[0x43] = 1;
                break;
            }
            if (weapon == 4 || weapon == 0x24) {
                if (fuse != dat_33706a.field_189a) {
                    switch (fuse) {
                    case 50:
                        dat_342bd8[2] = 1;
                        break;
                    case 100:
                        dat_342bd8[3] = 1;
                        break;
                    case 150:
                        dat_342bd8[4] = 1;
                        break;
                    case 200:
                        dat_342bd8[5] = 1;
                        break;
                    case 250:
                        dat_342bd8[6] = 1;
                        break;
                    }
                }
                if (bounce != dat_33706a.field_199a) {
                    if (bounce)
                        dat_342bd8[0xc] = 1;
                    else
                        dat_342bd8[0xd] = 1;
                }
            }
        }
    }
    return 0;
}

/* 0x135ce5: whether the 16 pixels of each row from y up, around x taken down
 * to a multiple of 4, are all 128 as far as row 1, so that the walk up gets
 * to row 0; 0 within 8 of the landscape's sides. */
int sub_135ce5(int x, int y)
{
    uint32_t *row;

    x &= ~3;
    if (x < 8)
        return 0;
    if (x > 952)
        return 0;
    row = (uint32_t *)(dat_2addb0 + x + y * 960);
    while (row[-1] == 0x80808080 && row[0] == 0x80808080
           && row[-2] == 0x80808080 && row[1] == 0x80808080 && y > 0) {
        y--;
        row -= 240;
    }
    if (y != 0)
        return 0;
    return 1;
}

/* 0x135d42: the number of rows from y up, as far as row 1, whose 8 pixels
 * around x taken down to a multiple of 4 are all 128. The count is never set to
 * 0, here as in the original: it starts as whatever EBX holds, which at the one
 * caller, 0x137efb, is the score it is working out. */
int sub_135d42(int x, int y)
{
    int n;
    uint32_t *row;

    x &= ~3;
    if (x < 8)
        return 0;
    if (x > 952)
        return 0;
    row = (uint32_t *)(dat_2addb0 + x + y * 960);
    while (row[-1] == 0x80808080 && row[0] == 0x80808080 && y > 0) {
        y--;
        n++;
        row -= 240;
    }
    return n;
}

/* 0x135d8e: whether worm is of another team than dat_1726d0's, and every worm
 * of dat_1726d0's team whose x is not 0 is range or more from it, in squared
 * pixels. */
int sub_135d8e(int worm, int range)
{
    int i, dx, dy, x, y, team;

    if (worm / 4 == dat_1726d0 / 4)
        return 0;
    x = dat_33706a.field_04d8[worm].field_18;
    y = dat_33706a.field_04d8[worm].field_1c;
    team = dat_1726d0 / 4;
    i = 0;
    for (; i < 16; i++) {
        if (i / 4 == team && dat_33706a.field_04d8[i].field_18 != 0) {
            dx = (x - dat_33706a.field_04d8[i].field_18) / 512;
            dy = (y - dat_33706a.field_04d8[i].field_1c) / 512;
            if (dx * dx + dy * dy < range)
                return 0;
        }
    }
    return 1;
}

/* 0x135e51: what a blast at worm, of squared radius range, is worth
 * (inferred); 0 for a worm of dat_1726d0's team. Of the worms in range, those
 * of other teams add 2 to the low byte, 3 below 50 of field_64 and 4 below
 * 25, and 1 each to the second byte; those of dat_1726d0's team take as much
 * from the top byte, which starts at 16. Each entry of field_0118 and crate in
 * range adds 1 to the low byte, and 1 more within a quarter of range. The
 * third byte is how near the current worm is, 0 to 3. */
int sub_135e51(int worm, int range)
{
    int i, y, x;
    int dx, dy, d, cx, cy, c;
    int team, hits, own, enemies, close;

    if (worm / 4 == dat_1726d0 / 4)
        return 0;
    x = dat_33706a.field_04d8[worm].field_18;
    y = dat_33706a.field_04d8[worm].field_1c;
    team = dat_1726d0 / 4;
    own = 16;
    enemies = 0;
    hits = 0;
    for (i = 0; i < 16; i++) {
        if (dat_33706a.field_04d8[i].field_18 != 0) {
            dx = (x - dat_33706a.field_04d8[i].field_18) / 512;
            dy = (y - dat_33706a.field_04d8[i].field_1c) / 512;
            if (dx * dx + dy * dy < range) {
                if (i / 4 == team) {
                    own -= 2;
                    if (dat_33706a.field_04d8[i].field_64 < 25)
                        own--;
                    if (dat_33706a.field_04d8[i].field_64 < 50)
                        own--;
                } else {
                    hits += 2;
                    if (dat_33706a.field_04d8[i].field_64 < 25)
                        hits++;
                    if (dat_33706a.field_04d8[i].field_64 < 50)
                        hits++;
                    enemies++;
                }
            }
        }
    }
    for (i = 0; i < 24; i++) {
        if (dat_33706a.field_0118[i].field_00 != 0) {
            dx = (x - dat_33706a.field_0118[i].field_00) / 512;
            dy = (y - dat_33706a.field_0118[i].field_04) / 512;
            d = dx * dx + dy * dy;
            if (d < range)
                hits++;
            if (d < range / 4)
                hits++;
        }
    }
    i = 0;
    while (i < 5) {
        if (dat_33706a.field_1154[i].field_00 != 0) {
            dx = (x - dat_33706a.field_1154[i].field_00) / 512;
            dy = (y - dat_33706a.field_1154[i].field_04) / 512;
            d = dx * dx + dy * dy;
            if (d < range)
                hits++;
            if (d < range / 4)
                hits++;
        }
        i++;
    }
    cx = (x - dat_33706a.field_04d8[dat_1726d0].field_18) / 512;
    cy = (y - dat_33706a.field_04d8[dat_1726d0].field_1c) / 512;
    c = cx * cx + cy * cy;
    close = 0;
    if (c < 0x10000)
        close = 1;
    if (c < 0x4000)
        close++;
    if (c < 0x1900)
        close++;
    return (own << 24) | (close << 16) | (enemies << 8) | hits;
}

/* 0x1360c6: whether a worm of dat_1726d0's team whose x is not 0 is below
 * range from (x, y), in squared pixels. */
int sub_1360c6(int x, int y, int range)
{
    int i, team, dx, dy;

    team = dat_1726d0 / 4;
    i = 0;
    for (; i < 16; i++) {
        if (dat_33706a.field_04d8[i].field_18 != 0 && i / 4 == team) {
            dx = (x - dat_33706a.field_04d8[i].field_18) / 512;
            dy = (y - dat_33706a.field_04d8[i].field_1c) / 512;
            if (dx * dx + dy * dy < range)
                return 1;
        }
    }
    return 0;
}

/* 0x13615e: whether dat_1726d0's worm is below range from (x, y), in squared
 * pixels. No caller was found. */
int sub_13615e(int x, int y, int range)
{
    int dx, dy;

    dx = (x - dat_33706a.field_04d8[dat_1726d0].field_18) / 512;
    dy = (y - dat_33706a.field_04d8[dat_1726d0].field_1c) / 512;
    return dx * dx + dy * dy < range;
}

/* 0x1361b5: of the worms below range from (x, y), in squared pixels, each
 * counting for how far below it is: whether those of dat_1726d0's team count
 * for no more than the others. */
int sub_1361b5(int x, int y, int range)
{
    int i, dx, dy, d, team, others, own;

    team = dat_1726d0 / 4;
    own = 0;
    others = 0;
    for (i = 0; i < 16; i++) {
        if (dat_33706a.field_04d8[i].field_18 != 0) {
            dx = (x - dat_33706a.field_04d8[i].field_18) / 512;
            dy = (y - dat_33706a.field_04d8[i].field_1c) / 512;
            d = dx * dx + dy * dy;
            if (d < range) {
                if (i / 4 == team)
                    own += range - d;
                else
                    others += range - d;
            }
        }
    }
    return own <= others;
}

/* 0x136269: fills dat_35b900 with 0x135e51's values within 40 pixels of each
 * worm, 0 for one whose x is 0. */
void sub_136269(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        if (dat_33706a.field_04d8[i].field_18 != 0)
            dat_35b900[i] = sub_135e51(i, 1600);
        else
            dat_35b900[i] = 0;
    }
}

/* 0x1362ab: moves (x, y), in 1/512 pixel, by (dx, dy) a tick, each tick
 * adding dat_35ba34 and dat_35ba38 to those, until it is 2 pixels or more from
 * (dat_35ba28, dat_35ba2c); the number of ticks. */
int sub_1362ab(int *x, int *y, int *dx, int *dy)
{
    int ticks, d, px, py;

    ticks = 0;
    d = 0;
    while (d < 4) {
        *x += *dx;
        *y += *dy;
        *dx += dat_35ba34;
        *dy += dat_35ba38;
        px = (*x - dat_35ba28) / 512;
        py = (*y - dat_35ba2c) / 512;
        d = px * px + py * py;
        ticks++;
    }
    return ticks;
}

/* 0x13631d: unless dat_1726d8 is 0, moves the point (x, y), in 1/512 pixel, up
 * to 32 times dat_1726d8 pixels to one side, within 4 to 956, then up while it
 * is solid, then down to a solid one, as far as row 399. */
void sub_13631d(int *x, int *y)
{
    int px, py;

    if (dat_1726d8 == 0)
        return;
    px = *x / 512;
    py = *y / 512;
    if (sub_135992(0, 1))
        px -= sub_135992(0, dat_1726d8 * 32);
    else
        px += sub_135992(0, dat_1726d8 * 32);
    if (px < 4)
        px = 4;
    if (px > 956)
        px = 956;
    while (SOLID(px, py) && py > 0)
        py--;
    while (!(SOLID(px, py)) && py < 399)
        py++;
    *x = px * 512;
    *y = py * 512;
}

/* 0x1364ac: unless dat_1726d8 is 0, spoils the fuse of a shot with weapon 4 or
 * 0x24: towards 150 by up to 25 (dat_1726d8 1) or 50 (2), then up to the next
 * multiple of as much if it is not one. */
void sub_1364ac(void)
{
    int rem;

    if (dat_1726d8 && (dat_35ba58 == 4 || dat_35ba58 == 0x24) && dat_35ba1c) {
        if (dat_1726d8 == 1) {
            if (dat_35ba3c > 150)
                dat_35ba3c -= sub_135992(0, 25);
            else
                dat_35ba3c += sub_135992(0, 25);
            rem = dat_35ba3c % 25;
            if (rem) {
                dat_35ba3c -= rem;
                dat_35ba3c += 25;
            }
        }
        if (dat_1726d8 == 2) {
            if (dat_35ba3c > 150)
                dat_35ba3c -= sub_135992(0, 50);
            else
                dat_35ba3c += sub_135992(0, 50);
            rem = dat_35ba3c % 50;
            if (rem) {
                dat_35ba3c -= rem;
                dat_35ba3c += 50;
            }
        }
    }
}

/* 0x1365b1: looks for a shot with weapon 0, 4 or 0x24 (4 becomes 0x24 and back
 * by what the team has of them) from (dat_35ba28, dat_35ba2c) at each worm of
 * another team: for each time of 10 to 250 in tens, the throw that would be at
 * the target then, flown over the landscape with 0x12b02a, weapon 0 with the
 * wind. The one that comes nearest is kept, or of two as near the one at the
 * target of more value. Returns its time, 0 for none. energy is read unset if
 * no shot is kept, here as in the original. Differs in registers, stack slots
 * (the original has time at [esp] and margin at [esp+0x2c]), the order some
 * operands are loaded in and the layout of the flight loop; it ends in a jump
 * to the epilogue at 0x138449, in a later routine. */
int sub_1365b1(int weapon)
{
    int time, i, team, tx, ty, vx, vy, power, margin, energy;
    int x, y, dx, dy, ix, iy, old_x, old_y, ticks, hit, d, ex, ey;
    int out0, out1;

    dat_35ba58 = weapon;
    dat_35ba20 = 0x7fffffff;
    dat_35ba1c = 0;
    dat_35ba24 = 0;
    if (weapon == 4 && dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 2] == 0)
        dat_35ba58 = 0x24;
    if (dat_35ba58 == 0x24
        && dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 3] == 0)
        return 0;
    if (dat_35ba58 == 0
        && dat_33706a.field_1208[dat_1726d0 / 4 * 22] == 0)
        return 0;
    if (dat_35ba58 == 0) {
        dat_35ba34 = (dat_33706a.field_18aa * 10 / 16 << 9) / 75;
        margin = 16;
    } else {
        dat_35ba34 = 0;
        margin = 8;
    }
    dat_35ba38 = dat_33706a.field_1952;
    dat_33706a.field_1864 = (1 << dat_1726d0) ^ 0xffff;
    for (time = 10; time <= 250; time += 10) {
        if (dat_35ba58 == 0
            || (time >= 40 && (time % 50 <= 10 || time % 50 >= 40))) {
            for (i = 0; i < 16; i++) {
                if (i / 4 != dat_1726d0 / 4
                    && dat_33706a.field_04d8[i].field_18 != 0) {
                    tx = dat_33706a.field_04d8[i].field_18;
                    ty = dat_33706a.field_04d8[i].field_1c;
                    sub_13631d(&tx, &ty);
                    ex = (tx - dat_35ba28) / 512;
                    if (ex * ex < 0x900) {
                        if (tx < dat_35ba28)
                            tx += 0x200;
                        else
                            tx -= 0x200;
                    }
                    if (tx < 0x2000)
                        tx += 0x200;
                    if (tx > 0x76000)
                        tx -= 0x200;
                    vx = ((tx - dat_35ba28) * 2 - dat_35ba34 * time * time)
                         / (time * 2);
                    vy = ((ty - dat_35ba2c) * 2 - dat_35ba38 * time * time)
                         / (time * 2);
                    power = (sub_1354cc(vx * vx + vy * vy) << 3) / 349 + 15;
                    if (power > 17 && power < 142) {
                        dx = vx;
                        dy = vy;
                        hit = 0;
                        x = dat_35ba28;
                        y = dat_35ba2c;
                        dat_33706a.field_1864 ^= 1 << i;
                        old_x = x;
                        old_y = y;
                        ticks = sub_1362ab(&x, &y, &dx, &dy);
                        while (ticks < time && !hit) {
                            old_x = x;
                            old_y = y;
                            x += dx;
                            y += dy;
                            dx += dat_35ba34;
                            dy += dat_35ba38;
                            ix = x / 512;
                            iy = y / 512;
                            if (iy > margin)
                                hit = sub_12b02a(&ix, &iy, old_x / 512,
                                                 old_y / 512, &out1, &out0);
                            if (x < 0x800 || x > 0x77800 || dy >= 0x4000)
                                hit = 2;
                            ticks++;
                        }
                        dat_33706a.field_1864 ^= 1 << i;
                        if (hit) {
                            x = old_x;
                            y = old_y;
                        }
                        ex = (tx - x) / 512;
                        ey = (ty - y) / 512;
                        d = ex * ex + ey * ey;
                        if (hit < 2
                            && (d < 0x400 || sub_1361b5(x, y, 0x1000))) {
                            if (d < dat_35ba20
                                || (d <= dat_35ba20 + 0x40
                                    && dat_35ba24 < dat_35b900[i])) {
                                if (dat_35ba58 == 0
                                    || (ticks >= 40
                                        && (ticks % 50 <= 10
                                            || ticks % 50 >= 40))) {
                                    dat_35ba54 = i;
                                    dat_35ba24 = dat_35b900[i];
                                    dat_35ba20 = d;
                                    dat_35ba44 = vx;
                                    dat_35ba48 = vy;
                                    if (hit)
                                        dat_35ba3c = ticks;
                                    else
                                        dat_35ba3c = time;
                                    dat_35ba50 = 1;
                                    if (vx < 0)
                                        dat_35ba30 = -1;
                                    else
                                        dat_35ba30 = 1;
                                    dat_35ba1c = time;
                                    energy = dat_33706a.field_04d8[i].field_64;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    dat_33706a.field_1864 = 0xffff;
    if (((dat_35ba20 < 0x1000 && dat_35ba20 >= 0x100)
         || (energy > 50 && dat_35ba20 < 0x1000))
        && dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 3] != 0
        && dat_35ba58 == 4 && sub_135d8e(dat_35ba54, 0x4000))
        dat_35ba58 = 0x24;
    sub_1364ac();
    return dat_35ba1c;
}

/* 0x136c28: looks for a shot with weapon 6, a straight line at each worm of
 * another team from (dat_35ba28, dat_35ba2c) to 2 pixels above it, flown over
 * the landscape with 0x12b02a. A target must be further than 32 pixels and
 * nearer than 128 times 5, 3 or 1 by dat_1726d8, with no worm of dat_1726d0's
 * team within 24 pixels of where the shot ends, and within the limits of
 * dat_135490 and dat_13549c; dat_35ba08, or a team with none of weapons 0, 4
 * and 0x24, lifts the limits, dat_35ba08 the distances too. The one that ends
 * nearest is kept. Returns its flight in ticks, 0 for none, or at dat_1726d8 2
 * without dat_35ba08 half the time at random. time and end_time are not set
 * when both parts of the velocity are 0, here as in the original. */
int sub_136c28(void)
{
    skill3_t limit_energy = dat_135490;
    skill3_t limit_miss = dat_13549c;
    int i, tx, ty, dx, dy, out1, out0, vy, time, end_time, ix, iy, hit;
    int ex, ey, d, max_energy, max_miss, half, none, vx, length;

    dat_35ba20 = 0x7fffffff;
    dat_35ba1c = 0;
    dat_35ba24 = 0;
    dat_35ba58 = 6;
    if (dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 4] == 0
        && dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 5] == 0)
        return 0;
    dat_35ba34 = 0;
    dat_35ba38 = 0;
    none = dat_33706a.field_1208[dat_1726d0 / 4 * 22] == 0
           && dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 2] == 0
           && dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 3] == 0;
    if (dat_35ba08 != 0 || none) {
        max_energy = 1000;
        max_miss = 0x100000;
    } else {
        max_energy = limit_energy.value[dat_1726d8];
        max_miss = limit_miss.value[dat_1726d8];
    }
    dat_33706a.field_1864 = (1 << dat_1726d0) ^ 0xffff;
    half = max_energy / 2;
    i = 0;
    while (i < 16) {
        if (i / 4 != dat_1726d0 / 4
            && dat_33706a.field_04d8[i].field_18 != 0) {
            tx = dat_33706a.field_04d8[i].field_18;
            ty = dat_33706a.field_04d8[i].field_1c - 0x400;
            sub_13631d(&tx, &ty);
            dx = (tx - dat_35ba28) / 512;
            dy = (ty - dat_35ba2c) / 512;
            length = sub_1354cc(dx * dx + dy * dy);
            if ((length > 32 && length < (5 - dat_1726d8 * 2) << 7)
                || dat_35ba08 != 0) {
                vx = dx * 12000 / length;
                vy = dy * 12000 / length;
                if (vx != 0)
                    time = (dx << 9) / vx;
                else if (vy != 0)
                    time = (dy << 9) / vy;
                if (time == 0)
                    time = 50;
                dat_33706a.field_1864 ^= 1 << i;
                ix = tx / 512;
                iy = ty / 512;
                hit = sub_12b02a(&ix, &iy, dat_35ba28 / 512,
                                 dat_35ba2c / 512, &out1, &out0);
                dat_33706a.field_1864 ^= 1 << i;
                ex = tx / 512 - out1;
                ey = ty / 512 - out0;
                if (vx != 0)
                    end_time = ((out1 << 9) - dat_35ba28) / vx;
                else if (vy != 0)
                    end_time = ((out0 << 9) - dat_35ba2c) / vy;
                d = ex * ex + ey * ey;
                if (d < max_miss
                    && dat_33706a.field_04d8[i].field_64 <= max_energy
                    && !sub_1360c6(out1 << 9, out0 << 9, 0x240)) {
                    if (d < dat_35ba20
                        || (d == dat_35ba20
                            && dat_35b900[i] > dat_35ba24)) {
                        dat_35ba20 = d;
                        dat_35ba24 = dat_35b900[i];
                        dat_35ba44 = vx;
                        dat_35ba48 = vy;
                        if (hit)
                            dat_35ba3c = end_time;
                        else
                            dat_35ba3c = time;
                        dat_35ba50 = 1;
                        if (vx < 0)
                            dat_35ba30 = -1;
                        else
                            dat_35ba30 = 1;
                        dat_35ba1c = time;
                        if (dat_33706a.field_04d8[i].field_64 < half)
                            dat_35ba04 = 0;
                        else
                            dat_35ba04 = 1;
                    }
                }
            }
        }
        i++;
    }
    dat_33706a.field_1864 = 0xffff;
    if (dat_1726d8 == 2 && dat_35ba08 == 0 && sub_135992(0, 1))
        dat_35ba1c = 0;
    return dat_35ba1c;
}

/* 0x1370f4: a step of firing the shot in dat_35ba58 and the rest by the keys:
 * 0x135aa3 until the weapon is chosen, then dat_1726ec calls of nothing, then
 * 0x1359c6; 1 once that is done. */
int sub_1370f4(void)
{
    if (sub_135aa3(dat_35ba58, dat_35ba3c, dat_35ba50)) {
        if (dat_1726ec != 0) {
            dat_1726ec--;
            return 0;
        }
        if (sub_1359c6(dat_35ba4c, dat_35ba30, dat_35ba40, 0))
            return 1;
    }
    return 0;
}

/* 0x137155: looks for a shot with weapon 0 and keeps it. */
void sub_137155(void)
{
    dat_35ba58 = 0;
    dat_35b9f8 = sub_1365b1(0);
    dat_35b9e0 = dat_35ba44;
    dat_35b9dc = dat_35ba48;
    dat_35b9e8 = dat_35ba34;
    dat_35b9e4 = dat_35ba38;
    dat_35b9d8 = dat_35ba24;
    dat_35b9f0 = dat_35ba3c;
    dat_35b9f4 = dat_35ba20;
    dat_35b9ec = dat_35ba30;
}

/* 0x1371bc: looks for a shot with weapon 4 and keeps it. */
void sub_1371bc(void)
{
    dat_35ba58 = 4;
    dat_35ba00 = sub_1365b1(4);
    dat_35b998 = dat_35ba44;
    dat_35b99c = dat_35ba48;
    dat_35b98c = dat_35ba34;
    dat_35b990 = dat_35ba38;
    dat_35b9c4 = dat_35ba50;
    dat_35b9ac = dat_35ba24;
    dat_35b9c8 = dat_35ba3c;
    dat_35b9cc = dat_35ba20;
    dat_35b9fc = dat_35ba30;
    dat_35b9c0 = dat_35ba58 == 0x24;
}

/* 0x137248: looks for a shot with weapon 6 and keeps it, 0x136c28's time its
 * result; forced goes to dat_35ba08. If there is one, makes it weapon 0x27 if
 * the team has none of weapon 6 left, or at random if it has both and the
 * target has less than half the limit; never 0x27 if forced. */
int sub_137248(int forced)
{
    dat_35ba08 = forced;
    dat_35ba58 = 6;
    dat_35b9b4 = sub_136c28();
    if (dat_35b9b4 != 0) {
        dat_35b9d4 = dat_35ba44;
        dat_35b9d0 = dat_35ba48;
        dat_35b9bc = dat_35ba34;
        dat_35b9b8 = dat_35ba38;
        dat_35b9a0 = dat_35ba50;
        dat_35b988 = dat_35ba24;
        dat_35b9a4 = dat_35ba3c;
        dat_35b9b0 = dat_35ba20;
        dat_35b9a8 = dat_35ba30;
        dat_35b994 = dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 4] == 0;
        if (dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 4] != 0
            && dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 5] != 0) {
            if (dat_35ba04 != 0)
                dat_35b994 = 0;
            else
                dat_35b994 = sub_135992(0, 1);
        }
        if (dat_35b994 != 0)
            dat_35ba58 = 0x27;
        else
            dat_35ba58 = 6;
        if (dat_35ba08 != 0)
            dat_35ba58 = 6;
    }
    return dat_35b9b4;
}

/* 0x13738c: if there is a shot, the power and the aim that give its velocity:
 * the aim from the table at dat_169caf by the sine, or 64 straight down and
 * -64 straight up. */
void sub_13738c(void)
{
    int length, up, entry;

    if (dat_35ba1c > 0) {
        length = sub_1354cc(dat_35ba44 * dat_35ba44
                            + dat_35ba48 * dat_35ba48);
        dat_35ba40 = (length << 3) / 349 + 15;
        up = -dat_35ba48;
        if (dat_35ba44 != 0) {
            entry = (up << 11) / length + 0x800;
            dat_35ba4c = (dat_169caf[entry] << 6) / 1024;
        }
        else if (up < 0)
            dat_35ba4c = -64;
        else
            dat_35ba4c = 64;
    }
}

/* 0x137437: puts back the better of the kept shots with weapon 0 and with 4 or
 * 0x24: the smaller miss, or if the misses are equal or both 0x40 or less,
 * the target of more value, at random if as much. Returns its time. */
int sub_137437(void)
{
    int weapon;

    dat_35ba1c = 0;
    if (dat_35b9f4 == dat_35b9cc
        || (dat_35b9f4 <= 0x40 && dat_35b9cc <= 0x40)) {
        if (dat_35b9d8 > dat_35b9ac)
            weapon = 0;
        else
            weapon = 4;
        if (dat_35b9d8 == dat_35b9ac) {
            if (sub_135992(0, 1))
                weapon = 0;
            else
                weapon = 4;
        }
    } else {
        if (dat_35b9f4 < dat_35b9cc)
            weapon = 0;
        else
            weapon = 4;
    }
    switch (weapon) {
    case 0:
        dat_35ba44 = dat_35b9e0;
        dat_35ba48 = dat_35b9dc;
        dat_35ba34 = dat_35b9e8;
        dat_35ba38 = dat_35b9e4;
        dat_35ba3c = dat_35b9f0;
        dat_35ba1c = dat_35b9f8;
        dat_35ba20 = dat_35b9f4;
        dat_35ba58 = 0;
        dat_35ba30 = dat_35b9ec;
        break;
    case 4:
        if (dat_35b9c0 != 0)
            dat_35ba58 = 0x24;
        else
            dat_35ba58 = 4;
        dat_35ba44 = dat_35b998;
        dat_35ba48 = dat_35b99c;
        dat_35ba34 = dat_35b98c;
        dat_35ba38 = dat_35b990;
        dat_35ba3c = dat_35b9c8;
        dat_35ba50 = dat_35b9c4;
        dat_35ba1c = dat_35ba00;
        dat_35ba20 = dat_35b9cc;
        dat_35ba30 = dat_35b9fc;
        break;
    }
    return dat_35ba1c;
}

/* 0x137585: whether the team has any of weapons 0x19, 0x22 or 0xb, or of
 * weapon 0x33 with its entry 19 at 0 (inferred: 0x137600 tries the same
 * four). */
int sub_137585(void)
{
    if (dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 6] != 0)
        return 1;
    if (dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 7] != 0)
        return 1;
    if (dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 19] == 0
        && dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 9] != 0)
        return 1;
    if (dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 8] != 0)
        return 1;
    return 0;
}

/* 0x137600: whether dat_35b97c is below the limit of one of 0x137585's
 * weapons that the team has: 20, 30, 50 and 70 more than 40 times
 * dat_1726d8. */
int sub_137600(void)
{
    int limit = dat_1726d8 * 40;

    if (dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 6] != 0
        && limit + 20 > dat_35b97c)
        return 1;
    if (dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 7] != 0
        && limit + 30 > dat_35b97c)
        return 1;
    if (dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 19] == 0
        && dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 9] != 0
        && limit + 50 > dat_35b97c)
        return 1;
    if (dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 8] != 0
        && limit + 70 > dat_35b97c)
        return 1;
    return 0;
}

/* 0x13770f: a step of using the first of 0x137600's weapons that qualifies:
 * once 0x135aa3 has chosen it, presses space and returns 1. */
int sub_13770f(void)
{
    int limit = dat_1726d8 * 40;

    if (dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 6] != 0
        && limit + 20 > dat_35b97c) {
        if (sub_135aa3(0x19, 50, 1)) {
            dat_342bd8[0x39] = 1;
            return 1;
        }
        return 0;
    }
    if (dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 7] != 0
        && limit + 30 > dat_35b97c) {
        if (sub_135aa3(0x22, 50, 1)) {
            dat_342bd8[0x39] = 1;
            return 1;
        }
        return 0;
    }
    if (dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 19] == 0
        && dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 9] != 0
        && limit + 50 > dat_35b97c) {
        if (sub_135aa3(0x33, 50, 1)) {
            dat_342bd8[0x39] = 1;
            return 1;
        }
        return 0;
    }
    if (dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 8] != 0
        && limit + 70 > dat_35b97c) {
        if (sub_135aa3(0xb, 50, 1)) {
            dat_342bd8[0x39] = 1;
            return 1;
        }
        return 0;
    }
    return 0;
}

/* 0x1378bf: if the team has one of 0x137585's weapons, walks the ground in
 * thought from dat_1726d0's worm towards dir, over up to 3/4 of field_18d2
 * pixels: it stops within 32 pixels of an entry of field_0118, at a drop or
 * climb of more than 32, under something solid, or where 0x1116ed's slope is
 * too steep. The first worm of another team it comes within 8 pixels of turns
 * it round, to aim at where it did so, up to 8 times dat_1726d8 pixels on the
 * new way. 1 if the walk ends further than 64 less 16 times dat_1726d8 pixels
 * from that aim and 0x137600 holds. */
int sub_1378bf(int dir)
{
    int y, count, state, old_y, top_y, energy, slope, d, x;

    if (!sub_137585())
        return 0;
    x = dat_33706a.field_04d8[dat_1726d0].field_18 / 512;
    y = dat_33706a.field_04d8[dat_1726d0].field_1c / 512;
    count = dat_33706a.field_18d2 * 3 / 4;
    dat_35b980 = x;
    dat_35b984 = x;
    dat_35b970 = 8;
    dat_35b974 = 8;
    dat_35b97c = -1;
    dat_33706a.field_1864 = (1 << dat_1726d0) ^ 0xffff;
    state = 1;
    while (state != 0 && x > 0 && x < 960 && y < 378
           && sub_135572(x, y - 8) > 0x400 && count > 0) {
        if (state == 1) {
            energy = sub_1357f1(x, y, 0x40);
            if (energy != 0) {
                dat_35b984 = x;
                dir = -dir;
                dat_35b97c = energy;
                dat_35b984 += sub_135992(0, dat_1726d8 * 8) * dir;
                state = 2;
            }
        }
        x += dir;
        old_y = y;
        while (!(SOLID(x, y)) && y < 400)
            y++;
        if (y - old_y > 32)
            state = 0;
        top_y = y;
        while (SOLID(x, y) && y > 0)
            y--;
        if (top_y - y > 32)
            state = 0;
        if (SOLID(x, y - 8))
            state = 0;
        slope = sub_1116ed(x, y, &dat_35ba14, &dat_35ba10, dir);
        if (slope <= -0x20000 || slope > 0x20000)
            state = 0;
        count--;
    }
    dat_33706a.field_1864 = 0xffff;
    if (dat_35b97c >= 0) {
        dat_35b978 = x;
        d = dat_35b984 - x;
        if (d < 0)
            d = -d;
        if (d > 64 - dat_1726d8 * 16 && sub_137600())
            return 1;
    }
    return 0;
}

/* 0x137c20: a step of walking dat_1726d0's worm to target by the keys,
 * rightwards if dir is above 0: presses the key while short of it, and counts
 * dat_35b970 down while the worm does not get further, to 0 at the target.
 * Once it is 0, returns 1 after the worm has rested, field_10, field_14,
 * field_28 and field_3c all 0, for dat_35b974's count, and sets both counts
 * to 8 again. */
int sub_137c20(int target, int dir)
{
    int x;

    if (dat_35b970 <= 0) {
        if (dat_33706a.field_04d8[dat_1726d0].field_3c == 0
            && dat_33706a.field_04d8[dat_1726d0].field_10 == 0
            && dat_33706a.field_04d8[dat_1726d0].field_14 == 0
            && dat_33706a.field_04d8[dat_1726d0].field_28 == 0) {
            if (dat_35b974-- <= 0) {
                dat_35b970 = 8;
                dat_35b974 = 8;
                return 1;
            }
        } else {
            dat_35b974 = 8;
            return 0;
        }
    } else {
        x = dat_33706a.field_04d8[dat_1726d0].field_18 / 512;
        if (dir > 0) {
            if (x <= dat_35b980)
                dat_35b970--;
            else
                dat_35b970 = 8;
            if (x < target)
                dat_342bd8[0x4d] = 1;
            else
                dat_35b970 = 0;
        } else {
            if (x >= dat_35b980)
                dat_35b970--;
            else
                dat_35b970 = 8;
            if (x > target)
                dat_342bd8[0x4b] = 1;
            else
                dat_35b970 = 0;
        }
        dat_35b980 = x;
    }
    return 0;
}

/* 0x137d29: walks the ground in thought from dat_1726d0's worm towards dir,
 * as 0x1378bf does, with a jump where the ground 16 pixels ahead is too steep
 * to walk up. Of the places walked to before the first jump the one of most
 * 0x13591b is kept, with 0x10000000 more if 0x135ce5 holds above it and
 * 0x1000000 more if 0x135d42 is above 32 (its count starts as the score:
 * see 0x135d42); the best starts at 0 near a crate. With dat_1726f8 set it
 * walks from where it last did, up to 1024 pixels, keeps nothing and plots
 * the way on the screen, 0xff short of dat_35b95c and 0xfe from it on. On
 * landing it takes off each part of the position, which is in 1/512 pixel,
 * the pixel's number over 512, here as in the original. Differs in registers,
 * stack slots and the order operands are loaded in; it ends in a jump to the epilogue at
 * 0x138449. */
void sub_137d29(int dir)
{
    int x, y, px, py, vx, vy, count, jumping, state, old_y, top_y, score;
    int slope, sx, sy, colour;

    x = dat_33706a.field_04d8[dat_1726d0].field_18;
    y = dat_33706a.field_04d8[dat_1726d0].field_1c;
    if (dat_1726f8 == 0 && dir < 0) {
        dat_35b964 = x / 512;
        dat_35b95c = x / 512;
        dat_35b960 = 0;
        dat_35b968 = 8;
        dat_35b96c = 8;
    }
    count = dat_33706a.field_18d2 * 3 / 4;
    if (dat_1726f8 != 0) {
        count = 1024;
        x = dat_1726f0;
        y = dat_1726f4;
    } else {
        dat_1726f0 = x;
        dat_1726f4 = y;
    }
    px = x;
    x /= 512;
    py = y;
    y /= 512;
    px -= x << 9;
    py -= y << 9;
    dat_33706a.field_1864 = (1 << dat_1726d0) ^ 0xffff;
    jumping = 0;
    state = 1;
    while (state != 0 && x > 0 && x < 960 && y < 378
           && sub_135572(x, y - 8) > 0x400 && count > 0) {
        if (jumping == 0) {
            if (dat_1726f8 == 0) {
                if (sub_1355d6(x, y) < 0x40)
                    dat_35b960 = 0;
                score = sub_13591b(x, y, dat_33706a.field_1864);
                if (sub_135ce5(x, y - 8))
                    score += 0x10000000;
                if (sub_135d42(x, y - 8) > 32)
                    score += 0x1000000;
                if (score > dat_35b960) {
                    dat_35b95c = x;
                    dat_35b958 = y;
                    dat_35b960 = score;
                    dat_35b954 = dir;
                }
            }
            x += dir;
            old_y = y;
            while (!(SOLID(x, y)) && y < 400)
                y++;
            if (y - old_y > 32)
                state = 0;
            top_y = y;
            while (SOLID(x, y) && y > 0)
                y--;
            if (top_y - y > 32)
                state = 0;
            if (SOLID(x, y - 8))
                state = 0;
            if (state != 0
                && sub_1116ed(x + (dir << 4), y, &dat_35ba14, &dat_35ba10,
                              dir) <= -0x20000) {
                px += x << 9;
                py += y << 9;
                jumping = 1;
                vx = dir * 486;
                vy = -1023;
            }
        } else {
            py += vy;
            vy += dat_33706a.field_1952;
            px += vx;
            x = px / 512;
            y = py / 512;
            if (SOLID(x, y + 1)) {
                px -= x / 512;
                py -= y / 512;
                jumping = 0;
            }
            if (vy > 0x600 || SOLID(x, y - 16) || SOLID(x, y))
                state = 0;
        }
        if (jumping == 0) {
            slope = sub_1116ed(x, y, &dat_35ba14, &dat_35ba10, dir);
            if (slope <= -0x20000 || slope > 0x100000)
                state = 0;
        }
        count--;
        if (dat_1726f8 != 0) {
            sx = x - dat_33706a.field_1b32 / 4;
            sy = y - dat_33706a.field_1b36 / 4;
            colour = 0xff;
            if (dir < 0 && x <= dat_35b95c)
                colour = 0xfe;
            if (dir > 0 && x >= dat_35b95c)
                colour = 0xfe;
            if (sx >= 0 && sx < 320 && sy >= 0 && sy < 168)
                dat_25b2f0[sy * 320 + sx] = colour;
        }
    }
    dat_33706a.field_1864 = 0xffff;
}

/* 0x1383c2: draws 0x137d29's walk both ways. No caller was found. */
void sub_1383c2(void)
{
    dat_1726f8 = 1;
    sub_137d29(-1);
    sub_137d29(1);
    dat_1726f8 = 0;
}

/* 0x1383eb: a step of walking dat_1726d0's worm by the keys to the place
 * 0x137d29 kept: presses right or left, and the key of scan code 0x1c (to
 * jump, inferred) when still over 32 pixels short and the ground 16 pixels
 * ahead is too steep. dat_35b968 counts down while the worm stands on solid
 * ground and gets no further, to 0 at the place. Once it is 0, returns 1
 * after the worm has rested for dat_35b96c's count, as 0x137c20 does, but
 * sets neither count again. Differs in where the
 * epilogue lies and in two tails: the original has it after the first `return
 * 1`, ours at the end; the original stores dat_35b964 once more, in the branch
 * of a worm off the ground, and keeps its own copy of the clearing of
 * dat_35b968 after the walk to the right, which ours merges. It holds the unit's
 * epilogue. */
int sub_1383eb(void)
{
    int x, y;

    if (dat_35b968 <= 0) {
        if (dat_33706a.field_04d8[dat_1726d0].field_3c == 0
            && dat_33706a.field_04d8[dat_1726d0].field_10 == 0
            && dat_33706a.field_04d8[dat_1726d0].field_14 == 0
            && dat_33706a.field_04d8[dat_1726d0].field_28 == 0) {
            if (dat_35b96c-- <= 0)
                return 1;
        } else {
            dat_35b96c = 8;
            return 0;
        }
    } else {
        x = dat_33706a.field_04d8[dat_1726d0].field_18 / 512;
        y = dat_33706a.field_04d8[dat_1726d0].field_1c / 512;
        if (dat_33706a.field_04d8[dat_1726d0].field_3c != 0) {
            if (dat_35b954 > 0) {
                if (dat_33706a.field_04d8[dat_1726d0].field_10 < 0)
                    dat_35b968 = 0;
            } else {
                if (dat_33706a.field_04d8[dat_1726d0].field_10 > 0)
                    dat_35b968 = 0;
            }
        } else if (dat_35b954 > 0) {
            if (x <= dat_35b964) {
                if (SOLID(x, y + 1))
                    dat_35b968--;
            } else {
                dat_35b968 = 8;
            }
            if (x < dat_35b95c) {
                dat_342bd8[0x4d] = 1;
                if (dat_35b95c - x > 32
                    && sub_1116ed(x + 16, y, &dat_35ba14, &dat_35ba10, 1)
                       <= -0x20000)
                    dat_342bd8[0x1c] = 1;
            } else {
                dat_35b968 = 0;
            }
        } else {
            if (x >= dat_35b964) {
                if (SOLID(x, y + 1))
                    dat_35b968--;
            } else {
                dat_35b968 = 8;
            }
            if (x > dat_35b95c) {
                dat_342bd8[0x4b] = 1;
                if (x - dat_35b95c > 32
                    && sub_1116ed(x - 16, y, &dat_35ba14, &dat_35ba10, -1)
                       <= -0x20000)
                    dat_342bd8[0x1c] = 1;
            } else {
                dat_35b968 = 0;
            }
        }
        dat_35b964 = x;
    }
    return 0;
}

/* 0x13865e: once weapon 0x26's delay is over, if the team has one: of other
 * teams' worms with nothing above them (0x135ce5, 8 pixels up) and no worm of
 * the team within the skill's range (0x1360c6), the one whose dat_35b900 value,
 * its low half, is highest. At 0x200 or more, sets up a drop onto its aim, in
 * 1/512 pixel: from 0x5000 above the landscape's top, 0x100 a tick sideways,
 * from half the fall's ticks times 0x100 to the right of the aim, or from the
 * left if the point 0x6000 left of that start is not below 0x3c000.
 * (dat_35b94c, dat_35b950) become, in pixels, the point 0x6000 from the start
 * towards the aim and the aim's y. Returns 1. Differs in registers and in the
 * order of some loads and stores: the original reads field_18 again after
 * testing it, where ours keeps it in a register, holds x << 9 and not y << 9 on
 * the stack while it loads the range, and after the call of 0x1354cc compares
 * and stores the new dat_35b94c from other registers; it ends in a jump to the
 * epilogue at 0x138449. */
int sub_13865e(void)
{
    skill3_t range = dat_1354a8;
    int i, x, y, value, half;
    int best = 0, target = -1;

    if (dat_171b6c * dat_16dcd3 > dat_33706a.field_1b42
        || dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 10] == 0)
        return 0;
    for (i = 0; i < 16; i++) {
        if (dat_33706a.field_04d8[i].field_18 != 0
            && i / 4 != dat_1726d0 / 4) {
            x = dat_33706a.field_04d8[i].field_18 / 512;
            y = dat_33706a.field_04d8[i].field_1c / 512;
            if (sub_135ce5(x, y - 8)
                && !sub_1360c6(x << 9, y << 9, range.value[dat_1726d8])) {
                value = dat_35b900[i] & 0xffff;
                if (value > best) {
                    best = value;
                    target = i;
                }
            }
        }
    }
    if (best >= 0x200) {
        dat_35ba58 = 0x26;
        dat_35b94c = dat_33706a.field_04d8[target].field_18;
        dat_35b950 = dat_33706a.field_04d8[target].field_1c;
        sub_13631d(&dat_35b94c, &dat_35b950);
        dat_35ba38 = dat_33706a.field_1952;
        dat_35b948 = 50;
        dat_35ba48 = 1;
        dat_35ba2c = -0x5000;
        dat_35ba1c = (sub_1354cc(dat_35ba38 * 2 * (dat_35b950 + 0x5000) + 1)
                      - dat_35ba48) / dat_35ba38;
        dat_35ba3c = dat_35ba1c;
        half = (dat_35ba1c << 9) / 2;
        dat_35ba34 = 0;
        if (dat_35b94c + half - 0x6000 < 0x3c000) {
            dat_35b94c = dat_35b94c + half - 0x6000;
            dat_35ba28 = dat_35b94c + 0x6000;
            dat_35ba44 = -0x100;
        } else {
            dat_35ba28 = dat_35b94c - half;
            dat_35b94c = dat_35ba28 + 0x6000;
            dat_35ba44 = 0x100;
        }
        dat_35b94c /= 512;
        dat_35b950 /= 512;
        return 1;
    }
    return 0;
}

/* 0x1388df: whether any of the 8 pixels on the diagonal from (x - 2, y - 2)
 * down and to the right is solid. Differs in that ours keeps y * 960 in a
 * register that it steps, where the original multiplies each time. */
int sub_1388df(int x, int y)
{
    int px, py, hit = 0;

    for (px = x - 2, py = y - 2; py < y + 6 && !hit; px++, py++)
        hit = SOLID(px, py);
    return hit;
}

/* 0x13896e: whether none of the 4 pixels at pixels is 128. No caller was
 * found. */
int sub_13896e(const uint8_t *pixels)
{
    return pixels[0] != 128 && pixels[1] != 128 && pixels[2] != 128
           && pixels[3] != 128;
}

/* 0x1389af: once weapon 0x16's delay is over, if the team has one (inferred:
 * a weapon that is set down, from the weapon's number and the absence of any
 * aim): not, for divisor 1, if no other worm is nearer than half of apart.
 * Looks every 4 pixels from 64 to 896 for the place 32 above the first of the
 * rows 48 to 365 where none of the 4 pixels from x has bit 0x80 (the row is at
 * least 16), with those 4 pixels all 128 and 0x1388df false, and keeps the one
 * furthest from any worm among those clear of field_0118. If that one is
 * further than apart over divisor, makes (its x - 2, its y - 2), in pixels,
 * the aim and returns 1. Both distances are squared. best_x and best_y are set
 * whenever best is above 0. Differs in registers and stack slots: the original
 * makes the mask with a 16-bit xor after the coordinates, ours zero-extends it
 * before them; it keeps the address of dat_2addb0 + x in a register and x + 2
 * on the stack (4 bytes more of frame), and loads the team's stock into a
 * register; it ends in jumps towards the epilogue at 0x138449. */
int sub_1389af(int divisor)
{
    skill3_t apart = dat_1354b4;
    skill3_t clear = dat_1354c0;
    int x, y, d, best_x, best_y;
    int best;

    if (dat_171b68 * dat_16dcd3 > dat_33706a.field_1b42
        || dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 11] == 0)
        return 0;
    if (sub_135635(dat_33706a.field_04d8[dat_1726d0].field_18 / 512,
                   dat_33706a.field_04d8[dat_1726d0].field_1c / 512,
                   (uint16_t)((1 << dat_1726d0) ^ 0xffff))
            >= apart.value[dat_1726d8] / 2
        && divisor == 1)
        return 0;
    best = 0;
    for (x = 64; x < 896; x += 4) {
        y = 48;
        while ((*(uint32_t *)&dat_2addb0[y * 960 + x] & 0x80808080)
               && y < 366)
            y++;
        if (y < 366) {
            y -= 32;
            if (y < 16)
                y = 16;
            if (*(uint32_t *)&dat_2addb0[y * 960 + x] == 0x80808080
                && !sub_1388df(x - 2, y - 2)) {
                d = sub_135635(x, y, 0xffff);
                if (d > best) {
                    if (sub_135572(x, y) > clear.value[dat_1726d8]) {
                        best_y = y;
                        best = d;
                        best_x = x + 2;
                    }
                }
            }
        }
    }
    if (best > apart.value[dat_1726d8] / divisor) {
        dat_35b94c = (best_x - 4) << 9;
        dat_35b950 = (best_y - 2) << 9;
        dat_35b948 = 50;
        dat_35b94c /= 512;
        dat_35b950 /= 512;
        dat_35ba58 = 0x16;
        return 1;
    }
    return 0;
}

/* 0x138bee: once weapon 0x2b's delay is over, if the team has one and nothing
 * is above its worm (0x135ce5, 5 pixels up): of other teams' worms with
 * nothing above them, 16 pixels up, the one of most dat_35b900, the later of
 * equals. If there is one, makes it the aim, spoilt by 0x13631d, and returns
 * 1. Kept, not matched: only the three jumps to 0x138657, in the end of
 * 0x1383eb, differ, each 3 bytes short, as 0x1383eb is. */
int sub_138bee(void)
{
    int i;
    int best = 0, target = -1;

    if (dat_171b70 * dat_16dcd3 > dat_33706a.field_1b42
        || dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 1] == 0)
        return 0;
    if (!sub_135ce5(dat_33706a.field_04d8[dat_1726d0].field_18 / 512,
                    dat_33706a.field_04d8[dat_1726d0].field_1c / 512 - 5))
        return 0;
    i = 0;
    while (i < 16) {
        if (dat_33706a.field_04d8[i].field_18 != 0
            && i / 4 != dat_1726d0 / 4) {
            if (sub_135ce5(dat_33706a.field_04d8[i].field_18 / 512,
                           dat_33706a.field_04d8[i].field_1c / 512 - 16)
                && dat_35b900[i] >= best) {
                target = i;
                best = dat_35b900[i];
            }
        }
        i++;
    }
    if (target >= 0) {
        dat_35ba58 = 0x2b;
        dat_35b94c = dat_33706a.field_04d8[target].field_18;
        dat_35b950 = dat_33706a.field_04d8[target].field_1c;
        sub_13631d(&dat_35b94c, &dat_35b950);
        dat_35b94c /= 512;
        dat_35b950 /= 512;
        dat_35b948 = 50;
        return 1;
    }
    return 0;
}

/* 0x138d93: once 0x135aa3 has chosen weapon dat_35ba58, with a fuse of 50 and
 * bounce 1: puts 4 times the aim in field_18e2 and field_18e6, copies
 * dat_335504 to dat_3354f4 and dat_335508 to dat_3354f0, and counts
 * dat_35b948 down with dat_3354e0 0; once the count is 0, sets dat_3354e0 and
 * returns 1. */
int sub_138d93(void)
{
    if (!sub_135aa3(dat_35ba58, 50, 1))
        return 0;
    dat_33706a.field_18e2 = dat_35b94c << 2;
    dat_33706a.field_18e6 = dat_35b950 << 2;
    dat_3354f4 = dat_335504;
    dat_3354f0 = dat_335508;
    if (dat_35b948) {
        dat_3354e0 = 0;
        dat_35b948--;
        return 0;
    }
    dat_3354e0 = 1;
    return 1;
}

/* 0x138ecc: a tick of the computer's turn, by its state dat_1726dc; each step
 * moves it on once it is done, and 0 does nothing. From 1, 0x1378bf plans a
 * walk leftwards (1), then rightwards (2); where it gives 1, states 900 to 910
 * leftwards or 950 to 960 rightwards walk to dat_35b984, ask 0x13770f, walk on
 * to dat_35b978 and end at 0; one who ends more than 2 pixels off dat_35b984,
 * or whom neither walk suits, goes to 5. 5 and 7 plan 0x137d29's walk each way
 * and 8 walks it (0x1383eb). Then 0x1389af (9) and 0x13865e (10), whose aim
 * 110 fires (0x138d93). Then 0x137248 (11), which looks for a shot with weapon
 * 6 and may make it 0x27: 100 fires 0x27; 200 fires weapon 6, after which 205
 * to 230 walk off as 5 to 8 do and 240 looks again, firing a shot found as
 * weapon 6 (100) and else setting the velocity to 0 and -0x2ee0 for 400 to
 * fire with 0x1359c6. Without a shot, 90 and 91 look for shots with weapons 0
 * and 4; where both miss by more than 0x400 (92), 0x138bee (700 and 710 fire
 * it) or 0x1389af with divisor 2 (110) may be used; else 0x137437 picks one
 * for 100, or 800 and then 500, at which it stays, choose weapon 0x3d and
 * press space. Differs only in the jump table's first entry, which goes to
 * 0x138449 in 0x1383eb and in ours reaches a place 1 byte further. The judge
 * stops there and leaves the reference to the table of words unchecked;
 * compared apart, the 30 words and the other 30 entries are the original's. */
void sub_138ecc(void)
{
    switch (dat_1726dc) {
    case 1:
        if (sub_1378bf(-1))
            dat_1726dc = 900;
        else
            dat_1726dc = 2;
        break;
    case 2:
        if (sub_1378bf(1))
            dat_1726dc = 950;
        else
            dat_1726dc = 5;
        break;
    case 5:
        sub_137d29(-1);
        dat_1726dc = 7;
        break;
    case 7:
        sub_137d29(1);
        dat_1726dc = 8;
        break;
    case 8:
        if (sub_1383eb()) {
            dat_1726ec = 8;
            dat_35ba28 = dat_33706a.field_04d8[dat_1726d0].field_18 - 0x200;
            dat_35ba2c = dat_33706a.field_04d8[dat_1726d0].field_1c - 0xc00;
            dat_1726dc = 9;
        }
        break;
    case 9:
        if (sub_1389af(1)) {
            dat_1726ec = 8;
            dat_35ba28 = dat_33706a.field_04d8[dat_1726d0].field_18 - 0x200;
            dat_35ba2c = dat_33706a.field_04d8[dat_1726d0].field_1c - 0xc00;
            dat_1726dc = 110;
        } else {
            dat_1726dc = 10;
        }
        break;
    case 10:
        if (sub_13865e())
            dat_1726dc = 110;
        else
            dat_1726dc = 11;
        break;
    case 11:
        if (sub_137248(0)) {
            sub_13738c();
            if (dat_35ba58 != 6)
                dat_1726dc = 100;
            else
                dat_1726dc = 200;
        } else {
            dat_1726dc = 90;
        }
        break;
    case 90:
        sub_137155();
        dat_1726dc = 91;
        break;
    case 91:
        sub_1371bc();
        dat_1726dc = 92;
        break;
    case 92:
        if (dat_35b9cc > 0x400 && dat_35b9f4 > 0x400) {
            if (sub_138bee()) {
                dat_1726ec = 8;
                dat_35ba28 = dat_33706a.field_04d8[dat_1726d0].field_18
                             - 0x200;
                dat_35ba2c = dat_33706a.field_04d8[dat_1726d0].field_1c
                             - 0xc00;
                dat_1726dc = 700;
                break;
            }
            if (sub_1389af(2)) {
                dat_1726ec = 8;
                dat_35ba28 = dat_33706a.field_04d8[dat_1726d0].field_18
                             - 0x200;
                dat_35ba2c = dat_33706a.field_04d8[dat_1726d0].field_1c
                             - 0xc00;
                dat_1726dc = 110;
                break;
            }
        }
        if (sub_137437()) {
            sub_13738c();
            dat_1726dc = 100;
        } else {
            dat_1726dc = 800;
        }
        break;
    case 100:
        if (sub_1370f4())
            dat_1726dc = 0;
        break;
    case 110:
        if (sub_138d93())
            dat_1726dc = 0;
        break;
    case 200:
        if (sub_1370f4())
            dat_1726dc = 205;
        break;
    case 205:
        if (dat_33706a.field_1b12 == 0 && dat_33706a.field_18ce != 0)
            dat_1726dc = 210;
        break;
    case 210:
        sub_137d29(-1);
        dat_1726dc = 220;
        break;
    case 220:
        sub_137d29(1);
        dat_1726dc = 230;
        break;
    case 230:
        if (sub_1383eb()) {
            dat_1726ec = 8;
            dat_35ba28 = dat_33706a.field_04d8[dat_1726d0].field_18 - 0x200;
            dat_35ba2c = dat_33706a.field_04d8[dat_1726d0].field_1c - 0xc00;
            dat_1726dc = 240;
        }
        break;
    case 240:
        if (sub_137248(1)) {
            sub_13738c();
            dat_35ba58 = 6;
            dat_1726dc = 100;
        } else {
            dat_35ba44 = 0;
            dat_35ba48 = -0x2ee0;
            dat_1726dc = 400;
        }
        break;
    case 400:
        if (sub_1359c6(64, 1, 150, 0))
            dat_1726dc = 0;
        break;
    case 500:
        if (sub_135aa3(0x3d, 50, 1))
            dat_342bd8[0x39] = 1;
        break;
    case 700:
        if (sub_138d93())
            dat_1726dc = 710;
        break;
    case 710:
        if (sub_1359c6(64, 1, 150, 0))
            dat_1726dc = 0;
        break;
    case 800:
        dat_1726dc = 500;
        break;
    case 900:
        if (sub_137c20(dat_35b984, -1))
            dat_1726dc = 905;
        break;
    case 905:
        if (abs(dat_33706a.field_04d8[dat_1726d0].field_18 / 512
                - dat_35b984) > 2)
            dat_1726dc = 5;
        else if (sub_13770f())
            dat_1726dc = 910;
        break;
    case 910:
        if (sub_137c20(dat_35b978, 1))
            dat_1726dc = 0;
        break;
    case 950:
        if (sub_137c20(dat_35b984, 1))
            dat_1726dc = 955;
        break;
    case 955:
        if (abs(dat_33706a.field_04d8[dat_1726d0].field_18 / 512
                - dat_35b984) > 2)
            dat_1726dc = 5;
        else if (sub_13770f())
            dat_1726dc = 960;
        break;
    case 960:
        if (sub_137c20(dat_35b978, -1))
            dat_1726dc = 0;
        break;
    }
}

/* 0x1394ad: sets up entry i of field_110c from the shot the computer found:
 * where it starts, its velocity, moved on by 0x1362ab, and in field_1c the
 * ticks left of its dat_35ba3c. */
void sub_1394ad(int i)
{
    dat_33706a.field_110c[i].field_00 = dat_35ba28;
    dat_33706a.field_110c[i].field_04 = dat_35ba2c;
    dat_33706a.field_110c[i].field_10 = dat_35ba44;
    dat_33706a.field_110c[i].field_14 = dat_35ba48;
    dat_33706a.field_110c[i].field_1c =
        dat_35ba3c - sub_1362ab(&dat_33706a.field_110c[i].field_00,
                                &dat_33706a.field_110c[i].field_04,
                                &dat_33706a.field_110c[i].field_10,
                                &dat_33706a.field_110c[i].field_14);
}

/* 0x13950f: as 0x1394ad, for entry i of field_0fc8, but leaves its ticks in
 * dat_35b940. */
void sub_13950f(int i)
{
    dat_33706a.field_0fc8[i].field_00 = dat_35ba28;
    dat_33706a.field_0fc8[i].field_04 = dat_35ba2c;
    dat_33706a.field_0fc8[i].field_10 = dat_35ba44;
    dat_33706a.field_0fc8[i].field_14 = dat_35ba48;
    sub_1362ab(&dat_33706a.field_0fc8[i].field_00,
               &dat_33706a.field_0fc8[i].field_04,
               &dat_33706a.field_0fc8[i].field_10,
               &dat_33706a.field_0fc8[i].field_14);
    dat_35b940 = dat_35ba3c;
}

/* 0x13956d: while the computer plays at skill 0 with weapon 0, counts
 * dat_35b940 down; once it is below 0, gives (*x, *y) as the pixel hit,
 * (*hit_x, *hit_y), and returns 1. */
int sub_13956d(int *x, int *y, int *hit_x, int *hit_y)
{
    if (dat_1726d4 != 0 && dat_35ba58 == 0 && dat_1726d8 == 0
        && --dat_35b940 < 0) {
        *hit_x = *x;
        *hit_y = *y;
        return 1;
    }
    return 0;
}

/* 0x1395ad: 0x13950f's four stores alone. */
void sub_1395ad(int i)
{
    dat_33706a.field_0fc8[i].field_00 = dat_35ba28;
    dat_33706a.field_0fc8[i].field_04 = dat_35ba2c;
    dat_33706a.field_0fc8[i].field_10 = dat_35ba44;
    dat_33706a.field_0fc8[i].field_14 = dat_35ba48;
}

/* 0x1395eb: counts the ticks of the computer's turn in dat_35b944 and returns
 * 1 below 3000. From then on, chooses weapon 0x3d and then presses space, and
 * returns 0. */
int sub_1395eb(void)
{
    dat_35b944++;
    if (dat_35b944 < 3000)
        return 1;
    if (sub_135aa3(0x3d, 50, 1))
        dat_342bd8[0x39] = 1;
    return 0;
}

/* 0x13962e: whether dat_171d4c of the current worm's team is below 3
 * (inferred: the computer plays that team, at that skill). */
int sub_13962e(void)
{
    return dat_171d4c[dat_33706a.field_1876 / 4] < 3;
}

/* 0x139653: the computer player's tick, while the game is not held
 * (dat_17223c, dat_16dcc3, field_1b16) and field_18ce is not 0. Ends its turn
 * when the current worm is no longer the one it plays. While it plays, steps
 * 0x138ecc until 0x1395eb gives 0; else, for a team 0x13962e holds for, starts
 * a turn: takes the skill and the worm, fills dat_35b900 and starts at state
 * 1. Each tick of a turn first lets go of what the computer holds down
 * (0x13555c). */
void sub_139653(void)
{
    if (dat_17223c == 0 && dat_16dcc3 == 0 && dat_33706a.field_1b16 == 0
        && dat_33706a.field_18ce != 0) {
        if (dat_1726d4 != 0 && dat_33706a.field_1876 != dat_1726d0) {
            sub_13555c();
            dat_1726d4 = 0;
        }
        if (dat_1726d4 != 0) {
            dat_35ba0c++;
            sub_13555c();
            if (sub_1395eb())
                sub_138ecc();
        } else if (dat_171d4c[dat_33706a.field_1876 / 4] < 3) {
            sub_13555c();
            dat_1726d4 = 1;
            dat_1726d8 = dat_171d4c[dat_33706a.field_1876 / 4];
            dat_1726d0 = dat_33706a.field_1876;
            dat_35ba1c = 0;
            sub_136269();
            dat_1726dc = 1;
            dat_35b944 = 0;
            dat_35ba0c = 0;
        }
    }
}
