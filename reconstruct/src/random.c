/* WRMS.EXE (Worms, Team17, 1995), code object, 0x128003-0x128183: the random
 * numbers' state set and stepped, a number from a name and a picture drawn
 * behind what is there. An object starts after 0x127ce5 and by 0x128055
 * (docs/units.md); this file starts at 0x128003, the candidate the data
 * favours, which is not shown. Whether these are in the object of
 * landscape.c, which starts at 3 modulo 4 (at 0x127dff, 0x128003, 0x12808b
 * or 0x128183), is not shown either. */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>

#include "worms.h"

/* 0x128003: sets the two halves of the random numbers' state (0x128021 steps
 * it) from one 32-bit number. */
void random_seed(uint32_t seed)
{
    game_state.random_state = seed & 0xffff;
    game_state.random_addend = (seed >> 16) & 0xffff;
}


/* 0x128021: the next random number from low to high: steps the 16 bits of
 * random_state and scales them to the range. */
int random_range(int low, int high)
{
    game_state.random_state =
        (game_state.random_state * 0x6255 + 0x3619 + game_state.random_addend)
        & 0xffff;
    return low + ((uint32_t)((high - low + 1) * game_state.random_state) >> 16);
}

/* 0x128055: a number from the first 16 characters of a string: for each, the
 * sum is turned left by 3 bits and the character exclusive-ored in. */
int rng_hash_code(const char *text)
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
void gfx_blit_behind(const uint8_t *src, int sx, int sy, int width, int height,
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
