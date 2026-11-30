/* WRMS.EXE (Worms, Team17, 1995), code object, 0x128183-0x129dd7: a copy of
 * a picture with clipping, and the landscape's picture made and loaded.
 * Pictures placed on its surface, the marking of its solid runs, textures, its
 * clearing and single pixels; a line of surface drawn at random, a bridge,
 * places for things to stand on it and tests of a place; the worms and the
 * objects of 0x337182 put on it; the pictures drawn by hand that belong to a
 * landscape file, and the loading of such a file with its line of settings;
 * and a landscape made from a number. One translation unit, which starts at
 * 0x128183 or earlier: shared epilogues tie 0x128496 to 0x1299c9, and the
 * padding ahead of 0x129a13's jump table puts the object's start at 3 modulo 4
 * before 0x128496 (docs/units.md). Whether it also holds unit_128003.c, ahead
 * of it, is not shown. */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "worms.h"

/* 0x128183: copies the part of a picture at (sx, sy) to (x, y), leaving out
 * the lines from `bottom` down and line 0 and above, and the columns outside 1
 * to dst_pitch - 1. With dat_16dd6f set, calls 0x12a65c first. */
void sub_128183(const uint8_t *src, int sx, int sy, int width, int height,
                uint8_t *dst, int x, int y, int src_pitch, int dst_pitch,
                int bottom)
{
    int row, i;

    src = src + sy * src_pitch + sx;
    dst = dst + y * dst_pitch + x;
    if (dat_16dd6f != 0)
        sub_12a65c(src, dst, width, height, src_pitch, dst_pitch);
    for (row = 0; row < height; row++) {
        if (y + row > 0 && y + row < bottom) {
            for (i = 0; i < width; i++) {
                if (x + i > 0 && x + i < dst_pitch)
                    dst[i] = src[i];
            }
        }
        src += src_pitch;
        dst += dst_pitch;
    }
}


/* A picture's rectangle in the 320-wide sheet at 0x1ea290. */
typedef struct {
    int32_t x, y, width, height;
} rect16e994_t;
STATIC_ASSERT(rect16e994_t_size, sizeof(rect16e994_t) == 0x10);
extern rect16e994_t dat_16e994[];

/* The sine table the surface follows, one value per degree, scaled by 65536
 * (inferred from the division). */
extern const int32_t dat_16530f[360];

/* The parts of the palette that 0x129471 and 0x1294e1 put aside: 16 and 48
 * colours of 4 bytes. */
extern uint8_t dat_3590b0[64];
extern uint8_t dat_3590f0[192];

/* The length that goes with each of the tracks a landscape's settings name. */
extern int32_t dat_16ddbb[14];
/* The values the three settings of 0x1296fe choose among. */
extern int32_t dat_1721e0[3], dat_1721ec[3], dat_1721f8[4];

/* The extensions "BK1", "BK2", "PCX" and "INF", and the settings of a
 * landscape without a file of them. */
extern char dat_161978[], dat_16197c[], dat_161980[], dat_161984[];
extern char dat_161988[];

extern int sub_131b8c(int x, int y);

/* 0x128258: stands pictures on the landscape's surface: at every twelfth
 * column that has one, if a draw of 0 to `chance` gives 0, picture `first` plus
 * a draw of 0 to `range`, mirrored or not by a third draw, with its bottom 4
 * lines below the lowest surface under it; then goes `skip` columns on. It is
 * left out where it would reach the right edge, the surface is too low or too
 * uneven under it, it would start above line 33, or one of three points 2
 * lines below the lowest surface is empty. The loop after those tests reads
 * the same pixel every time. The body differs: ours keeps the width and the
 * height in other stack slots and registers, and adds up the three points'
 * subscripts in other orders. */
void sub_128258(int skip, int chance, int range, int first)
{
    int x, i, n, width, height, top, bottom, quarter, empty, y;

    for (x = 0; x < 960; x++) {
        if (x % 12 == 0 && sub_128021(0, chance) == 0 && dat_30b9b0[x] > 0) {
            n = first + sub_128021(0, range);
            width = dat_16e994[n].width;
            height = dat_16e994[n].height;
            if (x + width < 960) {
                top = 400;
                bottom = 32;
                for (i = x; i < x + width; i++) {
                    if (top > dat_30b9b0[i])
                        top = dat_30b9b0[i];
                    if (bottom < dat_30b9b0[i])
                        bottom = dat_30b9b0[i];
                }
                quarter = width / 4;
                empty = 0;
                if (dat_2addb0[(bottom + 2) * 960 + x + quarter + quarter / 2]
                    == 128)
                    empty = 1;
                if (dat_2addb0[(bottom + 2) * 960 + x + quarter * 2
                               + quarter / 2] == 128)
                    empty = 1;
                if (dat_2addb0[(bottom + 2) * 960 + x + quarter * 3
                               + quarter / 2] == 128)
                    empty = 1;
                for (i = 0; i < width && !empty; i++) {
                    if (dat_2addb0[(bottom + 2) * 960 + x] == 128)
                        empty = 1;
                }
                if (bottom < 334 && bottom - top < 32) {
                    y = bottom + 4 - height;
                    if (y > 32 && !empty) {
                        sub_12808b(dat_1ea290, dat_16e994[n].x, dat_16e994[n].y,
                                   width, height, dat_2addb0, x, y, 320, 960,
                                   400, sub_128021(0, 1));
                    }
                }
            }
            x += skip;
        }
    }
}

/* 0x128496: marks each column of the landscape: its runs of pixels that are not
 * 128 take turns between ending marks: counting the pixels that are not 128 from
 * the top, the odd ones become 129 and the even ones 130. Notes in dat_30b9b0
 * the line of the first 129. */
void sub_128496(void)
{
    int x, y, odd;

    for (x = 0; x < 960; x++) {
        dat_30b9b0[x] = 0;
        odd = 0;
        y = 0;
        while (y < 400) {
            if (dat_2addb0[y * 960 + x] != 128) {
                odd ^= 1;
                if (odd != 0) {
                    dat_2addb0[y * 960 + x] = 129;
                    if (dat_30b9b0[x] == 0)
                        dat_30b9b0[x] = y;
                } else {
                    dat_2addb0[y * 960 + x] = 130;
                }
            }
            y++;
        }
    }
}

/* 0x128517: fills each column below a pixel marked 129, up to the next marked
 * 130, with a texture of 128x128 pixels in a 320-wide picture. */
void sub_128517(const uint8_t *texture)
{
    int x, y;

    for (x = 0; x < 960; x++) {
        y = 0;
        for (; y < 400; y++) {
            if (dat_2addb0[y * 960 + x] == 129) {
                y++;
                while (dat_2addb0[y * 960 + x] != 130 && y < 400) {
                    dat_2addb0[y * 960 + x] =
                        (texture + (y & 127) * 320)[x & 127];
                    y++;
                }
            }
        }
    }
}

/* 0x128598: puts a strip 32 wide and 8 high of a 320-wide picture, repeated
 * along the columns, from each pixel of the value `mark` downwards, stopping at
 * a pixel of 130. */
void sub_128598(const uint8_t *strip, int mark)
{
    int x, y, i;

    for (x = 0; x < 960; x++) {
        y = 0;
        for (; y < 400; y++) {
            if (dat_2addb0[y * 960 + x] == mark) {
                for (i = 0;
                     i < 8 && y < 400 && dat_2addb0[y * 960 + x] != 130;
                     y++, i++)
                    dat_2addb0[y * 960 + x] = strip[i * 320 + (x & 31)];
            }
        }
    }
}

/* 0x12862b: as 0x128598, over pixels of 130 too. */
void sub_12862b(const uint8_t *strip, int mark)
{
    int x, y, i;

    for (x = 0; x < 960; x++) {
        y = 0;
        for (; y < 400; y++) {
            if (dat_2addb0[y * 960 + x] == mark) {
                for (i = 0; i < 8 && y < 400; y++, i++)
                    dat_2addb0[y * 960 + x] = strip[i * 320 + (x & 31)];
            }
        }
    }
}

/* 0x1286a7: empties the landscape: all of its pixels become 128. */
void sub_1286a7(void)
{
    int i;

    for (i = 0; i < 400 * 960;)
        dat_2addb0[i++] = 128;
}

/* 0x1286bc: sets a pixel of the landscape, if it is inside it. */
void sub_1286bc(int x, int y, uint8_t value)
{
    if (x >= 0 && x < 960 && y >= 0 && y < 400)
        dat_2addb0[y * 960 + x] = value;
}

/* 0x1286e9: a pixel of the landscape, 0 outside it. */
int sub_1286e9(int x, int y)
{
    if (x >= 0 && x < 960 && y >= 0 && y < 400)
        return dat_2addb0[y * 960 + x];
    return 0;
}



/* 0x12871f: draws a line of pixels of the value 1 across the empty landscape,
 * from the left edge until its pen leaves the right one: its height follows a
 * sine whose angle, base and amplitude wander at random, and where the angle's
 * half turn is within 40 of its ends the pen may turn back for a stretch. It
 * also finds the leftmost and rightmost columns of its stretches more than 80
 * wide above line 330, which nothing reads. The body differs: ours has other
 * stack slots, makes the first assignments in another order and is 4 bytes
 * shorter. */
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
 * surface of the columns under it. */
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
 * -1. */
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


/* 0x1290fc: places the worms of the match's sides. With dat_1719b0 set, each at
 * a place of 0x128cbe's, from above and from below by turns, that is clear of
 * the others, in 513 tries. Else each side's four, 24 columns apart and 128
 * between sides, from column 32, each at the first line 0x129062 gives from the
 * next column on. Sets dat_16f3a4 if one cannot be placed. The loop that is to
 * skip columns by their surface asks for it to be under line 8 and over line
 * 334 at once, and never runs. */
void sub_1290fc(void)
{
    int x, y, i, j, n, below, placed;

    x = 0;
    y = 0;
    below = 0;
    if (dat_1719b0 != 0) {
        for (i = 0; i < dat_16dcd3 * 4; i++) {
            n = 0;
            do {
                sub_128cbe(&x, &y, below);
                below ^= 1;
            } while (sub_128fcb(x << 9, y << 9) && n++ < 512);
            if (n < 512) {
                dat_33706a.field_04d8[i].field_18 = x << 9;
                dat_33706a.field_04d8[i].field_1c = (y - 1) << 9;
                dat_33706a.field_04d8[i].field_20 =
                    dat_33706a.field_04d8[i].field_18;
                dat_33706a.field_04d8[i].field_24 =
                    dat_33706a.field_04d8[i].field_1c;
            } else {
                dat_16f3a4 = 1;
            }
        }
    } else {
        placed = 0;
        x = 32;
        for (i = 0; i < dat_16dcd3 && x < 960; i++) {
            while (dat_30b9b0[x] < 8 && dat_30b9b0[x] > 334 && x < 928)
                x++;
            for (j = 0; j < 4; j++) {
                y = -1;
                while (y < 0 && x < 928) {
                    x++;
                    y = sub_129062(x);
                }
                if (x < 928) {
                    dat_33706a.field_04d8[i * 4 + j].field_18 = x << 9;
                    dat_33706a.field_04d8[i * 4 + j].field_1c = y << 9;
                    placed++;
                }
                x += 24;
            }
            x += 128;
        }
        if (placed < dat_16dcd3 * 4)
            dat_16f3a4 = 1;
    }
}

/* 0x1292a8: places the dat_171a3c objects of field_0118, each 2 lines above a
 * place of 0x128cbe's that is clear of the worms, of what 0x131b8c looks for
 * and of what is solid, in 513 tries; one that cannot be placed gets 0 as its
 * field_00. With dat_171b98 set, one in five gets -1 in field_1c. */
void sub_1292a8(void)
{
    int x, y, i, n;

    for (i = 0; i < dat_171a3c; i++) {
        n = 0;
        do {
            sub_128cbe(&x, &y, 0);
            y -= 2;
        } while ((sub_128fcb(x << 9, y << 9) || sub_131b8c(x, y)
                  || SOLID(x, y)) && n++ < 512);
        if (n < 512) {
            dat_33706a.field_0118[i].field_10 = 0;
            dat_33706a.field_0118[i].field_14 = 0;
            dat_33706a.field_0118[i].field_18 = 0;
            dat_33706a.field_0118[i].field_00 = x << 9;
            dat_33706a.field_0118[i].field_20 = 0;
            dat_33706a.field_0118[i].field_04 = y << 9;
            if (dat_171b98 != 0 && sub_128021(0, 4) == 0)
                dat_33706a.field_0118[i].field_1c = -1;
            else
                dat_33706a.field_0118[i].field_1c = 0;
            dat_33706a.field_0118[i].field_24 = 0;
        } else {
            dat_33706a.field_0118[i].field_00 = 0;
        }
    }
}

/* 0x129401: empties the landscape's lines 384 to 399. */
void sub_129401(void)
{
    int i;

    for (i = 384 * 960; i < 400 * 960;)
        dat_2addb0[i++] = 128;
}

/* 0x129419: notes in dat_30b9b0 the first line of each column that is not
 * empty, 0 where the column is. */
void sub_129419(void)
{
    int x, y;

    for (x = 0; x < 960; x++) {
        dat_30b9b0[x] = 0;
        y = 0;
        for (; y < 400; y++) {
            if (dat_2addb0[y * 960 + x] != 128) {
                dat_30b9b0[x] = y;
                y = 400;
            }
        }
    }
}

/* 0x129471: copies a picture of 200 lines of 320 pixels to lines of 324, adding
 * 16 to each pixel and repeating each line's first 4 after it; fills the 56
 * lines after it with the colour at the start of the next to last of its
 * lines; and puts 16 colours of dat_3350b0 aside. */
void sub_129471(const uint8_t *src, uint8_t *dst)
{
    int i, y;
    uint8_t c;
    uint8_t fill;

    for (y = 0; y < 200; y++) {
        for (i = 0; i < 320; i++) {
            c = src[i];
            c += 16;
            dst[i] = c;
        }
        *(int32_t *)(dst + 320) = *(int32_t *)dst;
        src += 320;
        dst += 324;
    }
    dst -= 324;
    fill = dst[-324];
    for (i = 0; i < 56 * 324; i++)
        dst[i] = fill;
    for (i = 0; i < 64;) {
        dat_3590b0[i] = dat_3350b0[i];
        i++;
    }
}

/* 0x1294e1: as 0x129471, for a picture whose pixels of 0 become 128 and the
 * others move by 128; puts 48 colours aside. */
void sub_1294e1(const uint8_t *src, uint8_t *dst)
{
    int i;
    uint8_t c;
    int y;
    uint8_t fill;

    y = 0;
    while (y < 200) {
        for (i = 0; i < 320; i++) {
            c = src[i];
            if (c == 0)
                c = 128;
            else
                c += 128;
            dst[i] = c;
        }
        *(int32_t *)(dst + 320) = *(int32_t *)dst;
        src += 320;
        dst += 324;
        y++;
    }
    dst -= 324;
    fill = dst[-324];
    for (i = 0; i < 56 * 324; i++)
        dst[i] = fill;
    for (i = 0; i < 192;) {
        dat_3590f0[i] = dat_3350b0[i];
        i++;
    }
}

/* 0x129574: puts the colours set aside back into dat_3350b0, from its 17th and
 * its 129th colour. */
void sub_129574(void)
{
    int i;

    for (i = 0; i < 64;) {
        dat_3350b0[64 + i] = dat_3590b0[i];
        i++;
    }
    for (i = 0; i < 192;) {
        dat_3350b0[512 + i] = dat_3590f0[i];
        i++;
    }
}


/* 0x1295a1: loads the pictures "BK1" and "BK2" beside the file named in
 * dat_1fcf90, if the first is there, with dat_16f686's first field set, and
 * puts the name's extension back to "PCX". A picture is read only if it is
 * shorter than 0x10000 bytes. dat_16dd87 is 0x8888 once the pictures are the
 * file's own. */
void sub_1295a1(void)
{
    int length;
    char *ext;

    dat_16dd87 = 0;
    dat_16dd83 = -1;
    dat_16f686.field_00 = 1;
    ext = &dat_1fcf90[strlen(dat_1fcf90) - 3];
    sub_14a29d(ext, dat_161978);
    length = sub_11655b(dat_1fcf90);
    if (length != 0) {
        if (sub_116752(dat_1fcf90, dat_176350, 0x10000) == 0) {
            if (sub_116c8f(dat_176350, dat_2addb0, dat_3350b0, length)) {
                sub_129471(dat_2addb0, dat_30c8b0);
                dat_16dd87 = 0x8888;
                ext = &dat_1fcf90[strlen(dat_1fcf90) - 3];
    sub_14a29d(ext, dat_16197c);
                length = sub_11655b(dat_1fcf90);
                if (sub_116752(dat_1fcf90, dat_176350, 0x10000) == 0) {
                    if (sub_116c8f(dat_176350, dat_2addb0, dat_3350b0, length))
                        sub_1294e1(dat_2addb0, dat_320cb0);
                } else {
                    dat_16dd87 = 0;
                }
            }
        }
    }
    ext = &dat_1fcf90[strlen(dat_1fcf90) - 3];
    sub_14a29d(ext, dat_161980);
    dat_16f686.field_00 = 0;
}

/* 0x1296fe: looks up three settings, each held to its table's entries. */
void sub_1296fe(int first, int second, int third)
{
    if (first < 0)
        first = 0;
    if (first > 2)
        first = 2;
    dat_33706a.field_1952 = dat_1721e0[first];
    if (second < 0)
        second = 0;
    if (second > 2)
        second = 2;
    dat_33706a.field_1956 = dat_1721ec[second];
    if (third < 0)
        third = 0;
    if (third > 3)
        third = 3;
    dat_33706a.field_195a = dat_1721f8[third];
}

/* 0x129753: loads the landscape file named in dat_1fcf90: its pictures
 * (0x1295a1), the picture itself, after clearing its first 32 lines, and the
 * numbers of the file "INF" beside it, or else "1,1,1,0,0,0": the three of
 * 0x1296fe, the colours' move unless the landscape has pictures of its own
 * (then the number is passed over), dat_16dd8b and, less 3, dat_16dd8f. Then
 * puts the worms and the objects on it. Sets dat_16f3a4 if the picture cannot
 * be loaded. */
void sub_129753(void)
{
    int length;
    char *ext;
    char *p;
    int a, b, c;
    int i;

    dat_16dd87 = 0;
    sub_1295a1();
    length = sub_11650a(dat_1fcf90);
    sub_11666b(dat_1fcf90, dat_176350);
    if (!sub_116c1f(dat_176350, dat_2addb0, dat_3350b0, length)) {
        dat_16dd7f = -1;
        dat_16dd83 = -1;
        dat_16f3a4 = 1;
        dat_16dd7b = 0;
        return;
    }
    for (i = 0; i < 32 * 960; i += 4)
        *(uint32_t *)(dat_2addb0 + i) = 0x80808080;
    ext = &dat_1fcf90[strlen(dat_1fcf90) - 3];
    sub_14a29d(ext, dat_161984);
    sub_14a29d((char *)dat_1ea290, dat_161988);
    sub_116752(dat_1fcf90, dat_1ea290, 128);
    p = (char *)dat_1ea290;
    a = strtol(p, &p, 10);
    p++;
    b = strtol(p, &p, 10);
    p++;
    c = strtol(p, &p, 10);
    p++;
    sub_1296fe(a, b, c);
    if (dat_16dd87 != 0x8888) {
        dat_16dd87 = strtol(p, &p, 10);
        p++;
        if (dat_16dd87 > 5)
            dat_16dd87 = 0;
        if (dat_16dd87 < 0)
            dat_16dd87 = 0;
    } else {
        sub_129574();
        strtol(p, &p, 10);
        p++;
    }
    dat_16dd8b = strtol(p, &p, 10);
    p++;
    if (dat_16dd8b > 3)
        dat_16dd8b = 0;
    if (dat_16dd8b < 0)
        dat_16dd8b = 0;
    dat_16dd8f = strtol(p, &p, 10) + 3;
    p++;
    if (dat_16dd8f < 3)
        dat_16dd8f = 3;
    if (dat_16dd8f > 13)
        dat_16dd8f = 13;
    dat_16ddf3[18].track = dat_16dd8f;
    dat_16ddf3[18].ticks = dat_16ddbb[dat_16dd8f];
    sub_129419();
    dat_3354d0 = -1;
    dat_3354cc = -1;
    sub_110b94();
    sub_129401();
    sub_129eb7();
    dat_16f3a4 = 0;
    sub_1290fc();
    sub_1292a8();
    dat_16dd7b = 0;
    if (dat_16f3a4 != 0 && dat_171ba0 != 0)
        dat_16dce3 = 0;
}

/* 0x1299c9: the third setting of 0x1296fe as the options have it, not held to
 * the table's entries. */
void sub_1299c9(void)
{
    dat_33706a.field_195a = dat_1721f8[dat_171b78];
}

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
                dat_164322[26 + i] = dat_1642f9[26 + i] = dat_16434b[26 + i];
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
