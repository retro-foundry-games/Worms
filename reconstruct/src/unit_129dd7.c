/* WRMS.EXE (Worms, Team17, 1995), code object, 0x129dd7-0x135490: a long
 * translation unit, which ends here (docs/units.md). In it, in address order:
 * what the keyboard's and the sounds' routines keep cleared, two plays of the
 * theme's sound and the cell map cleared (0x129dd7-0x129ee3); the worms'
 * pictures in the cell map, the game's keys, the instant replay (inferred), the
 * view, the shots, the particles, what a blast does to the worms and the pieces
 * thrown out where a shot hits; what a blast leaves behind, the blasts' tick
 * and a shot's end; the blasts' flashes and the ticks of field_0118 and
 * field_0000; the drawing of field_0000 and field_1368, and a test and a copy
 * of a picture at a place of the landscape; a piece put into the landscape
 * where the pointer is (a girder, inferred), the pictures saved from under
 * field_1154 and two box tests; what is dropped for the worms to collect
 * (crates, inferred), field_1154; a line from the worm that it swings on (the
 * rope, inferred), from (field_19a2, field_19a6) to (field_19aa, field_19ae)
 * as asked for, with field_1936 for its length and dat_172210 for its angle,
 * its tick and its drawing, and the entry of field_1768; and what starts that
 * line in a second way, with field_193e 2, after a long enough fall, with the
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
        sub_13b472(65, sub_1183b9(x), volume, dat_33706a.field_1876);
    else if (dat_3354d0 == 3)
        sub_13b472(64, sub_1183b9(x), volume, dat_33706a.field_1876);
    else
        sub_13b472(14, sub_1183b9(x), volume, dat_33706a.field_1876);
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
 * the landscape. Differs: the original keeps x on the stack and the height in
 * EAX, ours the height on the stack, and the cell loops' registers follow. */
void sub_12a0c2(int bit)
{
    int i, j, x, y, width, height;
    uint16_t mask;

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
        for (j = y / 2; j < (y + height - 1) / 2 + 1; j++) {
            for (i = x / 2; i < (x + width - 1) / 2 + 1; i++)
                dat_196350[j][i] &= mask;
        }
    }
}

/* 0x12a1eb: keeps a worm's picture in the cell map up to date. It is in it if
 * the worm's x is not 0, its square at its saved place reaches the landscape,
 * it is not the current worm while field_191e is set, and its field_38 is 0.
 * A picture that has not changed is left as it is. Then takes out the
 * pictures of all worms whose x is 0. */
void sub_12a1eb(int worm)
{
    int shown, x, y, dx, i;
    const uint8_t *picture;

    shown = 0;
    if (dat_33706a.field_04d8[worm].field_18 != 0) {
        if (dat_33706a.field_04d8[worm].field_30 > 0)
            dx = 3 - dat_33706a.field_04d8[worm].field_9c;
        else
            dx = dat_33706a.field_04d8[worm].field_9c + 13;
        x = dat_33706a.field_04d8[worm].field_20 / 512 - dx;
        y = dat_33706a.field_04d8[worm].field_24 / 512 - 12
            + dat_33706a.field_04d8[worm].field_a0;
        if (worm != dat_33706a.field_1876 || dat_33706a.field_191e == 0) {
            if (x < 960 && x + 16 > 0 && y < 400 && y + 16 > 0) {
                shown = 1;
                picture = dat_33706a.field_04d8[worm].field_a4;
            }
        }
    }
    if (shown != dat_1fce90[worm].used || picture != dat_1fce90[worm].picture
        || x != dat_1fce90[worm].x || y != dat_1fce90[worm].y) {
        sub_12a0c2(worm);
        if (shown != 0 && dat_33706a.field_04d8[worm].field_38 == 0)
            sub_129ee3(worm, picture, x, y);
    }
    for (i = 0; i < 16; i++) {
        if (dat_1fce90[i].used != 0 && dat_33706a.field_04d8[i].field_18 == 0)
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

    dat_33706a.field_1864 = 0;
    result = sub_1116ed(x, y, out0, out1, direction);
    dat_33706a.field_1864 = 0xffff;
    return result;
}

/* 0x12a374: whether the pixel at (x, y) is solid for a worm: not empty, or in
 * a cell with another worm's bit. */
int sub_12a374(int worm, int x, int y)
{
    int result;

    dat_33706a.field_1864 = (1 << worm) ^ 0xffff;
    if (SOLID(x, y))
        result = 1;
    else
        result = 0;
    dat_33706a.field_1864 = 0xffff;
    return result;
}

/* 0x12a406: 0x12b02a with a worm's own bit left out of the cell map. */
int sub_12a406(int worm, int *x, int *y, int old_x, int old_y, int *out1,
               int *out0)
{
    int result;

    dat_33706a.field_1864 = (1 << worm) ^ 0xffff;
    result = sub_12b02a(x, y, old_x, old_y, out1, out0);
    dat_33706a.field_1864 = 0xffff;
    return result;
}

/* 0x12a44a: unless field_18fa is set, for each worm with field_38 and field_10
 * set: looks for another worm's bit in the cell at its place and 2 cells to
 * either side. The worm of the lowest such bit, if its field_38, field_10,
 * field_14 and field_04 are all 0, gets the first's field_10 and field_14, and
 * 1 as its field_38. No caller is known. */
void sub_12a44a(void)
{
    int i, j, found;
    uint16_t *cell;

    if (dat_33706a.field_18fa != 0)
        return;
    i = 0;
    while (i < 16) {
        if (dat_33706a.field_04d8[i].field_38 != 0
            && dat_33706a.field_04d8[i].field_10 != 0) {
            dat_33706a.field_1864 = (1 << i) ^ 0xffff;
            cell = &dat_196350[dat_33706a.field_04d8[i].field_1c / 512 / 2]
                              [dat_33706a.field_04d8[i].field_18 / 512 / 2];
            found = (cell[-2] & dat_33706a.field_1864)
                    | (cell[0] & dat_33706a.field_1864)
                    | (cell[2] & dat_33706a.field_1864);
            if (found != 0) {
                j = 0;
                while (!(found & 1) && j++ < 16)
                    found >>= 1;
                if (dat_33706a.field_04d8[j].field_38 == 0
                    && dat_33706a.field_04d8[j].field_10 == 0
                    && dat_33706a.field_04d8[j].field_14 == 0
                    && dat_33706a.field_04d8[j].field_04 == 0) {
                    dat_33706a.field_04d8[j].field_10 =
                        dat_33706a.field_04d8[i].field_10;
                    dat_33706a.field_04d8[j].field_14 =
                        dat_33706a.field_04d8[i].field_14;
                    dat_33706a.field_04d8[j].field_38 = 1;
                }
            }
        }
        i++;
    }
    dat_33706a.field_1864 = 0xffff;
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
/* The keys, field_18a2's neighbour dat_3354e0 and the two numbers at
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
        dat_186350[dat_172248++] = dat_33706a.field_1b1a & 0xfffffff;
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
        if ((dat_33706a.field_1b1a & 0xfffffff) == dat_186350[dat_172248]) {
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
 * the screen faded out and in and the weapon's sound for some of field_197e's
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
        dat_172244 = dat_33706a.field_1b1a;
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
            if (dat_33706a.field_197e == 0 || dat_33706a.field_197e == 1)
                sub_13b472(43, sub_118357(dat_33706a.field_1876), 255,
                           dat_33706a.field_1876);
            if (dat_33706a.field_197e == 19)
                sub_13b472(38, sub_118357(dat_33706a.field_1876), 255,
                           dat_33706a.field_1876);
            if (dat_33706a.field_197e == 7)
                sub_13b472(22, sub_118357(dat_33706a.field_1876), 255,
                           dat_33706a.field_1876);
            dat_3435e4 = dat_33706a.field_1b1a + 2;
        }
    }
    if (dat_17223c != 0)
        sub_12ab9d();
    if (dat_172244 != 0)
        sub_12aa78();
}

/* 0x12ae82: has the view follow (x, y), which moves by (dx, dy). If the
 * pointer's move, times 8, is beyond dx or dy, the view is left alone for 1500
 * calls: field_1b3a is 0 while dat_172250 counts them down. With dx 0x78000
 * and dy 0 the view goes to the point; else, if it moves, field_1b2a and
 * field_1b2e (the view in quarter pixels, the point 160 and 112 into it,
 * inferred) are moved to keep the point within a window. For a point rising
 * the original moves it by 64 where the test uses 96; and where field_1b2a is
 * above 0xf00 it sets field_1b2e, not field_1b2a, to 0xf00. */
void sub_12ae82(int x, int y, int dx, int dy)
{
    int left, top;

    if (abs((dat_335504 - dat_3354f4) * 8) > abs(dx)
        || abs((dat_335508 - dat_3354f0) * 8) > abs(dy))
        dat_172250 = 1500;
    if (dat_172250 != 0) {
        dat_33706a.field_1b3a = 0;
        dat_172250--;
    } else {
        if (dx == 0x78000 && dy == 0) {
            dat_33706a.field_1b2a = x * 4 - 640;
            dat_33706a.field_1b2e = y * 4 - 448;
            dat_33706a.field_1b3a = 1;
            dat_33706a.field_1b12 = 50;
        } else if (dx != 0 || dy != 0) {
            left = dat_33706a.field_1b2a / 4;
            top = dat_33706a.field_1b2e / 4;
            if (dx > 0) {
                if (x - 192 > left)
                    dat_33706a.field_1b2a = (x - 192) * 4;
            } else {
                if (x - 128 < left)
                    dat_33706a.field_1b2a = (x - 128) * 4;
            }
            if (dy > 0) {
                if (y - 72 > top)
                    dat_33706a.field_1b2e = (y - 72) * 4;
            } else {
                if (y - 96 < top)
                    dat_33706a.field_1b2e = (y - 64) * 4;
            }
            if (dat_33706a.field_1b2a < 0)
                dat_33706a.field_1b2a = 0;
            if (dat_33706a.field_1b2a > 0xf00)
                dat_33706a.field_1b2e = 0xf00;
            if (dat_33706a.field_1b2e < 0)
                dat_33706a.field_1b2e = 0;
            if (dat_33706a.field_1b2e > 0x640)
                dat_33706a.field_1b2e = 0x640;
        }
        dat_33706a.field_1b3a = 1;
    }
    dat_33706a.field_1b12 = 50;
}

/* 0x12b02a: moves from (old_x, old_y) towards (*x, *y), a pixel at a time
 * along the longer axis, to the first solid point. Leaves the last point
 * before it in (*x, *y), and puts the solid point in (*out1, *out0) and
 * returns 1; else returns 0, or 1 with the destination in (*out1, *out0) if
 * that is solid. Returns 0 at once if the destination is above line 8 or below
 * line 400, or is the start. Differs: the original keeps the destination in
 * EBP and EAX where ours goes through the stack, puts dx and dy in each
 * other's slots, builds the step in its slot, not in EAX, and rotates the
 * loops, with the test at the bottom. It ends in a jump to the pops of
 * 0x12a65c. */
int sub_12b02a(int *x, int *y, int old_x, int old_y, int *out1, int *out0)
{
    int to_x, to_y, dx, dy, step, fixed;

    to_x = *x;
    to_y = *y;
    *x = old_x;
    *y = old_y;
    *out1 = to_x;
    *out0 = to_y;
    if (to_y < 8 || to_y > 400)
        return 0;
    dx = to_x - old_x;
    dy = to_y - old_y;
    if (dx == 0 && dy == 0)
        return 0;
    if (abs(dx) > abs(dy)) {
        dy = (dy << 16) / abs(dx);
        fixed = old_y << 16;
        step = dx > 0 ? 1 : -1;
        for (; old_x != to_x + step; old_x += step) {
            if (SOLID(old_x, fixed >> 16)) {
                *out1 = old_x;
                *out0 = fixed >> 16;
                return 1;
            }
            *x = old_x;
            *y = fixed >> 16;
            fixed += dy;
        }
    } else {
        dx = (dx << 16) / abs(dy);
        fixed = old_x << 16;
        step = dy > 0 ? 1 : -1;
        for (; old_y != to_y + step; old_y += step) {
            if (SOLID(fixed >> 16, old_y)) {
                *out1 = fixed >> 16;
                *out0 = old_y;
                return 1;
            }
            *x = fixed >> 16;
            *y = old_y;
            fixed += dx;
        }
    }
    if (SOLID(to_x, to_y)) {
        *out1 = to_x;
        *out0 = to_y;
        return 1;
    }
    return 0;
}

/* 0x12b335: takes the first free entry of field_1794 for (x, y, strength,
 * arg3, arg4), x and y in 1/512 pixel, plays sound 55 and adds to field_1966.
 * With dat_171a40 set the strength is half as much again, at most 90. Outside
 * the lines -32 to 381, only a point at y 0 or less, or one right of pixel
 * 960, does anything. With the eight entries taken, the original reads the 4
 * bytes after them (gap_1854). Differs: the original makes the second of the
 * two tests on x and y a value (setg) before testing it. */
void sub_12b335(int x, int y, int strength, int arg3, int arg4)
{
    int i;

    if (y < 0x2fc00 && y > -0x4000) {
        i = 0;
        while (i < 8 && dat_33706a.field_1794[i].field_00 != 0)
            i++;
        if (dat_33706a.field_1794[i].field_00 == 0 && i < 8) {
            if (x == 0)
                x = -1;
            dat_33706a.field_1794[i].field_00 = x;
            dat_33706a.field_1794[i].field_04 = y;
            dat_33706a.field_1794[i].field_08 = 0;
            if (dat_171a40 != 0) {
                strength = strength * 3 / 2;
                if (strength > 90)
                    strength = 90;
            }
            dat_33706a.field_1794[i].field_0c = strength;
            dat_33706a.field_1794[i].field_10 = arg3;
            dat_33706a.field_1794[i].field_14 = arg4;
            if (strength > 40) {
                sub_13b472(55, sub_1183b9(x - 0x14000), 255,
                           dat_33706a.field_1876);
                sub_13b472(55, sub_1183b9(x + 0x14000), 255,
                           dat_33706a.field_1876);
            } else {
                sub_13b472(55, sub_1183b9(x), strength * 3 + 32,
                           dat_33706a.field_1876);
            }
            dat_33706a.field_1b3a = 0;
            if (strength > 40)
                dat_33706a.field_1966 += 0xe00;
            else if (strength >= 32)
                dat_33706a.field_1966 += 0xa00;
            else
                dat_33706a.field_1966 += 0x400;
        }
    } else if (y <= 0 || x > 0x78000) {
        dat_33706a.field_1966 += 0x200;
        sub_13b472(55, sub_1183b9(x), 64, dat_33706a.field_1876);
    }
}

/* 0x12b4d2: takes 250 from field_1872, leaving at least 1. */
void sub_12b4d2(void)
{
    dat_33706a.field_1872 -= 250;
    if (dat_33706a.field_1872 <= 0)
        dat_33706a.field_1872 = 1;
}

/* 0x12b4f5: starts the first five entries of field_0000 at 8 above (x, y),
 * each with a random upward speed (the fields are inferred to be position,
 * speed, kind and counters). */
void sub_12b4f5(int x, int y)
{
    int i;

    for (i = 0; i < 5; i++) {
        dat_33706a.field_0000[i].field_08 = sub_128021(-0x300, 0x300);
        dat_33706a.field_0000[i].field_0c = sub_128021(-0x800, -0x400);
        dat_33706a.field_0000[i].field_00 = x;
        dat_33706a.field_0000[i].field_04 = y - 8;
        dat_33706a.field_0000[i].field_18 = 0;
        dat_33706a.field_0000[i].field_14 = 0;
        dat_33706a.field_0000[i].field_10 = 0;
    }
}

/* 0x12b558: as 0x12b4f5, faster, with 54 in field_10. */
void sub_12b558(int x, int y)
{
    int i;

    for (i = 0; i < 5; i++) {
        dat_33706a.field_0000[i].field_00 = x;
        dat_33706a.field_0000[i].field_04 = y - 8;
        dat_33706a.field_0000[i].field_08 = sub_128021(-0x200, 0x200);
        dat_33706a.field_0000[i].field_0c = sub_128021(-0xc00, -0x800);
        dat_33706a.field_0000[i].field_18 = 0;
        dat_33706a.field_0000[i].field_14 = 0;
        dat_33706a.field_0000[i].field_10 = 54;
    }
}

/* 0x12b5c2: as 0x12b558, with other speeds and 67 in field_10. */
void sub_12b5c2(int x, int y)
{
    int i;

    for (i = 0; i < 5; i++) {
        dat_33706a.field_0000[i].field_00 = x;
        dat_33706a.field_0000[i].field_04 = y - 8;
        dat_33706a.field_0000[i].field_08 = sub_128021(-0x100, 0x100);
        dat_33706a.field_0000[i].field_0c = sub_128021(-0xa00, -0x600);
        dat_33706a.field_0000[i].field_18 = 0;
        dat_33706a.field_0000[i].field_14 = 0;
        dat_33706a.field_0000[i].field_10 = 67;
    }
}

/* 0x12b62c: starts the first eight entries of field_0000 in a slanting line
 * from line 0 upwards, 112 pixels to one side of field_18e2 (in quarter
 * pixels) and moving towards it, and sets dat_172228. */
void sub_12b62c(void)
{
    int i, x, y, dx, step;

    x = dat_33706a.field_18e2 / 4;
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
        dat_33706a.field_0000[i].field_00 = x;
        dat_33706a.field_0000[i].field_04 = y;
        dat_33706a.field_0000[i].field_08 = dx;
        dat_33706a.field_0000[i].field_0c = 1;
        dat_33706a.field_0000[i].field_18 = 0;
        dat_33706a.field_0000[i].field_14 = 0;
        dat_33706a.field_0000[i].field_10 = 0;
        y -= 0x1400;
        x += step;
    }
    dat_172228 = 1;
}

/* 0x12b6be: with field_18de set, the weapon panel shut and field_199e 0: draws
 * a 16 by 14 picture (a pointer on the landscape, inferred) at the point
 * (field_18e2, field_18e6) in quarter pixels, one of two by field_1992. */
void sub_12b6be(void)
{
    if (dat_33706a.field_18de != 0 && dat_16dd43 == 0
        && dat_33706a.field_199e == 0) {
        dat_33706a.field_1b2a = dat_33706a.field_18e2 - 640;
        dat_33706a.field_1b2e = dat_33706a.field_18e6 - 308;
        dat_33706a.field_1b3a = 0;
        if (dat_33706a.field_1992 != 0)
            sub_118076(dat_201db0[559] + 256, dat_33706a.field_18e2 / 4,
                       dat_33706a.field_18e6 / 4, 16, 14);
        else
            sub_118076(dat_201db0[545] + 256, dat_33706a.field_18e2 / 4,
                       dat_33706a.field_18e6 / 4, 16, 14);
    }
}

/* 0x12b76b: draws the current worm's 6 by 6 sight 30 pixels away at the angle
 * field_1896 (256 to a turn; in steps of 32 for weapon 16), if the worm is at
 * rest with a weapon that aims (inferred), and sets field_19fa back to 0.
 * field_188e and field_1892 are left with the sight's distance across and up.
 */
void sub_12b76b(void)
{
    int worm, facing, x, y;

    worm = dat_33706a.field_1876;
    if (dat_33706a.field_1b16 == 0 && dat_33706a.field_18ce != 0
        && dat_33706a.field_19fa == 0 && dat_172208 == 0
        && dat_33706a.field_04d8[worm].field_3c == 0 && dat_33706a.field_18da == 0
        && dat_33706a.field_04d8[worm].field_10 == 0
        && abs(dat_33706a.field_04d8[worm].field_14) < 0x100
        && dat_33706a.field_04d8[worm].field_04 == 0
        && (dat_33706a.field_04d8[worm].field_48 == 0
            || dat_33706a.field_04d8[worm].field_48 == 43
            || dat_33706a.field_04d8[worm].field_48 == 4
            || dat_33706a.field_04d8[worm].field_48 == 11
            || dat_33706a.field_04d8[worm].field_48 == 36
            || dat_33706a.field_04d8[worm].field_48 == 54
            || dat_33706a.field_04d8[worm].field_48 == 67
            || dat_33706a.field_04d8[worm].field_48 == 16
            || dat_33706a.field_04d8[worm].field_48 == 31
            || dat_33706a.field_04d8[worm].field_48 == 39
            || dat_33706a.field_04d8[worm].field_48 == 47
            || (dat_33706a.field_04d8[worm].field_48 == 56
                && dat_33706a.field_193a == 1)
            || dat_33706a.field_04d8[worm].field_48 == 6)) {
        facing = dat_33706a.field_04d8[worm].field_30;
        if (facing == 0)
            facing = -1;
        if (dat_33706a.field_04d8[worm].field_48 == 16) {
            dat_33706a.field_1892 =
                dat_1658af[dat_33706a.field_1896 & 0xe0] * 30 / 0x10000;
            dat_33706a.field_188e =
                dat_1658af[(dat_33706a.field_1896 + 64) & 0xe0] * 30 / 0x10000
                * facing;
        } else {
            dat_33706a.field_1892 =
                dat_1658af[dat_33706a.field_1896 & 0xff] * 30 / 0x10000;
            dat_33706a.field_188e =
                dat_1658af[(dat_33706a.field_1896 + 64) & 0xff] * 30 / 0x10000
                * facing;
        }
        x = dat_33706a.field_04d8[worm].field_18 / 512 + 4;
        y = dat_33706a.field_04d8[worm].field_1c / 512 - 6;
        if (dat_33706a.field_04d8[worm].field_30 <= 0)
            x -= 8;
        x += dat_33706a.field_188e;
        y -= dat_33706a.field_1892;
        sub_118076(dat_201db0[310] + 256, x - 3, y, 6, 6);
    }
    dat_33706a.field_19fa = 0;
}

/* 0x12b991: with field_1932 and field_192a set, draws a 6 by 6 picture at
 * (field_192a, field_192e). */
void sub_12b991(void)
{
    if (dat_33706a.field_1932 != 0 && dat_33706a.field_192a != 0)
        sub_118076(dat_201db0[310] + 264, dat_33706a.field_192a,
                   dat_33706a.field_192e, 6, 6);
}

/* 0x12b9c7: while field_18f2 is not 0, counts it up by 2, setting field_1b12
 * to 50; past 64 it goes back to 0, with field_18ce. */
void sub_12b9c7(void)
{
    if (dat_33706a.field_18f2 != 0) {
        dat_33706a.field_1b12 = 50;
        dat_33706a.field_18f2 += 2;
        if (dat_33706a.field_18f2 > 64) {
            dat_33706a.field_18f2 = 0;
            dat_33706a.field_18ce = 0;
        }
    }
}

/* 0x12ba01: while field_18f2 is not 0, draws a 16 by 5 picture at (field_18ea,
 * field_18ee): the one at field_18f6, 16 further right for each 16 of
 * field_18f2. */
void sub_12ba01(void)
{
    if (dat_33706a.field_18f2 != 0)
        sub_118076(dat_33706a.field_18f6 + dat_33706a.field_18f2 / 16 * 16,
                   dat_33706a.field_18ea / 512, dat_33706a.field_18ee / 512,
                   16, 5);
}

/* 0x12ba66: fires `weapon` from the current worm, if the first entry of
 * field_110c is free: starts it ahead of and above the worm, with a speed
 * along the aim (field_188e, field_1892) times field_188a less 15 (the
 * strength of the shot, inferred). For weapon 11 it starts closer, slower and
 * with sound 38; for any other, with dat_1726d4 set, it calls 0x1394ad and
 * gives it no speed here. */
void sub_12ba66(int weapon)
{
    int i;

    i = 0;
    if (dat_33706a.field_110c[i].field_00 != 0)
        return;
    dat_33706a.field_110c[i].field_20 = weapon;
    if (WORM.field_30 == 1)
        dat_33706a.field_110c[i].field_00 = WORM.field_18 + 0xc00;
    else
        dat_33706a.field_110c[i].field_00 = WORM.field_18 - 0xc00;
    dat_33706a.field_110c[i].field_04 = WORM.field_1c - 0x1800;
    dat_33706a.field_110c[i].field_1c = dat_33706a.field_189a;
    if (weapon == 4)
        dat_33706a.field_1aa6 = 125;
    if (weapon == 11) {
        if (WORM.field_30 == 1)
            dat_33706a.field_110c[i].field_00 = WORM.field_18 + 0x600;
        else
            dat_33706a.field_110c[i].field_00 = WORM.field_18 - 0x600;
        dat_33706a.field_110c[i].field_04 = WORM.field_1c - 0x800;
        dat_33706a.field_110c[i].field_10 =
            (dat_33706a.field_188a - 15) * dat_33706a.field_188e * 64 / 256;
        dat_33706a.field_110c[i].field_14 =
            -((dat_33706a.field_188a - 15) * dat_33706a.field_1892 * 64 / 256);
        if (dat_33706a.field_110c[i].field_10 > 0)
            dat_33706a.field_110c[i].field_18 = dat_201db0[194] + 64;
        else
            dat_33706a.field_110c[i].field_18 = dat_26edf0[194] + 64;
        dat_33706a.field_1a1a = 0;
        dat_33706a.field_110c[i].field_1c = 250;
        sub_13b472(38, sub_1183b9(dat_33706a.field_110c[i].field_00), 255,
                   dat_33706a.field_1876);
    } else {
        dat_33706a.field_110c[i].field_18 = dat_201db0[310] + 240;
        if (dat_1726d4 != 0) {
            sub_1394ad(i);
        } else {
            dat_33706a.field_110c[i].field_10 =
                (dat_33706a.field_188a - 15) * dat_33706a.field_188e * 349
                / 256;
            dat_33706a.field_110c[i].field_14 =
                -((dat_33706a.field_188a - 15) * dat_33706a.field_1892 * 349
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
 * current worm's field_70, and five pieces (0x12b558) from the point. */
void sub_12c8b6(int x, int y)
{
    sub_12b335((x - 12) * 512, (y - 24) * 512, 56, WORM.field_70, 0);
    sub_12b558(x * 512, y * 512);
}

/* 0x12c8fa: as 0x12c8b6, with 0x12b5c2's pieces. */
void sub_12c8fa(int x, int y)
{
    sub_12b335((x - 12) * 512, (y - 24) * 512, 56, WORM.field_70, 0);
    sub_12b5c2(x * 512, y * 512);
}

/* 0x12c93e: as 0x12c8b6, of strength 23, with 30 and 10 as the other
 * arguments and 0x12b4f5's pieces. */
void sub_12c93e(int x, int y)
{
    sub_12b335((x - 12) * 512, (y - 24) * 512, 23, 30, 10);
    sub_12b4f5(x * 512, y * 512);
}

/* 0x12c977: clears the current worm's field_50 and field_3c and field_18ce,
 * sets field_1b16 and starts an explosion of strength 75. */
void sub_12c977(int x, int y)
{
    WORM.field_50 = 0;
    WORM.field_3c = 0;
    dat_33706a.field_1b16 = 1;
    dat_33706a.field_18ce = 0;
    sub_12b335((x - 24) * 512, (y - 24) * 512, 75, WORM.field_70, 2);
}

/* 0x12c9dc: for entry n of field_110c: for each worm in play less than 128
 * pixels from it, notes the worm in dat_35b8dc, the entry's x in dat_35b8f8,
 * and its field_1c less 33 in field_1aba. */
void sub_12c9dc(int n)
{
    int i, x, y, dx, dy;

    x = dat_33706a.field_110c[n].field_00;
    y = dat_33706a.field_110c[n].field_04;
    for (i = 0; i < 16; i++) {
        if (dat_33706a.field_04d8[i].field_18 != 0) {
            dx = (dat_33706a.field_04d8[i].field_18 - x) / 512;
            dy = (dat_33706a.field_04d8[i].field_1c - y) / 512;
            if (dx * dx + dy * dy < 0x4000) {
                dat_35b8dc = i;
                dat_35b8f8 = x;
                dat_33706a.field_1aba =
                    dat_33706a.field_110c[n].field_1c - 33;
            }
        }
    }
}

/* 0x12ca71: the tick of the shot 0x12ba66 starts, entry 0 of field_110c.
 * First counts field_1aba down and plays one of sounds 16, 23 and 31 when it
 * reaches 0. Then moves the shot, with field_1952 added to its speed down
 * (gravity, inferred); it bounces off what it hits (0x12c038, weapon 4 noting
 * a hard one in field_1a1a, which sets its picture); when its count at
 * field_1c reaches 0 its weapon says what happens, and off the landscape's
 * bottom or sides it is dropped. The loops over one entry are what leaves i
 * and the entry's offset apart, as in the original. */
void sub_12ca71(void)
{
    int i, kind, x, y, old_x, old_y, vx, vy, out1, out0, hit;

    if (dat_33706a.field_1aba != 0 && --dat_33706a.field_1aba == 0) {
        kind = sub_128021(0, 2);
        if (kind == 0)
            sub_13b472(16, sub_1183b9(dat_35b8f8), 255, dat_35b8dc);
        if (kind == 1)
            sub_13b472(23, sub_1183b9(dat_35b8f8), 255, dat_35b8dc);
        if (kind == 2)
            sub_13b472(31, sub_1183b9(dat_35b8f8), 255, dat_35b8dc);
    }
    for (i = 0; i < 1; i++) {
        if (dat_33706a.field_110c[i].field_00 != 0) {
            dat_33706a.field_110c[i].field_0c =
                dat_33706a.field_110c[i].field_04;
            dat_33706a.field_110c[i].field_08 =
                dat_33706a.field_110c[i].field_00;
            dat_33706a.field_110c[i].field_00 +=
                dat_33706a.field_110c[i].field_10;
            dat_33706a.field_110c[i].field_04 +=
                dat_33706a.field_110c[i].field_14;
            if (dat_1726d4 != 0) {
                dat_33706a.field_110c[i].field_14 =
                    dat_33706a.field_110c[i].field_14
                    + dat_33706a.field_1952;
            } else if (dat_33706a.field_110c[i].field_14 < 0x4000
                       && (dat_33706a.field_110c[i].field_14 != 0
                           || dat_33706a.field_110c[i].field_10 != 0)) {
                dat_33706a.field_110c[i].field_14 =
                    (dat_33706a.field_110c[i].field_14
                     + dat_33706a.field_1952)
                    | 1;
            }
            x = dat_33706a.field_110c[i].field_00 / 512;
            y = dat_33706a.field_110c[i].field_04 / 512;
            old_x = dat_33706a.field_110c[i].field_08 / 512;
            old_y = dat_33706a.field_110c[i].field_0c / 512;
            dat_33706a.field_110c[i].field_1c--;
            if (dat_33706a.field_110c[i].field_20 == 11) {
                if ((dat_33706a.field_110c[i].field_1c & 0xf) == 0)
                    sub_13b472(29, sub_1183b9(x << 9), 48,
                               dat_33706a.field_1876);
                dat_33706a.field_1b12 = 50;
                hit = sub_12a406(dat_33706a.field_1876, &x, &y,
                                 old_x, old_y, &out1, &out0);
            } else {
                sub_12ae82(x, y, dat_33706a.field_110c[i].field_10,
                           dat_33706a.field_110c[i].field_14);
                if (y > 8)
                    hit = sub_12a406(dat_33706a.field_1876, &x, &y,
                                     old_x, old_y, &out1, &out0);
                else
                    hit = 0;
            }
            if (dat_33706a.field_1aba == 0 && dat_35b8f8 == 0
                && dat_33706a.field_110c[i].field_10 == 0
                && dat_33706a.field_110c[i].field_14 == 0
                && dat_33706a.field_110c[i].field_1c > 37
                && dat_33706a.field_110c[i].field_20 == 4)
                sub_12c9dc(i);
            if (dat_33706a.field_1a1a != 0) {
                if (dat_33706a.field_1a1a > 0) {
                    dat_33706a.field_1a1a--;
                    dat_33706a.field_110c[i].field_18 = dat_201db0[310] + 272;
                    dat_33706a.field_1a12 = 0;
                    dat_33706a.field_1a16 = -1;
                } else if (dat_33706a.field_1a1a < 0) {
                    dat_33706a.field_1a1a++;
                    dat_33706a.field_110c[i].field_18 = dat_201db0[310] + 280;
                    dat_33706a.field_1a12 = -1;
                    dat_33706a.field_1a16 = 1;
                }
                if (dat_33706a.field_1a1a == 0) {
                    dat_33706a.field_110c[i].field_18 = dat_201db0[310] + 240;
                    dat_33706a.field_1a12 = 0;
                    dat_33706a.field_1a16 = 0;
                }
            }
            if (hit != 0) {
                dat_33706a.field_110c[i].field_00 = x << 9;
                dat_33706a.field_110c[i].field_04 = y << 9;
                vx = dat_33706a.field_110c[i].field_10;
                vy = dat_33706a.field_110c[i].field_14;
                sub_12c038(x, y, &vx, &vy, dat_33706a.field_199a);
                if (dat_33706a.field_110c[i].field_20 == 11) {
                    vx /= 2;
                    vy /= 2;
                    dat_33706a.field_110c[i].field_00 += vx;
                    dat_33706a.field_110c[i].field_04 += vy;
                    dat_33706a.field_110c[i].field_10 = vx;
                    dat_33706a.field_110c[i].field_14 = vy;
                } else {
                    dat_33706a.field_110c[i].field_00 += vx;
                    dat_33706a.field_110c[i].field_04 += vy;
                    if (dat_33706a.field_110c[i].field_20 == 4) {
                        if (dat_33706a.field_110c[i].field_10 != vx
                            && abs(vx) > 256)
                            dat_33706a.field_1a1a = 4;
                        if (dat_33706a.field_110c[i].field_14 != vy
                            && abs(vy) > 256)
                            dat_33706a.field_1a1a = -4;
                    }
                    dat_33706a.field_110c[i].field_10 = vx;
                    dat_33706a.field_110c[i].field_14 = vy;
                }
            }
            if (dat_33706a.field_110c[i].field_1c <= 0) {
                if (dat_33706a.field_110c[i].field_20 == 54)
                    sub_12c8b6(x, y);
                else if (dat_33706a.field_110c[i].field_20 == 67)
                    sub_12c8fa(x, y);
                else if (dat_33706a.field_110c[i].field_20 == 36)
                    sub_12c93e(x, y);
                else if (dat_33706a.field_110c[i].field_20 == 11)
                    sub_12c977(x, y);
                else if (dat_33706a.field_0f98[dat_33706a.field_1876 / 4]
                             .field_00 != 0)
                    sub_12b335((x - 24) << 9, (y - 24) << 9, 75,
                               WORM.field_70 * 2, 2);
                else
                    sub_12b335((x - 16) << 9, (y - 24) << 9, 45,
                               WORM.field_70, 5);
                dat_33706a.field_110c[i].field_00 = 0;
            }
            if (y > 382 || (uint32_t)x > 960) {
                if ((dat_33706a.field_110c[i].field_20 == 4
                     || dat_33706a.field_110c[i].field_20 == 36)
                    && sub_128021(0, 4) == 0)
                    sub_13b472(41, sub_1183b9(x << 9), 128,
                               dat_33706a.field_1876);
                else if (y > 382)
                    sub_129e61(x << 9, 128);
                dat_33706a.field_110c[i].field_00 = 0;
                if (dat_33706a.field_110c[i].field_20 == 11) {
                    WORM.field_50 = 0;
                    WORM.field_3c = 0;
                    dat_33706a.field_1b16 = 1;
                    dat_33706a.field_18ce = 0;
                }
            }
        }
    }
}

/* 0x12d03b: draws the shot, entry 0 of field_110c: for weapon 11 one of the
 * pictures from field_18 on, 16 apart, chosen by the count at field_1c,
 * 16 by 13; for others the 6 by 6 picture, moved by field_1a12 and
 * field_1a16. Differs only in the distances of its two jumps to the call in
 * 0x12b6be, which depend on the lengths of the functions between. */
void sub_12d03b(void)
{
    int i, frame, x;

    for (i = 0; i < 1; i++) {
        if (dat_33706a.field_110c[i].field_00 != 0) {
            if (dat_33706a.field_110c[i].field_20 == 11) {
                frame = 8 - dat_33706a.field_110c[i].field_1c / 50 * 2
                        + (dat_33706a.field_110c[i].field_1c / 4 & 1);
                if (frame < 0)
                    frame += 2;
                x = dat_33706a.field_110c[i].field_00 / 512;
                if (dat_33706a.field_110c[i].field_18
                    == dat_26edf0[194] + 64)
                    x -= 14;
                sub_118076(dat_33706a.field_110c[i].field_18 + frame * 16, x,
                           dat_33706a.field_110c[i].field_04 / 512 - 11, 16,
                           13);
            } else {
                sub_118076(dat_33706a.field_110c[i].field_18,
                           dat_33706a.field_110c[i].field_00 / 512
                               + dat_33706a.field_1a12,
                           dat_33706a.field_110c[i].field_04 / 512 - 3
                               + dat_33706a.field_1a16,
                           6, 6);
            }
        }
    }
}

/* 0x12d136: starts what the current worm sends off with `weapon` as entry 0 of
 * field_0fc8, if that is free: 0 and 2 are shot along the aim with the
 * strength field_188a, 1 with a fixed one, 34 goes level the way the worm
 * faces, and 56 flies fast along the aim, which it sets anew. With dat_1726d4
 * set, 0 and 1 are given to 0x13950f and 0x1395ad. */
void sub_12d136(int weapon)
{
    int i, facing;

    i = 0;
    if (dat_33706a.field_0fc8[i].field_00 != 0)
        return;
    dat_33706a.field_0fc8[i].field_00 = WORM.field_20;
    dat_33706a.field_0fc8[i].field_04 = WORM.field_24 - 0xa00;
    if (WORM.field_30 > 0)
        dat_33706a.field_0fc8[i].field_00 += 0x600;
    else
        dat_33706a.field_0fc8[i].field_00 -= 0xa00;
    dat_33706a.field_0fc8[i].field_00 += dat_33706a.field_188e * 0xc00 / 30;
    dat_33706a.field_0fc8[i].field_04 -= dat_33706a.field_1892 * 0xc00 / 30;
    dat_33706a.field_0fc8[i].field_1c = weapon;
    dat_33706a.field_0fc8[i].field_20 = 32;
    switch (weapon) {
    case 0:
        dat_33706a.field_0fc8[i].field_18 = dat_201db0[325];
        if (dat_1726d4 != 0) {
            sub_13950f(i);
        } else {
            dat_33706a.field_0fc8[i].field_10 =
                (dat_33706a.field_188a - 15) * dat_33706a.field_188e * 349
                / 256;
            dat_33706a.field_0fc8[i].field_14 =
                -((dat_33706a.field_188a - 15) * dat_33706a.field_1892 * 349
                  / 256);
            dat_33706a.field_0fc8[i].field_00 -=
                dat_33706a.field_0fc8[i].field_10 * 2 / 3;
            dat_33706a.field_0fc8[i].field_04 -=
                dat_33706a.field_0fc8[i].field_14 * 2 / 3;
        }
        dat_33706a.field_1aa6 = 75;
        break;
    case 2:
        dat_33706a.field_0fc8[i].field_04 -= 0x400;
        dat_33706a.field_0fc8[i].field_18 = dat_201db0[325];
        dat_33706a.field_0fc8[i].field_10 =
            (dat_33706a.field_188a - 15) * dat_33706a.field_188e * 349 / 256;
        dat_33706a.field_0fc8[i].field_14 =
            -((dat_33706a.field_188a - 15) * dat_33706a.field_1892 * 349
              / 256);
        dat_33706a.field_1aa6 = 75;
        dat_33706a.field_194a = 1;
        dat_33706a.field_0fc8[i].field_00 -=
            dat_33706a.field_0fc8[i].field_10 / 2;
        dat_33706a.field_0fc8[i].field_04 -=
            dat_33706a.field_0fc8[i].field_14 / 2;
        break;
    case 1:
        dat_33706a.field_0fc8[i].field_10 = dat_33706a.field_188e * 400;
        dat_33706a.field_0fc8[i].field_14 = -(dat_33706a.field_1892 * 400);
        dat_33706a.field_0fc8[i].field_04 += 0x200;
        if (dat_1726d4 != 0)
            sub_1395ad(i);
        dat_33706a.field_1aa6 = 24;
        sub_13b472(13, sub_1183b9(dat_33706a.field_0fc8[i].field_00), 255,
                   dat_33706a.field_1876);
        break;
    case 56:
        dat_172218 = 0;
        dat_33706a.field_0fc8[i].field_18 = dat_201db0[310] + 240;
        facing = WORM.field_30;
        if (facing == 0)
            facing = -1;
        dat_33706a.field_1892 =
            dat_1658af[dat_33706a.field_1896 & 0xff] * 30 / 0x10000;
        dat_33706a.field_188e =
            dat_1658af[(dat_33706a.field_1896 + 64) & 0xff] * 30 / 0x10000
            * facing;
        dat_33706a.field_0fc8[i].field_10 = dat_33706a.field_188e * 150;
        dat_33706a.field_0fc8[i].field_14 = -(dat_33706a.field_1892 * 150);
        sub_13b472(13, sub_1183b9(dat_33706a.field_0fc8[i].field_00), 32,
                   dat_33706a.field_1876);
        break;
    case 34:
        dat_33706a.field_0fc8[i].field_00 = WORM.field_20;
        if (WORM.field_30 > 0)
            dat_33706a.field_0fc8[i].field_00 += 0x600;
        else
            dat_33706a.field_0fc8[i].field_00 -= 0xa00;
        if (WORM.field_30 >= 0) {
            dat_33706a.field_0fc8[i].field_18 = dat_201db0[441] + 192;
            dat_33706a.field_0fc8[i].field_00 -= 0x400;
            dat_33706a.field_0fc8[i].field_10 = 0x600;
        } else {
            dat_33706a.field_0fc8[i].field_18 = dat_201db0[432] + 192;
            dat_33706a.field_0fc8[i].field_00 += 0x400;
            dat_33706a.field_0fc8[i].field_10 = -0x600;
        }
        dat_33706a.field_0fc8[i].field_20 = 20;
        dat_33706a.field_0fc8[i].field_04 = WORM.field_24 - 0x600;
        dat_33706a.field_0fc8[i].field_14 = 0;
        break;
    }
}

/* 0x12d608: starts a bullet (inferred) in the first free one of entries 0 to 7
 * of field_0fc8, from the current worm along the aim turned by a random
 * -2 to 2 of 256, or -4 to 4 for a weapon other than 39. */
void sub_12d608(void)
{
    int i = 0, spread, up, along;

    for (; i < 8; i++) {
        if (dat_33706a.field_0fc8[i].field_00 == 0) {
            dat_33706a.field_0fc8[i].field_00 = WORM.field_20;
            dat_33706a.field_0fc8[i].field_04 = WORM.field_24 - 0xa00;
            if (WORM.field_30 > 0)
                dat_33706a.field_0fc8[i].field_00 += 0x600;
            else
                dat_33706a.field_0fc8[i].field_00 -= 0xa00;
            dat_33706a.field_0fc8[i].field_00 +=
                dat_33706a.field_188e * 0xc00 / 30;
            dat_33706a.field_0fc8[i].field_04 +=
                -(dat_33706a.field_1892 * 0xc00) / 30;
            dat_33706a.field_0fc8[i].field_04 += 0x200;
            dat_33706a.field_0fc8[i].field_1c = WORM.field_48;
            dat_33706a.field_0fc8[i].field_20 = 0;
            if (WORM.field_48 == 39)
                spread = sub_128021(-2, 2);
            else
                spread = sub_128021(-4, 4);
            up = dat_1658af[(dat_33706a.field_1896 + spread) & 0xff] * 30
                 / 0x10000;
            along = dat_1658af[(dat_33706a.field_1896 + 64 + spread) & 0xff]
                    * 30 / 0x10000;
            dat_33706a.field_0fc8[i].field_10 = along * WORM.field_30 * 400;
            dat_33706a.field_0fc8[i].field_14 = -(up * 400);
            if (dat_1726d4 != 0)
                sub_1395ad(i);
            i = 8;
        }
    }
}

/* 0x12d7b6: while field_1926 is not 0, counts it down: starts a bullet every
 * third call, every sixth for weapon 39, and plays sound 21 every second or
 * fourth one. When it gets to 0, field_18ce is cleared. */
void sub_12d7b6(void)
{
    if (dat_33706a.field_1926 != 0) {
        dat_33706a.field_1926--;
        if (WORM.field_48 == 39) {
            if (dat_33706a.field_1926 % 6 == 0)
                sub_12d608();
            if ((dat_33706a.field_1926 & 3) == 3)
                sub_13b472(21, sub_118357(dat_33706a.field_1876), 255,
                           dat_33706a.field_1876);
        } else {
            if (dat_33706a.field_1926 % 3 == 0)
                sub_12d608();
            if (dat_33706a.field_1926 % 2 == 1)
                sub_13b472(21, sub_118357(dat_33706a.field_1876), 255,
                           dat_33706a.field_1876);
        }
        if (dat_33706a.field_1926 == 0)
            dat_33706a.field_18ce = 0;
    }
}

/* 0x12d870: whether a worm other than the current one is in a box: a worm
 * whose x is not 0 and whose field_04 and field_38 are 0. Stops at the first
 * and leaves its number in field_18be. */
int sub_12d870(int x, int y, int width, int height)
{
    int i, left = -0x1000 - width / 2, dx;
    int top = -0x200 - height / 2;
    int hit = 0, dy;
    int bottom = height + 0x1400;
    int right = width + 0x2000;

    for (i = 0; i < 16 && !hit; i++) {
        if (dat_33706a.field_04d8[i].field_18 != 0
            && i != dat_33706a.field_1876
            && dat_33706a.field_04d8[i].field_38 == 0
            && dat_33706a.field_04d8[i].field_04 == 0) {
            dx = dat_33706a.field_04d8[i].field_18 - left - x;
            dy = dat_33706a.field_04d8[i].field_1c - top - y;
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
                    dat_33706a.field_18be = i;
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
        if (dat_33706a.field_04d8[i].field_18 != 0) {
            dx = dat_33706a.field_04d8[i].field_18 - left - x;
            dy = dat_33706a.field_04d8[i].field_1c - top - y;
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
                    dat_33706a.field_18be = i;
                else
                    hit = 0;
                if (dat_172254 != 0 && hit != 0 && i != dat_33706a.field_1876)
                    hit = 0;
            }
        }
    }
    return hit;
}

/* 0x12da8b: whether the entry of field_1768, if its x is not 0, is in a box.
 * If it is, leaves the current worm's number in field_18be. Returns 2 or 0. */
int sub_12da8b(int x, int y, int width, int height)
{
    int left = -0x1000 - width / 2;
    int top = -0x200 - height / 2;
    int hit = 0, dx, dy;

    if (dat_33706a.field_1768[0].field_00 != 0) {
        dx = dat_33706a.field_1768[0].field_00 - left - x;
        dy = dat_33706a.field_1768[0].field_04 - top - y;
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
                dat_33706a.field_18be = dat_33706a.field_1876;
            else
                hit = 0;
        }
    }
    return hit;
}

/* 0x12db38: adds field_1952 to entry n's downward speed and a pull from
 * field_18aa to its speed across, and chooses one of 16 pictures by the
 * direction. */
void sub_12db38(int n)
{
    int across, turn;

    dat_33706a.field_0fc8[n].field_14 += dat_33706a.field_1952;
    dat_33706a.field_0fc8[n].field_10 +=
        dat_33706a.field_18aa * 10 / 16 * 512 / 75;
    across = abs(dat_33706a.field_0fc8[n].field_10);
    if (across == 0)
        across = 1;
    turn = dat_33706a.field_0fc8[n].field_14 * 2 / across;
    if (turn > 4)
        turn = 4;
    if (turn < -4)
        turn = -4;
    if (dat_33706a.field_0fc8[n].field_10 <= 0)
        turn = -turn;
    else
        turn += 8;
    dat_33706a.field_0fc8[n].field_18 = dat_201db0[325] + (turn & 15) * 16;
}

/* 0x12dc03: the greater of the two magnitudes. */
int sub_12dc03(int a, int b)
{
    if (abs(a) > abs(b))
        return abs(a);
    return abs(b);
}

/* 0x12dc2b: counts field_194a, and while the count is from 26 to 249 turns
 * entry n's speed towards (field_192a, field_192e), with neither part beyond
 * 8 pixels. At other counts it adds field_1952 to the downward speed. Then
 * chooses the picture as 0x12db38 does. Its float constants are the
 * compiler's own, which bytematch.py does not check (UNVERIFIED); they are
 * those at 0x161994-0x1619a8. */
void sub_12dc2b(int n)
{
    int x = dat_33706a.field_0fc8[n].field_00 / 512;
    int y = dat_33706a.field_0fc8[n].field_04 / 512;
    int across, turn;

    dat_33706a.field_194a++;
    if (dat_33706a.field_194a > 25 && dat_33706a.field_194a < 250) {
        float distance, vx, vy, dx, dy;

        vx = dat_33706a.field_0fc8[n].field_10 * (1.0f / 512);
        vy = dat_33706a.field_0fc8[n].field_14 * (1.0f / 512);
        dx = dat_33706a.field_192a - x;
        dy = dat_33706a.field_192e - y;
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
            dat_33706a.field_0fc8[n].field_10 = (int)(vx * 512.0f);
            dat_33706a.field_0fc8[n].field_14 = (int)(limit_y * 512.0f);
        }
    } else {
        dat_33706a.field_0fc8[n].field_14 += dat_33706a.field_1952;
    }
    across = abs(dat_33706a.field_0fc8[n].field_10);
    if (across == 0)
        across = 1;
    turn = dat_33706a.field_0fc8[n].field_14 * 2 / across;
    if (turn > 4)
        turn = 4;
    if (turn < -4)
        turn = -4;
    if (dat_33706a.field_0fc8[n].field_10 <= 0)
        turn = -turn;
    else
        turn += 8;
    dat_33706a.field_0fc8[n].field_18 = dat_201db0[325] + (turn & 15) * 16;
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

/* 0x12df80: calls 0x12d7b6, counts field_1aa6 down, then moves the eight shots
 * of field_0fc8 and does what each runs into. An entry whose x is 0 is not in
 * use; field_1c is its kind. Below row 16 it walks along the step just taken
 * to the first solid point or what 0x12a406 finds, and (hit_x, hit_y) is where
 * that is. 0x129e1b takes a worm's number and is passed the shot's. */
void sub_12df80(void)
{
    int i, x, y, old_x, old_y, hit, replayed, hit_x, hit_y;

    sub_12d7b6();
    if (dat_33706a.field_1aa6 > 0)
        dat_33706a.field_1aa6--;
    for (i = 0; i < 8; i++) {
        if (dat_33706a.field_0fc8[i].field_00 != 0) {
            dat_33706a.field_0fc8[i].field_08 =
                dat_33706a.field_0fc8[i].field_00;
            dat_33706a.field_0fc8[i].field_0c =
                dat_33706a.field_0fc8[i].field_04;
            dat_33706a.field_0fc8[i].field_00 +=
                dat_33706a.field_0fc8[i].field_10;
            dat_33706a.field_0fc8[i].field_04 +=
                dat_33706a.field_0fc8[i].field_14;
            if (dat_33706a.field_0fc8[i].field_1c == 0)
                sub_12db38(i);
            else if (dat_33706a.field_0fc8[i].field_1c == 2)
                sub_12dc2b(i);
            old_x = dat_33706a.field_0fc8[i].field_08 / 512;
            old_y = dat_33706a.field_0fc8[i].field_0c / 512;
            x = dat_33706a.field_0fc8[i].field_00 / 512;
            y = dat_33706a.field_0fc8[i].field_04 / 512 - 1;
            dat_33706a.field_0fc8[i].field_20--;
            if (dat_33706a.field_0fc8[i].field_1c == 0
                || dat_33706a.field_0fc8[i].field_1c == 2) {
                y++;
                sub_12ae82(x, y, dat_33706a.field_0fc8[i].field_10,
                           dat_33706a.field_0fc8[i].field_14);
            }
            if (y > 16) {
                replayed = sub_13956d(&x, &y, &hit_x, &hit_y);
                hit = replayed
                      | sub_12a406(dat_33706a.field_1876, &x, &y, old_x, old_y,
                                   &hit_x, &hit_y);
            } else {
                hit = 0;
                if (dat_33706a.field_0fc8[i].field_1c == 1
                    || dat_33706a.field_0fc8[i].field_1c == 39
                    || dat_33706a.field_0fc8[i].field_1c == 47)
                    dat_33706a.field_0fc8[i].field_00 = 0;
            }
            if (dat_33706a.field_0fc8[i].field_1c == 34) {
                if (sub_12d870(dat_33706a.field_0fc8[i].field_00 + 0x400,
                               dat_33706a.field_0fc8[i].field_04 + 0x400,
                               0x1000, 0x1000)) {
                    dat_33706a.field_04d8[dat_33706a.field_18be].field_30 =
                        WORM.field_30;
                    dat_33706a.field_04d8[dat_33706a.field_18be].field_10 =
                        WORM.field_30 * 1331;
                    dat_33706a.field_04d8[dat_33706a.field_18be].field_14 =
                        -0x300;
                    dat_33706a.field_04d8[dat_33706a.field_18be].field_1c -=
                        0x200;
                    dat_33706a.field_04d8[dat_33706a.field_18be].field_38 = 1;
                    hit = 1;
                    sub_11f494(dat_33706a.field_18be, WORM.field_70);
                    dat_33706a.field_0fc8[i].field_00 = 0;
                    sub_13b472(11, sub_118357(dat_33706a.field_18be), 255,
                               dat_33706a.field_18be);
                }
                sub_12f20d(dat_33706a.field_0fc8[i].field_00 - 0x400,
                           dat_33706a.field_0fc8[i].field_04 - 0x400, 16);
                if (dat_33706a.field_1996 != 0)
                    dat_33706a.field_0fc8[i].field_00 = 0;
            }
            if (dat_33706a.field_0fc8[i].field_1c == 56) {
                int dx, dy;

                dat_33706a.field_19aa = dat_33706a.field_0fc8[i].field_00;
                dat_33706a.field_19ae = dat_33706a.field_0fc8[i].field_04;
                dx = (dat_33706a.field_19aa - WORM.field_18) / 512;
                dy = (dat_33706a.field_19ae - WORM.field_1c) / 512;
                dx *= dx;
                dy *= dy;
                if (dx + dy > 150 * 150 || dat_33706a.field_19ae < 8
                    || dat_33706a.field_19ae > 0x2f400
                    || dat_33706a.field_19aa > 0x78000
                    || dat_33706a.field_19aa < 0x200) {
                    dat_172224 = 25;
                    dat_33706a.field_193a = 1;
                    dat_33706a.field_0fc8[i].field_00 = 0;
                    dat_33706a.field_19aa = 0;
                    dat_33706a.field_19ae = 0;
                    dat_33706a.field_19a2 = 0;
                    dat_33706a.field_19a6 = 0;
                    dat_33706a.field_199e = 0;
                    dat_33706a.field_18ce = 1;
                    sub_11a93d();
                } else if (hit != 0) {
                    dat_33706a.field_19aa = hit_x << 9;
                    dat_33706a.field_19ae = hit_y << 9;
                    sub_1327ba();
                }
            }
            if (hit != 0
                || (dat_33706a.field_0fc8[i].field_1c == 34
                    && dat_33706a.field_0fc8[i].field_20 == 0)) {
                if (dat_33706a.field_0fc8[i].field_1c == 34) {
                    dat_33706a.field_18ea = (x + 4) << 9;
                    dat_33706a.field_18ee = (y + 1) << 9;
                    dat_33706a.field_18f2 = 1;
                    if (dat_33706a.field_0fc8[i].field_10 > 0)
                        dat_33706a.field_18f6 = dat_201db0[441] + 208;
                    else
                        dat_33706a.field_18f6 = dat_201db0[432] + 208;
                } else if (dat_33706a.field_0fc8[i].field_1c == 39
                           || dat_33706a.field_0fc8[i].field_1c == 47) {
                    if (dat_33706a.field_1926 != 0) {
                        int solid;

                        if (dat_33706a.field_195e == 0) {
                            dat_33706a.field_195e = hit_x;
                            dat_33706a.field_1962 = hit_y;
                        }
                        dat_33706a.field_1864 = 0;
                        solid = SOLID(hit_x, hit_y);
                        dat_33706a.field_1864 = 0xffff;
                        sub_13020c(x << 9, y << 9,
                                   dat_33706a.field_0fc8[i].field_10,
                                   dat_33706a.field_0fc8[i].field_14, solid);
                    }
                } else if (dat_33706a.field_0fc8[i].field_1c == 1) {
                    int solid;

                    dat_33706a.field_1864 = 0;
                    solid = SOLID(hit_x, hit_y);
                    dat_33706a.field_1864 = 0xffff;
                    sub_13009b(hit_x << 9, hit_y << 9,
                               dat_33706a.field_0fc8[i].field_10,
                               dat_33706a.field_0fc8[i].field_14, solid);
                } else if (dat_33706a.field_0fc8[i].field_1c == 56) {
                    sub_12def3(dat_33706a.field_0fc8[i].field_08,
                               dat_33706a.field_0fc8[i].field_0c,
                               dat_33706a.field_0fc8[i].field_10);
                } else {
                    dat_33706a.field_1932 = 0;
                    hit_x -= dat_33706a.field_0fc8[i].field_10 / 1024;
                    hit_y -= dat_33706a.field_0fc8[i].field_14 / 1024;
                    sub_12b335((hit_x - 16) << 9, (hit_y - 24) << 9, 45,
                               WORM.field_70, 0);
                }
                dat_33706a.field_0fc8[i].field_00 = 0;
                dat_33706a.field_1b3a = 0;
            }
            if (y > 382 || x < 1 || x > 960) {
                if (dat_33706a.field_0fc8[i].field_1c == 0
                    && sub_128021(0, 4) == 0)
                    sub_13b472(41,
                               sub_1183b9(dat_33706a.field_0fc8[i].field_00),
                               128, dat_33706a.field_1876);
                else if ((dat_33706a.field_0fc8[i].field_1c == 0
                          || dat_33706a.field_0fc8[i].field_1c == 2)
                         && y > 382)
                    sub_129e1b(i, 128);
                dat_33706a.field_0fc8[i].field_00 = 0;
                dat_33706a.field_1b3a = 0;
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
        if (dat_33706a.field_0fc8[i].field_00 != 0
            && dat_33706a.field_0fc8[i].field_1c != 39
            && dat_33706a.field_0fc8[i].field_1c != 47
            && dat_33706a.field_0fc8[i].field_1c != 1)
            sub_118076(dat_33706a.field_0fc8[i].field_18,
                       dat_33706a.field_0fc8[i].field_00 / 512 - 2,
                       dat_33706a.field_0fc8[i].field_04 / 512 - 2, 16, 7);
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
                    x = dat_1d0f50[j].x / 512 - dat_33706a.field_1b22;
                    y = dat_1d0f50[j].y / 512 - dat_33706a.field_1b26;
                    x = (x << 16) / dat_33706a.field_1b1e;
                    y = (y << 16) / dat_33706a.field_1b1e;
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
 * about that is made from (dat_16f6f4, field_1aca, field_1ace). */
void sub_12e78f(int x, int y, int radius, int damage, int lower)
{
    int i, most = 0, near_own = 0, near_other = 0;
    int near_worm = dat_33706a.field_1876;
    int distance;

    if (radius > 50)
        x += radius / 2 * 7 * 512 / 10;
    else
        x += radius / 2 * 512;
    y += (radius / 2 + 6 + lower) * 512;
    i = 0;
    while (i < 16) {
        if (dat_33706a.field_04d8[i].field_18 != 0) {
            int amount, dx, dy;

            dx = (dat_33706a.field_04d8[i].field_18 - x) / 512;
            dy = (dat_33706a.field_04d8[i].field_1c - y) / 512;
            distance = dx * dx + dy * dy;
            if (distance < radius * radius) {
                int larger, push;

                dat_33706a.field_1860 = 1;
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
                if (i == dat_33706a.field_1876)
                    dat_33706a.field_1ab2 = 1;
                if (dat_17222c == 0) {
                    if (i / 4 == dat_33706a.field_187a)
                        dat_33706a.field_1ab6 = 1;
                    if (amount > dat_33706a.field_04d8[i].field_64)
                        amount = dat_33706a.field_04d8[i].field_64;
                    if (amount > dat_172230) {
                        most = i + 1;
                        dat_172230 = amount;
                        dat_172234 = dat_33706a.field_1aa6;
                        if (dat_33706a.field_1aa6 == 0 && amount > damage / 2)
                            dat_33706a.field_1aa2 = 1;
                    }
                }
                larger = sub_12dc03(dx, dy);
                if (larger == 0) {
                    larger = 512;
                    dy = -512;
                }
                dat_33706a.field_04d8[i].field_14 =
                    dat_33706a.field_04d8[i].field_14 / 2;
                dat_33706a.field_04d8[i].field_10 +=
                    push * dx * 512 / (larger * 16);
                dat_33706a.field_04d8[i].field_14 +=
                    (push * dy * 512 / (larger * 16)) | 1;
                if (dat_33706a.field_04d8[i].field_10 > 0)
                    dat_33706a.field_04d8[i].field_30 = 1;
                else
                    dat_33706a.field_04d8[i].field_30 = -1;
                if (!SOLID(dat_33706a.field_04d8[i].field_18 / 512,
                           dat_33706a.field_04d8[i].field_1c / 512 - 4))
                    dat_33706a.field_04d8[i].field_1c -= 0x200;
                dat_33706a.field_04d8[i].field_3c = 0;
                if (dat_33706a.field_04d8[i].field_38 == 0)
                    sub_13b472(sub_128021(0, 2) + 6, sub_118357(i), 255, i);
                dat_33706a.field_04d8[i].field_38 = 1;
                if (i == dat_33706a.field_1876) {
                    if (dat_33706a.field_193a == 2)
                        sub_132993();
                    if (dat_33706a.field_193e >= 2)
                        sub_134d25();
                    if (dat_33706a.field_04d8[i].field_48 == 31) {
                        dat_33706a.field_18fa = 0;
                        dat_33706a.field_1b3a = 0;
                        dat_33706a.field_188a = 16;
                    }
                    if (dat_33706a.field_18da != 0)
                        dat_33706a.field_188a = 16;
                    dat_33706a.field_18fa = 0;
                    dat_33706a.field_18da = 0;
                    dat_33706a.field_191a = 0;
                    dat_33706a.field_191e = 0;
                    dat_33706a.field_1926 = 0;
                    dat_33706a.field_19ca = 1;
                    if (dat_33706a.field_18ce > 0) {
                        dat_33706a.field_1a96 = 2;
                        dat_33706a.field_18ce = 0;
                        dat_33706a.field_199e = 1;
                    }
                }
            }
            if (distance > radius * radius
                && distance < (radius + 16) * (radius + 16)) {
                if (i / 4 == dat_33706a.field_187a)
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
        if (most - 1 == WORM.field_74) {
            dat_33706a.field_1ad2 = 1;
            WORM.field_74 = -1;
        }
    }
    if (dat_17222c == 0 && most == 0 && (near_other != 0 || near_own != 0)) {
        dat_17222c = -1;
        if (sub_128021(0, 3) == 0) {
            dat_16f6f4 = near_worm;
            dat_33706a.field_1aca = near_own;
            dat_33706a.field_1ace = near_other;
        }
    }
}

/* SOLID with the mask on the left of &, which 0x12ec91's registers show. */
#define SOLID_MASK_FIRST(x, y)                                            \
    ((y) > 0 && (uint32_t)(x) < 960 &&                                    \
     ((dat_2addb0[(y) * 960 + (x)] != 128) |                              \
      (dat_33706a.field_1864 & dat_196350[(y) / 2][(x) / 2])))

/* 0x12ec91: as 0x12e78f, for a hit. The centre is moved right by half the
 * radius and down by half the radius, lower and 3. The energy lost falls off
 * without 0x12e78f's factor of 235/256, may be 0, gets the extra tenth above
 * three quarters of damage, and does not set field_1aa2. With the current
 * worm's weapon 39 or 47, a worm whose field_68 is below 50 or 80 loses the
 * current worm's field_70 instead and others nothing. For weapons 6, 39 and 47
 * the throw goes by the side of the centre the worm is on, not by how far.
 * While field_1926 is not 0 the worm's speed is divided by an eighth of it (a
 * quarter with the theme 2), or by 1 if that is 0. The test for a worm just
 * beyond the radius stands inside the test for one within it, so near_own and
 * near_other stay 0. */
void sub_12ec91(int x, int y, int radius, int damage, int lower)
{
    int i, most, near_own, near_other;
    int near_worm;
    int distance, amount, slow;

    most = 0;
    near_other = 0;
    near_own = 0;
    near_worm = dat_33706a.field_1876;
    x += radius / 2 * 512;
    y += (radius / 2 + lower + 3) * 512;
    i = 0;
    while (i < 16) {
        if (dat_33706a.field_04d8[i].field_18 != 0) {
            int dx, dy;

            dx = (dat_33706a.field_04d8[i].field_18 - x) / 512;
            dy = (dat_33706a.field_04d8[i].field_1c - y) / 512;
            distance = dx * dx + dy * dy;
            if (distance < radius * radius) {
                int larger, push;

                dat_33706a.field_1860 = 1;
                amount = radius * radius - distance;
                amount = amount * damage / (radius * radius);
                if (amount > damage * 3 / 4)
                    amount += damage / 10;
                if (WORM.field_48 == 39) {
                    if (dat_33706a.field_04d8[i].field_68 >= 50)
                        amount = 0;
                    else
                        amount = WORM.field_70;
                }
                if (WORM.field_48 == 47) {
                    if (dat_33706a.field_04d8[i].field_68 >= 80)
                        amount = 0;
                    else
                        amount = WORM.field_70;
                }
                if (amount > damage)
                    amount = damage;
                if (WORM.field_48 == 6 || WORM.field_48 == 39
                    || WORM.field_48 == 47) {
                    if (dat_33706a.field_04d8[i].field_18 - x >= 0)
                        dx = radius * 512;
                    else
                        dx = -radius * 512;
                    if (dat_33706a.field_04d8[i].field_1c - y >= 0)
                        dy = radius * 512;
                    else
                        dy = -radius * 512;
                    push = 30;
                } else {
                    push = amount;
                }
                sub_11f494(i, amount);
                if (i == dat_33706a.field_1876)
                    dat_33706a.field_1ab2 = 1;
                if (dat_17222c == 0) {
                    if (i / 4 == dat_33706a.field_187a)
                        dat_33706a.field_1ab6 = 1;
                    if (amount > dat_33706a.field_04d8[i].field_64)
                        amount = dat_33706a.field_04d8[i].field_64;
                    if (amount > dat_172230) {
                        most = i + 1;
                        dat_172230 = amount;
                        dat_172234 = dat_33706a.field_1aa6;
                    }
                }
                larger = sub_12dc03(dx, dy) / 512;
                if (larger == 0) {
                    larger = 1;
                    dy = -512;
                }
                dat_33706a.field_04d8[i].field_14 =
                    dat_33706a.field_04d8[i].field_14 / 2;
                dat_33706a.field_04d8[i].field_10 += push * dx / (larger * 20);
                dat_33706a.field_04d8[i].field_14 +=
                    (push * dy / (larger * 20)) | 1;
                if (dat_33706a.field_04d8[i].field_10 > 0)
                    dat_33706a.field_04d8[i].field_30 = 1;
                else
                    dat_33706a.field_04d8[i].field_30 = -1;
                if (!SOLID_MASK_FIRST(dat_33706a.field_04d8[i].field_18 / 512,
                                      dat_33706a.field_04d8[i].field_1c / 512
                                      - 4))
                    dat_33706a.field_04d8[i].field_1c -= 0x200;
                dat_33706a.field_04d8[i].field_3c = 0;
                if (dat_33706a.field_1926 != 0) {
                    if (dat_3354d0 == 2)
                        slow = dat_33706a.field_1926 / 4;
                    else
                        slow = dat_33706a.field_1926 / 8;
                    if (slow == 0)
                        slow = 1;
                    dat_33706a.field_04d8[i].field_10 /= slow;
                    dat_33706a.field_04d8[i].field_14 /= slow;
                }
                if (dat_33706a.field_04d8[i].field_38 == 0)
                    sub_13b472(sub_128021(0, 2) + 6, sub_118357(i), 255, i);
                dat_33706a.field_04d8[i].field_38 = 1;
                if (i == dat_33706a.field_1876) {
                    if (dat_33706a.field_193a == 2)
                        sub_132993();
                    if (dat_33706a.field_193e >= 2)
                        sub_134d25();
                    if (dat_33706a.field_04d8[i].field_48 == 31) {
                        dat_33706a.field_18fa = 0;
                        dat_33706a.field_1b3a = 0;
                        dat_33706a.field_188a = 16;
                    }
                    dat_33706a.field_1926 = 0;
                    dat_33706a.field_19ca = 1;
                    if (dat_33706a.field_18ce > 0) {
                        dat_33706a.field_1a96 = 2;
                        dat_33706a.field_18ce = 0;
                        dat_33706a.field_199e = 1;
                    }
                }
                if (distance > radius * radius
                    && distance < (radius + 16) * (radius + 16)) {
                    if (i / 4 == dat_33706a.field_187a)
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
        if (most - 1 == WORM.field_74) {
            dat_33706a.field_1ad2 = 1;
            WORM.field_74 = -1;
        }
    }
    if (dat_17222c == 0 && most == 0 && (near_other != 0 || near_own != 0)) {
        dat_17222c = -1;
        if (sub_128021(0, 3) == 0) {
            dat_33706a.field_1aca = near_own;
            dat_33706a.field_1ace = near_other;
            dat_16f6f4 = near_worm;
        }
    }
}

/* Turned over for each piece made. */
extern int32_t dat_172258;

/* 0x12f20d: throws the entries of field_0118 whose position is within size
 * pixels of the middle of the size by size square at (x, y) away from it, the
 * nearer the harder, and sets field_1996 if there was one. */
void sub_12f20d(int x, int y, int size)
{
    int i, dx, dy, distance, push, larger;

    dat_33706a.field_1996 = 0;
    x += size / 2 * 512;
    y += size / 2 * 512;
    for (i = 0; i < 24; i++) {
        if (dat_33706a.field_0118[i].field_00 != 0) {
            dx = (dat_33706a.field_0118[i].field_00 - x) / 512;
            dy = (dat_33706a.field_0118[i].field_04 - y) / 512;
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
                dat_33706a.field_0118[i].field_10 =
                    dx * push * 512 / (larger * 16);
                dat_33706a.field_0118[i].field_14 =
                    dy * push * 512 / (larger * 16);
                dat_33706a.field_0118[i].field_04 -= 512;
                dat_33706a.field_1996 = 1;
            }
        }
    }
}

/* 0x12f32a: the same for the entries of field_0000, with a speed from each of
 * the two distances on its own. */
void sub_12f32a(int x, int y, int size)
{
    int i, dx, dy, push;

    x += size / 2 * 512;
    y += size / 2 * 512;
    for (i = 0; i < 10; i++) {
        if (dat_33706a.field_0000[i].field_00 != 0) {
            dx = (dat_33706a.field_0000[i].field_00 - x) / 512;
            dy = (dat_33706a.field_0000[i].field_04 - y) / 512;
            if (dx * dx + dy * dy < size * size) {
                if (dx >= 0)
                    push = (size - abs(dx)) | 1;
                else
                    push = -((size - abs(dx)) | 1);
                dat_33706a.field_0000[i].field_08 = push * 512 >> 5;
                dat_33706a.field_0000[i].field_0c =
                    -((size - abs(dy)) * 512 >> 6);
                dat_33706a.field_0000[i].field_04 -= 512;
            }
        }
    }
}

/* 0x12f422: takes away the entries of field_1154 that are within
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
        if (dat_33706a.field_1154[i].field_00 != 0) {
            dx = (dat_33706a.field_1154[i].field_00 - x) / 512;
            dy = (dat_33706a.field_1154[i].field_04 - y) / 512;
            if (dx * dx + dy * dy < size * size) {
                if (dat_33706a.field_1154[i].field_18 != 0)
                    sub_131b10(i);
                sub_12b335(dat_33706a.field_1154[i].field_00 - 0x3000,
                           dat_33706a.field_1154[i].field_04 - 0x3000,
                           45, 50, 0);
                dat_33706a.field_1154[i].field_00 = 0;
                if (dat_1723e4[dat_33706a.field_1154[i].field_14] != 30
                    && dat_1723e4[dat_33706a.field_1154[i].field_14] != 31)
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
            dat_35a9b0[i].field_14 = dat_172258;
            dat_172258 ^= 1;
            dat_35a9b0[i].age = 0;
        }
    }
}

/* 0x12f760: with dat_171b88 set, moves the 16 pieces from first on, field_1952
 * pulling them down; one that hits something solid goes back at a third of its
 * speed, and each ends after 32 steps. While one is in use field_1b12 is put
 * back to 50. Returns field_1b12. */
int sub_12f760(int first)
{
    int i, wait;

    if (dat_171b88 == 0)
        return dat_33706a.field_1b12;
    wait = dat_33706a.field_1b12;
    for (i = first; i < first + 16; i++) {
        if (dat_35a9b0[i].x != 0) {
            dat_35a9b0[i].x += dat_35a9b0[i].speed_x;
            dat_35a9b0[i].y += dat_35a9b0[i].speed_y;
            dat_35a9b0[i].speed_y += dat_33706a.field_1952;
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
    dat_33706a.field_1b12 = wait;
    return dat_33706a.field_1b12;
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
 * moved field_1b12 is put to 50. Returns field_1b12. */
int sub_12fa63(int first)
{
    int i, wait, x, y;

    wait = dat_33706a.field_1b12;
    for (i = first; i < first + 128; i++) {
        if (dat_1d0f50[i].x != 0) {
            x = dat_1d0f50[i].x / 512;
            y = dat_1d0f50[i].y / 512;
            if (x > 0 && x < 960 && y > 0 && y < 400) {
                dat_1d0f50[i].x += dat_1d0f50[i].speed_x;
                dat_1d0f50[i].y += dat_1d0f50[i].speed_y;
                dat_1d0f50[i].speed_y += dat_33706a.field_1952;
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
    dat_33706a.field_1b12 = wait;
    return dat_33706a.field_1b12;
}

/* 0x12fc28: for the entry n of field_1794, size 50 or more: makes its set of
 * particles and 16 pieces, in the colours found below it, and clears a shape
 * 61 by 61 out of the landscape. */
void sub_12fc28(int n)
{
    sub_12f62b(dat_33706a.field_1794[n].field_00 / 512 + 32,
               dat_33706a.field_1794[n].field_04 / 512, n, 61);
    sub_12f9ca(dat_33706a.field_1794[n].field_00 + 0x4000,
               dat_33706a.field_1794[n].field_04 + 0x4000, n, 64);
    sub_12f6c3(dat_33706a.field_1794[n].field_00 + 0x4000,
               dat_33706a.field_1794[n].field_04 + 0x4000, n, 16);
    sub_12f526(dat_201db0[573] + 256, dat_2addb0,
               dat_33706a.field_1794[n].field_00 / 512 - 4,
               dat_33706a.field_1794[n].field_04 / 512 - 4, 61, 61, 320, 960);
}

/* 0x12fd0c: the same for a size from 32 to 49: 41 by 41, and 12 pieces. */
void sub_12fd0c(int n)
{
    sub_12f62b(dat_33706a.field_1794[n].field_00 / 512 + 24,
               dat_33706a.field_1794[n].field_04 / 512, n, 47);
    sub_12f9ca(dat_33706a.field_1794[n].field_00 + 0x3000,
               dat_33706a.field_1794[n].field_04 + 0x4000, n, 64);
    sub_12f6c3(dat_33706a.field_1794[n].field_00 + 0x3000,
               dat_33706a.field_1794[n].field_04 + 0x4000, n, 12);
    sub_12f526(dat_201db0[545] + 200, dat_2addb0,
               dat_33706a.field_1794[n].field_00 / 512 - 2,
               dat_33706a.field_1794[n].field_04 / 512 + 6, 41, 41, 320, 960);
}

/* 0x12fdeb: the same for a size below 32: 25 by 25, half the particles and 8
 * pieces. */
void sub_12fdeb(int n)
{
    sub_12f62b(dat_33706a.field_1794[n].field_00 / 512 + 12,
               dat_33706a.field_1794[n].field_04 / 512, n, 21);
    sub_12f9ca(dat_33706a.field_1794[n].field_00 + 0x1800,
               dat_33706a.field_1794[n].field_04 + 0x4000, n, 32);
    sub_12f6c3(dat_33706a.field_1794[n].field_00 + 0x1800,
               dat_33706a.field_1794[n].field_04 + 0x4000, n, 8);
    sub_12f526(dat_201db0[545] + 168, dat_2addb0,
               dat_33706a.field_1794[n].field_00 / 512 - 2,
               dat_33706a.field_1794[n].field_04 / 512 + 10, 25, 25, 320, 960);
}

/* 0x12feca: a tick. Counts dat_17220c down, and as it ends plays sound 17 one
 * time in eight. Moves the particles and pieces of the eight sets; both put
 * what is returned, field_1b12, into dat_1fd090, the pieces too, whose own
 * flags in dat_35b5b0 stay set. Then steps the entries of field_1794 in use,
 * with field_08 their age and field_0c their size: at 2 an entry pushes what
 * is near it and blasts the worms, at 5 it leaves its mark by its size, and
 * at 10 it ends. Differs: only the end. The original jumps to the add esp,
 * 0xc that ends 0x12a0c2; ours of that has a frame of 0x10, so this keeps its
 * own. */
void sub_12feca(void)
{
    int i;

    if (dat_17220c != 0) {
        dat_17220c--;
        if (dat_17220c == 0 && sub_128021(0, 7) == 0)
            sub_13b472(17, sub_1183b9(0x3c000), 255, dat_33706a.field_1876);
    }
    i = 0;
    while (i < 8) {
        if (dat_1fd090[i] != 0)
            dat_1fd090[i] = sub_12fa63(i * 128);
        if (dat_35b5b0[i] != 0)
            dat_1fd090[i] = sub_12f760(i * 16);
        if (dat_33706a.field_1794[i].field_00 != 0) {
            dat_33706a.field_1b12 = 50;
            dat_33706a.field_1794[i].field_08++;
            if (dat_33706a.field_1794[i].field_08 >= 10)
                dat_33706a.field_1794[i].field_00 = 0;
            if (dat_33706a.field_1794[i].field_08 == 2) {
                int size;

                size = dat_33706a.field_1794[i].field_0c;
                if ((dat_171a40 == 0 && size != 23 && size != 56
                     && dat_33706a.field_19d6 == 0)
                    || (dat_171a40 != 0 && size != 34 && size != 84
                        && dat_33706a.field_19d6 == 0))
                    sub_12f32a(dat_33706a.field_1794[i].field_00,
                               dat_33706a.field_1794[i].field_04, size);
                sub_12f20d(dat_33706a.field_1794[i].field_00,
                           dat_33706a.field_1794[i].field_04, size);
                sub_12f422(dat_33706a.field_1794[i].field_00,
                           dat_33706a.field_1794[i].field_04, size);
                sub_12e78f(dat_33706a.field_1794[i].field_00,
                           dat_33706a.field_1794[i].field_04, size,
                           dat_33706a.field_1794[i].field_10,
                           dat_33706a.field_1794[i].field_14);
            }
            if (dat_33706a.field_1794[i].field_08 == 5) {
                if (dat_33706a.field_1794[i].field_0c >= 50)
                    sub_12fc28(i);
                else if (dat_33706a.field_1794[i].field_0c >= 32)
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
 * went. Then a blast of 20 pixels with the current worm's field_70, and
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
    sub_12ec91(x, y, 20, WORM.field_70, 0);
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
    sub_12ec91(x, y, 16, WORM.field_70, 0);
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

/* 0x1303cb: draws a picture of dat_16e854 for each entry of field_1794 in
 * use: the one of its age, 10 further on for a size below 45, and 12 to the
 * left for one below 32. */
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

/* 0x1304ea: the tick of field_0118. Each entry in use falls, turns its
 * picture with its speed across, bounces off the landscape (0x12a406,
 * 0x12c038), with a sound for a fast bounce, and ends off the bottom or the
 * sides. One in a box with a worm that 0x12d987 finds goes off at once, or,
 * with dat_171b9c set and field_1c 0, after a delay in field_20 of 50 for
 * each step of dat_171b9c (at 4, a random one from 2 to 150), with a sound
 * every 16; either way the worm of field_18be is first put back by its speed.
 * Differs: only in the distance of the last jump, into the end of 0x12df80 (1
 * byte), by the 3 bytes that ours of 0x12feca is too long.
 * */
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
 * sheet 357. */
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

/* 0x130da9: draws the entries of field_0000 in use, with field_18 for the
 * frame: for 54 from sheet 595, 16 by 11; for 67 from sheet 769, 7 by 16,
 * half as fast; for any other from sheet 354, 3 by 3. */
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
 * the bottom or the sides. One with field_1c 0 turns its picture with its
 * speed across, showing the first below 64; any other loses that speed.
 * Differs: only in the distance of the last jump, into the end of 0x12df80 (1
 * byte), which depends on the lengths of the routines between that do not
 * match. */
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
 * sheet 359, 2 by 2; any other, the flag that field_18 gives, 10 by 11. */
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
/* 0x35b5d0: what lay under each of field_1154, 13 by 12. */
extern uint8_t dat_35b5d0[5][12][13];

/* 0x131533: if piece n would touch nothing (0x13131b) at one_x, one_y from
 * (x, y), puts it into the landscape, at (field_18e2, field_18e6) over 4
 * without that offset; else makes a sound twice, unless dat_172300 is set. */
void sub_131533(int n, int picture, int x, int y)
{
    int place_x, place_y;

    x += dat_17225c[n].one_x;
    y += dat_17225c[n].one_y;
    if (!sub_13131b(dat_17225c[n].width, dat_17225c[n].height, picture, x, y)) {
        sub_13b472(53, sub_1183b9(x << 9), 255,
                   dat_33706a.field_1876);
        dat_33706a.field_199e = 1;
        dat_33706a.field_18de = 0;
        dat_33706a.field_18ce = 0;
        dat_33706a.field_1b12 = 50;
        dat_33706a.field_19ce = 1;
        dat_33706a.field_197a = 0;
        place_x = dat_33706a.field_18e2 / 4;
        place_y = dat_33706a.field_18e6 / 4;
        sub_12808b(dat_201db0[736], dat_17225c[n].src_x, dat_17225c[n].src_y,
                   dat_17225c[n].width, dat_17225c[n].height, dat_2addb0,
                   place_x, place_y, 320, 960, 400, 0);
        sub_119661();
    } else if (dat_172300 == 0) {
        sub_13b472(30, sub_118357(dat_33706a.field_1876), 255,
                   dat_33706a.field_1876);
        sub_13b472(30, sub_118357(dat_33706a.field_1876), 255,
                   dat_33706a.field_1876);
    }
}

/* 0x131677: the same for two of piece n, the first at first_x, first_y from
 * (x, y) and the second at second_x, second_y from the first; both must touch
 * nothing. They are put, by 0x13148f, at those offsets from (field_18e2,
 * field_18e6) over 4. */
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
        sub_13b472(53, sub_1183b9(x << 9), 255, dat_33706a.field_1876);
        dat_33706a.field_199e = 1;
        dat_33706a.field_18de = 0;
        dat_33706a.field_18ce = 0;
        dat_33706a.field_1b12 = 50;
        dat_33706a.field_19ce = 1;
        dat_33706a.field_197a = 0;
        x = dat_33706a.field_18e2 / 4;
        y = dat_33706a.field_18e6 / 4;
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
        sub_13b472(30, sub_118357(dat_33706a.field_1876), 255,
                   dat_33706a.field_1876);
        sub_13b472(30, sub_118357(dat_33706a.field_1876), 255,
                   dat_33706a.field_1876);
    }
}

/* 0x13182d: the tick while field_197a is set and the current team has of
 * weapon field_197e. With dat_3354e0 other than 0 and than dat_3354e8,
 * field_1976 goes to the next of 8, once until dat_3354e0 has been 0 again:
 * the low 2 bits are the piece, and from 4 on two of it are placed. While the
 * key at 0x342c11 is down it tries to place them. */
void sub_13182d(void)
{
    int n, picture, x, y;

    if (dat_33706a.field_197a != 0
        && dat_33706a.field_1208[dat_33706a.field_187a * 22
                                 + dat_33706a.field_197e] != 0) {
        if (dat_3354e0 != 0 && dat_3354e0 != dat_3354e8 && dat_172304 == 0) {
            dat_33706a.field_1976 = (dat_33706a.field_1976 + 1) % 8;
            dat_172304 = 1;
        }
        if (dat_3354e0 == 0)
            dat_172304 = 0;
        n = dat_33706a.field_1976 % 4;
        picture = dat_17225c[n].src_y * 320 + dat_17225c[n].src_x;
        x = dat_33706a.field_18e2 / 4;
        y = dat_33706a.field_18e6 / 4;
        if (dat_342bd8[57] != 0) {
            if (dat_33706a.field_1976 < 4)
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
 * them, at its offsets from (field_18e2, field_18e6) over 4. */
void sub_131958(void)
{
    int n, x, y;

    n = dat_33706a.field_1976 % 4;
    if (dat_33706a.field_197a != 0
        && dat_33706a.field_1208[dat_33706a.field_187a * 22
                                 + dat_33706a.field_197e] != 0) {
        x = dat_33706a.field_18e2 / 4;
        y = dat_33706a.field_18e6 / 4;
        if (dat_33706a.field_1976 >= 4) {
            x += dat_17225c[n].first_x;
            y += dat_17225c[n].first_y;
        } else {
            x += dat_17225c[n].one_x;
            y += dat_17225c[n].one_y;
        }
        sub_118076(dat_201db0[736 + dat_17225c[n].src_y] + dat_17225c[n].src_x,
                   x, y, dat_17225c[n].width, dat_17225c[n].height);
        if (dat_33706a.field_1976 >= 4)
            sub_118076(dat_201db0[736 + dat_17225c[n].src_y]
                           + dat_17225c[n].src_x,
                       x + dat_17225c[n].second_x,
                       y + dat_17225c[n].second_y,
                       dat_17225c[n].width, dat_17225c[n].height);
    }
}

/* 0x131aa2: saves the 13 by 12 of the landscape at field_18 of entry n of
 * field_1154. */
void sub_131aa2(int n)
{
    int row, column;
    const uint8_t *from;
    uint8_t *to;

    from = dat_2addb0 + dat_33706a.field_1154[n].field_18;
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

    to = dat_2addb0 + dat_33706a.field_1154[n].field_18;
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

/* 0x131b8c: whether one of the 24 of field_0118 is within 23 pixels of (x, y)
 * both ways. Neither whether an entry is in use is looked at. */
int sub_131b8c(int x, int y)
{
    int i, found;

    found = 0;
    for (i = 0; i < 24; i++)
        if (abs(dat_33706a.field_0118[i].field_00 / 512 - x) < 24
            && abs(dat_33706a.field_0118[i].field_04 / 512 - y) < 24)
            found = 1;
    return found;
}

/* 0x131bed: the same for the 5 of field_1154. */
int sub_131bed(int x, int y)
{
    int i, found;

    found = 0;
    for (i = 0; i < 5; i++)
        if (abs(dat_33706a.field_1154[i].field_00 / 512 - x) < 24
            && abs(dat_33706a.field_1154[i].field_04 / 512 - y) < 24)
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
 * of a worm (0x128fcb), field_0118 or field_1154 near, and, if one of the
 * first 3 of field_1154 is free (5 with dat_171b74 3), drops one of a random
 * kind there from 128 higher, no higher than line 8, or from line 8 with
 * field_1b1e other than 0x10000. Sets the time of the next drop either way.
 * With all of those in use the search reads one entry further, which with 5
 * is past the array, in field_1208. Differs (700 of 702 bytes): ours keeps
 * the count of entries in EBP, where the original has it in ESI after reading
 * dat_171b74 into it, and from there other registers hold the constants of
 * the new entry, with one zero for all its zeros, and what is read to set the
 * next time. */
void sub_131c49(int time)
{
    int found, tries, x, y, i, count, spread;
    int32_t *times;

    found = 0;
    if (dat_171b74 != 0 && time >= dat_35b8fc) {
        dat_33706a.field_1a96 = 0;
        for (tries = 0; tries < 16 && !found; tries++) {
            x = sub_128021(0x40, 0x380);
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
            while (dat_33706a.field_1154[i].field_00 != 0 && i++ < count)
                ;
            if (i < count) {
                dat_172688 = y;
                y -= 128;
                dat_172684 = x;
                if (y < 8)
                    y = 8;
                if (dat_33706a.field_1b1e != 0x10000)
                    y = 8;
                dat_33706a.field_1154[i].field_00 = x << 9;
                dat_33706a.field_1154[i].field_04 = y << 9;
                dat_33706a.field_1154[i].field_0c = 0x155;
                dat_33706a.field_1154[i].field_10 = 0;
                dat_33706a.field_1154[i].field_08 = 0;
                dat_33706a.field_1154[i].field_14 = sub_128021(0, 23);
                dat_33706a.field_1154[i].field_18 = 0;
                dat_33706a.field_1154[i].field_20 = 175;
                dat_33706a.field_1154[i].field_1c = 100;
                sub_11a326(dat_164c34);
                dat_33706a.field_1b12 = 50;
                dat_33706a.field_18ce = 0;
                dat_172250 = 0;
                dat_33706a.field_187e = 500;
                dat_33706a.field_199e = 1;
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

/* 0x131f07: 0x131b10 for each of field_1154 in use and drawn into the
 * landscape. */
void sub_131f07(void)
{
    int i;

    for (i = 0; i < 5; i++)
        if (dat_33706a.field_1154[i].field_00 != 0
            && dat_33706a.field_1154[i].field_18 != 0)
            sub_131b10(i);
}

/* 0x131f32: the tick of field_1154. Each in use waits, falls, and bounces off
 * what it hits until slow, when it is drawn into the landscape. A worm that
 * 0x12d987 finds at it once it lies still, or that 0x12da8b finds, collects
 * it, unless its field_38 is set: kind 0 blows up; 30 and 31 add 25 and 50 to
 * the worm's energy; 32 to 34 set field_00 to field_08 of the team's
 * field_0f98, 34 then giving a weapon 19 as well; any other is one more of
 * that weapon for the team. The first time for the current worm's team,
 * weapons 18 to 20 call 0x1144c0, 0x11451c or 0x114578, 18 then setting the
 * count to -1. dat_172254 is set meanwhile. Differs: only in the distance of
 * its last jump (2 bytes), into 0x12ca71's code, which depends on the lengths
 * of the routines between that do not match. */
void sub_131f32(void)
{
    int x, y, old_x, old_y, hit_x, hit_y, i;
    int kind, weapon, first, power;
    char **names;
    const int32_t *holds;

    dat_172254 = 1;
    for (i = 0; i < 5; i++) {
        if (dat_33706a.field_1154[i].field_00 != 0) {
            old_x = dat_33706a.field_1154[i].field_00 / 512;
            old_y = dat_33706a.field_1154[i].field_04 / 512;
            if (dat_33706a.field_1154[i].field_1c != 0) {
                dat_33706a.field_1154[i].field_1c--;
            } else {
                dat_33706a.field_1154[i].field_00 +=
                    dat_33706a.field_1154[i].field_08;
                dat_33706a.field_1154[i].field_04 +=
                    dat_33706a.field_1154[i].field_0c;
            }
            if (dat_33706a.field_1154[i].field_20 != 0)
                dat_33706a.field_1154[i].field_20--;
            else if (dat_33706a.field_1154[i].field_0c != 0)
                dat_33706a.field_1154[i].field_0c += dat_33706a.field_1952;
            x = dat_33706a.field_1154[i].field_00 / 512;
            y = dat_33706a.field_1154[i].field_04 / 512;
            if (dat_33706a.field_1154[i].field_0c != 0) {
                dat_33706a.field_1872 = dat_33706a.field_18d2;
                sub_12ae82(dat_172684, dat_172688, 0x78000, 0);
                dat_33706a.field_1a82 = 1;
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
            kind = holds[dat_33706a.field_1154[i].field_14];
            if (sub_12b02a(&x, &y, old_x, old_y, &hit_x, &hit_y)) {
                dat_33706a.field_1154[i].field_00 = x << 9;
                dat_33706a.field_1154[i].field_04 = y << 9;
                dat_33706a.field_1154[i].field_0c =
                    -dat_33706a.field_1154[i].field_0c / 4;
                if (abs(dat_33706a.field_1154[i].field_0c) < 0x100) {
                    dat_33706a.field_1154[i].field_0c = 0;
                    dat_33706a.field_1154[i].field_10 = 4;
                    dat_33706a.field_1a82 = 0;
                    dat_33706a.field_1154[i].field_18 =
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
                 && dat_33706a.field_191e == 0
                 && dat_33706a.field_1154[i].field_0c == 0)
                || sub_12da8b(x << 9, (y - 6) << 9, 0x2000, 0x1c00)) {
                if (dat_33706a.field_04d8[dat_33706a.field_18be].field_38
                    == 0) {
                    weapon = dat_33706a.field_18be / 4 * 22 + kind;
                    if (kind == 0) {
                        if (dat_171b94 == 1)
                            power = 5;
                        else if (dat_171b94 == 2)
                            power = 15;
                        else
                            power = 25;
                        sub_12b335(dat_33706a.field_1154[i].field_00 - 0x3000,
                                   dat_33706a.field_1154[i].field_04 - 0x3000,
                                   45, power, 0);
                    } else {
                        if (kind == 30) {
                            dat_33706a.field_04d8[dat_33706a.field_18be]
                                .field_64 += 25;
                            sub_11138d(dat_33706a.field_18be);
                        } else if (kind == 31) {
                            dat_33706a.field_04d8[dat_33706a.field_18be]
                                .field_64 += 50;
                            sub_11138d(dat_33706a.field_18be);
                        } else if (kind == 32) {
                            dat_33706a.field_0f98[dat_33706a.field_18be / 4]
                                .field_00 = 1;
                        } else if (kind == 33) {
                            dat_33706a.field_0f98[dat_33706a.field_18be / 4]
                                .field_04 = 1;
                        } else {
                            if (kind == 34) {
                                dat_33706a.field_0f98[dat_33706a.field_18be
                                                      / 4].field_08 = 1;
                                weapon = dat_33706a.field_18be / 4 * 22 + 19;
                                kind = 19;
                            }
                            if (dat_33706a.field_1208[weapon] >= 0)
                                dat_33706a.field_1208[weapon]++;
                            if (kind == 18
                                && dat_33706a.field_04d8[
                                       dat_33706a.field_1876].field_90 == 0) {
                                first = dat_33706a.field_1876 & ~3;
                                dat_33706a.field_04d8[first].field_90 = 1;
                                dat_33706a.field_04d8[first + 1].field_90 = 1;
                                dat_33706a.field_04d8[first + 2].field_90 = 1;
                                dat_33706a.field_04d8[first + 3].field_90 = 1;
                                sub_1144c0();
                                dat_33706a.field_1208[weapon] = -1;
                            } else if (kind == 20
                                && dat_33706a.field_04d8[
                                       dat_33706a.field_1876].field_94 == 0) {
                                first = dat_33706a.field_1876 & ~3;
                                dat_33706a.field_04d8[first].field_94 = 1;
                                dat_33706a.field_04d8[first + 1].field_94 = 1;
                                dat_33706a.field_04d8[first + 2].field_94 = 1;
                                dat_33706a.field_04d8[first + 3].field_94 = 1;
                                sub_11451c();
                            } else if (kind == 19
                                && dat_33706a.field_04d8[
                                       dat_33706a.field_1876].field_98 == 0) {
                                first = dat_33706a.field_1876 & ~3;
                                dat_33706a.field_04d8[first].field_98 = 1;
                                dat_33706a.field_04d8[first + 1].field_98 = 1;
                                dat_33706a.field_04d8[first + 2].field_98 = 1;
                                dat_33706a.field_04d8[first + 3].field_98 = 1;
                                sub_114578();
                            }
                        }
                        sub_13b472(68,
                                   sub_1183b9(dat_33706a.field_1154[i]
                                                  .field_00 / 512),
                                   255, dat_33706a.field_1876);
                    }
                    if (dat_33706a.field_1154[i].field_18 != 0)
                        sub_131b10(i);
                    sub_11a30c(names[dat_33706a.field_1154[i].field_14],
                               0, 50);
                    dat_16dda7 = 75;
                    dat_33706a.field_1154[i].field_00 = 0;
                }
            }
            if (dat_33706a.field_1154[i].field_10 != 0
                && dat_33706a.field_1154[i].field_10 < 0x100) {
                dat_33706a.field_1154[i].field_10 += 4;
                if (dat_33706a.field_1154[i].field_10 == 0x100)
                    dat_33706a.field_1b12 = 0;
            }
        }
    }
    dat_172254 = 0;
}

/* 0x132537: draws field_1154: one waiting to move not at all, one with
 * field_20 set as the 23 lines falling, any other still moving as the 12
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
        if (dat_33706a.field_1154[i].field_00 != 0) {
            if (holds[dat_33706a.field_1154[i].field_14] == 30
                || holds[dat_33706a.field_1154[i].field_14] == 31)
                picture = dat_201db0[67] + 240;
            else
                picture = dat_201db0[19] + 304;
            if (dat_33706a.field_1154[i].field_20 != 0) {
                if (dat_33706a.field_1154[i].field_1c == 0)
                    sub_118076(picture,
                               dat_33706a.field_1154[i].field_00 / 512 - 6,
                               dat_33706a.field_1154[i].field_04 / 512 - 22,
                               13, 23);
            } else if (dat_33706a.field_1154[i].field_0c != 0) {
                sub_118076(picture + 11 * 320,
                           dat_33706a.field_1154[i].field_00 / 512 - 6,
                           dat_33706a.field_1154[i].field_04 / 512 - 11,
                           13, 12);
            }
        }
    }
}

/* 0x13262c: whether any of five points of the landscape on a diagonal is
 * solid, from 2 left of and 5 above (field_18e2, field_18e6) over 4 down to
 * the right. No call of it and no pointer to it was found, and the code map
 * does not list it. Differs: ours has x, y and the y to stop at in other
 * registers, and sets found to 0 sooner. */
int sub_13262c(void)
{
    int i, x, y, found;

    found = 0;
    x = dat_33706a.field_18e2 / 4 - 2;
    y = dat_33706a.field_18e6 / 4 - 5;
    for (i = 0; i < 5 && !found; i++)
        found = SOLID(x + i, y + i);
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

/* 0x1327ba: makes the line from (field_19a2, field_19a6) to what field_19aa
 * and field_19ae give: field_193a goes to 2. A line under 4 pixels long is
 * let go at once, from the worm's own place. Then, if dat_172210 is 0x17fe00,
 * 32 is taken from dat_17221c. */
void sub_1327ba(void)
{
    int dx, dy, entry;

    dat_17221c = 0;
    dat_33706a.field_193a = 2;
    dat_33706a.field_19b2 = dat_33706a.field_19aa;
    dat_33706a.field_19b6 = dat_33706a.field_19ae;
    sub_1326e5(dat_33706a.field_19a2, dat_33706a.field_19a6,
               dat_33706a.field_19b2, dat_33706a.field_19b6,
               &dat_33706a.field_19c2, &dat_33706a.field_19c6);
    dat_33706a.field_19ba = dat_33706a.field_19a2;
    dat_33706a.field_19be = dat_33706a.field_19a6;
    dx = (dat_33706a.field_19b2 - dat_33706a.field_19a2) / 512;
    dy = (dat_33706a.field_19b6 - dat_33706a.field_19a6) / 512;
    dat_33706a.field_1936 = sqrt(dx * dx + dy * dy);
    if (dat_33706a.field_1936 == 0)
        dat_33706a.field_1936 = 1;
    entry = (dy << 11) / dat_33706a.field_1936 + 0x800;
    dat_172210 = dat_169caf[entry];
    if (dx < 0)
        dat_172210 = 0x1000 - dat_172210;
    else
        dat_172210 += 0x800;
    dat_172210 <<= 9;
    dat_35b8f4 = dat_172210;
    dat_33706a.field_1936 <<= 9;
    dat_172214 = 25;
    dat_17268c = 0;
    dat_172690 = 0;
    if (dat_33706a.field_1936 < 0x800) {
        dat_33706a.field_19a2 = WORM.field_18;
        dat_33706a.field_19a6 = WORM.field_1c;
        dat_33706a.field_19ba = dat_33706a.field_19a2;
        dat_33706a.field_19be = dat_33706a.field_19a6;
        sub_132993();
    }
    if (dat_172210 == 0x17fe00)
        dat_17221c -= 0x20;
}

/* 0x13295e: forgets the line, field_193a and field_193e. */
void sub_13295e(void)
{
    dat_33706a.field_19a2 = 0;
    dat_33706a.field_19a6 = 0;
    dat_33706a.field_19aa = 0;
    dat_33706a.field_19ae = 0;
    dat_33706a.field_19b2 = 0;
    dat_33706a.field_19b6 = 0;
    dat_33706a.field_193a = 0;
    dat_33706a.field_193e = 0;
}

/* 0x132993: lets go: the current worm gets 17/16 of the last step of
 * (field_19a2, field_19a6) from (field_19ba, field_19be) for its speed, is
 * moved 2 pixels down if that point is not solid, has field_30 set to 1 or -1
 * by the sign of its speed across, and field_38 set. A sound if dat_17221c
 * was over 0x2000 either way. The line is forgotten, 0x11a93d sets field_193a
 * again, and the key at 0x342c11 is let go. */
void sub_132993(void)
{
    int x, y;

    x = WORM.field_18 / 512;
    y = WORM.field_1c / 512;
    dat_33706a.field_193a = 0;
    WORM.field_10 = (dat_33706a.field_19a2 - dat_33706a.field_19ba) * 272
                    / 256;
    WORM.field_14 = (dat_33706a.field_19a6 - dat_33706a.field_19be) * 272
                    / 256;
    if (!SOLID(x, y + 2))
        WORM.field_1c += 0x400;
    if (WORM.field_10 > 0)
        WORM.field_30 = 1;
    else
        WORM.field_30 = -1;
    WORM.field_38 = 1;
    WORM.field_9c = 0;
    WORM.field_a0 = 0;
    if (abs(dat_17221c) > 0x2000)
        sub_13b472(63, sub_118357(dat_33706a.field_1876), 255,
                   dat_33706a.field_1876);
    dat_33706a.field_19a2 = 0;
    dat_33706a.field_19a6 = 0;
    dat_33706a.field_19aa = 0;
    dat_33706a.field_19ae = 0;
    dat_33706a.field_19b2 = 0;
    dat_33706a.field_19b6 = 0;
    dat_33706a.field_1a6a = 1;
    dat_33706a.field_18fa = 0;
    dat_33706a.field_199e = 0;
    sub_11a93d();
    if (dat_172218 != 0)
        sub_12b4d2();
    dat_172218 = 0;
    dat_342bd8[57] = 0;
}

/* 0x132ba8: the arrows while swinging, with field_1864 0. Either arrow
 * across, with dat_172690 0, changes dat_17221c away from 0, downwards if it
 * is 0: by 0x1000 if it is under 0x200 and (field_19a2, field_19a6) is solid,
 * else by 32. Then, with dat_16dd73 0, it is cut to 232/256 if the angle,
 * taken in 21 bits, is between 0x100000 and 0x180000 and it is above 0, or
 * above 0x180000 and it is below 0. The test of the angle below 0, which the
 * mask rules out, is the original's. The arrows up and down shorten and
 * lengthen the line, from 4 to 150 pixels. */
void sub_132ba8(void)
{
    int angle, way;

    dat_33706a.field_1864 = 0;
    if ((dat_342bd8[77] != 0 || dat_342bd8[75] != 0) && dat_172690 == 0) {
        if (dat_17221c > 0)
            way = 1;
        else
            way = -1;
        if (abs(dat_17221c) < 0x200
            && SOLID(dat_33706a.field_19a2 / 512,
                     dat_33706a.field_19a6 / 512))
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
        dat_33706a.field_1936 -= 0x400;
        if (dat_33706a.field_1936 < 0x800)
            dat_33706a.field_1936 = 0x800;
    }
    if (dat_342bd8[80] != 0) {
        dat_33706a.field_1936 += 0x400;
        if (dat_33706a.field_1936 > 0x12c00)
            dat_33706a.field_1936 = 0x12c00;
    }
}

/* 0x132db2: forgets the line altogether, calls 0x11849f for the current worm
 * and clears field_18ce. */
void sub_132db2(void)
{
    dat_33706a.field_19a2 = 0;
    dat_33706a.field_19a6 = 0;
    dat_33706a.field_19aa = 0;
    dat_33706a.field_19ae = 0;
    dat_33706a.field_19b2 = 0;
    dat_33706a.field_19b6 = 0;
    dat_33706a.field_18fa = 0;
    dat_33706a.field_199e = 0;
    dat_172218 = 0;
    dat_33706a.field_193a = 0;
    dat_33706a.field_193e = 0;
    sub_11849f(dat_33706a.field_1876);
    dat_33706a.field_18ce = 0;
}

/* 0x132e09: whether the landscape is solid at (field_19a2, field_19a6), 4
 * above it, 4 above and 3 to the left, or 4 above and 4 to the right. */
int sub_132e09(void)
{
    int x, y;

    x = dat_33706a.field_19a2 / 512;
    y = dat_33706a.field_19a6 / 512;
    if (SOLID(x, y) || SOLID(x, y - 4) || SOLID(x - 3, y - 4)
        || SOLID(x + 4, y - 4))
        return 1;
    return 0;
}

/* 0x133007: a tick of the line. With field_193a 2 the worm swings: the arrows
 * act once dat_172214 is 0; the line is let go if there is nothing solid from
 * 1 above to 1 below (field_19aa, field_19ae), or, with the key at 0x342c11,
 * at (field_19a2, field_19a6). Otherwise the worm goes to field_1936 from
 * there at the angle dat_172210; if 0x132e09 finds it in the landscape, the
 * angle goes back and dat_17221c turns round, at half speed without an arrow
 * across. Then gravity, from field_1952, and the speed move the angle, a
 * shorter line faster; a fast swing passing a quarter turn either way makes a
 * sound; the speed is damped; and the worm's picture follows the angle.
 * Whatever field_193a, a worm that has left the landscape gives the line up.
 * Differs: 1927 bytes for 1932. Ours keeps the two angles, the point (x, y)
 * and values of the second half in other registers, loads the mask and the
 * cell in another order in some of the SOLID tests, orders some loads and
 * stores differently around the reads of dat_165caf, and ends in an epilogue
 * of its own where the original jumps to 0x12a1e3. */
void sub_133007(void)
{
    int length, angle, side, x, y, new_angle, old_angle, speed, frame;

    if (dat_172224 != 0)
        dat_172224--;
    if (dat_33706a.field_193a == 0)
        return;
    length = dat_33706a.field_1936;
    if (dat_172214 == 0)
        sub_132ba8();
    angle = dat_172210 / 512 & 0xfff;
    side = (angle + 0x400) & 0xfff;
    if (dat_33706a.field_193a == 2) {
        if (dat_172690 != 0)
            dat_172690--;
        dat_33706a.field_199e = 1;
        if (dat_172214 != 0 && --dat_172214 == 0)
            sub_1197ab();
        x = dat_33706a.field_19aa / 512;
        y = dat_33706a.field_19ae / 512;
        if ((dat_342bd8[57] != 0
             && !SOLID(dat_33706a.field_19a2 / 512,
                       dat_33706a.field_19a6 / 512)
             && dat_172214 == 0)
            || (!SOLID(x, y - 1) && !SOLID(x, y) && !SOLID(x, y + 1)
                && dat_172214 == 0)) {
            sub_132993();
        } else {
            dat_172218 = 1;
            dat_33706a.field_19ba = dat_33706a.field_19a2;
            dat_33706a.field_19be = dat_33706a.field_19a6;
            dat_33706a.field_19a2 = dat_33706a.field_19aa
                + (dat_165caf[side] << 9) / 65536
                * (dat_33706a.field_1936 / 512);
            dat_33706a.field_19a6 = dat_33706a.field_19ae
                + (dat_33706a.field_1936 / 512)
                * ((dat_165caf[angle] << 9) / 65536);
            WORM.field_10 = 1;
            WORM.field_14 = 1;
            WORM.field_18 = dat_33706a.field_19a2;
            WORM.field_1c = dat_33706a.field_19a6;
            WORM.field_20 = dat_33706a.field_19a2;
            WORM.field_24 = dat_33706a.field_19a6;
            dat_33706a.field_18fa = 1;
            dat_33706a.field_1864 = 0;
            if (sub_132e09()) {
                dat_172210 = dat_35b8f4;
                if (dat_342bd8[75] != 0 || dat_342bd8[77] != 0)
                    dat_17221c = -dat_17221c;
                else
                    dat_17221c = -dat_17221c / 2;
                dat_33706a.field_1936 = length;
                dat_172690 = 1;
                if (dat_342bd8[57] != 0)
                    sub_132993();
            }
            dat_33706a.field_1864 = 0xffff;
            dat_17221c += (dat_165caf[side] << 9) * dat_33706a.field_1952
                          / 65536 / 128;
            dat_35b8f4 = dat_172210;
            length = dat_33706a.field_1936 / 2048;
            if (length < 4)
                length = 4;
            else if (length > 50)
                length = 50;
            dat_172210 += dat_17221c * 25 / length;
            new_angle = dat_172210 / 512 & 0xfff;
            old_angle = dat_35b8f4 / 512 & 0xfff;
            if (abs(dat_17221c) > 0x200) {
                if (sub_128021(0, 3) == 0 && dat_17268c == 0
                    && new_angle < 0x800 && old_angle < 0x800
                    && ((new_angle > 0x400 && old_angle < 0x400)
                        || (new_angle < 0x400 && old_angle > 0x400))) {
                    dat_17268c = 25;
                    sub_13b472(62, sub_1183b9(dat_33706a.field_19a2), 255,
                               dat_33706a.field_1876);
                } else if (new_angle > 0x800 && old_angle > 0x800
                           && ((new_angle > 0xc00 && old_angle < 0xc00)
                               || (new_angle < 0xc00 && old_angle > 0xc00))) {
                    sub_13b472(63, sub_1183b9(dat_33706a.field_19a2), 255,
                               dat_33706a.field_1876);
                }
            }
            speed = abs(dat_17221c) / 256;
            if (speed > 8)
                speed = 8;
            dat_17221c = dat_17221c * dat_172694[speed] / 65536;
            frame = (dat_172210 & 0x1fffff) / 256 / 512 & 0xf;
            WORM.field_9c = -4;
            if (WORM.field_30 > 0) {
                WORM.field_9c = -3;
                frame = (7 - frame) & 0xf;
            }
            WORM.field_00 = frame * 16 + 0x3840;
            WORM.field_04 = 57;
            WORM.field_a0 = 6;
        }
    }
    if (WORM.field_18 < 0 || WORM.field_18 > 0x78000
        || WORM.field_1c > 0x2fc00)
        sub_132db2();
    if (dat_17268c != 0)
        dat_17268c--;
}

/* 0x133793: draws the line, from (field_19aa, field_19ae) to just short of
 * (field_19a2, field_19a6), into the screen's 168 rows through the view
 * (field_1b22, field_1b26, field_1b1e), in colours 9 and 10 by turns. It does
 * so with field_193a set or field_193e at least 2, unless field_19a2 is 0.
 * Differs: 590 bytes for 583. Ours keeps the ends and dx and dy in other
 * registers and stack slots, and rotates both loops, with the test at the
 * bottom where the original has it at the top. */
void sub_133793(void)
{
    int x0, y0, x1, y1, dx, dy, x, y, step, slope;

    if ((dat_33706a.field_193a == 0 && dat_33706a.field_193e < 2)
        || dat_33706a.field_19a2 == 0)
        return;
    x0 = dat_33706a.field_19a2 / 512 - dat_33706a.field_1b22;
    x1 = dat_33706a.field_19aa / 512 - dat_33706a.field_1b22;
    y0 = dat_33706a.field_19a6 / 512 - dat_33706a.field_1b26;
    y1 = dat_33706a.field_19ae / 512 - dat_33706a.field_1b26;
    dx = dat_33706a.field_19a2 - dat_33706a.field_19aa;
    dy = dat_33706a.field_19a6 - dat_33706a.field_19ae;
    if (dat_33706a.field_193e >= 2) {
        x1 -= dat_1726b8;
        dx += dat_1726b8 << 9;
    }
    x1 = (x1 << 16) / dat_33706a.field_1b1e;
    x0 = (x0 << 16) / dat_33706a.field_1b1e;
    y1 = (y1 << 16) / dat_33706a.field_1b1e;
    y0 = (y0 << 16) / dat_33706a.field_1b1e;
    if (abs(dy) < abs(dx)) {
        step = x1 < x0 ? 1 : -1;
        if (dx == 0)
            dx = 1;
        slope = (dy << 9) / abs(dx);
        y = (y1 << 9) + 0x100;
        for (x = x1; x != x0; x += step) {
            if ((uint32_t)x < 320 && (uint32_t)y < 0x15000)
                dat_25b2f0[y / 512 * 320 + x] = (x & 1) + 9;
            y += slope;
        }
    } else {
        step = y1 < y0 ? 1 : -1;
        if (dy == 0)
            dy = 1;
        slope = (dx << 9) / abs(dy);
        x = (x1 << 9) + 0x100;
        for (y = y1; y != y0; y += step) {
            if ((uint32_t)x < 0x28000 && (uint32_t)y < 168)
                dat_25b2f0[y * 320 + x / 512] = (y & 1) + 9;
            x += slope;
        }
    }
}

/* 0x1339da: puts the entry of field_1768 into the landscape: one pixel from
 * the current worm the way it faces, 6 above it, or, if the way there is
 * blocked, one pixel the other way; if that is blocked too, nothing is done.
 * Its way is the one taken, and its picture is of dat_201db0 going right,
 * else of dat_26edf0. Differs: only in the distances of its three jumps to
 * the add esp, 0x14 of 0x12a5b3 (3 bytes), which depend on the lengths of the
 * routines between that do not match. */
void sub_1339da(void)
{
    int x, y, old_x, old_y, way, hit_x, hit_y, i = 0;

    dat_33706a.field_1864 = 0;
    old_x = WORM.field_18 / 512;
    old_y = WORM.field_1c / 512;
    old_y -= 6;
    way = WORM.field_30;
    x = old_x + way;
    y = old_y;
    if (sub_12b02a(&x, &y, old_x, old_y, &hit_x, &hit_y)) {
        way = -way;
        x = old_x + way;
        if (sub_12b02a(&x, &y, old_x, old_y, &hit_x, &hit_y))
            return;
    }
    dat_33706a.field_1b02 = 0;
    dat_33706a.field_1768[i].field_00 = x << 9;
    dat_33706a.field_1768[i].field_08 = 0;
    dat_33706a.field_1768[i].field_0c = 0;
    dat_33706a.field_1768[i].field_24 = 0;
    dat_33706a.field_1768[i].field_14 = 0;
    dat_33706a.field_1768[i].field_20 = 500;
    dat_33706a.field_1768[i].field_04 = (y + 6) << 9;
    dat_33706a.field_1768[i].field_18 = dat_33706a.field_1768[i].field_00;
    dat_33706a.field_1768[i].field_1c = dat_33706a.field_1768[i].field_04;
    dat_33706a.field_1b06 = 12;
    dat_33706a.field_1768[i].field_10 = way;
    if (way > 0)
        dat_33706a.field_1768[i].field_28 = dat_201db0[756] + 112;
    else
        dat_33706a.field_1768[i].field_28 = dat_26edf0[756] + 112;
}

/* 0x133b27: what the ground does to the entry of field_1768, at (x, y) in
 * pixels, going dx across. It jumps, up and the way of dx, for 10 ticks, with
 * a sound if field_1b06 is 0, which is then set to 50: if x, y + 1 is solid, x,
 * y - 15 is not, and x + dx or x + dx / 2, 4 above, is; or if x, y + 8 is not
 * solid and field_14 is 0. Else, with land above 0 and x, y + 1 solid, it
 * stands there, at y. Differs: 1069 bytes for 1063. Ours has a frame of 16
 * bytes for 12, with its slots 4 further up, so that the accesses at [ESP] in
 * the original are longer in ours; in the third and fourth SOLID tests it also
 * adds up the cell's and the pixel's address in another order. */
void sub_133b27(int x, int y, int dx, int land)
{
    int i = 0;

    dat_33706a.field_1864 = (1 << dat_33706a.field_1876) ^ 0xffff;
    if (y > 0) {
        if ((SOLID(x, y + 1) && !SOLID(x, y - 15)
             && (SOLID(x + dx, y - 4) || SOLID(x + dx / 2, y - 4)))
            || (!SOLID(x, y + 8) && dat_33706a.field_1768[i].field_14 == 0)) {
            dat_33706a.field_1768[i].field_08 = 0x251;
            dat_33706a.field_1768[i].field_0c = -0x500;
            if (dx < 0)
                dat_33706a.field_1768[i].field_08 =
                    -dat_33706a.field_1768[i].field_08;
            dat_33706a.field_1768[i].field_14 = 10;
            if (dat_33706a.field_1b06 == 0) {
                sub_13b472(17, sub_1183b9(x << 9), 255,
                           dat_33706a.field_1876);
                dat_33706a.field_1b06 = 50;
            }
        } else if (SOLID(x, y + 1) && land > 0) {
            dat_33706a.field_1768[i].field_04 = y << 9;
            dat_33706a.field_1768[i].field_0c = 0;
            dat_33706a.field_1768[i].field_08 = 0;
            dat_33706a.field_1768[i].field_14 = 0;
        }
    }
}

/* A word 0x134e5c sets by the picture it chooses. */
extern int32_t dat_16e818;

void sub_1348c4(int fall);

/* 0x133f4e: a tick of the entry of field_1768 at (x, y), in pixels, after
 * 0x133b27. Solid 4 above, it is turned downwards, to 2/3 of its speed if that
 * is over 0x200, and put at the height it had, 2 lower if that is free. With
 * field_14 0 it walks field_10 pixels, turning back where it would hit
 * something 3 above, and follows the ground: up while it is in it, else down
 * up to 3 pixels. Else it flies, and hitting something 4 above turns it back,
 * at half its speed if that was over 0x100. field_1b02, set to 4 by a turn,
 * keeps the next one off for 4 ticks. Differs: 1636 bytes for 1632. Ours has i
 * and a cell's column in each other's stack slots, adds up the cells'
 * addresses in another order in several SOLID tests, and uses other registers
 * around the two loops that follow the ground. */
void sub_133f4e(int x, int y)
{
    int n, i = 0;

    if (SOLID(x, y - 4)) {
        if (dat_33706a.field_1768[i].field_0c < 0) {
            dat_33706a.field_1768[i].field_0c =
                -dat_33706a.field_1768[i].field_0c;
            if (abs(dat_33706a.field_1768[i].field_0c) > 0x200)
                dat_33706a.field_1768[i].field_0c =
                    dat_33706a.field_1768[i].field_0c * 2 / 3;
        }
        y = dat_33706a.field_1768[i].field_1c / 512;
        if (!SOLID(x, y + 2))
            y += 2;
        dat_33706a.field_1768[i].field_04 = y << 9;
        dat_33706a.field_1768[i].field_1c = y << 9;
    }
    if (dat_33706a.field_1768[i].field_14 == 0) {
        dat_33706a.field_1768[i].field_24 =
            (dat_33706a.field_1768[i].field_24 + 4) % 48;
        dat_33706a.field_1768[i].field_00 +=
            dat_33706a.field_1768[i].field_10 << 9;
        if (SOLID(x, y - 3)
            || SOLID(x + dat_33706a.field_1768[i].field_10, y - 3)) {
            if (dat_33706a.field_1b02 == 0) {
                dat_33706a.field_1b02 = 4;
                dat_33706a.field_1768[i].field_10 =
                    -dat_33706a.field_1768[i].field_10;
            }
            dat_33706a.field_1768[i].field_00 =
                dat_33706a.field_1768[i].field_18;
            dat_33706a.field_1768[i].field_04 =
                dat_33706a.field_1768[i].field_1c;
            y = dat_33706a.field_1768[i].field_1c / 512;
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
        dat_33706a.field_1768[i].field_04 = y << 9;
    } else {
        if (dat_33706a.field_1768[i].field_0c < 0)
            dat_33706a.field_1768[i].field_24 = 16;
        else
            dat_33706a.field_1768[i].field_24 = 32;
        if (SOLID(x, y - 4)
            || SOLID(x + dat_33706a.field_1768[i].field_10, y - 4)) {
            if (dat_33706a.field_1b02 == 0) {
                dat_33706a.field_1b02 = 4;
                dat_33706a.field_1768[i].field_08 =
                    -dat_33706a.field_1768[i].field_08;
                if (abs(dat_33706a.field_1768[i].field_08) > 0x100)
                    dat_33706a.field_1768[i].field_08 /= 2;
            }
            dat_33706a.field_1768[i].field_00 =
                dat_33706a.field_1768[i].field_18;
        }
    }
    if (dat_33706a.field_1b02 != 0)
        dat_33706a.field_1b02--;
}

/* 0x1345ae: the tick of the entry of field_1768, if its x is not 0: it moves,
 * under gravity from field_1952, and is put to the ground by 0x133b27 and
 * 0x133f4e; its picture follows its way. With the key at 0x342c11, in its
 * first 4 ticks, it is put in anew by 0x1339da, and field_1b0a, 4 more each
 * time, between 100 and 292 sets its frame. It goes off when field_20, one
 * less each tick, is 0, or on the key once field_20 is 484 or less: a blast
 * of 150 and twice the current worm's field_70 if its team's field_0f98 has
 * field_08 set, else of 75 and field_70. It is gone, too, left or right of
 * the landscape or below line 386, there with a splash. Differs: only in the
 * distances of its four jumps to 0x12e787, in 0x12e692, its returns (4
 * bytes). */
void sub_1345ae(void)
{
    int y, x, way, i = 0;

    if (dat_33706a.field_1768[i].field_00 == 0)
        return;
    dat_33706a.field_1b12 = 50;
    way = dat_33706a.field_1768[i].field_10;
    dat_33706a.field_1768[i].field_20--;
    if (dat_33706a.field_1b06 != 0)
        dat_33706a.field_1b06--;
    dat_33706a.field_1768[i].field_18 = dat_33706a.field_1768[i].field_00;
    dat_33706a.field_1768[i].field_1c = dat_33706a.field_1768[i].field_04;
    dat_33706a.field_1768[i].field_00 += dat_33706a.field_1768[i].field_08;
    dat_33706a.field_1768[i].field_04 += dat_33706a.field_1768[i].field_0c;
    dat_33706a.field_1768[i].field_0c += dat_33706a.field_1952;
    x = dat_33706a.field_1768[i].field_00 / 512;
    y = dat_33706a.field_1768[i].field_04 / 512;
    sub_133b27(x, y, dat_33706a.field_1768[i].field_10 * 30,
               dat_33706a.field_1768[i].field_0c);
    sub_133f4e(x, y);
    if (dat_342bd8[57] != 0 && dat_33706a.field_1768[i].field_20 > 496) {
        sub_1339da();
        dat_33706a.field_1b0a += 4;
        if (dat_33706a.field_1b0a > 100 && dat_33706a.field_1b0a < 292)
            dat_33706a.field_1768[i].field_24 =
                dat_33706a.field_1b0a + 0x71c;
    }
    if (way > 0)
        dat_33706a.field_1768[i].field_28 =
            dat_201db0[756] + 112
            + dat_33706a.field_1768[i].field_24 / 16 * 16;
    else
        dat_33706a.field_1768[i].field_28 =
            dat_26edf0[756] + 112
            + dat_33706a.field_1768[i].field_24 / 16 * 16;
    if (dat_33706a.field_1768[i].field_20 == 0
        || (dat_342bd8[57] != 0
            && dat_33706a.field_1768[i].field_20 <= 484)) {
        if (dat_33706a.field_0f98[dat_33706a.field_1876 / 4].field_08 != 0)
            sub_12b335(dat_33706a.field_1768[i].field_00 - 0x1800,
                       dat_33706a.field_1768[i].field_04 - 0x3000, 150,
                       WORM.field_70 * 2, 0);
        else
            sub_12b335(dat_33706a.field_1768[i].field_00 - 0x1800,
                       dat_33706a.field_1768[i].field_04 - 0x3000, 75,
                       WORM.field_70, 0);
        dat_33706a.field_1768[i].field_00 = 0;
    }
    if ((uint32_t)x > 960 || y > 386) {
        dat_33706a.field_1768[i].field_00 = 0;
        if (y > 386)
            sub_129e61(x << 9, 128);
    }
}

/* 0x134879: draws the entry of field_1768, if its x is not 0. */
void sub_134879(void)
{
    if (dat_33706a.field_1768[0].field_00 != 0)
        sub_118076(dat_33706a.field_1768[0].field_28,
                   dat_33706a.field_1768[0].field_00 / 512 - 8,
                   dat_33706a.field_1768[0].field_04 / 512 - 5, 16, 6);
}

/* 0x1348c4: puts the line of 0x1327ba at the current worm, 2 below it, with
 * field_193e 2: it points down, a little to the side by the way the worm
 * faces, and is to be as long as the fall, up to 150, less 24, from 2. The
 * worm loses its picture, field_00 0, and 250 are taken from field_1872, down
 * to 0. */
void sub_1348c4(int fall)
{
    dat_33706a.field_19aa = WORM.field_18;
    dat_1726b8 = WORM.field_30 * 3;
    dat_33706a.field_19ae = WORM.field_1c + 0x400;
    dat_33706a.field_19a2 = dat_33706a.field_19aa;
    dat_33706a.field_19a6 = dat_33706a.field_19ae;
    dat_33706a.field_19ba = dat_33706a.field_19a2;
    dat_33706a.field_19be = dat_33706a.field_19a6;
    dat_33706a.field_19b2 = dat_33706a.field_19aa;
    dat_33706a.field_19b6 = dat_33706a.field_19ae;
    dat_17221c = 0;
    if (WORM.field_30 > 0)
        dat_172210 = 0x40000;
    else
        dat_172210 = 0xc0000;
    if (fall > 150)
        fall = 150;
    dat_33706a.field_1936 = 0x400;
    dat_33706a.field_1942 = (fall - 24) << 9;
    WORM.field_04 = 64;
    WORM.field_00 = 0;
    dat_1726c8 = 0x100;
    dat_1726bc = 0;
    dat_1726c0 = 0;
    dat_33706a.field_188a = 17;
    dat_33706a.field_1b16 = 1;
    dat_33706a.field_1a8e = 0;
    dat_33706a.field_199e = 1;
    dat_33706a.field_18fa = 1;
    dat_33706a.field_1872 -= 250;
    dat_33706a.field_193e = 2;
    if (dat_33706a.field_1872 < 0)
        dat_33706a.field_1872 = 0;
    sub_1197ab();
}

/* 0x134a2f: unless the current worm has field_3c or field_38 set, counts the
 * free pixels under it, down to line 366, and with more than 40 calls
 * 0x1348c4. */
void sub_134a2f(void)
{
    int x, y, fall, i = dat_33706a.field_1876;

    if (dat_33706a.field_04d8[i].field_3c != 0
        || dat_33706a.field_04d8[i].field_38 != 0)
        return;
    x = dat_33706a.field_04d8[i].field_18 / 512;
    y = dat_33706a.field_04d8[i].field_1c / 512;
    fall = 0;
    while (!SOLID(x, y) && y < 366) {
        y++;
        fall++;
    }
    if (fall > 40)
        sub_1348c4(fall);
}

/* 0x134b2e: the arrows while the worm hangs with field_193e 2. As 0x132ba8,
 * but the push is 0x800 or 16, and the arrows up and down shorten and
 * lengthen the line by 1 pixel, to within 5 of field_1942. The mask is 0
 * here, so that only the landscape's picture makes a point solid. */
void sub_134b2e(void)
{
    int way, angle;

    dat_33706a.field_1864 = 0;
    if (dat_342bd8[77] != 0 || dat_342bd8[75] != 0) {
        if (dat_17221c > 0)
            way = 1;
        else
            way = -1;
        if (abs(dat_17221c) < 0x200
            && SOLID(dat_33706a.field_19a2 / 512,
                     dat_33706a.field_19a6 / 512))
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
        && dat_33706a.field_1942 - 0xa00 < dat_33706a.field_1936)
        dat_33706a.field_1936 -= 0x200;
    if (dat_342bd8[80] != 0
        && dat_33706a.field_1942 + 0xa00 > dat_33706a.field_1936)
        dat_33706a.field_1936 += 0x200;
}

/* 0x134d25: the end of the hanging with field_193e 2: the current worm gets
 * 17/16 of the line's last step for its speed, faces the way it goes and has
 * field_38 set, as 0x132993 does it, and the line is forgotten; then
 * 0x11a919. */
void sub_134d25(void)
{
    dat_33706a.field_193e = 0;
    WORM.field_10 = (dat_33706a.field_19a2 - dat_33706a.field_19ba) * 272
                    / 256;
    WORM.field_14 = (dat_33706a.field_19a6 - dat_33706a.field_19be) * 272
                    / 256;
    if (WORM.field_10 > 0)
        WORM.field_30 = 1;
    else
        WORM.field_30 = -1;
    WORM.field_38 = 1;
    WORM.field_9c = 0;
    WORM.field_a0 = 0;
    dat_33706a.field_19a2 = 0;
    dat_33706a.field_19a6 = 0;
    dat_33706a.field_19aa = 0;
    dat_33706a.field_19ae = 0;
    dat_33706a.field_19b2 = 0;
    dat_33706a.field_19b6 = 0;
    dat_33706a.field_1b16 = 0;
    dat_33706a.field_1a8e = 0;
    dat_33706a.field_188a = 16;
    dat_33706a.field_1a6a = 1;
    dat_33706a.field_18fa = 0;
    dat_33706a.field_199e = 0;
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
    if (WORM.field_30 < 0)
        frame = 7 - frame;
    WORM.field_04 = 66;
    frame *= 16;
    WORM.field_00 = frame + 0x3740;
    if (frame >= 0x40)
        dat_16e818 = -12;
    else
        dat_16e818 = 0;
    WORM.field_a0 = 10;
}

/* The angle of that swaying, 0x200000 to a turn. */
extern int32_t dat_1726c4;


/* 0x134f12: a tick of the hanging, from field_193e 2. The arrows act unless
 * dat_17223c is set. While the line grows, under gravity from field_1952, to
 * field_1942, ground at its end stops the worm there. Then, as 0x133007 does
 * it: the key at 0x342c11 lets go if nothing is solid at (field_19a2,
 * field_19a6); the worm goes to the line's end at the angle dat_172210, the
 * length swaying by a quarter of it, less and less; ground that the
 * landscape's picture shows there turns it back; gravity and the speed move
 * the angle; and with field_193e 3 0x134e5c gives it its picture. A worm that
 * has left the landscape gives the line up. Differs: 1405 bytes for 1406.
 * Ours keeps the two angles and other values in other registers, loads
 * field_1936 and dat_1726bc differently where the line grows, stores
 * field_19a6 and reads it back for y, and orders the stores of field_1864 and
 * field_18fa and some loads near them differently. */
void sub_134f12(void)
{
    int length, angle, side, sway, speed;

    if (dat_33706a.field_193e < 2)
        return;
    length = dat_33706a.field_1936;
    if (dat_17223c == 0)
        sub_134b2e();
    dat_33706a.field_1864 = 0;
    if (dat_1726c0 == 0
        && dat_33706a.field_1936 < dat_33706a.field_1942) {
        if (SOLID(dat_33706a.field_19a2 / 512,
                  dat_33706a.field_19a6 / 512)) {
            sub_134d25();
            WORM.field_10 = 0;
            WORM.field_14 = 0;
            WORM.field_18 = dat_33706a.field_19ba;
            WORM.field_1c = dat_33706a.field_19be;
            return;
        }
        dat_33706a.field_1936 += dat_1726bc;
        dat_1726bc += dat_33706a.field_1952;
        if (dat_33706a.field_1936 >= dat_33706a.field_1942) {
            dat_33706a.field_1936 = dat_33706a.field_1942;
            dat_1726c0 = 1;
        }
    }
    angle = dat_172210 / 512 & 0xfff;
    side = (angle + 0x400) & 0xfff;
    dat_33706a.field_199e = 1;
    if (dat_342bd8[57] != 0
        && !SOLID(dat_33706a.field_19a2 / 512,
                  dat_33706a.field_19a6 / 512)) {
        sub_134d25();
    } else {
        sway = dat_33706a.field_1936 / 4;
        if (sway == 0)
            sway = 0x200;
        sway = dat_165caf[dat_1726c4 / 512] * sway / 65536;
        dat_1726c4 = (dat_1726c4 + 0x7000) & 0x1fffff;
        sway = (sway << 8) / dat_1726c8;
        if (dat_1726c8 < 0x800)
            dat_1726c8 += 2;
        dat_33706a.field_19ba = dat_33706a.field_19a2;
        dat_33706a.field_19be = dat_33706a.field_19a6;
        dat_33706a.field_19a2 = dat_33706a.field_19aa
            + (dat_165caf[side] << 9) / 65536
            * ((dat_33706a.field_1936 + sway) / 512);
        dat_33706a.field_19a6 = (dat_165caf[angle] << 9) / 65536
            * ((dat_33706a.field_1936 + sway) / 512)
            + dat_33706a.field_19ae;
        dat_33706a.field_1864 = 0;
        if (SOLID(dat_33706a.field_19a2 / 512,
                  dat_33706a.field_19a6 / 512)) {
            dat_172210 = dat_35b8f4;
            if (dat_342bd8[75] != 0 || dat_342bd8[77] != 0)
                dat_17221c = -dat_17221c;
            else
                dat_17221c = -dat_17221c / 2;
            dat_33706a.field_1936 = length;
            dat_33706a.field_19a2 = dat_33706a.field_19ba;
            dat_33706a.field_19a6 = dat_33706a.field_19be;
            if (dat_342bd8[57] != 0)
                sub_134d25();
        }
        WORM.field_18 = dat_33706a.field_19a2;
        WORM.field_1c = dat_33706a.field_19a6;
        WORM.field_20 = dat_33706a.field_19a2;
        WORM.field_24 = dat_33706a.field_19a6;
        dat_33706a.field_1864 = 0xffff;
        dat_33706a.field_18fa = 1;
        dat_17221c += (dat_165caf[side] << 9) * dat_33706a.field_1952
                      / 65536 / 128;
        dat_35b8f4 = dat_172210;
        length = dat_33706a.field_1936 / 2048;
        if (length < 4)
            length = 4;
        else if (length > 50)
            length = 50;
        dat_172210 += dat_17221c * 25 / length;
        speed = abs(dat_17221c) / 256;
        if (speed > 8)
            speed = 8;
        dat_17221c = dat_17221c * dat_172694[speed] / 65536;
        if (dat_33706a.field_193e == 3)
            sub_134e5c();
    }
    if (WORM.field_18 < 0 || WORM.field_18 > 0x78000
        || WORM.field_1c > 0x2fc00)
        sub_132db2();
}
