/* WRMS.EXE (Worms, Team17, 1995), code object, 0x116d51-0x1183b9. A shared
 * tail ties 0x117cb7-0x1180c2 into one translation unit (docs/units.md),
 * another object than system.c's. It ends after 0x1180c2 and by
 * 0x118413; where between is not shown. */
#include <stdint.h>
#include <stdlib.h>

#include "worms.h"

/* The water: banks of 8 animation frames, each 18 rows of 132 bytes. The five
 * banks end where gfx_screen_buffer begins. */
#define WATER_FRAME (18 * 132)
#define WATER_BANK (8 * WATER_FRAME)


/* Assembly routines outside this unit that compose three layers into dst, front
 * first, a colour with its top bit set showing the layer behind (inferred from
 * the first one's test). A layer whose pitch is not 960 wraps. x0 to x2 are the
 * layers' columns. The second one scales by `zoom`, 65536 to one. */
extern void __cdecl gfx_compose_three_layers(const uint8_t *layer0, const uint8_t *layer1,
                               const uint8_t *layer2, uint8_t *dst, int pitch0,
                               int pitch1, int pitch2, int dst_pitch, int rows,
                               int x0, int x1, int x2);
extern void __cdecl gfx_compose_layers_scaled(const uint8_t *layer0, const uint8_t *layer1,
                               const uint8_t *layer2, uint8_t *dst, int pitch0,
                               int pitch1, int pitch2, int dst_pitch, int rows,
                               int zoom, int x0, int x1, int x2);
/* The scaled form of 0x147572. */
extern void __cdecl gfx_blit_sprite_scaled(const uint8_t *src, uint8_t *dst, int width,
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

/* 0x1cfb50: view_sprite_count of them wait. */
extern queued_t view_sprite_queue[];



void gfx_blit_masked(const uint8_t *src, uint8_t *dst, int width, int height,
                int src_pitch, int dst_pitch);

/* 0x116d51: composes the 320x168 view at (x, y) of the landscape, the two
 * layers behind it and the water in front of and behind it. Water rows scroll
 * 24/256 faster from strip to strip, except the fourth, and the frame advances
 * by 2. From the fifth strip on, the landscape is given the column of a water
 * strip, as in the original. `prev2 = prev;` ahead of the fourth strip is a
 * dead store. */
void view_compose(int x, int y)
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
    frame = input_timer_ticks / 3 & 7;
    land = landscape_pixels + y * 960;
    back = landscape_near_layer + (view_back_row + y / 4) * 324;
    far_layer = landscape_far_layer + (view_far_row + y / 12) * 324;
    dst = gfx_screen_buffer;
    rows = 376 - y - 24;
    if (rows > 168)
        rows = 168;
    gfx_compose_three_layers(land, back, far_layer, dst, land_pitch, back_pitch, far_pitch,
               dst_pitch, rows, x, x >> 1, x / 3);
    land += land_pitch * rows;
    back += back_pitch * rows;
    dst += dst_pitch * rows;
    rows = 168 - rows;
    scroll = x * 184 / 256 & 127;
    water = view_water_frames + frame * WATER_FRAME;
    frame = (frame + 2) & 7;
    if (rows > 7)
        n = 8;
    else
        n = rows;
    gfx_compose_three_layers(land, water, back, dst, land_pitch, water_pitch, back_pitch,
               dst_pitch, n, x, scroll, x >> 1);
    land += land_pitch * 8;
    rows -= 8;
    i = 0;
    dst += dst_pitch * 8;
    for (; i < 2; i++) {
        behind = water + water_pitch * 8;
        prev = scroll;
        scroll = x * (208 + 24 * i) / 256 & 127;
        water = view_water_frames + frame * WATER_FRAME;
        water += (i + 1) * WATER_BANK;
        frame = (frame + 2) & 7;
        n = rows > 7 ? 8 : rows;
        gfx_compose_three_layers(land, water, behind, dst, land_pitch, water_pitch,
                   water_pitch, dst_pitch, n, x, scroll, prev);
        land += land_pitch * 8;
        rows -= 8;
        dst += dst_pitch * 8;
    }
    prev2 = prev;
    behind = water + water_pitch * 8;
    prev = scroll;
    scroll = x * 256 / 256 & 127;
    water = view_water_frames + frame * WATER_FRAME + 3 * WATER_BANK;
    frame = (frame + 2) & 7;
    if (rows > 7)
        n = 8;
    else
        n = rows;
    gfx_compose_three_layers(water, land, behind, dst, water_pitch, land_pitch, water_pitch,
               dst_pitch, n, scroll, x, prev);
    land += land_pitch * 8;
    dst += dst_pitch * 8;
    behind = water + water_pitch * 8;
    prev = scroll;
    rows -= 8;
    scroll = x * 280 / 256 & 127;
    water = view_water_frames + frame * WATER_FRAME + 3 * WATER_BANK;
    frame = (frame + 2) & 7;
    if (rows > 7)
        n = 8;
    else
        n = rows;
    gfx_compose_three_layers(water, behind, land, dst, water_pitch, water_pitch, land_pitch,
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
        water = view_water_frames + frame * WATER_FRAME + 4 * WATER_BANK;
        frame = (frame + 2) & 7;
        n = rows > 7 ? 8 : rows;
        gfx_compose_three_layers(water, behind, land, dst, water_pitch, water_pitch,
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
void view_compose_zoomed(int x, int y, int zoom)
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
    land = landscape_pixels + y * 960;
    back = landscape_near_layer + (view_back_row + y / 4) * 324;
    far_layer = landscape_far_layer + (view_far_row + y / 12) * 324;
    src_rows = 376 - y - 24;
    rows = (src_rows << 16) / zoom;
    dst = gfx_screen_buffer;
    if (rows > 168)
        rows = 168;
    if ((game_state.zoom * rows >> 16) + y / 9 < 200) {
        gfx_compose_layers_scaled(land, back, far_layer, dst, land_pitch, back_pitch,
                   far_pitch, dst_pitch, rows, zoom, x, x >> 1, x / 3);
        land += src_rows * land_pitch;
        back += src_rows * back_pitch;
        dst += rows * dst_pitch;
        rows = 168 - rows;
    } else {
        near_rows = 200 - y / 9;
        near_out = (near_rows << 16) / game_state.zoom;
        gfx_compose_layers_scaled(land, back, far_layer, dst, land_pitch, back_pitch,
                   far_pitch, dst_pitch, near_out, zoom, x, x >> 1, x / 3);
        land += near_rows * land_pitch;
        back += near_rows * back_pitch;
        dst += near_out * dst_pitch;
        rows -= near_out;
        src_rows -= near_rows;
        back_pitch = 0;
        gfx_compose_layers_scaled(land, back, far_layer, dst, land_pitch, back_pitch,
                   far_pitch, dst_pitch, rows, zoom, x, x >> 1, x / 3);
        land += src_rows * land_pitch;
        back += src_rows * back_pitch;
        dst += rows * dst_pitch;
        rows += near_out;
        rows = 168 - rows;
    }
    strip = 0x80000 / zoom;
    frame = input_timer_ticks >> 2 & 7;
    scroll = x * 184 / 256 & 127;
    water = view_water_frames + frame * WATER_FRAME;
    frame = (frame + 2) & 7;
    if (rows >= strip)
        n = strip;
    else
        n = rows;
    rows -= strip;
    gfx_compose_layers_scaled(land, water, back, dst, land_pitch, water_pitch, back_pitch,
               dst_pitch, n, zoom, x, scroll, x >> 1);
    land += land_pitch * 8;
    dst += n * dst_pitch;
    i = 0;
    for (; i < 2; i++) {
        behind = water + water_pitch * 8;
        prev = scroll;
        scroll = x * (208 + 24 * i) / 256 & 127;
        water = view_water_frames + frame * WATER_FRAME;
        water += (i + 1) * WATER_BANK;
        frame = (frame + 2) & 7;
        if (rows >= strip)
            n = strip;
        else
            n = rows;
        rows -= strip;
        gfx_compose_layers_scaled(land, water, behind, dst, land_pitch, water_pitch,
                   water_pitch, dst_pitch, n, zoom, x, scroll, prev);
        land += land_pitch * 8;
        dst += n * dst_pitch;
    }
    prev2 = prev;
    behind = water + water_pitch * 8;
    prev = scroll;
    scroll = x * 256 / 256 & 127;
    water = view_water_frames + frame * WATER_FRAME + 3 * WATER_BANK;
    frame = (frame + 2) & 7;
    if (rows >= strip)
        n = strip;
    else
        n = rows;
    rows -= strip;
    gfx_compose_layers_scaled(water, land, behind, dst, water_pitch, land_pitch, water_pitch,
               dst_pitch, n, zoom, scroll, x, prev);
    land += land_pitch * 8;
    dst += n * dst_pitch;
    prev2 = prev;
    behind = water + water_pitch * 8;
    prev = scroll;
    scroll = x * 256 / 256 & 127;
    water = view_water_frames + frame * WATER_FRAME + 3 * WATER_BANK;
    frame = (frame + 2) & 7;
    if (rows >= strip)
        n = strip;
    else
        n = rows;
    rows -= strip;
    gfx_compose_layers_scaled(water, behind, land, dst, water_pitch, water_pitch, land_pitch,
               dst_pitch, n, zoom, scroll, prev, x);
    i = 2;
    land += land_pitch * 8;
    dst += n * dst_pitch;
    while (rows > 0) {
        behind = water + water_pitch * 8;
        prev2 = prev;
        prev = scroll;
        scroll = x * (256 + 24 * i++) / 256 & 127;
        water = view_water_frames + frame * WATER_FRAME + 4 * WATER_BANK;
        frame = (frame + 2) & 7;
        if (rows >= strip)
            n = strip;
        else
            n = rows;
        rows -= strip;
        gfx_compose_layers_scaled(water, behind, land, dst, water_pitch, water_pitch,
                   land_pitch, dst_pitch, n, zoom, scroll, prev, prev2);
        land += land_pitch * 8;
        dst += n * dst_pitch;
    }
}

/* 0x117a77: draws a picture at (x, y) of the landscape into the view, clipped
 * to its 320x168, scaled as the view is. */
void view_draw_sprite(const uint8_t *src, uint8_t *dst, int x, int y, int width,
                int height)
{
    int skip;

    x -= game_state.view_x;
    y -= game_state.view_y;
    if (game_state.zoom == 0x10000) {
        if (x > 0 && x + width < 320 && y > 0 && y + height < 168) {
            gfx_blit_sprite(src, dst + x + y * 320, width, height);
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
            gfx_blit_sprite(src, dst + x + y * 320, width, height);
        }
    } else {
        x = (x << 16) / game_state.zoom;
        y = (y << 16) / game_state.zoom;
        width = (width << 16) / game_state.zoom;
        height = (height << 16) / game_state.zoom;
        if (x > 0 && x + width < 320 && y > 0 && y + height < 168) {
            gfx_blit_sprite_scaled(src, dst + x + y * 320, width, height,
                       game_state.zoom);
        } else if (x + width > 0 && x < 320 && y + height > 0 && y < 168) {
            if (x + width > 320)
                width -= x + width - 320;
            if (y + height > 168)
                height -= y + height - 168;
            if (x < 0) {
                skip = -(x * game_state.zoom >> 16);
                width += x;
                src += skip;
                x = 0;
            }
            if (y < 0) {
                skip = -(y * game_state.zoom >> 16);
                src += skip * 320;
                height += y;
                y = 0;
            }
            gfx_blit_sprite_scaled(src, dst + x + y * 320, width, height,
                       game_state.zoom);
        }
    }
}

/* 0x117cb7: bounds the zoom to 1/65536 to 2 and puts the view's corner around
 * its target, inside the 960x400 landscape. */
void view_clamp_position(void)
{
    int x, y, mid_x, mid_y, right, bottom;

    if (game_state.zoom < 1)
        game_state.zoom = 1;
    if (game_state.zoom > 0x20000)
        game_state.zoom = 0x20000;
    x = game_state.view_qx / 4 + game_state.shake_dx / 512;
    y = game_state.view_qy / 4 + game_state.shake_dy / 512;
    mid_x = x + 160;
    mid_y = y + 84;
    x = mid_x - (game_state.zoom * 160 >> 16);
    y = mid_y - (game_state.zoom * 84 >> 16);
    if (x < 0)
        x = 0;
    if (y < 0)
        y = 0;
    right = x + (game_state.zoom * 320 >> 16);
    bottom = y + (game_state.zoom * 168 >> 16);
    if (right > 959)
        x = 958 - (game_state.zoom * 320 >> 16);
    if (bottom > 399)
        y = 398 - (game_state.zoom * 168 >> 16);
    game_state.view_x = x;
    game_state.view_y = y;
}

/* 0x117de8: draws the view. */
void view_draw(void)
{
    if (game_state.zoom == 0x10000)
        view_compose(game_state.view_x, game_state.view_y);
    else
        view_compose_zoomed(game_state.view_x, game_state.view_y,
                   game_state.zoom);
}

/* 0x117e20: moves the view's target with the mouse and the view towards it, by
 * a fraction that view_follow_mode chooses. `shift` is not set for other values
 * of it, in the original too. */
void view_follow_target(void)
{
    int shift;

    if (menu_overlay_open != 0) {
        if (game_state.round_running != 0)
            return;
        game_state.view_target_qx = 0x500;
        game_state.view_target_qy = 0x3a0;
    } else {
        if (game_state.view_follow_mode == 0 && game_state.choosing_point == 0
            && panel_open == 0) {
            game_state.view_target_qx += (input_mouse_x - input_mouse_prev_x) * 8;
            game_state.view_target_qy += (input_mouse_y - input_mouse_prev_y) * 8;
        }
        if (abs(game_state.view_qx - game_state.view_target_qx)
            + abs(game_state.view_qy - game_state.view_target_qy) < 32)
            game_state.view_follow_mode = 0;
        if (game_state.view_target_qx >= 0xa00)
            game_state.view_target_qx = 0xa00;
        if (game_state.view_target_qx < 0)
            game_state.view_target_qx = 0;
        if (game_state.view_target_qy >= 0x3a0)
            game_state.view_target_qy = 0x3a0;
        if (game_state.view_target_qy < 0)
            game_state.view_target_qy = 0;
    }
    if (game_state.view_follow_mode == 0)
        shift = 3;
    if (game_state.view_follow_mode == 1)
        shift = 2;
    if (game_state.view_follow_mode == 2)
        shift = 6;
    if (game_state.view_follow_mode == 3)
        shift = 4;
    game_state.view_qx += (game_state.view_target_qx - game_state.view_qx) >> shift;
    game_state.view_qy += (game_state.view_target_qy - game_state.view_qy) >> shift;
}

/* 0x117f9d: the screen shake: shake_size is its size, shake_phase its phase,
 * shake_dx and shake_dy the offsets of the view (inferred). */
void view_shake_step(void)
{
    if (game_state.shake_size == 0)
        return;
    game_state.shake_phase = (game_state.shake_phase + 32) & 255;
    game_state.shake_dy =
        math_sines_256[game_state.shake_phase] * game_state.shake_size / 0x10000;
    game_state.shake_dx = math_sines_256[(game_state.shake_phase + 80) & 255]
                            * (game_state.shake_size / 2) / 0x10000;
    if (game_state.shake_phase == 0) {
        game_state.shake_size = game_state.shake_size * 160 / 256;
        if (game_state.shake_size < 128)
            game_state.shake_size = 0;
    }
}

/* 0x118053: copies a 320x200 screen, from its end. */
void gfx_copy_screen(const uint8_t *src, uint8_t *dst)
{
    int i;

    for (i = 320 * 200 / 4 - 1; i >= 0; i--)
        ((uint32_t *)dst)[i] = ((const uint32_t *)src)[i];
}

/* 0x118076: queues a picture for 0x1180c2. */
void view_queue_sprite(void *sprite, int x, int y, int width, int height)
{
    view_sprite_queue[view_sprite_count].sprite = sprite;
    view_sprite_queue[view_sprite_count].x = x;
    view_sprite_queue[view_sprite_count].y = y;
    view_sprite_queue[view_sprite_count].width = width;
    view_sprite_queue[view_sprite_count].height = height;
    view_sprite_count++;
}

/* 0x1180c2: draws the queued pictures into the view, the last one first. */
void view_draw_queued(void)
{
    while (view_sprite_count > 0) {
        view_sprite_count--;
        view_draw_sprite(view_sprite_queue[view_sprite_count].sprite, gfx_screen_buffer,
                   view_sprite_queue[view_sprite_count].x, view_sprite_queue[view_sprite_count].y,
                   view_sprite_queue[view_sprite_count].width, view_sprite_queue[view_sprite_count].height);
    }
    view_sprite_count = 0;
}

/* 0x118117: copies a picture's pixels that are not 128 to (x, y) of a 320x168
 * view, clipped to it. A clipped top is skipped at 320 bytes a row whatever
 * src_pitch says. */
void gfx_blit_masked_clipped(const uint8_t *src, uint8_t *dst, int x, int y, int width,
                int height, int src_pitch, int dst_pitch)
{
    int skip;

    if (x > 0 && x + width < 320 && y > 0 && y + height < 168) {
        gfx_blit_masked(src, dst + x + y * 320, width, height, src_pitch, dst_pitch);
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
        gfx_blit_masked(src, dst + x + y * 320, width, height, src_pitch, dst_pitch);
    }
}

/* 0x1181f6: copies the pixels that are not 128. */
void gfx_blit_masked(const uint8_t *src, uint8_t *dst, int width, int height,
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
void turn_clear_event_flags(void)
{
    game_state.worm_left_landscape = 0;
    game_state.hurt_self = 0;
    game_state.hurt_own_team = 0;
    game_state.long_shot_hit = 0;
    game_state.long_shot_wait = -1;
    game_state.first_worm_out = 0;
    game_state.full_damage_hit = 0;
    game_state.near_miss_own = 0;
    game_state.near_miss_other = 0;
    game_state.hurt_enemy = 0;
    game_state.nearby_cry_ticks = 0;
    game_state.revenge_hit = 0;
    worm_hurt_most = 0;
    worm_hurt_most_amount = 0;
    worm_hurt_most_wait = -1;
    game_state.same_victim_again = 0;
}

/* 0x1182c7: sets the current worm's facing to -1 if it is 0. */
void worm_default_facing(void)
{
    if (game_state.worms[game_state.current_worm].facing == 0)
        game_state.worms[game_state.current_worm].facing = -1;
}

/* 0x1182e5: if replay_recorded is set, sets replay_state to 2, which 0x12acc2 acts
 * on, and keeps replay_worms_out in replay_worms_out_goal. */
void turn_replay_end_record(void)
{
    if (replay_recorded != 0) {
        game_state.settle_ticks = 50;
        replay_state = 2;
        replay_worms_out_goal = replay_worms_out;
        replay_worms_out = 0;
        landscape_undo_on = 0;
    }
}

/* 0x118323: if game_action_replay_on is set and demo_running is not, sets replay_state to 1,
 * which 0x12acc2 acts on, and calls 0x12a58e. */
void turn_replay_start_record(void)
{
    if (game_action_replay_on != 0 && demo_running == 0) {
        replay_worms_out = 0;
        replay_state = 1;
        replay_recorded = 1;
        gfx_drawn_over_begin();
    }
}

/* 0x118357: 255 for a worm at or left of the view's centre less 160, falling to
 * 0 at 320 pixels right of that (a sound's level by position, inferred). */
int snd_pan_for_worm(int worm)
{
    int x;

    x = game_state.worms[worm].x / 512 - game_state.view_qx / 4;
    if (x < 0)
        x = 0;
    if (x > 320)
        x = 320;
    return (320 - x) * 255 / 320;
}
