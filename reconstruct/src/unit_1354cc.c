/* WRMS.EXE (Worms, Team17, 1995), code object, 0x1354cc-0x136c28: the start of
 * the translation unit whose code begins at 0x135490, with the initial values
 * of automatic arrays of 0x136c28 and later routines (docs/units.md): a square
 * root, how near to a point the nearest of several things is, in squared
 * pixels, the random numbers, and, inferred, the computer player pressing its
 * keys, judging targets and picking what to throw at whom. -ox is the unit
 * before's: under -oax 0x1357f1 and 0x135887 differ in 4 bytes each, and more
 * of the later ones do. 0x135d8e, 0x135e51, 0x1360c6 and 0x13631d end in jumps
 * into epilogues of earlier routines here, and 0x1365b1 ties the unit to the
 * code on to 0x138449, where its epilogue is. The code map lists neither
 * 0x1356bd, 0x13575a, 0x135887, 0x135974 nor 0x13615e; bytematch.py has the
 * five in UNLISTED. */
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
