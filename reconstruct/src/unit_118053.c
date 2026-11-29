/* WRMS.EXE (Worms, Team17, 1995), code object, 0x118053-0x1183b9. It follows
 * unit_116d51.c. */
#include <stdint.h>

#include "worms.h"

/* A picture waiting to be drawn into the view. */
typedef struct {
    void *sprite;
    int32_t x;
    int32_t y;
    int32_t width;
    int32_t height;
} queued_t;
STATIC_ASSERT(queued_t_size, sizeof(queued_t) == 0x14);
/* 0x1cfb50: dat_3354d8 of them wait. */
extern queued_t dat_1cfb50[];

extern int32_t dat_16dcc7, dat_16dd6f;
extern int32_t dat_16f6bc, dat_16f6c0, dat_16f6c4;
extern int32_t dat_17222c, dat_172230, dat_172234;

extern void sub_12a58e(void);

void sub_1181f6(const uint8_t *src, uint8_t *dst, int width, int height,
                int src_pitch, int dst_pitch);

/* 0x118053: copies a 320x200 screen, from its end. */
void sub_118053(const uint8_t *src, uint8_t *dst)
{
    int i;

    for (i = 320 * 200 / 4 - 1; i >= 0; i--)
        ((uint32_t *)dst)[i] = ((const uint32_t *)src)[i];
}

/* 0x118076: queues a picture for 0x1180c2. */
void sub_118076(void *sprite, int x, int y, int width, int height)
{
    dat_1cfb50[dat_3354d8].sprite = sprite;
    dat_1cfb50[dat_3354d8].x = x;
    dat_1cfb50[dat_3354d8].y = y;
    dat_1cfb50[dat_3354d8].width = width;
    dat_1cfb50[dat_3354d8].height = height;
    dat_3354d8++;
}

/* 0x1180c2: draws the queued pictures into the view, the last one first. The
 * original ends in a jump to the epilogue in 0x117e20, in unit_116d51.c: that
 * is all that differs. */
void sub_1180c2(void)
{
    while (dat_3354d8 > 0) {
        dat_3354d8--;
        sub_117a77(dat_1cfb50[dat_3354d8].sprite, dat_25b2f0,
                   dat_1cfb50[dat_3354d8].x, dat_1cfb50[dat_3354d8].y,
                   dat_1cfb50[dat_3354d8].width, dat_1cfb50[dat_3354d8].height);
    }
    dat_3354d8 = 0;
}

/* 0x118117: copies a picture's pixels that are not 128 to (x, y) of a 320x168
 * view, clipped to it. A clipped top is skipped at 320 bytes a row whatever
 * src_pitch says. The original has a second stack local, for the negated top
 * clip, and allocates differently. */
void sub_118117(const uint8_t *src, uint8_t *dst, int x, int y, int width,
                int height, int src_pitch, int dst_pitch)
{
    if (!(x > 0 && x + width < 320 && y > 0 && y + height < 168)) {
        if (x + width <= 0 || x >= 320 || y + height <= 0 || y >= 168)
            return;
        if (x + width > 320)
            width -= x + width - 320;
        if (y + height > 168)
            height -= y + height - 168;
        if (x < 0) {
            width += x;
            src += -x;
            x = 0;
        }
        if (y < 0) {
            height += y;
            src += -y * 320;
            y = 0;
        }
    }
    sub_1181f6(src, dst + x + y * 320, width, height, src_pitch, dst_pitch);
}

/* 0x1181f6: copies the pixels that are not 128. */
void sub_1181f6(const uint8_t *src, uint8_t *dst, int width, int height,
                int src_pitch, int dst_pitch)
{
    const uint8_t *s;
    uint8_t *d;
    int x, y;

    for (y = 0; y < height; y++) {
        s = src;
        d = dst;
        for (x = 0; x < width; x++) {
            if (*s != 128)
                *d = *s;
            s++;
            d++;
        }
        src += src_pitch;
        dst += dst_pitch;
    }
}

/* 0x11825b: clears a group of the state's fields and three globals beside it. */
void sub_11825b(void)
{
    dat_33706a.field_1ac2 = 0;
    dat_33706a.field_1ab2 = 0;
    dat_33706a.field_1ab6 = 0;
    dat_33706a.field_1aa2 = 0;
    dat_33706a.field_1aa6 = -1;
    dat_33706a.field_1aae = 0;
    dat_33706a.field_1aaa = 0;
    dat_33706a.field_1aca = 0;
    dat_33706a.field_1ace = 0;
    dat_33706a.field_1ac6 = 0;
    dat_33706a.field_1aba = 0;
    dat_33706a.field_1ad2 = 0;
    dat_17222c = 0;
    dat_172230 = 0;
    dat_172234 = -1;
    dat_33706a.field_1ad6 = 0;
}

/* 0x1182c7: sets the current worm's field_30 to -1 if it is 0. */
void sub_1182c7(void)
{
    if (dat_33706a.field_04d8[dat_33706a.field_1876].field_30 == 0)
        dat_33706a.field_04d8[dat_33706a.field_1876].field_30 = -1;
}

/* 0x1182e5: if dat_16f6c0 is set, sets dat_16f6c8 to 2, which 0x12acc2 acts
 * on, and keeps dat_16f6bc in dat_16f6c4. */
void sub_1182e5(void)
{
    if (dat_16f6c0 != 0) {
        dat_33706a.field_1b12 = 50;
        dat_16f6c8 = 2;
        dat_16f6c4 = dat_16f6bc;
        dat_16f6bc = 0;
        dat_16dd6f = 0;
    }
}

/* 0x118323: if dat_16dcc7 is set and dat_17278c is not, sets dat_16f6c8 to 1,
 * which 0x12acc2 acts on, and calls 0x12a58e. */
void sub_118323(void)
{
    if (dat_16dcc7 != 0 && dat_17278c == 0) {
        dat_16f6bc = 0;
        dat_16f6c8 = 1;
        dat_16f6c0 = 1;
        sub_12a58e();
    }
}

/* 0x118357: 255 for a worm at or left of the view's centre less 160, falling to
 * 0 at 320 pixels right of that (a sound's level by position, inferred). */
int sub_118357(int worm)
{
    int x;

    x = dat_33706a.field_04d8[worm].field_18 / 512 - dat_33706a.field_1b32 / 4;
    if (x < 0)
        x = 0;
    if (x > 320)
        x = 320;
    return (320 - x) * 255 / 320;
}
