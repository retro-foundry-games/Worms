/* WRMS.EXE (Worms, Team17, 1995), code object, 0x129dd7-0x135490: a long
 * translation unit, which ends here (docs/units.md). In it, in address order:
 * what the keyboard's and the sounds' routines keep cleared, two plays of the
 * theme's sound and the cell map cleared (0x129dd7-0x129ee3); the worms'
 * pictures in the cell map, the game's keys, the instant replay (inferred), the
 * view, the shots, the particles, what a blast does to the worms and the pieces
 * thrown out where a shot hits; what a blast leaves behind, the blasts' tick
 * and a shot's end; the blasts' flashes and the ticks of mines and
 * bomblets; the drawing of bomblets and death_debris, and a test and a copy
 * of a picture at a place of the landscape; a piece put into the landscape
 * where the pointer is (a girder, inferred), the pictures saved from under
 * crates and two box tests; what is dropped for the worms to collect
 * (crates, inferred); a line from the worm that it swings on (the
 * rope, inferred), from (line_x, line_y) to (line_end_x, line_end_y)
 * as asked for, with line_length for its length and rope_angle for its angle,
 * its tick and its drawing, and the entry of walkers; and what starts that
 * line in a second way, with bungee_state 2, after a long enough fall, with the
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
 * (inferred) and sets gfx_drawn_over_top to the place files are read to. */
void replay_reset_state(void)
{
    replay_state = 0;
    replay_recording = 0;
    replay_playing = 0;
    replay_pos = 0;
    replay_worms_out = 0;
    replay_recorded = 0;
    landscape_undo_count = 0;
    gfx_drawn_over_top = landscape_file_data;
    landscape_undo_on = 0;
}

/* 0x129e1b: plays the theme's sound, 65 for theme 2, 64 for theme 3, else 14,
 * for a worm, at its place. */
void snd_splash_at_worm(int worm, int volume)
{
    if (landscape_theme == 2)
        snd_play(65, snd_pan_for_worm(worm), volume, worm);
    else if (landscape_theme == 3)
        snd_play(64, snd_pan_for_worm(worm), volume, worm);
    else
        snd_play(14, snd_pan_for_worm(worm), volume, worm);
}

/* 0x129e61: the same at a column in 1/512 pixel, for the current worm. */
void snd_splash_at_x(int x, int volume)
{
    if (landscape_theme == 2)
        snd_play(65, snd_pan_at_x(x), volume, game_state.current_worm);
    else if (landscape_theme == 3)
        snd_play(64, snd_pan_at_x(x), volume, game_state.current_worm);
    else
        snd_play(14, snd_pan_at_x(x), volume, game_state.current_worm);
}

/* 0x129eb7: clears the cell map and the 16 pictures' entries. */
void worm_cellmap_clear(void)
{
    int i;

    for (i = 0; i < 200 * 480; i++)
        ((uint16_t *)landscape_cells)[i] = 0;
    for (i = 0; i < 16; i++)
        worm_cell_pictures[i].used = 0;
}


/* Used by 0x12c9dc. */
extern int32_t weapon_cry_worm, weapon_cry_x;
/* 0x1394ad, 0x13950f, 0x1395ad */
void ai_seed_timed_shot(int n);

/* What a copy drew over: the arguments of 0x12a65c, which keeps the
 * destination's bytes on a stack at gfx_drawn_over_top; at most 256 are kept. */
typedef struct {
    const uint8_t *src;
    uint8_t *dst;
    int32_t width, height;
    int32_t src_pitch, dst_pitch;
} drawn_over_t;
STATIC_ASSERT(saved_t_size, sizeof(drawn_over_t) == 0x18);
extern drawn_over_t gfx_drawn_over[256];

/* 0x129ee3: notes the 16x16 picture of a 320-wide sheet and its place in entry
 * `bit`, and sets that bit in the cells of the map under its pixels that are
 * not 128, clipped to the landscape's top, bottom and sides. A picture whose
 * address lies from 0x26edf0 up to 0x2ac1f0 is taken from the sheet at
 * 0x201db0 instead, at the same offset from there, each line backwards. */
void worm_cellmap_add(int bit, const uint8_t *picture, int x, int y)
{
    int i, j, width, height;
    uint16_t mask;
    const uint8_t *row;

    worm_cell_pictures[bit].used = 1;
    worm_cell_pictures[bit].picture = picture;
    worm_cell_pictures[bit].x = x;
    worm_cell_pictures[bit].y = y;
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
    if (picture >= gfx_sprite_sheet_mirrored[0] && picture < gfx_team_fonts) {
        if (x < 0) {
            width += x;
            picture += x;
            x = 0;
        }
        row = gfx_sprite_sheet[0] + (picture - gfx_sprite_sheet_mirrored[0]);
        for (j = y; j < y + height; j++) {
            for (i = x; i < x + width; i++) {
                if (row[15 - (i - x)] != 128)
                    ((uint16_t *)landscape_cells)[j / 2 * 480 + i / 2] |= mask;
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
                    ((uint16_t *)landscape_cells)[j / 2 * 480 + i / 2] |= mask;
            }
            row += 320;
        }
    }
}

/* 0x12a0c2: takes entry `bit`'s picture out of the cell map, if it is in it:
 * clears the bit in every cell under the 16x16 square at its place, clipped to
 * the landscape. */
void worm_cellmap_remove(int bit)
{
    int i, j, x, y, right, bottom, width, height;
    uint16_t mask;
    uint16_t *row;

    if (worm_cell_pictures[bit].used != 0) {
        x = worm_cell_pictures[bit].x;
        worm_cell_pictures[bit].used = 0;
        mask = (1 << bit) ^ 0xffff;
        y = worm_cell_pictures[bit].y;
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
        bottom = (y + height - 1) / 2 + 1;
        y /= 2;
        right = (x + width - 1) / 2 + 1;
        x /= 2;
        row = landscape_cells[y];
        for (j = y; j < bottom; j++) {
            for (i = x; i < right; i++)
                row[i] &= mask;
            row += 480;
        }
    }
}

/* 0x12a1eb: keeps a worm's picture in the cell map up to date. It is in it if
 * the worm's x is not 0, its square at its saved place reaches the landscape,
 * it is not the current worm while teleport_in_ticks is set, and it is not
 * thrown. A picture that has not changed is left as it is. Then takes out the
 * pictures of all worms whose x is 0. */
void worm_cellmap_update(int worm)
{
    int shown, x, y, dx, i;
    const uint8_t *picture;

    shown = 0;
    if (game_state.worms[worm].x != 0) {
        if (game_state.worms[worm].facing > 0)
            dx = 3 - game_state.worms[worm].picture_dx;
        else
            dx = game_state.worms[worm].picture_dx + 13;
        x = game_state.worms[worm].draw_x / 512 - dx;
        y = game_state.worms[worm].draw_y / 512 - 12
            + game_state.worms[worm].picture_dy;
        if (worm != game_state.current_worm || game_state.teleport_in_ticks == 0) {
            if (x < 960 && x + 16 > 0 && y < 400 && y + 16 > 0) {
                shown = 1;
                picture = game_state.worms[worm].picture;
            }
        }
    }
    if (shown != worm_cell_pictures[worm].used || picture != worm_cell_pictures[worm].picture
        || x != worm_cell_pictures[worm].x || y != worm_cell_pictures[worm].y) {
        worm_cellmap_remove(worm);
        if (shown != 0 && game_state.worms[worm].thrown == 0)
            worm_cellmap_add(worm, picture, x, y);
    }
    for (i = 0; i < 16; i++) {
        if (worm_cell_pictures[i].used != 0 && game_state.worms[i].x == 0)
            worm_cellmap_remove(i);
    }
}

/* 0x12a334: 0x12a1eb for the 16 worms. */
void worm_cellmap_update_all(void)
{
    int i;

    for (i = 0; i < 16; i++)
        worm_cellmap_update(i);
}

/* 0x12a346: 0x1116ed with a mask of 0, which leaves the cell map out of what
 * is solid. It does not read the worm. */
int worm_ground_step_no_cells(int worm, int x, int y, int *out0, int *out1, int direction)
{
    int result;

    game_state.cell_mask = 0;
    result = worm_ground_slope(x, y, out0, out1, direction);
    game_state.cell_mask = 0xffff;
    return result;
}

/* 0x12a374: whether the pixel at (x, y) is solid for a worm: not empty, or in
 * a cell with another worm's bit. */
int worm_pixel_solid_for(int worm, int x, int y)
{
    int result;

    game_state.cell_mask = (1 << worm) ^ 0xffff;
    if (SOLID(x, y))
        result = 1;
    else
        result = 0;
    game_state.cell_mask = 0xffff;
    return result;
}

/* 0x12a406: 0x12b02a with a worm's own bit left out of the cell map. */
int worm_trace_line_for(int worm, int *x, int *y, int old_x, int old_y, int *out1,
               int *out0)
{
    int result;

    game_state.cell_mask = (1 << worm) ^ 0xffff;
    result = landscape_trace_line(x, y, old_x, old_y, out1, out0);
    game_state.cell_mask = 0xffff;
    return result;
}

/* 0x12a44a: unless kamikaze_flying is set, for each worm with thrown and
 * speed_x set: looks for another worm's bit in the cell at its place and 2
 * cells to either side. The worm of the lowest such bit, if its thrown,
 * speed_x, speed_y and animation are all 0, gets the first's speed_x and
 * speed_y, and 1 as its thrown. No caller is known. */
void worm_pass_on_push(void)
{
    int i, j, found;
    uint16_t *cell;

    if (game_state.kamikaze_flying != 0)
        return;
    i = 0;
    while (i < 16) {
        if (game_state.worms[i].thrown != 0
            && game_state.worms[i].speed_x != 0) {
            game_state.cell_mask = (1 << i) ^ 0xffff;
            cell = &landscape_cells[game_state.worms[i].y / 512 / 2]
                              [game_state.worms[i].x / 512 / 2];
            found = (cell[-2] & game_state.cell_mask)
                    | (cell[0] & game_state.cell_mask)
                    | (cell[2] & game_state.cell_mask);
            if (found != 0) {
                j = 0;
                while (!(found & 1) && j++ < 16)
                    found >>= 1;
                if (game_state.worms[j].thrown == 0
                    && game_state.worms[j].speed_x == 0
                    && game_state.worms[j].speed_y == 0
                    && game_state.worms[j].animation == 0) {
                    game_state.worms[j].speed_x =
                        game_state.worms[i].speed_x;
                    game_state.worms[j].speed_y =
                        game_state.worms[i].speed_y;
                    game_state.worms[j].thrown = 1;
                }
            }
        }
        i++;
    }
    game_state.cell_mask = 0xffff;
}

/* 0x12a58e: empties the stack of what is drawn over, and sets landscape_undo_on, with
 * which copies keep what they draw over (0x12808b). */
void gfx_drawn_over_begin(void)
{
    landscape_undo_count = 0;
    gfx_drawn_over_top = landscape_file_data;
    landscape_undo_on = 1;
}

/* 0x12a5b3: puts back what was drawn over, the last first, and clears
 * landscape_undo_on. It leaves landscape_undo_count and gfx_drawn_over_top as they are. */
void gfx_drawn_over_restore(void)
{
    int i, x, y, width, height, pitch;
    uint8_t *kept, *dst;

    i = landscape_undo_count;
    kept = gfx_drawn_over_top;
    while (i != 0) {
        i--;
        width = gfx_drawn_over[i].width;
        pitch = gfx_drawn_over[i].dst_pitch;
        height = gfx_drawn_over[i].height;
        dst = gfx_drawn_over[i].dst;
        dst += pitch * height;
        for (y = height - 1; y >= 0; y--) {
            dst -= pitch;
            kept -= width;
            for (x = width - 1; x >= 0; x--)
                dst[x] = kept[x];
        }
    }
    landscape_undo_on = 0;
}

/* 0x12a65c: keeps the bytes of the rectangle a copy is about to draw over,
 * four at a time, and notes the copy's arguments. With 256 copies kept, or
 * without room below 0x186350 for 8 bytes more than the width on each line, it
 * clears landscape_undo_on, replay_worms_out and replay_recorded instead. */
void gfx_drawn_over_save(const uint8_t *src, uint8_t *dst, int width, int height,
                int src_pitch, int dst_pitch)
{
    int i, y;

    if (landscape_undo_count > 255
        || landscape_file_data + 0x10000 - (width + 8) * height < gfx_drawn_over_top) {
        replay_worms_out = 0;
        replay_recorded = 0;
        landscape_undo_on = 0;
        return;
    }
    gfx_drawn_over[landscape_undo_count].dst = dst;
    gfx_drawn_over[landscape_undo_count].width = width;
    gfx_drawn_over[landscape_undo_count].src = src;
    gfx_drawn_over[landscape_undo_count].height = height;
    gfx_drawn_over[landscape_undo_count].src_pitch = src_pitch;
    gfx_drawn_over[landscape_undo_count].dst_pitch = dst_pitch;
    landscape_undo_count++;
    for (y = 0; y < height; y++) {
        for (i = 0; i < width; i += 4)
            *(uint32_t *)(gfx_drawn_over_top + i) = *(uint32_t *)(dst + i);
        gfx_drawn_over_top += width;
        src += src_pitch;
        dst += dst_pitch;
    }
}

/* 0x12a747: lets go, in the keys by scan code, the cursor keys, space, enter,
 * F1 to F11, M, Alt, 1 to 5 and the keys of scan codes 12 and 13. */
void input_replay_release_keys(void)
{
    input_keys[75] = 0;
    input_keys[77] = 0;
    input_keys[72] = 0;
    input_keys[80] = 0;
    input_keys[57] = 0;
    input_keys[28] = 0;
    input_keys[59] = 0;
    input_keys[60] = 0;
    input_keys[61] = 0;
    input_keys[62] = 0;
    input_keys[63] = 0;
    input_keys[64] = 0;
    input_keys[65] = 0;
    input_keys[66] = 0;
    input_keys[67] = 0;
    input_keys[68] = 0;
    input_keys[87] = 0;
    input_keys[50] = 0;
    input_keys[56] = 0;
    input_keys[2] = 0;
    input_keys[3] = 0;
    input_keys[4] = 0;
    input_keys[5] = 0;
    input_keys[6] = 0;
    input_keys[12] = 0;
    input_keys[13] = 0;
}

/* What 0x12acc2 keeps: the tick count the record starts from, and the number
 * of the record's words to play. */
extern int32_t replay_start_ticks, replay_length;
/* The keys, typing_code's neighbour input_mouse_left and the two numbers at
 * 0x3354f0 as the record has them last. */
extern int32_t input_record_keys, input_record_mouse_left, input_record_mouse_y, input_record_mouse_x;
/* The record: for each tick with a change, its number, then for each value
 * that changed the value, with 1 to 4 in the top four bits. */
extern uint32_t input_replay_record[];

/* 0x12a7e6: marks as down, in the keys by scan code, those whose bits are set:
 * the cursor keys, enter, space, F1 to F11, M, Alt, then 1 to 5 and the keys
 * of scan codes 12 and 13, which get 1 to 7 as their bytes. */
void input_replay_press_keys(uint32_t keys)
{
    if (keys & 1)
        input_keys[75] = 1;
    if (keys & 2)
        input_keys[77] = 1;
    if (keys & 4)
        input_keys[72] = 1;
    if (keys & 8)
        input_keys[80] = 1;
    if (keys & 0x10)
        input_keys[28] = 1;
    if (keys & 0x20)
        input_keys[57] = 1;
    if (keys & 0x40)
        input_keys[59] = 1;
    if (keys & 0x80)
        input_keys[60] = 1;
    if (keys & 0x100)
        input_keys[61] = 1;
    if (keys & 0x200)
        input_keys[62] = 1;
    if (keys & 0x400)
        input_keys[63] = 1;
    if (keys & 0x800)
        input_keys[64] = 1;
    if (keys & 0x1000)
        input_keys[65] = 1;
    if (keys & 0x2000)
        input_keys[66] = 1;
    if (keys & 0x4000)
        input_keys[67] = 1;
    if (keys & 0x8000)
        input_keys[68] = 1;
    if (keys & 0x10000)
        input_keys[87] = 1;
    if (keys & 0x20000)
        input_keys[50] = 1;
    if (keys & 0x40000)
        input_keys[56] = 1;
    if (keys & 0x80000)
        input_keys[2] = 1;
    if (keys & 0x100000)
        input_keys[3] = 2;
    if (keys & 0x200000)
        input_keys[4] = 3;
    if (keys & 0x400000)
        input_keys[5] = 4;
    if (keys & 0x800000)
        input_keys[6] = 5;
    if (keys & 0x1000000)
        input_keys[12] = 6;
    if (keys & 0x2000000)
        input_keys[13] = 7;
}

/* 0x12a92b: the bits of 0x12a7e6 for the keys that are down. */
uint32_t input_replay_keys_mask(void)
{
    uint32_t keys;

    keys = 0;
    if (input_keys[75] != 0)
        keys |= 1;
    if (input_keys[77] != 0)
        keys |= 2;
    if (input_keys[72] != 0)
        keys |= 4;
    if (input_keys[80] != 0)
        keys |= 8;
    if (input_keys[28] != 0)
        keys |= 0x10;
    if (input_keys[57] != 0)
        keys |= 0x20;
    if (input_keys[59] != 0)
        keys |= 0x40;
    if (input_keys[60] != 0)
        keys |= 0x80;
    if (input_keys[61] != 0)
        keys |= 0x100;
    if (input_keys[62] != 0)
        keys |= 0x200;
    if (input_keys[63] != 0)
        keys |= 0x400;
    if (input_keys[64] != 0)
        keys |= 0x800;
    if (input_keys[65] != 0)
        keys |= 0x1000;
    if (input_keys[66] != 0)
        keys |= 0x2000;
    if (input_keys[67] != 0)
        keys |= 0x4000;
    if (input_keys[68] != 0)
        keys |= 0x8000;
    if (input_keys[87] != 0)
        keys |= 0x10000;
    if (input_keys[50] != 0)
        keys |= 0x20000;
    if (input_keys[56] != 0)
        keys |= 0x40000;
    if (input_keys[2] != 0)
        keys |= 0x80000;
    if (input_keys[3] != 0)
        keys |= 0x100000;
    if (input_keys[4] != 0)
        keys |= 0x200000;
    if (input_keys[5] != 0)
        keys |= 0x400000;
    if (input_keys[6] != 0)
        keys |= 0x800000;
    if (input_keys[12] != 0)
        keys |= 0x1000000;
    if (input_keys[13] != 0)
        keys |= 0x2000000;
    return keys;
}

/* 0x12aa78: if the keys, input_mouse_x, input_mouse_y or input_mouse_left have changed,
 * adds to the record the tick's number and each that has. Nothing here holds
 * the record to a length. */
void input_replay_record_tick(void)
{
    uint32_t keys;

    keys = input_replay_keys_mask();
    if (keys != input_record_keys || input_mouse_x != input_record_mouse_x
        || input_mouse_y != input_record_mouse_y || input_mouse_left != input_record_mouse_left) {
        input_replay_record[replay_pos++] = game_state.tick_count & 0xfffffff;
        if (input_mouse_x != input_record_mouse_x)
            input_replay_record[replay_pos++] = input_mouse_x | 0x10000000;
        if (input_mouse_y != input_record_mouse_y)
            input_replay_record[replay_pos++] = input_mouse_y | 0x20000000;
        if (input_mouse_left != input_record_mouse_left)
            input_replay_record[replay_pos++] = input_mouse_left | 0x30000000;
        if (keys != input_record_keys)
            input_replay_record[replay_pos++] = keys | 0x40000000;
        input_record_keys = keys;
        input_record_mouse_x = input_mouse_x;
        input_record_mouse_y = input_mouse_y;
        input_record_mouse_left = input_mouse_left;
    }
}

/* 0x12ab9d: plays a tick of the record: lets the keys go, takes the tick's
 * changes if the record's next word is its number, and sets input_mouse_left and the
 * keys from what the record has last. The two numbers at 0x3354f0 are read
 * from it and not put back. */
void input_replay_play_tick(void)
{
    input_replay_release_keys();
    if (replay_pos < replay_length) {
        if ((game_state.tick_count & 0xfffffff) == input_replay_record[replay_pos]) {
            replay_pos++;
            if ((input_replay_record[replay_pos] & 0xf0000000) == 0x10000000)
                input_record_mouse_x = input_replay_record[replay_pos++] & 0xfffffff;
            if ((input_replay_record[replay_pos] & 0xf0000000) == 0x20000000)
                input_record_mouse_y = input_replay_record[replay_pos++] & 0xfffffff;
            if ((input_replay_record[replay_pos] & 0xf0000000) == 0x30000000)
                input_record_mouse_left = input_replay_record[replay_pos++] & 0xfffffff;
            if ((input_replay_record[replay_pos] & 0xf0000000) == 0x40000000)
                input_record_keys = input_replay_record[replay_pos++] & 0xfffffff;
        }
        input_mouse_left = input_record_mouse_left;
        input_replay_press_keys(input_record_keys);
    }
}

/* 0x12acc2: does what replay_state asks for, then a tick of the playing, if
 * replay_playing is set, and of the recording, if replay_recording is. For 1 it starts a
 * record: empties the stack of what is drawn over, calls 0x11041d and notes
 * the tick count. For 2 it ends it and, if it is not empty, goes back to where
 * it started (0x110437, 0x12a5b3, the tick count) and starts playing it, with
 * the screen faded out and in and the weapon's sound for some of stock_index's
 * values. */
void input_replay_tick(void)
{
    if (replay_state == 1) {
        replay_state = 0;
        gfx_drawn_over_begin();
        match_replay_save_state();
        replay_start_ticks = input_timer_ticks;
        replay_playing = 0;
        replay_pos = 0;
        input_record_keys = -1;
        input_record_mouse_x = -1;
        input_record_mouse_y = -1;
        input_record_mouse_left = -1;
        replay_recording = game_state.tick_count;
    }
    if (replay_state == 2) {
        replay_sign_blink = 3;
        replay_state = 3;
        if (replay_recording != 0) {
            replay_length = replay_pos;
            if (replay_length > 16000)
                replay_length = 16000;
            replay_recording = 0;
        }
        if (replay_length != 0) {
            pal_fade_wait(0);
            match_replay_restore_state();
            gfx_drawn_over_restore();
            input_timer_ticks = replay_start_ticks;
            replay_pos = 0;
            input_record_keys = -1;
            input_record_mouse_x = -1;
            input_record_mouse_y = -1;
            input_record_mouse_left = -1;
            replay_playing = 1;
            worm_draw_name_labels();
            view_draw_frame();
            pal_fade_wait(255);
            if (game_state.stock_index == 0 || game_state.stock_index == 1)
                snd_play(43, snd_pan_for_worm(game_state.current_worm), 255,
                           game_state.current_worm);
            if (game_state.stock_index == 19)
                snd_play(38, snd_pan_for_worm(game_state.current_worm), 255,
                           game_state.current_worm);
            if (game_state.stock_index == 7)
                snd_play(22, snd_pan_for_worm(game_state.current_worm), 255,
                           game_state.current_worm);
            input_timer_ticks = game_state.tick_count + 2;
        }
    }
    if (replay_playing != 0)
        input_replay_play_tick();
    if (replay_recording != 0)
        input_replay_record_tick();
}

/* 0x12ae82: has the view follow (x, y), which moves by (dx, dy). If the
 * pointer's move, times 8, is beyond dx or dy, the view is left alone for 1500
 * calls: view_follow_mode is 0 while view_hold_ticks counts them down. With dx
 * 0x78000 and dy 0 the view goes to the point; else, if it moves,
 * view_target_qx and view_target_qy (the view in quarter pixels, the point 160
 * and 112 into it, inferred) are moved to keep the point within a window. For a
 * point rising the original moves it by 64 where the test uses 96; and where
 * view_target_qx is above 0xf00 it sets view_target_qy, not view_target_qx, to
 * 0xf00. */
void view_follow_point(int x, int y, int dx, int dy)
{
    int left, top;

    if (abs((input_mouse_prev_x - input_mouse_x) * 8) > abs(dx)
        || abs((input_mouse_prev_y - input_mouse_y) * 8) > abs(dy))
        view_hold_ticks = 1500;
    if (view_hold_ticks != 0) {
        game_state.view_follow_mode = 0;
        view_hold_ticks--;
    } else {
        if (dx == 0x78000 && dy == 0) {
            game_state.view_target_qx = x * 4 - 640;
            game_state.view_target_qy = y * 4 - 448;
            game_state.view_follow_mode = 1;
            game_state.settle_ticks = 50;
        } else if (dx != 0 || dy != 0) {
            left = game_state.view_target_qx / 4;
            top = game_state.view_target_qy / 4;
            if (dx > 0) {
                if (x - 192 > left)
                    game_state.view_target_qx = (x - 192) * 4;
            } else {
                if (x - 128 < left)
                    game_state.view_target_qx = (x - 128) * 4;
            }
            if (dy > 0) {
                if (y - 72 > top)
                    game_state.view_target_qy = (y - 72) * 4;
            } else {
                if (y - 96 < top)
                    game_state.view_target_qy = (y - 64) * 4;
            }
            if (game_state.view_target_qx < 0)
                game_state.view_target_qx = 0;
            if (game_state.view_target_qx > 0xf00)
                game_state.view_target_qy = 0xf00;
            if (game_state.view_target_qy < 0)
                game_state.view_target_qy = 0;
            if (game_state.view_target_qy > 0x640)
                game_state.view_target_qy = 0x640;
        }
        game_state.view_follow_mode = 1;
    }
    game_state.settle_ticks = 50;
}

/* 0x12b02a: moves from (old_x, old_y) towards (*x, *y), a pixel at a time
 * along the longer axis, to the first solid point. Leaves the last point
 * before it in (*x, *y), and puts the solid point in (*out1, *out0) and
 * returns 1; else returns 0, or 1 with the destination in (*out1, *out0) if
 * that is solid. Returns 0 at once if the destination is above line 8 or below
 * line 400, or is the start. fx and fy hold the destination, then the other
 * axis' position in 1/65536 pixel. It ends in a jump to the pops of
 * 0x12a65c. */
int landscape_trace_line(int *x, int *y, int old_x, int old_y, int *out1, int *out0)
{
    int dy, to_x, to_y, dx, step_x, step_y, fx, fy, row;

    fx = *x;
    fy = *y;
    *x = old_x;
    *y = old_y;
    to_x = fx;
    to_y = fy;
    *out1 = fx;
    *out0 = fy;
    if (fy < 8 || fy > 400)
        return 0;
    dx = fx - old_x;
    dy = fy - old_y;
    if (dx == 0 && dy == 0)
        return 0;
    if (abs(dx) > abs(dy)) {
        fy = old_y << 16;
        dy = (dy << 16) / abs(dx);
        if (dx > 0)
            step_x = 1;
        else
            step_x = -1;
        while (old_x != to_x + step_x) {
            if (SOLID(old_x, fy >> 16)) {
                *out1 = old_x;
                *out0 = fy >> 16;
                return 1;
            }
            *x = old_x;
            *y = fy >> 16;
            old_x += step_x;
            fy += dy;
        }
    } else {
        fx = old_x << 16;
        row = old_y;
        dx = (dx << 16) / abs(dy);
        if (dy > 0)
            step_y = 1;
        else
            step_y = -1;
        while (row != to_y + step_y) {
            if (SOLID(fx >> 16, row)) {
                *out1 = fx >> 16;
                *out0 = row;
                return 1;
            }
            *x = fx >> 16;
            *y = row;
            fx += dx;
            row += step_y;
        }
    }
    if (SOLID(to_x, to_y)) {
        *out1 = to_x;
        *out0 = to_y;
        return 1;
    }
    return 0;
}

/* 0x12b335: takes the first free entry of blasts for (x, y, strength,
 * arg3, arg4), x and y in 1/512 pixel, plays sound 55 and adds to shake_size.
 * With opt_banzai set the strength is half as much again, at most 90. Outside
 * the lines -32 to 381, only a point at y 0 or less, or one right of pixel
 * 960, does anything. With the eight entries taken, the original reads the 4
 * bytes after them (gap_1854). */
void weapon_blast_add(int x, int y, int strength, int arg3, int arg4)
{
    int i;

    if (y < 0x2fc00 && y > -0x4000) {
        i = 0;
        while (i < 8 && game_state.blasts[i].x != 0)
            i++;
        if (game_state.blasts[i].x == 0 && i < 8) {
            if (x == 0)
                x = -1;
            game_state.blasts[i].x = x;
            game_state.blasts[i].y = y;
            game_state.blasts[i].age = 0;
            if (opt_banzai != 0) {
                strength = strength * 3 / 2;
                if (strength > 90)
                    strength = 90;
            }
            game_state.blasts[i].radius = strength;
            game_state.blasts[i].damage = arg3;
            game_state.blasts[i].centre_drop = arg4;
            if (strength > 40) {
                snd_play(55, snd_pan_at_x(x - 0x14000), 255,
                           game_state.current_worm);
                snd_play(55, snd_pan_at_x(x + 0x14000), 255,
                           game_state.current_worm);
            } else {
                snd_play(55, snd_pan_at_x(x), strength * 3 + 32,
                           game_state.current_worm);
            }
            game_state.view_follow_mode = 0;
            if (strength > 40)
                game_state.shake_size += 0xe00;
            else if (strength >= 32)
                game_state.shake_size += 0xa00;
            else
                game_state.shake_size += 0x400;
        }
    } else if (y <= 0 || !(x <= 0x78000)) {
        game_state.shake_size += 0x200;
        snd_play(55, snd_pan_at_x(x), 64, game_state.current_worm);
    }
}

/* 0x12b4d2: takes 250 from turn_ticks_left, leaving at least 1. */
void turn_take_time(void)
{
    game_state.turn_ticks_left -= 250;
    if (game_state.turn_ticks_left <= 0)
        game_state.turn_ticks_left = 1;
}

/* 0x12b4f5: starts the first five entries of bomblets at 8 above (x, y),
 * each with a random upward speed (the fields are inferred to be position,
 * speed, kind and counters). */
void weapon_cluster_bomblets(int x, int y)
{
    int i;

    for (i = 0; i < 5; i++) {
        game_state.bomblets[i].speed_x = random_range(-0x300, 0x300);
        game_state.bomblets[i].speed_y = random_range(-0x800, -0x400);
        game_state.bomblets[i].x = x;
        game_state.bomblets[i].y = y - 8;
        game_state.bomblets[i].spin = 0;
        game_state.bomblets[i].fuse = 0;
        game_state.bomblets[i].weapon = 0;
    }
}

/* 0x12b558: as 0x12b4f5, faster, with 54 in weapon. */
void weapon_banana_bomblets(int x, int y)
{
    int i;

    for (i = 0; i < 5; i++) {
        game_state.bomblets[i].x = x;
        game_state.bomblets[i].y = y - 8;
        game_state.bomblets[i].speed_x = random_range(-0x200, 0x200);
        game_state.bomblets[i].speed_y = random_range(-0xc00, -0x800);
        game_state.bomblets[i].spin = 0;
        game_state.bomblets[i].fuse = 0;
        game_state.bomblets[i].weapon = 54;
    }
}

/* 0x12b5c2: as 0x12b558, with other speeds and 67 in weapon. */
void weapon_banana2_bomblets(int x, int y)
{
    int i;

    for (i = 0; i < 5; i++) {
        game_state.bomblets[i].x = x;
        game_state.bomblets[i].y = y - 8;
        game_state.bomblets[i].speed_x = random_range(-0x100, 0x100);
        game_state.bomblets[i].speed_y = random_range(-0xa00, -0x600);
        game_state.bomblets[i].spin = 0;
        game_state.bomblets[i].fuse = 0;
        game_state.bomblets[i].weapon = 67;
    }
}

/* 0x12b62c: starts the first eight entries of bomblets in a slanting line
 * from line 0 upwards, 112 pixels to one side of pointer_qx (in quarter
 * pixels) and moving towards it, and sets weapon_airstrike_bombs. */
void weapon_airstrike_start(void)
{
    int i, x, y, dx, step;

    x = game_state.pointer_qx / 4;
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
        game_state.bomblets[i].x = x;
        game_state.bomblets[i].y = y;
        game_state.bomblets[i].speed_x = dx;
        game_state.bomblets[i].speed_y = 1;
        game_state.bomblets[i].spin = 0;
        game_state.bomblets[i].fuse = 0;
        game_state.bomblets[i].weapon = 0;
        y -= 0x1400;
        x += step;
    }
    weapon_airstrike_bombs = 1;
}

/* 0x12b6be: with choosing_point set, the weapon panel shut and
 * turn_clock_stopped 0: draws a 16 by 14 picture (a pointer on the landscape,
 * inferred) at the point (pointer_qx, pointer_qy) in quarter pixels, one of two
 * by teleport_pointer. */
void weapon_draw_target_pointer(void)
{
    if (game_state.choosing_point != 0 && panel_open == 0
        && game_state.turn_clock_stopped == 0) {
        game_state.view_target_qx = game_state.pointer_qx - 640;
        game_state.view_target_qy = game_state.pointer_qy - 308;
        game_state.view_follow_mode = 0;
        if (game_state.teleport_pointer != 0)
            view_queue_sprite(gfx_sprite_sheet[559] + 256, game_state.pointer_qx / 4,
                       game_state.pointer_qy / 4, 16, 14);
        else
            view_queue_sprite(gfx_sprite_sheet[545] + 256, game_state.pointer_qx / 4,
                       game_state.pointer_qy / 4, 16, 14);
    }
}

/* 0x12b76b: draws the current worm's 6 by 6 sight 30 pixels away at the angle
 * aim_angle (256 to a turn; in steps of 32 for weapon 16), if the worm is at
 * rest with a weapon that aims (inferred), and sets sight_hidden back to 0.
 * aim_dx and aim_dy are left with the sight's distance across and up.
 */
void weapon_draw_sight(void)
{
    int worm, facing, x, y;

    worm = game_state.current_worm;
    if (game_state.controls_locked == 0 && game_state.turn_actions_left != 0
        && game_state.sight_hidden == 0 && worm_sight_off == 0
        && game_state.worms[worm].jump_phase == 0 && game_state.dig_ticks == 0
        && game_state.worms[worm].speed_x == 0
        && abs(game_state.worms[worm].speed_y) < 0x100
        && game_state.worms[worm].animation == 0
        && (game_state.worms[worm].weapon == 0
            || game_state.worms[worm].weapon == 43
            || game_state.worms[worm].weapon == 4
            || game_state.worms[worm].weapon == 11
            || game_state.worms[worm].weapon == 36
            || game_state.worms[worm].weapon == 54
            || game_state.worms[worm].weapon == 67
            || game_state.worms[worm].weapon == 16
            || game_state.worms[worm].weapon == 31
            || game_state.worms[worm].weapon == 39
            || game_state.worms[worm].weapon == 47
            || (game_state.worms[worm].weapon == 56
                && game_state.rope_state == 1)
            || game_state.worms[worm].weapon == 6)) {
        facing = game_state.worms[worm].facing;
        if (facing == 0)
            facing = -1;
        if (game_state.worms[worm].weapon == 16) {
            game_state.aim_dy =
                math_sines_256[game_state.aim_angle & 0xe0] * 30 / 0x10000;
            game_state.aim_dx =
                math_sines_256[(game_state.aim_angle + 64) & 0xe0] * 30 / 0x10000
                * facing;
        } else {
            game_state.aim_dy =
                math_sines_256[game_state.aim_angle & 0xff] * 30 / 0x10000;
            game_state.aim_dx =
                math_sines_256[(game_state.aim_angle + 64) & 0xff] * 30 / 0x10000
                * facing;
        }
        x = game_state.worms[worm].x / 512 + 4;
        y = game_state.worms[worm].y / 512 - 6;
        if (game_state.worms[worm].facing <= 0)
            x -= 8;
        x += game_state.aim_dx;
        y -= game_state.aim_dy;
        view_queue_sprite(gfx_sprite_sheet[310] + 256, x - 3, y, 6, 6);
    }
    game_state.sight_hidden = 0;
}

/* 0x12b991: with homing_target_set and homing_target_x set, draws a 6 by 6
 * picture at (homing_target_x, homing_target_y). */
void weapon_draw_homing_target(void)
{
    if (game_state.homing_target_set != 0 && game_state.homing_target_x != 0)
        view_queue_sprite(gfx_sprite_sheet[310] + 264, game_state.homing_target_x,
                   game_state.homing_target_y, 6, 6);
}

/* 0x12b9c7: while impact_frame is not 0, counts it up by 2, setting
 * settle_ticks to 50; past 64 it goes back to 0, with turn_actions_left. */
void weapon_impact_tick(void)
{
    if (game_state.impact_frame != 0) {
        game_state.settle_ticks = 50;
        game_state.impact_frame += 2;
        if (game_state.impact_frame > 64) {
            game_state.impact_frame = 0;
            game_state.turn_actions_left = 0;
        }
    }
}

/* 0x12ba01: while impact_frame is not 0, draws a 16 by 5 picture at (impact_x,
 * impact_y): the one at impact_picture, 16 further right for each 16 of
 * impact_frame. */
void weapon_impact_draw(void)
{
    if (game_state.impact_frame != 0)
        view_queue_sprite(game_state.impact_picture + game_state.impact_frame / 16 * 16,
                   game_state.impact_x / 512, game_state.impact_y / 512,
                   16, 5);
}

/* 0x12ba66: fires `weapon` from the current worm, if the first entry of
 * timed_shots is free: starts it ahead of and above the worm, with a speed
 * along the aim (aim_dx, aim_dy) times shot_power less 15 (the
 * strength of the shot, inferred). For weapon 11 it starts closer, slower and
 * with sound 38; for any other, with ai_playing set, it calls 0x1394ad and
 * gives it no speed here. */
void weapon_fire_timed(int weapon)
{
    int i;

    i = 0;
    if (game_state.timed_shots[i].x != 0)
        return;
    game_state.timed_shots[i].life_or_kind = weapon;
    if (WORM.facing == 1)
        game_state.timed_shots[i].x = WORM.x + 0xc00;
    else
        game_state.timed_shots[i].x = WORM.x - 0xc00;
    game_state.timed_shots[i].y = WORM.y - 0x1800;
    game_state.timed_shots[i].kind_or_fuse = game_state.fuse_ticks;
    if (weapon == 4)
        game_state.long_shot_wait = 125;
    if (weapon == 11) {
        if (WORM.facing == 1)
            game_state.timed_shots[i].x = WORM.x + 0x600;
        else
            game_state.timed_shots[i].x = WORM.x - 0x600;
        game_state.timed_shots[i].y = WORM.y - 0x800;
        game_state.timed_shots[i].speed_x =
            (game_state.shot_power - 15) * game_state.aim_dx * 64 / 256;
        game_state.timed_shots[i].speed_y =
            -((game_state.shot_power - 15) * game_state.aim_dy * 64 / 256);
        if (game_state.timed_shots[i].speed_x > 0)
            game_state.timed_shots[i].picture = gfx_sprite_sheet[194] + 64;
        else
            game_state.timed_shots[i].picture = gfx_sprite_sheet_mirrored[194] + 64;
        game_state.squash_ticks = 0;
        game_state.timed_shots[i].kind_or_fuse = 250;
        snd_play(38, snd_pan_at_x(game_state.timed_shots[i].x), 255,
                   game_state.current_worm);
    } else {
        game_state.timed_shots[i].picture = gfx_sprite_sheet[310] + 240;
        if (ai_playing != 0) {
            ai_seed_timed_shot(i);
        } else {
            game_state.timed_shots[i].speed_x =
                (game_state.shot_power - 15) * game_state.aim_dx * 349
                / 256;
            game_state.timed_shots[i].speed_y =
                -((game_state.shot_power - 15) * game_state.aim_dy * 349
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
void landscape_find_surface_offset(int x, int y, int *out_x, int *out_y)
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
void weapon_bounce(int x, int y, int *speed_x, int *speed_y, int slow)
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
 * current worm's weapon_damage, and five pieces (0x12b558) from the point. */
void weapon_banana_explode(int x, int y)
{
    weapon_blast_add((x - 12) * 512, (y - 24) * 512, 56, WORM.weapon_damage, 0);
    weapon_banana_bomblets(x * 512, y * 512);
}

/* 0x12c8fa: as 0x12c8b6, with 0x12b5c2's pieces. */
void weapon_banana2_explode(int x, int y)
{
    weapon_blast_add((x - 12) * 512, (y - 24) * 512, 56, WORM.weapon_damage, 0);
    weapon_banana2_bomblets(x * 512, y * 512);
}

/* 0x12c93e: as 0x12c8b6, of strength 23, with 30 and 10 as the other
 * arguments and 0x12b4f5's pieces. */
void weapon_cluster_explode(int x, int y)
{
    weapon_blast_add((x - 12) * 512, (y - 24) * 512, 23, 30, 10);
    weapon_cluster_bomblets(x * 512, y * 512);
}

/* 0x12c977: clears the current worm's walking and jump_phase and
 * turn_actions_left, sets controls_locked and starts an explosion of strength
 * 75. */
void weapon_dynamite_explode(int x, int y)
{
    WORM.walking = 0;
    WORM.jump_phase = 0;
    game_state.controls_locked = 1;
    game_state.turn_actions_left = 0;
    weapon_blast_add((x - 24) * 512, (y - 24) * 512, 75, WORM.weapon_damage, 2);
}

/* 0x12c9dc: for entry n of timed_shots: for each worm in play less than 128
 * pixels from it, notes the worm in weapon_cry_worm, the entry's x in weapon_cry_x,
 * and its kind_or_fuse less 33 in nearby_cry_ticks. */
void weapon_timed_shot_near_cry(int n)
{
    int i, x, y, dx, dy;

    x = game_state.timed_shots[n].x;
    y = game_state.timed_shots[n].y;
    for (i = 0; i < 16; i++) {
        if (game_state.worms[i].x != 0) {
            dx = (game_state.worms[i].x - x) / 512;
            dy = (game_state.worms[i].y - y) / 512;
            if (dx * dx + dy * dy < 0x4000) {
                weapon_cry_worm = i;
                weapon_cry_x = x;
                game_state.nearby_cry_ticks =
                    game_state.timed_shots[n].kind_or_fuse - 33;
            }
        }
    }
}

/* 0x12ca71: the tick of the shot 0x12ba66 starts, entry 0 of timed_shots. First
 * counts nearby_cry_ticks down and plays one of sounds 16, 23 and 31 when it
 * reaches 0. Then moves the shot, with gravity added to its speed down
 * (inferred); it bounces off what it hits (0x12c038, weapon 4 noting a
 * hard one in squash_ticks, which sets its picture); when its count at
 * kind_or_fuse reaches 0 its weapon says what happens, and off the landscape's
 * bottom or sides it is dropped. The loops over one entry are what leaves i and
 * the entry's offset apart, as in the original. */
void weapon_timed_shot_tick(void)
{
    int i, kind, x, y, old_x, old_y, vx, vy, out1, out0, hit;

    if (game_state.nearby_cry_ticks != 0 && --game_state.nearby_cry_ticks == 0) {
        kind = random_range(0, 2);
        if (kind == 0)
            snd_play(16, snd_pan_at_x(weapon_cry_x), 255, weapon_cry_worm);
        if (kind == 1)
            snd_play(23, snd_pan_at_x(weapon_cry_x), 255, weapon_cry_worm);
        if (kind == 2)
            snd_play(31, snd_pan_at_x(weapon_cry_x), 255, weapon_cry_worm);
    }
    for (i = 0; i < 1; i++) {
        if (game_state.timed_shots[i].x != 0) {
            game_state.timed_shots[i].old_y =
                game_state.timed_shots[i].y;
            game_state.timed_shots[i].old_x =
                game_state.timed_shots[i].x;
            game_state.timed_shots[i].x +=
                game_state.timed_shots[i].speed_x;
            game_state.timed_shots[i].y +=
                game_state.timed_shots[i].speed_y;
            if (ai_playing != 0) {
                game_state.timed_shots[i].speed_y =
                    game_state.timed_shots[i].speed_y
                    + game_state.gravity;
            } else if (game_state.timed_shots[i].speed_y < 0x4000
                       && (game_state.timed_shots[i].speed_y != 0
                           || game_state.timed_shots[i].speed_x != 0)) {
                game_state.timed_shots[i].speed_y =
                    (game_state.timed_shots[i].speed_y
                     + game_state.gravity)
                    | 1;
            }
            x = game_state.timed_shots[i].x / 512;
            y = game_state.timed_shots[i].y / 512;
            old_x = game_state.timed_shots[i].old_x / 512;
            old_y = game_state.timed_shots[i].old_y / 512;
            game_state.timed_shots[i].kind_or_fuse--;
            if (game_state.timed_shots[i].life_or_kind == 11) {
                if ((game_state.timed_shots[i].kind_or_fuse & 0xf) == 0)
                    snd_play(29, snd_pan_at_x(x << 9), 48,
                               game_state.current_worm);
                game_state.settle_ticks = 50;
                hit = worm_trace_line_for(game_state.current_worm, &x, &y,
                                 old_x, old_y, &out1, &out0);
            } else {
                view_follow_point(x, y, game_state.timed_shots[i].speed_x,
                           game_state.timed_shots[i].speed_y);
                if (y > 8)
                    hit = worm_trace_line_for(game_state.current_worm, &x, &y,
                                     old_x, old_y, &out1, &out0);
                else
                    hit = 0;
            }
            if (game_state.nearby_cry_ticks == 0 && weapon_cry_x == 0
                && game_state.timed_shots[i].speed_x == 0
                && game_state.timed_shots[i].speed_y == 0
                && game_state.timed_shots[i].kind_or_fuse > 37
                && game_state.timed_shots[i].life_or_kind == 4)
                weapon_timed_shot_near_cry(i);
            if (game_state.squash_ticks != 0) {
                if (game_state.squash_ticks > 0) {
                    game_state.squash_ticks--;
                    game_state.timed_shots[i].picture = gfx_sprite_sheet[310] + 272;
                    game_state.squash_dx = 0;
                    game_state.squash_dy = -1;
                } else if (game_state.squash_ticks < 0) {
                    game_state.squash_ticks++;
                    game_state.timed_shots[i].picture = gfx_sprite_sheet[310] + 280;
                    game_state.squash_dx = -1;
                    game_state.squash_dy = 1;
                }
                if (game_state.squash_ticks == 0) {
                    game_state.timed_shots[i].picture = gfx_sprite_sheet[310] + 240;
                    game_state.squash_dx = 0;
                    game_state.squash_dy = 0;
                }
            }
            if (hit != 0) {
                game_state.timed_shots[i].x = x << 9;
                game_state.timed_shots[i].y = y << 9;
                vx = game_state.timed_shots[i].speed_x;
                vy = game_state.timed_shots[i].speed_y;
                weapon_bounce(x, y, &vx, &vy, game_state.bounce);
                if (game_state.timed_shots[i].life_or_kind == 11) {
                    vx /= 2;
                    vy /= 2;
                    game_state.timed_shots[i].x += vx;
                    game_state.timed_shots[i].y += vy;
                    game_state.timed_shots[i].speed_x = vx;
                    game_state.timed_shots[i].speed_y = vy;
                } else {
                    game_state.timed_shots[i].x += vx;
                    game_state.timed_shots[i].y += vy;
                    if (game_state.timed_shots[i].life_or_kind == 4) {
                        if (game_state.timed_shots[i].speed_x != vx
                            && abs(vx) > 256)
                            game_state.squash_ticks = 4;
                        if (game_state.timed_shots[i].speed_y != vy
                            && abs(vy) > 256)
                            game_state.squash_ticks = -4;
                    }
                    game_state.timed_shots[i].speed_x = vx;
                    game_state.timed_shots[i].speed_y = vy;
                }
            }
            if (game_state.timed_shots[i].kind_or_fuse <= 0) {
                if (game_state.timed_shots[i].life_or_kind == 54)
                    weapon_banana_explode(x, y);
                else if (game_state.timed_shots[i].life_or_kind == 67)
                    weapon_banana2_explode(x, y);
                else if (game_state.timed_shots[i].life_or_kind == 36)
                    weapon_cluster_explode(x, y);
                else if (game_state.timed_shots[i].life_or_kind == 11)
                    weapon_dynamite_explode(x, y);
                else if (game_state.team_bonuses[game_state.current_worm / 4]
                             .strong_shell != 0)
                    weapon_blast_add((x - 24) << 9, (y - 24) << 9, 75,
                               WORM.weapon_damage * 2, 2);
                else
                    weapon_blast_add((x - 16) << 9, (y - 24) << 9, 45,
                               WORM.weapon_damage, 5);
                game_state.timed_shots[i].x = 0;
            }
            if (y > 382 || (uint32_t)x > 960) {
                if ((game_state.timed_shots[i].life_or_kind == 4
                     || game_state.timed_shots[i].life_or_kind == 36)
                    && random_range(0, 4) == 0)
                    snd_play(41, snd_pan_at_x(x << 9), 128,
                               game_state.current_worm);
                else if (y > 382)
                    snd_splash_at_x(x << 9, 128);
                game_state.timed_shots[i].x = 0;
                if (game_state.timed_shots[i].life_or_kind == 11) {
                    WORM.walking = 0;
                    WORM.jump_phase = 0;
                    game_state.controls_locked = 1;
                    game_state.turn_actions_left = 0;
                }
            }
        }
    }
}

/* 0x12d03b: draws the shot, entry 0 of timed_shots: for weapon 11 one of the
 * pictures from picture on, 16 apart, chosen by the count at kind_or_fuse,
 * 16 by 13; for others the 6 by 6 picture, moved by squash_dx and
 * squash_dy. Both ends are the call in 0x12b6be. */
void weapon_timed_shot_draw(void)
{
    int i, frame, x;

    for (i = 0; i < 1; i++) {
        if (game_state.timed_shots[i].x != 0) {
            if (game_state.timed_shots[i].life_or_kind == 11) {
                frame = 8 - game_state.timed_shots[i].kind_or_fuse / 50 * 2
                        + (game_state.timed_shots[i].kind_or_fuse / 4 & 1);
                if (frame < 0)
                    frame += 2;
                x = game_state.timed_shots[i].x / 512;
                if (game_state.timed_shots[i].picture
                    == gfx_sprite_sheet_mirrored[194] + 64)
                    x -= 14;
                view_queue_sprite(game_state.timed_shots[i].picture + frame * 16, x,
                           game_state.timed_shots[i].y / 512 - 11, 16,
                           13);
            } else {
                view_queue_sprite(game_state.timed_shots[i].picture,
                           game_state.timed_shots[i].x / 512
                               + game_state.squash_dx,
                           game_state.timed_shots[i].y / 512 - 3
                               + game_state.squash_dy,
                           6, 6);
            }
        }
    }
}

/* 0x12d136: starts what the current worm sends off with `weapon` as entry 0 of
 * shots, if that is free: 0 and 2 are shot along the aim with the
 * strength shot_power, 1 with a fixed one, 34 goes level the way the worm
 * faces, and 56 flies fast along the aim, which it sets anew. With ai_playing
 * set, 0 and 1 are given to 0x13950f and 0x1395ad. */
void weapon_fire_shot(int weapon)
{
    int i, facing;

    i = 0;
    if (game_state.shots[i].x != 0)
        return;
    game_state.shots[i].x = WORM.draw_x;
    game_state.shots[i].y = WORM.draw_y - 0xa00;
    if (WORM.facing > 0)
        game_state.shots[i].x += 0x600;
    else
        game_state.shots[i].x -= 0xa00;
    game_state.shots[i].x += game_state.aim_dx * 0xc00 / 30;
    game_state.shots[i].y -= game_state.aim_dy * 0xc00 / 30;
    game_state.shots[i].kind_or_fuse = weapon;
    game_state.shots[i].life_or_kind = 32;
    switch (weapon) {
    case 0:
        game_state.shots[i].picture = gfx_sprite_sheet[325];
        if (ai_playing != 0) {
            ai_seed_shot(i);
        } else {
            game_state.shots[i].speed_x =
                (game_state.shot_power - 15) * game_state.aim_dx * 349
                / 256;
            game_state.shots[i].speed_y =
                -((game_state.shot_power - 15) * game_state.aim_dy * 349
                  / 256);
            game_state.shots[i].x -=
                game_state.shots[i].speed_x * 2 / 3;
            game_state.shots[i].y -=
                game_state.shots[i].speed_y * 2 / 3;
        }
        game_state.long_shot_wait = 75;
        break;
    case 2:
        game_state.shots[i].y -= 0x400;
        game_state.shots[i].picture = gfx_sprite_sheet[325];
        game_state.shots[i].speed_x =
            (game_state.shot_power - 15) * game_state.aim_dx * 349 / 256;
        game_state.shots[i].speed_y =
            -((game_state.shot_power - 15) * game_state.aim_dy * 349
              / 256);
        game_state.long_shot_wait = 75;
        game_state.homing_ticks = 1;
        game_state.shots[i].x -=
            game_state.shots[i].speed_x / 2;
        game_state.shots[i].y -=
            game_state.shots[i].speed_y / 2;
        break;
    case 1:
        game_state.shots[i].speed_x = game_state.aim_dx * 400;
        game_state.shots[i].speed_y = -(game_state.aim_dy * 400);
        game_state.shots[i].y += 0x200;
        if (ai_playing != 0)
            ai_seed_shot_no_advance(i);
        game_state.long_shot_wait = 24;
        snd_play(13, snd_pan_at_x(game_state.shots[i].x), 255,
                   game_state.current_worm);
        break;
    case 56:
        rope_let_go = 0;
        game_state.shots[i].picture = gfx_sprite_sheet[310] + 240;
        facing = WORM.facing;
        if (facing == 0)
            facing = -1;
        game_state.aim_dy =
            math_sines_256[game_state.aim_angle & 0xff] * 30 / 0x10000;
        game_state.aim_dx =
            math_sines_256[(game_state.aim_angle + 64) & 0xff] * 30 / 0x10000
            * facing;
        game_state.shots[i].speed_x = game_state.aim_dx * 150;
        game_state.shots[i].speed_y = -(game_state.aim_dy * 150);
        snd_play(13, snd_pan_at_x(game_state.shots[i].x), 32,
                   game_state.current_worm);
        break;
    case 34:
        game_state.shots[i].x = WORM.draw_x;
        if (WORM.facing > 0)
            game_state.shots[i].x += 0x600;
        else
            game_state.shots[i].x -= 0xa00;
        if (WORM.facing >= 0) {
            game_state.shots[i].picture = gfx_sprite_sheet[441] + 192;
            game_state.shots[i].x -= 0x400;
            game_state.shots[i].speed_x = 0x600;
        } else {
            game_state.shots[i].picture = gfx_sprite_sheet[432] + 192;
            game_state.shots[i].x += 0x400;
            game_state.shots[i].speed_x = -0x600;
        }
        game_state.shots[i].life_or_kind = 20;
        game_state.shots[i].y = WORM.draw_y - 0x600;
        game_state.shots[i].speed_y = 0;
        break;
    }
}

/* 0x12d608: starts a bullet (inferred) in the first free one of entries 0 to 7
 * of shots, from the current worm along the aim turned by a random
 * -2 to 2 of 256, or -4 to 4 for a weapon other than 39. */
void weapon_fire_bullet(void)
{
    int i = 0, spread, up, along;

    for (; i < 8; i++) {
        if (game_state.shots[i].x == 0) {
            game_state.shots[i].x = WORM.draw_x;
            game_state.shots[i].y = WORM.draw_y - 0xa00;
            if (WORM.facing > 0)
                game_state.shots[i].x += 0x600;
            else
                game_state.shots[i].x -= 0xa00;
            game_state.shots[i].x +=
                game_state.aim_dx * 0xc00 / 30;
            game_state.shots[i].y +=
                -(game_state.aim_dy * 0xc00) / 30;
            game_state.shots[i].y += 0x200;
            game_state.shots[i].kind_or_fuse = WORM.weapon;
            game_state.shots[i].life_or_kind = 0;
            if (WORM.weapon == 39)
                spread = random_range(-2, 2);
            else
                spread = random_range(-4, 4);
            up = math_sines_256[(game_state.aim_angle + spread) & 0xff] * 30
                 / 0x10000;
            along = math_sines_256[(game_state.aim_angle + 64 + spread) & 0xff]
                    * 30 / 0x10000;
            game_state.shots[i].speed_x = along * WORM.facing * 400;
            game_state.shots[i].speed_y = -(up * 400);
            if (ai_playing != 0)
                ai_seed_shot_no_advance(i);
            i = 8;
        }
    }
}

/* 0x12d7b6: while burst_ticks is not 0, counts it down: starts a bullet every
 * third call, every sixth for weapon 39, and plays sound 21 every second or
 * fourth one. When it gets to 0, turn_actions_left is cleared. */
void weapon_burst_tick(void)
{
    if (game_state.burst_ticks != 0) {
        game_state.burst_ticks--;
        if (WORM.weapon == 39) {
            if (game_state.burst_ticks % 6 == 0)
                weapon_fire_bullet();
            if ((game_state.burst_ticks & 3) == 3)
                snd_play(21, snd_pan_for_worm(game_state.current_worm), 255,
                           game_state.current_worm);
        } else {
            if (game_state.burst_ticks % 3 == 0)
                weapon_fire_bullet();
            if (game_state.burst_ticks % 2 == 1)
                snd_play(21, snd_pan_for_worm(game_state.current_worm), 255,
                           game_state.current_worm);
        }
        if (game_state.burst_ticks == 0)
            game_state.turn_actions_left = 0;
    }
}

/* 0x12d870: whether a worm other than the current one is in a box: a worm
 * whose x is not 0 and whose animation and thrown are 0. Stops at the first
 * and leaves its number in found_worm. */
int weapon_box_hits_other_worm(int x, int y, int width, int height)
{
    int i, left = -0x1000 - width / 2, dx;
    int top = -0x200 - height / 2;
    int hit = 0, dy;
    int bottom = height + 0x1400;
    int right = width + 0x2000;

    for (i = 0; i < 16 && !hit; i++) {
        if (game_state.worms[i].x != 0
            && i != game_state.current_worm
            && game_state.worms[i].thrown == 0
            && game_state.worms[i].animation == 0) {
            dx = game_state.worms[i].x - left - x;
            dy = game_state.worms[i].y - top - y;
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
                    game_state.found_worm = i;
                else
                    hit = 0;
            }
        }
    }
    return hit;
}

/* 0x12d987: as 0x12d870, for any worm whose x is not 0. With crate_pickup_only_current set,
 * only the current worm counts. */
int weapon_box_hits_worm(int x, int y, int width, int height)
{
    int i, left = -0x1000 - width / 2, dx;
    int top = -0x200 - height / 2;
    int hit = 0, dy;
    int bottom = height + 0x1400;
    int right = width + 0x2000;

    for (i = 0; i < 16 && !hit; i++) {
        if (game_state.worms[i].x != 0) {
            dx = game_state.worms[i].x - left - x;
            dy = game_state.worms[i].y - top - y;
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
                    game_state.found_worm = i;
                else
                    hit = 0;
                if (crate_pickup_only_current != 0 && hit != 0 && i != game_state.current_worm)
                    hit = 0;
            }
        }
    }
    return hit;
}

/* 0x12da8b: whether the entry of walkers, if its x is not 0, is in a box.
 * If it is, leaves the current worm's number in found_worm. Returns 2 or 0. */
int weapon_box_hits_sheep(int x, int y, int width, int height)
{
    int left = -0x1000 - width / 2;
    int top = -0x200 - height / 2;
    int hit = 0, dx, dy;

    if (game_state.walkers[0].x != 0) {
        dx = game_state.walkers[0].x - left - x;
        dy = game_state.walkers[0].y - top - y;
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
                game_state.found_worm = game_state.current_worm;
            else
                hit = 0;
        }
    }
    return hit;
}

/* 0x12db38: adds gravity to entry n's downward speed and a pull from
 * wind to its speed across, and chooses one of 16 pictures by the
 * direction. */
void weapon_shot_fall(int n)
{
    int across, turn;

    game_state.shots[n].speed_y += game_state.gravity;
    game_state.shots[n].speed_x +=
        game_state.wind * 10 / 16 * 512 / 75;
    across = abs(game_state.shots[n].speed_x);
    if (across == 0)
        across = 1;
    turn = game_state.shots[n].speed_y * 2 / across;
    if (turn > 4)
        turn = 4;
    if (turn < -4)
        turn = -4;
    if (game_state.shots[n].speed_x <= 0)
        turn = -turn;
    else
        turn += 8;
    game_state.shots[n].picture = gfx_sprite_sheet[325] + (turn & 15) * 16;
}

/* 0x12dc03: the greater of the two magnitudes. */
int weapon_larger_abs(int a, int b)
{
    if (abs(a) > abs(b))
        return abs(a);
    return abs(b);
}

/* 0x12dc2b: counts homing_ticks, and while the count is from 26 to 249 turns
 * entry n's speed towards (homing_target_x, homing_target_y), with neither part
 * beyond 8 pixels. At other counts it adds gravity to the downward speed. Then
 * chooses the picture as 0x12db38 does. Its float constants are the compiler's
 * own, which bytematch.py does not check (UNVERIFIED); they are those at
 * 0x161994-0x1619a8. */
void weapon_homing_steer(int n)
{
    int x = game_state.shots[n].x / 512;
    int y = game_state.shots[n].y / 512;
    int across, turn;

    game_state.homing_ticks++;
    if (game_state.homing_ticks > 25 && game_state.homing_ticks < 250) {
        float distance, vx, vy, dx, dy;

        vx = game_state.shots[n].speed_x * (1.0f / 512);
        vy = game_state.shots[n].speed_y * (1.0f / 512);
        dx = game_state.homing_target_x - x;
        dy = game_state.homing_target_y - y;
        distance = ai_int_sqrt((int)(dx * dx + dy * dy));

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
            game_state.shots[n].speed_x = (int)(vx * 512.0f);
            game_state.shots[n].speed_y = (int)(limit_y * 512.0f);
        }
    } else {
        game_state.shots[n].speed_y += game_state.gravity;
    }
    across = abs(game_state.shots[n].speed_x);
    if (across == 0)
        across = 1;
    turn = game_state.shots[n].speed_y * 2 / across;
    if (turn > 4)
        turn = 4;
    if (turn < -4)
        turn = -4;
    if (game_state.shots[n].speed_x <= 0)
        turn = -turn;
    else
        turn += 8;
    game_state.shots[n].picture = gfx_sprite_sheet[325] + (turn & 15) * 16;
}

/* 0x12def3: starts the first 42 particles at (x, y), going up, and to the
 * side opposite the sign of direction (to the right if it is 0 or less). */
void weapon_rope_hit_particles(int x, int y, int direction)
{
    int i;

    if (direction > 0)
        direction = -1;
    else
        direction = 1;
    weapon_particle_sets[0] = 1;
    for (i = 0; i < 42; i++) {
        weapon_particles[i].x = x;
        weapon_particles[i].y = y;
        weapon_particles[i].speed_x = random_range(-0x200, 0x600) * direction;
        weapon_particles[i].speed_y = random_range(-0x400, 0x400);
        weapon_particles[i].colour = weapon_particle_colours[random_range(0, 3)];
        weapon_particles[i].age = 0;
    }
}

/* 0x12df80: calls 0x12d7b6, counts long_shot_wait down, then moves the eight
 * entries of shots and does what each runs into. An entry whose x is 0 is not in
 * use; kind_or_fuse is its kind. Below row 16 it walks along the step just
 * taken to the first solid point or what 0x12a406 finds, and (hit_x, hit_y) is
 * where that is. 0x129e1b takes a worm's number and is passed the shot's. */
void weapon_shots_tick(void)
{
    int i, x, y, old_x, old_y, hit, replayed, hit_x, hit_y;

    weapon_burst_tick();
    if (game_state.long_shot_wait > 0)
        game_state.long_shot_wait--;
    for (i = 0; i < 8; i++) {
        if (game_state.shots[i].x != 0) {
            game_state.shots[i].old_x =
                game_state.shots[i].x;
            game_state.shots[i].old_y =
                game_state.shots[i].y;
            game_state.shots[i].x +=
                game_state.shots[i].speed_x;
            game_state.shots[i].y +=
                game_state.shots[i].speed_y;
            if (game_state.shots[i].kind_or_fuse == 0)
                weapon_shot_fall(i);
            else if (game_state.shots[i].kind_or_fuse == 2)
                weapon_homing_steer(i);
            old_x = game_state.shots[i].old_x / 512;
            old_y = game_state.shots[i].old_y / 512;
            x = game_state.shots[i].x / 512;
            y = game_state.shots[i].y / 512 - 1;
            game_state.shots[i].life_or_kind--;
            if (game_state.shots[i].kind_or_fuse == 0
                || game_state.shots[i].kind_or_fuse == 2) {
                y++;
                view_follow_point(x, y, game_state.shots[i].speed_x,
                           game_state.shots[i].speed_y);
            }
            if (y > 16) {
                replayed = ai_shot_timer_expired(&x, &y, &hit_x, &hit_y);
                hit = replayed
                      | worm_trace_line_for(game_state.current_worm, &x, &y, old_x, old_y,
                                   &hit_x, &hit_y);
            } else {
                hit = 0;
                if (game_state.shots[i].kind_or_fuse == 1
                    || game_state.shots[i].kind_or_fuse == 39
                    || game_state.shots[i].kind_or_fuse == 47)
                    game_state.shots[i].x = 0;
            }
            if (game_state.shots[i].kind_or_fuse == 34) {
                if (weapon_box_hits_other_worm(game_state.shots[i].x + 0x400,
                               game_state.shots[i].y + 0x400,
                               0x1000, 0x1000)) {
                    game_state.worms[game_state.found_worm].facing =
                        WORM.facing;
                    game_state.worms[game_state.found_worm].speed_x =
                        WORM.facing * 1331;
                    game_state.worms[game_state.found_worm].speed_y =
                        -0x300;
                    game_state.worms[game_state.found_worm].y -=
                        0x200;
                    game_state.worms[game_state.found_worm].thrown = 1;
                    hit = 1;
                    worm_add_damage(game_state.found_worm, WORM.weapon_damage);
                    game_state.shots[i].x = 0;
                    snd_play(11, snd_pan_for_worm(game_state.found_worm), 255,
                               game_state.found_worm);
                }
                weapon_push_mines(game_state.shots[i].x - 0x400,
                           game_state.shots[i].y - 0x400, 16);
                if (game_state.mine_pushed != 0)
                    game_state.shots[i].x = 0;
            }
            if (game_state.shots[i].kind_or_fuse == 56) {
                int dx, dy;

                game_state.line_end_x = game_state.shots[i].x;
                game_state.line_end_y = game_state.shots[i].y;
                dx = (game_state.line_end_x - WORM.x) / 512;
                dy = (game_state.line_end_y - WORM.y) / 512;
                dx *= dx;
                dy *= dy;
                if (dx + dy > 150 * 150 || game_state.line_end_y < 8
                    || game_state.line_end_y > 0x2f400
                    || game_state.line_end_x > 0x78000
                    || game_state.line_end_x < 0x200) {
                    rope_retry_wait = 25;
                    game_state.rope_state = 1;
                    game_state.shots[i].x = 0;
                    game_state.line_end_x = 0;
                    game_state.line_end_y = 0;
                    game_state.line_x = 0;
                    game_state.line_y = 0;
                    game_state.turn_clock_stopped = 0;
                    game_state.turn_actions_left = 1;
                    weapon_choose_ninja_rope();
                } else if (hit != 0) {
                    game_state.line_end_x = hit_x << 9;
                    game_state.line_end_y = hit_y << 9;
                    rope_attach();
                }
            }
            if (hit != 0
                || (game_state.shots[i].kind_or_fuse == 34
                    && game_state.shots[i].life_or_kind == 0)) {
                if (game_state.shots[i].kind_or_fuse == 34) {
                    game_state.impact_x = (x + 4) << 9;
                    game_state.impact_y = (y + 1) << 9;
                    game_state.impact_frame = 1;
                    if (game_state.shots[i].speed_x > 0)
                        game_state.impact_picture = gfx_sprite_sheet[441] + 208;
                    else
                        game_state.impact_picture = gfx_sprite_sheet[432] + 208;
                } else if (game_state.shots[i].kind_or_fuse == 39
                           || game_state.shots[i].kind_or_fuse == 47) {
                    if (game_state.burst_ticks != 0) {
                        int solid;

                        if (game_state.burst_hit_x == 0) {
                            game_state.burst_hit_x = hit_x;
                            game_state.burst_hit_y = hit_y;
                        }
                        game_state.cell_mask = 0;
                        solid = SOLID(hit_x, hit_y);
                        game_state.cell_mask = 0xffff;
                        weapon_bullet_hit(x << 9, y << 9,
                                   game_state.shots[i].speed_x,
                                   game_state.shots[i].speed_y, solid);
                    }
                } else if (game_state.shots[i].kind_or_fuse == 1) {
                    int solid;

                    game_state.cell_mask = 0;
                    solid = SOLID(hit_x, hit_y);
                    game_state.cell_mask = 0xffff;
                    weapon_shotgun_hit(hit_x << 9, hit_y << 9,
                               game_state.shots[i].speed_x,
                               game_state.shots[i].speed_y, solid);
                } else if (game_state.shots[i].kind_or_fuse == 56) {
                    weapon_rope_hit_particles(game_state.shots[i].old_x,
                               game_state.shots[i].old_y,
                               game_state.shots[i].speed_x);
                } else {
                    game_state.homing_target_set = 0;
                    hit_x -= game_state.shots[i].speed_x / 1024;
                    hit_y -= game_state.shots[i].speed_y / 1024;
                    weapon_blast_add((hit_x - 16) << 9, (hit_y - 24) << 9, 45,
                               WORM.weapon_damage, 0);
                }
                game_state.shots[i].x = 0;
                game_state.view_follow_mode = 0;
            }
            if (y > 382 || x < 1 || x > 960) {
                if (game_state.shots[i].kind_or_fuse == 0
                    && random_range(0, 4) == 0)
                    snd_play(41,
                               snd_pan_at_x(game_state.shots[i].x),
                               128, game_state.current_worm);
                else if ((game_state.shots[i].kind_or_fuse == 0
                          || game_state.shots[i].kind_or_fuse == 2)
                         && y > 382)
                    snd_splash_at_worm(i, 128);
                game_state.shots[i].x = 0;
                game_state.view_follow_mode = 0;
            }
        }
    }
}

/* 0x12e620: draws the picture of each shot in use, but not of kinds 1, 39 and
 * 47. */
void weapon_shots_draw(void)
{
    int i;

    i = 0;
    while (i < 8) {
        if (game_state.shots[i].x != 0
            && game_state.shots[i].kind_or_fuse != 39
            && game_state.shots[i].kind_or_fuse != 47
            && game_state.shots[i].kind_or_fuse != 1)
            view_queue_sprite(game_state.shots[i].picture,
                       game_state.shots[i].x / 512 - 2,
                       game_state.shots[i].y / 512 - 2, 16, 7);
        i++;
    }
}

/* 0x12e692: draws the particles of the sets in use, each as one pixel of the
 * 320 by 168 view at gfx_screen_buffer; column 0 and row 0 are left out. */
void weapon_particles_draw(void)
{
    int i, j, y, x;

    i = 0;
    while (i < 8) {
        if (weapon_particle_sets[i] != 0) {
            for (j = i * 128; j < i * 128 + 128; j++) {
                if (weapon_particles[j].x != 0) {
                    x = weapon_particles[j].x / 512 - game_state.view_x;
                    y = weapon_particles[j].y / 512 - game_state.view_y;
                    x = (x << 16) / game_state.zoom;
                    y = (y << 16) / game_state.zoom;
                    if (x > 0 && x < 320 && y > 0 && y < 168)
                        gfx_screen_buffer[y * 320 + x] = weapon_particles[j].colour;
                }
            }
        }
        i++;
    }
}

/* 0x12e78f: a blast of radius pixels. Its centre is (x, y) moved right by half
 * the radius (by 7/10 of that half, if the radius is over 50) and down by half
 * the radius, 6 and lower pixels. A worm nearer than that loses energy, from 1
 * to damage, and is thrown. While worm_hurt_most is 0, it is then given the
 * number, from 1, of the worm that lost the most; or else, if some worm was
 * within 16 pixels beyond the radius, -1, and one time in four what the remark
 * about that is made from (worm_remark_near_miss, near_miss_own, near_miss_other). */
void weapon_blast_hurt_worms(int x, int y, int radius, int damage, int lower)
{
    int i, most = 0, near_own = 0, near_other = 0;
    int near_worm = game_state.current_worm;
    int distance;

    if (radius > 50)
        x += radius / 2 * 7 * 512 / 10;
    else
        x += radius / 2 * 512;
    y += (radius / 2 + 6 + lower) * 512;
    i = 0;
    while (i < 16) {
        if (game_state.worms[i].x != 0) {
            int amount, dx, dy;

            dx = (game_state.worms[i].x - x) / 512;
            dy = (game_state.worms[i].y - y) / 512;
            distance = dx * dx + dy * dy;
            if (distance < radius * radius) {
                int larger, push;

                game_state.worm_in_blast = 1;
                amount = damage
                         * ((radius * radius - distance) * 235 / 256)
                         / (radius * radius);
                if (amount >= damage * 75 / 100)
                    amount += damage / 10;
                if (amount == 0)
                    amount = 1;
                else if (amount > damage)
                    amount = damage;
                worm_add_damage(i, amount);
                push = amount;
                if (i == game_state.current_worm)
                    game_state.hurt_self = 1;
                if (worm_hurt_most == 0) {
                    if (i / 4 == game_state.current_team)
                        game_state.hurt_own_team = 1;
                    if (amount > game_state.worms[i].energy)
                        amount = game_state.worms[i].energy;
                    if (amount > worm_hurt_most_amount) {
                        most = i + 1;
                        worm_hurt_most_amount = amount;
                        worm_hurt_most_wait = game_state.long_shot_wait;
                        if (game_state.long_shot_wait == 0 && amount > damage / 2)
                            game_state.long_shot_hit = 1;
                    }
                }
                larger = weapon_larger_abs(dx, dy);
                if (larger == 0) {
                    larger = 512;
                    dy = -512;
                }
                game_state.worms[i].speed_y =
                    game_state.worms[i].speed_y / 2;
                game_state.worms[i].speed_x +=
                    push * dx * 512 / (larger * 16);
                game_state.worms[i].speed_y +=
                    (push * dy * 512 / (larger * 16)) | 1;
                if (game_state.worms[i].speed_x > 0)
                    game_state.worms[i].facing = 1;
                else
                    game_state.worms[i].facing = -1;
                if (!SOLID(game_state.worms[i].x / 512,
                           game_state.worms[i].y / 512 - 4))
                    game_state.worms[i].y -= 0x200;
                game_state.worms[i].jump_phase = 0;
                if (game_state.worms[i].thrown == 0)
                    snd_play(random_range(0, 2) + 6, snd_pan_for_worm(i), 255, i);
                game_state.worms[i].thrown = 1;
                if (i == game_state.current_worm) {
                    if (game_state.rope_state == 2)
                        rope_release();
                    if (game_state.bungee_state >= 2)
                        rope_bungee_release();
                    if (game_state.worms[i].weapon == 31) {
                        game_state.kamikaze_flying = 0;
                        game_state.view_follow_mode = 0;
                        game_state.shot_power = 16;
                    }
                    if (game_state.dig_ticks != 0)
                        game_state.shot_power = 16;
                    game_state.kamikaze_flying = 0;
                    game_state.dig_ticks = 0;
                    game_state.teleport_out_ticks = 0;
                    game_state.teleport_in_ticks = 0;
                    game_state.burst_ticks = 0;
                    game_state.current_worm_blasted = 1;
                    if (game_state.turn_actions_left > 0) {
                        game_state.shotgun_shots = 2;
                        game_state.turn_actions_left = 0;
                        game_state.turn_clock_stopped = 1;
                    }
                }
            }
            if (distance > radius * radius
                && distance < (radius + 16) * (radius + 16)) {
                if (i / 4 == game_state.current_team)
                    near_own = 1;
                else
                    near_other = 1;
                near_worm = i;
            }
        }
        i++;
    }
    if (worm_hurt_most == 0 && most != 0) {
        worm_hurt_most = most;
        if (most - 1 == WORM.last_attacker) {
            game_state.revenge_hit = 1;
            WORM.last_attacker = -1;
        }
    }
    if (worm_hurt_most == 0 && most == 0 && (near_other != 0 || near_own != 0)) {
        worm_hurt_most = -1;
        if (random_range(0, 3) == 0) {
            worm_remark_near_miss = near_worm;
            game_state.near_miss_own = near_own;
            game_state.near_miss_other = near_other;
        }
    }
}

/* SOLID with the mask on the left of &, which 0x12ec91's registers show. */
#define SOLID_MASK_FIRST(x, y)                                            \
    ((y) > 0 && (uint32_t)(x) < 960 &&                                    \
     ((landscape_pixels[(y) * 960 + (x)] != 128) |                              \
      (game_state.cell_mask & landscape_cells[(y) / 2][(x) / 2])))

/* 0x12ec91: as 0x12e78f, for a hit. The centre is moved right by half the
 * radius and down by half the radius, lower and 3. The energy lost falls off
 * without 0x12e78f's factor of 235/256, may be 0, gets the extra tenth above
 * three quarters of damage, and does not set long_shot_hit. With the current
 * worm's weapon 39 or 47, a worm whose pending_damage is below 50 or 80 loses
 * the current worm's weapon_damage instead and others nothing. For weapons 6,
 * 39 and 47 the throw goes by the side of the centre the worm is on, not by how
 * far. While burst_ticks is not 0 the worm's speed is divided by an eighth of
 * it (a quarter with the theme 2), or by 1 if that is 0. The test for a worm
 * just beyond the radius stands inside the test for one within it, so near_own
 * and near_other stay 0. */
void weapon_hit_hurt_worms(int x, int y, int radius, int damage, int lower)
{
    int i, most, near_own, near_other;
    int near_worm;
    int distance, amount, slow;

    most = 0;
    near_other = 0;
    near_own = 0;
    near_worm = game_state.current_worm;
    x += radius / 2 * 512;
    y += (radius / 2 + lower + 3) * 512;
    i = 0;
    while (i < 16) {
        if (game_state.worms[i].x != 0) {
            int dx, dy;

            dx = (game_state.worms[i].x - x) / 512;
            dy = (game_state.worms[i].y - y) / 512;
            distance = dx * dx + dy * dy;
            if (distance < radius * radius) {
                int larger, push;

                game_state.worm_in_blast = 1;
                amount = radius * radius - distance;
                amount = amount * damage / (radius * radius);
                if (amount > damage * 3 / 4)
                    amount += damage / 10;
                if (WORM.weapon == 39) {
                    if (game_state.worms[i].pending_damage >= 50)
                        amount = 0;
                    else
                        amount = WORM.weapon_damage;
                }
                if (WORM.weapon == 47) {
                    if (game_state.worms[i].pending_damage >= 80)
                        amount = 0;
                    else
                        amount = WORM.weapon_damage;
                }
                if (amount > damage)
                    amount = damage;
                if (WORM.weapon == 6 || WORM.weapon == 39
                    || WORM.weapon == 47) {
                    if (game_state.worms[i].x - x >= 0)
                        dx = radius * 512;
                    else
                        dx = -radius * 512;
                    if (game_state.worms[i].y - y >= 0)
                        dy = radius * 512;
                    else
                        dy = -radius * 512;
                    push = 30;
                } else {
                    push = amount;
                }
                worm_add_damage(i, amount);
                if (i == game_state.current_worm)
                    game_state.hurt_self = 1;
                if (worm_hurt_most == 0) {
                    if (i / 4 == game_state.current_team)
                        game_state.hurt_own_team = 1;
                    if (amount > game_state.worms[i].energy)
                        amount = game_state.worms[i].energy;
                    if (amount > worm_hurt_most_amount) {
                        most = i + 1;
                        worm_hurt_most_amount = amount;
                        worm_hurt_most_wait = game_state.long_shot_wait;
                    }
                }
                larger = weapon_larger_abs(dx, dy) / 512;
                if (larger == 0) {
                    larger = 1;
                    dy = -512;
                }
                game_state.worms[i].speed_y =
                    game_state.worms[i].speed_y / 2;
                game_state.worms[i].speed_x += push * dx / (larger * 20);
                game_state.worms[i].speed_y +=
                    (push * dy / (larger * 20)) | 1;
                if (game_state.worms[i].speed_x > 0)
                    game_state.worms[i].facing = 1;
                else
                    game_state.worms[i].facing = -1;
                if (!SOLID_MASK_FIRST(game_state.worms[i].x / 512,
                                      game_state.worms[i].y / 512
                                      - 4))
                    game_state.worms[i].y -= 0x200;
                game_state.worms[i].jump_phase = 0;
                if (game_state.burst_ticks != 0) {
                    if (landscape_theme == 2)
                        slow = game_state.burst_ticks / 4;
                    else
                        slow = game_state.burst_ticks / 8;
                    if (slow == 0)
                        slow = 1;
                    game_state.worms[i].speed_x /= slow;
                    game_state.worms[i].speed_y /= slow;
                }
                if (game_state.worms[i].thrown == 0)
                    snd_play(random_range(0, 2) + 6, snd_pan_for_worm(i), 255, i);
                game_state.worms[i].thrown = 1;
                if (i == game_state.current_worm) {
                    if (game_state.rope_state == 2)
                        rope_release();
                    if (game_state.bungee_state >= 2)
                        rope_bungee_release();
                    if (game_state.worms[i].weapon == 31) {
                        game_state.kamikaze_flying = 0;
                        game_state.view_follow_mode = 0;
                        game_state.shot_power = 16;
                    }
                    game_state.burst_ticks = 0;
                    game_state.current_worm_blasted = 1;
                    if (game_state.turn_actions_left > 0) {
                        game_state.shotgun_shots = 2;
                        game_state.turn_actions_left = 0;
                        game_state.turn_clock_stopped = 1;
                    }
                }
                if (distance > radius * radius
                    && distance < (radius + 16) * (radius + 16)) {
                    if (i / 4 == game_state.current_team)
                        near_own = 1;
                    else
                        near_other = 1;
                    near_worm = i;
                }
            }
        }
        i++;
    }
    if (worm_hurt_most == 0 && most != 0) {
        worm_hurt_most = most;
        if (most - 1 == WORM.last_attacker) {
            game_state.revenge_hit = 1;
            WORM.last_attacker = -1;
        }
    }
    if (worm_hurt_most == 0 && most == 0 && (near_other != 0 || near_own != 0)) {
        worm_hurt_most = -1;
        if (random_range(0, 3) == 0) {
            game_state.near_miss_own = near_own;
            game_state.near_miss_other = near_other;
            worm_remark_near_miss = near_worm;
        }
    }
}

/* Turned over for each piece made. */
extern int32_t weapon_flame_serial;

/* 0x12f20d: throws the entries of mines whose position is within size
 * pixels of the middle of the size by size square at (x, y) away from it, the
 * nearer the harder, and sets mine_pushed if there was one. */
void weapon_push_mines(int x, int y, int size)
{
    int i, dx, dy, distance, push, larger;

    game_state.mine_pushed = 0;
    x += size / 2 * 512;
    y += size / 2 * 512;
    for (i = 0; i < 24; i++) {
        if (game_state.mines[i].x != 0) {
            dx = (game_state.mines[i].x - x) / 512;
            dy = (game_state.mines[i].y - y) / 512;
            distance = dx * dx;
            distance += dy * dy;
            if (distance < size * size) {
                push = size * size - distance;
                push = push * 50 / (size * size);
                larger = weapon_larger_abs(dx, dy);
                if (larger == 0) {
                    dy = -512;
                    larger = 512;
                }
                game_state.mines[i].speed_x =
                    dx * push * 512 / (larger * 16);
                game_state.mines[i].speed_y =
                    dy * push * 512 / (larger * 16);
                game_state.mines[i].y -= 512;
                game_state.mine_pushed = 1;
            }
        }
    }
}

/* 0x12f32a: the same for the entries of bomblets, with a speed from each of
 * the two distances on its own. */
void weapon_push_bomblets(int x, int y, int size)
{
    int i, dx, dy, push;

    x += size / 2 * 512;
    y += size / 2 * 512;
    for (i = 0; i < 10; i++) {
        if (game_state.bomblets[i].x != 0) {
            dx = (game_state.bomblets[i].x - x) / 512;
            dy = (game_state.bomblets[i].y - y) / 512;
            if (dx * dx + dy * dy < size * size) {
                if (dx >= 0)
                    push = (size - abs(dx)) | 1;
                else
                    push = -((size - abs(dx)) | 1);
                game_state.bomblets[i].speed_x = push * 512 >> 5;
                game_state.bomblets[i].speed_y =
                    -((size - abs(dy)) * 512 >> 6);
                game_state.bomblets[i].y -= 512;
            }
        }
    }
}

/* 0x12f422: takes away the entries of crates that are within
 * size * 12 / 10 pixels, each with the blast of 0x12b335; one with a picture
 * goes to 0x131b10 first, which gets its number from 0. Unless the table of
 * weapons gives 30 or 31 for it, crate_blast_sound_wait is set to 50. */
void crate_blast_nearby(int x, int y, int size)
{
    int i, dx, dy;

    size = size * 12 / 10;
    x += size / 2 * 512;
    y += size / 2 * 512;
    for (i = 0; i < 5; i++) {
        if (game_state.crates[i].x != 0) {
            dx = (game_state.crates[i].x - x) / 512;
            dy = (game_state.crates[i].y - y) / 512;
            if (dx * dx + dy * dy < size * size) {
                if (game_state.crates[i].under_offset != 0)
                    crate_restore_under(i);
                weapon_blast_add(game_state.crates[i].x - 0x3000,
                           game_state.crates[i].y - 0x3000,
                           45, 50, 0);
                game_state.crates[i].x = 0;
                if (crate_kinds_net[game_state.crates[i].content] != 30
                    && crate_kinds_net[game_state.crates[i].content] != 31)
                    crate_blast_sound_wait = 50;
            }
        }
    }
}

/* 0x12f526: writes 128 to every byte of dst under a byte of src that is not
 * 128, a width by height part at (x, y), cut to 960 by 400; with landscape_undo_on
 * set, 0x12a65c first keeps what is drawn over. A cut at the left moves src on,
 * one at the top does not happen: only the bottom is cut. */
void landscape_cut_shape(const uint8_t *src, uint8_t *dst, int x, int y, int width,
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
        if (landscape_undo_on != 0)
            gfx_drawn_over_save(src, dst, width, height, src_pitch, dst_pitch);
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
void weapon_particles_pick_colours(int x, int y, int set, int height)
{
    const uint8_t *pixel;
    int line, count, colour;
    long last;

    pixel = landscape_pixels + y * 960 + x;
    weapon_particle_colours[set * 4] = 65;
    weapon_particle_colours[set * 4 + 1] = 66;
    weapon_particle_colours[set * 4 + 2] = 67;
    weapon_particle_colours[set * 4 + 3] = 68;
    count = 0;
    last = 0;
    for (line = 0; line < height && count < 4; line += 2) {
        colour = *pixel;
        if (colour != 128 && weapon_particle_colours[last] != colour) {
            weapon_particle_colours[set * 4 + count] = colour;
            last = count;
            count++;
        }
        pixel += 2 * 960;
    }
}

/* 0x12f6c3: with opt_flamelets set, takes a set of weapon_debris into use and makes
 * the first count of its 16 at (x, y), each with a random speed upwards. */
void weapon_debris_start(int x, int y, int set, int count)
{
    int i, end;

    if (opt_flamelets != 0) {
        weapon_debris_sets[set] = 1;
        end = set * 16 + count;
        for (i = set * 16; i < end; i++) {
            weapon_debris[i].x = x;
            weapon_debris[i].y = y;
            weapon_debris[i].speed_x = random_range(-0x400, 0x400);
            weapon_debris[i].speed_y = random_range(-0x600, -0x200);
            weapon_debris[i].serial = weapon_flame_serial;
            weapon_flame_serial ^= 1;
            weapon_debris[i].age = 0;
        }
    }
}

/* 0x12f760: with opt_flamelets set, moves the 16 pieces from first on, gravity
 * pulling them down; one that hits something solid goes back at a third of its
 * speed, and each ends after 32 steps. While one is in use settle_ticks is put
 * back to 50. Returns settle_ticks. */
int weapon_debris_tick(int first)
{
    int i, wait;

    if (opt_flamelets == 0)
        return game_state.settle_ticks;
    wait = game_state.settle_ticks;
    for (i = first; i < first + 16; i++) {
        if (weapon_debris[i].x != 0) {
            weapon_debris[i].x += weapon_debris[i].speed_x;
            weapon_debris[i].y += weapon_debris[i].speed_y;
            weapon_debris[i].speed_y += game_state.gravity;
            wait = 50;
            if (SOLID(weapon_debris[i].x / 512, weapon_debris[i].y / 512)) {
                weapon_debris[i].speed_x = -(weapon_debris[i].speed_x / 3);
                weapon_debris[i].speed_y = -(weapon_debris[i].speed_y / 3);
            }
            weapon_debris[i].age += 4;
            if (weapon_debris[i].age >= 128)
                weapon_debris[i].x = 0;
        }
    }
    game_state.settle_ticks = wait;
    return game_state.settle_ticks;
}

/* 0x12f8e5: with opt_flamelets set, draws every piece in use, 8 by 8, by its age
 * from sheet 753, the mirrored one if it does not move right. */
void weapon_debris_draw(void)
{
    int i;

    if (opt_flamelets != 0) {
        for (i = 0; i < 128; i++) {
            if (weapon_debris[i].x != 0) {
                if (weapon_debris[i].speed_x > 0)
                    view_queue_sprite(gfx_sprite_sheet[753] + 160
                                   + weapon_debris[i].age / 16 * 8,
                               weapon_debris[i].x / 512 - 4,
                               weapon_debris[i].y / 512 - 4, 8, 8);
                else
                    view_queue_sprite(gfx_sprite_sheet_mirrored[753] + 160
                                   + weapon_debris[i].age / 16 * 8,
                               weapon_debris[i].x / 512 - 4,
                               weapon_debris[i].y / 512 - 4, 8, 8);
            }
        }
    }
}

/* 0x12f9ca: takes a set of particles into use and makes its first count at (x,
 * y), each with a random speed upwards and one of the set's colours. */
void weapon_particles_start(int x, int y, int set, int count)
{
    int i;

    weapon_particle_sets[set] = 1;
    for (i = 0; i < count; i++) {
        weapon_particles[set * 128 + i].x = x;
        weapon_particles[set * 128 + i].y = y;
        weapon_particles[set * 128 + i].speed_x = random_range(-0x400, 0x400);
        weapon_particles[set * 128 + i].speed_y = random_range(-0x600, -0x200);
        weapon_particles[set * 128 + i].colour =
            weapon_particle_colours[set * 4 + random_range(0, 3)];
        weapon_particles[set * 128 + i].age = 0;
    }
}

/* 0x12fa63: moves the 128 particles from first on, as 0x12f760 does its
 * pieces: one that leaves the 960 by 400 ends, one that hits something solid
 * goes back at a third of its speed and ends the sixth time. While one is
 * moved settle_ticks is put to 50. Returns settle_ticks. */
int weapon_particles_tick(int first)
{
    int i, wait, x, y;

    wait = game_state.settle_ticks;
    for (i = first; i < first + 128; i++) {
        if (weapon_particles[i].x != 0) {
            x = weapon_particles[i].x / 512;
            y = weapon_particles[i].y / 512;
            if (x > 0 && x < 960 && y > 0 && y < 400) {
                weapon_particles[i].x += weapon_particles[i].speed_x;
                weapon_particles[i].y += weapon_particles[i].speed_y;
                weapon_particles[i].speed_y += game_state.gravity;
                wait = 50;
                if (SOLID(weapon_particles[i].x / 512, weapon_particles[i].y / 512)) {
                    weapon_particles[i].speed_y = -(weapon_particles[i].speed_y / 3);
                    weapon_particles[i].speed_x = -(weapon_particles[i].speed_x / 3);
                    weapon_particles[i].age++;
                    if (weapon_particles[i].age > 5)
                        weapon_particles[i].x = 0;
                }
            } else {
                weapon_particles[i].x = 0;
            }
        }
    }
    game_state.settle_ticks = wait;
    return game_state.settle_ticks;
}

/* 0x12fc28: for the entry n of blasts, size 50 or more: makes its set of
 * particles and 16 pieces, in the colours found below it, and clears a shape
 * 61 by 61 out of the landscape. */
void weapon_crater_large(int n)
{
    weapon_particles_pick_colours(game_state.blasts[n].x / 512 + 32,
               game_state.blasts[n].y / 512, n, 61);
    weapon_particles_start(game_state.blasts[n].x + 0x4000,
               game_state.blasts[n].y + 0x4000, n, 64);
    weapon_debris_start(game_state.blasts[n].x + 0x4000,
               game_state.blasts[n].y + 0x4000, n, 16);
    landscape_cut_shape(gfx_sprite_sheet[573] + 256, landscape_pixels,
               game_state.blasts[n].x / 512 - 4,
               game_state.blasts[n].y / 512 - 4, 61, 61, 320, 960);
}

/* 0x12fd0c: the same for a size from 32 to 49: 41 by 41, and 12 pieces. */
void weapon_crater_medium(int n)
{
    weapon_particles_pick_colours(game_state.blasts[n].x / 512 + 24,
               game_state.blasts[n].y / 512, n, 47);
    weapon_particles_start(game_state.blasts[n].x + 0x3000,
               game_state.blasts[n].y + 0x4000, n, 64);
    weapon_debris_start(game_state.blasts[n].x + 0x3000,
               game_state.blasts[n].y + 0x4000, n, 12);
    landscape_cut_shape(gfx_sprite_sheet[545] + 200, landscape_pixels,
               game_state.blasts[n].x / 512 - 2,
               game_state.blasts[n].y / 512 + 6, 41, 41, 320, 960);
}

/* 0x12fdeb: the same for a size below 32: 25 by 25, half the particles and 8
 * pieces. */
void weapon_crater_small(int n)
{
    weapon_particles_pick_colours(game_state.blasts[n].x / 512 + 12,
               game_state.blasts[n].y / 512, n, 21);
    weapon_particles_start(game_state.blasts[n].x + 0x1800,
               game_state.blasts[n].y + 0x4000, n, 32);
    weapon_debris_start(game_state.blasts[n].x + 0x1800,
               game_state.blasts[n].y + 0x4000, n, 8);
    landscape_cut_shape(gfx_sprite_sheet[545] + 168, landscape_pixels,
               game_state.blasts[n].x / 512 - 2,
               game_state.blasts[n].y / 512 + 10, 25, 25, 320, 960);
}

/* 0x12feca: a tick. Counts crate_blast_sound_wait down, and as it ends plays sound 17 one
 * time in eight. Moves the particles and pieces of the eight sets; both put
 * what is returned, settle_ticks, into weapon_particle_sets, the pieces too, whose own
 * flags in weapon_debris_sets stay set. Then steps the entries of blasts in use,
 * with age their age and radius their size: at 2 an entry pushes what
 * is near it and blasts the worms, at 5 it leaves its mark by its size, and
 * at 10 it ends. */
void weapon_blasts_tick(void)
{
    int i;

    if (crate_blast_sound_wait != 0) {
        crate_blast_sound_wait--;
        if (crate_blast_sound_wait == 0 && random_range(0, 7) == 0)
            snd_play(17, snd_pan_at_x(0x3c000), 255, game_state.current_worm);
    }
    i = 0;
    while (i < 8) {
        if (weapon_particle_sets[i] != 0)
            weapon_particle_sets[i] = weapon_particles_tick(i * 128);
        if (weapon_debris_sets[i] != 0)
            weapon_particle_sets[i] = weapon_debris_tick(i * 16);
        if (game_state.blasts[i].x != 0) {
            game_state.settle_ticks = 50;
            game_state.blasts[i].age++;
            if (game_state.blasts[i].age >= 10)
                game_state.blasts[i].x = 0;
            if (game_state.blasts[i].age == 2) {
                int size;

                size = game_state.blasts[i].radius;
                if ((opt_banzai == 0 && size != 23 && size != 56
                     && game_state.airstrike_started == 0)
                    || (opt_banzai != 0 && size != 34 && size != 84
                        && game_state.airstrike_started == 0))
                    weapon_push_bomblets(game_state.blasts[i].x,
                               game_state.blasts[i].y, size);
                weapon_push_mines(game_state.blasts[i].x,
                           game_state.blasts[i].y, size);
                crate_blast_nearby(game_state.blasts[i].x,
                           game_state.blasts[i].y, size);
                weapon_blast_hurt_worms(game_state.blasts[i].x,
                           game_state.blasts[i].y, size,
                           game_state.blasts[i].damage,
                           game_state.blasts[i].centre_drop);
            }
            if (game_state.blasts[i].age == 5) {
                if (game_state.blasts[i].radius >= 50)
                    weapon_crater_large(i);
                else if (game_state.blasts[i].radius >= 32)
                    weapon_crater_medium(i);
                else
                    weapon_crater_small(i);
            }
        }
        i++;
    }
}

/* 0x13009b: a shot's end: clears a shape 21 by 21 out of the landscape and,
 * if solid, takes set 0 for 128 particles thrown away from the way the shot
 * went. Then a blast of 20 pixels with the current worm's weapon_damage, and
 * pushes. The particles are placed back by a 1024th of -1 or 1, which is
 * nothing. */
void weapon_shotgun_hit(int x, int y, int speed_x, int speed_y, int solid)
{
    int i, side;

    landscape_cut_shape(gfx_sprite_sheet[545] + 144, landscape_pixels, x / 512 - 10,
               y / 512 - 10, 21, 21, 320, 960);
    if (speed_x > 0)
        side = -1;
    else
        side = 1;
    x += 0xc00;
    y += 0x400;
    if (solid != 0) {
        weapon_particle_sets[0] = 1;
        for (i = 0; i < 128; i++) {
            weapon_particles[i].x = x - side / 1024;
            weapon_particles[i].y = y - speed_y / 1024;
            weapon_particles[i].speed_x = random_range(-0x200, 0x600) * side;
            weapon_particles[i].speed_y = random_range(-0x400, 0x400);
            weapon_particles[i].colour = weapon_particle_colours[random_range(0, 3)];
            weapon_particles[i].age = 0;
        }
    }
    if (side == 1)
        x += 0x1400;
    x -= 0x2000;
    y -= 0x2000;
    weapon_hit_hurt_worms(x, y, 20, WORM.weapon_damage, 0);
    weapon_push_mines(x, y, 20);
    crate_blast_nearby(x, y, 32);
}

/* 0x13020c: another shot's end, with a shape 9 by 9 put back along the speed.
 * The particles are 64 of the first set not in use, or of set 0 if all are,
 * and the blast is of 16 pixels, the pushes 6 above it. As in
 * 0x12f9ca, it reads the colour at (set * 4 + n) * 4. */
void weapon_bullet_hit(int x, int y, int speed_x, int speed_y, int solid)
{
    int i, set, side;

    set = 0;
    landscape_cut_shape(gfx_sprite_sheet[545] + 128, landscape_pixels,
               x / 512 - 4 - speed_x / 4096, y / 512 - 4 - speed_y / 4096,
               9, 9, 320, 960);
    if (speed_x > 0)
        side = -1;
    else
        side = 1;
    i = 0;
    for (; i < 8; i++) {
        if (weapon_particle_sets[i] == 0) {
            set = i;
            i = 8;
        }
    }
    y += 0x400;
    if (solid != 0) {
        weapon_particle_sets[set] = 1;
        for (i = set * 128; i < set * 128 + 64; i++) {
            weapon_particles[i].x = x;
            weapon_particles[i].y = y;
            weapon_particles[i].speed_x = random_range(-0x200, 0x600) * side;
            weapon_particles[i].speed_y = random_range(-0x400, 0x400);
            weapon_particles[i].colour = weapon_particle_colours[set * 4 + random_range(0, 3)];
            weapon_particles[i].age = 0;
        }
    }
    x += 0xc00;
    if (side == 1)
        x += 0x1400;
    y -= 0x1000;
    x -= 0x2000;
    weapon_hit_hurt_worms(x, y, 16, WORM.weapon_damage, 0);
    y -= 0xc00;
    weapon_push_mines(x, y, 16);
    crate_blast_nearby(x, y, 32);
}

/* A part of a sheet of gfx_sprite_sheet, from its byte x on line sheet. */
typedef struct {
    int32_t x, sheet, width, height;
} rec16e854_t;
STATIC_ASSERT(rec16e854_t_size, sizeof(rec16e854_t) == 0x10);
/* The pictures of a flash. How many there are is not known. */
extern rec16e854_t weapon_blast_pictures[];

/* 0x1303cb: draws a picture of weapon_blast_pictures for each entry of blasts in
 * use: the one of its age, 10 further on for a size below 45, and 12 to the
 * left for one below 32. */
void weapon_blasts_draw(void)
{
    int i, left, picture;

    for (i = 0; i < 8; i++) {
        if (game_state.blasts[i].x != 0) {
            if (game_state.blasts[i].radius < 32)
                left = -12;
            else
                left = 0;
            if (game_state.blasts[i].radius >= 45)
                picture = game_state.blasts[i].age;
            else
                picture = game_state.blasts[i].age + 10;
            view_queue_sprite(gfx_sprite_sheet[weapon_blast_pictures[picture].sheet]
                           + weapon_blast_pictures[picture].x,
                       game_state.blasts[i].x / 512 + left,
                       game_state.blasts[i].y / 512,
                       weapon_blast_pictures[picture].width, weapon_blast_pictures[picture].height);
        }
    }
}

/* 0x130479: starts the first free entry of mines at (x, y), at rest, or
 * entry 0 if none is free. */
void weapon_mine_place(int x, int y)
{
    int i;

    i = 0;
    while (i < 24 && game_state.mines[i].x != 0)
        i++;
    if (i >= 24)
        i = 0;
    game_state.mines[i].y = y;
    game_state.mines[i].x = x;
    game_state.mines[i].speed_x = 0;
    game_state.mines[i].speed_y = 0;
    game_state.mines[i].spin = 0;
    game_state.mines[i].trigger_mode = 0x600;
    game_state.mines[i].view_follow_ticks = 0;
    game_state.mines[i].fuse = 0;
}

/* 0x1304ea: the tick of mines. Each entry in use falls, turns its
 * picture with its speed across, bounces off the landscape (0x12a406,
 * 0x12c038), with a sound for a fast bounce, and ends off the bottom or the
 * sides. One in a box with a worm that 0x12d987 finds goes off at once, or,
 * with opt_mine_delay set and trigger_mode 0, after a delay in fuse of 50 for
 * each step of opt_mine_delay (at 4, a random one from 2 to 150), with a sound
 * every 16; either way the worm of found_worm is first put back by its speed.
 * It ends in the end of 0x12df80. */
void weapon_mines_tick(void)
{
    int i, x, y, old_x, old_y, hit_x, hit_y, speed_x, speed_y, turn;

    for (i = 0; i < 24; i++) {
        if (game_state.mines[i].x != 0) {
            game_state.mines[i].speed_y += game_state.gravity;
            game_state.mines[i].old_x =
                game_state.mines[i].x;
            game_state.mines[i].old_y =
                game_state.mines[i].y;
            game_state.mines[i].x +=
                game_state.mines[i].speed_x;
            game_state.mines[i].y +=
                game_state.mines[i].speed_y;
            x = game_state.mines[i].x / 512;
            y = game_state.mines[i].y / 512;
            if (game_state.mines[i].view_follow_ticks < 0)
                game_state.mines[i].view_follow_ticks = 0;
            if (game_state.mines[i].view_follow_ticks != 0)
                game_state.mines[i].view_follow_ticks--;
            if (game_state.mines[i].speed_x != 0)
                game_state.settle_ticks = 50;
            old_x = game_state.mines[i].old_x / 512;
            old_y = game_state.mines[i].old_y / 512;
            turn = game_state.mines[i].speed_x / 64;
            if (turn == 0 && game_state.mines[i].speed_x >= 0)
                turn = 1;
            if (turn == 0 && game_state.mines[i].speed_x < 0)
                turn = -1;
            game_state.mines[i].spin += turn;
            game_state.mines[i].spin &= 0x7f;
            if (worm_trace_line_for(i, &x, &y, old_x, old_y, &hit_x, &hit_y)) {
                game_state.mines[i].x =
                    (x << 9) | (game_state.mines[i].x & 0x1ff);
                game_state.mines[i].y =
                    (y << 9) | (game_state.mines[i].y & 0x1ff);
                speed_x = game_state.mines[i].speed_x;
                speed_y = game_state.mines[i].speed_y;
                weapon_bounce(x, y, &speed_x, &speed_y, 0);
                game_state.mines[i].speed_x = speed_x;
                game_state.mines[i].speed_y = speed_y;
                if (speed_x == 0)
                    game_state.mines[i].spin = 0;
                if (abs(speed_y) > 0x100 || abs(speed_x) > 0x100)
                    snd_play(40, snd_pan_at_x(x << 9), 255,
                               game_state.current_worm);
            }
            if (weapon_box_hits_worm((x - 1) * 512, (y - 2) * 512, 0x2400, 0x2c00)
                && game_state.teleport_in_ticks == 0 && WORM.animation != 24
                && (game_state.mine_drop_ticks == 0
                    || (game_state.mines[i].trigger_mode == 0
                        && game_state.mine_drop_ticks != 0))
                && game_state.mines[i].trigger_mode != -1) {
                if (opt_mine_delay != 0
                    && game_state.mines[i].trigger_mode == 0) {
                    if (game_state.mines[i].fuse == 0) {
                        if (opt_mine_delay == 4)
                            game_state.mines[i].fuse =
                                random_range(2, 150) & ~1;
                        else
                            game_state.mines[i].fuse =
                                opt_mine_delay * 50;
                    }
                } else {
                    game_state.mines[i].x = 0;
                    game_state.worms[game_state.found_worm].x -=
                        game_state.worms[game_state.found_worm].speed_x;
                    game_state.worms[game_state.found_worm].y -=
                        game_state.worms[game_state.found_worm].speed_y;
                    weapon_blast_add((x - 24) * 512, (y - 24) * 512, 45, 50, 5);
                }
            }
            if (game_state.mines[i].fuse != 0) {
                int fuse = game_state.mines[i].fuse;

                if ((fuse & 15) == 0)
                    snd_play(30,
                               snd_pan_at_x(game_state.mines[i].x),
                               128, game_state.current_worm);
                game_state.mines[i].fuse -= 2;
                if (game_state.mines[i].fuse == 0) {
                    game_state.mines[i].x = 0;
                    game_state.worms[game_state.found_worm].x -=
                        game_state.worms[game_state.found_worm].speed_x;
                    game_state.worms[game_state.found_worm].y -=
                        game_state.worms[game_state.found_worm].speed_y;
                    weapon_blast_add((x - 24) * 512, (y - 24) * 512, 45, 50, 5);
                }
            }
            if (y > 382 || (uint32_t)x > 960) {
                if (y > 382)
                    snd_splash_at_x(x << 9, 128);
                game_state.mines[i].x = 0;
            }
        }
    }
}

/* 0x130914: draws the entries of mines in use, 16 by 7, by spin from
 * sheet 357. */
void weapon_mines_draw(void)
{
    int i;

    for (i = 0; i < 24; i++) {
        if (game_state.mines[i].x != 0)
            view_queue_sprite(gfx_sprite_sheet[357]
                           + game_state.mines[i].spin / 16 * 16,
                       game_state.mines[i].x / 512 - 4,
                       game_state.mines[i].y / 512 - 4, 16, 7);
    }
}

/* 0x130989: the tick of bomblets, where weapon is a weapon's number. Each
 * entry in use moves, and falls up to a speed of 0x2000. One of 67 that is on
 * something solid, or just above it, gets a fuse of 12 in fuse, goes off
 * as it ends, and until then draws its shape into the landscape: every fourth
 * step, and at any step while it moves down faster than 100 or across faster
 * than 0x400. Any other goes off on touching: 54 with a radius of 55; else with
 * 45 and twice the current worm's weapon_damage, if its team's team_bonuses has
 * strong_bomblets set and weapon_airstrike_bombs is 0; else with 24. */
void weapon_bomblets_tick(void)
{
    int i, x, strength, y;

    for (i = 0; i < 10; i++) {
        if (game_state.bomblets[i].x != 0) {
            game_state.settle_ticks = 50;
            game_state.bomblets[i].x +=
                game_state.bomblets[i].speed_x;
            game_state.bomblets[i].y +=
                game_state.bomblets[i].speed_y;
            if (game_state.bomblets[i].speed_y < 0x2000)
                game_state.bomblets[i].speed_y += game_state.gravity;
            if (game_state.bomblets[i].speed_x > 0)
                game_state.bomblets[i].spin += 8;
            else
                game_state.bomblets[i].spin -= 8;
            game_state.bomblets[i].spin &= 0x7f;
            x = game_state.bomblets[i].x / 512;
            y = game_state.bomblets[i].y / 512;
            if (y > 8 && y < 386 && (uint32_t)x < 960) {
                if (game_state.bomblets[i].weapon == 67) {
                    if (game_state.bomblets[i].fuse == 0) {
                        if (SOLID(x, y) || SOLID(x, y + 1))
                            game_state.bomblets[i].fuse = 12;
                    }
                    if (game_state.bomblets[i].fuse != 0) {
                        game_state.bomblets[i].fuse--;
                        if (game_state.bomblets[i].fuse == 0) {
                            game_state.bomblets[i].x = 0;
                            weapon_blast_add((x - 8) * 512, (y - 28) * 512, 55,
                                       WORM.weapon_damage, 10);
                        } else if ((game_state.bomblets[i].fuse & 3) == 0
                                   || game_state.bomblets[i].speed_y > 100
                                   || abs(game_state.bomblets[i].speed_x)
                                      > 0x400) {
                            landscape_cut_shape(gfx_sprite_sheet[721] + 272, landscape_pixels,
                                       x, y, 11, 11, 320, 960);
                        }
                    }
                } else if (SOLID(x, y) || SOLID(x, y + 1)) {
                    game_state.bomblets[i].x = 0;
                    if (game_state.bomblets[i].weapon == 54)
                        weapon_blast_add((x - 8) * 512, (y - 28) * 512, 55,
                                   WORM.weapon_damage, 10);
                    else if (game_state.team_bonuses[game_state.current_worm / 4]
                                 .strong_bomblets != 0 && weapon_airstrike_bombs == 0) {
                        strength = WORM.weapon_damage;
                        weapon_blast_add((x - 8) * 512, (y - 28) * 512, 45,
                                   strength * 2, 10);
                    } else
                        weapon_blast_add((x - 8) * 512, (y - 28) * 512, 24,
                                   WORM.weapon_damage, 10);
                }
            }
            if (y > 386 || (uint32_t)x > 960) {
                if (y > 386) {
                    if (game_state.bomblets[i].weapon == 54
                        || game_state.bomblets[i].weapon == 67)
                        snd_splash_at_x(x << 9, 255);
                    else
                        snd_splash_at_x(x << 9, 128);
                }
                game_state.bomblets[i].x = 0;
            }
        }
    }
}

/* 0x130da9: draws the entries of bomblets in use, with spin for the
 * frame: for 54 from sheet 595, 16 by 11; for 67 from sheet 769, 7 by 16,
 * half as fast; for any other from sheet 354, 3 by 3. */
void weapon_bomblets_draw(void)
{
    int i;

    for (i = 0; i < 10; i++) {
        if (game_state.bomblets[i].x != 0) {
            if (game_state.bomblets[i].weapon == 54)
                view_queue_sprite(gfx_sprite_sheet[595] + 128
                               + game_state.bomblets[i].spin / 16 * 16,
                           game_state.bomblets[i].x / 512 - 5,
                           game_state.bomblets[i].y / 512 - 4,
                           16, 11);
            else if (game_state.bomblets[i].weapon == 67)
                view_queue_sprite(gfx_sprite_sheet[769] + 144
                               + game_state.bomblets[i].spin / 32 * 16,
                           game_state.bomblets[i].x / 512 - 3,
                           game_state.bomblets[i].y / 512 - 6,
                           7, 16);
            else
                view_queue_sprite(gfx_sprite_sheet[354] + 128
                               + game_state.bomblets[i].spin / 16 * 16,
                           game_state.bomblets[i].x / 512 - 5,
                           game_state.bomblets[i].y / 512 - 4,
                           3, 3);
        }
    }
}

/* 0x130edd: puts two entries of death_debris at (x, y), each with a random
 * speed upwards: in the first free one, or entry 0 if none is, one with is_flag
 * 0; then in the next free one, or entry 1, one with is_flag 1 whose
 * picture_offset is 16 times the number of the flag of the worm's team. Each
 * search reads x of the entry it is at before it looks at the end, so with none
 * free it reads one past the 32, the entry of walkers. */
void worm_death_debris_add(int x, int y, int worm)
{
    int i;

    i = 0;
    while (game_state.death_debris[i].x != 0 && i < 32)
        i++;
    if (i >= 32)
        i = 0;
    game_state.death_debris[i].x = x;
    game_state.death_debris[i].is_flag = 0;
    game_state.death_debris[i].y = y;
    game_state.death_debris[i].speed_x = random_range(-0x100, 0x100);
    game_state.death_debris[i].speed_y = random_range(-0x300, -0x200);
    game_state.death_debris[i].picture_offset = 0;
    while (game_state.death_debris[i].x != 0 && i < 32)
        i++;
    if (i >= 32)
        i = 1;
    game_state.death_debris[i].x = x;
    game_state.death_debris[i].y = y;
    game_state.death_debris[i].is_flag = 1;
    game_state.death_debris[i].speed_x = random_range(-0x100, 0x100);
    game_state.death_debris[i].speed_y = random_range(-0x200, -0x100);
    game_state.death_debris[i].picture_offset =
        menu_team_flags[match_side_teams[worm / 4]].flag << 4;
}

/* 0x130fef: the tick of death_debris, with cell_mask 0 while it runs, so that
 * the cell map stops nothing, and 0xffff after. Each entry in use falls and
 * bounces (0x12b02a, 0x12c038), with a sound for a fast bounce, and ends off
 * the bottom or the sides. One with is_flag 0 turns its picture with its
 * speed across, showing the first below 64; any other loses that speed. It
 * ends in the end of 0x12df80. */
void worm_death_debris_tick(void)
{
    int i, x, y, old_x, old_y, hit_x, hit_y, speed_x, speed_y, turn;

    game_state.cell_mask = 0;
    for (i = 0; i < 32; i++) {
        if (game_state.death_debris[i].x != 0) {
            game_state.death_debris[i].old_x =
                game_state.death_debris[i].x;
            game_state.death_debris[i].old_y =
                game_state.death_debris[i].y;
            game_state.death_debris[i].x +=
                game_state.death_debris[i].speed_x;
            game_state.death_debris[i].y +=
                game_state.death_debris[i].speed_y;
            x = game_state.death_debris[i].x / 512;
            y = game_state.death_debris[i].y / 512;
            game_state.death_debris[i].speed_y += game_state.gravity;
            old_x = game_state.death_debris[i].old_x / 512;
            old_y = game_state.death_debris[i].old_y / 512;
            if (game_state.death_debris[i].is_flag == 0) {
                turn = game_state.death_debris[i].speed_x / 16;
                if (turn == 0) {
                    if (game_state.death_debris[i].speed_x >= 0)
                        turn = 1;
                    else
                        turn = -1;
                }
                game_state.death_debris[i].picture_offset += turn;
                game_state.death_debris[i].picture_offset &= 0x7f;
                if (abs(game_state.death_debris[i].speed_x) < 64)
                    game_state.death_debris[i].picture_offset = 0;
            } else {
                game_state.death_debris[i].speed_x = 0;
            }
            if (landscape_trace_line(&x, &y, old_x, old_y, &hit_x, &hit_y)) {
                game_state.death_debris[i].x =
                    (x << 9) | (game_state.death_debris[i].x & 0x1ff);
                game_state.death_debris[i].y =
                    (y << 9) | (game_state.death_debris[i].y & 0x1ff);
                speed_x = game_state.death_debris[i].speed_x;
                speed_y = game_state.death_debris[i].speed_y;
                weapon_bounce(x, y, &speed_x, &speed_y, 0);
                game_state.death_debris[i].speed_x = speed_x;
                game_state.death_debris[i].speed_y = speed_y;
                if (speed_x == 0 && game_state.death_debris[i].is_flag == 0)
                    game_state.death_debris[i].picture_offset = 0;
                if (abs(speed_y) > 0x100 || abs(speed_x) > 0x100)
                    snd_play(30, snd_pan_at_x(x << 9), 255,
                               game_state.current_worm);
            }
            if (y > 382 || (uint32_t)x > 960) {
                if (y > 382)
                    snd_splash_at_x(x << 9, 128);
                game_state.death_debris[i].x = 0;
            }
        }
    }
    game_state.cell_mask = 0xffff;
}

/* 0x131253: draws the entries of death_debris in use: one with is_flag 0 from
 * sheet 359, 2 by 2; any other, the flag that picture_offset gives, 10 by
 * 11. */
void worm_death_debris_draw(void)
{
    int i;

    for (i = 0; i < 32; i++) {
        if (game_state.death_debris[i].x != 0) {
            if (game_state.death_debris[i].is_flag == 0)
                view_queue_sprite(gfx_sprite_sheet[359] + 128
                               + game_state.death_debris[i].picture_offset / 16 * 16,
                           game_state.death_debris[i].x / 512 - 1,
                           game_state.death_debris[i].y / 512 - 1, 2, 2);
            else
                view_queue_sprite(gfx_cross_pictures + game_state.death_debris[i].picture_offset,
                           game_state.death_debris[i].x / 512 - 5,
                           game_state.death_debris[i].y / 512 - 8,
                           10, 11);
        }
    }
}

/* 0x13131b: with opt_girder_restrict set, returns 1 for an (x, y) over 200 pixels from
 * the current worm. Otherwise sets cell_mask to 0xffff and goes through the
 * width by height picture from the byte picture of sheet 736 on, put at
 * (x, y): 1 if a pixel of it that is not 128 lies, below line 0 and within the
 * 960 columns, on a landscape pixel that is not 128 or on a cell with any bit,
 * else 0. */
int landscape_piece_overlaps(int width, int height, int picture, int x, int y)
{
    int row, column, count;

    count = 0;
    if (opt_girder_restrict != 0) {
        int dx, dy;

        dx = WORM.x / 512 - x;
        dy = WORM.y / 512 - y;
        dx *= dx;
        dx += dy * dy;
        if (dx > 200 * 200)
            return 1;
    }
    game_state.cell_mask = 0xffff;
    for (row = 0; row < height; row++) {
        for (column = 0; column < width; column++) {
            if (gfx_sprite_sheet[736][picture + column] != 128
                && SOLID(x + column, y)) {
                count++;
                column = width;
                row = height;
            }
        }
        picture += 320;
        y++;
    }
    return count;
}

/* 0x13148f: 0x12808b into a 960 wide destination from a 320 wide source, the
 * part at (x, y) cut to 960 by 400, with 40 and 0 for its last two arguments.
 * A part wholly off to one side or above or below is left out. */
void landscape_blit_sheet_clipped(const uint8_t *src, int sx, int sy, int width, int height,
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
    gfx_blit_behind(src, sx, sy, width, height, dst, x, y, 320, 960, 40, 0);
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
extern piece_t weapon_girder_pieces[4];
/* 0x172300: set while the key at 0x342c11 is down and 0x13182d acts on it;
 * keeps the sound of a refusal from being repeated. */
extern int32_t weapon_girder_key_held;
/* 0x172304: set while input_mouse_left stays as it was when it turned the piece. */
extern int32_t weapon_girder_turn_held;
/* 0x35b5d0: what lay under each of crates, 13 by 12. */
extern uint8_t crate_under_pixels[5][12][13];

/* 0x131533: if piece n would touch nothing (0x13131b) at one_x, one_y from
 * (x, y), puts it into the landscape, at (pointer_qx, pointer_qy) over 4
 * without that offset; else makes a sound twice, unless weapon_girder_key_held is set. */
void weapon_girder_place_one(int n, int picture, int x, int y)
{
    int place_x, place_y;

    x += weapon_girder_pieces[n].one_x;
    y += weapon_girder_pieces[n].one_y;
    if (!landscape_piece_overlaps(weapon_girder_pieces[n].width, weapon_girder_pieces[n].height, picture, x, y)) {
        snd_play(53, snd_pan_at_x(x << 9), 255,
                   game_state.current_worm);
        game_state.turn_clock_stopped = 1;
        game_state.choosing_point = 0;
        game_state.turn_actions_left = 0;
        game_state.settle_ticks = 50;
        game_state.reset_weapon = 1;
        game_state.placing_girder = 0;
        place_x = game_state.pointer_qx / 4;
        place_y = game_state.pointer_qy / 4;
        gfx_blit_behind(gfx_sprite_sheet[736], weapon_girder_pieces[n].src_x, weapon_girder_pieces[n].src_y,
                   weapon_girder_pieces[n].width, weapon_girder_pieces[n].height, landscape_pixels,
                   place_x, place_y, 320, 960, 400, 0);
        weapon_take_from_stock();
    } else if (weapon_girder_key_held == 0) {
        snd_play(30, snd_pan_for_worm(game_state.current_worm), 255,
                   game_state.current_worm);
        snd_play(30, snd_pan_for_worm(game_state.current_worm), 255,
                   game_state.current_worm);
    }
}

/* 0x131677: the same for two of piece n, the first at first_x, first_y from
 * (x, y) and the second at second_x, second_y from the first; both must touch
 * nothing. They are put, by 0x13148f, at those offsets from (pointer_qx,
 * pointer_qy) over 4. */
void weapon_girder_place_two(int n, int picture, int x, int y)
{
    int touching;

    x += weapon_girder_pieces[n].first_x;
    y += weapon_girder_pieces[n].first_y;
    touching = landscape_piece_overlaps(weapon_girder_pieces[n].width, weapon_girder_pieces[n].height, picture,
                          x, y);
    x += weapon_girder_pieces[n].second_x;
    y += weapon_girder_pieces[n].second_y;
    if (!(landscape_piece_overlaps(weapon_girder_pieces[n].width, weapon_girder_pieces[n].height, picture, x, y)
          + touching)) {
        snd_play(53, snd_pan_at_x(x << 9), 255, game_state.current_worm);
        game_state.turn_clock_stopped = 1;
        game_state.choosing_point = 0;
        game_state.turn_actions_left = 0;
        game_state.settle_ticks = 50;
        game_state.reset_weapon = 1;
        game_state.placing_girder = 0;
        x = game_state.pointer_qx / 4;
        y = game_state.pointer_qy / 4;
        x += weapon_girder_pieces[n].first_x;
        y += weapon_girder_pieces[n].first_y;
        landscape_blit_sheet_clipped(gfx_sprite_sheet[736], weapon_girder_pieces[n].src_x, weapon_girder_pieces[n].src_y,
                   weapon_girder_pieces[n].width, weapon_girder_pieces[n].height, landscape_pixels,
                   x, y);
        x += weapon_girder_pieces[n].second_x;
        y += weapon_girder_pieces[n].second_y;
        landscape_blit_sheet_clipped(gfx_sprite_sheet[736], weapon_girder_pieces[n].src_x, weapon_girder_pieces[n].src_y,
                   weapon_girder_pieces[n].width, weapon_girder_pieces[n].height, landscape_pixels,
                   x, y);
        weapon_take_from_stock();
    } else if (weapon_girder_key_held == 0) {
        snd_play(30, snd_pan_for_worm(game_state.current_worm), 255,
                   game_state.current_worm);
        snd_play(30, snd_pan_for_worm(game_state.current_worm), 255,
                   game_state.current_worm);
    }
}

/* 0x13182d: the tick while placing_girder is set and the current team has of
 * weapon stock_index. With input_mouse_left other than 0 and than input_mouse_left_prev,
 * girder_shape goes to the next of 8, once until input_mouse_left has been 0 again:
 * the low 2 bits are the piece, and from 4 on two of it are placed. While the
 * key at 0x342c11 is down it tries to place them. */
void weapon_girder_tick(void)
{
    int n, picture, x, y;

    if (game_state.placing_girder != 0
        && game_state.stock[game_state.current_team * 22
                                 + game_state.stock_index] != 0) {
        if (input_mouse_left != 0 && input_mouse_left != input_mouse_left_prev && weapon_girder_turn_held == 0) {
            game_state.girder_shape = (game_state.girder_shape + 1) % 8;
            weapon_girder_turn_held = 1;
        }
        if (input_mouse_left == 0)
            weapon_girder_turn_held = 0;
        n = game_state.girder_shape % 4;
        picture = weapon_girder_pieces[n].src_y * 320 + weapon_girder_pieces[n].src_x;
        x = game_state.pointer_qx / 4;
        y = game_state.pointer_qy / 4;
        if (input_keys[57] != 0) {
            if (game_state.girder_shape < 4)
                weapon_girder_place_one(n, picture, x, y);
            else
                weapon_girder_place_two(n, picture, x, y);
            weapon_girder_key_held = 1;
        } else {
            weapon_girder_key_held = 0;
        }
    }
}

/* 0x131958: under the conditions of 0x13182d, draws the piece, or the two of
 * them, at its offsets from (pointer_qx, pointer_qy) over 4. */
void weapon_girder_draw(void)
{
    int n, x, y;

    n = game_state.girder_shape % 4;
    if (game_state.placing_girder != 0
        && game_state.stock[game_state.current_team * 22
                                 + game_state.stock_index] != 0) {
        x = game_state.pointer_qx / 4;
        y = game_state.pointer_qy / 4;
        if (game_state.girder_shape >= 4) {
            x += weapon_girder_pieces[n].first_x;
            y += weapon_girder_pieces[n].first_y;
        } else {
            x += weapon_girder_pieces[n].one_x;
            y += weapon_girder_pieces[n].one_y;
        }
        view_queue_sprite(gfx_sprite_sheet[736 + weapon_girder_pieces[n].src_y] + weapon_girder_pieces[n].src_x,
                   x, y, weapon_girder_pieces[n].width, weapon_girder_pieces[n].height);
        if (game_state.girder_shape >= 4)
            view_queue_sprite(gfx_sprite_sheet[736 + weapon_girder_pieces[n].src_y]
                           + weapon_girder_pieces[n].src_x,
                       x + weapon_girder_pieces[n].second_x,
                       y + weapon_girder_pieces[n].second_y,
                       weapon_girder_pieces[n].width, weapon_girder_pieces[n].height);
    }
}

/* 0x131aa2: saves the 13 by 12 of the landscape at under_offset of entry n of
 * crates. */
void crate_save_under(int n)
{
    int row, column;
    const uint8_t *from;
    uint8_t *to;

    from = landscape_pixels + game_state.crates[n].under_offset;
    to = crate_under_pixels[n][0];
    for (row = 0; row < 12; row++) {
        for (column = 0; column < 13; column++)
            to[column] = from[column];
        from += 960;
        to += 13;
    }
}

/* 0x131b10: puts them back, and, with landscape_undo_on set, draws them there by
 * 0x12a65c as well, before the copy. */
void crate_restore_under(int n)
{
    uint8_t *to;
    const uint8_t *from;
    int row, column;

    to = landscape_pixels + game_state.crates[n].under_offset;
    from = crate_under_pixels[n][0];
    if (landscape_undo_on != 0)
        gfx_drawn_over_save(from, to, 13, 12, 13, 960);
    for (row = 0; row < 12; row++) {
        for (column = 0; column < 13; column++)
            to[column] = from[column];
        to += 960;
        from += 13;
    }
}

/* 0x131b8c: whether one of the 24 of mines is within 23 pixels of (x, y)
 * both ways. Neither whether an entry is in use is looked at. */
int weapon_mine_near(int x, int y)
{
    int i, found;

    found = 0;
    for (i = 0; i < 24; i++)
        if (abs(game_state.mines[i].x / 512 - x) < 24
            && abs(game_state.mines[i].y / 512 - y) < 24)
            found = 1;
    return found;
}

/* 0x131bed: the same for the 5 of crates. */
int crate_near(int x, int y)
{
    int i, found;

    found = 0;
    for (i = 0; i < 5; i++)
        if (abs(game_state.crates[i].x / 512 - x) < 24
            && abs(game_state.crates[i].y / 512 - y) < 24)
            found = 1;
    return found;
}

/* The names and the contents of a drop's 24 places, in four pairs, of which
 * opt_booby_traps, net_game and net_serial choose one (0x131f32); crate_kinds_net is
 * in worms.h. */
extern char *crate_names_net[24], *crate_names_net_traps[24], *crate_names[24],
    *crate_names_traps[24];
extern int32_t crate_kinds_net_traps[24], crate_kinds[24], crate_kinds_traps[24];
/* The times between drops by crate_drop_count, one table for each setting of
 * opt_crate_drops from 1 to 3. Each table lies 10 entries ahead of the next, and
 * crate_drop_count goes on to 40: from 10 on the original reads past its table. */
extern int32_t crate_drop_times_min[], crate_drop_times_med[], crate_drop_times_max[];
/* The place in the landscape of the last drop, in pixels, which the view
 * follows by 0x12ae82 while it falls. */
extern int32_t crate_drop_x, crate_drop_y;
/* The message of a drop. */
extern char msg_weapon_drop[];

/* 0x131c49: once time has come to crate_next_drop_time, with opt_crate_drops set: looks in
 * up to 16 columns for a place where there is something solid below with none
 * of a worm (0x128fcb), mines or crates near, and, if one of the
 * first 3 of crates is free (5 with opt_crate_drops 3), drops one of a random
 * kind there from 128 higher, no higher than line 8, or from line 8 with
 * zoom other than 0x10000. Sets the time of the next drop either way.
 * With all of those in use the search reads one entry further, which with 5
 * is past the array, in stock. */
void crate_drop(int time)
{
    int found, tries, x, y, i, count, spread;
    int32_t *times;

    found = 0;
    if (opt_crate_drops != 0 && time >= crate_next_drop_time) {
        game_state.shotgun_shots = 0;
        for (tries = 0; tries < 16 && !found; tries++) {
            x = random_range(0x40, 0x380);
            /* Redundant: it decides count's register. */
            found = 0;
            for (y = 0; y < 366 && !found; y++)
                found = SOLID(x, y);
            if (found && (landscape_spot_taken(x << 9, y << 9) || weapon_mine_near(x, y)
                          || crate_near(x, y)))
                found = 0;
        }
        if (tries >= 16)
            found = 0;
        if (found) {
            i = 0;
            if (opt_crate_drops == 3)
                count = 5;
            else
                count = 3;
            while (game_state.crates[i].x != 0 && i++ < count)
                ;
            if (i < count) {
                crate_drop_y = y;
                y -= 128;
                crate_drop_x = x;
                if (y < 8)
                    y = 8;
                if (game_state.zoom != 0x10000)
                    y = 8;
                game_state.crates[i].x = x << 9;
                game_state.crates[i].y = y << 9;
                game_state.crates[i].settle_count = 0;
                game_state.crates[i].speed_x = 0;
                game_state.crates[i].speed_y = 0x155;
                game_state.crates[i].content = random_range(0, 23);
                game_state.crates[i].under_offset = 0;
                game_state.crates[i].drop_delay = 100;
                game_state.crates[i].parachute_ticks = 175;
                msg_show(msg_weapon_drop);
                game_state.settle_ticks = 50;
                game_state.arrow_wait = 500;
                game_state.turn_actions_left = 0;
                view_hold_ticks = 0;
                game_state.turn_clock_stopped = 1;
                snd_play(66, snd_pan_at_x(0x3c000), 128, turn_next_worm());
                view_follow_point(crate_drop_x, crate_drop_y, 0x78000, 0);
            }
        }
        if (opt_crate_drops == 1) {
            times = crate_drop_times_min;
            spread = 5;
        } else if (opt_crate_drops == 2) {
            times = crate_drop_times_med;
            spread = 5;
        } else {
            times = crate_drop_times_max;
            spread = 3;
        }
        crate_next_drop_time = random_range(1, spread) + times[crate_drop_count];
        if (crate_drop_count < 40)
            crate_drop_count++;
    }
}

/* 0x131f07: 0x131b10 for each of crates in use and drawn into the
 * landscape. */
void crate_restore_all_under(void)
{
    int i;

    for (i = 0; i < 5; i++)
        if (game_state.crates[i].x != 0
            && game_state.crates[i].under_offset != 0)
            crate_restore_under(i);
}

/* 0x131f32: the tick of crates. Each in use waits, falls, and bounces off
 * what it hits until slow, when it is drawn into the landscape. A worm that
 * 0x12d987 finds at it once it lies still, or that 0x12da8b finds, collects
 * it, unless its thrown is set: kind 0 blows up; 30 and 31 add 25 and 50 to
 * the worm's energy; 32 to 34 set strong_shell to strong_walker of the team's
 * team_bonuses, 34 then giving a weapon 19 as well; any other is one more of
 * that weapon for the team. The first time for the current worm's team,
 * weapons 18 to 20 call 0x1144c0, 0x11451c or 0x114578, 18 then setting the
 * count to -1. crate_pickup_only_current is set meanwhile. It ends in 0x12ca71's code. */
void crate_tick(void)
{
    int x, y, old_x, old_y, hit_x, hit_y, i;
    int kind, weapon, first, power;
    char **names;
    const int32_t *holds;

    crate_pickup_only_current = 1;
    for (i = 0; i < 5; i++) {
        if (game_state.crates[i].x != 0) {
            old_x = game_state.crates[i].x / 512;
            old_y = game_state.crates[i].y / 512;
            if (game_state.crates[i].drop_delay != 0) {
                game_state.crates[i].drop_delay--;
            } else {
                game_state.crates[i].x +=
                    game_state.crates[i].speed_x;
                game_state.crates[i].y +=
                    game_state.crates[i].speed_y;
            }
            if (game_state.crates[i].parachute_ticks != 0)
                game_state.crates[i].parachute_ticks--;
            else if (game_state.crates[i].speed_y != 0)
                game_state.crates[i].speed_y += game_state.gravity;
            x = game_state.crates[i].x / 512;
            y = game_state.crates[i].y / 512;
            if (game_state.crates[i].speed_y != 0) {
                game_state.turn_ticks_left = game_state.turn_ticks;
                view_follow_point(crate_drop_x, crate_drop_y, 0x78000, 0);
                game_state.self_move_weapon_used = 1;
            }
            if (opt_booby_traps != 0) {
                if (net_game == 0 && net_serial == 0) {
                    names = crate_names_traps;
                    holds = crate_kinds_traps;
                } else {
                    names = crate_names_net_traps;
                    holds = crate_kinds_net_traps;
                }
            } else {
                if (net_game == 0 && net_serial == 0) {
                    names = crate_names;
                    holds = crate_kinds;
                } else {
                    names = crate_names_net;
                    holds = crate_kinds_net;
                }
            }
            kind = holds[game_state.crates[i].content];
            if (landscape_trace_line(&x, &y, old_x, old_y, &hit_x, &hit_y)) {
                game_state.crates[i].x = x << 9;
                game_state.crates[i].y = y << 9;
                game_state.crates[i].speed_y =
                    -game_state.crates[i].speed_y / 4;
                if (abs(game_state.crates[i].speed_y) < 0x100) {
                    game_state.crates[i].speed_y = 0;
                    game_state.crates[i].settle_count = 4;
                    game_state.self_move_weapon_used = 0;
                    game_state.crates[i].under_offset =
                        (y - 11) * 960 + (x - 6);
                    crate_save_under(i);
                    if (kind == 30 || kind == 31)
                        landscape_blit_clipped(gfx_sprite_sheet[0], 240, 78, 13, 12,
                                   landscape_pixels, x - 6, y - 11, 320, 960, 400);
                    else
                        landscape_blit_clipped(gfx_sprite_sheet[0], 304, 30, 13, 12,
                                   landscape_pixels, x - 6, y - 11, 320, 960, 400);
                }
            }
            if ((weapon_box_hits_worm(x << 9, (y - 6) << 9, 0x2000, 0x1c00)
                 && game_state.teleport_in_ticks == 0
                 && game_state.crates[i].speed_y == 0)
                || weapon_box_hits_sheep(x << 9, (y - 6) << 9, 0x2000, 0x1c00)) {
                if (game_state.worms[game_state.found_worm].thrown
                    == 0) {
                    weapon = game_state.found_worm / 4 * 22 + kind;
                    if (kind == 0) {
                        if (opt_booby_traps == 1)
                            power = 5;
                        else if (opt_booby_traps == 2)
                            power = 15;
                        else
                            power = 25;
                        weapon_blast_add(game_state.crates[i].x - 0x3000,
                                   game_state.crates[i].y - 0x3000,
                                   45, power, 0);
                    } else {
                        if (kind == 30) {
                            game_state.worms[game_state.found_worm]
                                .energy += 25;
                            worm_draw_energy_label(game_state.found_worm);
                        } else if (kind == 31) {
                            game_state.worms[game_state.found_worm]
                                .energy += 50;
                            worm_draw_energy_label(game_state.found_worm);
                        } else if (kind == 32) {
                            game_state.team_bonuses[game_state.found_worm / 4]
                                .strong_shell = 1;
                        } else if (kind == 33) {
                            game_state.team_bonuses[game_state.found_worm / 4]
                                .strong_bomblets = 1;
                        } else {
                            if (kind == 34) {
                                game_state.team_bonuses[game_state.found_worm
                                                      / 4].strong_walker = 1;
                                weapon = game_state.found_worm / 4 * 22 + 19;
                                kind = 19;
                            }
                            if (game_state.stock[weapon] >= 0)
                                game_state.stock[weapon]++;
                            if (kind == 18
                                && game_state.worms[
                                       game_state.current_worm].alt_weapon_5 == 0) {
                                first = game_state.current_worm & ~3;
                                game_state.worms[first].alt_weapon_5 = 1;
                                game_state.worms[first + 1].alt_weapon_5 = 1;
                                game_state.worms[first + 2].alt_weapon_5 = 1;
                                game_state.worms[first + 3].alt_weapon_5 = 1;
                                panel_set_entry5_variant();
                                game_state.stock[weapon] = -1;
                            } else if (kind == 20
                                && game_state.worms[
                                       game_state.current_worm].alt_weapon_3 == 0) {
                                first = game_state.current_worm & ~3;
                                game_state.worms[first].alt_weapon_3 = 1;
                                game_state.worms[first + 1].alt_weapon_3 = 1;
                                game_state.worms[first + 2].alt_weapon_3 = 1;
                                game_state.worms[first + 3].alt_weapon_3 = 1;
                                panel_set_entry3_variant();
                            } else if (kind == 19
                                && game_state.worms[
                                       game_state.current_worm].alt_weapon_9 == 0) {
                                first = game_state.current_worm & ~3;
                                game_state.worms[first].alt_weapon_9 = 1;
                                game_state.worms[first + 1].alt_weapon_9 = 1;
                                game_state.worms[first + 2].alt_weapon_9 = 1;
                                game_state.worms[first + 3].alt_weapon_9 = 1;
                                panel_set_entry9_variant();
                            }
                        }
                        snd_play(68,
                                   snd_pan_at_x(game_state.crates[i]
                                                  .x / 512),
                                   255, game_state.current_worm);
                    }
                    if (game_state.crates[i].under_offset != 0)
                        crate_restore_under(i);
                    msg_queue(names[game_state.crates[i].content],
                               0, 50);
                    msg_weapon_line_wait = 75;
                    game_state.crates[i].x = 0;
                }
            }
            if (game_state.crates[i].settle_count != 0
                && game_state.crates[i].settle_count < 0x100) {
                game_state.crates[i].settle_count += 4;
                if (game_state.crates[i].settle_count == 0x100)
                    game_state.settle_ticks = 0;
            }
        }
    }
    crate_pickup_only_current = 0;
}

/* 0x132537: draws crates: one waiting to move not at all, one with
 * parachute_ticks set as the 23 lines falling, any other still moving as the 12
 * lines below them; one at rest is part of the landscape. The picture is one
 * for kinds 30 and 31 and another for the rest, by the tables that opt_booby_traps
 * chooses, not 0x131f32's choice of four. */
void crate_draw(void)
{
    int i;
    const int32_t *holds;
    const uint8_t *picture;

    if (opt_booby_traps != 0)
        holds = crate_kinds_net_traps;
    else
        holds = crate_kinds_net;
    for (i = 0; i < 5; i++) {
        if (game_state.crates[i].x != 0) {
            if (holds[game_state.crates[i].content] == 30
                || holds[game_state.crates[i].content] == 31)
                picture = gfx_sprite_sheet[67] + 240;
            else
                picture = gfx_sprite_sheet[19] + 304;
            if (game_state.crates[i].parachute_ticks != 0) {
                if (game_state.crates[i].drop_delay == 0)
                    view_queue_sprite(picture,
                               game_state.crates[i].x / 512 - 6,
                               game_state.crates[i].y / 512 - 22,
                               13, 23);
            } else if (game_state.crates[i].speed_y != 0) {
                view_queue_sprite(picture + 11 * 320,
                           game_state.crates[i].x / 512 - 6,
                           game_state.crates[i].y / 512 - 11,
                           13, 12);
            }
        }
    }
}

/* 0x13262c: whether any of five points of the landscape on a diagonal is
 * solid, from 2 left of and 5 above (pointer_qx, pointer_qy) over 4 down to
 * the right. No call of it and no pointer to it was found, and the code map
 * does not list it. */
int rope_pointer_diagonal_solid(void)
{
    int i, x, y, found, px, py;

    found = 0;
    x = game_state.pointer_qx / 4 - 2;
    y = game_state.pointer_qy / 4 - 5;
    for (i = 0; i < 5 && !found; i++) {
        py = y + i;
        px = x + i;
        found = SOLID(px, py);
    }
    return found;
}

/* 0x1326e5: the step from (x, y) towards (to_x, to_y), all in 1/512 pixel:
 * 512 along the axis with more pixels to go, y if they are equal, and along
 * the other the share of it. */
void rope_line_step(int x, int y, int to_x, int to_y, int *step_x, int *step_y)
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

/* 0x1327ba: makes the line from (line_x, line_y) to what line_end_x
 * and line_end_y give: rope_state goes to 2. A line under 4 pixels long is
 * let go at once, from the worm's own place. Then, if rope_angle is 0x17fe00,
 * 32 is taken from rope_angle_speed. */
void rope_attach(void)
{
    int dx, dy, entry;

    rope_angle_speed = 0;
    game_state.rope_state = 2;
    game_state.line_anchor_x = game_state.line_end_x;
    game_state.line_anchor_y = game_state.line_end_y;
    rope_line_step(game_state.line_x, game_state.line_y,
               game_state.line_anchor_x, game_state.line_anchor_y,
               &game_state.line_step_x, &game_state.line_step_y);
    game_state.line_prev_x = game_state.line_x;
    game_state.line_prev_y = game_state.line_y;
    dx = (game_state.line_anchor_x - game_state.line_x) / 512;
    dy = (game_state.line_anchor_y - game_state.line_y) / 512;
    game_state.line_length = sqrt(dx * dx + dy * dy);
    if (game_state.line_length == 0)
        game_state.line_length = 1;
    entry = (dy << 11) / game_state.line_length + 0x800;
    rope_angle = math_arcsines[entry];
    if (dx < 0)
        rope_angle = 0x1000 - rope_angle;
    else
        rope_angle += 0x800;
    rope_angle <<= 9;
    rope_prev_angle = rope_angle;
    game_state.line_length <<= 9;
    rope_grip_wait = 25;
    rope_swing_sound_wait = 0;
    rope_push_wait = 0;
    if (game_state.line_length < 0x800) {
        game_state.line_x = WORM.x;
        game_state.line_y = WORM.y;
        game_state.line_prev_x = game_state.line_x;
        game_state.line_prev_y = game_state.line_y;
        rope_release();
    }
    if (rope_angle == 0x17fe00)
        rope_angle_speed -= 0x20;
}

/* 0x13295e: forgets the line, rope_state and bungee_state. */
void rope_forget(void)
{
    game_state.line_x = 0;
    game_state.line_y = 0;
    game_state.line_end_x = 0;
    game_state.line_end_y = 0;
    game_state.line_anchor_x = 0;
    game_state.line_anchor_y = 0;
    game_state.rope_state = 0;
    game_state.bungee_state = 0;
}

/* 0x132993: lets go: the current worm gets 17/16 of the last step of
 * (line_x, line_y) from (line_prev_x, line_prev_y) for its speed, is
 * moved 2 pixels down if that point is not solid, has facing set to 1 or -1
 * by the sign of its speed across, and thrown set. A sound if rope_angle_speed
 * was over 0x2000 either way. The line is forgotten, 0x11a93d sets rope_state
 * again, and the key at 0x342c11 is let go. */
void rope_release(void)
{
    int x, y;

    x = WORM.x / 512;
    y = WORM.y / 512;
    game_state.rope_state = 0;
    WORM.speed_x = (game_state.line_x - game_state.line_prev_x) * 272
                    / 256;
    WORM.speed_y = (game_state.line_y - game_state.line_prev_y) * 272
                    / 256;
    if (!SOLID(x, y + 2))
        WORM.y += 0x400;
    if (WORM.speed_x > 0)
        WORM.facing = 1;
    else
        WORM.facing = -1;
    WORM.thrown = 1;
    WORM.picture_dx = 0;
    WORM.picture_dy = 0;
    if (abs(rope_angle_speed) > 0x2000)
        snd_play(63, snd_pan_for_worm(game_state.current_worm), 255,
                   game_state.current_worm);
    game_state.line_x = 0;
    game_state.line_y = 0;
    game_state.line_end_x = 0;
    game_state.line_end_y = 0;
    game_state.line_anchor_x = 0;
    game_state.line_anchor_y = 0;
    game_state.released_from_line = 1;
    game_state.kamikaze_flying = 0;
    game_state.turn_clock_stopped = 0;
    weapon_choose_ninja_rope();
    if (rope_let_go != 0)
        turn_take_time();
    rope_let_go = 0;
    input_keys[57] = 0;
}

/* 0x132ba8: the arrows while swinging, with cell_mask 0. Either arrow
 * across, with rope_push_wait 0, changes rope_angle_speed away from 0, downwards if it
 * is 0: by 0x1000 if it is under 0x200 and (line_x, line_y) is solid,
 * else by 32. Then, with game_cheat_on 0, it is cut to 232/256 if the angle,
 * taken in 21 bits, is between 0x100000 and 0x180000 and it is above 0, or
 * above 0x180000 and it is below 0. The test of the angle below 0, which the
 * mask rules out, is the original's. The arrows up and down shorten and
 * lengthen the line, from 4 to 150 pixels. */
void rope_keys(void)
{
    int angle, way;

    game_state.cell_mask = 0;
    if ((input_keys[77] != 0 || input_keys[75] != 0) && rope_push_wait == 0) {
        if (rope_angle_speed > 0)
            way = 1;
        else
            way = -1;
        if (abs(rope_angle_speed) < 0x200
            && SOLID(game_state.line_x / 512,
                     game_state.line_y / 512))
            rope_angle_speed += way << 12;
        else
            rope_angle_speed += way << 5;
        if (game_cheat_on == 0) {
            angle = rope_angle & 0x1fffff;
            if (angle > 0x100000 && angle < 0x180000 && rope_angle_speed > 0)
                rope_angle_speed = rope_angle_speed * 232 / 256;
            if (angle < 0 || (angle > 0x180000 && rope_angle_speed < 0))
                rope_angle_speed = rope_angle_speed * 232 / 256;
        }
    }
    if (input_keys[72] != 0) {
        game_state.line_length -= 0x400;
        if (game_state.line_length < 0x800)
            game_state.line_length = 0x800;
    }
    if (input_keys[80] != 0) {
        game_state.line_length += 0x400;
        if (game_state.line_length > 0x12c00)
            game_state.line_length = 0x12c00;
    }
}

/* 0x132db2: forgets the line altogether, calls 0x11849f for the current worm
 * and clears turn_actions_left. */
void rope_abort(void)
{
    game_state.line_x = 0;
    game_state.line_y = 0;
    game_state.line_end_x = 0;
    game_state.line_end_y = 0;
    game_state.line_anchor_x = 0;
    game_state.line_anchor_y = 0;
    game_state.kamikaze_flying = 0;
    game_state.turn_clock_stopped = 0;
    rope_let_go = 0;
    game_state.rope_state = 0;
    game_state.bungee_state = 0;
    worm_take_out(game_state.current_worm);
    game_state.turn_actions_left = 0;
}

/* 0x132e09: whether the landscape is solid at (line_x, line_y), 4
 * above it, 4 above and 3 to the left, or 4 above and 4 to the right. */
int rope_end_hits_ground(void)
{
    int x, y;

    x = game_state.line_x / 512;
    y = game_state.line_y / 512;
    if (SOLID(x, y) || SOLID(x, y - 4) || SOLID(x - 3, y - 4)
        || SOLID(x + 4, y - 4))
        return 1;
    return 0;
}

/* 0x133007: a tick of the line. With rope_state 2 the worm swings: the arrows
 * act once rope_grip_wait is 0; the line is let go if there is nothing solid from
 * 1 above to 1 below (line_end_x, line_end_y), or, with the key at 0x342c11,
 * at (line_x, line_y). Otherwise the worm goes to line_length from
 * there at the angle rope_angle; if 0x132e09 finds it in the landscape, the
 * angle goes back and rope_angle_speed turns round, at half speed without an arrow
 * across. Then gravity, from gravity, and the speed move the angle, a
 * shorter line faster; a fast swing passing a quarter turn either way makes a
 * sound; the speed is damped; and the worm's picture follows the angle.
 * Whatever rope_state, a worm that has left the landscape gives the line up.
 * t is the angle a quarter turn on, then the line's length in steps, then the
 * new angle, then the picture's frame; u the old angle, then the speed; angle
 * the angle, then its step. Its exits jump to 0x12a0c2's `add esp, 0xc`, as
 * the original's, at another distance. */
void rope_tick(void)
{
    int angle, length, x, t, dy, y, lim, u;

    if (rope_retry_wait != 0)
        rope_retry_wait--;
    if (game_state.rope_state == 0)
        return;
    length = game_state.line_length;
    if (rope_grip_wait == 0)
        rope_keys();
    t = (rope_angle / 512 & 0xfff) + 0x400;
    t &= 0xfff;
    angle = rope_angle / 512 & 0xfff;
    if (game_state.rope_state == 2) {
        if (rope_push_wait != 0)
            rope_push_wait--;
        game_state.turn_clock_stopped = 1;
        if (rope_grip_wait != 0 && --rope_grip_wait == 0)
            weapon_use_up();
        x = game_state.line_end_x / 512;
        y = game_state.line_end_y / 512;
        if ((input_keys[57] != 0
             && !SOLID(game_state.line_x / 512,
                       game_state.line_y / 512)
             && rope_grip_wait == 0)
            || (!SOLID(x, y - 1) && !SOLID(x, y) && !SOLID(x, y + 1)
                && rope_grip_wait == 0)) {
            rope_release();
        } else {
            rope_let_go = 1;
            game_state.line_prev_x = game_state.line_x;
            game_state.line_prev_y = game_state.line_y;
            game_state.line_x = game_state.line_end_x
                + (math_sines_4096[t] << 9) / 65536
                * (game_state.line_length / 512);
            dy = (math_sines_4096[angle] << 9) / 65536
                * (game_state.line_length / 512);
            game_state.line_y = game_state.line_end_y + dy;
            WORM.speed_x = 1;
            WORM.speed_y = 1;
            WORM.x = game_state.line_x;
            WORM.y = game_state.line_y;
            WORM.draw_x = game_state.line_x;
            WORM.draw_y = game_state.line_y;
            game_state.kamikaze_flying = 1;
            game_state.cell_mask = 0;
            if (rope_end_hits_ground()) {
                rope_angle = rope_prev_angle;
                if (input_keys[75] != 0 || input_keys[77] != 0)
                    rope_angle_speed = -rope_angle_speed;
                else
                    rope_angle_speed = -rope_angle_speed / 2;
                game_state.line_length = length;
                rope_push_wait = 1;
                if (input_keys[57] != 0)
                    rope_release();
            }
            game_state.cell_mask = 0xffff;
            rope_angle_speed += (math_sines_4096[t] << 9) * game_state.gravity
                          / 65536 / 128;
            rope_prev_angle = rope_angle;
            t = game_state.line_length / 2048;
            if (t < 4)
                t = 4;
            else if (t > 50)
                t = 50;
            angle = rope_angle_speed * 25 / t;
            rope_angle += angle;
            t = rope_angle / 512 & 0xfff;
            u = rope_prev_angle / 512 & 0xfff;
            if (abs(rope_angle_speed) > 0x200) {
                if (random_range(0, 3) == 0 && rope_swing_sound_wait == 0
                    && t < 0x800 && u < 0x800
                    && ((t > 0x400 && u < 0x400)
                        || (t < 0x400 && u > 0x400))) {
                    rope_swing_sound_wait = 25;
                    snd_play(62, snd_pan_at_x(game_state.line_x), 255,
                               game_state.current_worm);
                } else if (t > 0x800 && u > 0x800
                           && ((t > 0xc00 && u < 0xc00)
                               || (t < 0xc00 && u > 0xc00))) {
                    snd_play(63, snd_pan_at_x(game_state.line_x), 255,
                               game_state.current_worm);
                }
            }
            u = abs(rope_angle_speed) / 256;
            lim = u;
            if (u > 8)
                lim = 8;
            rope_angle_speed = rope_angle_speed * rope_damping_factors[lim] / 65536;
            t = (rope_angle & 0x1fffff) / 256 / 512 & 0xf;
            WORM.picture_dx = -4;
            if (WORM.facing > 0) {
                WORM.picture_dx = -3;
                t = (7 - t) & 0xf;
            }
            t *= 16;
            WORM.anim_frame = t + 0x3840;
            WORM.animation = 57;
            WORM.picture_dy = 6;
        }
    }
    if (WORM.x < 0 || WORM.x > 0x78000
        || WORM.y > 0x2fc00)
        rope_abort();
    if (rope_swing_sound_wait != 0)
        rope_swing_sound_wait--;
}

/* 0x133793: draws the line, from (line_end_x, line_end_y) to just short of
 * (line_x, line_y), into the screen's 168 rows through the view
 * (view_x, view_y, zoom), in colours 9 and 10 by turns. It does
 * so with rope_state set or bungee_state at least 2, unless line_x is 0. */
void rope_draw(void)
{
    int dx, dy, step, x0, y0, x1, y1, x, y;

    if ((game_state.rope_state == 0 && game_state.bungee_state < 2)
        || game_state.line_x == 0)
        return;
    x0 = game_state.line_x / 512 - game_state.view_x;
    x1 = game_state.line_end_x / 512 - game_state.view_x;
    y0 = game_state.line_y / 512 - game_state.view_y;
    y1 = game_state.line_end_y / 512 - game_state.view_y;
    dx = game_state.line_x;
    dx -= game_state.line_end_x;
    dy = game_state.line_y;
    dy -= game_state.line_end_y;
    if (game_state.bungee_state >= 2) {
        x1 -= rope_bungee_side;
        dx += rope_bungee_side << 9;
    }
    x1 = (x1 << 16) / game_state.zoom;
    x0 = (x0 << 16) / game_state.zoom;
    y1 = (y1 << 16) / game_state.zoom;
    y0 = (y0 << 16) / game_state.zoom;
    if (abs(dx) > abs(dy)) {
        step = x1 < x0 ? 1 : -1;
        if (dx == 0)
            dx = 1;
        dy <<= 9;
        dy /= abs(dx);
        y1 <<= 9;
        y1 += 0x100;
        x = x1;
        while (x != x0) {
            if ((uint32_t)x < 320 && (uint32_t)y1 < 0x15000)
                gfx_screen_buffer[y1 / 512 * 320 + x] = (x & 1) + 9;
            x += step;
            y1 += dy;
        }
    } else {
        if (y1 < y0)
            step = 1;
        else
            step = -1;
        if (dy == 0)
            dy = 1;
        dx <<= 9;
        dx /= abs(dy);
        x = (x1 << 9) + 0x100;
        y = y1;
        while (y != y0) {
            if ((uint32_t)x < 0x28000 && (uint32_t)y < 168)
                gfx_screen_buffer[y * 320 + x / 512] = (y & 1) + 9;
            x += dx;
            y += step;
        }
    }
}

/* 0x1339da: puts the entry of walkers into the landscape: one pixel from
 * the current worm the way it faces, 6 above it, or, if the way there is
 * blocked, one pixel the other way; if that is blocked too, nothing is done.
 * Its way is the one taken, and its picture is of gfx_sprite_sheet going right,
 * else of gfx_sprite_sheet_mirrored. Its three ends are the add esp, 0x14 of 0x12a5b3. */
void weapon_sheep_start(void)
{
    int x, y, old_x, old_y, way, hit_x, hit_y, i = 0;

    game_state.cell_mask = 0;
    old_x = WORM.x / 512;
    old_y = WORM.y / 512;
    old_y -= 6;
    way = WORM.facing;
    x = old_x + way;
    y = old_y;
    if (landscape_trace_line(&x, &y, old_x, old_y, &hit_x, &hit_y)) {
        way = -way;
        x = old_x + way;
        if (landscape_trace_line(&x, &y, old_x, old_y, &hit_x, &hit_y))
            return;
    }
    game_state.walker_turn_wait = 0;
    game_state.walkers[i].x = x << 9;
    game_state.walkers[i].speed_x = 0;
    game_state.walkers[i].speed_y = 0;
    game_state.walkers[i].frame = 0;
    game_state.walkers[i].jump_ticks = 0;
    game_state.walkers[i].fuse = 500;
    game_state.walkers[i].y = (y + 6) << 9;
    game_state.walkers[i].old_x = game_state.walkers[i].x;
    game_state.walkers[i].old_y = game_state.walkers[i].y;
    game_state.walker_jump_sound_wait = 12;
    game_state.walkers[i].direction = way;
    if (way > 0)
        game_state.walkers[i].picture = gfx_sprite_sheet[756] + 112;
    else
        game_state.walkers[i].picture = gfx_sprite_sheet_mirrored[756] + 112;
}

/* 0x133b27: what the ground does to the entry of walkers, at (x, y) in pixels,
 * going dx across. It jumps, up and the way of dx, for 10 ticks, with a sound
 * if walker_jump_sound_wait is 0, which is then set to 50: if x, y + 1 is
 * solid, x, y - 15 is not, and x + dx or x + dx / 2, 4 above, is; or if x, y +
 * 8 is not solid and jump_ticks is 0. Else, with land above 0 and x, y + 1
 * solid, it stands there, at y. */
void weapon_sheep_jump(int x, int y, int dx, int land)
{
    int i = 0;

    game_state.cell_mask = (1 << game_state.current_worm) ^ 0xffff;
    if (y > 0) {
        if ((SOLID(x, y + 1) && !SOLID(x, y - 15)
             && (SOLID(x + dx, y - 4)
                 /* SOLID(x + dx / 2, y - 4), written out with its row cast
                  * by the user's approval: the match needs both. */
                 || ((y - 4) > 0 && (uint32_t)(x + dx / 2) < 960
                     && ((landscape_pixels[(y - 4) * 960 + (x + dx / 2)] != 128)
                         | (landscape_cells[(uint32_t)((y - 4) / 2)][(x + dx / 2) / 2]
                            & game_state.cell_mask)))))
            || (!SOLID(x, y + 8) && game_state.walkers[i].jump_ticks == 0)) {
            game_state.walkers[i].speed_x = 0x251;
            game_state.walkers[i].speed_y = -0x500;
            if (dx < 0)
                game_state.walkers[i].speed_x =
                    -game_state.walkers[i].speed_x;
            game_state.walkers[i].jump_ticks = 10;
            if (game_state.walker_jump_sound_wait == 0) {
                snd_play(17, snd_pan_at_x(x << 9), 255,
                           game_state.current_worm);
                game_state.walker_jump_sound_wait = 50;
            }
        } else if (SOLID(x, y + 1) && land > 0) {
            game_state.walkers[i].y = y << 9;
            game_state.walkers[i].speed_y = 0;
            game_state.walkers[i].speed_x = 0;
            game_state.walkers[i].jump_ticks = 0;
        }
    }
}

/* A word 0x134e5c sets by the picture it chooses. */
extern int32_t rope_picture_shift;

void rope_bungee_start(int fall);

/* SOLID with the cell's address added up column first, as the two pairs of
 * tests in 0x133f4e show. */
#define SOLID_COLUMN_FIRST(x, y)                                              \
    ((y) > 0 && (uint32_t)(x) < 960 &&                                        \
     ((landscape_pixels[(y) * 960 + (x)] != 128) |                                  \
      (*(landscape_cells[0] + (x) / 2 + (y) / 2 * 480) & game_state.cell_mask)))

/* 0x133f4e: a tick of the entry of walkers at (x, y), in pixels, after
 * 0x133b27. Solid 4 above, it is turned downwards, to 2/3 of its speed if that
 * is over 0x200, and put at the height it had, 2 lower if that is free. With
 * jump_ticks 0 it walks direction pixels, turning back where it would hit
 * something 3 above, and follows the ground: up while it is in it, else down up
 * to 3 pixels. Else it flies, and hitting something 4 above turns it back, at
 * half its speed if that was over 0x100. walker_turn_wait, set to 4 by a turn,
 * keeps the next one off for 4 ticks. */
void weapon_sheep_walk(int x, int y)
{
    int i = 0, n;

    if (SOLID(x, y - 4)) {
        if (game_state.walkers[i].speed_y < 0) {
            game_state.walkers[i].speed_y =
                -game_state.walkers[i].speed_y;
            if (abs(game_state.walkers[i].speed_y) > 0x200)
                game_state.walkers[i].speed_y =
                    game_state.walkers[i].speed_y * 2 / 3;
        }
        y = game_state.walkers[i].old_y / 512;
        if (!SOLID(x, y + 2))
            y += 2;
        game_state.walkers[i].old_y =
            game_state.walkers[i].y = y << 9;
    }
    if (game_state.walkers[i].jump_ticks == 0) {
        game_state.walkers[i].frame =
            (game_state.walkers[i].frame + 4) % 48;
        game_state.walkers[i].x +=
            game_state.walkers[i].direction << 9;
        if (SOLID_COLUMN_FIRST(x, y - 3)
            || SOLID_COLUMN_FIRST(x + game_state.walkers[i].direction,
                                  y - 3)) {
            if (game_state.walker_turn_wait == 0) {
                game_state.walker_turn_wait = 4;
                game_state.walkers[i].direction =
                    -game_state.walkers[i].direction;
            }
            game_state.walkers[i].x =
                game_state.walkers[i].old_x;
            game_state.walkers[i].y =
                game_state.walkers[i].old_y;
            y = game_state.walkers[i].old_y / 512;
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
        game_state.walkers[i].y = y << 9;
    } else {
        if (game_state.walkers[i].speed_y < 0)
            game_state.walkers[i].frame = 16;
        else
            game_state.walkers[i].frame = 32;
        if (SOLID_COLUMN_FIRST(x, y - 4)
            || SOLID_COLUMN_FIRST(x + game_state.walkers[i].direction,
                                  y - 4)) {
            if (game_state.walker_turn_wait == 0) {
                game_state.walker_turn_wait = 4;
                game_state.walkers[i].speed_x =
                    -game_state.walkers[i].speed_x;
                if (abs(game_state.walkers[i].speed_x) > 0x100)
                    game_state.walkers[i].speed_x /= 2;
            }
            game_state.walkers[i].x =
                game_state.walkers[i].old_x;
        }
    }
    if (game_state.walker_turn_wait != 0)
        game_state.walker_turn_wait--;
}

/* 0x1345ae: the tick of the entry of walkers, if its x is not 0: it moves,
 * under gravity, and is put to the ground by 0x133b27 and
 * 0x133f4e; its picture follows its way. With the key at 0x342c11, in its first
 * 4 ticks, it is put in anew by 0x1339da, and walker_hold_frame, 4 more each
 * time, between 100 and 292 sets its frame. It goes off when fuse, one less
 * each tick, is 0, or on the key once fuse is 484 or less: a blast of 150 and
 * twice the current worm's weapon_damage if its team's team_bonuses has
 * strong_walker set, else of 75 and weapon_damage. It is gone, too, left or
 * right of the landscape or below line 386, there with a splash. */
void weapon_sheep_tick(void)
{
    int y, x, way, i = 0;

    if (game_state.walkers[i].x == 0)
        return;
    game_state.settle_ticks = 50;
    way = game_state.walkers[i].direction;
    game_state.walkers[i].fuse--;
    if (game_state.walker_jump_sound_wait != 0)
        game_state.walker_jump_sound_wait--;
    game_state.walkers[i].old_x = game_state.walkers[i].x;
    game_state.walkers[i].old_y = game_state.walkers[i].y;
    game_state.walkers[i].x += game_state.walkers[i].speed_x;
    game_state.walkers[i].y += game_state.walkers[i].speed_y;
    game_state.walkers[i].speed_y += game_state.gravity;
    x = game_state.walkers[i].x / 512;
    y = game_state.walkers[i].y / 512;
    weapon_sheep_jump(x, y, game_state.walkers[i].direction * 30,
               game_state.walkers[i].speed_y);
    weapon_sheep_walk(x, y);
    if (input_keys[57] != 0 && game_state.walkers[i].fuse > 496) {
        weapon_sheep_start();
        game_state.walker_hold_frame += 4;
        if (game_state.walker_hold_frame > 100 && game_state.walker_hold_frame < 292)
            game_state.walkers[i].frame =
                game_state.walker_hold_frame + 0x71c;
    }
    if (way > 0)
        game_state.walkers[i].picture =
            gfx_sprite_sheet[756] + 112
            + game_state.walkers[i].frame / 16 * 16;
    else
        game_state.walkers[i].picture =
            gfx_sprite_sheet_mirrored[756] + 112
            + game_state.walkers[i].frame / 16 * 16;
    if (game_state.walkers[i].fuse == 0
        || (input_keys[57] != 0
            && game_state.walkers[i].fuse <= 484)) {
        if (game_state.team_bonuses[game_state.current_worm / 4].strong_walker != 0)
            weapon_blast_add(game_state.walkers[i].x - 0x1800,
                       game_state.walkers[i].y - 0x3000, 150,
                       WORM.weapon_damage * 2, 0);
        else
            weapon_blast_add(game_state.walkers[i].x - 0x1800,
                       game_state.walkers[i].y - 0x3000, 75,
                       WORM.weapon_damage, 0);
        game_state.walkers[i].x = 0;
    }
    if ((uint32_t)x > 960 || y > 386) {
        game_state.walkers[i].x = 0;
        if (y > 386)
            snd_splash_at_x(x << 9, 128);
    }
}

/* 0x134879: draws the entry of walkers, if its x is not 0. */
void weapon_sheep_draw(void)
{
    if (game_state.walkers[0].x != 0)
        view_queue_sprite(game_state.walkers[0].picture,
                   game_state.walkers[0].x / 512 - 8,
                   game_state.walkers[0].y / 512 - 5, 16, 6);
}

/* 0x1348c4: puts the line of 0x1327ba at the current worm, 2 below it, with
 * bungee_state 2: it points down, a little to the side by the way the worm
 * faces, and is to be as long as the fall, up to 150, less 24, from 2. The worm
 * loses its picture, anim_frame 0, and 250 are taken from turn_ticks_left, down
 * to 0. */
void rope_bungee_start(int fall)
{
    game_state.line_end_x = WORM.x;
    rope_bungee_side = WORM.facing * 3;
    game_state.line_end_y = WORM.y + 0x400;
    game_state.line_x = game_state.line_end_x;
    game_state.line_y = game_state.line_end_y;
    game_state.line_prev_x = game_state.line_x;
    game_state.line_prev_y = game_state.line_y;
    game_state.line_anchor_x = game_state.line_end_x;
    game_state.line_anchor_y = game_state.line_end_y;
    rope_angle_speed = 0;
    if (WORM.facing > 0)
        rope_angle = 0x40000;
    else
        rope_angle = 0xc0000;
    if (fall > 150)
        fall = 150;
    game_state.line_length = 0x400;
    game_state.bungee_length = (fall - 24) << 9;
    WORM.animation = 64;
    WORM.anim_frame = 0;
    rope_bungee_sway_div = 0x100;
    rope_bungee_growth = 0;
    rope_bungee_full = 0;
    game_state.shot_power = 17;
    game_state.controls_locked = 1;
    game_state.unlock_wait = 0;
    game_state.turn_clock_stopped = 1;
    game_state.kamikaze_flying = 1;
    game_state.turn_ticks_left -= 250;
    game_state.bungee_state = 2;
    if (game_state.turn_ticks_left < 0)
        game_state.turn_ticks_left = 0;
    weapon_use_up();
}

/* 0x134a2f: unless the current worm has jump_phase or thrown set, counts the
 * free pixels under it, down to line 366, and with more than 40 calls
 * 0x1348c4. */
void rope_bungee_check_fall(void)
{
    int x, y, fall, i = game_state.current_worm;

    if (game_state.worms[i].jump_phase != 0
        || game_state.worms[i].thrown != 0)
        return;
    x = game_state.worms[i].x / 512;
    y = game_state.worms[i].y / 512;
    fall = 0;
    while (!SOLID(x, y) && y < 366) {
        y++;
        fall++;
    }
    if (fall > 40)
        rope_bungee_start(fall);
}

/* 0x134b2e: the arrows while the worm hangs with bungee_state 2. As 0x132ba8,
 * but the push is 0x800 or 16, and the arrows up and down shorten and
 * lengthen the line by 1 pixel, to within 5 of bungee_length. The mask is 0
 * here, so that only the landscape's picture makes a point solid. */
void rope_bungee_keys(void)
{
    int way, angle;

    game_state.cell_mask = 0;
    if (input_keys[77] != 0 || input_keys[75] != 0) {
        if (rope_angle_speed > 0)
            way = 1;
        else
            way = -1;
        if (abs(rope_angle_speed) < 0x200
            && SOLID(game_state.line_x / 512,
                     game_state.line_y / 512))
            rope_angle_speed += way << 11;
        else
            rope_angle_speed += way << 4;
        if (game_cheat_on == 0) {
            angle = rope_angle & 0x1fffff;
            if (angle > 0x100000 && angle < 0x180000 && rope_angle_speed > 0)
                rope_angle_speed = rope_angle_speed * 232 / 256;
            if (angle < 0 || (angle > 0x180000 && rope_angle_speed < 0))
                rope_angle_speed = rope_angle_speed * 232 / 256;
        }
    }
    if (input_keys[72] != 0
        && game_state.bungee_length - 0xa00 < game_state.line_length)
        game_state.line_length -= 0x200;
    if (input_keys[80] != 0
        && game_state.bungee_length + 0xa00 > game_state.line_length)
        game_state.line_length += 0x200;
}

/* 0x134d25: the end of the hanging with bungee_state 2: the current worm gets
 * 17/16 of the line's last step for its speed, faces the way it goes and has
 * thrown set, as 0x132993 does it, and the line is forgotten; then
 * 0x11a919. */
void rope_bungee_release(void)
{
    game_state.bungee_state = 0;
    WORM.speed_x = (game_state.line_x - game_state.line_prev_x) * 272
                    / 256;
    WORM.speed_y = (game_state.line_y - game_state.line_prev_y) * 272
                    / 256;
    if (WORM.speed_x > 0)
        WORM.facing = 1;
    else
        WORM.facing = -1;
    WORM.thrown = 1;
    WORM.picture_dx = 0;
    WORM.picture_dy = 0;
    game_state.line_x = 0;
    game_state.line_y = 0;
    game_state.line_end_x = 0;
    game_state.line_end_y = 0;
    game_state.line_anchor_x = 0;
    game_state.line_anchor_y = 0;
    game_state.controls_locked = 0;
    game_state.unlock_wait = 0;
    game_state.shot_power = 16;
    game_state.released_from_line = 1;
    game_state.kamikaze_flying = 0;
    game_state.turn_clock_stopped = 0;
    weapon_choose_bungee();
}

/* 0x134e5c: gives the current worm the picture for the angle rope_angle, one
 * of 8 over the first quarter turns, the first one above 0x180000, mirrored
 * when it faces left; sets rope_picture_shift to -12 from the fifth on, else 0. */
void rope_bungee_set_picture(void)
{
    int angle, frame;

    angle = rope_angle & 0x1fffff;
    frame = angle / 256 / 512;
    if (angle > 0x180000)
        frame = 0;
    if (frame >= 7)
        frame = 7;
    if (WORM.facing < 0)
        frame = 7 - frame;
    WORM.animation = 66;
    frame *= 16;
    WORM.anim_frame = frame + 0x3740;
    if (frame >= 0x40)
        rope_picture_shift = -12;
    else
        rope_picture_shift = 0;
    WORM.picture_dy = 10;
}

/* The angle of that swaying, 0x200000 to a turn. */
extern int32_t rope_bungee_sway_angle;


/* 0x134f12: a tick of the hanging, from bungee_state 2. The arrows act unless
 * replay_playing is set. While the line grows, under gravity, to
 * bungee_length, ground at its end stops the worm there. Then, as 0x133007 does
 * it: the key at 0x342c11 lets go if nothing is solid at (line_x,
 * line_y); the worm goes to the line's end at the angle rope_angle, the
 * length swaying by a quarter of it, less and less; ground that the
 * landscape's picture shows there turns it back; gravity and the speed move
 * the angle; and with bungee_state 3 0x134e5c gives it its picture. A worm that
 * has left the landscape gives the line up. t is the angle a quarter turn on,
 * then the line's length in steps; dy a quarter of the length, then the
 * worm's height from the line's end. */
void rope_bungee_tick(void)
{
    int t, length, sway, angle, speed, dy, dx;

    if (game_state.bungee_state < 2)
        return;
    length = game_state.line_length;
    if (replay_playing == 0)
        rope_bungee_keys();
    game_state.cell_mask = 0;
    if (rope_bungee_full == 0
        && game_state.line_length < game_state.bungee_length) {
        if (SOLID(game_state.line_x / 512,
                  game_state.line_y / 512)) {
            rope_bungee_release();
            WORM.speed_x = 0;
            WORM.speed_y = 0;
            WORM.x = game_state.line_prev_x;
            WORM.y = game_state.line_prev_y;
            return;
        }
        game_state.line_length += rope_bungee_growth;
        rope_bungee_growth += game_state.gravity;
        if (game_state.line_length >= game_state.bungee_length) {
            game_state.line_length = game_state.bungee_length;
            rope_bungee_full = 1;
        }
    }
    t = (rope_angle / 512 & 0xfff) + 0x400;
    t &= 0xfff;
    angle = rope_angle / 512 & 0xfff;
    game_state.turn_clock_stopped = 1;
    if (input_keys[57] != 0
        && !SOLID(game_state.line_x / 512,
                  game_state.line_y / 512)) {
        rope_bungee_release();
    } else {
        dy = game_state.line_length / 4;
        if (dy == 0)
            dy = 0x200;
        sway = math_sines_4096[rope_bungee_sway_angle / 512] * dy / 65536;
        rope_bungee_sway_angle = (rope_bungee_sway_angle + 0x7000) & 0x1fffff;
        sway = (sway << 8) / rope_bungee_sway_div;
        if (rope_bungee_sway_div < 0x800)
            rope_bungee_sway_div += 2;
        game_state.line_prev_x = game_state.line_x;
        game_state.line_prev_y = game_state.line_y;
        dx = ((game_state.line_length + sway) / 512)
            * ((math_sines_4096[t] << 9) / 65536);
        game_state.line_x = game_state.line_end_x + dx;
        dy = (math_sines_4096[angle] << 9) / 65536
            * ((game_state.line_length + sway) / 512);
        game_state.line_y = game_state.line_end_y + dy;
        game_state.cell_mask = 0;
        if (SOLID(game_state.line_x / 512,
                  game_state.line_y / 512)) {
            rope_angle = rope_prev_angle;
            if (input_keys[75] != 0 || input_keys[77] != 0)
                rope_angle_speed = -rope_angle_speed;
            else
                rope_angle_speed = -rope_angle_speed / 2;
            game_state.line_length = length;
            game_state.line_x = game_state.line_prev_x;
            game_state.line_y = game_state.line_prev_y;
            if (input_keys[57] != 0)
                rope_bungee_release();
        }
        game_state.cell_mask = 0xffff;
        WORM.x = game_state.line_x;
        WORM.y = game_state.line_y;
        WORM.draw_x = game_state.line_x;
        WORM.draw_y = game_state.line_y;
        game_state.kamikaze_flying = 1;
        rope_angle_speed += (math_sines_4096[t] << 9) * game_state.gravity
                      / 65536 / 128;
        rope_prev_angle = rope_angle;
        t = game_state.line_length / 2048;
        if (t < 4)
            t = 4;
        else if (t > 50)
            t = 50;
        rope_angle += rope_angle_speed * 25 / t;
        speed = abs(rope_angle_speed);
        speed /= 256;
        if (speed > 8)
            speed = 8;
        rope_angle_speed = rope_angle_speed * rope_damping_factors[speed] / 65536;
        if (game_state.bungee_state == 3)
            rope_bungee_set_picture();
    }
    if (WORM.x < 0 || WORM.x > 0x78000
        || WORM.y > 0x2fc00)
        rope_abort();
}
