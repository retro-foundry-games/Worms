/* WRMS.EXE (Worms, Team17, 1995), code object, 0x116d51-0x118053. It follows
 * unit_1169c7.c. */
#include <stdint.h>
#include <stdlib.h>

#include "worms.h"

/* The water: banks of 8 animation frames, each 18 rows of 132 bytes. The five
 * banks end where dat_25b2f0 begins. */
#define WATER_FRAME (18 * 132)
#define WATER_BANK (8 * WATER_FRAME)

/* The tick counter the timer interrupt advances. */
extern volatile int32_t dat_3435e4;
/* A sine table of 256 entries, 65536 to one (inferred). It is not aligned. */
extern int32_t dat_1658af[256];

/* Assembly routines outside this unit that compose three layers into dst, front
 * first, a colour with its top bit set showing the layer behind (inferred from
 * the first one's test). A layer whose pitch is not 960 wraps. x0 to x2 are the
 * layers' columns. The second one scales by `zoom`, 65536 to one. */
extern void __cdecl sub_1402cc(const uint8_t *layer0, const uint8_t *layer1,
                               const uint8_t *layer2, uint8_t *dst, int pitch0,
                               int pitch1, int pitch2, int dst_pitch, int rows,
                               int x0, int x1, int x2);
extern void __cdecl sub_142cf0(const uint8_t *layer0, const uint8_t *layer1,
                               const uint8_t *layer2, uint8_t *dst, int pitch0,
                               int pitch1, int pitch2, int dst_pitch, int rows,
                               int zoom, int x0, int x1, int x2);
/* The scaled form of 0x147572. */
extern void __cdecl sub_1475a1(const uint8_t *src, uint8_t *dst, int width,
                               int height, int zoom);

#define MIN(a, b) ((a) < (b) ? (a) : (b))

/* 0x116d51: composes the 320x168 view at (x, y) of the landscape, the two
 * layers behind it and the water in front of and behind it. Water rows scroll
 * 24/256 faster from strip to strip, except the fourth, and the frame advances
 * by 2. From the fifth strip on, the landscape is given the column of a water
 * strip, as in the original. Frame and register allocation differ. */
void sub_116d51(int x, int y)
{
    uint8_t *land, *back, *far_layer, *dst, *water, *front;
    int land_pitch, back_pitch, far_pitch, dst_pitch, water_pitch;
    int rows, frame, scroll, prev, prev2, i;

    land_pitch = 960;
    back_pitch = 324;
    far_pitch = 324;
    dst_pitch = 320;
    water_pitch = 132;
    frame = dat_3435e4 / 3 & 7;
    land = dat_2addb0 + y * 960;
    back = dat_30c8b0 + (dat_16f698 + y / 4) * 324;
    far_layer = dat_320cb0 + (dat_16f69c + y / 12) * 324;
    dst = dat_25b2f0;
    rows = 376 - y - 24;
    if (rows > 168)
        rows = 168;
    sub_1402cc(land, back, far_layer, dst, land_pitch, back_pitch, far_pitch,
               dst_pitch, rows, x, x >> 1, x / 3);
    land += land_pitch * rows;
    back += back_pitch * rows;
    dst += dst_pitch * rows;
    rows = 168 - rows;
    scroll = x * 184 / 256 & 127;
    water = dat_243fb0 + frame * WATER_FRAME;
    frame = (frame + 2) & 7;
    sub_1402cc(land, water, back, dst, land_pitch, water_pitch, back_pitch,
               dst_pitch, rows >= 8 ? 8 : rows, x, scroll, x >> 1);
    land += land_pitch * 8;
    dst += dst_pitch * 8;
    rows -= 8;
    for (i = 1; i < 3; i++) {
        prev = scroll;
        scroll = x * (184 + 24 * i) / 256 & 127;
        front = dat_243fb0 + i * WATER_BANK + frame * WATER_FRAME;
        frame = (frame + 2) & 7;
        sub_1402cc(land, front, water + water_pitch * 8, dst, land_pitch,
                   water_pitch, water_pitch, dst_pitch, rows >= 8 ? 8 : rows,
                   x, scroll, prev);
        water = front;
        rows -= 8;
        land += land_pitch * 8;
        dst += dst_pitch * 8;
    }
    prev = scroll;
    scroll = x * 256 / 256 & 127;
    front = dat_243fb0 + 3 * WATER_BANK + frame * WATER_FRAME;
    frame = (frame + 2) & 7;
    sub_1402cc(front, land, water + water_pitch * 8, dst, water_pitch,
               land_pitch, water_pitch, dst_pitch, rows >= 8 ? 8 : rows,
               scroll, x, prev);
    water = front;
    land += land_pitch * 8;
    dst += dst_pitch * 8;
    prev = scroll;
    scroll = x * 280 / 256 & 127;
    front = dat_243fb0 + 3 * WATER_BANK + frame * WATER_FRAME;
    frame = (frame + 2) & 7;
    rows -= 8;
    sub_1402cc(front, water + water_pitch * 8, land, dst, water_pitch,
               water_pitch, land_pitch, dst_pitch, rows >= 8 ? 8 : rows,
               scroll, prev, x);
    water = front;
    rows -= 8;
    dst += dst_pitch * 8;
    land += land_pitch * 8;
    for (i = 48; rows > 0; i += 24) {
        prev2 = prev;
        prev = scroll;
        scroll = x * (i + 256) / 256 & 127;
        front = dat_243fb0 + 4 * WATER_BANK + frame * WATER_FRAME;
        frame = (frame + 2) & 7;
        sub_1402cc(front, water + water_pitch * 8, land, dst, water_pitch,
                   water_pitch, land_pitch, dst_pitch, rows >= 8 ? 8 : rows,
                   scroll, prev, prev2);
        water = front;
        rows -= 8;
        land += land_pitch * 8;
        dst += dst_pitch * 8;
    }
}

/* 0x117290: the same view scaled by `zoom`. Below row 200 of the farthest
 * layer, the layer behind the landscape repeats one row. Unlike 0x116d51 the
 * animation runs at 1/4 of the tick, and the fourth water strip scrolls like
 * the third. Frame and register allocation differ. */
void sub_117290(int x, int y, int zoom)
{
    uint8_t *land, *back, *far_layer, *dst, *water, *front;
    int land_pitch, back_pitch, far_pitch, dst_pitch, water_pitch;
    int rows, src_rows, near_rows, near_out, strip, frame, scroll, prev, prev2, i;

    land_pitch = 960;
    dst_pitch = 320;
    land = dat_2addb0 + y * 960;
    back_pitch = 324;
    far_pitch = 324;
    back = dat_30c8b0 + (dat_16f698 + y / 4) * 324;
    far_layer = dat_320cb0 + (dat_16f69c + y / 12) * 324;
    src_rows = 376 - y - 24;
    rows = (src_rows << 16) / zoom;
    water_pitch = 132;
    dst = dat_25b2f0;
    if (rows > 168)
        rows = 168;
    if ((dat_33706a.field_1b1e * rows >> 16) + y / 9 < 200) {
        sub_142cf0(land, back, far_layer, dst, land_pitch, back_pitch,
                   far_pitch, dst_pitch, rows, zoom, x, x >> 1, x / 3);
        land += src_rows * land_pitch;
        back += src_rows * back_pitch;
        dst += rows * dst_pitch;
    } else {
        near_rows = 200 - y / 9;
        near_out = (near_rows << 16) / dat_33706a.field_1b1e;
        sub_142cf0(land, back, far_layer, dst, land_pitch, back_pitch,
                   far_pitch, dst_pitch, near_out, zoom, x, x >> 1, x / 3);
        land += near_rows * land_pitch;
        back += near_rows * back_pitch;
        dst += near_out * dst_pitch;
        rows -= near_out;
        src_rows -= near_rows;
        back_pitch = 0;
        sub_142cf0(land, back, far_layer, dst, land_pitch, back_pitch,
                   far_pitch, dst_pitch, rows, zoom, x, x >> 1, x / 3);
        land += src_rows * land_pitch;
        back += src_rows * back_pitch;
        dst += rows * dst_pitch;
        rows += near_out;
    }
    rows = 168 - rows;
    strip = 0x80000 / zoom;
    frame = dat_3435e4 >> 2 & 7;
    scroll = x * 184 / 256 & 127;
    water = dat_243fb0 + frame * WATER_FRAME;
    frame = (frame + 2) & 7;
    sub_142cf0(land, water, back, dst, land_pitch, water_pitch, back_pitch,
               dst_pitch, MIN(rows, strip), zoom, x, scroll, x >> 1);
    dst += MIN(rows, strip) * dst_pitch;
    rows -= strip;
    land += land_pitch * 8;
    for (i = 1; i < 3; i++) {
        prev = scroll;
        scroll = x * (184 + 24 * i) / 256 & 127;
        front = dat_243fb0 + i * WATER_BANK + frame * WATER_FRAME;
        frame = (frame + 2) & 7;
        sub_142cf0(land, front, water + water_pitch * 8, dst, land_pitch,
                   water_pitch, water_pitch, dst_pitch, MIN(rows, strip), zoom,
                   x, scroll, prev);
        water = front;
        dst += MIN(rows, strip) * dst_pitch;
        rows -= strip;
        land += land_pitch * 8;
    }
    prev = scroll;
    scroll = x * 256 / 256 & 127;
    front = dat_243fb0 + 3 * WATER_BANK + frame * WATER_FRAME;
    frame = (frame + 2) & 7;
    sub_142cf0(front, land, water + water_pitch * 8, dst, water_pitch,
               land_pitch, water_pitch, dst_pitch, MIN(rows, strip), zoom,
               scroll, x, prev);
    water = front;
    land += land_pitch * 8;
    dst += MIN(rows, strip) * dst_pitch;
    rows -= strip;
    prev = scroll;
    scroll = x * 256 / 256 & 127;
    front = dat_243fb0 + 3 * WATER_BANK + frame * WATER_FRAME;
    frame = (frame + 2) & 7;
    sub_142cf0(front, water + water_pitch * 8, land, dst, water_pitch,
               water_pitch, land_pitch, dst_pitch, MIN(rows, strip), zoom,
               scroll, prev, x);
    water = front;
    dst += MIN(rows, strip) * dst_pitch;
    rows -= strip;
    land += land_pitch * 8;
    for (i = 48; rows > 0; i += 24) {
        prev2 = prev;
        prev = scroll;
        scroll = x * (i + 256) / 256 & 127;
        front = dat_243fb0 + 4 * WATER_BANK + frame * WATER_FRAME;
        frame = (frame + 2) & 7;
        sub_142cf0(front, water + water_pitch * 8, land, dst, water_pitch,
                   water_pitch, land_pitch, dst_pitch, MIN(rows, strip), zoom,
                   scroll, prev, prev2);
        water = front;
        dst += MIN(rows, strip) * dst_pitch;
        rows -= strip;
        land += land_pitch * 8;
    }
}

/* 0x117a77: draws a picture at (x, y) of the landscape into the view, clipped
 * to its 320x168, scaled as the view is. The original has a second stack local,
 * negates the clipped distances in other registers and shares less of the two
 * calls' tails. */
void sub_117a77(const uint8_t *src, uint8_t *dst, int x, int y, int width,
                int height)
{
    x -= dat_33706a.field_1b22;
    y -= dat_33706a.field_1b26;
    if (dat_33706a.field_1b1e == 0x10000) {
        if (x > 0 && x + width < 320 && y > 0 && y + height < 168) {
            sub_147572(src, dst + x + y * 320, width, height);
        } else if (x + width > 0 && x < 320 && y + height > 0 && y < 168) {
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
            sub_147572(src, dst + x + y * 320, width, height);
        }
    } else {
        x = (x << 16) / dat_33706a.field_1b1e;
        y = (y << 16) / dat_33706a.field_1b1e;
        width = (width << 16) / dat_33706a.field_1b1e;
        height = (height << 16) / dat_33706a.field_1b1e;
        if (x > 0 && x + width < 320 && y > 0 && y + height < 168) {
            sub_1475a1(src, dst + x + y * 320, width, height,
                       dat_33706a.field_1b1e);
        } else if (x + width > 0 && x < 320 && y + height > 0 && y < 168) {
            if (x + width > 320)
                width -= x + width - 320;
            if (y + height > 168)
                height -= y + height - 168;
            if (x < 0) {
                width += x;
                src += -(x * dat_33706a.field_1b1e >> 16);
                x = 0;
            }
            if (y < 0) {
                height += y;
                src += -(y * dat_33706a.field_1b1e >> 16) * 320;
                y = 0;
            }
            sub_1475a1(src, dst + x + y * 320, width, height,
                       dat_33706a.field_1b1e);
        }
    }
}

/* 0x117cb7: bounds the zoom to 1/65536 to 2 and puts the view's corner around
 * its target, inside the 960x400 landscape. The original saves ESI and EDI too,
 * allocates differently and ends in a jump to the epilogue in 0x117e20. */
void sub_117cb7(void)
{
    int x, y;

    if (dat_33706a.field_1b1e < 1)
        dat_33706a.field_1b1e = 1;
    if (dat_33706a.field_1b1e > 0x20000)
        dat_33706a.field_1b1e = 0x20000;
    x = dat_33706a.field_1b32 / 4 + dat_33706a.field_196e / 512;
    y = dat_33706a.field_1b36 / 4 + dat_33706a.field_196a / 512;
    x += 160 - (dat_33706a.field_1b1e * 160 >> 16);
    y += 84 - (dat_33706a.field_1b1e * 84 >> 16);
    if (x < 0)
        x = 0;
    if (y < 0)
        y = 0;
    if (x + (dat_33706a.field_1b1e * 320 >> 16) > 959)
        x = 958 - (dat_33706a.field_1b1e * 320 >> 16);
    if (y + (dat_33706a.field_1b1e * 168 >> 16) > 399)
        y = 398 - (dat_33706a.field_1b1e * 168 >> 16);
    dat_33706a.field_1b22 = x;
    dat_33706a.field_1b26 = y;
}

/* 0x117de8: draws the view. */
void sub_117de8(void)
{
    if (dat_33706a.field_1b1e == 0x10000)
        sub_116d51(dat_33706a.field_1b22, dat_33706a.field_1b26);
    else
        sub_117290(dat_33706a.field_1b22, dat_33706a.field_1b26,
                   dat_33706a.field_1b1e);
}

/* 0x117e20: moves the view's target with the mouse and the view towards it, by
 * a fraction that field_1b3a chooses. `shift` is not set for other values of
 * it, in the original too. */
void sub_117e20(void)
{
    int shift;

    if (dat_16dcc3 != 0) {
        if (dat_33706a.field_18d6 != 0)
            return;
        dat_33706a.field_1b2a = 0x500;
        dat_33706a.field_1b2e = 0x3a0;
    } else {
        if (dat_33706a.field_1b3a == 0 && dat_33706a.field_18de == 0
            && dat_16dd43 == 0) {
            dat_33706a.field_1b2a += (dat_3354f4 - dat_335504) * 8;
            dat_33706a.field_1b2e += (dat_3354f0 - dat_335508) * 8;
        }
        if (abs(dat_33706a.field_1b32 - dat_33706a.field_1b2a)
            + abs(dat_33706a.field_1b36 - dat_33706a.field_1b2e) < 32)
            dat_33706a.field_1b3a = 0;
        if (dat_33706a.field_1b2a >= 0xa00)
            dat_33706a.field_1b2a = 0xa00;
        if (dat_33706a.field_1b2a < 0)
            dat_33706a.field_1b2a = 0;
        if (dat_33706a.field_1b2e >= 0x3a0)
            dat_33706a.field_1b2e = 0x3a0;
        if (dat_33706a.field_1b2e < 0)
            dat_33706a.field_1b2e = 0;
    }
    if (dat_33706a.field_1b3a == 0)
        shift = 3;
    if (dat_33706a.field_1b3a == 1)
        shift = 2;
    if (dat_33706a.field_1b3a == 2)
        shift = 6;
    if (dat_33706a.field_1b3a == 3)
        shift = 4;
    dat_33706a.field_1b32 += (dat_33706a.field_1b2a - dat_33706a.field_1b32) >> shift;
    dat_33706a.field_1b36 += (dat_33706a.field_1b2e - dat_33706a.field_1b36) >> shift;
}

/* 0x117f9d: the screen shake: field_1966 is its size, field_1972 its phase,
 * field_196e and field_196a the offsets of the view (inferred). */
void sub_117f9d(void)
{
    if (dat_33706a.field_1966 == 0)
        return;
    dat_33706a.field_1972 = (dat_33706a.field_1972 + 32) & 255;
    dat_33706a.field_196a =
        dat_1658af[dat_33706a.field_1972] * dat_33706a.field_1966 / 0x10000;
    dat_33706a.field_196e = dat_1658af[(dat_33706a.field_1972 + 80) & 255]
                            * (dat_33706a.field_1966 / 2) / 0x10000;
    if (dat_33706a.field_1972 == 0) {
        dat_33706a.field_1966 = dat_33706a.field_1966 * 160 / 256;
        if (dat_33706a.field_1966 < 128)
            dat_33706a.field_1966 = 0;
    }
}
