/* WRMS.EXE (Worms, Team17, 1995), code object, 0x130da9-0x131533: the unit of
 * unit_12a0c2.c goes on here after unit_1303cb.c (docs/units.md): the drawing
 * of field_0000, field_1368, and a test and a copy of a picture at a place of
 * the landscape. All but 0x130edd end in jumps into epilogues of earlier
 * routines of the unit, and alone in this file read DIFF. Judge them with the
 * texts of unit_12fd0c.c, of unit_1303cb.c and of this file, after their
 * includes, appended to unit_12a0c2.c. With 0x12fd0c, 0x12fdeb, 0x1304ea,
 * 0x130989, 0x130fef and 0x13131b left out of that copy, 0x130da9, 0x131253
 * and 0x13148f match, as 0x130edd does anywhere; with any of those six in,
 * ours keeps the shared epilogue elsewhere, and routines that matched differ
 * in the distances of their jumps. */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>
#include <stdlib.h>

#include "worms.h"

/* The flags' pictures, 16 bytes apart, 320 wide: just ahead of dat_201db0. */
extern uint8_t dat_1ffd30[];

/* 0x130da9: draws the entries of field_0000 in use, with field_18 for the
 * frame: for 54 from sheet 595, 16 by 11; for 67 from sheet 769, 7 by 16,
 * half as fast; for any other from sheet 354, 3 by 3. Kept, not matched:
 * MATCH in the joined copy described above, with the two cuts. */
void sub_130da9(void)
{
    int i;

    for (i = 0; i < 10; i++) {
        if (dat_33706a.field_0000[i].field_00 != 0) {
            if (dat_33706a.field_0000[i].field_10 == 54)
                sub_118076(dat_201db0[595] + 128
                               + dat_33706a.field_0000[i].field_18 / 16 * 16,
                           dat_33706a.field_0000[i].field_00 / 512 - 5,
                           dat_33706a.field_0000[i].field_04 / 512 - 4,
                           16, 11);
            else if (dat_33706a.field_0000[i].field_10 == 67)
                sub_118076(dat_201db0[769] + 144
                               + dat_33706a.field_0000[i].field_18 / 32 * 16,
                           dat_33706a.field_0000[i].field_00 / 512 - 3,
                           dat_33706a.field_0000[i].field_04 / 512 - 6,
                           7, 16);
            else
                sub_118076(dat_201db0[354] + 128
                               + dat_33706a.field_0000[i].field_18 / 16 * 16,
                           dat_33706a.field_0000[i].field_00 / 512 - 5,
                           dat_33706a.field_0000[i].field_04 / 512 - 4,
                           3, 3);
        }
    }
}

/* 0x130edd: puts two entries of field_1368 at (x, y), each with a random speed
 * upwards: in the first free one, or entry 0 if none is, one with field_1c 0;
 * then in the next free one, or entry 1, one with field_1c 1 whose field_18 is
 * 16 times the number of the flag of the worm's team. Each search reads
 * field_00 of the entry it is at before it looks at the end, so with none free
 * it reads one past the 32, which is field_1768's. */
void sub_130edd(int x, int y, int worm)
{
    int i;

    i = 0;
    while (dat_33706a.field_1368[i].field_00 != 0 && i < 32)
        i++;
    if (i >= 32)
        i = 0;
    dat_33706a.field_1368[i].field_00 = x;
    dat_33706a.field_1368[i].field_1c = 0;
    dat_33706a.field_1368[i].field_04 = y;
    dat_33706a.field_1368[i].field_10 = sub_128021(-0x100, 0x100);
    dat_33706a.field_1368[i].field_14 = sub_128021(-0x300, -0x200);
    dat_33706a.field_1368[i].field_18 = 0;
    while (dat_33706a.field_1368[i].field_00 != 0 && i < 32)
        i++;
    if (i >= 32)
        i = 1;
    dat_33706a.field_1368[i].field_00 = x;
    dat_33706a.field_1368[i].field_04 = y;
    dat_33706a.field_1368[i].field_1c = 1;
    dat_33706a.field_1368[i].field_10 = sub_128021(-0x100, 0x100);
    dat_33706a.field_1368[i].field_14 = sub_128021(-0x200, -0x100);
    dat_33706a.field_1368[i].field_18 =
        dat_171a50[dat_171d3c[worm / 4]].flag << 4;
}

/* 0x130fef: the tick of field_1368, with field_1864 0 while it runs, so that
 * the cell map stops nothing, and 0xffff after. Each entry in use falls and
 * bounces (0x12b02a, 0x12c038), with a sound for a fast bounce, and ends off
 * the bottom or the sides. One with field_1c 0 turns its picture with its speed
 * across, showing the first below 64; any other loses that speed. Kept, not
 * matched: with the joined copy described above and 0x13131b cut from it, only
 * the last jump, into the end of 0x12df80, differs; the copy then keeps that
 * epilogue elsewhere. */
void sub_130fef(void)
{
    int i, x, y, old_x, old_y, hit_x, hit_y, speed_x, speed_y, turn;

    dat_33706a.field_1864 = 0;
    for (i = 0; i < 32; i++) {
        if (dat_33706a.field_1368[i].field_00 != 0) {
            dat_33706a.field_1368[i].field_08 =
                dat_33706a.field_1368[i].field_00;
            dat_33706a.field_1368[i].field_0c =
                dat_33706a.field_1368[i].field_04;
            dat_33706a.field_1368[i].field_00 +=
                dat_33706a.field_1368[i].field_10;
            dat_33706a.field_1368[i].field_04 +=
                dat_33706a.field_1368[i].field_14;
            x = dat_33706a.field_1368[i].field_00 / 512;
            y = dat_33706a.field_1368[i].field_04 / 512;
            dat_33706a.field_1368[i].field_14 += dat_33706a.field_1952;
            old_x = dat_33706a.field_1368[i].field_08 / 512;
            old_y = dat_33706a.field_1368[i].field_0c / 512;
            if (dat_33706a.field_1368[i].field_1c == 0) {
                turn = dat_33706a.field_1368[i].field_10 / 16;
                if (turn == 0) {
                    if (dat_33706a.field_1368[i].field_10 >= 0)
                        turn = 1;
                    else
                        turn = -1;
                }
                dat_33706a.field_1368[i].field_18 += turn;
                dat_33706a.field_1368[i].field_18 &= 0x7f;
                if (abs(dat_33706a.field_1368[i].field_10) < 64)
                    dat_33706a.field_1368[i].field_18 = 0;
            } else {
                dat_33706a.field_1368[i].field_10 = 0;
            }
            if (sub_12b02a(&x, &y, old_x, old_y, &hit_x, &hit_y)) {
                dat_33706a.field_1368[i].field_00 =
                    (x << 9) | (dat_33706a.field_1368[i].field_00 & 0x1ff);
                dat_33706a.field_1368[i].field_04 =
                    (y << 9) | (dat_33706a.field_1368[i].field_04 & 0x1ff);
                speed_x = dat_33706a.field_1368[i].field_10;
                speed_y = dat_33706a.field_1368[i].field_14;
                sub_12c038(x, y, &speed_x, &speed_y, 0);
                dat_33706a.field_1368[i].field_10 = speed_x;
                dat_33706a.field_1368[i].field_14 = speed_y;
                if (speed_x == 0 && dat_33706a.field_1368[i].field_1c == 0)
                    dat_33706a.field_1368[i].field_18 = 0;
                if (abs(speed_y) > 0x100 || abs(speed_x) > 0x100)
                    sub_13b472(30, sub_1183b9(x << 9), 255,
                               dat_33706a.field_1876);
            }
            if (y > 382 || (uint32_t)x > 960) {
                if (y > 382)
                    sub_129e61(x << 9, 128);
                dat_33706a.field_1368[i].field_00 = 0;
            }
        }
    }
    dat_33706a.field_1864 = 0xffff;
}

/* 0x131253: draws the entries of field_1368 in use: one with field_1c 0 from
 * sheet 359, 2 by 2; any other, the flag that field_18 gives, 10 by 11. Kept,
 * not matched: as 0x130da9. */
void sub_131253(void)
{
    int i;

    for (i = 0; i < 32; i++) {
        if (dat_33706a.field_1368[i].field_00 != 0) {
            if (dat_33706a.field_1368[i].field_1c == 0)
                sub_118076(dat_201db0[359] + 128
                               + dat_33706a.field_1368[i].field_18 / 16 * 16,
                           dat_33706a.field_1368[i].field_00 / 512 - 1,
                           dat_33706a.field_1368[i].field_04 / 512 - 1, 2, 2);
            else
                sub_118076(dat_1ffd30 + dat_33706a.field_1368[i].field_18,
                           dat_33706a.field_1368[i].field_00 / 512 - 5,
                           dat_33706a.field_1368[i].field_04 / 512 - 8,
                           10, 11);
        }
    }
}

/* 0x13131b: with dat_171b84 set, returns 1 for an (x, y) over 200 pixels from
 * the current worm. Otherwise sets field_1864 to 0xffff and goes through the
 * width by height picture from the byte picture of sheet 736 on, put at
 * (x, y): 1 if a pixel of it that is not 128 lies, below line 0 and within the
 * 960 columns, on a landscape pixel that is not 128 or on a cell with any bit,
 * else 0. Differs: ours zero-extends the cell before loading it, where the
 * original masks it with 0xffff after, so ours is 7 bytes shorter; the two
 * squares are added the other way round, and the two offsets stepped at the
 * end of a row, the picture's and the landscape's, lie in each other's frame
 * slots. */
int sub_13131b(int width, int height, int picture, int x, int y)
{
    int row, column, count;

    count = 0;
    if (dat_171b84 != 0) {
        int dx, dy;

        dx = WORM.field_18 / 512 - x;
        dy = WORM.field_1c / 512 - y;
        if (dx * dx + dy * dy > 200 * 200)
            return 1;
    }
    dat_33706a.field_1864 = 0xffff;
    for (row = 0; row < height; row++) {
        for (column = 0; column < width; column++) {
            if (dat_201db0[736][picture + column] != 128
                && y > 0 && (uint32_t)(x + column) < 960
                && ((dat_2addb0[y * 960 + (x + column)] != 128)
                    | dat_196350[y / 2][(x + column) / 2])) {
                count++;
                column = width;
                row = height;
            }
        }
        y++;
        picture += 320;
    }
    return count;
}

/* 0x13148f: 0x12808b into a 960 wide destination from a 320 wide source, the
 * part at (x, y) cut to 960 by 400, with 40 and 0 for its last two arguments.
 * A part wholly off to one side or above or below is left out. Kept, not
 * matched: as 0x130da9; alone, its last jump differs. */
void sub_13148f(const uint8_t *src, int sx, int sy, int width, int height,
                uint8_t *dst, int x, int y)
{
    if (x < -width || x > width + 960 || y < -height || y > height + 400)
        return;
    if (x < 0) {
        width += x;
        sx -= x;
        x = 0;
    }
    if (x + width > 960)
        width = 960 - x;
    if (y < 0) {
        height += y;
        sy -= y;
        y = 0;
    }
    if (y + height > 400)
        height = 400 - y;
    sub_12808b(src, sx, sy, width, height, dst, x, y, 320, 960, 40, 0);
}
