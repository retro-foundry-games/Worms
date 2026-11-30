/* WRMS.EXE (Worms, Team17, 1995), code object, 0x128021-0x128258: the random
 * numbers, a number from a name, and two copies of a picture with clipping.
 * Which translation units these are part of is not known (docs/units.md). */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>

#include "worms.h"

/* 0x12a65c: called with a copy's pointers and sizes while dat_16dd6f is set;
 * not reconstructed. */
extern void sub_12a65c(const uint8_t *src, uint8_t *dst, int width, int height,
                       int src_pitch, int dst_pitch);

void sub_12808b(const uint8_t *src, int sx, int sy, int width, int height,
                uint8_t *dst, int x, int y, int src_pitch, int dst_pitch,
                int unused, int mirrored);
void sub_128183(const uint8_t *src, int sx, int sy, int width, int height,
                uint8_t *dst, int x, int y, int src_pitch, int dst_pitch,
                int bottom);

/* 0x128021: the next random number from low to high: steps the 16 bits of
 * field_1866 and scales them to the range. */
int sub_128021(int low, int high)
{
    dat_33706a.field_1866 =
        (dat_33706a.field_1866 * 0x6255 + 0x3619 + dat_33706a.field_186a)
        & 0xffff;
    return low + ((uint32_t)((high - low + 1) * dat_33706a.field_1866) >> 16);
}

/* 0x128055: a number from the first 16 characters of a string: for each, the
 * sum is turned left by 3 bits and the character exclusive-ored in. */
int sub_128055(const char *text)
{
    uint32_t sum, i;
    const char *p;

    sum = 0;
    p = text;
    i = 0;
    for (;;) {
        if (*p == 0 || i >= 16)
            break;
        sum = (sum << 3) | (sum >> 29);
        p++;
        sum ^= (uint8_t)text[i++];
    }
    return sum;
}

/* 0x12808b: draws the part of a picture at (sx, sy) at (x, y), behind what is
 * there: only where the picture is not 128 and the destination is. With
 * `mirrored` set it reads each line backwards; a negative sx stands for -sx,
 * not mirrored. At most 960 columns and 400 lines of it; the destination is
 * not clipped. The last argument but one is not read. */
void sub_12808b(const uint8_t *src, int sx, int sy, int width, int height,
                uint8_t *dst, int x, int y, int src_pitch, int dst_pitch,
                int unused, int mirrored)
{
    int row, i;

    if (sx < 0) {
        sx = -sx;
        mirrored = 0;
    }
    src = src + sy * src_pitch + sx;
    dst = dst + y * dst_pitch + x;
    for (row = 0; row < height && row >= 0 && row < 400; row++) {
        for (i = 0; i < width && i >= 0 && i < 960; i++) {
            if (mirrored == 0) {
                if (src[i] != 128 && dst[i] == 128)
                    dst[i] = src[i];
            } else {
                if ((src + width - 1)[-i] != 128 && dst[i] == 128)
                    dst[i] = (src + width - 1)[-i];
            }
        }
        src += src_pitch;
        dst += dst_pitch;
    }
}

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
