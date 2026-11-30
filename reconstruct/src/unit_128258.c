/* WRMS.EXE (Worms, Team17, 1995), code object, 0x128258-0x12871f: pictures
 * placed on the landscape's surface, the marking of its solid runs, textures
 * put into them, its clearing and single pixels of it. 0x128517 jumps into
 * 0x128496, so these two are in one translation unit; nothing found ties
 * 0x128258 to them (docs/units.md). */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>

#include "worms.h"

/* A picture's rectangle in the 320-wide sheet at 0x1ea290. */
typedef struct {
    int32_t x, y, width, height;
} rect16e994_t;
STATIC_ASSERT(rect16e994_t_size, sizeof(rect16e994_t) == 0x10);
extern rect16e994_t dat_16e994[];

extern uint8_t dat_1ea290[];

/* Per column of the landscape: the line its first marked run starts at, as
 * 0x128496 finds it, 0 for none. */
extern int32_t dat_30b9b0[960];

/* 0x12808b of unit_128021.c. */
extern void sub_12808b(const uint8_t *src, int sx, int sy, int width, int height,
                       uint8_t *dst, int x, int y, int src_pitch, int dst_pitch,
                       int unused, int mirrored);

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
