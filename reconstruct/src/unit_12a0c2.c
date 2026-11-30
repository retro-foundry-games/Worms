/* WRMS.EXE (Worms, Team17, 1995), code object, 0x12a0c2-0x12d870: the worms'
 * pictures in the cell map and what they touch there, calls that set the mask
 * the map is read with, the keeping and putting back of what copies draw over,
 * the game's keys let go, as a number and back, a record of a turn's keys and
 * pointer made and played again (the instant replay, inferred), the view
 * following a point, a walk along a line to the first solid point, explosions
 * and falling things started, sprites listed for the worm's sight, a weapon
 * fired, flown and drawn, a speed bounced off the landscape, and bullets
 * started. Shared
 * epilogues make it part of a long translation unit, which starts at 0x12a0c2
 * or earlier (docs/units.md). */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>
#include <stdlib.h>

#include "worms.h"

/* Used by 0x12c9dc. */
extern int32_t dat_35b8dc, dat_35b8f8;
/* 0x1394ad, 0x13950f, 0x1395ad */
void sub_1394ad(int n);
void sub_13950f(int n);
void sub_1395ad(int n);
/* Cleared by 0x12d136. */
extern int32_t dat_172218;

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
 * pixels) and moving towards it, and sets dat_172228. Differs: in each arm the
 * original loads the x step after x, ours before it, and ours loads
 * dat_172228's 1 before x is shifted, not after. */
void sub_12b62c(void)
{
    int i, x, y, step, dx;

    x = dat_33706a.field_18e2 / 4;
    y = 0;
    if (x < 480) {
        x += 112;
        dx = -0x100;
        step = -0x2000;
    } else {
        x -= 112;
        dx = 0x100;
        step = 0x2000;
    }
    x <<= 9;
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
