/* WRMS.EXE (Worms, Team17, 1995), code object, 0x1354cc-0x13974d: the
 * translation unit whose code begins at 0x135490, with the initial values of
 * automatic arrays of 0x136c28 and later routines (docs/units.md). A square
 * root, how near to a point the nearest of several things is, in squared
 * pixels, the random numbers, and, inferred, the computer player: pressing its
 * keys, judging targets, picking what to throw at whom, its shots, its walking
 * and the weapons that need no flight to be found, and its turn. -ox is the
 * unit before's: under -oax 0x1357f1 and 0x135887 differ in 4 bytes each, and
 * more of the later ones do. Many routines end in jumps into epilogues of
 * others, up to the one at 0x138449, in 0x1383eb. The tables of 0x138ecc's
 * switch, 30 words of values from 0x138e14 and 31 dwords from 0x138e50, lie
 * ahead of it. The unit ends at 0x13974d: the 34 bytes there are the initial
 * value of an automatic array of 0x13b326, which start the next object. The
 * code map lists neither 0x1356bd, 0x13575a, 0x135887, 0x135974, 0x13615e,
 * 0x1383c2 nor 0x13896e; bytematch.py has them in UNLISTED, and the 63 bytes
 * from 0x138e11 and the 34 from 0x13974d in DATA. */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>
#include <stdlib.h>

#include "asm.h"
#include "worms.h"

/* 0x1354cc: the whole square root of n, of -n below 0: bit by bit from bit 14
 * down, from 0x8000, each bit added or taken away by whether the square so far
 * is below n, until it is n. */
int ai_int_sqrt(int n)
{
    int root, square, bit;

    if (n == 0)
        return 0;
    if (n < 0)
        n = -n;
    bit = 14;
    root = 0x8000;
    square = 0x40000000;
    while (bit >= 0 && n != square) {
        if (n < square) {
            square -= root << (bit + 1);
            root -= 1 << bit;
        } else {
            square += root << (bit + 1);
            root += 1 << bit;
        }
        square += 1 << (bit * 2);
        bit--;
    }
    return root;
}

/* 0x13555c: calls 0x12a747 and clears input_mouse_left and input_mouse_right. */
void ai_release_keys(void)
{
    input_replay_release_keys();
    input_mouse_left = 0;
    input_mouse_right = 0;
}

/* 0x135572: to the nearest entry of mines from (x, y); 0x7fffffff if
 * there is none. */
int ai_nearest_mine_dist2(int x, int y)
{
    int i, dx, dy, d, nearest = 0x7fffffff;

    for (i = 0; i < 24; i++) {
        if (game_state.mines[i].x != 0) {
            dx = x - game_state.mines[i].x / 512;
            dy = y - game_state.mines[i].y / 512;
            d = dx * dx + dy * dy;
            if (d < nearest)
                nearest = d;
        }
    }
    return nearest;
}

/* 0x1355d6: as 0x135572, to the entries of crates. */
int ai_nearest_crate_dist2(int x, int y)
{
    int i, dx, dy, d, nearest = 0x7fffffff;

    for (i = 0; i < 5; i++) {
        if (game_state.crates[i].x != 0) {
            dx = x - game_state.crates[i].x / 512;
            dy = y - game_state.crates[i].y / 512;
            d = dx * dx + dy * dy;
            if (d < nearest)
                nearest = d;
        }
    }
    return nearest;
}

/* 0x135635: as 0x135572, to the worms whose bit is set in mask and whose x is
 * not 0. */
int ai_nearest_worm_dist2(int x, int y, int mask)
{
    int i, dx, dy, d, nearest = 0x7fffffff;

    i = 0;
    while (i < 16) {
        if ((mask & (1 << i)) && game_state.worms[i].x != 0) {
            dx = x - game_state.worms[i].x / 512;
            dy = y - game_state.worms[i].y / 512;
            d = dx * dx + dy * dy;
            if (d < nearest)
                nearest = d;
        }
        i++;
    }
    return nearest;
}

/* 0x1356bd: as 0x135635, to the worms of every team but ai_worm's, a team
 * being a worm's number over 4. No caller was found. */
int ai_nearest_enemy_dist2(int x, int y)
{
    int i, dx, dy, d, nearest = 0x7fffffff;

    for (i = 0; i < 16; i++) {
        if (i / 4 != ai_worm / 4 && game_state.worms[i].x != 0) {
            dx = x - game_state.worms[i].x / 512;
            dy = y - game_state.worms[i].y / 512;
            d = dx * dx + dy * dy;
            if (d < nearest)
                nearest = d;
        }
    }
    return nearest;
}

/* 0x13575a: as 0x1356bd, to the worms of ai_worm's own team. No caller was
 * found. */
int ai_nearest_ally_dist2(int x, int y)
{
    int i, dx, dy, d, nearest = 0x7fffffff;

    for (i = 0; i < 16; i++) {
        if (i / 4 == ai_worm / 4 && game_state.worms[i].x != 0) {
            dx = x - game_state.worms[i].x / 512;
            dy = y - game_state.worms[i].y / 512;
            d = dx * dx + dy * dy;
            if (d < nearest)
                nearest = d;
        }
    }
    return nearest;
}

/* 0x1357f1: energy of the first worm of a team but ai_worm's whose
 * squared distance from (x, y) is below range; 0 if none. */
int ai_enemy_energy_in_range(int x, int y, int range)
{
    int i, dx, dy, d;

    i = 0;
    for (; i < 16; i++) {
        if (i / 4 != ai_worm / 4 && game_state.worms[i].x != 0) {
            dx = x - game_state.worms[i].x / 512;
            dy = y - game_state.worms[i].y / 512;
            d = dx * dx + dy * dy;
            if (d < range)
                return game_state.worms[i].energy;
        }
    }
    return 0;
}

/* 0x135887: as 0x1357f1, of ai_worm's own team. No caller was found. */
int ai_ally_energy_in_range(int x, int y, int range)
{
    int i, dx, dy, d;

    i = 0;
    for (; i < 16; i++) {
        if (i / 4 == ai_worm / 4 && game_state.worms[i].x != 0) {
            dx = x - game_state.worms[i].x / 512;
            dy = y - game_state.worms[i].y / 512;
            d = dx * dx + dy * dy;
            if (d < range)
                return game_state.worms[i].energy;
        }
    }
    return 0;
}

/* 0x13591b: the nearest from (x, y) of 0x135635's worms for mask, 0x135572's
 * entries, the landscape's left and right edges at 0 and 960 and the line
 * 382. */
int ai_nearest_hazard_dist2(int x, int y, int mask)
{
    int d, dx, dy, nearest = 0x7fffffff;

    d = ai_nearest_worm_dist2(x, y, mask);
    if (d < nearest)
        nearest = d;
    d = ai_nearest_mine_dist2(x, y);
    if (d < nearest)
        nearest = d;
    if (x * x < nearest)
        nearest = x * x;
    dx = 960 - x;
    dx *= dx;
    if (dx < nearest)
        nearest = dx;
    dy = 382 - y;
    dy *= dy;
    if (dy < nearest)
        nearest = dy;
    return nearest;
}

/* 0x135974: seeds 0x135992's numbers from the two halves of seed. No caller
 * was found. */
void ai_rng_seed(unsigned seed)
{
    ai_rng_state = seed & 0xffff;
    ai_rng_increment = (seed >> 16) & 0xffff;
}

/* 0x135992: a number from low to high: the next of ai_rng_state, from 0 to
 * 0xffff, scaled to the range. */
int ai_rng_range(int low, int high)
{
    ai_rng_state = (ai_rng_state * 0x6255 + 0x3619 + ai_rng_increment) & 0xffff;
    return low + ((high - low + 1) * ai_rng_state >> 16);
}

/* 0x1359c6: a step of aiming and firing by the keys (inferred): unless hold is
 * set, presses left or right until the worm faces facing, then up or down
 * until the aim is angle, then space until the power gets to power. 1 once it
 * has, or at once with the space for weapons 6 and 0x27. */
int ai_key_aim_and_fire(int angle, int facing, int power, int hold)
{
    if (!hold) {
        if (ai_weapon == 6 || ai_weapon == 0x27)
            power = 17;
        if (power < 17)
            power = 17;
        if (power > 150)
            power = 149;
        if (game_state.worms[ai_worm].facing != facing) {
            if (facing < 0)
                input_keys[0x4b] = 1;
            else
                input_keys[0x4d] = 1;
            ai_turn_wait = 3;
        }
        ai_turn_wait &= 3;
        if (ai_turn_wait == 0) {
            if (angle == game_state.aim_angle) {
                if (power <= game_state.shot_power)
                    return 1;
                input_keys[0x39] = 1;
                if (ai_weapon == 6 || ai_weapon == 0x27)
                    return 1;
            } else {
                if (angle > game_state.aim_angle)
                    input_keys[0x48] = 1;
                if (angle < game_state.aim_angle)
                    input_keys[0x50] = 1;
            }
        }
        if (ai_turn_wait != 0)
            ai_turn_wait--;
    }
    return 0;
}

/* 0x135aa3: a step of choosing weapon by the keys (inferred): 1 once the
 * current worm holds it, for weapons 4 and 0x24 with fuse and bounce set as
 * asked. Else, every 16th call, presses the function key of the weapon's row
 * and, for 4 and 0x24, a number key for the fuse and - or = for the bounce.
 * Nothing below 50 in ai_tick_count. */
int ai_key_select_weapon(int weapon, int fuse, int bounce)
{
    int rem;

    if (ai_tick_count >= 50) {
        rem = fuse % 50;
        fuse -= rem;
        if (rem > 25)
            fuse += 50;
        if (fuse < 50)
            fuse = 50;
        if (fuse > 250)
            fuse = 250;
        if ((fuse == game_state.fuse_ticks && bounce == game_state.bounce)
            || (weapon != 0x24 && weapon != 4)) {
            if (weapon == game_state.worms[ai_worm].weapon
                || (weapon == 0x24
                    && game_state.worms[ai_worm].weapon == 0x36)
                || (weapon == 0x27
                    && game_state.worms[ai_worm].weapon == 0x2f)
                || (weapon == 0x33
                    && game_state.worms[ai_worm].weapon == 0x3e)) {
                ai_choose_calls = 0;
                return 1;
            }
        }
        ai_choose_calls++;
        if ((ai_choose_calls & 0xf) == 0) {
            switch (weapon) {
            case 0:
            case 0x2b:
                input_keys[0x3b] = 1;
                break;
            case 4:
            case 0x24:
                input_keys[0x3c] = 1;
                break;
            case 6:
            case 0x27:
                input_keys[0x3d] = 1;
                break;
            case 0x19:
            case 0x22:
                input_keys[0x3e] = 1;
                break;
            case 0xb:
            case 0x33:
                input_keys[0x3f] = 1;
                break;
            case 0x16:
            case 0x26:
                input_keys[0x40] = 1;
                break;
            case 0x10:
            case 0x14:
                input_keys[0x41] = 1;
                break;
            case 0x3d:
                input_keys[0x43] = 1;
                break;
            }
            if (weapon == 4 || weapon == 0x24) {
                if (fuse != game_state.fuse_ticks) {
                    switch (fuse) {
                    case 50:
                        input_keys[2] = 1;
                        break;
                    case 100:
                        input_keys[3] = 1;
                        break;
                    case 150:
                        input_keys[4] = 1;
                        break;
                    case 200:
                        input_keys[5] = 1;
                        break;
                    case 250:
                        input_keys[6] = 1;
                        break;
                    }
                }
                if (bounce != game_state.bounce) {
                    if (bounce)
                        input_keys[0xc] = 1;
                    else
                        input_keys[0xd] = 1;
                }
            }
        }
    }
    return 0;
}

/* 0x135ce5: whether the 16 pixels of each row from y up, around x taken down
 * to a multiple of 4, are all 128 as far as row 1, so that the walk up gets
 * to row 0; 0 within 8 of the landscape's sides. */
int ai_open_sky_above(int x, int y)
{
    uint32_t *row;

    x &= ~3;
    if (x < 8)
        return 0;
    if (x > 952)
        return 0;
    row = (uint32_t *)(landscape_pixels + x + y * 960);
    while (row[-1] == 0x80808080 && row[0] == 0x80808080
           && row[-2] == 0x80808080 && row[1] == 0x80808080 && y > 0) {
        y--;
        row -= 240;
    }
    if (y != 0)
        return 0;
    return 1;
}

/* 0x135d42: the number of rows from y up, as far as row 1, whose 8 pixels
 * around x taken down to a multiple of 4 are all 128. The count is never set to
 * 0, here as in the original: it starts as whatever EBX holds, which at the one
 * caller, 0x137efb, is the score it is working out. */
int ai_count_clear_rows_above(int x, int y)
{
    int n;
    uint32_t *row;

    x &= ~3;
    if (x < 8)
        return 0;
    if (x > 952)
        return 0;
    row = (uint32_t *)(landscape_pixels + x + y * 960);
    while (row[-1] == 0x80808080 && row[0] == 0x80808080 && y > 0) {
        y--;
        n++;
        row -= 240;
    }
    return n;
}

/* 0x135d8e: whether worm is of another team than ai_worm's, and every worm
 * of ai_worm's team whose x is not 0 is range or more from it, in squared
 * pixels. */
int ai_worm_clear_of_allies(int worm, int range)
{
    int i, dx, dy, x, y, team;

    if (worm / 4 == ai_worm / 4)
        return 0;
    x = game_state.worms[worm].x;
    y = game_state.worms[worm].y;
    team = ai_worm / 4;
    i = 0;
    for (; i < 16; i++) {
        if (i / 4 == team && game_state.worms[i].x != 0) {
            dx = (x - game_state.worms[i].x) / 512;
            dy = (y - game_state.worms[i].y) / 512;
            if (dx * dx + dy * dy < range)
                return 0;
        }
    }
    return 1;
}

/* 0x135e51: what a blast at worm, of squared radius range, is worth
 * (inferred); 0 for a worm of ai_worm's team. Of the worms in range, those
 * of other teams add 2 to the low byte, 3 below 50 of energy and 4 below
 * 25, and 1 each to the second byte; those of ai_worm's team take as much
 * from the top byte, which starts at 16. Each entry of mines and crate in
 * range adds 1 to the low byte, and 1 more within a quarter of range. The
 * third byte is how near the current worm is, 0 to 3. */
int ai_score_blast_at_worm(int worm, int range)
{
    int i, y, x;
    int dx, dy, d, cx, cy, c;
    int team, hits, own, enemies, close;

    if (worm / 4 == ai_worm / 4)
        return 0;
    x = game_state.worms[worm].x;
    y = game_state.worms[worm].y;
    team = ai_worm / 4;
    own = 16;
    enemies = 0;
    hits = 0;
    for (i = 0; i < 16; i++) {
        if (game_state.worms[i].x != 0) {
            dx = (x - game_state.worms[i].x) / 512;
            dy = (y - game_state.worms[i].y) / 512;
            if (dx * dx + dy * dy < range) {
                if (i / 4 == team) {
                    own -= 2;
                    if (game_state.worms[i].energy < 25)
                        own--;
                    if (game_state.worms[i].energy < 50)
                        own--;
                } else {
                    hits += 2;
                    if (game_state.worms[i].energy < 25)
                        hits++;
                    if (game_state.worms[i].energy < 50)
                        hits++;
                    enemies++;
                }
            }
        }
    }
    for (i = 0; i < 24; i++) {
        if (game_state.mines[i].x != 0) {
            dx = (x - game_state.mines[i].x) / 512;
            dy = (y - game_state.mines[i].y) / 512;
            d = dx * dx + dy * dy;
            if (d < range)
                hits++;
            if (d < range / 4)
                hits++;
        }
    }
    i = 0;
    while (i < 5) {
        if (game_state.crates[i].x != 0) {
            dx = (x - game_state.crates[i].x) / 512;
            dy = (y - game_state.crates[i].y) / 512;
            d = dx * dx + dy * dy;
            if (d < range)
                hits++;
            if (d < range / 4)
                hits++;
        }
        i++;
    }
    cx = (x - game_state.worms[ai_worm].x) / 512;
    cy = (y - game_state.worms[ai_worm].y) / 512;
    c = cx * cx + cy * cy;
    close = 0;
    if (c < 0x10000)
        close = 1;
    if (c < 0x4000)
        close++;
    if (c < 0x1900)
        close++;
    return (own << 24) | (close << 16) | (enemies << 8) | hits;
}

/* 0x1360c6: whether a worm of ai_worm's team whose x is not 0 is below
 * range from (x, y), in squared pixels. */
int ai_ally_within_range(int x, int y, int range)
{
    int i, team, dx, dy;

    team = ai_worm / 4;
    i = 0;
    for (; i < 16; i++) {
        if (game_state.worms[i].x != 0 && i / 4 == team) {
            dx = (x - game_state.worms[i].x) / 512;
            dy = (y - game_state.worms[i].y) / 512;
            if (dx * dx + dy * dy < range)
                return 1;
        }
    }
    return 0;
}

/* 0x13615e: whether ai_worm's worm is below range from (x, y), in squared
 * pixels. No caller was found. */
int ai_self_within_range(int x, int y, int range)
{
    int dx, dy;

    dx = (x - game_state.worms[ai_worm].x) / 512;
    dy = (y - game_state.worms[ai_worm].y) / 512;
    return dx * dx + dy * dy < range;
}

/* 0x1361b5: of the worms below range from (x, y), in squared pixels, each
 * counting for how far below it is: whether those of ai_worm's team count
 * for no more than the others. */
int ai_blast_spares_allies(int x, int y, int range)
{
    int i, dx, dy, d, team, others, own;

    team = ai_worm / 4;
    own = 0;
    others = 0;
    for (i = 0; i < 16; i++) {
        if (game_state.worms[i].x != 0) {
            dx = (x - game_state.worms[i].x) / 512;
            dy = (y - game_state.worms[i].y) / 512;
            d = dx * dx + dy * dy;
            if (d < range) {
                if (i / 4 == team)
                    own += range - d;
                else
                    others += range - d;
            }
        }
    }
    return own <= others;
}

/* 0x136269: fills ai_worm_values with 0x135e51's values within 40 pixels of each
 * worm, 0 for one whose x is 0. */
void ai_score_all_targets(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        if (game_state.worms[i].x != 0)
            ai_worm_values[i] = ai_score_blast_at_worm(i, 1600);
        else
            ai_worm_values[i] = 0;
    }
}

/* 0x1362ab: moves (x, y), in 1/512 pixel, by (dx, dy) a tick, each tick
 * adding ai_shot_accel_x and ai_shot_accel_y to those, until it is 2 pixels or more from
 * (ai_shot_x, ai_shot_y); the number of ticks. */
int ai_fly_clear_of_start(int *x, int *y, int *dx, int *dy)
{
    int ticks, d, px, py;

    ticks = 0;
    d = 0;
    while (d < 4) {
        *x += *dx;
        *y += *dy;
        *dx += ai_shot_accel_x;
        *dy += ai_shot_accel_y;
        px = (*x - ai_shot_x) / 512;
        py = (*y - ai_shot_y) / 512;
        d = px * px + py * py;
        ticks++;
    }
    return ticks;
}

/* 0x13631d: unless ai_skill is 0, moves the point (x, y), in 1/512 pixel, up
 * to 32 times ai_skill pixels to one side, within 4 to 956, then up while it
 * is solid, then down to a solid one, as far as row 399. */
void ai_spoil_aim_point(int *x, int *y)
{
    int px, py;

    if (ai_skill == 0)
        return;
    px = *x / 512;
    py = *y / 512;
    if (ai_rng_range(0, 1))
        px -= ai_rng_range(0, ai_skill * 32);
    else
        px += ai_rng_range(0, ai_skill * 32);
    if (px < 4)
        px = 4;
    if (px > 956)
        px = 956;
    while (SOLID(px, py) && py > 0)
        py--;
    while (!(SOLID(px, py)) && py < 399)
        py++;
    *x = px * 512;
    *y = py * 512;
}

/* 0x1364ac: unless ai_skill is 0, spoils the fuse of a shot with weapon 4 or
 * 0x24: towards 150 by up to 25 (ai_skill 1) or 50 (2), then up to the next
 * multiple of as much if it is not one. */
void ai_spoil_fuse(void)
{
    int rem;

    if (ai_skill && (ai_weapon == 4 || ai_weapon == 0x24) && ai_shot_time) {
        if (ai_skill == 1) {
            if (ai_shot_fuse > 150)
                ai_shot_fuse -= ai_rng_range(0, 25);
            else
                ai_shot_fuse += ai_rng_range(0, 25);
            rem = ai_shot_fuse % 25;
            if (rem) {
                ai_shot_fuse -= rem;
                ai_shot_fuse += 25;
            }
        }
        if (ai_skill == 2) {
            if (ai_shot_fuse > 150)
                ai_shot_fuse -= ai_rng_range(0, 50);
            else
                ai_shot_fuse += ai_rng_range(0, 50);
            rem = ai_shot_fuse % 50;
            if (rem) {
                ai_shot_fuse -= rem;
                ai_shot_fuse += 50;
            }
        }
    }
}

/* 0x1365b1: looks for a shot with weapon 0, 4 or 0x24 (4 becomes 0x24 and back
 * by what the team has of them) from (ai_shot_x, ai_shot_y) at each worm of
 * another team: for each time of 10 to 250 in tens, the throw that would be at
 * the target then, flown over the landscape with 0x12b02a, weapon 0 with the
 * wind. The one that comes nearest is kept, or of two as near the one at the
 * target of more value. Returns its time, 0 for none. energy is read unset if
 * no shot is kept, here as in the original. Differs in registers, stack slots
 * (the original has time at [esp] and margin at [esp+0x2c]), the order some
 * operands are loaded in and the layout of the flight loop; it ends in a jump
 * to the epilogue at 0x138449, in a later routine. */
int ai_find_ballistic_shot(int weapon)
{
    int time, i, team, tx, ty, vx, vy, power, margin, energy;
    int x, y, dx, dy, ix, iy, old_x, old_y, ticks, hit, d, ex, ey;
    int out0, out1;

    ai_weapon = weapon;
    ai_shot_miss = 0x7fffffff;
    ai_shot_time = 0;
    ai_shot_value = 0;
    if (weapon == 4 && game_state.stock[ai_worm / 4 * 22 + 2] == 0)
        ai_weapon = 0x24;
    if (ai_weapon == 0x24
        && game_state.stock[ai_worm / 4 * 22 + 3] == 0)
        return 0;
    if (ai_weapon == 0
        && game_state.stock[ai_worm / 4 * 22] == 0)
        return 0;
    if (ai_weapon == 0) {
        ai_shot_accel_x = (game_state.wind * 10 / 16 << 9) / 75;
        margin = 16;
    } else {
        ai_shot_accel_x = 0;
        margin = 8;
    }
    ai_shot_accel_y = game_state.gravity;
    game_state.cell_mask = (1 << ai_worm) ^ 0xffff;
    for (time = 10; time <= 250; time += 10) {
        if (ai_weapon == 0
            || (time >= 40 && (time % 50 <= 10 || time % 50 >= 40))) {
            for (i = 0; i < 16; i++) {
                if (i / 4 != ai_worm / 4
                    && game_state.worms[i].x != 0) {
                    tx = game_state.worms[i].x;
                    ty = game_state.worms[i].y;
                    ai_spoil_aim_point(&tx, &ty);
                    ex = (tx - ai_shot_x) / 512;
                    if (ex * ex < 0x900) {
                        if (tx < ai_shot_x)
                            tx += 0x200;
                        else
                            tx -= 0x200;
                    }
                    if (tx < 0x2000)
                        tx += 0x200;
                    if (tx > 0x76000)
                        tx -= 0x200;
                    vx = ((tx - ai_shot_x) * 2 - ai_shot_accel_x * time * time)
                         / (time * 2);
                    vy = ((ty - ai_shot_y) * 2 - ai_shot_accel_y * time * time)
                         / (time * 2);
                    power = (ai_int_sqrt(vx * vx + vy * vy) << 3) / 349 + 15;
                    if (power > 17 && power < 142) {
                        dx = vx;
                        dy = vy;
                        hit = 0;
                        x = ai_shot_x;
                        y = ai_shot_y;
                        game_state.cell_mask ^= 1 << i;
                        old_x = x;
                        old_y = y;
                        ticks = ai_fly_clear_of_start(&x, &y, &dx, &dy);
                        while (ticks < time && !hit) {
                            old_x = x;
                            old_y = y;
                            x += dx;
                            y += dy;
                            dx += ai_shot_accel_x;
                            dy += ai_shot_accel_y;
                            ix = x / 512;
                            iy = y / 512;
                            if (iy > margin)
                                hit = landscape_trace_line(&ix, &iy, old_x / 512,
                                                 old_y / 512, &out1, &out0);
                            if (x < 0x800 || x > 0x77800 || dy >= 0x4000)
                                hit = 2;
                            ticks++;
                        }
                        game_state.cell_mask ^= 1 << i;
                        if (hit) {
                            x = old_x;
                            y = old_y;
                        }
                        ex = (tx - x) / 512;
                        ey = (ty - y) / 512;
                        d = ex * ex + ey * ey;
                        if (hit < 2
                            && (d < 0x400 || ai_blast_spares_allies(x, y, 0x1000))) {
                            if (d < ai_shot_miss
                                || (d <= ai_shot_miss + 0x40
                                    && ai_shot_value < ai_worm_values[i])) {
                                if (ai_weapon == 0
                                    || (ticks >= 40
                                        && (ticks % 50 <= 10
                                            || ticks % 50 >= 40))) {
                                    ai_shot_target = i;
                                    ai_shot_value = ai_worm_values[i];
                                    ai_shot_miss = d;
                                    ai_shot_speed_x = vx;
                                    ai_shot_speed_y = vy;
                                    if (hit)
                                        ai_shot_fuse = ticks;
                                    else
                                        ai_shot_fuse = time;
                                    ai_shot_found = 1;
                                    if (vx < 0)
                                        ai_shot_side = -1;
                                    else
                                        ai_shot_side = 1;
                                    ai_shot_time = time;
                                    energy = game_state.worms[i].energy;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    game_state.cell_mask = 0xffff;
    if (((ai_shot_miss < 0x1000 && ai_shot_miss >= 0x100)
         || (energy > 50 && ai_shot_miss < 0x1000))
        && game_state.stock[ai_worm / 4 * 22 + 3] != 0
        && ai_weapon == 4 && ai_worm_clear_of_allies(ai_shot_target, 0x4000))
        ai_weapon = 0x24;
    ai_spoil_fuse();
    return ai_shot_time;
}

/* 0x136c28: looks for a shot with weapon 6, a straight line at each worm of
 * another team from (ai_shot_x, ai_shot_y) to 2 pixels above it, flown over
 * the landscape with 0x12b02a. A target must be further than 32 pixels and
 * nearer than 128 times 5, 3 or 1 by ai_skill, with no worm of ai_worm's
 * team within 24 pixels of where the shot ends, and within the limits of
 * ai_shot_energy_limits and ai_shot_miss_limits; ai_limits_lifted, or a team with none of weapons 0, 4
 * and 0x24, lifts the limits, ai_limits_lifted the distances too. The one that ends
 * nearest is kept. Returns its flight in ticks, 0 for none, or at ai_skill 2
 * without ai_limits_lifted half the time at random. time and end_time are not set
 * when both parts of the velocity are 0, here as in the original. */
int ai_find_straight_shot(void)
{
    skill3_t limit_energy = ai_shot_energy_limits;
    skill3_t limit_miss = ai_shot_miss_limits;
    int i, tx, ty, dx, dy, out1, out0, vy, time, end_time, ix, iy, hit;
    int ex, ey, d, max_energy, max_miss, half, none, vx, length;

    ai_shot_miss = 0x7fffffff;
    ai_shot_time = 0;
    ai_shot_value = 0;
    ai_weapon = 6;
    if (game_state.stock[ai_worm / 4 * 22 + 4] == 0
        && game_state.stock[ai_worm / 4 * 22 + 5] == 0)
        return 0;
    ai_shot_accel_x = 0;
    ai_shot_accel_y = 0;
    none = game_state.stock[ai_worm / 4 * 22] == 0
           && game_state.stock[ai_worm / 4 * 22 + 2] == 0
           && game_state.stock[ai_worm / 4 * 22 + 3] == 0;
    if (ai_limits_lifted != 0 || none) {
        max_energy = 1000;
        max_miss = 0x100000;
    } else {
        max_energy = limit_energy.value[ai_skill];
        max_miss = limit_miss.value[ai_skill];
    }
    game_state.cell_mask = (1 << ai_worm) ^ 0xffff;
    half = max_energy / 2;
    i = 0;
    while (i < 16) {
        if (i / 4 != ai_worm / 4
            && game_state.worms[i].x != 0) {
            tx = game_state.worms[i].x;
            ty = game_state.worms[i].y - 0x400;
            ai_spoil_aim_point(&tx, &ty);
            dx = (tx - ai_shot_x) / 512;
            dy = (ty - ai_shot_y) / 512;
            length = ai_int_sqrt(dx * dx + dy * dy);
            if ((length > 32 && length < (5 - ai_skill * 2) << 7)
                || ai_limits_lifted != 0) {
                vx = dx * 12000 / length;
                vy = dy * 12000 / length;
                if (vx != 0)
                    time = (dx << 9) / vx;
                else if (vy != 0)
                    time = (dy << 9) / vy;
                if (time == 0)
                    time = 50;
                game_state.cell_mask ^= 1 << i;
                ix = tx / 512;
                iy = ty / 512;
                hit = landscape_trace_line(&ix, &iy, ai_shot_x / 512,
                                 ai_shot_y / 512, &out1, &out0);
                game_state.cell_mask ^= 1 << i;
                ex = tx / 512 - out1;
                ey = ty / 512 - out0;
                if (vx != 0)
                    end_time = ((out1 << 9) - ai_shot_x) / vx;
                else if (vy != 0)
                    end_time = ((out0 << 9) - ai_shot_y) / vy;
                d = ex * ex + ey * ey;
                if (d < max_miss
                    && game_state.worms[i].energy <= max_energy
                    && !ai_ally_within_range(out1 << 9, out0 << 9, 0x240)) {
                    if (d < ai_shot_miss
                        || (d == ai_shot_miss
                            && ai_worm_values[i] > ai_shot_value)) {
                        ai_shot_miss = d;
                        ai_shot_value = ai_worm_values[i];
                        ai_shot_speed_x = vx;
                        ai_shot_speed_y = vy;
                        if (hit)
                            ai_shot_fuse = end_time;
                        else
                            ai_shot_fuse = time;
                        ai_shot_found = 1;
                        if (vx < 0)
                            ai_shot_side = -1;
                        else
                            ai_shot_side = 1;
                        ai_shot_time = time;
                        if (game_state.worms[i].energy < half)
                            ai_target_strong = 0;
                        else
                            ai_target_strong = 1;
                    }
                }
            }
        }
        i++;
    }
    game_state.cell_mask = 0xffff;
    if (ai_skill == 2 && ai_limits_lifted == 0 && ai_rng_range(0, 1))
        ai_shot_time = 0;
    return ai_shot_time;
}

/* 0x1370f4: a step of firing the shot in ai_weapon and the rest by the keys:
 * 0x135aa3 until the weapon is chosen, then ai_aim_delay calls of nothing, then
 * 0x1359c6; 1 once that is done. */
int ai_key_fire_shot(void)
{
    if (ai_key_select_weapon(ai_weapon, ai_shot_fuse, ai_shot_found)) {
        if (ai_aim_delay != 0) {
            ai_aim_delay--;
            return 0;
        }
        if (ai_key_aim_and_fire(ai_shot_aim, ai_shot_side, ai_shot_power, 0))
            return 1;
    }
    return 0;
}

/* 0x137155: looks for a shot with weapon 0 and keeps it. */
void ai_plan_wind_shot(void)
{
    ai_weapon = 0;
    ai_w0_time = ai_find_ballistic_shot(0);
    ai_w0_speed_x = ai_shot_speed_x;
    ai_w0_speed_y = ai_shot_speed_y;
    ai_w0_accel_x = ai_shot_accel_x;
    ai_w0_accel_y = ai_shot_accel_y;
    ai_w0_value = ai_shot_value;
    ai_w0_fuse = ai_shot_fuse;
    ai_w0_miss = ai_shot_miss;
    ai_w0_side = ai_shot_side;
}

/* 0x1371bc: looks for a shot with weapon 4 and keeps it. */
void ai_plan_fused_shot(void)
{
    ai_weapon = 4;
    ai_w4_time = ai_find_ballistic_shot(4);
    ai_w4_speed_x = ai_shot_speed_x;
    ai_w4_speed_y = ai_shot_speed_y;
    ai_w4_accel_x = ai_shot_accel_x;
    ai_w4_accel_y = ai_shot_accel_y;
    ai_w4_found = ai_shot_found;
    ai_w4_value = ai_shot_value;
    ai_w4_fuse = ai_shot_fuse;
    ai_w4_miss = ai_shot_miss;
    ai_w4_side = ai_shot_side;
    ai_w4_is_w36 = ai_weapon == 0x24;
}

/* 0x137248: looks for a shot with weapon 6 and keeps it, 0x136c28's time its
 * result; forced goes to ai_limits_lifted. If there is one, makes it weapon 0x27 if
 * the team has none of weapon 6 left, or at random if it has both and the
 * target has less than half the limit; never 0x27 if forced. */
int ai_plan_straight_shot(int forced)
{
    ai_limits_lifted = forced;
    ai_weapon = 6;
    ai_w6_time = ai_find_straight_shot();
    if (ai_w6_time != 0) {
        ai_w6_speed_x = ai_shot_speed_x;
        ai_w6_speed_y = ai_shot_speed_y;
        ai_w6_accel_x = ai_shot_accel_x;
        ai_w6_accel_y = ai_shot_accel_y;
        ai_w6_found = ai_shot_found;
        ai_w6_value = ai_shot_value;
        ai_w6_fuse = ai_shot_fuse;
        ai_w6_miss = ai_shot_miss;
        ai_w6_side = ai_shot_side;
        ai_w6_is_w39 = game_state.stock[ai_worm / 4 * 22 + 4] == 0;
        if (game_state.stock[ai_worm / 4 * 22 + 4] != 0
            && game_state.stock[ai_worm / 4 * 22 + 5] != 0) {
            if (ai_target_strong != 0)
                ai_w6_is_w39 = 0;
            else
                ai_w6_is_w39 = ai_rng_range(0, 1);
        }
        if (ai_w6_is_w39 != 0)
            ai_weapon = 0x27;
        else
            ai_weapon = 6;
        if (ai_limits_lifted != 0)
            ai_weapon = 6;
    }
    return ai_w6_time;
}

/* 0x13738c: if there is a shot, the power and the aim that give its velocity:
 * the aim from the table at math_arcsines by the sine, or 64 straight down and
 * -64 straight up. */
void ai_shot_to_power_aim(void)
{
    int length, up, entry;

    if (ai_shot_time > 0) {
        length = ai_int_sqrt(ai_shot_speed_x * ai_shot_speed_x
                            + ai_shot_speed_y * ai_shot_speed_y);
        ai_shot_power = (length << 3) / 349 + 15;
        up = -ai_shot_speed_y;
        if (ai_shot_speed_x != 0) {
            entry = (up << 11) / length + 0x800;
            ai_shot_aim = (math_arcsines[entry] << 6) / 1024;
        }
        else if (up < 0)
            ai_shot_aim = -64;
        else
            ai_shot_aim = 64;
    }
}

/* 0x137437: puts back the better of the kept shots with weapon 0 and with 4 or
 * 0x24: the smaller miss, or if the misses are equal or both 0x40 or less,
 * the target of more value, at random if as much. Returns its time. */
int ai_pick_better_shot(void)
{
    int weapon;

    ai_shot_time = 0;
    if (ai_w0_miss == ai_w4_miss
        || (ai_w0_miss <= 0x40 && ai_w4_miss <= 0x40)) {
        if (ai_w0_value > ai_w4_value)
            weapon = 0;
        else
            weapon = 4;
        if (ai_w0_value == ai_w4_value) {
            if (ai_rng_range(0, 1))
                weapon = 0;
            else
                weapon = 4;
        }
    } else {
        if (ai_w0_miss < ai_w4_miss)
            weapon = 0;
        else
            weapon = 4;
    }
    switch (weapon) {
    case 0:
        ai_shot_speed_x = ai_w0_speed_x;
        ai_shot_speed_y = ai_w0_speed_y;
        ai_shot_accel_x = ai_w0_accel_x;
        ai_shot_accel_y = ai_w0_accel_y;
        ai_shot_fuse = ai_w0_fuse;
        ai_shot_time = ai_w0_time;
        ai_shot_miss = ai_w0_miss;
        ai_weapon = 0;
        ai_shot_side = ai_w0_side;
        break;
    case 4:
        if (ai_w4_is_w36 != 0)
            ai_weapon = 0x24;
        else
            ai_weapon = 4;
        ai_shot_speed_x = ai_w4_speed_x;
        ai_shot_speed_y = ai_w4_speed_y;
        ai_shot_accel_x = ai_w4_accel_x;
        ai_shot_accel_y = ai_w4_accel_y;
        ai_shot_fuse = ai_w4_fuse;
        ai_shot_found = ai_w4_found;
        ai_shot_time = ai_w4_time;
        ai_shot_miss = ai_w4_miss;
        ai_shot_side = ai_w4_side;
        break;
    }
    return ai_shot_time;
}

/* 0x137585: whether the team has any of weapons 0x19, 0x22 or 0xb, or of
 * weapon 0x33 with its entry 19 at 0 (inferred: 0x137600 tries the same
 * four). */
int ai_has_close_weapon(void)
{
    if (game_state.stock[ai_worm / 4 * 22 + 6] != 0)
        return 1;
    if (game_state.stock[ai_worm / 4 * 22 + 7] != 0)
        return 1;
    if (game_state.stock[ai_worm / 4 * 22 + 19] == 0
        && game_state.stock[ai_worm / 4 * 22 + 9] != 0)
        return 1;
    if (game_state.stock[ai_worm / 4 * 22 + 8] != 0)
        return 1;
    return 0;
}

/* 0x137600: whether ai_target_energy is below the limit of one of 0x137585's
 * weapons that the team has: 20, 30, 50 and 70 more than 40 times
 * ai_skill. */
int ai_close_weapon_fits(void)
{
    int limit = ai_skill * 40;

    if (game_state.stock[ai_worm / 4 * 22 + 6] != 0
        && limit + 20 > ai_target_energy)
        return 1;
    if (game_state.stock[ai_worm / 4 * 22 + 7] != 0
        && limit + 30 > ai_target_energy)
        return 1;
    if (game_state.stock[ai_worm / 4 * 22 + 19] == 0
        && game_state.stock[ai_worm / 4 * 22 + 9] != 0
        && limit + 50 > ai_target_energy)
        return 1;
    if (game_state.stock[ai_worm / 4 * 22 + 8] != 0
        && limit + 70 > ai_target_energy)
        return 1;
    return 0;
}

/* 0x13770f: a step of using the first of 0x137600's weapons that qualifies:
 * once 0x135aa3 has chosen it, presses space and returns 1. */
int ai_key_use_close_weapon(void)
{
    int limit = ai_skill * 40;

    if (game_state.stock[ai_worm / 4 * 22 + 6] != 0
        && limit + 20 > ai_target_energy) {
        if (ai_key_select_weapon(0x19, 50, 1)) {
            input_keys[0x39] = 1;
            return 1;
        }
        return 0;
    }
    if (game_state.stock[ai_worm / 4 * 22 + 7] != 0
        && limit + 30 > ai_target_energy) {
        if (ai_key_select_weapon(0x22, 50, 1)) {
            input_keys[0x39] = 1;
            return 1;
        }
        return 0;
    }
    if (game_state.stock[ai_worm / 4 * 22 + 19] == 0
        && game_state.stock[ai_worm / 4 * 22 + 9] != 0
        && limit + 50 > ai_target_energy) {
        if (ai_key_select_weapon(0x33, 50, 1)) {
            input_keys[0x39] = 1;
            return 1;
        }
        return 0;
    }
    if (game_state.stock[ai_worm / 4 * 22 + 8] != 0
        && limit + 70 > ai_target_energy) {
        if (ai_key_select_weapon(0xb, 50, 1)) {
            input_keys[0x39] = 1;
            return 1;
        }
        return 0;
    }
    return 0;
}

/* 0x1378bf: if the team has one of 0x137585's weapons, walks the ground in
 * thought from ai_worm's worm towards dir, over up to 3/4 of turn_ticks
 * pixels: it stops within 32 pixels of an entry of mines, at a drop or
 * climb of more than 32, under something solid, or where 0x1116ed's slope is
 * too steep. The first worm of another team it comes within 8 pixels of turns
 * it round, to aim at where it did so, up to 8 times ai_skill pixels on the
 * new way. 1 if the walk ends further than 64 less 16 times ai_skill pixels
 * from that aim and 0x137600 holds. */
int ai_plan_walk_to_enemy(int dir)
{
    int y, count, state, old_y, top_y, energy, slope, d, x;

    if (!ai_has_close_weapon())
        return 0;
    x = game_state.worms[ai_worm].x / 512;
    y = game_state.worms[ai_worm].y / 512;
    count = game_state.turn_ticks * 3 / 4;
    ai_step_last_x = x;
    ai_walk_target_x = x;
    ai_step_stuck_count = 8;
    ai_step_rest_count = 8;
    ai_target_energy = -1;
    game_state.cell_mask = (1 << ai_worm) ^ 0xffff;
    state = 1;
    while (state != 0 && x > 0 && x < 960 && y < 378
           && ai_nearest_mine_dist2(x, y - 8) > 0x400 && count > 0) {
        if (state == 1) {
            energy = ai_enemy_energy_in_range(x, y, 0x40);
            if (energy != 0) {
                ai_walk_target_x = x;
                dir = -dir;
                ai_target_energy = energy;
                ai_walk_target_x += ai_rng_range(0, ai_skill * 8) * dir;
                state = 2;
            }
        }
        x += dir;
        old_y = y;
        while (!(SOLID(x, y)) && y < 400)
            y++;
        if (y - old_y > 32)
            state = 0;
        top_y = y;
        while (SOLID(x, y) && y > 0)
            y--;
        if (top_y - y > 32)
            state = 0;
        if (SOLID(x, y - 8))
            state = 0;
        slope = worm_ground_slope(x, y, &ai_slope_x, &ai_slope_y, dir);
        if (slope <= -0x20000 || slope > 0x20000)
            state = 0;
        count--;
    }
    game_state.cell_mask = 0xffff;
    if (ai_target_energy >= 0) {
        ai_walk_end_x = x;
        d = ai_walk_target_x - x;
        if (d < 0)
            d = -d;
        if (d > 64 - ai_skill * 16 && ai_close_weapon_fits())
            return 1;
    }
    return 0;
}

/* 0x137c20: a step of walking ai_worm's worm to target by the keys,
 * rightwards if dir is above 0: presses the key while short of it, and counts
 * ai_step_stuck_count down while the worm does not get further, to 0 at the target.
 * Once it is 0, returns 1 after the worm has rested, speed_x, speed_y,
 * walk_step and jump_phase all 0, for ai_step_rest_count's count, and sets both counts
 * to 8 again. */
int ai_key_walk_to(int target, int dir)
{
    int x;

    if (ai_step_stuck_count <= 0) {
        if (game_state.worms[ai_worm].jump_phase == 0
            && game_state.worms[ai_worm].speed_x == 0
            && game_state.worms[ai_worm].speed_y == 0
            && game_state.worms[ai_worm].walk_step == 0) {
            if (ai_step_rest_count-- <= 0) {
                ai_step_stuck_count = 8;
                ai_step_rest_count = 8;
                return 1;
            }
        } else {
            ai_step_rest_count = 8;
            return 0;
        }
    } else {
        x = game_state.worms[ai_worm].x / 512;
        if (dir > 0) {
            if (x <= ai_step_last_x)
                ai_step_stuck_count--;
            else
                ai_step_stuck_count = 8;
            if (x < target)
                input_keys[0x4d] = 1;
            else
                ai_step_stuck_count = 0;
        } else {
            if (x >= ai_step_last_x)
                ai_step_stuck_count--;
            else
                ai_step_stuck_count = 8;
            if (x > target)
                input_keys[0x4b] = 1;
            else
                ai_step_stuck_count = 0;
        }
        ai_step_last_x = x;
    }
    return 0;
}

/* SOLID with the mask on the left of &, which 0x137d29's registers show for
 * the tests 8 and 16 above the walker. */
#define SOLID_MASK_FIRST(x, y)                                            \
    ((y) > 0 && (uint32_t)(x) < 960 &&                                    \
     ((landscape_pixels[(y) * 960 + (x)] != 128) |                              \
      (game_state.cell_mask & landscape_cells[(y) / 2][(x) / 2])))

/* 0x137d29: walks the ground in thought from ai_worm's worm towards dir,
 * as 0x1378bf does, with a jump where the ground 16 pixels ahead is too steep
 * to walk up. Of the places walked to before the first jump the one of most
 * 0x13591b is kept, with 0x10000000 more if 0x135ce5 holds above it and
 * 0x1000000 more if 0x135d42 is above 32 (its count starts as the score:
 * see 0x135d42); the best starts at 0 near a crate. With ai_walk_drawing set it
 * walks from where it last did, up to 1024 pixels, keeps nothing and plots
 * the way on the screen, 0xff short of ai_walk_best_x and 0xfe from it on. On
 * landing it takes off each part of the position, which is in 1/512 pixel,
 * the pixel's number over 512, here as in the original. t is the height
 * before the fall and then the plot's column, u the slope and then the plot's
 * row. */
void ai_plan_safe_walk(int dir)
{
    int x, y, py, vy, vx, jumping, px, count, state, t, top_y, score, u, colour;

    x = game_state.worms[ai_worm].x;
    y = game_state.worms[ai_worm].y;
    if (ai_walk_drawing == 0 && dir < 0) {
        ai_walk_last_x = x / 512;
        ai_walk_best_x = x / 512;
        ai_walk_best_score = 0;
        ai_walk_stand_count = 8;
        ai_walk_rest_count = 8;
    }
    count = game_state.turn_ticks * 3 / 4;
    if (ai_walk_drawing != 0) {
        count = 1024;
        x = ai_walk_from_x;
        y = ai_walk_from_y;
    } else {
        ai_walk_from_x = x;
        ai_walk_from_y = y;
    }
    px = x;
    x /= 512;
    py = y;
    y /= 512;
    px -= x << 9;
    py -= y << 9;
    game_state.cell_mask = (1 << ai_worm) ^ 0xffff;
    jumping = 0;
    state = 1;
    while (state != 0 && x > 0 && x < 960 && y < 378
           && ai_nearest_mine_dist2(x, y - 8) > 0x400 && count > 0) {
        if (jumping == 0) {
            if (ai_walk_drawing == 0) {
                if (ai_nearest_crate_dist2(x, y) < 0x40)
                    ai_walk_best_score = 0;
                score = ai_nearest_hazard_dist2(x, y, game_state.cell_mask);
                if (ai_open_sky_above(x, y - 8))
                    score += 0x10000000;
                if (ai_count_clear_rows_above(x, y - 8) > 32)
                    score += 0x1000000;
                if (score > ai_walk_best_score) {
                    ai_walk_best_x = x;
                    ai_walk_best_y = y;
                    ai_walk_best_score = score;
                    ai_walk_side = dir;
                }
            }
            x += dir;
            t = y;
            while (!(SOLID(x, y)) && y < 400)
                y++;
            if (y - t > 32)
                state = 0;
            top_y = y;
            while (SOLID(x, y) && y > 0)
                y--;
            if (top_y - y > 32)
                state = 0;
            if (SOLID_MASK_FIRST(x, y - 8))
                state = 0;
            if (state != 0
                && worm_ground_slope(x + (dir << 4), y, &ai_slope_x, &ai_slope_y,
                              dir) <= -0x20000) {
                px += x << 9;
                py += y << 9;
                vx = dir * 486;
                vy = -1023;
                jumping = 1;
            }
        } else {
            py += vy;
            vy += game_state.gravity;
            px += vx;
            x = px / 512;
            y = py / 512;
            if (SOLID(x, y + 1)) {
                px -= x / 512;
                py -= y / 512;
                jumping = 0;
            }
            if (vy > 0x600 || SOLID_MASK_FIRST(x, y - 16)
                || SOLID(x, y))
                state = 0;
        }
        if (jumping == 0) {
            u = worm_ground_slope(x, y, &ai_slope_x, &ai_slope_y, dir);
            if (u <= -0x20000 || u > 0x100000)
                state = 0;
        }
        count--;
        if (ai_walk_drawing != 0) {
            t = x - game_state.view_qx / 4;
            u = y - game_state.view_qy / 4;
            colour = 0xff;
            if (dir < 0 && x <= ai_walk_best_x)
                colour = 0xfe;
            if (dir > 0 && x >= ai_walk_best_x)
                colour = 0xfe;
            if (t >= 0 && t < 320 && u >= 0 && u < 168)
                gfx_screen_buffer[u * 320 + t] = colour;
        }
    }
    game_state.cell_mask = 0xffff;
}

/* 0x1383c2: draws 0x137d29's walk both ways. No caller was found. */
void ai_draw_safe_walk(void)
{
    ai_walk_drawing = 1;
    ai_plan_safe_walk(-1);
    ai_plan_safe_walk(1);
    ai_walk_drawing = 0;
}

/* 0x1383eb: a step of walking ai_worm's worm by the keys to the place
 * 0x137d29 kept: presses right or left, and the key of scan code 0x1c (to
 * jump, inferred) when still over 32 pixels short and the ground 16 pixels
 * ahead is too steep. ai_walk_stand_count counts down while the worm stands on solid
 * ground and gets no further, to 0 at the place. Once it is 0, returns 1
 * after the worm has rested for ai_walk_rest_count's count, as 0x137c20 does, but
 * sets neither count again. It holds the unit's epilogue. */
int ai_key_safe_walk(void)
{
    int x, y;

    if (ai_walk_stand_count <= 0) {
        if (game_state.worms[ai_worm].jump_phase == 0
            && game_state.worms[ai_worm].speed_x == 0
            && game_state.worms[ai_worm].speed_y == 0
            && game_state.worms[ai_worm].walk_step == 0) {
            if (ai_walk_rest_count-- <= 0)
                return 1;
            return 0;
        } else {
            ai_walk_rest_count = 8;
            return 0;
        }
    } else {
        x = game_state.worms[ai_worm].x / 512;
        y = game_state.worms[ai_worm].y / 512;
        if (game_state.worms[ai_worm].jump_phase != 0) {
            if (ai_walk_side > 0) {
                if (game_state.worms[ai_worm].speed_x < 0)
                    ai_walk_stand_count = 0;
            } else {
                if (game_state.worms[ai_worm].speed_x > 0)
                    ai_walk_stand_count = 0;
            }
            ai_walk_last_x = x;
            return 0;
        } else if (ai_walk_side > 0) {
            if (x <= ai_walk_last_x) {
                if (SOLID(x, y + 1))
                    ai_walk_stand_count--;
            } else {
                ai_walk_stand_count = 8;
            }
            if (x < ai_walk_best_x) {
                input_keys[0x4d] = 1;
                if (ai_walk_best_x - x > 32
                    && worm_ground_slope(x + 16, y, &ai_slope_x, &ai_slope_y, 1)
                       <= -0x20000)
                    input_keys[0x1c] = 1;
            } else {
                ai_walk_stand_count = 0;
            }
        } else {
            if (x >= ai_walk_last_x) {
                if (SOLID(x, y + 1))
                    ai_walk_stand_count--;
            } else {
                ai_walk_stand_count = 8;
            }
            if (x > ai_walk_best_x) {
                input_keys[0x4b] = 1;
                if (x - ai_walk_best_x > 32
                    && worm_ground_slope(x - 16, y, &ai_slope_x, &ai_slope_y, -1)
                       <= -0x20000)
                    input_keys[0x1c] = 1;
            } else {
                ai_walk_stand_count = 0;
            }
        }
        ai_walk_last_x = x;
    }
    return 0;
}

/* 0x13865e: once weapon 0x26's delay is over, if the team has one: of other
 * teams' worms with nothing above them (0x135ce5, 8 pixels up) and no worm of
 * the team within the skill's range (0x1360c6), the one whose ai_worm_values value,
 * its low half, is highest. At 0x200 or more, sets up a drop onto its aim, in
 * 1/512 pixel: from 0x5000 above the landscape's top, 0x100 a tick sideways,
 * from half the fall's ticks times 0x100 to the right of the aim, or from the
 * left if the point 0x6000 left of that start is not below 0x3c000.
 * (ai_aim_x, ai_aim_y) become, in pixels, the point 0x6000 from the start
 * towards the aim and the aim's y. Returns 1. It ends in a jump to the
 * epilogue at 0x138449. */
int ai_plan_air_drop(void)
{
    skill3_t range = ai_drop_ranges;
    int i, x, y, value, half;
    int best = 0, target = -1;

    if (opt_airstrike_delay * match_team_count > game_state.turns_played
        || game_state.stock[ai_worm / 4 * 22 + 10] == 0)
        return 0;
    i = 0;
    for (; i < 16; i++) {
        if (game_state.worms[i].x != 0
            && i / 4 != ai_worm / 4) {
            x = game_state.worms[i].x / 512;
            y = game_state.worms[i].y / 512;
            if (ai_open_sky_above(x, y - 8)
                && !ai_ally_within_range(x << 9, y << 9, range.value[ai_skill])) {
                value = ai_worm_values[i] & 0xffff;
                if (value > best) {
                    best = value;
                    target = i;
                }
            }
        }
    }
    if (best >= 0x200) {
        ai_weapon = 0x26;
        ai_aim_x = game_state.worms[target].x;
        ai_aim_y = game_state.worms[target].y;
        ai_spoil_aim_point(&ai_aim_x, &ai_aim_y);
        ai_shot_accel_y = game_state.gravity;
        ai_fire_wait = 50;
        ai_shot_speed_y = 1;
        ai_shot_y = -0x5000;
        ai_shot_time = (ai_int_sqrt((ai_aim_y + 0x5000) * (ai_shot_accel_y * 2) + 1)
                      - ai_shot_speed_y) / ai_shot_accel_y;
        ai_shot_fuse = ai_shot_time;
        half = (ai_shot_time << 9) / 2;
        ai_shot_accel_x = 0;
        x = ai_aim_x + half - 0x6000;
        if (x < 0x3c000) {
            ai_aim_x = x;
            ai_shot_x = x + 0x6000;
            ai_shot_speed_x = -0x100;
        } else {
            value = ai_aim_x;
            value -= half;
            ai_aim_x = value + 0x6000;
            ai_shot_x = value;
            ai_shot_speed_x = 0x100;
        }
        ai_aim_x /= 512;
        ai_aim_y /= 512;
        return 1;
    }
    return 0;
}

/* 0x1388df: whether any of the 8 pixels on the diagonal from (x - 2, y - 2)
 * down and to the right is solid. The two starts are leas and the zero of
 * `hit` an xor (asm.h). */
int ai_diagonal_solid(int x, int y)
{
    int px, py, i, hit;

    x = asm_lea_sub2(x);
    y = asm_lea_sub2_edi(y);
    hit = asm_zero_eax();
    for (i = 0; i < 8 && !hit; i++) {
        py = y + i;
        px = x + i;
        hit = SOLID(px, py);
    }
    return hit;
}

/* 0x13896e: whether none of the 4 pixels at pixels is 128. No caller was
 * found. */
int ai_four_pixels_filled(const uint8_t *pixels)
{
    return pixels[0] != 128 && pixels[1] != 128 && pixels[2] != 128
           && pixels[3] != 128;
}

/* 0x1389af: once weapon 0x16's delay is over, if the team has one (inferred:
 * a weapon that is set down, from the weapon's number and the absence of any
 * aim): not, for divisor 1, if no other worm is nearer than half of apart.
 * Looks every 4 pixels from 64 to 896 for the place 32 above the first of the
 * rows 48 to 365 where none of the 4 pixels from x has bit 0x80 (the row is at
 * least 16), with those 4 pixels all 128 and 0x1388df false, and keeps the one
 * furthest from any worm among those clear of mines. If that one is
 * further than apart over divisor, makes (its x - 2, its y - 2), in pixels,
 * the aim and returns 1. Both distances are squared. best_x and best_y are set
 * whenever best is above 0. */
int ai_find_safe_spot(int divisor)
{
    skill3_t apart = ai_place_apart_limits;
    skill3_t clear = ai_place_clear_limits;
    int x, y, d, best_x, best_y;
    int best;
    uint8_t *q;

    if (opt_teleport_delay * match_team_count > game_state.turns_played)
        return 0;
    if (game_state.stock[ai_worm / 4 * 22 + 11] == 0)
        return 0;
    if (ai_nearest_worm_dist2(game_state.worms[ai_worm].x / 512,
                   game_state.worms[ai_worm].y / 512,
                   (1 << ai_worm) ^ 0xffff)
            >= apart.value[ai_skill] / 2
        && divisor == 1)
        return 0;
    best = 0;
    x = 64;
    for (; x < 896; x += 4) {
        y = 48;
        q = landscape_pixels + x + 48 * 960;
        while ((*(uint32_t *)q & 0x80808080)
               && y < 366) {
            y++;
            q += 960;
        }
        if (y < 366) {
            y -= 32;
            if (y < 16)
                y = 16;
            q = landscape_pixels + x + y * 960;
            if (*(uint32_t *)q == 0x80808080
                && !ai_diagonal_solid(x - 2, y - 2)) {
                d = ai_nearest_worm_dist2(x, y, 0xffff);
                if (d > best) {
                    if (ai_nearest_mine_dist2(x, y) > clear.value[ai_skill]) {
                        best_y = y;
                        best = d;
                        best_x = x + 2;
                    }
                }
            }
        }
    }
    if (best > apart.value[ai_skill] / divisor) {
        ai_weapon = 0x16;
        ai_aim_x = (best_x - 4) << 9;
        ai_aim_y = (best_y - 2) << 9;
        ai_fire_wait = 50;
        ai_aim_x /= 512;
        ai_aim_y /= 512;
        return 1;
    }
    return 0;
}

/* 0x138bee: once weapon 0x2b's delay is over, if the team has one and nothing
 * is above its worm (0x135ce5, 5 pixels up): of other teams' worms with
 * nothing above them, 16 pixels up, the one of most ai_worm_values, the later of
 * equals. If there is one, makes it the aim, spoilt by 0x13631d, and returns
 * 1. Its three early ends are the code at 0x138657, in the end of
 * 0x1383eb. */
int ai_plan_open_sky_target(void)
{
    int i;
    int best = 0, target = -1;

    if (opt_homing_delay * match_team_count > game_state.turns_played
        || game_state.stock[ai_worm / 4 * 22 + 1] == 0)
        return 0;
    if (!ai_open_sky_above(game_state.worms[ai_worm].x / 512,
                    game_state.worms[ai_worm].y / 512 - 5))
        return 0;
    i = 0;
    while (i < 16) {
        if (game_state.worms[i].x != 0
            && i / 4 != ai_worm / 4) {
            if (ai_open_sky_above(game_state.worms[i].x / 512,
                           game_state.worms[i].y / 512 - 16)
                && ai_worm_values[i] >= best) {
                target = i;
                best = ai_worm_values[i];
            }
        }
        i++;
    }
    if (target >= 0) {
        ai_weapon = 0x2b;
        ai_aim_x = game_state.worms[target].x;
        ai_aim_y = game_state.worms[target].y;
        ai_spoil_aim_point(&ai_aim_x, &ai_aim_y);
        ai_aim_x /= 512;
        ai_aim_y /= 512;
        ai_fire_wait = 50;
        return 1;
    }
    return 0;
}

/* 0x138d93: once 0x135aa3 has chosen weapon ai_weapon, with a fuse of 50 and
 * bounce 1: puts 4 times the aim in pointer_qx and pointer_qy, copies
 * input_mouse_prev_x to input_mouse_x and input_mouse_prev_y to input_mouse_y, and counts
 * ai_fire_wait down with input_mouse_left 0; once the count is 0, sets input_mouse_left and
 * returns 1. */
int ai_key_fire_at_pointer(void)
{
    if (!ai_key_select_weapon(ai_weapon, 50, 1))
        return 0;
    game_state.pointer_qx = ai_aim_x << 2;
    game_state.pointer_qy = ai_aim_y << 2;
    input_mouse_x = input_mouse_prev_x;
    input_mouse_y = input_mouse_prev_y;
    if (ai_fire_wait) {
        input_mouse_left = 0;
        ai_fire_wait--;
        return 0;
    }
    input_mouse_left = 1;
    return 1;
}

/* 0x138ecc: a tick of the computer's turn, by its state ai_state; each step
 * moves it on once it is done, and 0 does nothing. From 1, 0x1378bf plans a
 * walk leftwards (1), then rightwards (2); where it gives 1, states 900 to 910
 * leftwards or 950 to 960 rightwards walk to ai_walk_target_x, ask 0x13770f, walk on
 * to ai_walk_end_x and end at 0; one who ends more than 2 pixels off ai_walk_target_x,
 * or whom neither walk suits, goes to 5. 5 and 7 plan 0x137d29's walk each way
 * and 8 walks it (0x1383eb). Then 0x1389af (9) and 0x13865e (10), whose aim
 * 110 fires (0x138d93). Then 0x137248 (11), which looks for a shot with weapon
 * 6 and may make it 0x27: 100 fires 0x27; 200 fires weapon 6, after which 205
 * to 230 walk off as 5 to 8 do and 240 looks again, firing a shot found as
 * weapon 6 (100) and else setting the velocity to 0 and -0x2ee0 for 400 to
 * fire with 0x1359c6. Without a shot, 90 and 91 look for shots with weapons 0
 * and 4; where both miss by more than 0x400 (92), 0x138bee (700 and 710 fire
 * it) or 0x1389af with divisor 2 (110) may be used; else 0x137437 picks one
 * for 100, or 800 and then 500, at which it stays, choose weapon 0x3d and
 * press space. Differs only in the jump table's first entry, which goes to
 * 0x138449 in 0x1383eb: the table is aligned from the object's start, so with
 * 0x1365b1 10 bytes too long ours is 2 bytes off. The judge refuses an entry
 * outside the function and leaves the reference to the table of words
 * unchecked; compared apart, the 30 words and the other 30 entries are the
 * original's. */
void ai_turn_step(void)
{
    switch (ai_state) {
    case 1:
        if (ai_plan_walk_to_enemy(-1))
            ai_state = 900;
        else
            ai_state = 2;
        break;
    case 2:
        if (ai_plan_walk_to_enemy(1))
            ai_state = 950;
        else
            ai_state = 5;
        break;
    case 5:
        ai_plan_safe_walk(-1);
        ai_state = 7;
        break;
    case 7:
        ai_plan_safe_walk(1);
        ai_state = 8;
        break;
    case 8:
        if (ai_key_safe_walk()) {
            ai_aim_delay = 8;
            ai_shot_x = game_state.worms[ai_worm].x - 0x200;
            ai_shot_y = game_state.worms[ai_worm].y - 0xc00;
            ai_state = 9;
        }
        break;
    case 9:
        if (ai_find_safe_spot(1)) {
            ai_aim_delay = 8;
            ai_shot_x = game_state.worms[ai_worm].x - 0x200;
            ai_shot_y = game_state.worms[ai_worm].y - 0xc00;
            ai_state = 110;
        } else {
            ai_state = 10;
        }
        break;
    case 10:
        if (ai_plan_air_drop())
            ai_state = 110;
        else
            ai_state = 11;
        break;
    case 11:
        if (ai_plan_straight_shot(0)) {
            ai_shot_to_power_aim();
            if (ai_weapon != 6)
                ai_state = 100;
            else
                ai_state = 200;
        } else {
            ai_state = 90;
        }
        break;
    case 90:
        ai_plan_wind_shot();
        ai_state = 91;
        break;
    case 91:
        ai_plan_fused_shot();
        ai_state = 92;
        break;
    case 92:
        if (ai_w4_miss > 0x400 && ai_w0_miss > 0x400) {
            if (ai_plan_open_sky_target()) {
                ai_aim_delay = 8;
                ai_shot_x = game_state.worms[ai_worm].x
                             - 0x200;
                ai_shot_y = game_state.worms[ai_worm].y
                             - 0xc00;
                ai_state = 700;
                break;
            }
            if (ai_find_safe_spot(2)) {
                ai_aim_delay = 8;
                ai_shot_x = game_state.worms[ai_worm].x
                             - 0x200;
                ai_shot_y = game_state.worms[ai_worm].y
                             - 0xc00;
                ai_state = 110;
                break;
            }
        }
        if (ai_pick_better_shot()) {
            ai_shot_to_power_aim();
            ai_state = 100;
        } else {
            ai_state = 800;
        }
        break;
    case 100:
        if (ai_key_fire_shot())
            ai_state = 0;
        break;
    case 110:
        if (ai_key_fire_at_pointer())
            ai_state = 0;
        break;
    case 200:
        if (ai_key_fire_shot())
            ai_state = 205;
        break;
    case 205:
        if (game_state.settle_ticks == 0 && game_state.turn_actions_left != 0)
            ai_state = 210;
        break;
    case 210:
        ai_plan_safe_walk(-1);
        ai_state = 220;
        break;
    case 220:
        ai_plan_safe_walk(1);
        ai_state = 230;
        break;
    case 230:
        if (ai_key_safe_walk()) {
            ai_aim_delay = 8;
            ai_shot_x = game_state.worms[ai_worm].x - 0x200;
            ai_shot_y = game_state.worms[ai_worm].y - 0xc00;
            ai_state = 240;
        }
        break;
    case 240:
        if (ai_plan_straight_shot(1)) {
            ai_shot_to_power_aim();
            ai_weapon = 6;
            ai_state = 100;
        } else {
            ai_shot_speed_x = 0;
            ai_shot_speed_y = -0x2ee0;
            ai_state = 400;
        }
        break;
    case 400:
        if (ai_key_aim_and_fire(64, 1, 150, 0))
            ai_state = 0;
        break;
    case 500:
        if (ai_key_select_weapon(0x3d, 50, 1))
            input_keys[0x39] = 1;
        break;
    case 700:
        if (ai_key_fire_at_pointer())
            ai_state = 710;
        break;
    case 710:
        if (ai_key_aim_and_fire(64, 1, 150, 0))
            ai_state = 0;
        break;
    case 800:
        ai_state = 500;
        break;
    case 900:
        if (ai_key_walk_to(ai_walk_target_x, -1))
            ai_state = 905;
        break;
    case 905:
        if (abs(game_state.worms[ai_worm].x / 512
                - ai_walk_target_x) > 2)
            ai_state = 5;
        else if (ai_key_use_close_weapon())
            ai_state = 910;
        break;
    case 910:
        if (ai_key_walk_to(ai_walk_end_x, 1))
            ai_state = 0;
        break;
    case 950:
        if (ai_key_walk_to(ai_walk_target_x, 1))
            ai_state = 955;
        break;
    case 955:
        if (abs(game_state.worms[ai_worm].x / 512
                - ai_walk_target_x) > 2)
            ai_state = 5;
        else if (ai_key_use_close_weapon())
            ai_state = 960;
        break;
    case 960:
        if (ai_key_walk_to(ai_walk_end_x, -1))
            ai_state = 0;
        break;
    }
}

/* 0x1394ad: sets up entry i of timed_shots from the shot the computer found:
 * where it starts, its velocity, moved on by 0x1362ab, and in kind_or_fuse the
 * ticks left of its ai_shot_fuse. */
void ai_seed_timed_shot(int i)
{
    game_state.timed_shots[i].x = ai_shot_x;
    game_state.timed_shots[i].y = ai_shot_y;
    game_state.timed_shots[i].speed_x = ai_shot_speed_x;
    game_state.timed_shots[i].speed_y = ai_shot_speed_y;
    game_state.timed_shots[i].kind_or_fuse =
        ai_shot_fuse - ai_fly_clear_of_start(&game_state.timed_shots[i].x,
                                &game_state.timed_shots[i].y,
                                &game_state.timed_shots[i].speed_x,
                                &game_state.timed_shots[i].speed_y);
}

/* 0x13950f: as 0x1394ad, for entry i of shots, but leaves its ticks in
 * ai_flight_left. */
void ai_seed_shot(int i)
{
    game_state.shots[i].x = ai_shot_x;
    game_state.shots[i].y = ai_shot_y;
    game_state.shots[i].speed_x = ai_shot_speed_x;
    game_state.shots[i].speed_y = ai_shot_speed_y;
    ai_fly_clear_of_start(&game_state.shots[i].x,
               &game_state.shots[i].y,
               &game_state.shots[i].speed_x,
               &game_state.shots[i].speed_y);
    ai_flight_left = ai_shot_fuse;
}

/* 0x13956d: while the computer plays at skill 0 with weapon 0, counts
 * ai_flight_left down; once it is below 0, gives (*x, *y) as the pixel hit,
 * (*hit_x, *hit_y), and returns 1. */
int ai_shot_timer_expired(int *x, int *y, int *hit_x, int *hit_y)
{
    if (ai_playing != 0 && ai_weapon == 0 && ai_skill == 0
        && --ai_flight_left < 0) {
        *hit_x = *x;
        *hit_y = *y;
        return 1;
    }
    return 0;
}

/* 0x1395ad: 0x13950f's four stores alone. */
void ai_seed_shot_no_advance(int i)
{
    game_state.shots[i].x = ai_shot_x;
    game_state.shots[i].y = ai_shot_y;
    game_state.shots[i].speed_x = ai_shot_speed_x;
    game_state.shots[i].speed_y = ai_shot_speed_y;
}

/* 0x1395eb: counts the ticks of the computer's turn in ai_turn_ticks and returns
 * 1 below 3000. From then on, chooses weapon 0x3d and then presses space, and
 * returns 0. */
int ai_turn_tick_limit(void)
{
    ai_turn_ticks++;
    if (ai_turn_ticks < 3000)
        return 1;
    if (ai_key_select_weapon(0x3d, 50, 1))
        input_keys[0x39] = 1;
    return 0;
}

/* 0x13962e: whether match_side_controls of the current worm's team is below 3
 * (inferred: the computer plays that team, at that skill). */
int ai_team_is_computer(void)
{
    return match_side_controls[game_state.current_worm / 4] < 3;
}

/* 0x139653: the computer player's tick, while the game is not held (replay_playing,
 * menu_overlay_open, controls_locked) and turn_actions_left is not 0. Ends its turn
 * when the current worm is no longer the one it plays. While it plays, steps
 * 0x138ecc until 0x1395eb gives 0; else, for a team 0x13962e holds for, starts
 * a turn: takes the skill and the worm, fills ai_worm_values and starts at state 1.
 * Each tick of a turn first lets go of what the computer holds down
 * (0x13555c). */
void ai_tick(void)
{
    if (replay_playing == 0 && menu_overlay_open == 0 && game_state.controls_locked == 0
        && game_state.turn_actions_left != 0) {
        if (ai_playing != 0 && game_state.current_worm != ai_worm) {
            ai_release_keys();
            ai_playing = 0;
        }
        if (ai_playing != 0) {
            ai_tick_count++;
            ai_release_keys();
            if (ai_turn_tick_limit())
                ai_turn_step();
        } else if (match_side_controls[game_state.current_worm / 4] < 3) {
            ai_release_keys();
            ai_playing = 1;
            ai_skill = match_side_controls[game_state.current_worm / 4];
            ai_worm = game_state.current_worm;
            ai_shot_time = 0;
            ai_score_all_targets();
            ai_state = 1;
            ai_turn_ticks = 0;
            ai_tick_count = 0;
        }
    }
}
