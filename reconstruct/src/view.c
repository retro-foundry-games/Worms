/* WRMS.EXE (Worms, Team17, 1995), code object, 0x116d51-0x1183b9. A shared
 * tail ties 0x117cb7-0x1180c2 into one translation unit (docs/units.md),
 * another object than system.c's. It ends after 0x1180c2 and by
 * 0x118413; where between is not shown. */
#include <stdint.h>
#include <stdlib.h>

#include "worms.h"

/* The water: banks of 8 animation frames, each 18 rows of 132 bytes. The five
 * banks end where dat_25b2f0 begins. */
#define WATER_FRAME (18 * 132)
#define WATER_BANK (8 * WATER_FRAME)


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



void sub_1181f6(const uint8_t *src, uint8_t *dst, int width, int height,
                int src_pitch, int dst_pitch);

/* 0x116d51: composes the 320x168 view at (x, y) of the landscape, the two
 * layers behind it and the water in front of and behind it. Water rows scroll
 * 24/256 faster from strip to strip, except the fourth, and the frame advances
 * by 2. From the fifth strip on, the landscape is given the column of a water
 * strip, as in the original. `prev2 = prev;` ahead of the fourth strip is a
 * dead store. */
void sub_116d51(int x, int y)
{
    int water_pitch;
    int prev;
    int prev2;
    int i;
    uint8_t *behind;
    int rows;
    uint8_t *land;
    int dst_pitch;
    int far_pitch;
    uint8_t *far_layer;
    int land_pitch;
    uint8_t *water;
    int frame;
    uint8_t *back;
    int scroll;
    uint8_t *dst;
    int n;
    int back_pitch;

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
    if (rows > 7)
        n = 8;
    else
        n = rows;
    sub_1402cc(land, water, back, dst, land_pitch, water_pitch, back_pitch,
               dst_pitch, n, x, scroll, x >> 1);
    land += land_pitch * 8;
    rows -= 8;
    i = 0;
    dst += dst_pitch * 8;
    for (; i < 2; i++) {
        behind = water + water_pitch * 8;
        prev = scroll;
        scroll = x * (208 + 24 * i) / 256 & 127;
        water = dat_243fb0 + frame * WATER_FRAME;
        water += (i + 1) * WATER_BANK;
        frame = (frame + 2) & 7;
        n = rows > 7 ? 8 : rows;
        sub_1402cc(land, water, behind, dst, land_pitch, water_pitch,
                   water_pitch, dst_pitch, n, x, scroll, prev);
        land += land_pitch * 8;
        rows -= 8;
        dst += dst_pitch * 8;
    }
    prev2 = prev;
    behind = water + water_pitch * 8;
    prev = scroll;
    scroll = x * 256 / 256 & 127;
    water = dat_243fb0 + frame * WATER_FRAME + 3 * WATER_BANK;
    frame = (frame + 2) & 7;
    if (rows > 7)
        n = 8;
    else
        n = rows;
    sub_1402cc(water, land, behind, dst, water_pitch, land_pitch, water_pitch,
               dst_pitch, n, scroll, x, prev);
    land += land_pitch * 8;
    dst += dst_pitch * 8;
    behind = water + water_pitch * 8;
    prev = scroll;
    rows -= 8;
    scroll = x * 280 / 256 & 127;
    water = dat_243fb0 + frame * WATER_FRAME + 3 * WATER_BANK;
    frame = (frame + 2) & 7;
    if (rows > 7)
        n = 8;
    else
        n = rows;
    sub_1402cc(water, behind, land, dst, water_pitch, water_pitch, land_pitch,
               dst_pitch, n, scroll, prev, x);
    i = 2;
    land += land_pitch * 8;
    rows -= 8;
    dst += dst_pitch * 8;
    while (rows > 0) {
        behind = water + water_pitch * 8;
        prev2 = prev;
        prev = scroll;
        scroll = x * (24 * i++ + 256) / 256 & 127;
        water = dat_243fb0 + frame * WATER_FRAME + 4 * WATER_BANK;
        frame = (frame + 2) & 7;
        n = rows > 7 ? 8 : rows;
        sub_1402cc(water, behind, land, dst, water_pitch, water_pitch,
                   land_pitch, dst_pitch, n, scroll, prev, prev2);
        land += land_pitch * 8;
        rows -= 8;
        dst += dst_pitch * 8;
    }
}

/* 0x117290: the same view scaled by `zoom`. Below row 200 of the farthest
 * layer, the layer behind the landscape repeats one row. Unlike 0x116d51 the
 * animation runs at 1/4 of the tick, and the fourth water strip scrolls like
 * the third. `prev2 = prev;` ahead of the fourth and fifth strips are dead
 * stores. */
void sub_117290(int x, int y, int zoom)
{
    int frame;
    uint8_t *land;
    uint8_t *back;
    int water_pitch;
    int rows;
    int near_out;
    int land_pitch;
    int strip;
    uint8_t *far_layer;
    int src_rows;
    int n;
    int far_pitch;
    int scroll;
    int i;
    int near_rows;
    int back_pitch;
    uint8_t *behind;
    int prev2;
    int prev;
    uint8_t *water;
    uint8_t *dst;
    int dst_pitch;

    land_pitch = 960;
    back_pitch = 324;
    far_pitch = 324;
    dst_pitch = 320;
    water_pitch = 132;
    land = dat_2addb0 + y * 960;
    back = dat_30c8b0 + (dat_16f698 + y / 4) * 324;
    far_layer = dat_320cb0 + (dat_16f69c + y / 12) * 324;
    src_rows = 376 - y - 24;
    rows = (src_rows << 16) / zoom;
    dst = dat_25b2f0;
    if (rows > 168)
        rows = 168;
    if ((dat_33706a.zoom * rows >> 16) + y / 9 < 200) {
        sub_142cf0(land, back, far_layer, dst, land_pitch, back_pitch,
                   far_pitch, dst_pitch, rows, zoom, x, x >> 1, x / 3);
        land += src_rows * land_pitch;
        back += src_rows * back_pitch;
        dst += rows * dst_pitch;
        rows = 168 - rows;
    } else {
        near_rows = 200 - y / 9;
        near_out = (near_rows << 16) / dat_33706a.zoom;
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
        rows = 168 - rows;
    }
    strip = 0x80000 / zoom;
    frame = dat_3435e4 >> 2 & 7;
    scroll = x * 184 / 256 & 127;
    water = dat_243fb0 + frame * WATER_FRAME;
    frame = (frame + 2) & 7;
    if (rows >= strip)
        n = strip;
    else
        n = rows;
    rows -= strip;
    sub_142cf0(land, water, back, dst, land_pitch, water_pitch, back_pitch,
               dst_pitch, n, zoom, x, scroll, x >> 1);
    land += land_pitch * 8;
    dst += n * dst_pitch;
    i = 0;
    for (; i < 2; i++) {
        behind = water + water_pitch * 8;
        prev = scroll;
        scroll = x * (208 + 24 * i) / 256 & 127;
        water = dat_243fb0 + frame * WATER_FRAME;
        water += (i + 1) * WATER_BANK;
        frame = (frame + 2) & 7;
        if (rows >= strip)
            n = strip;
        else
            n = rows;
        rows -= strip;
        sub_142cf0(land, water, behind, dst, land_pitch, water_pitch,
                   water_pitch, dst_pitch, n, zoom, x, scroll, prev);
        land += land_pitch * 8;
        dst += n * dst_pitch;
    }
    prev2 = prev;
    behind = water + water_pitch * 8;
    prev = scroll;
    scroll = x * 256 / 256 & 127;
    water = dat_243fb0 + frame * WATER_FRAME + 3 * WATER_BANK;
    frame = (frame + 2) & 7;
    if (rows >= strip)
        n = strip;
    else
        n = rows;
    rows -= strip;
    sub_142cf0(water, land, behind, dst, water_pitch, land_pitch, water_pitch,
               dst_pitch, n, zoom, scroll, x, prev);
    land += land_pitch * 8;
    dst += n * dst_pitch;
    prev2 = prev;
    behind = water + water_pitch * 8;
    prev = scroll;
    scroll = x * 256 / 256 & 127;
    water = dat_243fb0 + frame * WATER_FRAME + 3 * WATER_BANK;
    frame = (frame + 2) & 7;
    if (rows >= strip)
        n = strip;
    else
        n = rows;
    rows -= strip;
    sub_142cf0(water, behind, land, dst, water_pitch, water_pitch, land_pitch,
               dst_pitch, n, zoom, scroll, prev, x);
    i = 2;
    land += land_pitch * 8;
    dst += n * dst_pitch;
    while (rows > 0) {
        behind = water + water_pitch * 8;
        prev2 = prev;
        prev = scroll;
        scroll = x * (256 + 24 * i++) / 256 & 127;
        water = dat_243fb0 + frame * WATER_FRAME + 4 * WATER_BANK;
        frame = (frame + 2) & 7;
        if (rows >= strip)
            n = strip;
        else
            n = rows;
        rows -= strip;
        sub_142cf0(water, behind, land, dst, water_pitch, water_pitch,
                   land_pitch, dst_pitch, n, zoom, scroll, prev, prev2);
        land += land_pitch * 8;
        dst += n * dst_pitch;
    }
}

/* 0x117a77: draws a picture at (x, y) of the landscape into the view, clipped
 * to its 320x168, scaled as the view is. */
void sub_117a77(const uint8_t *src, uint8_t *dst, int x, int y, int width,
                int height)
{
    int skip;

    x -= dat_33706a.view_x;
    y -= dat_33706a.view_y;
    if (dat_33706a.zoom == 0x10000) {
        if (x > 0 && x + width < 320 && y > 0 && y + height < 168) {
            sub_147572(src, dst + x + y * 320, width, height);
        } else if (x + width > 0 && x < 320 && y + height > 0 && y < 168) {
            if (x + width > 320)
                width -= x + width - 320;
            if (y + height > 168)
                height -= y + height - 168;
            if (x < 0) {
                skip = -x;
                width += x;
                src += skip;
                x = 0;
            }
            if (y < 0) {
                skip = -y;
                src += skip * 320;
                height += y;
                y = 0;
            }
            sub_147572(src, dst + x + y * 320, width, height);
        }
    } else {
        x = (x << 16) / dat_33706a.zoom;
        y = (y << 16) / dat_33706a.zoom;
        width = (width << 16) / dat_33706a.zoom;
        height = (height << 16) / dat_33706a.zoom;
        if (x > 0 && x + width < 320 && y > 0 && y + height < 168) {
            sub_1475a1(src, dst + x + y * 320, width, height,
                       dat_33706a.zoom);
        } else if (x + width > 0 && x < 320 && y + height > 0 && y < 168) {
            if (x + width > 320)
                width -= x + width - 320;
            if (y + height > 168)
                height -= y + height - 168;
            if (x < 0) {
                skip = -(x * dat_33706a.zoom >> 16);
                width += x;
                src += skip;
                x = 0;
            }
            if (y < 0) {
                skip = -(y * dat_33706a.zoom >> 16);
                src += skip * 320;
                height += y;
                y = 0;
            }
            sub_1475a1(src, dst + x + y * 320, width, height,
                       dat_33706a.zoom);
        }
    }
}

/* 0x117cb7: bounds the zoom to 1/65536 to 2 and puts the view's corner around
 * its target, inside the 960x400 landscape. */
void sub_117cb7(void)
{
    int x, y, mid_x, mid_y, right, bottom;

    if (dat_33706a.zoom < 1)
        dat_33706a.zoom = 1;
    if (dat_33706a.zoom > 0x20000)
        dat_33706a.zoom = 0x20000;
    x = dat_33706a.view_qx / 4 + dat_33706a.shake_dx / 512;
    y = dat_33706a.view_qy / 4 + dat_33706a.shake_dy / 512;
    mid_x = x + 160;
    mid_y = y + 84;
    x = mid_x - (dat_33706a.zoom * 160 >> 16);
    y = mid_y - (dat_33706a.zoom * 84 >> 16);
    if (x < 0)
        x = 0;
    if (y < 0)
        y = 0;
    right = x + (dat_33706a.zoom * 320 >> 16);
    bottom = y + (dat_33706a.zoom * 168 >> 16);
    if (right > 959)
        x = 958 - (dat_33706a.zoom * 320 >> 16);
    if (bottom > 399)
        y = 398 - (dat_33706a.zoom * 168 >> 16);
    dat_33706a.view_x = x;
    dat_33706a.view_y = y;
}

/* 0x117de8: draws the view. */
void sub_117de8(void)
{
    if (dat_33706a.zoom == 0x10000)
        sub_116d51(dat_33706a.view_x, dat_33706a.view_y);
    else
        sub_117290(dat_33706a.view_x, dat_33706a.view_y,
                   dat_33706a.zoom);
}

/* 0x117e20: moves the view's target with the mouse and the view towards it, by
 * a fraction that view_follow_mode chooses. `shift` is not set for other values
 * of it, in the original too. */
void sub_117e20(void)
{
    int shift;

    if (dat_16dcc3 != 0) {
        if (dat_33706a.round_running != 0)
            return;
        dat_33706a.view_target_qx = 0x500;
        dat_33706a.view_target_qy = 0x3a0;
    } else {
        if (dat_33706a.view_follow_mode == 0 && dat_33706a.choosing_point == 0
            && dat_16dd43 == 0) {
            dat_33706a.view_target_qx += (dat_3354f4 - dat_335504) * 8;
            dat_33706a.view_target_qy += (dat_3354f0 - dat_335508) * 8;
        }
        if (abs(dat_33706a.view_qx - dat_33706a.view_target_qx)
            + abs(dat_33706a.view_qy - dat_33706a.view_target_qy) < 32)
            dat_33706a.view_follow_mode = 0;
        if (dat_33706a.view_target_qx >= 0xa00)
            dat_33706a.view_target_qx = 0xa00;
        if (dat_33706a.view_target_qx < 0)
            dat_33706a.view_target_qx = 0;
        if (dat_33706a.view_target_qy >= 0x3a0)
            dat_33706a.view_target_qy = 0x3a0;
        if (dat_33706a.view_target_qy < 0)
            dat_33706a.view_target_qy = 0;
    }
    if (dat_33706a.view_follow_mode == 0)
        shift = 3;
    if (dat_33706a.view_follow_mode == 1)
        shift = 2;
    if (dat_33706a.view_follow_mode == 2)
        shift = 6;
    if (dat_33706a.view_follow_mode == 3)
        shift = 4;
    dat_33706a.view_qx += (dat_33706a.view_target_qx - dat_33706a.view_qx) >> shift;
    dat_33706a.view_qy += (dat_33706a.view_target_qy - dat_33706a.view_qy) >> shift;
}

/* 0x117f9d: the screen shake: shake_size is its size, shake_phase its phase,
 * shake_dx and shake_dy the offsets of the view (inferred). */
void sub_117f9d(void)
{
    if (dat_33706a.shake_size == 0)
        return;
    dat_33706a.shake_phase = (dat_33706a.shake_phase + 32) & 255;
    dat_33706a.shake_dy =
        dat_1658af[dat_33706a.shake_phase] * dat_33706a.shake_size / 0x10000;
    dat_33706a.shake_dx = dat_1658af[(dat_33706a.shake_phase + 80) & 255]
                            * (dat_33706a.shake_size / 2) / 0x10000;
    if (dat_33706a.shake_phase == 0) {
        dat_33706a.shake_size = dat_33706a.shake_size * 160 / 256;
        if (dat_33706a.shake_size < 128)
            dat_33706a.shake_size = 0;
    }
}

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

/* 0x1180c2: draws the queued pictures into the view, the last one first. */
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
 * src_pitch says. */
void sub_118117(const uint8_t *src, uint8_t *dst, int x, int y, int width,
                int height, int src_pitch, int dst_pitch)
{
    int skip;

    if (x > 0 && x + width < 320 && y > 0 && y + height < 168) {
        sub_1181f6(src, dst + x + y * 320, width, height, src_pitch, dst_pitch);
    } else if (x + width > 0 && x < 320 && y + height > 0 && y < 168) {
        if (x + width > 320)
            width -= x + width - 320;
        if (y + height > 168)
            height -= y + height - 168;
        if (x < 0) {
            skip = -x;
            width += x;
            src += skip;
            x = 0;
        }
        if (y < 0) {
            skip = -y;
            src += skip * 320;
            height += y;
            y = 0;
        }
        sub_1181f6(src, dst + x + y * 320, width, height, src_pitch, dst_pitch);
    }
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
    dat_33706a.worm_left_landscape = 0;
    dat_33706a.hurt_self = 0;
    dat_33706a.hurt_own_team = 0;
    dat_33706a.long_shot_hit = 0;
    dat_33706a.long_shot_wait = -1;
    dat_33706a.first_worm_out = 0;
    dat_33706a.full_damage_hit = 0;
    dat_33706a.near_miss_own = 0;
    dat_33706a.near_miss_other = 0;
    dat_33706a.hurt_enemy = 0;
    dat_33706a.nearby_cry_ticks = 0;
    dat_33706a.revenge_hit = 0;
    dat_17222c = 0;
    dat_172230 = 0;
    dat_172234 = -1;
    dat_33706a.same_victim_again = 0;
}

/* 0x1182c7: sets the current worm's facing to -1 if it is 0. */
void sub_1182c7(void)
{
    if (dat_33706a.worms[dat_33706a.current_worm].facing == 0)
        dat_33706a.worms[dat_33706a.current_worm].facing = -1;
}

/* 0x1182e5: if dat_16f6c0 is set, sets dat_16f6c8 to 2, which 0x12acc2 acts
 * on, and keeps dat_16f6bc in dat_16f6c4. */
void sub_1182e5(void)
{
    if (dat_16f6c0 != 0) {
        dat_33706a.settle_ticks = 50;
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

    x = dat_33706a.worms[worm].x / 512 - dat_33706a.view_qx / 4;
    if (x < 0)
        x = 0;
    if (x > 320)
        x = 320;
    return (320 - x) * 255 / 320;
}
