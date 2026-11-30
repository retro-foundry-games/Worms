/* WRMS.EXE (Worms, Team17, 1995), code object, 0x1303cb-0x130da9: the unit of
 * unit_12a0c2.c goes on here after unit_12fd0c.c (docs/units.md): the blasts'
 * flashes, and the ticks of field_0118 and field_0000. All but 0x130479 end in
 * jumps into epilogues of earlier routines of the unit, and alone in this file
 * read DIFF. Judge them with the texts of unit_12fd0c.c and of this file,
 * after their includes, appended to unit_12a0c2.c. With 0x12fd0c, 0x12fdeb,
 * 0x1304ea and 0x130989 left out of that copy, 0x1303cb and 0x130914 match;
 * with any of them in, ours keeps the shared epilogue elsewhere, and routines
 * that matched differ in the distances of their jumps. */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>
#include <stdlib.h>

#include "worms.h"

/* A part of a sheet of dat_201db0, from its byte x on line sheet. */
typedef struct {
    int32_t x, sheet, width, height;
} rec16e854_t;
STATIC_ASSERT(rec16e854_t_size, sizeof(rec16e854_t) == 0x10);
/* The pictures of a flash. How many there are is not known. */
extern rec16e854_t dat_16e854[];

/* 0x1303cb: draws a picture of dat_16e854 for each entry of field_1794 in use:
 * the one of its age, 10 further on for a size below 45, and 12 to the left for
 * one below 32. Kept, not matched: MATCH in the joined copy described above,
 * with the two cuts. */
void sub_1303cb(void)
{
    int i, left, picture;

    for (i = 0; i < 8; i++) {
        if (dat_33706a.field_1794[i].field_00 != 0) {
            if (dat_33706a.field_1794[i].field_0c < 32)
                left = -12;
            else
                left = 0;
            if (dat_33706a.field_1794[i].field_0c >= 45)
                picture = dat_33706a.field_1794[i].field_08;
            else
                picture = dat_33706a.field_1794[i].field_08 + 10;
            sub_118076(dat_201db0[dat_16e854[picture].sheet]
                           + dat_16e854[picture].x,
                       dat_33706a.field_1794[i].field_00 / 512 + left,
                       dat_33706a.field_1794[i].field_04 / 512,
                       dat_16e854[picture].width, dat_16e854[picture].height);
        }
    }
}

/* 0x130479: starts the first free entry of field_0118 at (x, y), at rest, or
 * entry 0 if none is free. */
void sub_130479(int x, int y)
{
    int i;

    i = 0;
    while (i < 24 && dat_33706a.field_0118[i].field_00 != 0)
        i++;
    if (i >= 24)
        i = 0;
    dat_33706a.field_0118[i].field_04 = y;
    dat_33706a.field_0118[i].field_00 = x;
    dat_33706a.field_0118[i].field_10 = 0;
    dat_33706a.field_0118[i].field_14 = 0;
    dat_33706a.field_0118[i].field_18 = 0;
    dat_33706a.field_0118[i].field_1c = 0x600;
    dat_33706a.field_0118[i].field_24 = 0;
    dat_33706a.field_0118[i].field_20 = 0;
}

/* 0x1304ea: the tick of field_0118. Each entry in use falls, turns its picture
 * with its speed across, bounces off the landscape (0x12a406, 0x12c038), with
 * a sound for a fast bounce, and ends off the bottom or the sides. One in a
 * box with a worm that 0x12d987 finds goes off at once, or, with dat_171b9c
 * set and field_1c 0, after a delay in field_20 of 50 for each step of
 * dat_171b9c (at 4, a random one from 2 to 150), with a sound every 16; either
 * way the worm of field_18be is first put back by its speed. Kept, not
 * matched: with this file less 0x130989 appended, with the two files between,
 * to unit_12a0c2.c, only the final jump differs. */
void sub_1304ea(void)
{
    int i, x, y, old_x, old_y, hit_x, hit_y, speed_x, speed_y, turn;

    for (i = 0; i < 24; i++) {
        if (dat_33706a.field_0118[i].field_00 != 0) {
            dat_33706a.field_0118[i].field_14 += dat_33706a.field_1952;
            dat_33706a.field_0118[i].field_08 =
                dat_33706a.field_0118[i].field_00;
            dat_33706a.field_0118[i].field_0c =
                dat_33706a.field_0118[i].field_04;
            dat_33706a.field_0118[i].field_00 +=
                dat_33706a.field_0118[i].field_10;
            dat_33706a.field_0118[i].field_04 +=
                dat_33706a.field_0118[i].field_14;
            x = dat_33706a.field_0118[i].field_00 / 512;
            y = dat_33706a.field_0118[i].field_04 / 512;
            if (dat_33706a.field_0118[i].field_24 < 0)
                dat_33706a.field_0118[i].field_24 = 0;
            if (dat_33706a.field_0118[i].field_24 != 0)
                dat_33706a.field_0118[i].field_24--;
            if (dat_33706a.field_0118[i].field_10 != 0)
                dat_33706a.field_1b12 = 50;
            old_x = dat_33706a.field_0118[i].field_08 / 512;
            old_y = dat_33706a.field_0118[i].field_0c / 512;
            turn = dat_33706a.field_0118[i].field_10 / 64;
            if (turn == 0 && dat_33706a.field_0118[i].field_10 >= 0)
                turn = 1;
            if (turn == 0 && dat_33706a.field_0118[i].field_10 < 0)
                turn = -1;
            dat_33706a.field_0118[i].field_18 += turn;
            dat_33706a.field_0118[i].field_18 &= 0x7f;
            if (sub_12a406(i, &x, &y, old_x, old_y, &hit_x, &hit_y)) {
                dat_33706a.field_0118[i].field_00 =
                    (x << 9) | (dat_33706a.field_0118[i].field_00 & 0x1ff);
                dat_33706a.field_0118[i].field_04 =
                    (y << 9) | (dat_33706a.field_0118[i].field_04 & 0x1ff);
                speed_x = dat_33706a.field_0118[i].field_10;
                speed_y = dat_33706a.field_0118[i].field_14;
                sub_12c038(x, y, &speed_x, &speed_y, 0);
                dat_33706a.field_0118[i].field_10 = speed_x;
                dat_33706a.field_0118[i].field_14 = speed_y;
                if (speed_x == 0)
                    dat_33706a.field_0118[i].field_18 = 0;
                if (abs(speed_y) > 0x100 || abs(speed_x) > 0x100)
                    sub_13b472(40, sub_1183b9(x << 9), 255,
                               dat_33706a.field_1876);
            }
            if (sub_12d987((x - 1) * 512, (y - 2) * 512, 0x2400, 0x2c00)
                && dat_33706a.field_191e == 0 && WORM.field_04 != 24
                && (dat_33706a.field_1a92 == 0
                    || (dat_33706a.field_0118[i].field_1c == 0
                        && dat_33706a.field_1a92 != 0))
                && dat_33706a.field_0118[i].field_1c != -1) {
                if (dat_171b9c != 0
                    && dat_33706a.field_0118[i].field_1c == 0) {
                    if (dat_33706a.field_0118[i].field_20 == 0) {
                        if (dat_171b9c == 4)
                            dat_33706a.field_0118[i].field_20 =
                                sub_128021(2, 150) & ~1;
                        else
                            dat_33706a.field_0118[i].field_20 =
                                dat_171b9c * 50;
                    }
                } else {
                    dat_33706a.field_0118[i].field_00 = 0;
                    dat_33706a.field_04d8[dat_33706a.field_18be].field_18 -=
                        dat_33706a.field_04d8[dat_33706a.field_18be].field_10;
                    dat_33706a.field_04d8[dat_33706a.field_18be].field_1c -=
                        dat_33706a.field_04d8[dat_33706a.field_18be].field_14;
                    sub_12b335((x - 24) * 512, (y - 24) * 512, 45, 50, 5);
                }
            }
            if (dat_33706a.field_0118[i].field_20 != 0) {
                int fuse = dat_33706a.field_0118[i].field_20;

                if ((fuse & 15) == 0)
                    sub_13b472(30,
                               sub_1183b9(dat_33706a.field_0118[i].field_00),
                               128, dat_33706a.field_1876);
                dat_33706a.field_0118[i].field_20 -= 2;
                if (dat_33706a.field_0118[i].field_20 == 0) {
                    dat_33706a.field_0118[i].field_00 = 0;
                    dat_33706a.field_04d8[dat_33706a.field_18be].field_18 -=
                        dat_33706a.field_04d8[dat_33706a.field_18be].field_10;
                    dat_33706a.field_04d8[dat_33706a.field_18be].field_1c -=
                        dat_33706a.field_04d8[dat_33706a.field_18be].field_14;
                    sub_12b335((x - 24) * 512, (y - 24) * 512, 45, 50, 5);
                }
            }
            if (y > 382 || (uint32_t)x > 960) {
                if (y > 382)
                    sub_129e61(x << 9, 128);
                dat_33706a.field_0118[i].field_00 = 0;
            }
        }
    }
}

/* 0x130914: draws the entries of field_0118 in use, 16 by 7, by field_18 from
 * sheet 357. Kept, not matched: as 0x1303cb. */
void sub_130914(void)
{
    int i;

    for (i = 0; i < 24; i++) {
        if (dat_33706a.field_0118[i].field_00 != 0)
            sub_118076(dat_201db0[357]
                           + dat_33706a.field_0118[i].field_18 / 16 * 16,
                       dat_33706a.field_0118[i].field_00 / 512 - 4,
                       dat_33706a.field_0118[i].field_04 / 512 - 4, 16, 7);
    }
}

/* 0x130989: the tick of field_0000, where field_10 is a weapon's number. Each
 * entry in use moves, and falls up to a speed of 0x2000. One of 67 that is on
 * something solid, or just above it, gets a fuse of 12 in field_14, goes off
 * as it ends, and until then draws its shape into the landscape: every fourth
 * step, and at any step while it moves down faster than 100 or across faster
 * than 0x400. Any other goes off on touching: 54 with a radius of 55; else with
 * 45 and twice the current worm's field_70, if its team's field_0f98 has
 * field_04 set and dat_172228 is 0; else with 24. Differs: in the solid tests
 * other registers hold the cell's and the pixel's offsets; the two parts of the
 * blast's place that the original keeps in its frame lie the other way round;
 * the last arm takes other registers; and ours does not end as the original
 * does, with a jump to the epilogue of 0x12a0c2. */
void sub_130989(void)
{
    int i, x, y;

    for (i = 0; i < 10; i++) {
        if (dat_33706a.field_0000[i].field_00 != 0) {
            dat_33706a.field_1b12 = 50;
            dat_33706a.field_0000[i].field_00 +=
                dat_33706a.field_0000[i].field_08;
            dat_33706a.field_0000[i].field_04 +=
                dat_33706a.field_0000[i].field_0c;
            if (dat_33706a.field_0000[i].field_0c < 0x2000)
                dat_33706a.field_0000[i].field_0c += dat_33706a.field_1952;
            if (dat_33706a.field_0000[i].field_08 > 0)
                dat_33706a.field_0000[i].field_18 += 8;
            else
                dat_33706a.field_0000[i].field_18 -= 8;
            x = dat_33706a.field_0000[i].field_00 / 512;
            y = dat_33706a.field_0000[i].field_04 / 512;
            dat_33706a.field_0000[i].field_18 &= 0x7f;
            if (y > 8 && y < 386 && (uint32_t)x < 960) {
                if (dat_33706a.field_0000[i].field_10 == 67) {
                    if (dat_33706a.field_0000[i].field_14 == 0) {
                        if (SOLID(x, y) || SOLID(x, y + 1))
                            dat_33706a.field_0000[i].field_14 = 12;
                    }
                    if (dat_33706a.field_0000[i].field_14 != 0) {
                        dat_33706a.field_0000[i].field_14--;
                        if (dat_33706a.field_0000[i].field_14 == 0) {
                            dat_33706a.field_0000[i].field_00 = 0;
                            sub_12b335((x - 8) * 512, (y - 28) * 512, 55,
                                       WORM.field_70, 10);
                        } else if ((dat_33706a.field_0000[i].field_14 & 3) == 0
                                   || dat_33706a.field_0000[i].field_0c > 100
                                   || abs(dat_33706a.field_0000[i].field_08)
                                      > 0x400) {
                            sub_12f526(dat_201db0[721] + 272, dat_2addb0,
                                       x, y, 11, 11, 320, 960);
                        }
                    }
                } else if (SOLID(x, y) || SOLID(x, y + 1)) {
                    dat_33706a.field_0000[i].field_00 = 0;
                    if (dat_33706a.field_0000[i].field_10 == 54)
                        sub_12b335((x - 8) * 512, (y - 28) * 512, 55,
                                   WORM.field_70, 10);
                    else if (dat_33706a.field_0f98[dat_33706a.field_1876 / 4]
                                 .field_04 != 0 && dat_172228 == 0)
                        sub_12b335((x - 8) * 512, (y - 28) * 512, 45,
                                   WORM.field_70 * 2, 10);
                    else
                        sub_12b335((x - 8) * 512, (y - 28) * 512, 24,
                                   WORM.field_70, 10);
                }
            }
            if (y > 386 || (uint32_t)x > 960) {
                if (y > 386) {
                    if (dat_33706a.field_0000[i].field_10 == 54
                        || dat_33706a.field_0000[i].field_10 == 67)
                        sub_129e61(x << 9, 255);
                    else
                        sub_129e61(x << 9, 128);
                }
                dat_33706a.field_0000[i].field_00 = 0;
            }
        }
    }
}
