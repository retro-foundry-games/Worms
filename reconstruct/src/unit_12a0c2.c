/* WRMS.EXE (Worms, Team17, 1995), code object, 0x12a0c2-0x12b02a: the worms'
 * pictures in the cell map and what they touch there, calls that set the mask
 * the map is read with, the keeping and putting back of what copies draw over,
 * the game's keys let go, as a number and back, a record of a turn's keys and
 * pointer made and played again (the instant replay, inferred), and the view
 * following a point. Shared epilogues make it part of a long translation unit,
 * which starts at 0x12a0c2 or earlier (docs/units.md). */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>
#include <stdlib.h>

#include "worms.h"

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

extern int sub_12b02a(int *x, int *y, int old_x, int old_y, int *out1,
                      int *out0);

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
