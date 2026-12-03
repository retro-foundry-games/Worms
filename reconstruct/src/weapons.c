/* WRMS.EXE (Worms, Team17, 1995), code object, 0x129dd7-0x135490: a long
 * translation unit, which ends here (docs/units.md). In it, in address order:
 * what the keyboard's and the sounds' routines keep cleared, two plays of the
 * theme's sound and the cell map cleared (0x129dd7-0x129ee3); the worms'
 * pictures in the cell map, the game's keys, the instant replay (inferred), the
 * view, the shots, the particles, what a blast does to the worms and the pieces
 * thrown out where a shot hits; what a blast leaves behind, the blasts' tick
 * and a shot's end; the blasts' flashes and the ticks of mines and
 * bomblets; the drawing of bomblets and death_debris, and a test and a copy
 * of a picture at a place of the landscape; a piece put into the landscape
 * where the pointer is (a girder, inferred), the pictures saved from under
 * crates and two box tests; what is dropped for the worms to collect
 * (crates, inferred); a line from the worm that it swings on (the
 * rope, inferred), from (line_x, line_y) to (line_end_x, line_end_y)
 * as asked for, with line_length for its length and dat_172210 for its angle,
 * its tick and its drawing, and the entry of walkers; and what starts that
 * line in a second way, with bungee_state 2, after a long enough fall, with the
 * tick of the worm that hangs so.
 *
 * The object starts at 3 modulo 4 (its jump table at 0x12bc8f) after 0x129a13
 * and by 0x129ee3: at 0x129dd7, 0x129e1b, 0x129eb7 or 0x129ee3. It is put at
 * 0x129dd7, the candidate the data favours (docs/units.md); that is not
 * shown. */
/* wcc-flags: -zq -ox -s -5r */
#include <math.h>
#include <stdint.h>
#include <stdlib.h>

#include "worms.h"


/* 0x129dd7: clears what the keyboard's and the sounds' routines keep
 * (inferred) and sets dat_35b8f0 to the place files are read to. */
void sub_129dd7(void)
{
    dat_16f6c8 = 0;
    dat_172244 = 0;
    dat_17223c = 0;
    dat_172248 = 0;
    dat_16f6bc = 0;
    dat_16f6c0 = 0;
    dat_172238 = 0;
    dat_35b8f0 = dat_176350;
    dat_16dd6f = 0;
}

/* 0x129e1b: plays the theme's sound, 65 for theme 2, 64 for theme 3, else 14,
 * for a worm, at its place. */
void sub_129e1b(int worm, int volume)
{
    if (dat_3354d0 == 2)
        sub_13b472(65, sub_118357(worm), volume, worm);
    else if (dat_3354d0 == 3)
        sub_13b472(64, sub_118357(worm), volume, worm);
    else
        sub_13b472(14, sub_118357(worm), volume, worm);
}

/* 0x129e61: the same at a column in 1/512 pixel, for the current worm. */
void sub_129e61(int x, int volume)
{
    if (dat_3354d0 == 2)
        sub_13b472(65, sub_1183b9(x), volume, dat_33706a.current_worm);
    else if (dat_3354d0 == 3)
        sub_13b472(64, sub_1183b9(x), volume, dat_33706a.current_worm);
    else
        sub_13b472(14, sub_1183b9(x), volume, dat_33706a.current_worm);
}

/* 0x129eb7: clears the cell map and the 16 pictures' entries. */
void sub_129eb7(void)
{
    int i;

    for (i = 0; i < 200 * 480; i++)
        ((uint16_t *)dat_196350)[i] = 0;
    for (i = 0; i < 16; i++)
        dat_1fce90[i].used = 0;
}


/* Used by 0x12c9dc. */
extern int32_t dat_35b8dc, dat_35b8f8;
/* 0x1394ad, 0x13950f, 0x1395ad */
void sub_1394ad(int n);

/* What a copy drew over: the arguments of 0x12a65c, which keeps the
 * destination's bytes on a stack at dat_35b8f0; at most 256 are kept. */
typedef struct {
    const uint8_t *src;
    uint8_t *dst;
    int32_t width, height;
    int32_t src_pitch, dst_pitch;
} drawn_over_t;
STATIC_ASSERT(saved_t_size, sizeof(drawn_over_t) == 0x18);
extern drawn_over_t dat_3591b0[256];

/* 0x129ee3: notes the 16x16 picture of a 320-wide sheet and its place in entry
 * `bit`, and sets that bit in the cells of the map under its pixels that are
 * not 128, clipped to the landscape's top, bottom and sides. A picture whose
 * address lies from 0x26edf0 up to 0x2ac1f0 is taken from the sheet at
 * 0x201db0 instead, at the same offset from there, each line backwards. */
void sub_129ee3(int bit, const uint8_t *picture, int x, int y)
{
    int i, j, width, height;
    uint16_t mask;
    const uint8_t *row;

    dat_1fce90[bit].used = 1;
    dat_1fce90[bit].picture = picture;
    dat_1fce90[bit].x = x;
    dat_1fce90[bit].y = y;
    mask = 1 << bit;
    height = 16;
    if (y < 0) {
        height += y;
        picture -= y * 320;
        y = 0;
    }
    if (y + height > 400)
        height -= y + height - 400;
    width = 16;
    if (x + 16 > 960)
        width = 16 - (x - 944);
    if (picture >= dat_26edf0[0] && picture < dat_2ac1f0) {
        if (x < 0) {
            width += x;
            picture += x;
            x = 0;
        }
        row = dat_201db0[0] + (picture - dat_26edf0[0]);
        for (j = y; j < y + height; j++) {
            for (i = x; i < x + width; i++) {
                if (row[15 - (i - x)] != 128)
                    ((uint16_t *)dat_196350)[j / 2 * 480 + i / 2] |= mask;
            }
            row += 320;
        }
    } else {
        if (x < 0) {
            width += x;
            picture -= x;
            x = 0;
        }
        row = picture;
        for (j = y; j < y + height; j++) {
            for (i = x; i < x + width; i++) {
                if (row[i - x] != 128)
                    ((uint16_t *)dat_196350)[j / 2 * 480 + i / 2] |= mask;
            }
            row += 320;
        }
    }
}

/* 0x12a0c2: takes entry `bit`'s picture out of the cell map, if it is in it:
 * clears the bit in every cell under the 16x16 square at its place, clipped to
 * the landscape. */
void sub_12a0c2(int bit)
{
    int i, j, x, y, right, bottom, width, height;
    uint16_t mask;
    uint16_t *row;

    if (dat_1fce90[bit].used != 0) {
        x = dat_1fce90[bit].x;
        dat_1fce90[bit].used = 0;
        mask = (1 << bit) ^ 0xffff;
        y = dat_1fce90[bit].y;
        height = 16;
        if (y < 0) {
            height += y;
            y = 0;
        }
        if (y + height > 400)
            height -= y + height - 400;
        width = 16;
        if (x + 16 > 960)
            width = 16 - (x - 944);
        if (x < 0) {
            width += x;
            x = 0;
        }
        bottom = (y + height - 1) / 2 + 1;
        y /= 2;
        right = (x + width - 1) / 2 + 1;
        x /= 2;
        row = dat_196350[y];
        for (j = y; j < bottom; j++) {
            for (i = x; i < right; i++)
                row[i] &= mask;
            row += 480;
        }
    }
}

/* 0x12a1eb: keeps a worm's picture in the cell map up to date. It is in it if
 * the worm's x is not 0, its square at its saved place reaches the landscape,
 * it is not the current worm while teleport_in_ticks is set, and it is not
 * thrown. A picture that has not changed is left as it is. Then takes out the
 * pictures of all worms whose x is 0. */
void sub_12a1eb(int worm)
{
    int shown, x, y, dx, i;
    const uint8_t *picture;

    shown = 0;
    if (dat_33706a.worms[worm].x != 0) {
        if (dat_33706a.worms[worm].facing > 0)
            dx = 3 - dat_33706a.worms[worm].picture_dx;
        else
            dx = dat_33706a.worms[worm].picture_dx + 13;
        x = dat_33706a.worms[worm].draw_x / 512 - dx;
        y = dat_33706a.worms[worm].draw_y / 512 - 12
            + dat_33706a.worms[worm].picture_dy;
        if (worm != dat_33706a.current_worm || dat_33706a.teleport_in_ticks == 0) {
            if (x < 960 && x + 16 > 0 && y < 400 && y + 16 > 0) {
                shown = 1;
                picture = dat_33706a.worms[worm].picture;
            }
        }
    }
    if (shown != dat_1fce90[worm].used || picture != dat_1fce90[worm].picture
        || x != dat_1fce90[worm].x || y != dat_1fce90[worm].y) {
        sub_12a0c2(worm);
        if (shown != 0 && dat_33706a.worms[worm].thrown == 0)
            sub_129ee3(worm, picture, x, y);
    }
    for (i = 0; i < 16; i++) {
        if (dat_1fce90[i].used != 0 && dat_33706a.worms[i].x == 0)
            sub_12a0c2(i);
    }
}

/* 0x12a334: 0x12a1eb for the 16 worms. */
void sub_12a334(void)
{
    int i;

    for (i = 0; i < 16; i++)
        sub_12a1eb(i);
}

/* 0x12a346: 0x1116ed with a mask of 0, which leaves the cell map out of what
 * is solid. It does not read the worm. */
int sub_12a346(int worm, int x, int y, int *out0, int *out1, int direction)
{
    int result;

    dat_33706a.cell_mask = 0;
    result = sub_1116ed(x, y, out0, out1, direction);
    dat_33706a.cell_mask = 0xffff;
    return result;
}

/* 0x12a374: whether the pixel at (x, y) is solid for a worm: not empty, or in
 * a cell with another worm's bit. */
int sub_12a374(int worm, int x, int y)
{
    int result;

    dat_33706a.cell_mask = (1 << worm) ^ 0xffff;
    if (SOLID(x, y))
        result = 1;
    else
        result = 0;
    dat_33706a.cell_mask = 0xffff;
    return result;
}

/* 0x12a406: 0x12b02a with a worm's own bit left out of the cell map. */
int sub_12a406(int worm, int *x, int *y, int old_x, int old_y, int *out1,
               int *out0)
{
    int result;

    dat_33706a.cell_mask = (1 << worm) ^ 0xffff;
    result = sub_12b02a(x, y, old_x, old_y, out1, out0);
    dat_33706a.cell_mask = 0xffff;
    return result;
}

/* 0x12a44a: unless kamikaze_flying is set, for each worm with thrown and
 * speed_x set: looks for another worm's bit in the cell at its place and 2
 * cells to either side. The worm of the lowest such bit, if its thrown,
 * speed_x, speed_y and animation are all 0, gets the first's speed_x and
 * speed_y, and 1 as its thrown. No caller is known. */
void sub_12a44a(void)
{
    int i, j, found;
    uint16_t *cell;

    if (dat_33706a.kamikaze_flying != 0)
        return;
    i = 0;
    while (i < 16) {
        if (dat_33706a.worms[i].thrown != 0
            && dat_33706a.worms[i].speed_x != 0) {
            dat_33706a.cell_mask = (1 << i) ^ 0xffff;
            cell = &dat_196350[dat_33706a.worms[i].y / 512 / 2]
                              [dat_33706a.worms[i].x / 512 / 2];
            found = (cell[-2] & dat_33706a.cell_mask)
                    | (cell[0] & dat_33706a.cell_mask)
                    | (cell[2] & dat_33706a.cell_mask);
            if (found != 0) {
                j = 0;
                while (!(found & 1) && j++ < 16)
                    found >>= 1;
                if (dat_33706a.worms[j].thrown == 0
                    && dat_33706a.worms[j].speed_x == 0
                    && dat_33706a.worms[j].speed_y == 0
                    && dat_33706a.worms[j].animation == 0) {
                    dat_33706a.worms[j].speed_x =
                        dat_33706a.worms[i].speed_x;
                    dat_33706a.worms[j].speed_y =
                        dat_33706a.worms[i].speed_y;
                    dat_33706a.worms[j].thrown = 1;
                }
            }
        }
        i++;
    }
    dat_33706a.cell_mask = 0xffff;
}

/* 0x12a58e: empties the stack of what is drawn over, and sets dat_16dd6f, with
 * which copies keep what they draw over (0x12808b). */
void sub_12a58e(void)
{
    dat_172238 = 0;
    dat_35b8f0 = dat_176350;
    dat_16dd6f = 1;
}

/* 0x12a5b3: puts back what was drawn over, the last first, and clears
 * dat_16dd6f. It leaves dat_172238 and dat_35b8f0 as they are. */
void sub_12a5b3(void)
{
    int i, x, y, width, height, pitch;
    uint8_t *kept, *dst;

    i = dat_172238;
    kept = dat_35b8f0;
    while (i != 0) {
        i--;
        width = dat_3591b0[i].width;
        pitch = dat_3591b0[i].dst_pitch;
        height = dat_3591b0[i].height;
        dst = dat_3591b0[i].dst;
        dst += pitch * height;
        for (y = height - 1; y >= 0; y--) {
            dst -= pitch;
            kept -= width;
            for (x = width - 1; x >= 0; x--)
                dst[x] = kept[x];
        }
    }
    dat_16dd6f = 0;
}

/* 0x12a65c: keeps the bytes of the rectangle a copy is about to draw over,
 * four at a time, and notes the copy's arguments. With 256 copies kept, or
 * without room below 0x186350 for 8 bytes more than the width on each line, it
 * clears dat_16dd6f, dat_16f6bc and dat_16f6c0 instead. */
void sub_12a65c(const uint8_t *src, uint8_t *dst, int width, int height,
                int src_pitch, int dst_pitch)
{
    int i, y;

    if (dat_172238 > 255
        || dat_176350 + 0x10000 - (width + 8) * height < dat_35b8f0) {
        dat_16f6bc = 0;
        dat_16f6c0 = 0;
        dat_16dd6f = 0;
        return;
    }
    dat_3591b0[dat_172238].dst = dst;
    dat_3591b0[dat_172238].width = width;
    dat_3591b0[dat_172238].src = src;
    dat_3591b0[dat_172238].height = height;
    dat_3591b0[dat_172238].src_pitch = src_pitch;
    dat_3591b0[dat_172238].dst_pitch = dst_pitch;
    dat_172238++;
    for (y = 0; y < height; y++) {
        for (i = 0; i < width; i += 4)
            *(uint32_t *)(dat_35b8f0 + i) = *(uint32_t *)(dst + i);
        dat_35b8f0 += width;
        src += src_pitch;
        dst += dst_pitch;
    }
}

/* 0x12a747: lets go, in the keys by scan code, the cursor keys, space, enter,
 * F1 to F11, M, Alt, 1 to 5 and the keys of scan codes 12 and 13. */
void sub_12a747(void)
{
    dat_342bd8[75] = 0;
    dat_342bd8[77] = 0;
    dat_342bd8[72] = 0;
    dat_342bd8[80] = 0;
    dat_342bd8[57] = 0;
    dat_342bd8[28] = 0;
    dat_342bd8[59] = 0;
    dat_342bd8[60] = 0;
    dat_342bd8[61] = 0;
    dat_342bd8[62] = 0;
    dat_342bd8[63] = 0;
    dat_342bd8[64] = 0;
    dat_342bd8[65] = 0;
    dat_342bd8[66] = 0;
    dat_342bd8[67] = 0;
    dat_342bd8[68] = 0;
    dat_342bd8[87] = 0;
    dat_342bd8[50] = 0;
    dat_342bd8[56] = 0;
    dat_342bd8[2] = 0;
    dat_342bd8[3] = 0;
    dat_342bd8[4] = 0;
    dat_342bd8[5] = 0;
    dat_342bd8[6] = 0;
    dat_342bd8[12] = 0;
    dat_342bd8[13] = 0;
}

/* What 0x12acc2 keeps: the tick count the record starts from, and the number
 * of the record's words to play. */
extern int32_t dat_172240, dat_17224c;
/* The keys, typing_code's neighbour dat_3354e0 and the two numbers at
 * 0x3354f0 as the record has them last. */
extern int32_t dat_35b8e0, dat_35b8e4, dat_35b8e8, dat_35b8ec;
/* The record: for each tick with a change, its number, then for each value
 * that changed the value, with 1 to 4 in the top four bits. */
extern uint32_t dat_186350[];

/* 0x12a7e6: marks as down, in the keys by scan code, those whose bits are set:
 * the cursor keys, enter, space, F1 to F11, M, Alt, then 1 to 5 and the keys
 * of scan codes 12 and 13, which get 1 to 7 as their bytes. */
void sub_12a7e6(uint32_t keys)
{
    if (keys & 1)
        dat_342bd8[75] = 1;
    if (keys & 2)
        dat_342bd8[77] = 1;
    if (keys & 4)
        dat_342bd8[72] = 1;
    if (keys & 8)
        dat_342bd8[80] = 1;
    if (keys & 0x10)
        dat_342bd8[28] = 1;
    if (keys & 0x20)
        dat_342bd8[57] = 1;
    if (keys & 0x40)
        dat_342bd8[59] = 1;
    if (keys & 0x80)
        dat_342bd8[60] = 1;
    if (keys & 0x100)
        dat_342bd8[61] = 1;
    if (keys & 0x200)
        dat_342bd8[62] = 1;
    if (keys & 0x400)
        dat_342bd8[63] = 1;
    if (keys & 0x800)
        dat_342bd8[64] = 1;
    if (keys & 0x1000)
        dat_342bd8[65] = 1;
    if (keys & 0x2000)
        dat_342bd8[66] = 1;
    if (keys & 0x4000)
        dat_342bd8[67] = 1;
    if (keys & 0x8000)
        dat_342bd8[68] = 1;
    if (keys & 0x10000)
        dat_342bd8[87] = 1;
    if (keys & 0x20000)
        dat_342bd8[50] = 1;
    if (keys & 0x40000)
        dat_342bd8[56] = 1;
    if (keys & 0x80000)
        dat_342bd8[2] = 1;
    if (keys & 0x100000)
        dat_342bd8[3] = 2;
    if (keys & 0x200000)
        dat_342bd8[4] = 3;
    if (keys & 0x400000)
        dat_342bd8[5] = 4;
    if (keys & 0x800000)
        dat_342bd8[6] = 5;
    if (keys & 0x1000000)
        dat_342bd8[12] = 6;
    if (keys & 0x2000000)
        dat_342bd8[13] = 7;
}

/* 0x12a92b: the bits of 0x12a7e6 for the keys that are down. */
uint32_t sub_12a92b(void)
{
    uint32_t keys;

    keys = 0;
    if (dat_342bd8[75] != 0)
        keys |= 1;
    if (dat_342bd8[77] != 0)
        keys |= 2;
    if (dat_342bd8[72] != 0)
        keys |= 4;
    if (dat_342bd8[80] != 0)
        keys |= 8;
    if (dat_342bd8[28] != 0)
        keys |= 0x10;
    if (dat_342bd8[57] != 0)
        keys |= 0x20;
    if (dat_342bd8[59] != 0)
        keys |= 0x40;
    if (dat_342bd8[60] != 0)
        keys |= 0x80;
    if (dat_342bd8[61] != 0)
        keys |= 0x100;
    if (dat_342bd8[62] != 0)
        keys |= 0x200;
    if (dat_342bd8[63] != 0)
        keys |= 0x400;
    if (dat_342bd8[64] != 0)
        keys |= 0x800;
    if (dat_342bd8[65] != 0)
        keys |= 0x1000;
    if (dat_342bd8[66] != 0)
        keys |= 0x2000;
    if (dat_342bd8[67] != 0)
        keys |= 0x4000;
    if (dat_342bd8[68] != 0)
        keys |= 0x8000;
    if (dat_342bd8[87] != 0)
        keys |= 0x10000;
    if (dat_342bd8[50] != 0)
        keys |= 0x20000;
    if (dat_342bd8[56] != 0)
        keys |= 0x40000;
    if (dat_342bd8[2] != 0)
        keys |= 0x80000;
    if (dat_342bd8[3] != 0)
        keys |= 0x100000;
    if (dat_342bd8[4] != 0)
        keys |= 0x200000;
    if (dat_342bd8[5] != 0)
        keys |= 0x400000;
    if (dat_342bd8[6] != 0)
        keys |= 0x800000;
    if (dat_342bd8[12] != 0)
        keys |= 0x1000000;
    if (dat_342bd8[13] != 0)
        keys |= 0x2000000;
    return keys;
}

/* 0x12aa78: if the keys, dat_3354f4, dat_3354f0 or dat_3354e0 have changed,
 * adds to the record the tick's number and each that has. Nothing here holds
 * the record to a length. */
void sub_12aa78(void)
{
    uint32_t keys;

    keys = sub_12a92b();
    if (keys != dat_35b8e0 || dat_3354f4 != dat_35b8ec
        || dat_3354f0 != dat_35b8e8 || dat_3354e0 != dat_35b8e4) {
        dat_186350[dat_172248++] = dat_33706a.tick_count & 0xfffffff;
        if (dat_3354f4 != dat_35b8ec)
            dat_186350[dat_172248++] = dat_3354f4 | 0x10000000;
        if (dat_3354f0 != dat_35b8e8)
            dat_186350[dat_172248++] = dat_3354f0 | 0x20000000;
        if (dat_3354e0 != dat_35b8e4)
            dat_186350[dat_172248++] = dat_3354e0 | 0x30000000;
        if (keys != dat_35b8e0)
            dat_186350[dat_172248++] = keys | 0x40000000;
        dat_35b8e0 = keys;
        dat_35b8ec = dat_3354f4;
        dat_35b8e8 = dat_3354f0;
        dat_35b8e4 = dat_3354e0;
    }
}

/* 0x12ab9d: plays a tick of the record: lets the keys go, takes the tick's
 * changes if the record's next word is its number, and sets dat_3354e0 and the
 * keys from what the record has last. The two numbers at 0x3354f0 are read
 * from it and not put back. */
void sub_12ab9d(void)
{
    sub_12a747();
    if (dat_172248 < dat_17224c) {
        if ((dat_33706a.tick_count & 0xfffffff) == dat_186350[dat_172248]) {
            dat_172248++;
            if ((dat_186350[dat_172248] & 0xf0000000) == 0x10000000)
                dat_35b8ec = dat_186350[dat_172248++] & 0xfffffff;
            if ((dat_186350[dat_172248] & 0xf0000000) == 0x20000000)
                dat_35b8e8 = dat_186350[dat_172248++] & 0xfffffff;
            if ((dat_186350[dat_172248] & 0xf0000000) == 0x30000000)
                dat_35b8e4 = dat_186350[dat_172248++] & 0xfffffff;
            if ((dat_186350[dat_172248] & 0xf0000000) == 0x40000000)
                dat_35b8e0 = dat_186350[dat_172248++] & 0xfffffff;
        }
        dat_3354e0 = dat_35b8e4;
        sub_12a7e6(dat_35b8e0);
    }
}

/* 0x12acc2: does what dat_16f6c8 asks for, then a tick of the playing, if
 * dat_17223c is set, and of the recording, if dat_172244 is. For 1 it starts a
 * record: empties the stack of what is drawn over, calls 0x11041d and notes
 * the tick count. For 2 it ends it and, if it is not empty, goes back to where
 * it started (0x110437, 0x12a5b3, the tick count) and starts playing it, with
 * the screen faded out and in and the weapon's sound for some of stock_index's
 * values. */
void sub_12acc2(void)
{
    if (dat_16f6c8 == 1) {
        dat_16f6c8 = 0;
        sub_12a58e();
        sub_11041d();
        dat_172240 = dat_3435e4;
        dat_17223c = 0;
        dat_172248 = 0;
        dat_35b8e0 = -1;
        dat_35b8ec = -1;
        dat_35b8e8 = -1;
        dat_35b8e4 = -1;
        dat_172244 = dat_33706a.tick_count;
    }
    if (dat_16f6c8 == 2) {
        dat_16f398 = 3;
        dat_16f6c8 = 3;
        if (dat_172244 != 0) {
            dat_17224c = dat_172248;
            if (dat_17224c > 16000)
                dat_17224c = 16000;
            dat_172244 = 0;
        }
        if (dat_17224c != 0) {
            sub_120718(0);
            sub_110437();
            sub_12a5b3();
            dat_3435e4 = dat_172240;
            dat_172248 = 0;
            dat_35b8e0 = -1;
            dat_35b8ec = -1;
            dat_35b8e8 = -1;
            dat_35b8e4 = -1;
            dat_17223c = 1;
            sub_11147f();
            sub_1152d1();
            sub_120718(255);
            if (dat_33706a.stock_index == 0 || dat_33706a.stock_index == 1)
                sub_13b472(43, sub_118357(dat_33706a.current_worm), 255,
                           dat_33706a.current_worm);
            if (dat_33706a.stock_index == 19)
                sub_13b472(38, sub_118357(dat_33706a.current_worm), 255,
                           dat_33706a.current_worm);
            if (dat_33706a.stock_index == 7)
                sub_13b472(22, sub_118357(dat_33706a.current_worm), 255,
                           dat_33706a.current_worm);
            dat_3435e4 = dat_33706a.tick_count + 2;
        }
    }
    if (dat_17223c != 0)
        sub_12ab9d();
    if (dat_172244 != 0)
        sub_12aa78();
}

/* 0x12ae82: has the view follow (x, y), which moves by (dx, dy). If the
 * pointer's move, times 8, is beyond dx or dy, the view is left alone for 1500
 * calls: view_follow_mode is 0 while dat_172250 counts them down. With dx
 * 0x78000 and dy 0 the view goes to the point; else, if it moves,
 * view_target_qx and view_target_qy (the view in quarter pixels, the point 160
 * and 112 into it, inferred) are moved to keep the point within a window. For a
 * point rising the original moves it by 64 where the test uses 96; and where
 * view_target_qx is above 0xf00 it sets view_target_qy, not view_target_qx, to
 * 0xf00. */
void sub_12ae82(int x, int y, int dx, int dy)
{
    int left, top;

    if (abs((dat_335504 - dat_3354f4) * 8) > abs(dx)
        || abs((dat_335508 - dat_3354f0) * 8) > abs(dy))
        dat_172250 = 1500;
    if (dat_172250 != 0) {
        dat_33706a.view_follow_mode = 0;
        dat_172250--;
    } else {
        if (dx == 0x78000 && dy == 0) {
            dat_33706a.view_target_qx = x * 4 - 640;
            dat_33706a.view_target_qy = y * 4 - 448;
            dat_33706a.view_follow_mode = 1;
            dat_33706a.settle_ticks = 50;
        } else if (dx != 0 || dy != 0) {
            left = dat_33706a.view_target_qx / 4;
            top = dat_33706a.view_target_qy / 4;
            if (dx > 0) {
                if (x - 192 > left)
                    dat_33706a.view_target_qx = (x - 192) * 4;
            } else {
                if (x - 128 < left)
                    dat_33706a.view_target_qx = (x - 128) * 4;
            }
            if (dy > 0) {
                if (y - 72 > top)
                    dat_33706a.view_target_qy = (y - 72) * 4;
            } else {
                if (y - 96 < top)
                    dat_33706a.view_target_qy = (y - 64) * 4;
            }
            if (dat_33706a.view_target_qx < 0)
                dat_33706a.view_target_qx = 0;
            if (dat_33706a.view_target_qx > 0xf00)
                dat_33706a.view_target_qy = 0xf00;
            if (dat_33706a.view_target_qy < 0)
                dat_33706a.view_target_qy = 0;
            if (dat_33706a.view_target_qy > 0x640)
                dat_33706a.view_target_qy = 0x640;
        }
        dat_33706a.view_follow_mode = 1;
    }
    dat_33706a.settle_ticks = 50;
}

/* 0x12b02a: moves from (old_x, old_y) towards (*x, *y), a pixel at a time
 * along the longer axis, to the first solid point. Leaves the last point
 * before it in (*x, *y), and puts the solid point in (*out1, *out0) and
 * returns 1; else returns 0, or 1 with the destination in (*out1, *out0) if
 * that is solid. Returns 0 at once if the destination is above line 8 or below
 * line 400, or is the start. fx and fy hold the destination, then the other
 * axis' position in 1/65536 pixel. It ends in a jump to the pops of
 * 0x12a65c. */
int sub_12b02a(int *x, int *y, int old_x, int old_y, int *out1, int *out0)
{
    int dy, to_x, to_y, dx, step_x, step_y, fx, fy, row;

    fx = *x;
    fy = *y;
    *x = old_x;
    *y = old_y;
    to_x = fx;
    to_y = fy;
    *out1 = fx;
    *out0 = fy;
    if (fy < 8 || fy > 400)
        return 0;
    dx = fx - old_x;
    dy = fy - old_y;
    if (dx == 0 && dy == 0)
        return 0;
    if (abs(dx) > abs(dy)) {
        fy = old_y << 16;
        dy = (dy << 16) / abs(dx);
        if (dx > 0)
            step_x = 1;
        else
            step_x = -1;
        while (old_x != to_x + step_x) {
            if (SOLID(old_x, fy >> 16)) {
                *out1 = old_x;
                *out0 = fy >> 16;
                return 1;
            }
            *x = old_x;
            *y = fy >> 16;
            old_x += step_x;
            fy += dy;
        }
    } else {
        fx = old_x << 16;
        row = old_y;
        dx = (dx << 16) / abs(dy);
        if (dy > 0)
            step_y = 1;
        else
            step_y = -1;
        while (row != to_y + step_y) {
            if (SOLID(fx >> 16, row)) {
                *out1 = fx >> 16;
                *out0 = row;
                return 1;
            }
            *x = fx >> 16;
            *y = row;
            fx += dx;
            row += step_y;
        }
    }
    if (SOLID(to_x, to_y)) {
        *out1 = to_x;
        *out0 = to_y;
        return 1;
    }
    return 0;
}

/* 0x12b335: takes the first free entry of blasts for (x, y, strength,
 * arg3, arg4), x and y in 1/512 pixel, plays sound 55 and adds to shake_size.
 * With dat_171a40 set the strength is half as much again, at most 90. Outside
 * the lines -32 to 381, only a point at y 0 or less, or one right of pixel
 * 960, does anything. With the eight entries taken, the original reads the 4
 * bytes after them (gap_1854). */
void sub_12b335(int x, int y, int strength, int arg3, int arg4)
{
    int i;

    if (y < 0x2fc00 && y > -0x4000) {
        i = 0;
        while (i < 8 && dat_33706a.blasts[i].x != 0)
            i++;
        if (dat_33706a.blasts[i].x == 0 && i < 8) {
            if (x == 0)
                x = -1;
            dat_33706a.blasts[i].x = x;
            dat_33706a.blasts[i].y = y;
            dat_33706a.blasts[i].age = 0;
            if (dat_171a40 != 0) {
                strength = strength * 3 / 2;
                if (strength > 90)
                    strength = 90;
            }
            dat_33706a.blasts[i].radius = strength;
            dat_33706a.blasts[i].damage = arg3;
            dat_33706a.blasts[i].centre_drop = arg4;
            if (strength > 40) {
                sub_13b472(55, sub_1183b9(x - 0x14000), 255,
                           dat_33706a.current_worm);
                sub_13b472(55, sub_1183b9(x + 0x14000), 255,
                           dat_33706a.current_worm);
            } else {
                sub_13b472(55, sub_1183b9(x), strength * 3 + 32,
                           dat_33706a.current_worm);
            }
            dat_33706a.view_follow_mode = 0;
            if (strength > 40)
                dat_33706a.shake_size += 0xe00;
            else if (strength >= 32)
                dat_33706a.shake_size += 0xa00;
            else
                dat_33706a.shake_size += 0x400;
        }
    } else if (y <= 0 || !(x <= 0x78000)) {
        dat_33706a.shake_size += 0x200;
        sub_13b472(55, sub_1183b9(x), 64, dat_33706a.current_worm);
    }
}

/* 0x12b4d2: takes 250 from turn_ticks_left, leaving at least 1. */
void sub_12b4d2(void)
{
    dat_33706a.turn_ticks_left -= 250;
    if (dat_33706a.turn_ticks_left <= 0)
        dat_33706a.turn_ticks_left = 1;
}

/* 0x12b4f5: starts the first five entries of bomblets at 8 above (x, y),
 * each with a random upward speed (the fields are inferred to be position,
 * speed, kind and counters). */
void sub_12b4f5(int x, int y)
{
    int i;

    for (i = 0; i < 5; i++) {
        dat_33706a.bomblets[i].speed_x = sub_128021(-0x300, 0x300);
        dat_33706a.bomblets[i].speed_y = sub_128021(-0x800, -0x400);
        dat_33706a.bomblets[i].x = x;
        dat_33706a.bomblets[i].y = y - 8;
        dat_33706a.bomblets[i].spin = 0;
        dat_33706a.bomblets[i].fuse = 0;
        dat_33706a.bomblets[i].weapon = 0;
    }
}

/* 0x12b558: as 0x12b4f5, faster, with 54 in weapon. */
void sub_12b558(int x, int y)
{
    int i;

    for (i = 0; i < 5; i++) {
        dat_33706a.bomblets[i].x = x;
        dat_33706a.bomblets[i].y = y - 8;
        dat_33706a.bomblets[i].speed_x = sub_128021(-0x200, 0x200);
        dat_33706a.bomblets[i].speed_y = sub_128021(-0xc00, -0x800);
        dat_33706a.bomblets[i].spin = 0;
        dat_33706a.bomblets[i].fuse = 0;
        dat_33706a.bomblets[i].weapon = 54;
    }
}

/* 0x12b5c2: as 0x12b558, with other speeds and 67 in weapon. */
void sub_12b5c2(int x, int y)
{
    int i;

    for (i = 0; i < 5; i++) {
        dat_33706a.bomblets[i].x = x;
        dat_33706a.bomblets[i].y = y - 8;
        dat_33706a.bomblets[i].speed_x = sub_128021(-0x100, 0x100);
        dat_33706a.bomblets[i].speed_y = sub_128021(-0xa00, -0x600);
        dat_33706a.bomblets[i].spin = 0;
        dat_33706a.bomblets[i].fuse = 0;
        dat_33706a.bomblets[i].weapon = 67;
    }
}

/* 0x12b62c: starts the first eight entries of bomblets in a slanting line
 * from line 0 upwards, 112 pixels to one side of pointer_qx (in quarter
 * pixels) and moving towards it, and sets dat_172228. */
void sub_12b62c(void)
{
    int i, x, y, dx, step;

    x = dat_33706a.pointer_qx / 4;
    y = 0;
    if (x < 480) {
        x = (x + 112) << 9;
        dx = -0x100;
        step = -0x2000;
    } else {
        x = (x - 112) << 9;
        dx = 0x100;
        step = 0x2000;
    }
    for (i = 0; i < 8; i++) {
        dat_33706a.bomblets[i].x = x;
        dat_33706a.bomblets[i].y = y;
        dat_33706a.bomblets[i].speed_x = dx;
        dat_33706a.bomblets[i].speed_y = 1;
        dat_33706a.bomblets[i].spin = 0;
        dat_33706a.bomblets[i].fuse = 0;
        dat_33706a.bomblets[i].weapon = 0;
        y -= 0x1400;
        x += step;
    }
    dat_172228 = 1;
}

/* 0x12b6be: with choosing_point set, the weapon panel shut and
 * turn_clock_stopped 0: draws a 16 by 14 picture (a pointer on the landscape,
 * inferred) at the point (pointer_qx, pointer_qy) in quarter pixels, one of two
 * by teleport_pointer. */
void sub_12b6be(void)
{
    if (dat_33706a.choosing_point != 0 && dat_16dd43 == 0
        && dat_33706a.turn_clock_stopped == 0) {
        dat_33706a.view_target_qx = dat_33706a.pointer_qx - 640;
        dat_33706a.view_target_qy = dat_33706a.pointer_qy - 308;
        dat_33706a.view_follow_mode = 0;
        if (dat_33706a.teleport_pointer != 0)
            sub_118076(dat_201db0[559] + 256, dat_33706a.pointer_qx / 4,
                       dat_33706a.pointer_qy / 4, 16, 14);
        else
            sub_118076(dat_201db0[545] + 256, dat_33706a.pointer_qx / 4,
                       dat_33706a.pointer_qy / 4, 16, 14);
    }
}

/* 0x12b76b: draws the current worm's 6 by 6 sight 30 pixels away at the angle
 * aim_angle (256 to a turn; in steps of 32 for weapon 16), if the worm is at
 * rest with a weapon that aims (inferred), and sets sight_hidden back to 0.
 * aim_dx and aim_dy are left with the sight's distance across and up.
 */
void sub_12b76b(void)
{
    int worm, facing, x, y;

    worm = dat_33706a.current_worm;
    if (dat_33706a.controls_locked == 0 && dat_33706a.turn_actions_left != 0
        && dat_33706a.sight_hidden == 0 && dat_172208 == 0
        && dat_33706a.worms[worm].jump_phase == 0 && dat_33706a.dig_ticks == 0
        && dat_33706a.worms[worm].speed_x == 0
        && abs(dat_33706a.worms[worm].speed_y) < 0x100
        && dat_33706a.worms[worm].animation == 0
        && (dat_33706a.worms[worm].weapon == 0
            || dat_33706a.worms[worm].weapon == 43
            || dat_33706a.worms[worm].weapon == 4
            || dat_33706a.worms[worm].weapon == 11
            || dat_33706a.worms[worm].weapon == 36
            || dat_33706a.worms[worm].weapon == 54
            || dat_33706a.worms[worm].weapon == 67
            || dat_33706a.worms[worm].weapon == 16
            || dat_33706a.worms[worm].weapon == 31
            || dat_33706a.worms[worm].weapon == 39
            || dat_33706a.worms[worm].weapon == 47
            || (dat_33706a.worms[worm].weapon == 56
                && dat_33706a.rope_state == 1)
            || dat_33706a.worms[worm].weapon == 6)) {
        facing = dat_33706a.worms[worm].facing;
        if (facing == 0)
            facing = -1;
        if (dat_33706a.worms[worm].weapon == 16) {
            dat_33706a.aim_dy =
                dat_1658af[dat_33706a.aim_angle & 0xe0] * 30 / 0x10000;
            dat_33706a.aim_dx =
                dat_1658af[(dat_33706a.aim_angle + 64) & 0xe0] * 30 / 0x10000
                * facing;
        } else {
            dat_33706a.aim_dy =
                dat_1658af[dat_33706a.aim_angle & 0xff] * 30 / 0x10000;
            dat_33706a.aim_dx =
                dat_1658af[(dat_33706a.aim_angle + 64) & 0xff] * 30 / 0x10000
                * facing;
        }
        x = dat_33706a.worms[worm].x / 512 + 4;
        y = dat_33706a.worms[worm].y / 512 - 6;
        if (dat_33706a.worms[worm].facing <= 0)
            x -= 8;
        x += dat_33706a.aim_dx;
        y -= dat_33706a.aim_dy;
        sub_118076(dat_201db0[310] + 256, x - 3, y, 6, 6);
    }
    dat_33706a.sight_hidden = 0;
}

/* 0x12b991: with homing_target_set and homing_target_x set, draws a 6 by 6
 * picture at (homing_target_x, homing_target_y). */
void sub_12b991(void)
{
    if (dat_33706a.homing_target_set != 0 && dat_33706a.homing_target_x != 0)
        sub_118076(dat_201db0[310] + 264, dat_33706a.homing_target_x,
                   dat_33706a.homing_target_y, 6, 6);
}

/* 0x12b9c7: while impact_frame is not 0, counts it up by 2, setting
 * settle_ticks to 50; past 64 it goes back to 0, with turn_actions_left. */
void sub_12b9c7(void)
{
    if (dat_33706a.impact_frame != 0) {
        dat_33706a.settle_ticks = 50;
        dat_33706a.impact_frame += 2;
        if (dat_33706a.impact_frame > 64) {
            dat_33706a.impact_frame = 0;
            dat_33706a.turn_actions_left = 0;
        }
    }
}

/* 0x12ba01: while impact_frame is not 0, draws a 16 by 5 picture at (impact_x,
 * impact_y): the one at impact_picture, 16 further right for each 16 of
 * impact_frame. */
void sub_12ba01(void)
{
    if (dat_33706a.impact_frame != 0)
        sub_118076(dat_33706a.impact_picture + dat_33706a.impact_frame / 16 * 16,
                   dat_33706a.impact_x / 512, dat_33706a.impact_y / 512,
                   16, 5);
}

/* 0x12ba66: fires `weapon` from the current worm, if the first entry of
 * timed_shots is free: starts it ahead of and above the worm, with a speed
 * along the aim (aim_dx, aim_dy) times shot_power less 15 (the
 * strength of the shot, inferred). For weapon 11 it starts closer, slower and
 * with sound 38; for any other, with dat_1726d4 set, it calls 0x1394ad and
 * gives it no speed here. */
void sub_12ba66(int weapon)
{
    int i;

    i = 0;
    if (dat_33706a.timed_shots[i].x != 0)
        return;
    dat_33706a.timed_shots[i].life_or_kind = weapon;
    if (WORM.facing == 1)
        dat_33706a.timed_shots[i].x = WORM.x + 0xc00;
    else
        dat_33706a.timed_shots[i].x = WORM.x - 0xc00;
    dat_33706a.timed_shots[i].y = WORM.y - 0x1800;
    dat_33706a.timed_shots[i].kind_or_fuse = dat_33706a.fuse_ticks;
    if (weapon == 4)
        dat_33706a.long_shot_wait = 125;
    if (weapon == 11) {
        if (WORM.facing == 1)
            dat_33706a.timed_shots[i].x = WORM.x + 0x600;
        else
            dat_33706a.timed_shots[i].x = WORM.x - 0x600;
        dat_33706a.timed_shots[i].y = WORM.y - 0x800;
        dat_33706a.timed_shots[i].speed_x =
            (dat_33706a.shot_power - 15) * dat_33706a.aim_dx * 64 / 256;
        dat_33706a.timed_shots[i].speed_y =
            -((dat_33706a.shot_power - 15) * dat_33706a.aim_dy * 64 / 256);
        if (dat_33706a.timed_shots[i].speed_x > 0)
            dat_33706a.timed_shots[i].picture = dat_201db0[194] + 64;
        else
            dat_33706a.timed_shots[i].picture = dat_26edf0[194] + 64;
        dat_33706a.squash_ticks = 0;
        dat_33706a.timed_shots[i].kind_or_fuse = 250;
        sub_13b472(38, sub_1183b9(dat_33706a.timed_shots[i].x), 255,
                   dat_33706a.current_worm);
    } else {
        dat_33706a.timed_shots[i].picture = dat_201db0[310] + 240;
        if (dat_1726d4 != 0) {
            sub_1394ad(i);
        } else {
            dat_33706a.timed_shots[i].speed_x =
                (dat_33706a.shot_power - 15) * dat_33706a.aim_dx * 349
                / 256;
            dat_33706a.timed_shots[i].speed_y =
                -((dat_33706a.shot_power - 15) * dat_33706a.aim_dy * 349
                  / 256);
        }
    }
}

/* 0x12bc9f: from 3 columns to one side of (x, y), picked by whether (x + 3, y)
 * and (x, y - 3) are solid, goes up or down to the end of the solid pixels,
 * and leaves (x, y) less that point in (*out_x, *out_y). No caller is known.
 * Differs: in the last case's test ours keeps the cell's bits in EAX and the
 * pixel in EDX, the original the other way round, 2 bytes shorter; the jumps
 * past it differ with that. */
void sub_12bc9f(int x, int y, int *out_x, int *out_y)
{
    int side, from_x, from_y;

    from_x = x;
    from_y = y;
    if (SOLID(x + 3, y)) {
        if (SOLID(x, y - 3))
            side = 3;
        else
            side = 2;
    } else {
        if (SOLID(x, y - 3))
            side = 4;
        else
            side = 1;
    }
    switch (side) {
    case 1:
        x -= 3;
        while (SOLID(x, y) && y > 0)
            y--;
        y++;
        break;
    case 2:
        x += 3;
        while (SOLID(x, y) && y > 0)
            y--;
        y++;
        break;
    case 3:
        x += 3;
        while (SOLID(x, y) && y < 400)
            y++;
        y--;
        break;
    case 4:
        x -= 3;
        while (SOLID(x, y) && y < 400)
            y++;
        y--;
        break;
    }
    *out_y = from_y - y;
    *out_x = from_x - x;
}

/* 0x12c038: bounces the speed of a thing at (x, y) off the landscape: turns
 * the speed round and cuts it where the pixels above, below, beside or at the
 * corners are solid on the side it moves to; with none of that, turns both
 * round all the same, keeping 60 % across and 40 % down or up. A speed across
 * is cut to 230/256 while the other is 0, and stops below 102. With `slow` set
 * a bounce found keeps only a third. */
void sub_12c038(int x, int y, int *speed_x, int *speed_y, int slow)
{
    int vx, vy, hit;

    hit = 0;
    vx = *speed_x;
    vy = *speed_y;
    if (SOLID(x, y - 4) && vy < 0) {
        vy = -vy * 30 / 100;
        if (slow != 0)
            vy /= 3;
        hit = 1;
    } else if (SOLID(x, y + 1) && vy > 0) {
        vy = -vy * 60 / 100;
        if (vy < 0 && vy > -0x180)
            vy = 0;
        if (slow != 0)
            vy /= 3;
        hit = 1;
    }
    if (((SOLID(x - 1, y - 3) || SOLID(x - 2, y - 3) || SOLID(x - 3, y - 3))
         && vx < 0)
        || ((SOLID(x + 1, y - 3) || SOLID(x + 2, y - 3)
             || SOLID(x + 3, y - 3))
            && vx > 0)) {
        vx = -vx * 60 / 100;
        hit = 1;
    }
    if (hit == 0) {
        if ((SOLID(x - 3, y + 1) && vx < 0 && vy > 0)
            || (SOLID(x + 3, y + 1) && vx > 0 && vy > 0)
            || (SOLID(x - 3, y - 4) && vx < 0 && vy < 0)
            || (SOLID(x + 3, y - 4) && vx > 0 && vy < 0)) {
            vx = -vx * 60 / 100;
            vy = -vy * 60 / 100;
            hit = 1;
            if (slow != 0) {
                vx /= 3;
                vy /= 3;
            }
        }
    }
    if (hit == 0) {
        vx = -vx * 60 / 100;
        vy = -vy * 40 / 100;
    }
    if (vy == 0)
        vx = vx * 230 / 256;
    if (abs(vx) < 102)
        vx = 0;
    *speed_x = vx;
    *speed_y = vy;
}

/* 0x12c8b6: an explosion of strength 56 above and left of (x, y), with the
 * current worm's weapon_damage, and five pieces (0x12b558) from the point. */
void sub_12c8b6(int x, int y)
{
    sub_12b335((x - 12) * 512, (y - 24) * 512, 56, WORM.weapon_damage, 0);
    sub_12b558(x * 512, y * 512);
}

/* 0x12c8fa: as 0x12c8b6, with 0x12b5c2's pieces. */
void sub_12c8fa(int x, int y)
{
    sub_12b335((x - 12) * 512, (y - 24) * 512, 56, WORM.weapon_damage, 0);
    sub_12b5c2(x * 512, y * 512);
}

/* 0x12c93e: as 0x12c8b6, of strength 23, with 30 and 10 as the other
 * arguments and 0x12b4f5's pieces. */
void sub_12c93e(int x, int y)
{
    sub_12b335((x - 12) * 512, (y - 24) * 512, 23, 30, 10);
    sub_12b4f5(x * 512, y * 512);
}

/* 0x12c977: clears the current worm's walking and jump_phase and
 * turn_actions_left, sets controls_locked and starts an explosion of strength
 * 75. */
void sub_12c977(int x, int y)
{
    WORM.walking = 0;
    WORM.jump_phase = 0;
    dat_33706a.controls_locked = 1;
    dat_33706a.turn_actions_left = 0;
    sub_12b335((x - 24) * 512, (y - 24) * 512, 75, WORM.weapon_damage, 2);
}

/* 0x12c9dc: for entry n of timed_shots: for each worm in play less than 128
 * pixels from it, notes the worm in dat_35b8dc, the entry's x in dat_35b8f8,
 * and its kind_or_fuse less 33 in nearby_cry_ticks. */
void sub_12c9dc(int n)
{
    int i, x, y, dx, dy;

    x = dat_33706a.timed_shots[n].x;
    y = dat_33706a.timed_shots[n].y;
    for (i = 0; i < 16; i++) {
        if (dat_33706a.worms[i].x != 0) {
            dx = (dat_33706a.worms[i].x - x) / 512;
            dy = (dat_33706a.worms[i].y - y) / 512;
            if (dx * dx + dy * dy < 0x4000) {
                dat_35b8dc = i;
                dat_35b8f8 = x;
                dat_33706a.nearby_cry_ticks =
                    dat_33706a.timed_shots[n].kind_or_fuse - 33;
            }
        }
    }
}

/* 0x12ca71: the tick of the shot 0x12ba66 starts, entry 0 of timed_shots. First
 * counts nearby_cry_ticks down and plays one of sounds 16, 23 and 31 when it
 * reaches 0. Then moves the shot, with gravity added to its speed down
 * (inferred); it bounces off what it hits (0x12c038, weapon 4 noting a
 * hard one in squash_ticks, which sets its picture); when its count at
 * kind_or_fuse reaches 0 its weapon says what happens, and off the landscape's
 * bottom or sides it is dropped. The loops over one entry are what leaves i and
 * the entry's offset apart, as in the original. */
void sub_12ca71(void)
{
    int i, kind, x, y, old_x, old_y, vx, vy, out1, out0, hit;

    if (dat_33706a.nearby_cry_ticks != 0 && --dat_33706a.nearby_cry_ticks == 0) {
        kind = sub_128021(0, 2);
        if (kind == 0)
            sub_13b472(16, sub_1183b9(dat_35b8f8), 255, dat_35b8dc);
        if (kind == 1)
            sub_13b472(23, sub_1183b9(dat_35b8f8), 255, dat_35b8dc);
        if (kind == 2)
            sub_13b472(31, sub_1183b9(dat_35b8f8), 255, dat_35b8dc);
    }
    for (i = 0; i < 1; i++) {
        if (dat_33706a.timed_shots[i].x != 0) {
            dat_33706a.timed_shots[i].old_y =
                dat_33706a.timed_shots[i].y;
            dat_33706a.timed_shots[i].old_x =
                dat_33706a.timed_shots[i].x;
            dat_33706a.timed_shots[i].x +=
                dat_33706a.timed_shots[i].speed_x;
            dat_33706a.timed_shots[i].y +=
                dat_33706a.timed_shots[i].speed_y;
            if (dat_1726d4 != 0) {
                dat_33706a.timed_shots[i].speed_y =
                    dat_33706a.timed_shots[i].speed_y
                    + dat_33706a.gravity;
            } else if (dat_33706a.timed_shots[i].speed_y < 0x4000
                       && (dat_33706a.timed_shots[i].speed_y != 0
                           || dat_33706a.timed_shots[i].speed_x != 0)) {
                dat_33706a.timed_shots[i].speed_y =
                    (dat_33706a.timed_shots[i].speed_y
                     + dat_33706a.gravity)
                    | 1;
            }
            x = dat_33706a.timed_shots[i].x / 512;
            y = dat_33706a.timed_shots[i].y / 512;
            old_x = dat_33706a.timed_shots[i].old_x / 512;
            old_y = dat_33706a.timed_shots[i].old_y / 512;
            dat_33706a.timed_shots[i].kind_or_fuse--;
            if (dat_33706a.timed_shots[i].life_or_kind == 11) {
                if ((dat_33706a.timed_shots[i].kind_or_fuse & 0xf) == 0)
                    sub_13b472(29, sub_1183b9(x << 9), 48,
                               dat_33706a.current_worm);
                dat_33706a.settle_ticks = 50;
                hit = sub_12a406(dat_33706a.current_worm, &x, &y,
                                 old_x, old_y, &out1, &out0);
            } else {
                sub_12ae82(x, y, dat_33706a.timed_shots[i].speed_x,
                           dat_33706a.timed_shots[i].speed_y);
                if (y > 8)
                    hit = sub_12a406(dat_33706a.current_worm, &x, &y,
                                     old_x, old_y, &out1, &out0);
                else
                    hit = 0;
            }
            if (dat_33706a.nearby_cry_ticks == 0 && dat_35b8f8 == 0
                && dat_33706a.timed_shots[i].speed_x == 0
                && dat_33706a.timed_shots[i].speed_y == 0
                && dat_33706a.timed_shots[i].kind_or_fuse > 37
                && dat_33706a.timed_shots[i].life_or_kind == 4)
                sub_12c9dc(i);
            if (dat_33706a.squash_ticks != 0) {
                if (dat_33706a.squash_ticks > 0) {
                    dat_33706a.squash_ticks--;
                    dat_33706a.timed_shots[i].picture = dat_201db0[310] + 272;
                    dat_33706a.squash_dx = 0;
                    dat_33706a.squash_dy = -1;
                } else if (dat_33706a.squash_ticks < 0) {
                    dat_33706a.squash_ticks++;
                    dat_33706a.timed_shots[i].picture = dat_201db0[310] + 280;
                    dat_33706a.squash_dx = -1;
                    dat_33706a.squash_dy = 1;
                }
                if (dat_33706a.squash_ticks == 0) {
                    dat_33706a.timed_shots[i].picture = dat_201db0[310] + 240;
                    dat_33706a.squash_dx = 0;
                    dat_33706a.squash_dy = 0;
                }
            }
            if (hit != 0) {
                dat_33706a.timed_shots[i].x = x << 9;
                dat_33706a.timed_shots[i].y = y << 9;
                vx = dat_33706a.timed_shots[i].speed_x;
                vy = dat_33706a.timed_shots[i].speed_y;
                sub_12c038(x, y, &vx, &vy, dat_33706a.bounce);
                if (dat_33706a.timed_shots[i].life_or_kind == 11) {
                    vx /= 2;
                    vy /= 2;
                    dat_33706a.timed_shots[i].x += vx;
                    dat_33706a.timed_shots[i].y += vy;
                    dat_33706a.timed_shots[i].speed_x = vx;
                    dat_33706a.timed_shots[i].speed_y = vy;
                } else {
                    dat_33706a.timed_shots[i].x += vx;
                    dat_33706a.timed_shots[i].y += vy;
                    if (dat_33706a.timed_shots[i].life_or_kind == 4) {
                        if (dat_33706a.timed_shots[i].speed_x != vx
                            && abs(vx) > 256)
                            dat_33706a.squash_ticks = 4;
                        if (dat_33706a.timed_shots[i].speed_y != vy
                            && abs(vy) > 256)
                            dat_33706a.squash_ticks = -4;
                    }
                    dat_33706a.timed_shots[i].speed_x = vx;
                    dat_33706a.timed_shots[i].speed_y = vy;
                }
            }
            if (dat_33706a.timed_shots[i].kind_or_fuse <= 0) {
                if (dat_33706a.timed_shots[i].life_or_kind == 54)
                    sub_12c8b6(x, y);
                else if (dat_33706a.timed_shots[i].life_or_kind == 67)
                    sub_12c8fa(x, y);
                else if (dat_33706a.timed_shots[i].life_or_kind == 36)
                    sub_12c93e(x, y);
                else if (dat_33706a.timed_shots[i].life_or_kind == 11)
                    sub_12c977(x, y);
                else if (dat_33706a.team_bonuses[dat_33706a.current_worm / 4]
                             .strong_shell != 0)
                    sub_12b335((x - 24) << 9, (y - 24) << 9, 75,
                               WORM.weapon_damage * 2, 2);
                else
                    sub_12b335((x - 16) << 9, (y - 24) << 9, 45,
                               WORM.weapon_damage, 5);
                dat_33706a.timed_shots[i].x = 0;
            }
            if (y > 382 || (uint32_t)x > 960) {
                if ((dat_33706a.timed_shots[i].life_or_kind == 4
                     || dat_33706a.timed_shots[i].life_or_kind == 36)
                    && sub_128021(0, 4) == 0)
                    sub_13b472(41, sub_1183b9(x << 9), 128,
                               dat_33706a.current_worm);
                else if (y > 382)
                    sub_129e61(x << 9, 128);
                dat_33706a.timed_shots[i].x = 0;
                if (dat_33706a.timed_shots[i].life_or_kind == 11) {
                    WORM.walking = 0;
                    WORM.jump_phase = 0;
                    dat_33706a.controls_locked = 1;
                    dat_33706a.turn_actions_left = 0;
                }
            }
        }
    }
}

/* 0x12d03b: draws the shot, entry 0 of timed_shots: for weapon 11 one of the
 * pictures from picture on, 16 apart, chosen by the count at kind_or_fuse,
 * 16 by 13; for others the 6 by 6 picture, moved by squash_dx and
 * squash_dy. Both ends are the call in 0x12b6be. */
void sub_12d03b(void)
{
    int i, frame, x;

    for (i = 0; i < 1; i++) {
        if (dat_33706a.timed_shots[i].x != 0) {
            if (dat_33706a.timed_shots[i].life_or_kind == 11) {
                frame = 8 - dat_33706a.timed_shots[i].kind_or_fuse / 50 * 2
                        + (dat_33706a.timed_shots[i].kind_or_fuse / 4 & 1);
                if (frame < 0)
                    frame += 2;
                x = dat_33706a.timed_shots[i].x / 512;
                if (dat_33706a.timed_shots[i].picture
                    == dat_26edf0[194] + 64)
                    x -= 14;
                sub_118076(dat_33706a.timed_shots[i].picture + frame * 16, x,
                           dat_33706a.timed_shots[i].y / 512 - 11, 16,
                           13);
            } else {
                sub_118076(dat_33706a.timed_shots[i].picture,
                           dat_33706a.timed_shots[i].x / 512
                               + dat_33706a.squash_dx,
                           dat_33706a.timed_shots[i].y / 512 - 3
                               + dat_33706a.squash_dy,
                           6, 6);
            }
        }
    }
}

/* 0x12d136: starts what the current worm sends off with `weapon` as entry 0 of
 * shots, if that is free: 0 and 2 are shot along the aim with the
 * strength shot_power, 1 with a fixed one, 34 goes level the way the worm
 * faces, and 56 flies fast along the aim, which it sets anew. With dat_1726d4
 * set, 0 and 1 are given to 0x13950f and 0x1395ad. */
void sub_12d136(int weapon)
{
    int i, facing;

    i = 0;
    if (dat_33706a.shots[i].x != 0)
        return;
    dat_33706a.shots[i].x = WORM.draw_x;
    dat_33706a.shots[i].y = WORM.draw_y - 0xa00;
    if (WORM.facing > 0)
        dat_33706a.shots[i].x += 0x600;
    else
        dat_33706a.shots[i].x -= 0xa00;
    dat_33706a.shots[i].x += dat_33706a.aim_dx * 0xc00 / 30;
    dat_33706a.shots[i].y -= dat_33706a.aim_dy * 0xc00 / 30;
    dat_33706a.shots[i].kind_or_fuse = weapon;
    dat_33706a.shots[i].life_or_kind = 32;
    switch (weapon) {
    case 0:
        dat_33706a.shots[i].picture = dat_201db0[325];
        if (dat_1726d4 != 0) {
            sub_13950f(i);
        } else {
            dat_33706a.shots[i].speed_x =
                (dat_33706a.shot_power - 15) * dat_33706a.aim_dx * 349
                / 256;
            dat_33706a.shots[i].speed_y =
                -((dat_33706a.shot_power - 15) * dat_33706a.aim_dy * 349
                  / 256);
            dat_33706a.shots[i].x -=
                dat_33706a.shots[i].speed_x * 2 / 3;
            dat_33706a.shots[i].y -=
                dat_33706a.shots[i].speed_y * 2 / 3;
        }
        dat_33706a.long_shot_wait = 75;
        break;
    case 2:
        dat_33706a.shots[i].y -= 0x400;
        dat_33706a.shots[i].picture = dat_201db0[325];
        dat_33706a.shots[i].speed_x =
            (dat_33706a.shot_power - 15) * dat_33706a.aim_dx * 349 / 256;
        dat_33706a.shots[i].speed_y =
            -((dat_33706a.shot_power - 15) * dat_33706a.aim_dy * 349
              / 256);
        dat_33706a.long_shot_wait = 75;
        dat_33706a.homing_ticks = 1;
        dat_33706a.shots[i].x -=
            dat_33706a.shots[i].speed_x / 2;
        dat_33706a.shots[i].y -=
            dat_33706a.shots[i].speed_y / 2;
        break;
    case 1:
        dat_33706a.shots[i].speed_x = dat_33706a.aim_dx * 400;
        dat_33706a.shots[i].speed_y = -(dat_33706a.aim_dy * 400);
        dat_33706a.shots[i].y += 0x200;
        if (dat_1726d4 != 0)
            sub_1395ad(i);
        dat_33706a.long_shot_wait = 24;
        sub_13b472(13, sub_1183b9(dat_33706a.shots[i].x), 255,
                   dat_33706a.current_worm);
        break;
    case 56:
        dat_172218 = 0;
        dat_33706a.shots[i].picture = dat_201db0[310] + 240;
        facing = WORM.facing;
        if (facing == 0)
            facing = -1;
        dat_33706a.aim_dy =
            dat_1658af[dat_33706a.aim_angle & 0xff] * 30 / 0x10000;
        dat_33706a.aim_dx =
            dat_1658af[(dat_33706a.aim_angle + 64) & 0xff] * 30 / 0x10000
            * facing;
        dat_33706a.shots[i].speed_x = dat_33706a.aim_dx * 150;
        dat_33706a.shots[i].speed_y = -(dat_33706a.aim_dy * 150);
        sub_13b472(13, sub_1183b9(dat_33706a.shots[i].x), 32,
                   dat_33706a.current_worm);
        break;
    case 34:
        dat_33706a.shots[i].x = WORM.draw_x;
        if (WORM.facing > 0)
            dat_33706a.shots[i].x += 0x600;
        else
            dat_33706a.shots[i].x -= 0xa00;
        if (WORM.facing >= 0) {
            dat_33706a.shots[i].picture = dat_201db0[441] + 192;
            dat_33706a.shots[i].x -= 0x400;
            dat_33706a.shots[i].speed_x = 0x600;
        } else {
            dat_33706a.shots[i].picture = dat_201db0[432] + 192;
            dat_33706a.shots[i].x += 0x400;
            dat_33706a.shots[i].speed_x = -0x600;
        }
        dat_33706a.shots[i].life_or_kind = 20;
        dat_33706a.shots[i].y = WORM.draw_y - 0x600;
        dat_33706a.shots[i].speed_y = 0;
        break;
    }
}

/* 0x12d608: starts a bullet (inferred) in the first free one of entries 0 to 7
 * of shots, from the current worm along the aim turned by a random
 * -2 to 2 of 256, or -4 to 4 for a weapon other than 39. */
void sub_12d608(void)
{
    int i = 0, spread, up, along;

    for (; i < 8; i++) {
        if (dat_33706a.shots[i].x == 0) {
            dat_33706a.shots[i].x = WORM.draw_x;
            dat_33706a.shots[i].y = WORM.draw_y - 0xa00;
            if (WORM.facing > 0)
                dat_33706a.shots[i].x += 0x600;
            else
                dat_33706a.shots[i].x -= 0xa00;
            dat_33706a.shots[i].x +=
                dat_33706a.aim_dx * 0xc00 / 30;
            dat_33706a.shots[i].y +=
                -(dat_33706a.aim_dy * 0xc00) / 30;
            dat_33706a.shots[i].y += 0x200;
            dat_33706a.shots[i].kind_or_fuse = WORM.weapon;
            dat_33706a.shots[i].life_or_kind = 0;
            if (WORM.weapon == 39)
                spread = sub_128021(-2, 2);
            else
                spread = sub_128021(-4, 4);
            up = dat_1658af[(dat_33706a.aim_angle + spread) & 0xff] * 30
                 / 0x10000;
            along = dat_1658af[(dat_33706a.aim_angle + 64 + spread) & 0xff]
                    * 30 / 0x10000;
            dat_33706a.shots[i].speed_x = along * WORM.facing * 400;
            dat_33706a.shots[i].speed_y = -(up * 400);
            if (dat_1726d4 != 0)
                sub_1395ad(i);
            i = 8;
        }
    }
}

/* 0x12d7b6: while burst_ticks is not 0, counts it down: starts a bullet every
 * third call, every sixth for weapon 39, and plays sound 21 every second or
 * fourth one. When it gets to 0, turn_actions_left is cleared. */
void sub_12d7b6(void)
{
    if (dat_33706a.burst_ticks != 0) {
        dat_33706a.burst_ticks--;
        if (WORM.weapon == 39) {
            if (dat_33706a.burst_ticks % 6 == 0)
                sub_12d608();
            if ((dat_33706a.burst_ticks & 3) == 3)
                sub_13b472(21, sub_118357(dat_33706a.current_worm), 255,
                           dat_33706a.current_worm);
        } else {
            if (dat_33706a.burst_ticks % 3 == 0)
                sub_12d608();
            if (dat_33706a.burst_ticks % 2 == 1)
                sub_13b472(21, sub_118357(dat_33706a.current_worm), 255,
                           dat_33706a.current_worm);
        }
        if (dat_33706a.burst_ticks == 0)
            dat_33706a.turn_actions_left = 0;
    }
}

/* 0x12d870: whether a worm other than the current one is in a box: a worm
 * whose x is not 0 and whose animation and thrown are 0. Stops at the first
 * and leaves its number in found_worm. */
int sub_12d870(int x, int y, int width, int height)
{
    int i, left = -0x1000 - width / 2, dx;
    int top = -0x200 - height / 2;
    int hit = 0, dy;
    int bottom = height + 0x1400;
    int right = width + 0x2000;

    for (i = 0; i < 16 && !hit; i++) {
        if (dat_33706a.worms[i].x != 0
            && i != dat_33706a.current_worm
            && dat_33706a.worms[i].thrown == 0
            && dat_33706a.worms[i].animation == 0) {
            dx = dat_33706a.worms[i].x - left - x;
            dy = dat_33706a.worms[i].y - top - y;
            if (dx > 0) {
                if (dx < right)
                    hit++;
                else if (abs(dx) < width)
                    hit++;
            }
            if (hit != 0) {
                if (dy > 0) {
                    if (dy < bottom)
                        hit++;
                    else if (abs(dy) < height)
                        hit++;
                }
                if (hit == 2)
                    dat_33706a.found_worm = i;
                else
                    hit = 0;
            }
        }
    }
    return hit;
}

/* 0x12d987: as 0x12d870, for any worm whose x is not 0. With dat_172254 set,
 * only the current worm counts. */
int sub_12d987(int x, int y, int width, int height)
{
    int i, left = -0x1000 - width / 2, dx;
    int top = -0x200 - height / 2;
    int hit = 0, dy;
    int bottom = height + 0x1400;
    int right = width + 0x2000;

    for (i = 0; i < 16 && !hit; i++) {
        if (dat_33706a.worms[i].x != 0) {
            dx = dat_33706a.worms[i].x - left - x;
            dy = dat_33706a.worms[i].y - top - y;
            if (dx > 0) {
                if (dx < right)
                    hit++;
                else if (abs(dx) < width)
                    hit++;
            }
            if (hit != 0) {
                if (dy > 0) {
                    if (dy < bottom)
                        hit++;
                    else if (abs(dy) < height)
                        hit++;
                }
                if (hit == 2)
                    dat_33706a.found_worm = i;
                else
                    hit = 0;
                if (dat_172254 != 0 && hit != 0 && i != dat_33706a.current_worm)
                    hit = 0;
            }
        }
    }
    return hit;
}

/* 0x12da8b: whether the entry of walkers, if its x is not 0, is in a box.
 * If it is, leaves the current worm's number in found_worm. Returns 2 or 0. */
int sub_12da8b(int x, int y, int width, int height)
{
    int left = -0x1000 - width / 2;
    int top = -0x200 - height / 2;
    int hit = 0, dx, dy;

    if (dat_33706a.walkers[0].x != 0) {
        dx = dat_33706a.walkers[0].x - left - x;
        dy = dat_33706a.walkers[0].y - top - y;
        if (dx > 0) {
            if (dx < width + 0x2000)
                hit++;
            else if (abs(dx) < width)
                hit++;
        }
        if (hit != 0) {
            if (dy > 0) {
                if (dy < height + 0x1400)
                    hit++;
                else if (abs(dy) < height)
                    hit++;
            }
            if (hit == 2)
                dat_33706a.found_worm = dat_33706a.current_worm;
            else
                hit = 0;
        }
    }
    return hit;
}

/* 0x12db38: adds gravity to entry n's downward speed and a pull from
 * wind to its speed across, and chooses one of 16 pictures by the
 * direction. */
void sub_12db38(int n)
{
    int across, turn;

    dat_33706a.shots[n].speed_y += dat_33706a.gravity;
    dat_33706a.shots[n].speed_x +=
        dat_33706a.wind * 10 / 16 * 512 / 75;
    across = abs(dat_33706a.shots[n].speed_x);
    if (across == 0)
        across = 1;
    turn = dat_33706a.shots[n].speed_y * 2 / across;
    if (turn > 4)
        turn = 4;
    if (turn < -4)
        turn = -4;
    if (dat_33706a.shots[n].speed_x <= 0)
        turn = -turn;
    else
        turn += 8;
    dat_33706a.shots[n].picture = dat_201db0[325] + (turn & 15) * 16;
}

/* 0x12dc03: the greater of the two magnitudes. */
int sub_12dc03(int a, int b)
{
    if (abs(a) > abs(b))
        return abs(a);
    return abs(b);
}

/* 0x12dc2b: counts homing_ticks, and while the count is from 26 to 249 turns
 * entry n's speed towards (homing_target_x, homing_target_y), with neither part
 * beyond 8 pixels. At other counts it adds gravity to the downward speed. Then
 * chooses the picture as 0x12db38 does. Its float constants are the compiler's
 * own, which bytematch.py does not check (UNVERIFIED); they are those at
 * 0x161994-0x1619a8. */
void sub_12dc2b(int n)
{
    int x = dat_33706a.shots[n].x / 512;
    int y = dat_33706a.shots[n].y / 512;
    int across, turn;

    dat_33706a.homing_ticks++;
    if (dat_33706a.homing_ticks > 25 && dat_33706a.homing_ticks < 250) {
        float distance, vx, vy, dx, dy;

        vx = dat_33706a.shots[n].speed_x * (1.0f / 512);
        vy = dat_33706a.shots[n].speed_y * (1.0f / 512);
        dx = dat_33706a.homing_target_x - x;
        dy = dat_33706a.homing_target_y - y;
        distance = sub_1354cc((int)(dx * dx + dy * dy));

        if (distance != 0) {
            float new_x, new_y, pull, limit_y;

            pull = 1024.0f - distance;
            if (pull < 256.0f)
                pull = 256.0f;
            if (pull > 1024.0f)
                pull = 1024.0f;
            pull /= distance * 1024.0f;
            new_x = dx * pull + vx;
            new_y = dy * pull + vy;
            vx = new_x;
            if (new_x < -8.0f)
                vx = -8.0f;
            else if (new_x > 8.0f)
                vx = 8.0f;
            if (vx != new_x) {
                limit_y = vx * new_y / new_x;
            } else {
                limit_y = new_y;
                if (new_y < -8.0f)
                    limit_y = -8.0f;
                else if (new_y > 8.0f)
                    limit_y = 8.0f;
                if (limit_y != new_y)
                    vx = limit_y * new_x / new_y;
            }
            dat_33706a.shots[n].speed_x = (int)(vx * 512.0f);
            dat_33706a.shots[n].speed_y = (int)(limit_y * 512.0f);
        }
    } else {
        dat_33706a.shots[n].speed_y += dat_33706a.gravity;
    }
    across = abs(dat_33706a.shots[n].speed_x);
    if (across == 0)
        across = 1;
    turn = dat_33706a.shots[n].speed_y * 2 / across;
    if (turn > 4)
        turn = 4;
    if (turn < -4)
        turn = -4;
    if (dat_33706a.shots[n].speed_x <= 0)
        turn = -turn;
    else
        turn += 8;
    dat_33706a.shots[n].picture = dat_201db0[325] + (turn & 15) * 16;
}

/* 0x12def3: starts the first 42 particles at (x, y), going up, and to the
 * side opposite the sign of direction (to the right if it is 0 or less). */
void sub_12def3(int x, int y, int direction)
{
    int i;

    if (direction > 0)
        direction = -1;
    else
        direction = 1;
    dat_1fd090[0] = 1;
    for (i = 0; i < 42; i++) {
        dat_1d0f50[i].x = x;
        dat_1d0f50[i].y = y;
        dat_1d0f50[i].speed_x = sub_128021(-0x200, 0x600) * direction;
        dat_1d0f50[i].speed_y = sub_128021(-0x400, 0x400);
        dat_1d0f50[i].colour = dat_1fd0b0[sub_128021(0, 3)];
        dat_1d0f50[i].age = 0;
    }
}

/* 0x12df80: calls 0x12d7b6, counts long_shot_wait down, then moves the eight
 * entries of shots and does what each runs into. An entry whose x is 0 is not in
 * use; kind_or_fuse is its kind. Below row 16 it walks along the step just
 * taken to the first solid point or what 0x12a406 finds, and (hit_x, hit_y) is
 * where that is. 0x129e1b takes a worm's number and is passed the shot's. */
void sub_12df80(void)
{
    int i, x, y, old_x, old_y, hit, replayed, hit_x, hit_y;

    sub_12d7b6();
    if (dat_33706a.long_shot_wait > 0)
        dat_33706a.long_shot_wait--;
    for (i = 0; i < 8; i++) {
        if (dat_33706a.shots[i].x != 0) {
            dat_33706a.shots[i].old_x =
                dat_33706a.shots[i].x;
            dat_33706a.shots[i].old_y =
                dat_33706a.shots[i].y;
            dat_33706a.shots[i].x +=
                dat_33706a.shots[i].speed_x;
            dat_33706a.shots[i].y +=
                dat_33706a.shots[i].speed_y;
            if (dat_33706a.shots[i].kind_or_fuse == 0)
                sub_12db38(i);
            else if (dat_33706a.shots[i].kind_or_fuse == 2)
                sub_12dc2b(i);
            old_x = dat_33706a.shots[i].old_x / 512;
            old_y = dat_33706a.shots[i].old_y / 512;
            x = dat_33706a.shots[i].x / 512;
            y = dat_33706a.shots[i].y / 512 - 1;
            dat_33706a.shots[i].life_or_kind--;
            if (dat_33706a.shots[i].kind_or_fuse == 0
                || dat_33706a.shots[i].kind_or_fuse == 2) {
                y++;
                sub_12ae82(x, y, dat_33706a.shots[i].speed_x,
                           dat_33706a.shots[i].speed_y);
            }
            if (y > 16) {
                replayed = sub_13956d(&x, &y, &hit_x, &hit_y);
                hit = replayed
                      | sub_12a406(dat_33706a.current_worm, &x, &y, old_x, old_y,
                                   &hit_x, &hit_y);
            } else {
                hit = 0;
                if (dat_33706a.shots[i].kind_or_fuse == 1
                    || dat_33706a.shots[i].kind_or_fuse == 39
                    || dat_33706a.shots[i].kind_or_fuse == 47)
                    dat_33706a.shots[i].x = 0;
            }
            if (dat_33706a.shots[i].kind_or_fuse == 34) {
                if (sub_12d870(dat_33706a.shots[i].x + 0x400,
                               dat_33706a.shots[i].y + 0x400,
                               0x1000, 0x1000)) {
                    dat_33706a.worms[dat_33706a.found_worm].facing =
                        WORM.facing;
                    dat_33706a.worms[dat_33706a.found_worm].speed_x =
                        WORM.facing * 1331;
                    dat_33706a.worms[dat_33706a.found_worm].speed_y =
                        -0x300;
                    dat_33706a.worms[dat_33706a.found_worm].y -=
                        0x200;
                    dat_33706a.worms[dat_33706a.found_worm].thrown = 1;
                    hit = 1;
                    sub_11f494(dat_33706a.found_worm, WORM.weapon_damage);
                    dat_33706a.shots[i].x = 0;
                    sub_13b472(11, sub_118357(dat_33706a.found_worm), 255,
                               dat_33706a.found_worm);
                }
                sub_12f20d(dat_33706a.shots[i].x - 0x400,
                           dat_33706a.shots[i].y - 0x400, 16);
                if (dat_33706a.mine_pushed != 0)
                    dat_33706a.shots[i].x = 0;
            }
            if (dat_33706a.shots[i].kind_or_fuse == 56) {
                int dx, dy;

                dat_33706a.line_end_x = dat_33706a.shots[i].x;
                dat_33706a.line_end_y = dat_33706a.shots[i].y;
                dx = (dat_33706a.line_end_x - WORM.x) / 512;
                dy = (dat_33706a.line_end_y - WORM.y) / 512;
                dx *= dx;
                dy *= dy;
                if (dx + dy > 150 * 150 || dat_33706a.line_end_y < 8
                    || dat_33706a.line_end_y > 0x2f400
                    || dat_33706a.line_end_x > 0x78000
                    || dat_33706a.line_end_x < 0x200) {
                    dat_172224 = 25;
                    dat_33706a.rope_state = 1;
                    dat_33706a.shots[i].x = 0;
                    dat_33706a.line_end_x = 0;
                    dat_33706a.line_end_y = 0;
                    dat_33706a.line_x = 0;
                    dat_33706a.line_y = 0;
                    dat_33706a.turn_clock_stopped = 0;
                    dat_33706a.turn_actions_left = 1;
                    sub_11a93d();
                } else if (hit != 0) {
                    dat_33706a.line_end_x = hit_x << 9;
                    dat_33706a.line_end_y = hit_y << 9;
                    sub_1327ba();
                }
            }
            if (hit != 0
                || (dat_33706a.shots[i].kind_or_fuse == 34
                    && dat_33706a.shots[i].life_or_kind == 0)) {
                if (dat_33706a.shots[i].kind_or_fuse == 34) {
                    dat_33706a.impact_x = (x + 4) << 9;
                    dat_33706a.impact_y = (y + 1) << 9;
                    dat_33706a.impact_frame = 1;
                    if (dat_33706a.shots[i].speed_x > 0)
                        dat_33706a.impact_picture = dat_201db0[441] + 208;
                    else
                        dat_33706a.impact_picture = dat_201db0[432] + 208;
                } else if (dat_33706a.shots[i].kind_or_fuse == 39
                           || dat_33706a.shots[i].kind_or_fuse == 47) {
                    if (dat_33706a.burst_ticks != 0) {
                        int solid;

                        if (dat_33706a.burst_hit_x == 0) {
                            dat_33706a.burst_hit_x = hit_x;
                            dat_33706a.burst_hit_y = hit_y;
                        }
                        dat_33706a.cell_mask = 0;
                        solid = SOLID(hit_x, hit_y);
                        dat_33706a.cell_mask = 0xffff;
                        sub_13020c(x << 9, y << 9,
                                   dat_33706a.shots[i].speed_x,
                                   dat_33706a.shots[i].speed_y, solid);
                    }
                } else if (dat_33706a.shots[i].kind_or_fuse == 1) {
                    int solid;

                    dat_33706a.cell_mask = 0;
                    solid = SOLID(hit_x, hit_y);
                    dat_33706a.cell_mask = 0xffff;
                    sub_13009b(hit_x << 9, hit_y << 9,
                               dat_33706a.shots[i].speed_x,
                               dat_33706a.shots[i].speed_y, solid);
                } else if (dat_33706a.shots[i].kind_or_fuse == 56) {
                    sub_12def3(dat_33706a.shots[i].old_x,
                               dat_33706a.shots[i].old_y,
                               dat_33706a.shots[i].speed_x);
                } else {
                    dat_33706a.homing_target_set = 0;
                    hit_x -= dat_33706a.shots[i].speed_x / 1024;
                    hit_y -= dat_33706a.shots[i].speed_y / 1024;
                    sub_12b335((hit_x - 16) << 9, (hit_y - 24) << 9, 45,
                               WORM.weapon_damage, 0);
                }
                dat_33706a.shots[i].x = 0;
                dat_33706a.view_follow_mode = 0;
            }
            if (y > 382 || x < 1 || x > 960) {
                if (dat_33706a.shots[i].kind_or_fuse == 0
                    && sub_128021(0, 4) == 0)
                    sub_13b472(41,
                               sub_1183b9(dat_33706a.shots[i].x),
                               128, dat_33706a.current_worm);
                else if ((dat_33706a.shots[i].kind_or_fuse == 0
                          || dat_33706a.shots[i].kind_or_fuse == 2)
                         && y > 382)
                    sub_129e1b(i, 128);
                dat_33706a.shots[i].x = 0;
                dat_33706a.view_follow_mode = 0;
            }
        }
    }
}

/* 0x12e620: draws the picture of each shot in use, but not of kinds 1, 39 and
 * 47. */
void sub_12e620(void)
{
    int i;

    i = 0;
    while (i < 8) {
        if (dat_33706a.shots[i].x != 0
            && dat_33706a.shots[i].kind_or_fuse != 39
            && dat_33706a.shots[i].kind_or_fuse != 47
            && dat_33706a.shots[i].kind_or_fuse != 1)
            sub_118076(dat_33706a.shots[i].picture,
                       dat_33706a.shots[i].x / 512 - 2,
                       dat_33706a.shots[i].y / 512 - 2, 16, 7);
        i++;
    }
}

/* 0x12e692: draws the particles of the sets in use, each as one pixel of the
 * 320 by 168 view at dat_25b2f0; column 0 and row 0 are left out. */
void sub_12e692(void)
{
    int i, j, y, x;

    i = 0;
    while (i < 8) {
        if (dat_1fd090[i] != 0) {
            for (j = i * 128; j < i * 128 + 128; j++) {
                if (dat_1d0f50[j].x != 0) {
                    x = dat_1d0f50[j].x / 512 - dat_33706a.view_x;
                    y = dat_1d0f50[j].y / 512 - dat_33706a.view_y;
                    x = (x << 16) / dat_33706a.zoom;
                    y = (y << 16) / dat_33706a.zoom;
                    if (x > 0 && x < 320 && y > 0 && y < 168)
                        dat_25b2f0[y * 320 + x] = dat_1d0f50[j].colour;
                }
            }
        }
        i++;
    }
}

/* 0x12e78f: a blast of radius pixels. Its centre is (x, y) moved right by half
 * the radius (by 7/10 of that half, if the radius is over 50) and down by half
 * the radius, 6 and lower pixels. A worm nearer than that loses energy, from 1
 * to damage, and is thrown. While dat_17222c is 0, it is then given the
 * number, from 1, of the worm that lost the most; or else, if some worm was
 * within 16 pixels beyond the radius, -1, and one time in four what the remark
 * about that is made from (dat_16f6f4, near_miss_own, near_miss_other). */
void sub_12e78f(int x, int y, int radius, int damage, int lower)
{
    int i, most = 0, near_own = 0, near_other = 0;
    int near_worm = dat_33706a.current_worm;
    int distance;

    if (radius > 50)
        x += radius / 2 * 7 * 512 / 10;
    else
        x += radius / 2 * 512;
    y += (radius / 2 + 6 + lower) * 512;
    i = 0;
    while (i < 16) {
        if (dat_33706a.worms[i].x != 0) {
            int amount, dx, dy;

            dx = (dat_33706a.worms[i].x - x) / 512;
            dy = (dat_33706a.worms[i].y - y) / 512;
            distance = dx * dx + dy * dy;
            if (distance < radius * radius) {
                int larger, push;

                dat_33706a.worm_in_blast = 1;
                amount = damage
                         * ((radius * radius - distance) * 235 / 256)
                         / (radius * radius);
                if (amount >= damage * 75 / 100)
                    amount += damage / 10;
                if (amount == 0)
                    amount = 1;
                else if (amount > damage)
                    amount = damage;
                sub_11f494(i, amount);
                push = amount;
                if (i == dat_33706a.current_worm)
                    dat_33706a.hurt_self = 1;
                if (dat_17222c == 0) {
                    if (i / 4 == dat_33706a.current_team)
                        dat_33706a.hurt_own_team = 1;
                    if (amount > dat_33706a.worms[i].energy)
                        amount = dat_33706a.worms[i].energy;
                    if (amount > dat_172230) {
                        most = i + 1;
                        dat_172230 = amount;
                        dat_172234 = dat_33706a.long_shot_wait;
                        if (dat_33706a.long_shot_wait == 0 && amount > damage / 2)
                            dat_33706a.long_shot_hit = 1;
                    }
                }
                larger = sub_12dc03(dx, dy);
                if (larger == 0) {
                    larger = 512;
                    dy = -512;
                }
                dat_33706a.worms[i].speed_y =
                    dat_33706a.worms[i].speed_y / 2;
                dat_33706a.worms[i].speed_x +=
                    push * dx * 512 / (larger * 16);
                dat_33706a.worms[i].speed_y +=
                    (push * dy * 512 / (larger * 16)) | 1;
                if (dat_33706a.worms[i].speed_x > 0)
                    dat_33706a.worms[i].facing = 1;
                else
                    dat_33706a.worms[i].facing = -1;
                if (!SOLID(dat_33706a.worms[i].x / 512,
                           dat_33706a.worms[i].y / 512 - 4))
                    dat_33706a.worms[i].y -= 0x200;
                dat_33706a.worms[i].jump_phase = 0;
                if (dat_33706a.worms[i].thrown == 0)
                    sub_13b472(sub_128021(0, 2) + 6, sub_118357(i), 255, i);
                dat_33706a.worms[i].thrown = 1;
                if (i == dat_33706a.current_worm) {
                    if (dat_33706a.rope_state == 2)
                        sub_132993();
                    if (dat_33706a.bungee_state >= 2)
                        sub_134d25();
                    if (dat_33706a.worms[i].weapon == 31) {
                        dat_33706a.kamikaze_flying = 0;
                        dat_33706a.view_follow_mode = 0;
                        dat_33706a.shot_power = 16;
                    }
                    if (dat_33706a.dig_ticks != 0)
                        dat_33706a.shot_power = 16;
                    dat_33706a.kamikaze_flying = 0;
                    dat_33706a.dig_ticks = 0;
                    dat_33706a.teleport_out_ticks = 0;
                    dat_33706a.teleport_in_ticks = 0;
                    dat_33706a.burst_ticks = 0;
                    dat_33706a.current_worm_blasted = 1;
                    if (dat_33706a.turn_actions_left > 0) {
                        dat_33706a.shotgun_shots = 2;
                        dat_33706a.turn_actions_left = 0;
                        dat_33706a.turn_clock_stopped = 1;
                    }
                }
            }
            if (distance > radius * radius
                && distance < (radius + 16) * (radius + 16)) {
                if (i / 4 == dat_33706a.current_team)
                    near_own = 1;
                else
                    near_other = 1;
                near_worm = i;
            }
        }
        i++;
    }
    if (dat_17222c == 0 && most != 0) {
        dat_17222c = most;
        if (most - 1 == WORM.last_attacker) {
            dat_33706a.revenge_hit = 1;
            WORM.last_attacker = -1;
        }
    }
    if (dat_17222c == 0 && most == 0 && (near_other != 0 || near_own != 0)) {
        dat_17222c = -1;
        if (sub_128021(0, 3) == 0) {
            dat_16f6f4 = near_worm;
            dat_33706a.near_miss_own = near_own;
            dat_33706a.near_miss_other = near_other;
        }
    }
}

/* SOLID with the mask on the left of &, which 0x12ec91's registers show. */
#define SOLID_MASK_FIRST(x, y)                                            \
    ((y) > 0 && (uint32_t)(x) < 960 &&                                    \
     ((dat_2addb0[(y) * 960 + (x)] != 128) |                              \
      (dat_33706a.cell_mask & dat_196350[(y) / 2][(x) / 2])))

/* 0x12ec91: as 0x12e78f, for a hit. The centre is moved right by half the
 * radius and down by half the radius, lower and 3. The energy lost falls off
 * without 0x12e78f's factor of 235/256, may be 0, gets the extra tenth above
 * three quarters of damage, and does not set long_shot_hit. With the current
 * worm's weapon 39 or 47, a worm whose pending_damage is below 50 or 80 loses
 * the current worm's weapon_damage instead and others nothing. For weapons 6,
 * 39 and 47 the throw goes by the side of the centre the worm is on, not by how
 * far. While burst_ticks is not 0 the worm's speed is divided by an eighth of
 * it (a quarter with the theme 2), or by 1 if that is 0. The test for a worm
 * just beyond the radius stands inside the test for one within it, so near_own
 * and near_other stay 0. */
void sub_12ec91(int x, int y, int radius, int damage, int lower)
{
    int i, most, near_own, near_other;
    int near_worm;
    int distance, amount, slow;

    most = 0;
    near_other = 0;
    near_own = 0;
    near_worm = dat_33706a.current_worm;
    x += radius / 2 * 512;
    y += (radius / 2 + lower + 3) * 512;
    i = 0;
    while (i < 16) {
        if (dat_33706a.worms[i].x != 0) {
            int dx, dy;

            dx = (dat_33706a.worms[i].x - x) / 512;
            dy = (dat_33706a.worms[i].y - y) / 512;
            distance = dx * dx + dy * dy;
            if (distance < radius * radius) {
                int larger, push;

                dat_33706a.worm_in_blast = 1;
                amount = radius * radius - distance;
                amount = amount * damage / (radius * radius);
                if (amount > damage * 3 / 4)
                    amount += damage / 10;
                if (WORM.weapon == 39) {
                    if (dat_33706a.worms[i].pending_damage >= 50)
                        amount = 0;
                    else
                        amount = WORM.weapon_damage;
                }
                if (WORM.weapon == 47) {
                    if (dat_33706a.worms[i].pending_damage >= 80)
                        amount = 0;
                    else
                        amount = WORM.weapon_damage;
                }
                if (amount > damage)
                    amount = damage;
                if (WORM.weapon == 6 || WORM.weapon == 39
                    || WORM.weapon == 47) {
                    if (dat_33706a.worms[i].x - x >= 0)
                        dx = radius * 512;
                    else
                        dx = -radius * 512;
                    if (dat_33706a.worms[i].y - y >= 0)
                        dy = radius * 512;
                    else
                        dy = -radius * 512;
                    push = 30;
                } else {
                    push = amount;
                }
                sub_11f494(i, amount);
                if (i == dat_33706a.current_worm)
                    dat_33706a.hurt_self = 1;
                if (dat_17222c == 0) {
                    if (i / 4 == dat_33706a.current_team)
                        dat_33706a.hurt_own_team = 1;
                    if (amount > dat_33706a.worms[i].energy)
                        amount = dat_33706a.worms[i].energy;
                    if (amount > dat_172230) {
                        most = i + 1;
                        dat_172230 = amount;
                        dat_172234 = dat_33706a.long_shot_wait;
                    }
                }
                larger = sub_12dc03(dx, dy) / 512;
                if (larger == 0) {
                    larger = 1;
                    dy = -512;
                }
                dat_33706a.worms[i].speed_y =
                    dat_33706a.worms[i].speed_y / 2;
                dat_33706a.worms[i].speed_x += push * dx / (larger * 20);
                dat_33706a.worms[i].speed_y +=
                    (push * dy / (larger * 20)) | 1;
                if (dat_33706a.worms[i].speed_x > 0)
                    dat_33706a.worms[i].facing = 1;
                else
                    dat_33706a.worms[i].facing = -1;
                if (!SOLID_MASK_FIRST(dat_33706a.worms[i].x / 512,
                                      dat_33706a.worms[i].y / 512
                                      - 4))
                    dat_33706a.worms[i].y -= 0x200;
                dat_33706a.worms[i].jump_phase = 0;
                if (dat_33706a.burst_ticks != 0) {
                    if (dat_3354d0 == 2)
                        slow = dat_33706a.burst_ticks / 4;
                    else
                        slow = dat_33706a.burst_ticks / 8;
                    if (slow == 0)
                        slow = 1;
                    dat_33706a.worms[i].speed_x /= slow;
                    dat_33706a.worms[i].speed_y /= slow;
                }
                if (dat_33706a.worms[i].thrown == 0)
                    sub_13b472(sub_128021(0, 2) + 6, sub_118357(i), 255, i);
                dat_33706a.worms[i].thrown = 1;
                if (i == dat_33706a.current_worm) {
                    if (dat_33706a.rope_state == 2)
                        sub_132993();
                    if (dat_33706a.bungee_state >= 2)
                        sub_134d25();
                    if (dat_33706a.worms[i].weapon == 31) {
                        dat_33706a.kamikaze_flying = 0;
                        dat_33706a.view_follow_mode = 0;
                        dat_33706a.shot_power = 16;
                    }
                    dat_33706a.burst_ticks = 0;
                    dat_33706a.current_worm_blasted = 1;
                    if (dat_33706a.turn_actions_left > 0) {
                        dat_33706a.shotgun_shots = 2;
                        dat_33706a.turn_actions_left = 0;
                        dat_33706a.turn_clock_stopped = 1;
                    }
                }
                if (distance > radius * radius
                    && distance < (radius + 16) * (radius + 16)) {
                    if (i / 4 == dat_33706a.current_team)
                        near_own = 1;
                    else
                        near_other = 1;
                    near_worm = i;
                }
            }
        }
        i++;
    }
    if (dat_17222c == 0 && most != 0) {
        dat_17222c = most;
        if (most - 1 == WORM.last_attacker) {
            dat_33706a.revenge_hit = 1;
            WORM.last_attacker = -1;
        }
    }
    if (dat_17222c == 0 && most == 0 && (near_other != 0 || near_own != 0)) {
        dat_17222c = -1;
        if (sub_128021(0, 3) == 0) {
            dat_33706a.near_miss_own = near_own;
            dat_33706a.near_miss_other = near_other;
            dat_16f6f4 = near_worm;
        }
    }
}

/* Turned over for each piece made. */
extern int32_t dat_172258;

/* 0x12f20d: throws the entries of mines whose position is within size
 * pixels of the middle of the size by size square at (x, y) away from it, the
 * nearer the harder, and sets mine_pushed if there was one. */
void sub_12f20d(int x, int y, int size)
{
    int i, dx, dy, distance, push, larger;

    dat_33706a.mine_pushed = 0;
    x += size / 2 * 512;
    y += size / 2 * 512;
    for (i = 0; i < 24; i++) {
        if (dat_33706a.mines[i].x != 0) {
            dx = (dat_33706a.mines[i].x - x) / 512;
            dy = (dat_33706a.mines[i].y - y) / 512;
            distance = dx * dx;
            distance += dy * dy;
            if (distance < size * size) {
                push = size * size - distance;
                push = push * 50 / (size * size);
                larger = sub_12dc03(dx, dy);
                if (larger == 0) {
                    dy = -512;
                    larger = 512;
                }
                dat_33706a.mines[i].speed_x =
                    dx * push * 512 / (larger * 16);
                dat_33706a.mines[i].speed_y =
                    dy * push * 512 / (larger * 16);
                dat_33706a.mines[i].y -= 512;
                dat_33706a.mine_pushed = 1;
            }
        }
    }
}

/* 0x12f32a: the same for the entries of bomblets, with a speed from each of
 * the two distances on its own. */
void sub_12f32a(int x, int y, int size)
{
    int i, dx, dy, push;

    x += size / 2 * 512;
    y += size / 2 * 512;
    for (i = 0; i < 10; i++) {
        if (dat_33706a.bomblets[i].x != 0) {
            dx = (dat_33706a.bomblets[i].x - x) / 512;
            dy = (dat_33706a.bomblets[i].y - y) / 512;
            if (dx * dx + dy * dy < size * size) {
                if (dx >= 0)
                    push = (size - abs(dx)) | 1;
                else
                    push = -((size - abs(dx)) | 1);
                dat_33706a.bomblets[i].speed_x = push * 512 >> 5;
                dat_33706a.bomblets[i].speed_y =
                    -((size - abs(dy)) * 512 >> 6);
                dat_33706a.bomblets[i].y -= 512;
            }
        }
    }
}

/* 0x12f422: takes away the entries of crates that are within
 * size * 12 / 10 pixels, each with the blast of 0x12b335; one with a picture
 * goes to 0x131b10 first, which gets its number from 0. Unless the table of
 * weapons gives 30 or 31 for it, dat_17220c is set to 50. */
void sub_12f422(int x, int y, int size)
{
    int i, dx, dy;

    size = size * 12 / 10;
    x += size / 2 * 512;
    y += size / 2 * 512;
    for (i = 0; i < 5; i++) {
        if (dat_33706a.crates[i].x != 0) {
            dx = (dat_33706a.crates[i].x - x) / 512;
            dy = (dat_33706a.crates[i].y - y) / 512;
            if (dx * dx + dy * dy < size * size) {
                if (dat_33706a.crates[i].under_offset != 0)
                    sub_131b10(i);
                sub_12b335(dat_33706a.crates[i].x - 0x3000,
                           dat_33706a.crates[i].y - 0x3000,
                           45, 50, 0);
                dat_33706a.crates[i].x = 0;
                if (dat_1723e4[dat_33706a.crates[i].content] != 30
                    && dat_1723e4[dat_33706a.crates[i].content] != 31)
                    dat_17220c = 50;
            }
        }
    }
}

/* 0x12f526: writes 128 to every byte of dst under a byte of src that is not
 * 128, a width by height part at (x, y), cut to 960 by 400; with dat_16dd6f
 * set, 0x12a65c first keeps what is drawn over. A cut at the left moves src on,
 * one at the top does not happen: only the bottom is cut. */
void sub_12f526(const uint8_t *src, uint8_t *dst, int x, int y, int width,
                int height, int src_pitch, int dst_pitch)
{
    int row, i;

    if (x > 960 || x + width < 0 || y + height < 0 || y > 400)
        return;
    if (x + width > 960)
        width = 960 - x;
    if (x < 0) {
        src -= x;
        width += x;
        x = 0;
    }
    if (y + height > 400)
        height = 400 - y;
    dst = dst + y * dst_pitch + x;
    if (width > 0) {
        if (dat_16dd6f != 0)
            sub_12a65c(src, dst, width, height, src_pitch, dst_pitch);
        for (row = 0; row < height; row++) {
            for (i = 0; i < width; i++) {
                if (src[i] != 128)
                    dst[i] = 128;
            }
            src += src_pitch;
            dst += dst_pitch;
        }
    }
}

/* 0x12f62b: gives a set of particles the colours 65 to 68, then replaces them,
 * one after another, with those found in every second line from (x, y) down,
 * height lines, passing over 128 and the one found last. The colour found last
 * is read from set 0, whatever the set. */
void sub_12f62b(int x, int y, int set, int height)
{
    const uint8_t *pixel;
    int line, count, colour;
    long last;

    pixel = dat_2addb0 + y * 960 + x;
    dat_1fd0b0[set * 4] = 65;
    dat_1fd0b0[set * 4 + 1] = 66;
    dat_1fd0b0[set * 4 + 2] = 67;
    dat_1fd0b0[set * 4 + 3] = 68;
    count = 0;
    last = 0;
    for (line = 0; line < height && count < 4; line += 2) {
        colour = *pixel;
        if (colour != 128 && dat_1fd0b0[last] != colour) {
            dat_1fd0b0[set * 4 + count] = colour;
            last = count;
            count++;
        }
        pixel += 2 * 960;
    }
}

/* 0x12f6c3: with dat_171b88 set, takes a set of dat_35a9b0 into use and makes
 * the first count of its 16 at (x, y), each with a random speed upwards. */
void sub_12f6c3(int x, int y, int set, int count)
{
    int i, end;

    if (dat_171b88 != 0) {
        dat_35b5b0[set] = 1;
        end = set * 16 + count;
        for (i = set * 16; i < end; i++) {
            dat_35a9b0[i].x = x;
            dat_35a9b0[i].y = y;
            dat_35a9b0[i].speed_x = sub_128021(-0x400, 0x400);
            dat_35a9b0[i].speed_y = sub_128021(-0x600, -0x200);
            dat_35a9b0[i].serial = dat_172258;
            dat_172258 ^= 1;
            dat_35a9b0[i].age = 0;
        }
    }
}

/* 0x12f760: with dat_171b88 set, moves the 16 pieces from first on, gravity
 * pulling them down; one that hits something solid goes back at a third of its
 * speed, and each ends after 32 steps. While one is in use settle_ticks is put
 * back to 50. Returns settle_ticks. */
int sub_12f760(int first)
{
    int i, wait;

    if (dat_171b88 == 0)
        return dat_33706a.settle_ticks;
    wait = dat_33706a.settle_ticks;
    for (i = first; i < first + 16; i++) {
        if (dat_35a9b0[i].x != 0) {
            dat_35a9b0[i].x += dat_35a9b0[i].speed_x;
            dat_35a9b0[i].y += dat_35a9b0[i].speed_y;
            dat_35a9b0[i].speed_y += dat_33706a.gravity;
            wait = 50;
            if (SOLID(dat_35a9b0[i].x / 512, dat_35a9b0[i].y / 512)) {
                dat_35a9b0[i].speed_x = -(dat_35a9b0[i].speed_x / 3);
                dat_35a9b0[i].speed_y = -(dat_35a9b0[i].speed_y / 3);
            }
            dat_35a9b0[i].age += 4;
            if (dat_35a9b0[i].age >= 128)
                dat_35a9b0[i].x = 0;
        }
    }
    dat_33706a.settle_ticks = wait;
    return dat_33706a.settle_ticks;
}

/* 0x12f8e5: with dat_171b88 set, draws every piece in use, 8 by 8, by its age
 * from sheet 753, the mirrored one if it does not move right. */
void sub_12f8e5(void)
{
    int i;

    if (dat_171b88 != 0) {
        for (i = 0; i < 128; i++) {
            if (dat_35a9b0[i].x != 0) {
                if (dat_35a9b0[i].speed_x > 0)
                    sub_118076(dat_201db0[753] + 160
                                   + dat_35a9b0[i].age / 16 * 8,
                               dat_35a9b0[i].x / 512 - 4,
                               dat_35a9b0[i].y / 512 - 4, 8, 8);
                else
                    sub_118076(dat_26edf0[753] + 160
                                   + dat_35a9b0[i].age / 16 * 8,
                               dat_35a9b0[i].x / 512 - 4,
                               dat_35a9b0[i].y / 512 - 4, 8, 8);
            }
        }
    }
}

/* 0x12f9ca: takes a set of particles into use and makes its first count at (x,
 * y), each with a random speed upwards and one of the set's colours. */
void sub_12f9ca(int x, int y, int set, int count)
{
    int i;

    dat_1fd090[set] = 1;
    for (i = 0; i < count; i++) {
        dat_1d0f50[set * 128 + i].x = x;
        dat_1d0f50[set * 128 + i].y = y;
        dat_1d0f50[set * 128 + i].speed_x = sub_128021(-0x400, 0x400);
        dat_1d0f50[set * 128 + i].speed_y = sub_128021(-0x600, -0x200);
        dat_1d0f50[set * 128 + i].colour =
            dat_1fd0b0[set * 4 + sub_128021(0, 3)];
        dat_1d0f50[set * 128 + i].age = 0;
    }
}

/* 0x12fa63: moves the 128 particles from first on, as 0x12f760 does its
 * pieces: one that leaves the 960 by 400 ends, one that hits something solid
 * goes back at a third of its speed and ends the sixth time. While one is
 * moved settle_ticks is put to 50. Returns settle_ticks. */
int sub_12fa63(int first)
{
    int i, wait, x, y;

    wait = dat_33706a.settle_ticks;
    for (i = first; i < first + 128; i++) {
        if (dat_1d0f50[i].x != 0) {
            x = dat_1d0f50[i].x / 512;
            y = dat_1d0f50[i].y / 512;
            if (x > 0 && x < 960 && y > 0 && y < 400) {
                dat_1d0f50[i].x += dat_1d0f50[i].speed_x;
                dat_1d0f50[i].y += dat_1d0f50[i].speed_y;
                dat_1d0f50[i].speed_y += dat_33706a.gravity;
                wait = 50;
                if (SOLID(dat_1d0f50[i].x / 512, dat_1d0f50[i].y / 512)) {
                    dat_1d0f50[i].speed_y = -(dat_1d0f50[i].speed_y / 3);
                    dat_1d0f50[i].speed_x = -(dat_1d0f50[i].speed_x / 3);
                    dat_1d0f50[i].age++;
                    if (dat_1d0f50[i].age > 5)
                        dat_1d0f50[i].x = 0;
                }
            } else {
                dat_1d0f50[i].x = 0;
            }
        }
    }
    dat_33706a.settle_ticks = wait;
    return dat_33706a.settle_ticks;
}

/* 0x12fc28: for the entry n of blasts, size 50 or more: makes its set of
 * particles and 16 pieces, in the colours found below it, and clears a shape
 * 61 by 61 out of the landscape. */
void sub_12fc28(int n)
{
    sub_12f62b(dat_33706a.blasts[n].x / 512 + 32,
               dat_33706a.blasts[n].y / 512, n, 61);
    sub_12f9ca(dat_33706a.blasts[n].x + 0x4000,
               dat_33706a.blasts[n].y + 0x4000, n, 64);
    sub_12f6c3(dat_33706a.blasts[n].x + 0x4000,
               dat_33706a.blasts[n].y + 0x4000, n, 16);
    sub_12f526(dat_201db0[573] + 256, dat_2addb0,
               dat_33706a.blasts[n].x / 512 - 4,
               dat_33706a.blasts[n].y / 512 - 4, 61, 61, 320, 960);
}

/* 0x12fd0c: the same for a size from 32 to 49: 41 by 41, and 12 pieces. */
void sub_12fd0c(int n)
{
    sub_12f62b(dat_33706a.blasts[n].x / 512 + 24,
               dat_33706a.blasts[n].y / 512, n, 47);
    sub_12f9ca(dat_33706a.blasts[n].x + 0x3000,
               dat_33706a.blasts[n].y + 0x4000, n, 64);
    sub_12f6c3(dat_33706a.blasts[n].x + 0x3000,
               dat_33706a.blasts[n].y + 0x4000, n, 12);
    sub_12f526(dat_201db0[545] + 200, dat_2addb0,
               dat_33706a.blasts[n].x / 512 - 2,
               dat_33706a.blasts[n].y / 512 + 6, 41, 41, 320, 960);
}

/* 0x12fdeb: the same for a size below 32: 25 by 25, half the particles and 8
 * pieces. */
void sub_12fdeb(int n)
{
    sub_12f62b(dat_33706a.blasts[n].x / 512 + 12,
               dat_33706a.blasts[n].y / 512, n, 21);
    sub_12f9ca(dat_33706a.blasts[n].x + 0x1800,
               dat_33706a.blasts[n].y + 0x4000, n, 32);
    sub_12f6c3(dat_33706a.blasts[n].x + 0x1800,
               dat_33706a.blasts[n].y + 0x4000, n, 8);
    sub_12f526(dat_201db0[545] + 168, dat_2addb0,
               dat_33706a.blasts[n].x / 512 - 2,
               dat_33706a.blasts[n].y / 512 + 10, 25, 25, 320, 960);
}

/* 0x12feca: a tick. Counts dat_17220c down, and as it ends plays sound 17 one
 * time in eight. Moves the particles and pieces of the eight sets; both put
 * what is returned, settle_ticks, into dat_1fd090, the pieces too, whose own
 * flags in dat_35b5b0 stay set. Then steps the entries of blasts in use,
 * with age their age and radius their size: at 2 an entry pushes what
 * is near it and blasts the worms, at 5 it leaves its mark by its size, and
 * at 10 it ends. */
void sub_12feca(void)
{
    int i;

    if (dat_17220c != 0) {
        dat_17220c--;
        if (dat_17220c == 0 && sub_128021(0, 7) == 0)
            sub_13b472(17, sub_1183b9(0x3c000), 255, dat_33706a.current_worm);
    }
    i = 0;
    while (i < 8) {
        if (dat_1fd090[i] != 0)
            dat_1fd090[i] = sub_12fa63(i * 128);
        if (dat_35b5b0[i] != 0)
            dat_1fd090[i] = sub_12f760(i * 16);
        if (dat_33706a.blasts[i].x != 0) {
            dat_33706a.settle_ticks = 50;
            dat_33706a.blasts[i].age++;
            if (dat_33706a.blasts[i].age >= 10)
                dat_33706a.blasts[i].x = 0;
            if (dat_33706a.blasts[i].age == 2) {
                int size;

                size = dat_33706a.blasts[i].radius;
                if ((dat_171a40 == 0 && size != 23 && size != 56
                     && dat_33706a.airstrike_started == 0)
                    || (dat_171a40 != 0 && size != 34 && size != 84
                        && dat_33706a.airstrike_started == 0))
                    sub_12f32a(dat_33706a.blasts[i].x,
                               dat_33706a.blasts[i].y, size);
                sub_12f20d(dat_33706a.blasts[i].x,
                           dat_33706a.blasts[i].y, size);
                sub_12f422(dat_33706a.blasts[i].x,
                           dat_33706a.blasts[i].y, size);
                sub_12e78f(dat_33706a.blasts[i].x,
                           dat_33706a.blasts[i].y, size,
                           dat_33706a.blasts[i].damage,
                           dat_33706a.blasts[i].centre_drop);
            }
            if (dat_33706a.blasts[i].age == 5) {
                if (dat_33706a.blasts[i].radius >= 50)
                    sub_12fc28(i);
                else if (dat_33706a.blasts[i].radius >= 32)
                    sub_12fd0c(i);
                else
                    sub_12fdeb(i);
            }
        }
        i++;
    }
}

/* 0x13009b: a shot's end: clears a shape 21 by 21 out of the landscape and,
 * if solid, takes set 0 for 128 particles thrown away from the way the shot
 * went. Then a blast of 20 pixels with the current worm's weapon_damage, and
 * pushes. The particles are placed back by a 1024th of -1 or 1, which is
 * nothing. */
void sub_13009b(int x, int y, int speed_x, int speed_y, int solid)
{
    int i, side;

    sub_12f526(dat_201db0[545] + 144, dat_2addb0, x / 512 - 10,
               y / 512 - 10, 21, 21, 320, 960);
    if (speed_x > 0)
        side = -1;
    else
        side = 1;
    x += 0xc00;
    y += 0x400;
    if (solid != 0) {
        dat_1fd090[0] = 1;
        for (i = 0; i < 128; i++) {
            dat_1d0f50[i].x = x - side / 1024;
            dat_1d0f50[i].y = y - speed_y / 1024;
            dat_1d0f50[i].speed_x = sub_128021(-0x200, 0x600) * side;
            dat_1d0f50[i].speed_y = sub_128021(-0x400, 0x400);
            dat_1d0f50[i].colour = dat_1fd0b0[sub_128021(0, 3)];
            dat_1d0f50[i].age = 0;
        }
    }
    if (side == 1)
        x += 0x1400;
    x -= 0x2000;
    y -= 0x2000;
    sub_12ec91(x, y, 20, WORM.weapon_damage, 0);
    sub_12f20d(x, y, 20);
    sub_12f422(x, y, 32);
}

/* 0x13020c: another shot's end, with a shape 9 by 9 put back along the speed.
 * The particles are 64 of the first set not in use, or of set 0 if all are,
 * and the blast is of 16 pixels, the pushes 6 above it. As in
 * 0x12f9ca, it reads the colour at (set * 4 + n) * 4. */
void sub_13020c(int x, int y, int speed_x, int speed_y, int solid)
{
    int i, set, side;

    set = 0;
    sub_12f526(dat_201db0[545] + 128, dat_2addb0,
               x / 512 - 4 - speed_x / 4096, y / 512 - 4 - speed_y / 4096,
               9, 9, 320, 960);
    if (speed_x > 0)
        side = -1;
    else
        side = 1;
    i = 0;
    for (; i < 8; i++) {
        if (dat_1fd090[i] == 0) {
            set = i;
            i = 8;
        }
    }
    y += 0x400;
    if (solid != 0) {
        dat_1fd090[set] = 1;
        for (i = set * 128; i < set * 128 + 64; i++) {
            dat_1d0f50[i].x = x;
            dat_1d0f50[i].y = y;
            dat_1d0f50[i].speed_x = sub_128021(-0x200, 0x600) * side;
            dat_1d0f50[i].speed_y = sub_128021(-0x400, 0x400);
            dat_1d0f50[i].colour = dat_1fd0b0[set * 4 + sub_128021(0, 3)];
            dat_1d0f50[i].age = 0;
        }
    }
    x += 0xc00;
    if (side == 1)
        x += 0x1400;
    y -= 0x1000;
    x -= 0x2000;
    sub_12ec91(x, y, 16, WORM.weapon_damage, 0);
    y -= 0xc00;
    sub_12f20d(x, y, 16);
    sub_12f422(x, y, 32);
}

/* A part of a sheet of dat_201db0, from its byte x on line sheet. */
typedef struct {
    int32_t x, sheet, width, height;
} rec16e854_t;
STATIC_ASSERT(rec16e854_t_size, sizeof(rec16e854_t) == 0x10);
/* The pictures of a flash. How many there are is not known. */
extern rec16e854_t dat_16e854[];

/* 0x1303cb: draws a picture of dat_16e854 for each entry of blasts in
 * use: the one of its age, 10 further on for a size below 45, and 12 to the
 * left for one below 32. */
void sub_1303cb(void)
{
    int i, left, picture;

    for (i = 0; i < 8; i++) {
        if (dat_33706a.blasts[i].x != 0) {
            if (dat_33706a.blasts[i].radius < 32)
                left = -12;
            else
                left = 0;
            if (dat_33706a.blasts[i].radius >= 45)
                picture = dat_33706a.blasts[i].age;
            else
                picture = dat_33706a.blasts[i].age + 10;
            sub_118076(dat_201db0[dat_16e854[picture].sheet]
                           + dat_16e854[picture].x,
                       dat_33706a.blasts[i].x / 512 + left,
                       dat_33706a.blasts[i].y / 512,
                       dat_16e854[picture].width, dat_16e854[picture].height);
        }
    }
}

/* 0x130479: starts the first free entry of mines at (x, y), at rest, or
 * entry 0 if none is free. */
void sub_130479(int x, int y)
{
    int i;

    i = 0;
    while (i < 24 && dat_33706a.mines[i].x != 0)
        i++;
    if (i >= 24)
        i = 0;
    dat_33706a.mines[i].y = y;
    dat_33706a.mines[i].x = x;
    dat_33706a.mines[i].speed_x = 0;
    dat_33706a.mines[i].speed_y = 0;
    dat_33706a.mines[i].spin = 0;
    dat_33706a.mines[i].trigger_mode = 0x600;
    dat_33706a.mines[i].view_follow_ticks = 0;
    dat_33706a.mines[i].fuse = 0;
}

/* 0x1304ea: the tick of mines. Each entry in use falls, turns its
 * picture with its speed across, bounces off the landscape (0x12a406,
 * 0x12c038), with a sound for a fast bounce, and ends off the bottom or the
 * sides. One in a box with a worm that 0x12d987 finds goes off at once, or,
 * with dat_171b9c set and trigger_mode 0, after a delay in fuse of 50 for
 * each step of dat_171b9c (at 4, a random one from 2 to 150), with a sound
 * every 16; either way the worm of found_worm is first put back by its speed.
 * It ends in the end of 0x12df80. */
void sub_1304ea(void)
{
    int i, x, y, old_x, old_y, hit_x, hit_y, speed_x, speed_y, turn;

    for (i = 0; i < 24; i++) {
        if (dat_33706a.mines[i].x != 0) {
            dat_33706a.mines[i].speed_y += dat_33706a.gravity;
            dat_33706a.mines[i].old_x =
                dat_33706a.mines[i].x;
            dat_33706a.mines[i].old_y =
                dat_33706a.mines[i].y;
            dat_33706a.mines[i].x +=
                dat_33706a.mines[i].speed_x;
            dat_33706a.mines[i].y +=
                dat_33706a.mines[i].speed_y;
            x = dat_33706a.mines[i].x / 512;
            y = dat_33706a.mines[i].y / 512;
            if (dat_33706a.mines[i].view_follow_ticks < 0)
                dat_33706a.mines[i].view_follow_ticks = 0;
            if (dat_33706a.mines[i].view_follow_ticks != 0)
                dat_33706a.mines[i].view_follow_ticks--;
            if (dat_33706a.mines[i].speed_x != 0)
                dat_33706a.settle_ticks = 50;
            old_x = dat_33706a.mines[i].old_x / 512;
            old_y = dat_33706a.mines[i].old_y / 512;
            turn = dat_33706a.mines[i].speed_x / 64;
            if (turn == 0 && dat_33706a.mines[i].speed_x >= 0)
                turn = 1;
            if (turn == 0 && dat_33706a.mines[i].speed_x < 0)
                turn = -1;
            dat_33706a.mines[i].spin += turn;
            dat_33706a.mines[i].spin &= 0x7f;
            if (sub_12a406(i, &x, &y, old_x, old_y, &hit_x, &hit_y)) {
                dat_33706a.mines[i].x =
                    (x << 9) | (dat_33706a.mines[i].x & 0x1ff);
                dat_33706a.mines[i].y =
                    (y << 9) | (dat_33706a.mines[i].y & 0x1ff);
                speed_x = dat_33706a.mines[i].speed_x;
                speed_y = dat_33706a.mines[i].speed_y;
                sub_12c038(x, y, &speed_x, &speed_y, 0);
                dat_33706a.mines[i].speed_x = speed_x;
                dat_33706a.mines[i].speed_y = speed_y;
                if (speed_x == 0)
                    dat_33706a.mines[i].spin = 0;
                if (abs(speed_y) > 0x100 || abs(speed_x) > 0x100)
                    sub_13b472(40, sub_1183b9(x << 9), 255,
                               dat_33706a.current_worm);
            }
            if (sub_12d987((x - 1) * 512, (y - 2) * 512, 0x2400, 0x2c00)
                && dat_33706a.teleport_in_ticks == 0 && WORM.animation != 24
                && (dat_33706a.mine_drop_ticks == 0
                    || (dat_33706a.mines[i].trigger_mode == 0
                        && dat_33706a.mine_drop_ticks != 0))
                && dat_33706a.mines[i].trigger_mode != -1) {
                if (dat_171b9c != 0
                    && dat_33706a.mines[i].trigger_mode == 0) {
                    if (dat_33706a.mines[i].fuse == 0) {
                        if (dat_171b9c == 4)
                            dat_33706a.mines[i].fuse =
                                sub_128021(2, 150) & ~1;
                        else
                            dat_33706a.mines[i].fuse =
                                dat_171b9c * 50;
                    }
                } else {
                    dat_33706a.mines[i].x = 0;
                    dat_33706a.worms[dat_33706a.found_worm].x -=
                        dat_33706a.worms[dat_33706a.found_worm].speed_x;
                    dat_33706a.worms[dat_33706a.found_worm].y -=
                        dat_33706a.worms[dat_33706a.found_worm].speed_y;
                    sub_12b335((x - 24) * 512, (y - 24) * 512, 45, 50, 5);
                }
            }
            if (dat_33706a.mines[i].fuse != 0) {
                int fuse = dat_33706a.mines[i].fuse;

                if ((fuse & 15) == 0)
                    sub_13b472(30,
                               sub_1183b9(dat_33706a.mines[i].x),
                               128, dat_33706a.current_worm);
                dat_33706a.mines[i].fuse -= 2;
                if (dat_33706a.mines[i].fuse == 0) {
                    dat_33706a.mines[i].x = 0;
                    dat_33706a.worms[dat_33706a.found_worm].x -=
                        dat_33706a.worms[dat_33706a.found_worm].speed_x;
                    dat_33706a.worms[dat_33706a.found_worm].y -=
                        dat_33706a.worms[dat_33706a.found_worm].speed_y;
                    sub_12b335((x - 24) * 512, (y - 24) * 512, 45, 50, 5);
                }
            }
            if (y > 382 || (uint32_t)x > 960) {
                if (y > 382)
                    sub_129e61(x << 9, 128);
                dat_33706a.mines[i].x = 0;
            }
        }
    }
}

/* 0x130914: draws the entries of mines in use, 16 by 7, by spin from
 * sheet 357. */
void sub_130914(void)
{
    int i;

    for (i = 0; i < 24; i++) {
        if (dat_33706a.mines[i].x != 0)
            sub_118076(dat_201db0[357]
                           + dat_33706a.mines[i].spin / 16 * 16,
                       dat_33706a.mines[i].x / 512 - 4,
                       dat_33706a.mines[i].y / 512 - 4, 16, 7);
    }
}

/* 0x130989: the tick of bomblets, where weapon is a weapon's number. Each
 * entry in use moves, and falls up to a speed of 0x2000. One of 67 that is on
 * something solid, or just above it, gets a fuse of 12 in fuse, goes off
 * as it ends, and until then draws its shape into the landscape: every fourth
 * step, and at any step while it moves down faster than 100 or across faster
 * than 0x400. Any other goes off on touching: 54 with a radius of 55; else with
 * 45 and twice the current worm's weapon_damage, if its team's team_bonuses has
 * strong_bomblets set and dat_172228 is 0; else with 24. */
void sub_130989(void)
{
    int i, x, strength, y;

    for (i = 0; i < 10; i++) {
        if (dat_33706a.bomblets[i].x != 0) {
            dat_33706a.settle_ticks = 50;
            dat_33706a.bomblets[i].x +=
                dat_33706a.bomblets[i].speed_x;
            dat_33706a.bomblets[i].y +=
                dat_33706a.bomblets[i].speed_y;
            if (dat_33706a.bomblets[i].speed_y < 0x2000)
                dat_33706a.bomblets[i].speed_y += dat_33706a.gravity;
            if (dat_33706a.bomblets[i].speed_x > 0)
                dat_33706a.bomblets[i].spin += 8;
            else
                dat_33706a.bomblets[i].spin -= 8;
            dat_33706a.bomblets[i].spin &= 0x7f;
            x = dat_33706a.bomblets[i].x / 512;
            y = dat_33706a.bomblets[i].y / 512;
            if (y > 8 && y < 386 && (uint32_t)x < 960) {
                if (dat_33706a.bomblets[i].weapon == 67) {
                    if (dat_33706a.bomblets[i].fuse == 0) {
                        if (SOLID(x, y) || SOLID(x, y + 1))
                            dat_33706a.bomblets[i].fuse = 12;
                    }
                    if (dat_33706a.bomblets[i].fuse != 0) {
                        dat_33706a.bomblets[i].fuse--;
                        if (dat_33706a.bomblets[i].fuse == 0) {
                            dat_33706a.bomblets[i].x = 0;
                            sub_12b335((x - 8) * 512, (y - 28) * 512, 55,
                                       WORM.weapon_damage, 10);
                        } else if ((dat_33706a.bomblets[i].fuse & 3) == 0
                                   || dat_33706a.bomblets[i].speed_y > 100
                                   || abs(dat_33706a.bomblets[i].speed_x)
                                      > 0x400) {
                            sub_12f526(dat_201db0[721] + 272, dat_2addb0,
                                       x, y, 11, 11, 320, 960);
                        }
                    }
                } else if (SOLID(x, y) || SOLID(x, y + 1)) {
                    dat_33706a.bomblets[i].x = 0;
                    if (dat_33706a.bomblets[i].weapon == 54)
                        sub_12b335((x - 8) * 512, (y - 28) * 512, 55,
                                   WORM.weapon_damage, 10);
                    else if (dat_33706a.team_bonuses[dat_33706a.current_worm / 4]
                                 .strong_bomblets != 0 && dat_172228 == 0) {
                        strength = WORM.weapon_damage;
                        sub_12b335((x - 8) * 512, (y - 28) * 512, 45,
                                   strength * 2, 10);
                    } else
                        sub_12b335((x - 8) * 512, (y - 28) * 512, 24,
                                   WORM.weapon_damage, 10);
                }
            }
            if (y > 386 || (uint32_t)x > 960) {
                if (y > 386) {
                    if (dat_33706a.bomblets[i].weapon == 54
                        || dat_33706a.bomblets[i].weapon == 67)
                        sub_129e61(x << 9, 255);
                    else
                        sub_129e61(x << 9, 128);
                }
                dat_33706a.bomblets[i].x = 0;
            }
        }
    }
}

/* 0x130da9: draws the entries of bomblets in use, with spin for the
 * frame: for 54 from sheet 595, 16 by 11; for 67 from sheet 769, 7 by 16,
 * half as fast; for any other from sheet 354, 3 by 3. */
void sub_130da9(void)
{
    int i;

    for (i = 0; i < 10; i++) {
        if (dat_33706a.bomblets[i].x != 0) {
            if (dat_33706a.bomblets[i].weapon == 54)
                sub_118076(dat_201db0[595] + 128
                               + dat_33706a.bomblets[i].spin / 16 * 16,
                           dat_33706a.bomblets[i].x / 512 - 5,
                           dat_33706a.bomblets[i].y / 512 - 4,
                           16, 11);
            else if (dat_33706a.bomblets[i].weapon == 67)
                sub_118076(dat_201db0[769] + 144
                               + dat_33706a.bomblets[i].spin / 32 * 16,
                           dat_33706a.bomblets[i].x / 512 - 3,
                           dat_33706a.bomblets[i].y / 512 - 6,
                           7, 16);
            else
                sub_118076(dat_201db0[354] + 128
                               + dat_33706a.bomblets[i].spin / 16 * 16,
                           dat_33706a.bomblets[i].x / 512 - 5,
                           dat_33706a.bomblets[i].y / 512 - 4,
                           3, 3);
        }
    }
}

/* 0x130edd: puts two entries of death_debris at (x, y), each with a random
 * speed upwards: in the first free one, or entry 0 if none is, one with is_flag
 * 0; then in the next free one, or entry 1, one with is_flag 1 whose
 * picture_offset is 16 times the number of the flag of the worm's team. Each
 * search reads x of the entry it is at before it looks at the end, so with none
 * free it reads one past the 32, the entry of walkers. */
void sub_130edd(int x, int y, int worm)
{
    int i;

    i = 0;
    while (dat_33706a.death_debris[i].x != 0 && i < 32)
        i++;
    if (i >= 32)
        i = 0;
    dat_33706a.death_debris[i].x = x;
    dat_33706a.death_debris[i].is_flag = 0;
    dat_33706a.death_debris[i].y = y;
    dat_33706a.death_debris[i].speed_x = sub_128021(-0x100, 0x100);
    dat_33706a.death_debris[i].speed_y = sub_128021(-0x300, -0x200);
    dat_33706a.death_debris[i].picture_offset = 0;
    while (dat_33706a.death_debris[i].x != 0 && i < 32)
        i++;
    if (i >= 32)
        i = 1;
    dat_33706a.death_debris[i].x = x;
    dat_33706a.death_debris[i].y = y;
    dat_33706a.death_debris[i].is_flag = 1;
    dat_33706a.death_debris[i].speed_x = sub_128021(-0x100, 0x100);
    dat_33706a.death_debris[i].speed_y = sub_128021(-0x200, -0x100);
    dat_33706a.death_debris[i].picture_offset =
        dat_171a50[dat_171d3c[worm / 4]].flag << 4;
}

/* 0x130fef: the tick of death_debris, with cell_mask 0 while it runs, so that
 * the cell map stops nothing, and 0xffff after. Each entry in use falls and
 * bounces (0x12b02a, 0x12c038), with a sound for a fast bounce, and ends off
 * the bottom or the sides. One with is_flag 0 turns its picture with its
 * speed across, showing the first below 64; any other loses that speed. It
 * ends in the end of 0x12df80. */
void sub_130fef(void)
{
    int i, x, y, old_x, old_y, hit_x, hit_y, speed_x, speed_y, turn;

    dat_33706a.cell_mask = 0;
    for (i = 0; i < 32; i++) {
        if (dat_33706a.death_debris[i].x != 0) {
            dat_33706a.death_debris[i].old_x =
                dat_33706a.death_debris[i].x;
            dat_33706a.death_debris[i].old_y =
                dat_33706a.death_debris[i].y;
            dat_33706a.death_debris[i].x +=
                dat_33706a.death_debris[i].speed_x;
            dat_33706a.death_debris[i].y +=
                dat_33706a.death_debris[i].speed_y;
            x = dat_33706a.death_debris[i].x / 512;
            y = dat_33706a.death_debris[i].y / 512;
            dat_33706a.death_debris[i].speed_y += dat_33706a.gravity;
            old_x = dat_33706a.death_debris[i].old_x / 512;
            old_y = dat_33706a.death_debris[i].old_y / 512;
            if (dat_33706a.death_debris[i].is_flag == 0) {
                turn = dat_33706a.death_debris[i].speed_x / 16;
                if (turn == 0) {
                    if (dat_33706a.death_debris[i].speed_x >= 0)
                        turn = 1;
                    else
                        turn = -1;
                }
                dat_33706a.death_debris[i].picture_offset += turn;
                dat_33706a.death_debris[i].picture_offset &= 0x7f;
                if (abs(dat_33706a.death_debris[i].speed_x) < 64)
                    dat_33706a.death_debris[i].picture_offset = 0;
            } else {
                dat_33706a.death_debris[i].speed_x = 0;
            }
            if (sub_12b02a(&x, &y, old_x, old_y, &hit_x, &hit_y)) {
                dat_33706a.death_debris[i].x =
                    (x << 9) | (dat_33706a.death_debris[i].x & 0x1ff);
                dat_33706a.death_debris[i].y =
                    (y << 9) | (dat_33706a.death_debris[i].y & 0x1ff);
                speed_x = dat_33706a.death_debris[i].speed_x;
                speed_y = dat_33706a.death_debris[i].speed_y;
                sub_12c038(x, y, &speed_x, &speed_y, 0);
                dat_33706a.death_debris[i].speed_x = speed_x;
                dat_33706a.death_debris[i].speed_y = speed_y;
                if (speed_x == 0 && dat_33706a.death_debris[i].is_flag == 0)
                    dat_33706a.death_debris[i].picture_offset = 0;
                if (abs(speed_y) > 0x100 || abs(speed_x) > 0x100)
                    sub_13b472(30, sub_1183b9(x << 9), 255,
                               dat_33706a.current_worm);
            }
            if (y > 382 || (uint32_t)x > 960) {
                if (y > 382)
                    sub_129e61(x << 9, 128);
                dat_33706a.death_debris[i].x = 0;
            }
        }
    }
    dat_33706a.cell_mask = 0xffff;
}

/* 0x131253: draws the entries of death_debris in use: one with is_flag 0 from
 * sheet 359, 2 by 2; any other, the flag that picture_offset gives, 10 by
 * 11. */
void sub_131253(void)
{
    int i;

    for (i = 0; i < 32; i++) {
        if (dat_33706a.death_debris[i].x != 0) {
            if (dat_33706a.death_debris[i].is_flag == 0)
                sub_118076(dat_201db0[359] + 128
                               + dat_33706a.death_debris[i].picture_offset / 16 * 16,
                           dat_33706a.death_debris[i].x / 512 - 1,
                           dat_33706a.death_debris[i].y / 512 - 1, 2, 2);
            else
                sub_118076(dat_1ffd30 + dat_33706a.death_debris[i].picture_offset,
                           dat_33706a.death_debris[i].x / 512 - 5,
                           dat_33706a.death_debris[i].y / 512 - 8,
                           10, 11);
        }
    }
}

/* 0x13131b: with dat_171b84 set, returns 1 for an (x, y) over 200 pixels from
 * the current worm. Otherwise sets cell_mask to 0xffff and goes through the
 * width by height picture from the byte picture of sheet 736 on, put at
 * (x, y): 1 if a pixel of it that is not 128 lies, below line 0 and within the
 * 960 columns, on a landscape pixel that is not 128 or on a cell with any bit,
 * else 0. */
int sub_13131b(int width, int height, int picture, int x, int y)
{
    int row, column, count;

    count = 0;
    if (dat_171b84 != 0) {
        int dx, dy;

        dx = WORM.x / 512 - x;
        dy = WORM.y / 512 - y;
        dx *= dx;
        dx += dy * dy;
        if (dx > 200 * 200)
            return 1;
    }
    dat_33706a.cell_mask = 0xffff;
    for (row = 0; row < height; row++) {
        for (column = 0; column < width; column++) {
            if (dat_201db0[736][picture + column] != 128
                && SOLID(x + column, y)) {
                count++;
                column = width;
                row = height;
            }
        }
        picture += 320;
        y++;
    }
    return count;
}

/* 0x13148f: 0x12808b into a 960 wide destination from a 320 wide source, the
 * part at (x, y) cut to 960 by 400, with 40 and 0 for its last two arguments.
 * A part wholly off to one side or above or below is left out. */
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

/* 40 bytes; 4 at 0x17225c: the pieces. The picture is in the sheets from 736
 * on. The offsets, in pixels, are added to the pointer's place. */
typedef struct {
    int32_t src_x, src_y;
    int32_t width, height;
    int32_t second_x, second_y;         /* of the second of two from the first */
    int32_t one_x, one_y;               /* of one alone */
    int32_t first_x, first_y;           /* of the first of two */
} piece_t;
STATIC_ASSERT(piece_t_size, sizeof(piece_t) == 0x28);
extern piece_t dat_17225c[4];
/* 0x172300: set while the key at 0x342c11 is down and 0x13182d acts on it;
 * keeps the sound of a refusal from being repeated. */
extern int32_t dat_172300;
/* 0x172304: set while dat_3354e0 stays as it was when it turned the piece. */
extern int32_t dat_172304;
/* 0x35b5d0: what lay under each of crates, 13 by 12. */
extern uint8_t dat_35b5d0[5][12][13];

/* 0x131533: if piece n would touch nothing (0x13131b) at one_x, one_y from
 * (x, y), puts it into the landscape, at (pointer_qx, pointer_qy) over 4
 * without that offset; else makes a sound twice, unless dat_172300 is set. */
void sub_131533(int n, int picture, int x, int y)
{
    int place_x, place_y;

    x += dat_17225c[n].one_x;
    y += dat_17225c[n].one_y;
    if (!sub_13131b(dat_17225c[n].width, dat_17225c[n].height, picture, x, y)) {
        sub_13b472(53, sub_1183b9(x << 9), 255,
                   dat_33706a.current_worm);
        dat_33706a.turn_clock_stopped = 1;
        dat_33706a.choosing_point = 0;
        dat_33706a.turn_actions_left = 0;
        dat_33706a.settle_ticks = 50;
        dat_33706a.reset_weapon = 1;
        dat_33706a.placing_girder = 0;
        place_x = dat_33706a.pointer_qx / 4;
        place_y = dat_33706a.pointer_qy / 4;
        sub_12808b(dat_201db0[736], dat_17225c[n].src_x, dat_17225c[n].src_y,
                   dat_17225c[n].width, dat_17225c[n].height, dat_2addb0,
                   place_x, place_y, 320, 960, 400, 0);
        sub_119661();
    } else if (dat_172300 == 0) {
        sub_13b472(30, sub_118357(dat_33706a.current_worm), 255,
                   dat_33706a.current_worm);
        sub_13b472(30, sub_118357(dat_33706a.current_worm), 255,
                   dat_33706a.current_worm);
    }
}

/* 0x131677: the same for two of piece n, the first at first_x, first_y from
 * (x, y) and the second at second_x, second_y from the first; both must touch
 * nothing. They are put, by 0x13148f, at those offsets from (pointer_qx,
 * pointer_qy) over 4. */
void sub_131677(int n, int picture, int x, int y)
{
    int touching;

    x += dat_17225c[n].first_x;
    y += dat_17225c[n].first_y;
    touching = sub_13131b(dat_17225c[n].width, dat_17225c[n].height, picture,
                          x, y);
    x += dat_17225c[n].second_x;
    y += dat_17225c[n].second_y;
    if (!(sub_13131b(dat_17225c[n].width, dat_17225c[n].height, picture, x, y)
          + touching)) {
        sub_13b472(53, sub_1183b9(x << 9), 255, dat_33706a.current_worm);
        dat_33706a.turn_clock_stopped = 1;
        dat_33706a.choosing_point = 0;
        dat_33706a.turn_actions_left = 0;
        dat_33706a.settle_ticks = 50;
        dat_33706a.reset_weapon = 1;
        dat_33706a.placing_girder = 0;
        x = dat_33706a.pointer_qx / 4;
        y = dat_33706a.pointer_qy / 4;
        x += dat_17225c[n].first_x;
        y += dat_17225c[n].first_y;
        sub_13148f(dat_201db0[736], dat_17225c[n].src_x, dat_17225c[n].src_y,
                   dat_17225c[n].width, dat_17225c[n].height, dat_2addb0,
                   x, y);
        x += dat_17225c[n].second_x;
        y += dat_17225c[n].second_y;
        sub_13148f(dat_201db0[736], dat_17225c[n].src_x, dat_17225c[n].src_y,
                   dat_17225c[n].width, dat_17225c[n].height, dat_2addb0,
                   x, y);
        sub_119661();
    } else if (dat_172300 == 0) {
        sub_13b472(30, sub_118357(dat_33706a.current_worm), 255,
                   dat_33706a.current_worm);
        sub_13b472(30, sub_118357(dat_33706a.current_worm), 255,
                   dat_33706a.current_worm);
    }
}

/* 0x13182d: the tick while placing_girder is set and the current team has of
 * weapon stock_index. With dat_3354e0 other than 0 and than dat_3354e8,
 * girder_shape goes to the next of 8, once until dat_3354e0 has been 0 again:
 * the low 2 bits are the piece, and from 4 on two of it are placed. While the
 * key at 0x342c11 is down it tries to place them. */
void sub_13182d(void)
{
    int n, picture, x, y;

    if (dat_33706a.placing_girder != 0
        && dat_33706a.stock[dat_33706a.current_team * 22
                                 + dat_33706a.stock_index] != 0) {
        if (dat_3354e0 != 0 && dat_3354e0 != dat_3354e8 && dat_172304 == 0) {
            dat_33706a.girder_shape = (dat_33706a.girder_shape + 1) % 8;
            dat_172304 = 1;
        }
        if (dat_3354e0 == 0)
            dat_172304 = 0;
        n = dat_33706a.girder_shape % 4;
        picture = dat_17225c[n].src_y * 320 + dat_17225c[n].src_x;
        x = dat_33706a.pointer_qx / 4;
        y = dat_33706a.pointer_qy / 4;
        if (dat_342bd8[57] != 0) {
            if (dat_33706a.girder_shape < 4)
                sub_131533(n, picture, x, y);
            else
                sub_131677(n, picture, x, y);
            dat_172300 = 1;
        } else {
            dat_172300 = 0;
        }
    }
}

/* 0x131958: under the conditions of 0x13182d, draws the piece, or the two of
 * them, at its offsets from (pointer_qx, pointer_qy) over 4. */
void sub_131958(void)
{
    int n, x, y;

    n = dat_33706a.girder_shape % 4;
    if (dat_33706a.placing_girder != 0
        && dat_33706a.stock[dat_33706a.current_team * 22
                                 + dat_33706a.stock_index] != 0) {
        x = dat_33706a.pointer_qx / 4;
        y = dat_33706a.pointer_qy / 4;
        if (dat_33706a.girder_shape >= 4) {
            x += dat_17225c[n].first_x;
            y += dat_17225c[n].first_y;
        } else {
            x += dat_17225c[n].one_x;
            y += dat_17225c[n].one_y;
        }
        sub_118076(dat_201db0[736 + dat_17225c[n].src_y] + dat_17225c[n].src_x,
                   x, y, dat_17225c[n].width, dat_17225c[n].height);
        if (dat_33706a.girder_shape >= 4)
            sub_118076(dat_201db0[736 + dat_17225c[n].src_y]
                           + dat_17225c[n].src_x,
                       x + dat_17225c[n].second_x,
                       y + dat_17225c[n].second_y,
                       dat_17225c[n].width, dat_17225c[n].height);
    }
}

/* 0x131aa2: saves the 13 by 12 of the landscape at under_offset of entry n of
 * crates. */
void sub_131aa2(int n)
{
    int row, column;
    const uint8_t *from;
    uint8_t *to;

    from = dat_2addb0 + dat_33706a.crates[n].under_offset;
    to = dat_35b5d0[n][0];
    for (row = 0; row < 12; row++) {
        for (column = 0; column < 13; column++)
            to[column] = from[column];
        from += 960;
        to += 13;
    }
}

/* 0x131b10: puts them back, and, with dat_16dd6f set, draws them there by
 * 0x12a65c as well, before the copy. */
void sub_131b10(int n)
{
    uint8_t *to;
    const uint8_t *from;
    int row, column;

    to = dat_2addb0 + dat_33706a.crates[n].under_offset;
    from = dat_35b5d0[n][0];
    if (dat_16dd6f != 0)
        sub_12a65c(from, to, 13, 12, 13, 960);
    for (row = 0; row < 12; row++) {
        for (column = 0; column < 13; column++)
            to[column] = from[column];
        to += 960;
        from += 13;
    }
}

/* 0x131b8c: whether one of the 24 of mines is within 23 pixels of (x, y)
 * both ways. Neither whether an entry is in use is looked at. */
int sub_131b8c(int x, int y)
{
    int i, found;

    found = 0;
    for (i = 0; i < 24; i++)
        if (abs(dat_33706a.mines[i].x / 512 - x) < 24
            && abs(dat_33706a.mines[i].y / 512 - y) < 24)
            found = 1;
    return found;
}

/* 0x131bed: the same for the 5 of crates. */
int sub_131bed(int x, int y)
{
    int i, found;

    found = 0;
    for (i = 0; i < 5; i++)
        if (abs(dat_33706a.crates[i].x / 512 - x) < 24
            && abs(dat_33706a.crates[i].y / 512 - y) < 24)
            found = 1;
    return found;
}

/* The names and the contents of a drop's 24 places, in four pairs, of which
 * dat_171b94, dat_1727f8 and dat_1727fc choose one (0x131f32); dat_1723e4 is
 * in worms.h. */
extern char *dat_172384[24], *dat_172444[24], *dat_172504[24],
    *dat_1725c4[24];
extern int32_t dat_1724a4[24], dat_172564[24], dat_172624[24];
/* The times between drops by dat_172308, one table for each setting of
 * dat_171b74 from 1 to 3. Each table lies 10 entries ahead of the next, and
 * dat_172308 goes on to 40: from 10 on the original reads past its table. */
extern int32_t dat_17230c[], dat_172334[], dat_17235c[];
/* The place in the landscape of the last drop, in pixels, which the view
 * follows by 0x12ae82 while it falls. */
extern int32_t dat_172684, dat_172688;
/* The message of a drop. */
extern char dat_164c34[];

/* 0x131c49: once time has come to dat_35b8fc, with dat_171b74 set: looks in
 * up to 16 columns for a place where there is something solid below with none
 * of a worm (0x128fcb), mines or crates near, and, if one of the
 * first 3 of crates is free (5 with dat_171b74 3), drops one of a random
 * kind there from 128 higher, no higher than line 8, or from line 8 with
 * zoom other than 0x10000. Sets the time of the next drop either way.
 * With all of those in use the search reads one entry further, which with 5
 * is past the array, in stock. */
void sub_131c49(int time)
{
    int found, tries, x, y, i, count, spread;
    int32_t *times;

    found = 0;
    if (dat_171b74 != 0 && time >= dat_35b8fc) {
        dat_33706a.shotgun_shots = 0;
        for (tries = 0; tries < 16 && !found; tries++) {
            x = sub_128021(0x40, 0x380);
            /* Redundant: it decides count's register. */
            found = 0;
            for (y = 0; y < 366 && !found; y++)
                found = SOLID(x, y);
            if (found && (sub_128fcb(x << 9, y << 9) || sub_131b8c(x, y)
                          || sub_131bed(x, y)))
                found = 0;
        }
        if (tries >= 16)
            found = 0;
        if (found) {
            i = 0;
            if (dat_171b74 == 3)
                count = 5;
            else
                count = 3;
            while (dat_33706a.crates[i].x != 0 && i++ < count)
                ;
            if (i < count) {
                dat_172688 = y;
                y -= 128;
                dat_172684 = x;
                if (y < 8)
                    y = 8;
                if (dat_33706a.zoom != 0x10000)
                    y = 8;
                dat_33706a.crates[i].x = x << 9;
                dat_33706a.crates[i].y = y << 9;
                dat_33706a.crates[i].settle_count = 0;
                dat_33706a.crates[i].speed_x = 0;
                dat_33706a.crates[i].speed_y = 0x155;
                dat_33706a.crates[i].content = sub_128021(0, 23);
                dat_33706a.crates[i].under_offset = 0;
                dat_33706a.crates[i].drop_delay = 100;
                dat_33706a.crates[i].parachute_ticks = 175;
                sub_11a326(dat_164c34);
                dat_33706a.settle_ticks = 50;
                dat_33706a.arrow_wait = 500;
                dat_33706a.turn_actions_left = 0;
                dat_172250 = 0;
                dat_33706a.turn_clock_stopped = 1;
                sub_13b472(66, sub_1183b9(0x3c000), 128, sub_118a3e());
                sub_12ae82(dat_172684, dat_172688, 0x78000, 0);
            }
        }
        if (dat_171b74 == 1) {
            times = dat_17230c;
            spread = 5;
        } else if (dat_171b74 == 2) {
            times = dat_172334;
            spread = 5;
        } else {
            times = dat_17235c;
            spread = 3;
        }
        dat_35b8fc = sub_128021(1, spread) + times[dat_172308];
        if (dat_172308 < 40)
            dat_172308++;
    }
}

/* 0x131f07: 0x131b10 for each of crates in use and drawn into the
 * landscape. */
void sub_131f07(void)
{
    int i;

    for (i = 0; i < 5; i++)
        if (dat_33706a.crates[i].x != 0
            && dat_33706a.crates[i].under_offset != 0)
            sub_131b10(i);
}

/* 0x131f32: the tick of crates. Each in use waits, falls, and bounces off
 * what it hits until slow, when it is drawn into the landscape. A worm that
 * 0x12d987 finds at it once it lies still, or that 0x12da8b finds, collects
 * it, unless its thrown is set: kind 0 blows up; 30 and 31 add 25 and 50 to
 * the worm's energy; 32 to 34 set strong_shell to strong_walker of the team's
 * team_bonuses, 34 then giving a weapon 19 as well; any other is one more of
 * that weapon for the team. The first time for the current worm's team,
 * weapons 18 to 20 call 0x1144c0, 0x11451c or 0x114578, 18 then setting the
 * count to -1. dat_172254 is set meanwhile. It ends in 0x12ca71's code. */
void sub_131f32(void)
{
    int x, y, old_x, old_y, hit_x, hit_y, i;
    int kind, weapon, first, power;
    char **names;
    const int32_t *holds;

    dat_172254 = 1;
    for (i = 0; i < 5; i++) {
        if (dat_33706a.crates[i].x != 0) {
            old_x = dat_33706a.crates[i].x / 512;
            old_y = dat_33706a.crates[i].y / 512;
            if (dat_33706a.crates[i].drop_delay != 0) {
                dat_33706a.crates[i].drop_delay--;
            } else {
                dat_33706a.crates[i].x +=
                    dat_33706a.crates[i].speed_x;
                dat_33706a.crates[i].y +=
                    dat_33706a.crates[i].speed_y;
            }
            if (dat_33706a.crates[i].parachute_ticks != 0)
                dat_33706a.crates[i].parachute_ticks--;
            else if (dat_33706a.crates[i].speed_y != 0)
                dat_33706a.crates[i].speed_y += dat_33706a.gravity;
            x = dat_33706a.crates[i].x / 512;
            y = dat_33706a.crates[i].y / 512;
            if (dat_33706a.crates[i].speed_y != 0) {
                dat_33706a.turn_ticks_left = dat_33706a.turn_ticks;
                sub_12ae82(dat_172684, dat_172688, 0x78000, 0);
                dat_33706a.self_move_weapon_used = 1;
            }
            if (dat_171b94 != 0) {
                if (dat_1727f8 == 0 && dat_1727fc == 0) {
                    names = dat_1725c4;
                    holds = dat_172624;
                } else {
                    names = dat_172444;
                    holds = dat_1724a4;
                }
            } else {
                if (dat_1727f8 == 0 && dat_1727fc == 0) {
                    names = dat_172504;
                    holds = dat_172564;
                } else {
                    names = dat_172384;
                    holds = dat_1723e4;
                }
            }
            kind = holds[dat_33706a.crates[i].content];
            if (sub_12b02a(&x, &y, old_x, old_y, &hit_x, &hit_y)) {
                dat_33706a.crates[i].x = x << 9;
                dat_33706a.crates[i].y = y << 9;
                dat_33706a.crates[i].speed_y =
                    -dat_33706a.crates[i].speed_y / 4;
                if (abs(dat_33706a.crates[i].speed_y) < 0x100) {
                    dat_33706a.crates[i].speed_y = 0;
                    dat_33706a.crates[i].settle_count = 4;
                    dat_33706a.self_move_weapon_used = 0;
                    dat_33706a.crates[i].under_offset =
                        (y - 11) * 960 + (x - 6);
                    sub_131aa2(i);
                    if (kind == 30 || kind == 31)
                        sub_128183(dat_201db0[0], 240, 78, 13, 12,
                                   dat_2addb0, x - 6, y - 11, 320, 960, 400);
                    else
                        sub_128183(dat_201db0[0], 304, 30, 13, 12,
                                   dat_2addb0, x - 6, y - 11, 320, 960, 400);
                }
            }
            if ((sub_12d987(x << 9, (y - 6) << 9, 0x2000, 0x1c00)
                 && dat_33706a.teleport_in_ticks == 0
                 && dat_33706a.crates[i].speed_y == 0)
                || sub_12da8b(x << 9, (y - 6) << 9, 0x2000, 0x1c00)) {
                if (dat_33706a.worms[dat_33706a.found_worm].thrown
                    == 0) {
                    weapon = dat_33706a.found_worm / 4 * 22 + kind;
                    if (kind == 0) {
                        if (dat_171b94 == 1)
                            power = 5;
                        else if (dat_171b94 == 2)
                            power = 15;
                        else
                            power = 25;
                        sub_12b335(dat_33706a.crates[i].x - 0x3000,
                                   dat_33706a.crates[i].y - 0x3000,
                                   45, power, 0);
                    } else {
                        if (kind == 30) {
                            dat_33706a.worms[dat_33706a.found_worm]
                                .energy += 25;
                            sub_11138d(dat_33706a.found_worm);
                        } else if (kind == 31) {
                            dat_33706a.worms[dat_33706a.found_worm]
                                .energy += 50;
                            sub_11138d(dat_33706a.found_worm);
                        } else if (kind == 32) {
                            dat_33706a.team_bonuses[dat_33706a.found_worm / 4]
                                .strong_shell = 1;
                        } else if (kind == 33) {
                            dat_33706a.team_bonuses[dat_33706a.found_worm / 4]
                                .strong_bomblets = 1;
                        } else {
                            if (kind == 34) {
                                dat_33706a.team_bonuses[dat_33706a.found_worm
                                                      / 4].strong_walker = 1;
                                weapon = dat_33706a.found_worm / 4 * 22 + 19;
                                kind = 19;
                            }
                            if (dat_33706a.stock[weapon] >= 0)
                                dat_33706a.stock[weapon]++;
                            if (kind == 18
                                && dat_33706a.worms[
                                       dat_33706a.current_worm].alt_weapon_5 == 0) {
                                first = dat_33706a.current_worm & ~3;
                                dat_33706a.worms[first].alt_weapon_5 = 1;
                                dat_33706a.worms[first + 1].alt_weapon_5 = 1;
                                dat_33706a.worms[first + 2].alt_weapon_5 = 1;
                                dat_33706a.worms[first + 3].alt_weapon_5 = 1;
                                sub_1144c0();
                                dat_33706a.stock[weapon] = -1;
                            } else if (kind == 20
                                && dat_33706a.worms[
                                       dat_33706a.current_worm].alt_weapon_3 == 0) {
                                first = dat_33706a.current_worm & ~3;
                                dat_33706a.worms[first].alt_weapon_3 = 1;
                                dat_33706a.worms[first + 1].alt_weapon_3 = 1;
                                dat_33706a.worms[first + 2].alt_weapon_3 = 1;
                                dat_33706a.worms[first + 3].alt_weapon_3 = 1;
                                sub_11451c();
                            } else if (kind == 19
                                && dat_33706a.worms[
                                       dat_33706a.current_worm].alt_weapon_9 == 0) {
                                first = dat_33706a.current_worm & ~3;
                                dat_33706a.worms[first].alt_weapon_9 = 1;
                                dat_33706a.worms[first + 1].alt_weapon_9 = 1;
                                dat_33706a.worms[first + 2].alt_weapon_9 = 1;
                                dat_33706a.worms[first + 3].alt_weapon_9 = 1;
                                sub_114578();
                            }
                        }
                        sub_13b472(68,
                                   sub_1183b9(dat_33706a.crates[i]
                                                  .x / 512),
                                   255, dat_33706a.current_worm);
                    }
                    if (dat_33706a.crates[i].under_offset != 0)
                        sub_131b10(i);
                    sub_11a30c(names[dat_33706a.crates[i].content],
                               0, 50);
                    dat_16dda7 = 75;
                    dat_33706a.crates[i].x = 0;
                }
            }
            if (dat_33706a.crates[i].settle_count != 0
                && dat_33706a.crates[i].settle_count < 0x100) {
                dat_33706a.crates[i].settle_count += 4;
                if (dat_33706a.crates[i].settle_count == 0x100)
                    dat_33706a.settle_ticks = 0;
            }
        }
    }
    dat_172254 = 0;
}

/* 0x132537: draws crates: one waiting to move not at all, one with
 * parachute_ticks set as the 23 lines falling, any other still moving as the 12
 * lines below them; one at rest is part of the landscape. The picture is one
 * for kinds 30 and 31 and another for the rest, by the tables that dat_171b94
 * chooses, not 0x131f32's choice of four. */
void sub_132537(void)
{
    int i;
    const int32_t *holds;
    const uint8_t *picture;

    if (dat_171b94 != 0)
        holds = dat_1724a4;
    else
        holds = dat_1723e4;
    for (i = 0; i < 5; i++) {
        if (dat_33706a.crates[i].x != 0) {
            if (holds[dat_33706a.crates[i].content] == 30
                || holds[dat_33706a.crates[i].content] == 31)
                picture = dat_201db0[67] + 240;
            else
                picture = dat_201db0[19] + 304;
            if (dat_33706a.crates[i].parachute_ticks != 0) {
                if (dat_33706a.crates[i].drop_delay == 0)
                    sub_118076(picture,
                               dat_33706a.crates[i].x / 512 - 6,
                               dat_33706a.crates[i].y / 512 - 22,
                               13, 23);
            } else if (dat_33706a.crates[i].speed_y != 0) {
                sub_118076(picture + 11 * 320,
                           dat_33706a.crates[i].x / 512 - 6,
                           dat_33706a.crates[i].y / 512 - 11,
                           13, 12);
            }
        }
    }
}

/* 0x13262c: whether any of five points of the landscape on a diagonal is
 * solid, from 2 left of and 5 above (pointer_qx, pointer_qy) over 4 down to
 * the right. No call of it and no pointer to it was found, and the code map
 * does not list it. */
int sub_13262c(void)
{
    int i, x, y, found, px, py;

    found = 0;
    x = dat_33706a.pointer_qx / 4 - 2;
    y = dat_33706a.pointer_qy / 4 - 5;
    for (i = 0; i < 5 && !found; i++) {
        py = y + i;
        px = x + i;
        found = SOLID(px, py);
    }
    return found;
}

/* 0x1326e5: the step from (x, y) towards (to_x, to_y), all in 1/512 pixel:
 * 512 along the axis with more pixels to go, y if they are equal, and along
 * the other the share of it. */
void sub_1326e5(int x, int y, int to_x, int to_y, int *step_x, int *step_y)
{
    int dx, dy;

    dx = (to_x - x) / 512;
    dy = (to_y - y) / 512;
    if (abs(dx) > abs(dy)) {
        if (x < to_x)
            *step_x = 0x200;
        else
            *step_x = -0x200;
        if (dx == 0)
            dx = 1;
        *step_y = (dy << 9) / abs(dx);
    } else {
        if (y < to_y)
            *step_y = 0x200;
        else
            *step_y = -0x200;
        if (dy == 0)
            dy = 1;
        *step_x = (dx << 9) / abs(dy);
    }
}

/* 0x1327ba: makes the line from (line_x, line_y) to what line_end_x
 * and line_end_y give: rope_state goes to 2. A line under 4 pixels long is
 * let go at once, from the worm's own place. Then, if dat_172210 is 0x17fe00,
 * 32 is taken from dat_17221c. */
void sub_1327ba(void)
{
    int dx, dy, entry;

    dat_17221c = 0;
    dat_33706a.rope_state = 2;
    dat_33706a.line_anchor_x = dat_33706a.line_end_x;
    dat_33706a.line_anchor_y = dat_33706a.line_end_y;
    sub_1326e5(dat_33706a.line_x, dat_33706a.line_y,
               dat_33706a.line_anchor_x, dat_33706a.line_anchor_y,
               &dat_33706a.line_step_x, &dat_33706a.line_step_y);
    dat_33706a.line_prev_x = dat_33706a.line_x;
    dat_33706a.line_prev_y = dat_33706a.line_y;
    dx = (dat_33706a.line_anchor_x - dat_33706a.line_x) / 512;
    dy = (dat_33706a.line_anchor_y - dat_33706a.line_y) / 512;
    dat_33706a.line_length = sqrt(dx * dx + dy * dy);
    if (dat_33706a.line_length == 0)
        dat_33706a.line_length = 1;
    entry = (dy << 11) / dat_33706a.line_length + 0x800;
    dat_172210 = dat_169caf[entry];
    if (dx < 0)
        dat_172210 = 0x1000 - dat_172210;
    else
        dat_172210 += 0x800;
    dat_172210 <<= 9;
    dat_35b8f4 = dat_172210;
    dat_33706a.line_length <<= 9;
    dat_172214 = 25;
    dat_17268c = 0;
    dat_172690 = 0;
    if (dat_33706a.line_length < 0x800) {
        dat_33706a.line_x = WORM.x;
        dat_33706a.line_y = WORM.y;
        dat_33706a.line_prev_x = dat_33706a.line_x;
        dat_33706a.line_prev_y = dat_33706a.line_y;
        sub_132993();
    }
    if (dat_172210 == 0x17fe00)
        dat_17221c -= 0x20;
}

/* 0x13295e: forgets the line, rope_state and bungee_state. */
void sub_13295e(void)
{
    dat_33706a.line_x = 0;
    dat_33706a.line_y = 0;
    dat_33706a.line_end_x = 0;
    dat_33706a.line_end_y = 0;
    dat_33706a.line_anchor_x = 0;
    dat_33706a.line_anchor_y = 0;
    dat_33706a.rope_state = 0;
    dat_33706a.bungee_state = 0;
}

/* 0x132993: lets go: the current worm gets 17/16 of the last step of
 * (line_x, line_y) from (line_prev_x, line_prev_y) for its speed, is
 * moved 2 pixels down if that point is not solid, has facing set to 1 or -1
 * by the sign of its speed across, and thrown set. A sound if dat_17221c
 * was over 0x2000 either way. The line is forgotten, 0x11a93d sets rope_state
 * again, and the key at 0x342c11 is let go. */
void sub_132993(void)
{
    int x, y;

    x = WORM.x / 512;
    y = WORM.y / 512;
    dat_33706a.rope_state = 0;
    WORM.speed_x = (dat_33706a.line_x - dat_33706a.line_prev_x) * 272
                    / 256;
    WORM.speed_y = (dat_33706a.line_y - dat_33706a.line_prev_y) * 272
                    / 256;
    if (!SOLID(x, y + 2))
        WORM.y += 0x400;
    if (WORM.speed_x > 0)
        WORM.facing = 1;
    else
        WORM.facing = -1;
    WORM.thrown = 1;
    WORM.picture_dx = 0;
    WORM.picture_dy = 0;
    if (abs(dat_17221c) > 0x2000)
        sub_13b472(63, sub_118357(dat_33706a.current_worm), 255,
                   dat_33706a.current_worm);
    dat_33706a.line_x = 0;
    dat_33706a.line_y = 0;
    dat_33706a.line_end_x = 0;
    dat_33706a.line_end_y = 0;
    dat_33706a.line_anchor_x = 0;
    dat_33706a.line_anchor_y = 0;
    dat_33706a.released_from_line = 1;
    dat_33706a.kamikaze_flying = 0;
    dat_33706a.turn_clock_stopped = 0;
    sub_11a93d();
    if (dat_172218 != 0)
        sub_12b4d2();
    dat_172218 = 0;
    dat_342bd8[57] = 0;
}

/* 0x132ba8: the arrows while swinging, with cell_mask 0. Either arrow
 * across, with dat_172690 0, changes dat_17221c away from 0, downwards if it
 * is 0: by 0x1000 if it is under 0x200 and (line_x, line_y) is solid,
 * else by 32. Then, with dat_16dd73 0, it is cut to 232/256 if the angle,
 * taken in 21 bits, is between 0x100000 and 0x180000 and it is above 0, or
 * above 0x180000 and it is below 0. The test of the angle below 0, which the
 * mask rules out, is the original's. The arrows up and down shorten and
 * lengthen the line, from 4 to 150 pixels. */
void sub_132ba8(void)
{
    int angle, way;

    dat_33706a.cell_mask = 0;
    if ((dat_342bd8[77] != 0 || dat_342bd8[75] != 0) && dat_172690 == 0) {
        if (dat_17221c > 0)
            way = 1;
        else
            way = -1;
        if (abs(dat_17221c) < 0x200
            && SOLID(dat_33706a.line_x / 512,
                     dat_33706a.line_y / 512))
            dat_17221c += way << 12;
        else
            dat_17221c += way << 5;
        if (dat_16dd73 == 0) {
            angle = dat_172210 & 0x1fffff;
            if (angle > 0x100000 && angle < 0x180000 && dat_17221c > 0)
                dat_17221c = dat_17221c * 232 / 256;
            if (angle < 0 || (angle > 0x180000 && dat_17221c < 0))
                dat_17221c = dat_17221c * 232 / 256;
        }
    }
    if (dat_342bd8[72] != 0) {
        dat_33706a.line_length -= 0x400;
        if (dat_33706a.line_length < 0x800)
            dat_33706a.line_length = 0x800;
    }
    if (dat_342bd8[80] != 0) {
        dat_33706a.line_length += 0x400;
        if (dat_33706a.line_length > 0x12c00)
            dat_33706a.line_length = 0x12c00;
    }
}

/* 0x132db2: forgets the line altogether, calls 0x11849f for the current worm
 * and clears turn_actions_left. */
void sub_132db2(void)
{
    dat_33706a.line_x = 0;
    dat_33706a.line_y = 0;
    dat_33706a.line_end_x = 0;
    dat_33706a.line_end_y = 0;
    dat_33706a.line_anchor_x = 0;
    dat_33706a.line_anchor_y = 0;
    dat_33706a.kamikaze_flying = 0;
    dat_33706a.turn_clock_stopped = 0;
    dat_172218 = 0;
    dat_33706a.rope_state = 0;
    dat_33706a.bungee_state = 0;
    sub_11849f(dat_33706a.current_worm);
    dat_33706a.turn_actions_left = 0;
}

/* 0x132e09: whether the landscape is solid at (line_x, line_y), 4
 * above it, 4 above and 3 to the left, or 4 above and 4 to the right. */
int sub_132e09(void)
{
    int x, y;

    x = dat_33706a.line_x / 512;
    y = dat_33706a.line_y / 512;
    if (SOLID(x, y) || SOLID(x, y - 4) || SOLID(x - 3, y - 4)
        || SOLID(x + 4, y - 4))
        return 1;
    return 0;
}

/* 0x133007: a tick of the line. With rope_state 2 the worm swings: the arrows
 * act once dat_172214 is 0; the line is let go if there is nothing solid from
 * 1 above to 1 below (line_end_x, line_end_y), or, with the key at 0x342c11,
 * at (line_x, line_y). Otherwise the worm goes to line_length from
 * there at the angle dat_172210; if 0x132e09 finds it in the landscape, the
 * angle goes back and dat_17221c turns round, at half speed without an arrow
 * across. Then gravity, from gravity, and the speed move the angle, a
 * shorter line faster; a fast swing passing a quarter turn either way makes a
 * sound; the speed is damped; and the worm's picture follows the angle.
 * Whatever rope_state, a worm that has left the landscape gives the line up.
 * t is the angle a quarter turn on, then the line's length in steps, then the
 * new angle, then the picture's frame; u the old angle, then the speed; angle
 * the angle, then its step. Its exits jump to 0x12a0c2's `add esp, 0xc`, as
 * the original's, at another distance. */
void sub_133007(void)
{
    int angle, length, x, t, dy, y, lim, u;

    if (dat_172224 != 0)
        dat_172224--;
    if (dat_33706a.rope_state == 0)
        return;
    length = dat_33706a.line_length;
    if (dat_172214 == 0)
        sub_132ba8();
    t = (dat_172210 / 512 & 0xfff) + 0x400;
    t &= 0xfff;
    angle = dat_172210 / 512 & 0xfff;
    if (dat_33706a.rope_state == 2) {
        if (dat_172690 != 0)
            dat_172690--;
        dat_33706a.turn_clock_stopped = 1;
        if (dat_172214 != 0 && --dat_172214 == 0)
            sub_1197ab();
        x = dat_33706a.line_end_x / 512;
        y = dat_33706a.line_end_y / 512;
        if ((dat_342bd8[57] != 0
             && !SOLID(dat_33706a.line_x / 512,
                       dat_33706a.line_y / 512)
             && dat_172214 == 0)
            || (!SOLID(x, y - 1) && !SOLID(x, y) && !SOLID(x, y + 1)
                && dat_172214 == 0)) {
            sub_132993();
        } else {
            dat_172218 = 1;
            dat_33706a.line_prev_x = dat_33706a.line_x;
            dat_33706a.line_prev_y = dat_33706a.line_y;
            dat_33706a.line_x = dat_33706a.line_end_x
                + (dat_165caf[t] << 9) / 65536
                * (dat_33706a.line_length / 512);
            dy = (dat_165caf[angle] << 9) / 65536
                * (dat_33706a.line_length / 512);
            dat_33706a.line_y = dat_33706a.line_end_y + dy;
            WORM.speed_x = 1;
            WORM.speed_y = 1;
            WORM.x = dat_33706a.line_x;
            WORM.y = dat_33706a.line_y;
            WORM.draw_x = dat_33706a.line_x;
            WORM.draw_y = dat_33706a.line_y;
            dat_33706a.kamikaze_flying = 1;
            dat_33706a.cell_mask = 0;
            if (sub_132e09()) {
                dat_172210 = dat_35b8f4;
                if (dat_342bd8[75] != 0 || dat_342bd8[77] != 0)
                    dat_17221c = -dat_17221c;
                else
                    dat_17221c = -dat_17221c / 2;
                dat_33706a.line_length = length;
                dat_172690 = 1;
                if (dat_342bd8[57] != 0)
                    sub_132993();
            }
            dat_33706a.cell_mask = 0xffff;
            dat_17221c += (dat_165caf[t] << 9) * dat_33706a.gravity
                          / 65536 / 128;
            dat_35b8f4 = dat_172210;
            t = dat_33706a.line_length / 2048;
            if (t < 4)
                t = 4;
            else if (t > 50)
                t = 50;
            angle = dat_17221c * 25 / t;
            dat_172210 += angle;
            t = dat_172210 / 512 & 0xfff;
            u = dat_35b8f4 / 512 & 0xfff;
            if (abs(dat_17221c) > 0x200) {
                if (sub_128021(0, 3) == 0 && dat_17268c == 0
                    && t < 0x800 && u < 0x800
                    && ((t > 0x400 && u < 0x400)
                        || (t < 0x400 && u > 0x400))) {
                    dat_17268c = 25;
                    sub_13b472(62, sub_1183b9(dat_33706a.line_x), 255,
                               dat_33706a.current_worm);
                } else if (t > 0x800 && u > 0x800
                           && ((t > 0xc00 && u < 0xc00)
                               || (t < 0xc00 && u > 0xc00))) {
                    sub_13b472(63, sub_1183b9(dat_33706a.line_x), 255,
                               dat_33706a.current_worm);
                }
            }
            u = abs(dat_17221c) / 256;
            lim = u;
            if (u > 8)
                lim = 8;
            dat_17221c = dat_17221c * dat_172694[lim] / 65536;
            t = (dat_172210 & 0x1fffff) / 256 / 512 & 0xf;
            WORM.picture_dx = -4;
            if (WORM.facing > 0) {
                WORM.picture_dx = -3;
                t = (7 - t) & 0xf;
            }
            t *= 16;
            WORM.anim_frame = t + 0x3840;
            WORM.animation = 57;
            WORM.picture_dy = 6;
        }
    }
    if (WORM.x < 0 || WORM.x > 0x78000
        || WORM.y > 0x2fc00)
        sub_132db2();
    if (dat_17268c != 0)
        dat_17268c--;
}

/* 0x133793: draws the line, from (line_end_x, line_end_y) to just short of
 * (line_x, line_y), into the screen's 168 rows through the view
 * (view_x, view_y, zoom), in colours 9 and 10 by turns. It does
 * so with rope_state set or bungee_state at least 2, unless line_x is 0. */
void sub_133793(void)
{
    int dx, dy, step, x0, y0, x1, y1, x, y;

    if ((dat_33706a.rope_state == 0 && dat_33706a.bungee_state < 2)
        || dat_33706a.line_x == 0)
        return;
    x0 = dat_33706a.line_x / 512 - dat_33706a.view_x;
    x1 = dat_33706a.line_end_x / 512 - dat_33706a.view_x;
    y0 = dat_33706a.line_y / 512 - dat_33706a.view_y;
    y1 = dat_33706a.line_end_y / 512 - dat_33706a.view_y;
    dx = dat_33706a.line_x;
    dx -= dat_33706a.line_end_x;
    dy = dat_33706a.line_y;
    dy -= dat_33706a.line_end_y;
    if (dat_33706a.bungee_state >= 2) {
        x1 -= dat_1726b8;
        dx += dat_1726b8 << 9;
    }
    x1 = (x1 << 16) / dat_33706a.zoom;
    x0 = (x0 << 16) / dat_33706a.zoom;
    y1 = (y1 << 16) / dat_33706a.zoom;
    y0 = (y0 << 16) / dat_33706a.zoom;
    if (abs(dx) > abs(dy)) {
        step = x1 < x0 ? 1 : -1;
        if (dx == 0)
            dx = 1;
        dy <<= 9;
        dy /= abs(dx);
        y1 <<= 9;
        y1 += 0x100;
        x = x1;
        while (x != x0) {
            if ((uint32_t)x < 320 && (uint32_t)y1 < 0x15000)
                dat_25b2f0[y1 / 512 * 320 + x] = (x & 1) + 9;
            x += step;
            y1 += dy;
        }
    } else {
        if (y1 < y0)
            step = 1;
        else
            step = -1;
        if (dy == 0)
            dy = 1;
        dx <<= 9;
        dx /= abs(dy);
        x = (x1 << 9) + 0x100;
        y = y1;
        while (y != y0) {
            if ((uint32_t)x < 0x28000 && (uint32_t)y < 168)
                dat_25b2f0[y * 320 + x / 512] = (y & 1) + 9;
            x += dx;
            y += step;
        }
    }
}

/* 0x1339da: puts the entry of walkers into the landscape: one pixel from
 * the current worm the way it faces, 6 above it, or, if the way there is
 * blocked, one pixel the other way; if that is blocked too, nothing is done.
 * Its way is the one taken, and its picture is of dat_201db0 going right,
 * else of dat_26edf0. Its three ends are the add esp, 0x14 of 0x12a5b3. */
void sub_1339da(void)
{
    int x, y, old_x, old_y, way, hit_x, hit_y, i = 0;

    dat_33706a.cell_mask = 0;
    old_x = WORM.x / 512;
    old_y = WORM.y / 512;
    old_y -= 6;
    way = WORM.facing;
    x = old_x + way;
    y = old_y;
    if (sub_12b02a(&x, &y, old_x, old_y, &hit_x, &hit_y)) {
        way = -way;
        x = old_x + way;
        if (sub_12b02a(&x, &y, old_x, old_y, &hit_x, &hit_y))
            return;
    }
    dat_33706a.walker_turn_wait = 0;
    dat_33706a.walkers[i].x = x << 9;
    dat_33706a.walkers[i].speed_x = 0;
    dat_33706a.walkers[i].speed_y = 0;
    dat_33706a.walkers[i].frame = 0;
    dat_33706a.walkers[i].jump_ticks = 0;
    dat_33706a.walkers[i].fuse = 500;
    dat_33706a.walkers[i].y = (y + 6) << 9;
    dat_33706a.walkers[i].old_x = dat_33706a.walkers[i].x;
    dat_33706a.walkers[i].old_y = dat_33706a.walkers[i].y;
    dat_33706a.walker_jump_sound_wait = 12;
    dat_33706a.walkers[i].direction = way;
    if (way > 0)
        dat_33706a.walkers[i].picture = dat_201db0[756] + 112;
    else
        dat_33706a.walkers[i].picture = dat_26edf0[756] + 112;
}

/* 0x133b27: what the ground does to the entry of walkers, at (x, y) in pixels,
 * going dx across. It jumps, up and the way of dx, for 10 ticks, with a sound
 * if walker_jump_sound_wait is 0, which is then set to 50: if x, y + 1 is
 * solid, x, y - 15 is not, and x + dx or x + dx / 2, 4 above, is; or if x, y +
 * 8 is not solid and jump_ticks is 0. Else, with land above 0 and x, y + 1
 * solid, it stands there, at y. */
void sub_133b27(int x, int y, int dx, int land)
{
    int i = 0;

    dat_33706a.cell_mask = (1 << dat_33706a.current_worm) ^ 0xffff;
    if (y > 0) {
        if ((SOLID(x, y + 1) && !SOLID(x, y - 15)
             && (SOLID(x + dx, y - 4)
                 /* SOLID(x + dx / 2, y - 4), written out with its row cast
                  * by the user's approval: the match needs both. */
                 || ((y - 4) > 0 && (uint32_t)(x + dx / 2) < 960
                     && ((dat_2addb0[(y - 4) * 960 + (x + dx / 2)] != 128)
                         | (dat_196350[(uint32_t)((y - 4) / 2)][(x + dx / 2) / 2]
                            & dat_33706a.cell_mask)))))
            || (!SOLID(x, y + 8) && dat_33706a.walkers[i].jump_ticks == 0)) {
            dat_33706a.walkers[i].speed_x = 0x251;
            dat_33706a.walkers[i].speed_y = -0x500;
            if (dx < 0)
                dat_33706a.walkers[i].speed_x =
                    -dat_33706a.walkers[i].speed_x;
            dat_33706a.walkers[i].jump_ticks = 10;
            if (dat_33706a.walker_jump_sound_wait == 0) {
                sub_13b472(17, sub_1183b9(x << 9), 255,
                           dat_33706a.current_worm);
                dat_33706a.walker_jump_sound_wait = 50;
            }
        } else if (SOLID(x, y + 1) && land > 0) {
            dat_33706a.walkers[i].y = y << 9;
            dat_33706a.walkers[i].speed_y = 0;
            dat_33706a.walkers[i].speed_x = 0;
            dat_33706a.walkers[i].jump_ticks = 0;
        }
    }
}

/* A word 0x134e5c sets by the picture it chooses. */
extern int32_t dat_16e818;

void sub_1348c4(int fall);

/* SOLID with the cell's address added up column first, as the two pairs of
 * tests in 0x133f4e show. */
#define SOLID_COLUMN_FIRST(x, y)                                              \
    ((y) > 0 && (uint32_t)(x) < 960 &&                                        \
     ((dat_2addb0[(y) * 960 + (x)] != 128) |                                  \
      (*(dat_196350[0] + (x) / 2 + (y) / 2 * 480) & dat_33706a.cell_mask)))

/* 0x133f4e: a tick of the entry of walkers at (x, y), in pixels, after
 * 0x133b27. Solid 4 above, it is turned downwards, to 2/3 of its speed if that
 * is over 0x200, and put at the height it had, 2 lower if that is free. With
 * jump_ticks 0 it walks direction pixels, turning back where it would hit
 * something 3 above, and follows the ground: up while it is in it, else down up
 * to 3 pixels. Else it flies, and hitting something 4 above turns it back, at
 * half its speed if that was over 0x100. walker_turn_wait, set to 4 by a turn,
 * keeps the next one off for 4 ticks. */
void sub_133f4e(int x, int y)
{
    int i = 0, n;

    if (SOLID(x, y - 4)) {
        if (dat_33706a.walkers[i].speed_y < 0) {
            dat_33706a.walkers[i].speed_y =
                -dat_33706a.walkers[i].speed_y;
            if (abs(dat_33706a.walkers[i].speed_y) > 0x200)
                dat_33706a.walkers[i].speed_y =
                    dat_33706a.walkers[i].speed_y * 2 / 3;
        }
        y = dat_33706a.walkers[i].old_y / 512;
        if (!SOLID(x, y + 2))
            y += 2;
        dat_33706a.walkers[i].old_y =
            dat_33706a.walkers[i].y = y << 9;
    }
    if (dat_33706a.walkers[i].jump_ticks == 0) {
        dat_33706a.walkers[i].frame =
            (dat_33706a.walkers[i].frame + 4) % 48;
        dat_33706a.walkers[i].x +=
            dat_33706a.walkers[i].direction << 9;
        if (SOLID_COLUMN_FIRST(x, y - 3)
            || SOLID_COLUMN_FIRST(x + dat_33706a.walkers[i].direction,
                                  y - 3)) {
            if (dat_33706a.walker_turn_wait == 0) {
                dat_33706a.walker_turn_wait = 4;
                dat_33706a.walkers[i].direction =
                    -dat_33706a.walkers[i].direction;
            }
            dat_33706a.walkers[i].x =
                dat_33706a.walkers[i].old_x;
            dat_33706a.walkers[i].y =
                dat_33706a.walkers[i].old_y;
            y = dat_33706a.walkers[i].old_y / 512;
        }
        if (SOLID(x, y)) {
            while (SOLID(x, y))
                y--;
        } else {
            n = 0;
            while (!SOLID(x, y) && ++n < 3)
                y++;
            y--;
        }
        dat_33706a.walkers[i].y = y << 9;
    } else {
        if (dat_33706a.walkers[i].speed_y < 0)
            dat_33706a.walkers[i].frame = 16;
        else
            dat_33706a.walkers[i].frame = 32;
        if (SOLID_COLUMN_FIRST(x, y - 4)
            || SOLID_COLUMN_FIRST(x + dat_33706a.walkers[i].direction,
                                  y - 4)) {
            if (dat_33706a.walker_turn_wait == 0) {
                dat_33706a.walker_turn_wait = 4;
                dat_33706a.walkers[i].speed_x =
                    -dat_33706a.walkers[i].speed_x;
                if (abs(dat_33706a.walkers[i].speed_x) > 0x100)
                    dat_33706a.walkers[i].speed_x /= 2;
            }
            dat_33706a.walkers[i].x =
                dat_33706a.walkers[i].old_x;
        }
    }
    if (dat_33706a.walker_turn_wait != 0)
        dat_33706a.walker_turn_wait--;
}

/* 0x1345ae: the tick of the entry of walkers, if its x is not 0: it moves,
 * under gravity, and is put to the ground by 0x133b27 and
 * 0x133f4e; its picture follows its way. With the key at 0x342c11, in its first
 * 4 ticks, it is put in anew by 0x1339da, and walker_hold_frame, 4 more each
 * time, between 100 and 292 sets its frame. It goes off when fuse, one less
 * each tick, is 0, or on the key once fuse is 484 or less: a blast of 150 and
 * twice the current worm's weapon_damage if its team's team_bonuses has
 * strong_walker set, else of 75 and weapon_damage. It is gone, too, left or
 * right of the landscape or below line 386, there with a splash. */
void sub_1345ae(void)
{
    int y, x, way, i = 0;

    if (dat_33706a.walkers[i].x == 0)
        return;
    dat_33706a.settle_ticks = 50;
    way = dat_33706a.walkers[i].direction;
    dat_33706a.walkers[i].fuse--;
    if (dat_33706a.walker_jump_sound_wait != 0)
        dat_33706a.walker_jump_sound_wait--;
    dat_33706a.walkers[i].old_x = dat_33706a.walkers[i].x;
    dat_33706a.walkers[i].old_y = dat_33706a.walkers[i].y;
    dat_33706a.walkers[i].x += dat_33706a.walkers[i].speed_x;
    dat_33706a.walkers[i].y += dat_33706a.walkers[i].speed_y;
    dat_33706a.walkers[i].speed_y += dat_33706a.gravity;
    x = dat_33706a.walkers[i].x / 512;
    y = dat_33706a.walkers[i].y / 512;
    sub_133b27(x, y, dat_33706a.walkers[i].direction * 30,
               dat_33706a.walkers[i].speed_y);
    sub_133f4e(x, y);
    if (dat_342bd8[57] != 0 && dat_33706a.walkers[i].fuse > 496) {
        sub_1339da();
        dat_33706a.walker_hold_frame += 4;
        if (dat_33706a.walker_hold_frame > 100 && dat_33706a.walker_hold_frame < 292)
            dat_33706a.walkers[i].frame =
                dat_33706a.walker_hold_frame + 0x71c;
    }
    if (way > 0)
        dat_33706a.walkers[i].picture =
            dat_201db0[756] + 112
            + dat_33706a.walkers[i].frame / 16 * 16;
    else
        dat_33706a.walkers[i].picture =
            dat_26edf0[756] + 112
            + dat_33706a.walkers[i].frame / 16 * 16;
    if (dat_33706a.walkers[i].fuse == 0
        || (dat_342bd8[57] != 0
            && dat_33706a.walkers[i].fuse <= 484)) {
        if (dat_33706a.team_bonuses[dat_33706a.current_worm / 4].strong_walker != 0)
            sub_12b335(dat_33706a.walkers[i].x - 0x1800,
                       dat_33706a.walkers[i].y - 0x3000, 150,
                       WORM.weapon_damage * 2, 0);
        else
            sub_12b335(dat_33706a.walkers[i].x - 0x1800,
                       dat_33706a.walkers[i].y - 0x3000, 75,
                       WORM.weapon_damage, 0);
        dat_33706a.walkers[i].x = 0;
    }
    if ((uint32_t)x > 960 || y > 386) {
        dat_33706a.walkers[i].x = 0;
        if (y > 386)
            sub_129e61(x << 9, 128);
    }
}

/* 0x134879: draws the entry of walkers, if its x is not 0. */
void sub_134879(void)
{
    if (dat_33706a.walkers[0].x != 0)
        sub_118076(dat_33706a.walkers[0].picture,
                   dat_33706a.walkers[0].x / 512 - 8,
                   dat_33706a.walkers[0].y / 512 - 5, 16, 6);
}

/* 0x1348c4: puts the line of 0x1327ba at the current worm, 2 below it, with
 * bungee_state 2: it points down, a little to the side by the way the worm
 * faces, and is to be as long as the fall, up to 150, less 24, from 2. The worm
 * loses its picture, anim_frame 0, and 250 are taken from turn_ticks_left, down
 * to 0. */
void sub_1348c4(int fall)
{
    dat_33706a.line_end_x = WORM.x;
    dat_1726b8 = WORM.facing * 3;
    dat_33706a.line_end_y = WORM.y + 0x400;
    dat_33706a.line_x = dat_33706a.line_end_x;
    dat_33706a.line_y = dat_33706a.line_end_y;
    dat_33706a.line_prev_x = dat_33706a.line_x;
    dat_33706a.line_prev_y = dat_33706a.line_y;
    dat_33706a.line_anchor_x = dat_33706a.line_end_x;
    dat_33706a.line_anchor_y = dat_33706a.line_end_y;
    dat_17221c = 0;
    if (WORM.facing > 0)
        dat_172210 = 0x40000;
    else
        dat_172210 = 0xc0000;
    if (fall > 150)
        fall = 150;
    dat_33706a.line_length = 0x400;
    dat_33706a.bungee_length = (fall - 24) << 9;
    WORM.animation = 64;
    WORM.anim_frame = 0;
    dat_1726c8 = 0x100;
    dat_1726bc = 0;
    dat_1726c0 = 0;
    dat_33706a.shot_power = 17;
    dat_33706a.controls_locked = 1;
    dat_33706a.unlock_wait = 0;
    dat_33706a.turn_clock_stopped = 1;
    dat_33706a.kamikaze_flying = 1;
    dat_33706a.turn_ticks_left -= 250;
    dat_33706a.bungee_state = 2;
    if (dat_33706a.turn_ticks_left < 0)
        dat_33706a.turn_ticks_left = 0;
    sub_1197ab();
}

/* 0x134a2f: unless the current worm has jump_phase or thrown set, counts the
 * free pixels under it, down to line 366, and with more than 40 calls
 * 0x1348c4. */
void sub_134a2f(void)
{
    int x, y, fall, i = dat_33706a.current_worm;

    if (dat_33706a.worms[i].jump_phase != 0
        || dat_33706a.worms[i].thrown != 0)
        return;
    x = dat_33706a.worms[i].x / 512;
    y = dat_33706a.worms[i].y / 512;
    fall = 0;
    while (!SOLID(x, y) && y < 366) {
        y++;
        fall++;
    }
    if (fall > 40)
        sub_1348c4(fall);
}

/* 0x134b2e: the arrows while the worm hangs with bungee_state 2. As 0x132ba8,
 * but the push is 0x800 or 16, and the arrows up and down shorten and
 * lengthen the line by 1 pixel, to within 5 of bungee_length. The mask is 0
 * here, so that only the landscape's picture makes a point solid. */
void sub_134b2e(void)
{
    int way, angle;

    dat_33706a.cell_mask = 0;
    if (dat_342bd8[77] != 0 || dat_342bd8[75] != 0) {
        if (dat_17221c > 0)
            way = 1;
        else
            way = -1;
        if (abs(dat_17221c) < 0x200
            && SOLID(dat_33706a.line_x / 512,
                     dat_33706a.line_y / 512))
            dat_17221c += way << 11;
        else
            dat_17221c += way << 4;
        if (dat_16dd73 == 0) {
            angle = dat_172210 & 0x1fffff;
            if (angle > 0x100000 && angle < 0x180000 && dat_17221c > 0)
                dat_17221c = dat_17221c * 232 / 256;
            if (angle < 0 || (angle > 0x180000 && dat_17221c < 0))
                dat_17221c = dat_17221c * 232 / 256;
        }
    }
    if (dat_342bd8[72] != 0
        && dat_33706a.bungee_length - 0xa00 < dat_33706a.line_length)
        dat_33706a.line_length -= 0x200;
    if (dat_342bd8[80] != 0
        && dat_33706a.bungee_length + 0xa00 > dat_33706a.line_length)
        dat_33706a.line_length += 0x200;
}

/* 0x134d25: the end of the hanging with bungee_state 2: the current worm gets
 * 17/16 of the line's last step for its speed, faces the way it goes and has
 * thrown set, as 0x132993 does it, and the line is forgotten; then
 * 0x11a919. */
void sub_134d25(void)
{
    dat_33706a.bungee_state = 0;
    WORM.speed_x = (dat_33706a.line_x - dat_33706a.line_prev_x) * 272
                    / 256;
    WORM.speed_y = (dat_33706a.line_y - dat_33706a.line_prev_y) * 272
                    / 256;
    if (WORM.speed_x > 0)
        WORM.facing = 1;
    else
        WORM.facing = -1;
    WORM.thrown = 1;
    WORM.picture_dx = 0;
    WORM.picture_dy = 0;
    dat_33706a.line_x = 0;
    dat_33706a.line_y = 0;
    dat_33706a.line_end_x = 0;
    dat_33706a.line_end_y = 0;
    dat_33706a.line_anchor_x = 0;
    dat_33706a.line_anchor_y = 0;
    dat_33706a.controls_locked = 0;
    dat_33706a.unlock_wait = 0;
    dat_33706a.shot_power = 16;
    dat_33706a.released_from_line = 1;
    dat_33706a.kamikaze_flying = 0;
    dat_33706a.turn_clock_stopped = 0;
    sub_11a919();
}

/* 0x134e5c: gives the current worm the picture for the angle dat_172210, one
 * of 8 over the first quarter turns, the first one above 0x180000, mirrored
 * when it faces left; sets dat_16e818 to -12 from the fifth on, else 0. */
void sub_134e5c(void)
{
    int angle, frame;

    angle = dat_172210 & 0x1fffff;
    frame = angle / 256 / 512;
    if (angle > 0x180000)
        frame = 0;
    if (frame >= 7)
        frame = 7;
    if (WORM.facing < 0)
        frame = 7 - frame;
    WORM.animation = 66;
    frame *= 16;
    WORM.anim_frame = frame + 0x3740;
    if (frame >= 0x40)
        dat_16e818 = -12;
    else
        dat_16e818 = 0;
    WORM.picture_dy = 10;
}

/* The angle of that swaying, 0x200000 to a turn. */
extern int32_t dat_1726c4;


/* 0x134f12: a tick of the hanging, from bungee_state 2. The arrows act unless
 * dat_17223c is set. While the line grows, under gravity, to
 * bungee_length, ground at its end stops the worm there. Then, as 0x133007 does
 * it: the key at 0x342c11 lets go if nothing is solid at (line_x,
 * line_y); the worm goes to the line's end at the angle dat_172210, the
 * length swaying by a quarter of it, less and less; ground that the
 * landscape's picture shows there turns it back; gravity and the speed move
 * the angle; and with bungee_state 3 0x134e5c gives it its picture. A worm that
 * has left the landscape gives the line up. t is the angle a quarter turn on,
 * then the line's length in steps; dy a quarter of the length, then the
 * worm's height from the line's end. */
void sub_134f12(void)
{
    int t, length, sway, angle, speed, dy, dx;

    if (dat_33706a.bungee_state < 2)
        return;
    length = dat_33706a.line_length;
    if (dat_17223c == 0)
        sub_134b2e();
    dat_33706a.cell_mask = 0;
    if (dat_1726c0 == 0
        && dat_33706a.line_length < dat_33706a.bungee_length) {
        if (SOLID(dat_33706a.line_x / 512,
                  dat_33706a.line_y / 512)) {
            sub_134d25();
            WORM.speed_x = 0;
            WORM.speed_y = 0;
            WORM.x = dat_33706a.line_prev_x;
            WORM.y = dat_33706a.line_prev_y;
            return;
        }
        dat_33706a.line_length += dat_1726bc;
        dat_1726bc += dat_33706a.gravity;
        if (dat_33706a.line_length >= dat_33706a.bungee_length) {
            dat_33706a.line_length = dat_33706a.bungee_length;
            dat_1726c0 = 1;
        }
    }
    t = (dat_172210 / 512 & 0xfff) + 0x400;
    t &= 0xfff;
    angle = dat_172210 / 512 & 0xfff;
    dat_33706a.turn_clock_stopped = 1;
    if (dat_342bd8[57] != 0
        && !SOLID(dat_33706a.line_x / 512,
                  dat_33706a.line_y / 512)) {
        sub_134d25();
    } else {
        dy = dat_33706a.line_length / 4;
        if (dy == 0)
            dy = 0x200;
        sway = dat_165caf[dat_1726c4 / 512] * dy / 65536;
        dat_1726c4 = (dat_1726c4 + 0x7000) & 0x1fffff;
        sway = (sway << 8) / dat_1726c8;
        if (dat_1726c8 < 0x800)
            dat_1726c8 += 2;
        dat_33706a.line_prev_x = dat_33706a.line_x;
        dat_33706a.line_prev_y = dat_33706a.line_y;
        dx = ((dat_33706a.line_length + sway) / 512)
            * ((dat_165caf[t] << 9) / 65536);
        dat_33706a.line_x = dat_33706a.line_end_x + dx;
        dy = (dat_165caf[angle] << 9) / 65536
            * ((dat_33706a.line_length + sway) / 512);
        dat_33706a.line_y = dat_33706a.line_end_y + dy;
        dat_33706a.cell_mask = 0;
        if (SOLID(dat_33706a.line_x / 512,
                  dat_33706a.line_y / 512)) {
            dat_172210 = dat_35b8f4;
            if (dat_342bd8[75] != 0 || dat_342bd8[77] != 0)
                dat_17221c = -dat_17221c;
            else
                dat_17221c = -dat_17221c / 2;
            dat_33706a.line_length = length;
            dat_33706a.line_x = dat_33706a.line_prev_x;
            dat_33706a.line_y = dat_33706a.line_prev_y;
            if (dat_342bd8[57] != 0)
                sub_134d25();
        }
        dat_33706a.cell_mask = 0xffff;
        WORM.x = dat_33706a.line_x;
        WORM.y = dat_33706a.line_y;
        WORM.draw_x = dat_33706a.line_x;
        WORM.draw_y = dat_33706a.line_y;
        dat_33706a.kamikaze_flying = 1;
        dat_17221c += (dat_165caf[t] << 9) * dat_33706a.gravity
                      / 65536 / 128;
        dat_35b8f4 = dat_172210;
        t = dat_33706a.line_length / 2048;
        if (t < 4)
            t = 4;
        else if (t > 50)
            t = 50;
        dat_172210 += dat_17221c * 25 / t;
        speed = abs(dat_17221c);
        speed /= 256;
        if (speed > 8)
            speed = 8;
        dat_17221c = dat_17221c * dat_172694[speed] / 65536;
        if (dat_33706a.bungee_state == 3)
            sub_134e5c();
    }
    if (WORM.x < 0 || WORM.x > 0x78000
        || WORM.y > 0x2fc00)
        sub_132db2();
}
