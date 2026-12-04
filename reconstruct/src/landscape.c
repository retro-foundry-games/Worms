/* WRMS.EXE (Worms, Team17, 1995), code object, 0x128183-0x129dd7: a copy of
 * a picture with clipping, and the landscape's picture made and loaded.
 * Pictures placed on its surface, the marking of its solid runs, textures, its
 * clearing and single pixels; a line of surface drawn at random, a bridge,
 * places for things to stand on it and tests of a place; the worms and the
 * objects of 0x337182 put on it; the pictures drawn by hand that belong to a
 * landscape file, and the loading of such a file with its line of settings;
 * and a landscape made from a number. One translation unit, which starts at
 * 0x128183 or earlier: shared epilogues tie 0x128496 to 0x1299c9, and the
 * padding ahead of 0x129a13's jump table puts the object's start at 3 modulo 4
 * before 0x128496 (docs/units.md). Whether it also holds random.c, ahead
 * of it, is not shown. */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "worms.h"

/* 0x128183: copies the part of a picture at (sx, sy) to (x, y), leaving out
 * the lines from `bottom` down and line 0 and above, and the columns outside 1
 * to dst_pitch - 1. With landscape_undo_on set, calls 0x12a65c first. */
void landscape_blit_clipped(const uint8_t *src, int sx, int sy, int width, int height,
                uint8_t *dst, int x, int y, int src_pitch, int dst_pitch,
                int bottom)
{
    int row, i;

    src = src + sy * src_pitch + sx;
    dst = dst + y * dst_pitch + x;
    if (landscape_undo_on != 0)
        gfx_drawn_over_save(src, dst, width, height, src_pitch, dst_pitch);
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


/* A picture's rectangle in the 320-wide sheet at 0x1ea290. */
typedef struct {
    int32_t x, y, width, height;
} rect16e994_t;
STATIC_ASSERT(rect16e994_t_size, sizeof(rect16e994_t) == 0x10);
extern rect16e994_t landscape_decor_rects[];

/* The sine table the surface follows, one value per degree, scaled by 65536
 * (inferred from the division). */
extern const int32_t landscape_sines_360[360];

/* The parts of the palette that 0x129471 and 0x1294e1 put aside: 16 and 48
 * colours of 4 bytes. */
extern uint8_t pal_kept_low[64];
extern uint8_t pal_kept_high[192];

/* The length that goes with each of the tracks a landscape's settings name. */
extern int32_t cd_track_lengths[14];
/* The values the three settings of 0x1296fe choose among. */
extern int32_t landscape_gravities[3], landscape_frictions[3], landscape_wind_maxima[4];

/* The extensions "BK1", "BK2", "PCX" and "INF", and the settings of a
 * landscape without a file of them. */
extern char landscape_ext_bk1[], landscape_ext_bk2[], landscape_ext_pcx[], landscape_ext_inf[];
extern char landscape_inf_defaults[];

extern int weapon_mine_near(int x, int y);

/* 0x128258: stands pictures on the landscape's surface: at every twelfth
 * column that has one, if a draw of 0 to `chance` gives 0, picture `first` plus
 * a draw of 0 to `range`, mirrored or not by a third draw, with its bottom 4
 * lines below the lowest surface under it; then goes `skip` columns on. It is
 * left out where it would reach the right edge, the surface is too low or too
 * uneven under it, it would start above line 33, or one of three points 2
 * lines below the lowest surface is empty. The loop after those tests reads
 * the same pixel every time. */
void landscape_scatter_objects(int skip, int chance, int range, int first)
{
    int three, x, i, n, width, height, top, bottom, quarter, empty, y;

    x = 0;
    for (; x < 960; x++) {
        if (x % 12 == 0 && random_range(0, chance) == 0 && landscape_surface[x] > 0) {
            n = first + random_range(0, range);
            width = landscape_decor_rects[n].width;
            height = landscape_decor_rects[n].height;
            if (x + width < 960) {
                top = 400;
                bottom = 32;
                for (i = 0; i < width; i++) {
                    if (top > landscape_surface[x + i])
                        top = landscape_surface[x + i];
                    if (bottom < landscape_surface[x + i])
                        bottom = landscape_surface[x + i];
                }
                quarter = width / 4;
                empty = 0;
                if (landscape_pixels[(bottom + 2) * 960 + x + quarter + quarter / 2]
                    == 128)
                    empty = 1;
                if (landscape_pixels[quarter * 2 + ((bottom + 2) * 960 + x)
                               + quarter / 2] == 128)
                    empty = 1;
                three = quarter * 3;
                if (landscape_pixels[(bottom + 2) * 960 + x + three + quarter / 2]
                    == 128)
                    empty = 1;
                for (i = 0; i < width && !empty; i++) {
                    if (landscape_pixels[(bottom + 2) * 960 + x] == 128)
                        empty = 1;
                }
                if (bottom < 334 && bottom - top < 32) {
                    y = bottom + 4;
                    y -= height;
                    if (y > 32 && !empty) {
                        gfx_blit_behind(landscape_object_sheet, landscape_decor_rects[n].x, landscape_decor_rects[n].y,
                                   width, height, landscape_pixels, x, y, 320, 960,
                                   400, random_range(0, 1));
                    }
                }
            }
            x += skip;
        }
    }
}

/* 0x128496: marks each column of the landscape: its runs of pixels that are not
 * 128 take turns between ending marks: counting the pixels that are not 128 from
 * the top, the odd ones become 129 and the even ones 130. Notes in landscape_surface
 * the line of the first 129. */
void landscape_mark_runs(void)
{
    int x, y, odd;

    for (x = 0; x < 960; x++) {
        landscape_surface[x] = 0;
        odd = 0;
        y = 0;
        while (y < 400) {
            if (landscape_pixels[y * 960 + x] != 128) {
                odd ^= 1;
                if (odd != 0) {
                    landscape_pixels[y * 960 + x] = 129;
                    if (landscape_surface[x] == 0)
                        landscape_surface[x] = y;
                } else {
                    landscape_pixels[y * 960 + x] = 130;
                }
            }
            y++;
        }
    }
}

/* 0x128517: fills each column below a pixel marked 129, up to the next marked
 * 130, with a texture of 128x128 pixels in a 320-wide picture. */
void landscape_fill_texture(const uint8_t *texture)
{
    int x, y;

    for (x = 0; x < 960; x++) {
        y = 0;
        for (; y < 400; y++) {
            if (landscape_pixels[y * 960 + x] == 129) {
                y++;
                while (landscape_pixels[y * 960 + x] != 130 && y < 400) {
                    landscape_pixels[y * 960 + x] =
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
void landscape_draw_edge(const uint8_t *strip, int mark)
{
    int x, y, i;

    for (x = 0; x < 960; x++) {
        y = 0;
        for (; y < 400; y++) {
            if (landscape_pixels[y * 960 + x] == mark) {
                for (i = 0;
                     i < 8 && y < 400 && landscape_pixels[y * 960 + x] != 130;
                     y++, i++)
                    landscape_pixels[y * 960 + x] = strip[i * 320 + (x & 31)];
            }
        }
    }
}

/* 0x12862b: as 0x128598, over pixels of 130 too. */
void landscape_draw_edge_over(const uint8_t *strip, int mark)
{
    int x, y, i;

    for (x = 0; x < 960; x++) {
        y = 0;
        for (; y < 400; y++) {
            if (landscape_pixels[y * 960 + x] == mark) {
                for (i = 0; i < 8 && y < 400; y++, i++)
                    landscape_pixels[y * 960 + x] = strip[i * 320 + (x & 31)];
            }
        }
    }
}

/* 0x1286a7: empties the landscape: all of its pixels become 128. */
void landscape_clear(void)
{
    int i;

    for (i = 0; i < 400 * 960;)
        landscape_pixels[i++] = 128;
}

/* 0x1286bc: sets a pixel of the landscape, if it is inside it. */
void landscape_set_pixel(int x, int y, uint8_t value)
{
    if (x >= 0 && x < 960 && y >= 0 && y < 400)
        landscape_pixels[y * 960 + x] = value;
}

/* 0x1286e9: a pixel of the landscape, 0 outside it. */
int landscape_get_pixel(int x, int y)
{
    if (x >= 0 && x < 960 && y >= 0 && y < 400)
        return landscape_pixels[y * 960 + x];
    return 0;
}



/* 0x12871f: draws a line of pixels of the value 1 across the empty landscape,
 * from the left edge until its pen leaves the right one: its height follows a
 * sine whose angle, base and amplitude wander at random, and where the angle's
 * half turn is within 40 of its ends the pen may turn back for a stretch. It
 * also finds the leftmost and rightmost columns of its stretches more than 80
 * wide above line 330, which nothing reads. */
void landscape_draw_outline(void)
{
    int base;
    int amplitude;
    int amplitude_step;
    int turn;
    int thicken;
    int level;
    int x;
    int dir;
    int y;
    int angle;
    int left;
    int right;
    int first;
    int last;

    first = 960;
    last = -1;
    left = 960;
    x = 0;
    right = -1;
    dir = 1;
    thicken = random_range(50, 100);
    angle = random_range(0, 359);
    if (angle % 180 < 40 || angle % 180 > 140)
        level = 1;
    else
        level = 0;
    base = random_range(250, 350);
    amplitude = random_range(50, 150);
    amplitude_step = random_range(-1, 1);
    turn = random_range(25, 50);
    while (x < 960) {
        if (random_range(0, 1) == 0) {
            angle = (angle + random_range(0, 1)) % 360;
            if (angle % 180 < 40 || angle % 180 > 140)
                level = 1;
            else
                level = 0;
        }
        y = base + amplitude * landscape_sines_360[angle] / 65536;
        if (x >= 0 && y < 399) {
            if (landscape_get_pixel(x, y - 1) == 128 && landscape_get_pixel(x, y) == 128
                && landscape_get_pixel(x, y + 1) == 128) {
                if (y < 330) {
                    if (x < left)
                        left = x;
                    if (x > right)
                        right = x;
                }
                if ((y >= 330 || x == 0 || x == 959) && right > -1) {
                    if (right - left > 80) {
                        if (left < first)
                            first = left;
                        if (right > last)
                            last = right;
                    }
                    left = 960;
                    right = -1;
                }
                landscape_set_pixel(x, y, 1);
                y++;
                if (level == 1) {
                    if (dir == -1) {
                        landscape_set_pixel(x, y, 1);
                        dir = 1;
                        thicken = random_range(50, 100);
                    }
                } else if (random_range(0, thicken) == 0) {
                    landscape_set_pixel(x, y, 1);
                    if (dir == 1)
                        dir = -1;
                    else
                        dir = 1;
                    thicken = random_range(50, 100);
                }
                x += dir;
            }
        } else {
            if (level == 1 && dir == -1) {
                dir = 1;
                thicken = random_range(50, 100);
            }
            x += dir;
        }
        if (level == 1) {
            amplitude += amplitude_step;
            if (amplitude < 50)
                amplitude = 50;
            if (amplitude > 150)
                amplitude = 150;
            if (random_range(0, turn) == 0) {
                turn = random_range(25, 50);
                amplitude_step = random_range(-1, 1);
            }
        }
        base += random_range(-1, 1);
        if (base < 250)
            base = 250;
        if (base > 350)
            base = 350;
    }
}

/* 0x128a7b: draws a bridge over the first gap it finds: from the first column
 * from 48 whose surface is within lines 100 to 334, goes right to a column
 * before one whose surface is outside lines 100 to 366, where the bridge
 * starts at that column's height, and on to a column at least 128 further
 * whose surface is within 8 lines of that height, giving up after 128 columns
 * that are not. It then draws the bridge's pieces and makes its line the
 * surface of the columns under it. */
void landscape_add_bridge(void)
{
    int x, start, end, level, count, i;

    x = 48;
    while ((landscape_surface[x] < 100 || landscape_surface[x] > 334) && x < 960)
        x++;
    start = 0;
    end = 0;
    level = 0;
    while (start == 0 && x < 960) {
        x++;
        if (landscape_surface[x] > 366 || landscape_surface[x] < 100) {
            start = x - 1;
            level = landscape_surface[x - 1];
        }
    }
    count = 0;
    while (start != 0 && end == 0 && x < 960) {
        x++;
        if (landscape_surface[x] < 366 && landscape_surface[x] > 100) {
            if (x < start + 128)
                start = 0;
            if (landscape_surface[x] < level - 8 || landscape_surface[x] > level + 8) {
                count++;
                if (count > 128)
                    start = 0;
            } else {
                end = x - 96;
            }
        }
    }
    if (start != 0 && end != 0) {
        level -= 12;
        x = start - 32;
        gfx_blit_behind(landscape_object_sheet, 224, 175, 32, 25, landscape_pixels, x,
                   level, 320, 960, 400, 0);
        level -= 16;
        x += 32;
        gfx_blit_behind(landscape_object_sheet, 224, 175, 32, 25, landscape_pixels, x,
                   level, 320, 960, 400, 0);
        while (x < end) {
            x += 32;
            gfx_blit_behind(landscape_object_sheet, 256, 175, 32, 9, landscape_pixels, x,
                       level, 320, 960, 400, 0);
        }
        x += 32;
        gfx_blit_behind(landscape_object_sheet, 288, 175, 32, 25, landscape_pixels, x,
                   level, 320, 960, 400, 0);
        x += 32;
        gfx_blit_behind(landscape_object_sheet, 288, 175, 32, 25, landscape_pixels, x,
                   level + 16, 320, 960, 400, 0);
        for (i = start - 8; i < x && i < 960; i++)
            landscape_surface[i] = level;
    }
}

/* 0x128cbe: draws a column from 32 to 928 whose surface is within lines 32 to
 * 334, and a line of it for something to stand on, with the cell map left out
 * of what is solid: with `below` 0, the first solid line from 16 down, or 400.
 * Else it goes up from line 366: up to what is solid, and on through it; if 5
 * lines under where that ends is solid, it starts again from the top and goes
 * down to what is solid. */
void landscape_pick_spot(int *px, int *py, int below)
{
    int x, y, cell1, cell2, cell3;

    game.cell_mask = 0;
    x = ai_rng_range(0, 0x380) + 32;
    while (landscape_surface[x] < 32 || landscape_surface[x] > 334)
        x = ai_rng_range(0, 0x380) + 32;
    if (below != 0) {
        y = 366;
        if (!SOLID(x, y)) {
            while (!(y-- > 0 && (uint32_t)x < 960 &&
                     (cell1 = landscape_cells[y-- / 2][x / 2] & game.cell_mask,
                      (landscape_pixels[y-- * 960 + x] != 128) | cell1)) &&
                   y > 16)
                ;
        }
        while ((y-- > 0 && (uint32_t)x < 960 &&
                (cell2 = landscape_cells[y-- / 2][x / 2] & game.cell_mask,
                 (landscape_pixels[y-- * 960 + x] != 128) | cell2)) &&
               y > 16)
            ;
        y += 3;
        if (SOLID(x, y - 8)) {
            y = 0;
            while (!(y++ > 0 && (uint32_t)x < 960 &&
                     (cell3 = landscape_cells[y++ / 2][x / 2] & game.cell_mask,
                      (landscape_pixels[y++ * 960 + x] != 128) | cell3)) &&
                   y < 400)
                ;
        }
    } else {
        y = 16;
        while (!SOLID(x, y) && y < 400)
            y++;
    }
    *px = x;
    *py = y;
}

/* 0x128fcb: whether a place, in 512ths of a pixel, is within 23 pixels both
 * ways of one of the 16 worms' x and y, or on line 16 or above or
 * line 374 or below. */
int landscape_spot_taken(int x, int y)
{
    int i, found;

    x /= 512;
    y /= 512;
    found = 0;
    for (i = 0; i < 16 && !found; i++) {
        if ((abs(game.worms[i].x / 512 - x) < 24
             && abs(game.worms[i].y / 512 - y) < 24)
            || y <= 16 || y >= 374)
            found = 1;
    }
    return found;
}

/* 0x129062: the first solid line of a column from 16 down, above line 334, or
 * -1. */
int landscape_column_top(int x)
{
    int y;

    y = 16;
    while (y < 334 && !SOLID(x, y))
        y++;
    if (y >= 334)
        y = -1;
    return y;
}


/* 0x1290fc: places the worms of the match's sides. With saved_settings.random_placing set, each at
 * a place of 0x128cbe's, from above and from below by turns, that is clear of
 * the others, in 513 tries. Else each side's four, 24 columns apart and 128
 * between sides, from column 32, each at the first line 0x129062 gives from the
 * next column on. Sets landscape_failed if one cannot be placed. The loop that is to
 * skip columns by their surface asks for it to be under line 8 and over line
 * 334 at once, and never runs. */
void landscape_place_worms(void)
{
    int x, y, i, j, n, below, placed;

    x = 0;
    y = 0;
    below = 0;
    if (saved_settings.random_placing != 0) {
        for (i = 0; i < match_team_count * 4; i++) {
            n = 0;
            do {
                landscape_pick_spot(&x, &y, below);
                below ^= 1;
            } while (landscape_spot_taken(x << 9, y << 9) && n++ < 512);
            if (n < 512) {
                game.worms[i].x = x << 9;
                game.worms[i].y = (y - 1) << 9;
                game.worms[i].draw_x =
                    game.worms[i].x;
                game.worms[i].draw_y =
                    game.worms[i].y;
            } else {
                landscape_failed = 1;
            }
        }
    } else {
        placed = 0;
        x = 32;
        for (i = 0; i < match_team_count && x < 960; i++) {
            while (landscape_surface[x] < 8 && landscape_surface[x] > 334 && x < 928)
                x++;
            for (j = 0; j < 4; j++) {
                y = -1;
                while (y < 0 && x < 928) {
                    x++;
                    y = landscape_column_top(x);
                }
                if (x < 928) {
                    game.worms[i * 4 + j].x = x << 9;
                    game.worms[i * 4 + j].y = y << 9;
                    placed++;
                }
                x += 24;
            }
            x += 128;
        }
        if (placed < match_team_count * 4)
            landscape_failed = 1;
    }
}

/* 0x1292a8: places the saved_settings.max_mines objects of mines, each 2 lines above a
 * place of 0x128cbe's that is clear of the worms, of what 0x131b8c looks for
 * and of what is solid, in 513 tries; one that cannot be placed gets 0 as its
 * x. With saved_settings.dud_mines set, one in five gets -1 in trigger_mode. */
void landscape_place_mines(void)
{
    int x, y, i, n;

    for (i = 0; i < saved_settings.max_mines; i++) {
        n = 0;
        do {
            landscape_pick_spot(&x, &y, 0);
            y -= 2;
        } while ((landscape_spot_taken(x << 9, y << 9) || weapon_mine_near(x, y)
                  || SOLID(x, y)) && n++ < 512);
        if (n < 512) {
            game.mines[i].speed_x = 0;
            game.mines[i].speed_y = 0;
            game.mines[i].spin = 0;
            game.mines[i].x = x << 9;
            game.mines[i].fuse = 0;
            game.mines[i].y = y << 9;
            if (saved_settings.dud_mines != 0 && random_range(0, 4) == 0)
                game.mines[i].trigger_mode = -1;
            else
                game.mines[i].trigger_mode = 0;
            game.mines[i].view_follow_ticks = 0;
        } else {
            game.mines[i].x = 0;
        }
    }
}

/* 0x129401: empties the landscape's lines 384 to 399. */
void landscape_clear_bottom(void)
{
    int i;

    for (i = 384 * 960; i < 400 * 960;)
        landscape_pixels[i++] = 128;
}

/* 0x129419: notes in landscape_surface the first line of each column that is not
 * empty, 0 where the column is. */
void landscape_find_surface(void)
{
    int x, y;

    for (x = 0; x < 960; x++) {
        landscape_surface[x] = 0;
        y = 0;
        for (; y < 400; y++) {
            if (landscape_pixels[y * 960 + x] != 128) {
                landscape_surface[x] = y;
                y = 400;
            }
        }
    }
}

/* 0x129471: copies a picture of 200 lines of 320 pixels to lines of 324, adding
 * 16 to each pixel and repeating each line's first 4 after it; fills the 56
 * lines after it with the colour at the start of the next to last of its
 * lines; and puts 16 colours of pal_base aside. */
void landscape_convert_back(const uint8_t *src, uint8_t *dst)
{
    int i, y;
    uint8_t c;
    uint8_t fill;

    for (y = 0; y < 200; y++) {
        for (i = 0; i < 320; i++) {
            c = src[i];
            c += 16;
            dst[i] = c;
        }
        *(int32_t *)(dst + 320) = *(int32_t *)dst;
        src += 320;
        dst += 324;
    }
    dst -= 324;
    fill = dst[-324];
    for (i = 0; i < 56 * 324; i++)
        dst[i] = fill;
    for (i = 0; i < 64;) {
        pal_kept_low[i] = pal_base[i];
        i++;
    }
}

/* 0x1294e1: as 0x129471, for a picture whose pixels of 0 become 128 and the
 * others move by 128; puts 48 colours aside. */
void landscape_convert_far(const uint8_t *src, uint8_t *dst)
{
    int i;
    uint8_t c;
    int y;
    uint8_t fill;

    y = 0;
    while (y < 200) {
        for (i = 0; i < 320; i++) {
            c = src[i];
            if (c == 0)
                c = 128;
            else
                c += 128;
            dst[i] = c;
        }
        *(int32_t *)(dst + 320) = *(int32_t *)dst;
        src += 320;
        dst += 324;
        y++;
    }
    dst -= 324;
    fill = dst[-324];
    for (i = 0; i < 56 * 324; i++)
        dst[i] = fill;
    for (i = 0; i < 192;) {
        pal_kept_high[i] = pal_base[i];
        i++;
    }
}

/* 0x129574: puts the colours set aside back into pal_base, from its 17th and
 * its 129th colour. */
void landscape_restore_colours(void)
{
    int i;

    for (i = 0; i < 64;) {
        pal_base[64 + i] = pal_kept_low[i];
        i++;
    }
    for (i = 0; i < 192;) {
        pal_base[512 + i] = pal_kept_high[i];
        i++;
    }
}


/* 0x1295a1: loads the pictures "BK1" and "BK2" beside the file named in
 * file_name_buffer, if the first is there, with file_pcx_state's first field set, and
 * puts the name's extension back to "PCX". A picture is read only if it is
 * shorter than 0x10000 bytes. landscape_file_backdrop is 0x8888 once the pictures are the
 * file's own. */
void landscape_load_backdrops(void)
{
    int length;
    char *ext;

    landscape_file_backdrop = 0;
    landscape_backdrop_loaded = -1;
    file_pcx_state.keep_palette = 1;
    ext = &file_name_buffer[strlen(file_name_buffer) - 3];
    rt_sprintf(ext, landscape_ext_bk1);
    length = file_length(file_name_buffer);
    if (length != 0) {
        if (file_load_raw(file_name_buffer, landscape_file_data, 0x10000) == 0) {
            if (file_pcx_decode(landscape_file_data, landscape_pixels, pal_base, length)) {
                landscape_convert_back(landscape_pixels, landscape_near_layer);
                landscape_file_backdrop = 0x8888;
                ext = &file_name_buffer[strlen(file_name_buffer) - 3];
    rt_sprintf(ext, landscape_ext_bk2);
                length = file_length(file_name_buffer);
                if (file_load_raw(file_name_buffer, landscape_file_data, 0x10000) == 0) {
                    if (file_pcx_decode(landscape_file_data, landscape_pixels, pal_base, length))
                        landscape_convert_far(landscape_pixels, landscape_far_layer);
                } else {
                    landscape_file_backdrop = 0;
                }
            }
        }
    }
    ext = &file_name_buffer[strlen(file_name_buffer) - 3];
    rt_sprintf(ext, landscape_ext_pcx);
    file_pcx_state.keep_palette = 0;
}

/* 0x1296fe: looks up three settings, each held to its table's entries. */
void landscape_set_physics(int first, int second, int third)
{
    if (first < 0)
        first = 0;
    if (first > 2)
        first = 2;
    game.gravity = landscape_gravities[first];
    if (second < 0)
        second = 0;
    if (second > 2)
        second = 2;
    game.ground_friction = landscape_frictions[second];
    if (third < 0)
        third = 0;
    if (third > 3)
        third = 3;
    game.wind_max = landscape_wind_maxima[third];
}

/* 0x129753: loads the landscape file named in file_name_buffer: its pictures
 * (0x1295a1), the picture itself, after clearing its first 32 lines, and the
 * numbers of the file "INF" beside it, or else "1,1,1,0,0,0": the three of
 * 0x1296fe, the colours' move unless the landscape has pictures of its own
 * (then the number is passed over), landscape_file_water and, less 3, landscape_file_track. Then
 * puts the worms and the objects on it. Sets landscape_failed if the picture cannot
 * be loaded. */
void landscape_load_file(void)
{
    int length;
    char *ext;
    char *p;
    int a, b, c;
    int i;

    landscape_file_backdrop = 0;
    landscape_load_backdrops();
    length = file_length_or_exit(file_name_buffer);
    file_load(file_name_buffer, landscape_file_data);
    if (!file_pcx_decode_landscape(landscape_file_data, landscape_pixels, pal_base, length)) {
        landscape_water_loaded = -1;
        landscape_backdrop_loaded = -1;
        landscape_failed = 1;
        landscape_from_file = 0;
        return;
    }
    for (i = 0; i < 32 * 960; i += 4)
        *(uint32_t *)(landscape_pixels + i) = 0x80808080;
    ext = &file_name_buffer[strlen(file_name_buffer) - 3];
    rt_sprintf(ext, landscape_ext_inf);
    rt_sprintf((char *)landscape_object_sheet, landscape_inf_defaults);
    file_load_raw(file_name_buffer, landscape_object_sheet, 128);
    p = (char *)landscape_object_sheet;
    a = strtol(p, &p, 10);
    p++;
    b = strtol(p, &p, 10);
    p++;
    c = strtol(p, &p, 10);
    p++;
    landscape_set_physics(a, b, c);
    if (landscape_file_backdrop != 0x8888) {
        landscape_file_backdrop = strtol(p, &p, 10);
        p++;
        if (landscape_file_backdrop > 5)
            landscape_file_backdrop = 0;
        if (landscape_file_backdrop < 0)
            landscape_file_backdrop = 0;
    } else {
        landscape_restore_colours();
        strtol(p, &p, 10);
        p++;
    }
    landscape_file_water = strtol(p, &p, 10);
    p++;
    if (landscape_file_water > 3)
        landscape_file_water = 0;
    if (landscape_file_water < 0)
        landscape_file_water = 0;
    landscape_file_track = strtol(p, &p, 10) + 3;
    p++;
    if (landscape_file_track < 3)
        landscape_file_track = 3;
    if (landscape_file_track > 13)
        landscape_file_track = 13;
    cd_tunes[18].track = landscape_file_track;
    cd_tunes[18].ticks = cd_track_lengths[landscape_file_track];
    landscape_find_surface();
    landscape_theme = -1;
    landscape_theme_loaded = -1;
    landscape_load_theme();
    landscape_clear_bottom();
    worm_cellmap_clear();
    landscape_failed = 0;
    landscape_place_worms();
    landscape_place_mines();
    landscape_from_file = 0;
    if (landscape_failed != 0 && saved_settings.same_landscape != 0)
        landscape_reuse_state = 0;
}

/* 0x1299c9: the third setting of 0x1296fe as the options have it, not held to
 * the table's entries. */
void landscape_set_wind(void)
{
    game.wind_max = landscape_wind_maxima[saved_settings.wind_strength];
}

/* 0x129a13: makes the landscape of the number `seed`, which chooses its theme
 * too, of 10 or, without saved_settings.level_compat, of 14; with landscape_forced_theme not below 0, only
 * that theme will do, and landscape_failed is set for another. Then, if the options
 * ask for it and a landscape has been loaded from a file (landscape_reuse_state, meaning
 * inferred), that one is kept: only its lines are noted again, and part of a
 * line of text is copied into two others. Else the surface, a texture, the
 * pictures of the theme and a bridge are drawn. In both cases the worms and
 * the objects are then put on it. The test of landscape_forced_theme's sign is made twice,
 * as in the original. */
void landscape_generate(uint32_t seed)
{
    int i; /* the theme as it was, then the copy's index */

    random_seed(seed);
    random_range(0, 1);
    random_range(0, 3);
    random_range(0, 3);
    i = landscape_theme;
    if (saved_settings.level_compat != 0)
        landscape_theme = random_range(0, 9);
    else
        landscape_theme = random_range(0, 13);
    if (landscape_forced_theme < 0 || (landscape_forced_theme >= 0 && landscape_forced_theme == landscape_theme)) {
        if (saved_settings.same_landscape == 0 || landscape_reuse_state == 0 || landscape_force_new != 0) {
            landscape_force_new = 0;
            landscape_reuse_state = 0;
            landscape_load_theme();
            landscape_clear();
            landscape_draw_outline();
            landscape_mark_runs();
            landscape_fill_texture(landscape_object_sheet);
            landscape_draw_edge(landscape_object_sheet + 128 * 320, 129);
            landscape_draw_edge_over(landscape_object_sheet + 128 * 320 + 32, 130);
            game.gravity = 61;
            switch (landscape_theme) {
            case 2:
                landscape_scatter_objects(48, 2, 7, 0);
                landscape_scatter_objects(128, 4, 3, 8);
                game.gravity = 40;
                break;
            case 0:
                landscape_scatter_objects(64, 3, 5, 12);
                landscape_scatter_objects(12, 4, 5, 18);
                break;
            case 1:
                landscape_scatter_objects(96, 4, 5, 24);
                landscape_scatter_objects(12, 5, 5, 30);
                break;
            case 3:
                landscape_scatter_objects(96, 4, 5, 36);
                landscape_scatter_objects(12, 5, 5, 42);
                break;
            case 4:
                landscape_scatter_objects(64, 3, 8, 48);
                landscape_scatter_objects(12, 4, 5, 57);
                break;
            case 5:
                landscape_scatter_objects(64, 3, 6, 63);
                landscape_scatter_objects(12, 4, 1, 70);
                break;
            case 6:
                landscape_scatter_objects(64, 3, 6, 72);
                landscape_scatter_objects(12, 4, 1, 79);
                break;
            case 7:
                landscape_scatter_objects(64, 3, 8, 81);
                landscape_scatter_objects(12, 4, 2, 90);
                break;
            case 8:
                landscape_scatter_objects(64, 3, 8, 93);
                landscape_scatter_objects(12, 4, 2, 102);
                break;
            case 9:
                landscape_scatter_objects(64, 3, 5, 105);
                landscape_scatter_objects(12, 4, 1, 111);
                game.gravity = 40;
                break;
            case 10:
                landscape_scatter_objects(64, 3, 6, 113);
                landscape_scatter_objects(48, 4, 3, 120);
                break;
            case 11:
                landscape_scatter_objects(64, 3, 6, 124);
                landscape_scatter_objects(12, 4, 3, 131);
                break;
            case 12:
                landscape_scatter_objects(64, 3, 6, 135);
                landscape_scatter_objects(48, 4, 3, 142);
                break;
            case 13:
                landscape_scatter_objects(64, 3, 6, 146);
                landscape_scatter_objects(12, 4, 3, 153);
                break;
            }
            landscape_add_bridge();
            landscape_clear_bottom();
        } else {
            landscape_reuse_state = 2;
            landscape_find_surface();
            landscape_theme = i;
            landscape_load_theme();
            for (i = 0; i < 14; i++)
                landscape_code_shown_line[26 + i] = landscape_code_prompt_line[26 + i] = landscape_code_saved_line[26 + i];
        }
        landscape_failed = 0;
        landscape_place_worms();
        landscape_place_mines();
        landscape_set_wind();
        if (landscape_failed != 0 && saved_settings.same_landscape != 0)
            landscape_reuse_state = 0;
    } else {
        landscape_failed = 1;
    }
}
