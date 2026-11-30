/* WRMS.EXE (Worms, Team17, 1995), code object, 0x12871f-0x1290fc: a line of
 * the landscape's surface drawn at random, a bridge, places for things to
 * stand on it, and tests of a place. 0x12871f, 0x128a7b and 0x129062 jump into
 * 0x128496's epilogue: they are in one translation unit with it
 * (unit_128258.c, docs/units.md). */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>
#include <stdlib.h>

#include "worms.h"

/* The sine table the surface follows, one value per degree, scaled by 65536
 * (inferred from the division). */
extern const int32_t dat_16530f[360];

extern uint8_t dat_1ea290[];

/* Per column of the landscape: a line of its surface (0x128496). */
extern int32_t dat_30b9b0[960];

/* 0x12808b of unit_128021.c; 0x1286bc and 0x1286e9 of unit_128258.c. */
extern void sub_12808b(const uint8_t *src, int sx, int sy, int width, int height,
                       uint8_t *dst, int x, int y, int src_pitch, int dst_pitch,
                       int unused, int mirrored);
extern void sub_1286bc(int x, int y, uint8_t value);
extern int sub_1286e9(int x, int y);

/* 0x12871f: draws a line of pixels of the value 1 across the empty landscape,
 * from the left edge until its pen leaves the right one: its height follows a
 * sine whose angle, base and amplitude wander at random, and where the angle's
 * half turn is within 40 of its ends the pen may turn back for a stretch. It
 * also finds the leftmost and rightmost columns of its stretches more than 80
 * wide above line 330, which nothing reads. The body differs: ours has other
 * stack slots, makes the first assignments in another order and is 2 bytes
 * shorter; and the original ends in a jump to 0x128496's epilogue. */
void sub_12871f(void)
{
    int x, angle, base, amplitude, amplitude_step, turn, thicken, level, dir,
        y, left, right, first, last;

    first = 960;
    left = 960;
    x = 0;
    thicken = sub_128021(50, 100);
    angle = sub_128021(0, 359);
    right = -1;
    last = -1;
    dir = 1;
    if (angle % 180 < 40 || angle % 180 > 140)
        level = 1;
    else
        level = 0;
    base = sub_128021(250, 350);
    amplitude = sub_128021(50, 150);
    amplitude_step = sub_128021(-1, 1);
    turn = sub_128021(25, 50);
    while (x < 960) {
        if (sub_128021(0, 1) == 0) {
            angle = (angle + sub_128021(0, 1)) % 360;
            if (angle % 180 < 40 || angle % 180 > 140)
                level = 1;
            else
                level = 0;
        }
        y = base + amplitude * dat_16530f[angle] / 65536;
        if (x >= 0 && y < 399) {
            if (sub_1286e9(x, y - 1) == 128 && sub_1286e9(x, y) == 128
                && sub_1286e9(x, y + 1) == 128) {
                if (y < 330) {
                    if (x < left)
                        left = x;
                    if (x > right)
                        right = x;
                }
                if ((y >= 330 || x == 0 || x == 959) && right > -1) {
                    if (right - left > 80) {
                        if (left < first)
                            first = left;
                        if (right > last)
                            last = right;
                    }
                    left = 960;
                    right = -1;
                }
                sub_1286bc(x, y, 1);
                y++;
                if (level == 1) {
                    if (dir == -1) {
                        sub_1286bc(x, y, 1);
                        dir = 1;
                        thicken = sub_128021(50, 100);
                    }
                } else if (sub_128021(0, thicken) == 0) {
                    sub_1286bc(x, y, 1);
                    if (dir == 1)
                        dir = -1;
                    else
                        dir = 1;
                    thicken = sub_128021(50, 100);
                }
                x += dir;
            }
        } else {
            if (level == 1 && dir == -1) {
                dir = 1;
                thicken = sub_128021(50, 100);
            }
            x += dir;
        }
        if (level == 1) {
            amplitude += amplitude_step;
            if (amplitude < 50)
                amplitude = 50;
            if (amplitude > 150)
                amplitude = 150;
            if (sub_128021(0, turn) == 0) {
                turn = sub_128021(25, 50);
                amplitude_step = sub_128021(-1, 1);
            }
        }
        base += sub_128021(-1, 1);
        if (base < 250)
            base = 250;
        if (base > 350)
            base = 350;
    }
}

/* 0x128a7b: draws a bridge over the first gap it finds: from the first column
 * from 48 whose surface is within lines 100 to 334, goes right to a column
 * before one whose surface is outside lines 100 to 366, where the bridge
 * starts at that column's height, and on to a column at least 128 further
 * whose surface is within 8 lines of that height, giving up after 128 columns
 * that are not. It then draws the bridge's pieces and makes its line the
 * surface of the columns under it. Only the final jump differs: the original's
 * goes to the epilogue in 0x128496, which is in unit_128258.c. */
void sub_128a7b(void)
{
    int x, start, end, level, count, i;

    x = 48;
    while ((dat_30b9b0[x] < 100 || dat_30b9b0[x] > 334) && x < 960)
        x++;
    start = 0;
    end = 0;
    level = 0;
    while (start == 0 && x < 960) {
        x++;
        if (dat_30b9b0[x] > 366 || dat_30b9b0[x] < 100) {
            start = x - 1;
            level = dat_30b9b0[x - 1];
        }
    }
    count = 0;
    while (start != 0 && end == 0 && x < 960) {
        x++;
        if (dat_30b9b0[x] < 366 && dat_30b9b0[x] > 100) {
            if (x < start + 128)
                start = 0;
            if (dat_30b9b0[x] < level - 8 || dat_30b9b0[x] > level + 8) {
                count++;
                if (count > 128)
                    start = 0;
            } else {
                end = x - 96;
            }
        }
    }
    if (start != 0 && end != 0) {
        level -= 12;
        x = start - 32;
        sub_12808b(dat_1ea290, 224, 175, 32, 25, dat_2addb0, x,
                   level, 320, 960, 400, 0);
        level -= 16;
        x += 32;
        sub_12808b(dat_1ea290, 224, 175, 32, 25, dat_2addb0, x,
                   level, 320, 960, 400, 0);
        while (x < end) {
            x += 32;
            sub_12808b(dat_1ea290, 256, 175, 32, 9, dat_2addb0, x,
                       level, 320, 960, 400, 0);
        }
        x += 32;
        sub_12808b(dat_1ea290, 288, 175, 32, 25, dat_2addb0, x,
                   level, 320, 960, 400, 0);
        x += 32;
        sub_12808b(dat_1ea290, 288, 175, 32, 25, dat_2addb0, x,
                   level + 16, 320, 960, 400, 0);
        for (i = start - 8; i < x && i < 960; i++)
            dat_30b9b0[i] = level;
    }
}

/* 0x128cbe: draws a column from 32 to 928 whose surface is within lines 32 to
 * 334, and a line of it for something to stand on, with the cell map left out
 * of what is solid: with `below` 0, the first solid line from 16 down, or 400.
 * Else it goes up from line 366: up to what is solid, and on through it; if 5
 * lines under where that ends is solid, it starts again from the top and goes
 * down to what is solid. */
void sub_128cbe(int *px, int *py, int below)
{
    int x, y;

    dat_33706a.field_1864 = 0;
    x = sub_135992(0, 0x380) + 32;
    while (dat_30b9b0[x] < 32 || dat_30b9b0[x] > 334)
        x = sub_135992(0, 0x380) + 32;
    if (below != 0) {
        y = 366;
        if (!SOLID(x, y)) {
            while (!SOLID(x, y--) && y > 16)
                ;
        }
        while (SOLID(x, y--) && y > 16)
            ;
        y += 3;
        if (SOLID(x, y - 8)) {
            y = 0;
            while (!SOLID(x, y++) && y < 400)
                ;
        }
    } else {
        y = 16;
        while (!SOLID(x, y) && y < 400)
            y++;
    }
    *px = x;
    *py = y;
}

/* 0x128fcb: whether a place, in 512ths of a pixel, is within 23 pixels both
 * ways of one of the 16 worms' field_18 and field_1c, or on line 16 or above or
 * line 374 or below. */
int sub_128fcb(int x, int y)
{
    int i, found;

    x /= 512;
    y /= 512;
    found = 0;
    for (i = 0; i < 16 && !found; i++) {
        if ((abs(dat_33706a.field_04d8[i].field_18 / 512 - x) < 24
             && abs(dat_33706a.field_04d8[i].field_1c / 512 - y) < 24)
            || y <= 16 || y >= 374)
            found = 1;
    }
    return found;
}

/* 0x129062: the first solid line of a column from 16 down, above line 334, or
 * -1. Only the final jump differs: the original's goes to the epilogue in
 * 0x128496. */
int sub_129062(int x)
{
    int y;

    y = 16;
    while (y < 334 && !SOLID(x, y))
        y++;
    if (y >= 334)
        y = -1;
    return y;
}
