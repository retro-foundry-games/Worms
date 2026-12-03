/* WRMS.EXE (Worms, Team17, 1995), code object, 0x1183b9-0x1203b1. Part of the
 * translation unit whose epilogue is in 0x118413 (docs/units.md), as far as
 * its last tie, 0x1202d9's jump to it. Another object than view.c's,
 * which may reach as far as 0x118413 (docs/units.md). */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>
#include <stdlib.h>

#include "worms.h"

/* "REINFORCEMENT ARRIVED!" and the line a turn starts with. */
extern char dat_1641f0[];
/* "TEAM 0 HAS GIVEN UP!", whose byte 17 is the team's digit. */
extern char dat_164c0b[];

/* Per weapon: where in its line the stock is written. */
extern int32_t dat_16e08c[];
/* The two texts for a weapon's bounce, 12 bytes each of which are copied. */
extern char dat_164bf1[], dat_164bfe[];

extern void sub_1339da(void);
extern void sub_13295e(void);
extern void sub_131c49(int arg);
void sub_11a5a8(void);
void sub_11a768(void);
void sub_11a88a(void);
void sub_11e77f(int worm);
void sub_11eae5(int x, int y);
void sub_11eb40(int worm, int n);
int sub_11ef72(int worm, int n);
int sub_11f2dd(int worm, int n);
void sub_11f4d7(int x, int y);
void sub_11f6a8(int worm);

extern int32_t dat_16f6d4;

extern void sub_134a2f(void);
/* One step of a flight from (old_x, old_y) towards (*x, *y), inferred: both
 * move *x and *y and return whether something was hit. */

/* 0x1183b9: 0x118357 for a position x in 1/512 pixel. The original computes the
 * view's column first. */
int sub_1183b9(int x)
{
    int column, result;

    column = dat_33706a.view_qx / 4;
    result = x / 512 - column;
    if (result < 0)
        result = 0;
    if (result > 320)
        result = 320;
    return (320 - result) * 255 / 320;
}

/* 0x118413: announces each team whose worms have no energy left, once. */
void sub_118413(void)
{
    int team, i, energy;

    for (team = 0; team < dat_16dcd3; team++) {
        energy = 0;
        i = 0;
        for (; i < 4; i++)
            energy += dat_33706a.worms[team * 4 + i].energy;
        if (energy == 0 && dat_33706a.team_out_announced[team] == 0) {
            dat_33706a.team_out_announced[team] = 1;
            sub_11a30c(dat_1641c7, team * 4, 50);
            dat_33706a.settle_ticks = 50;
        }
    }
}

/* 0x11849f: takes a worm out of the game, with a sound if it left the 960
 * pixels of width or fell below row 382. The jbe makes a negative x count as
 * outside. */
void sub_11849f(int worm)
{
    dat_33706a.worm_killed = 1;
    if ((uint32_t)dat_33706a.worms[worm].x > 960 * 512) {
        sub_13b472(42, sub_118357(worm), 255, worm);
        dat_33706a.worm_left_landscape = 1;
    } else if (dat_33706a.worms[worm].y > 382 * 512) {
        if (dat_3354d0 == 2)
            sub_13b472(65, sub_118357(worm), 255, worm);
        else if (dat_3354d0 == 3)
            sub_13b472(64, sub_118357(worm), 255, worm);
        else
            sub_13b472(14, sub_118357(worm), 255, worm);
        dat_33706a.worm_left_landscape = 1;
    }
    if ((worm & 3) == 0)
        dat_33706a.first_worm_out = 1;
    dat_16f6a0[worm / 4] = 1;
    dat_33706a.worms[worm].walk_step = 0;
    dat_33706a.worms[worm].speed_x = 0;
    dat_33706a.worms[worm].speed_y = 0;
    dat_33706a.worms[worm].x = 0;
    dat_33706a.worms[worm].energy = 0;
    dat_33706a.worms[worm].pending_damage = 0;
    dat_33706a.worms[worm].damage_display = 0;
    dat_33706a.worms[worm].thrown = 0;
    dat_33706a.shot_power = 16;
    if (worm == dat_33706a.current_worm) {
        if (--dat_33706a.turn_actions_left < 0)
            dat_33706a.turn_actions_left = 0;
    }
    dat_33706a.worms[worm].weapon = 4;
    dat_33706a.worms[worm].animation = 0;
    dat_33706a.worms[worm].anim_frame = 0;
    dat_33706a.kamikaze_flying = 0;
    dat_33706a.settle_ticks = 50;
    sub_11a30c(dat_16419e, worm, 50);
}

/* 0x11862a: aims the view at the current worm. */
void sub_11862a(void)
{
    dat_33706a.view_target_qx =
        dat_33706a.worms[dat_33706a.current_worm].x / 512 * 4 - 640;
    dat_33706a.view_target_qy =
        dat_33706a.worms[dat_33706a.current_worm].y / 512 * 4 - 448;
    if (dat_33706a.view_target_qx < 0)
        dat_33706a.view_target_qx = 0;
    if (dat_33706a.view_target_qy < 0)
        dat_33706a.view_target_qy = 0;
    if (dat_33706a.view_target_qx > 0xa00)
        dat_33706a.view_target_qx = 0xa00;
    dat_33706a.worms[dat_33706a.current_worm].last_facing = 0;
    dat_33706a.arrow_y =
        dat_33706a.worms[dat_33706a.current_worm].y - 0x4000;
    dat_33706a.arrow_speed_y = 1;
    dat_33706a.arrow_wait = 1;
    if (dat_33706a.pan_phase != 0)
        dat_33706a.turn_ticks_left = dat_33706a.turn_ticks;
}

/* 0x11870d: sets the state up for a turn (inferred), keeping the weapon
 * chosen. */
void sub_11870d(void)
{
    int weapon;

    weapon = dat_33706a.stock_index;
    dat_33706a.retreat_ticks = 0;
    dat_33706a.acted_this_turn = 0;
    dat_172208 = 0;
    dat_33706a.burst_ticks = 0;
    dat_172228 = 0;
    dat_33706a.fall_damage_done = 0;
    dat_16f6d0 = 0;
    sub_114817();
    sub_112a5e();
    dat_33706a.stock_index = weapon;
    dat_16f6cc = 0;
    dat_33706a.teleport_out_ticks = 0;
    dat_33706a.teleport_in_ticks = 0;
    dat_17220c = 0;
    dat_172250 = 0;
    dat_33706a.released_from_line = 0;
    sub_13295e();
    dat_33706a.worm_killed = 0;
    dat_33706a.farewell_ticks = 0;
    dat_33706a.drill_piece_phase = 0;
    dat_33706a.fire_punch_rising = 0;
    dat_33706a.damage_dealt = 0;
    dat_33706a.airstrike_started = 0;
    dat_33706a.current_worm_blasted = 0;
    dat_33706a.self_move_weapon_used = 0;
    dat_33706a.unlock_wait = 50;
    dat_33706a.shotgun_shots = 0;
    dat_33706a.shotgun_paid = 0;
    dat_33706a.homing_target_x = 0;
    dat_33706a.homing_target_y = 0;
    dat_33706a.time_out_handled = 0;
    dat_33706a.one_shot_used = 0;
    dat_33706a.fkey_last = 0;
    dat_33706a.fkey_toggle_f1 = 0;
    dat_33706a.fkey_toggle_f2 = 0;
    dat_33706a.fkey_toggle_f3 = 0;
    dat_33706a.fkey_toggle_f4 = 0;
    dat_33706a.fkey_toggle_f5 = 0;
    dat_33706a.fkey_toggle_f6 = 0;
    dat_33706a.fkey_toggle_f7 = 0;
    dat_33706a.fkey_toggle_f8 = 0;
    dat_33706a.fkey_toggle_f9 = 0;
    dat_33706a.fkey_toggle_f10 = 0;
    dat_33706a.fkey_toggle_f11 = 0;
    dat_33706a.fkey_toggle_spare1 = 0;
    dat_33706a.fkey_toggle_spare2 = 0;
    dat_33706a.burst_hit_x = 0;
    dat_33706a.placing_girder = 0;
    dat_33706a.girder_shape = 4;
    dat_33706a.choosing_point = 0;
    dat_33706a.view_follow_mode = 0;
    dat_33706a.turn_actions_left = 1;
    dat_33706a.wind_change_pending = 1;
    dat_33706a.turn_clock_stopped = 0;
    dat_33706a.weapon_locked = 0;
    dat_33706a.fire_key_held = 0;
    dat_33706a.shot_power = 16;
    sub_11825b();
    dat_33706a.end_turn_choice = 0;
    sub_129dd7();
}

/* 0x118897: whether some worm of a team is in the game, has not surrendered and
 * has energy above pending_damage. */
int sub_118897(int team)
{
    int found, i, end;

    end = team * 4 + 4;
    found = 0;
    for (i = team * 4; i < end && !found; i++) {
        if (dat_33706a.worms[i].x != 0
            && dat_33706a.worms[i].surrendered == 0
            && dat_33706a.worms[i].energy
               > dat_33706a.worms[i].pending_damage)
            found = 1;
    }
    return found;
}

/* 0x1188e8: counts the teams 0x118897 holds for; with one or none, sets
 * dat_16f6b8 and calls 0x1182e5. */
void sub_1188e8(void)
{
    int found;

    dat_33706a.teams_left = found = sub_118897(0);
    if (found)
        dat_16f6b0 = 0;
    dat_33706a.teams_left += found = sub_118897(1);
    if (found)
        dat_16f6b0 = 1;
    dat_33706a.teams_left += found = sub_118897(2);
    if (found)
        dat_16f6b0 = 2;
    dat_33706a.teams_left += found = sub_118897(3);
    if (found)
        dat_16f6b0 = 3;
    if (dat_33706a.teams_left <= 1) {
        dat_16f6b8 = 1;
        sub_1182e5();
    }
}

/* 0x118975: the same count; with one team or none it ends the turn's activity
 * (inferred), and with exactly one sets dat_16f6b4 to 75. */
void sub_118975(void)
{
    int found;

    dat_33706a.teams_left = found = sub_118897(0);
    if (found)
        dat_16f6b0 = 0;
    dat_33706a.teams_left += found = sub_118897(1);
    if (found)
        dat_16f6b0 = 1;
    dat_33706a.teams_left += found = sub_118897(2);
    if (found)
        dat_16f6b0 = 2;
    dat_33706a.teams_left += found = sub_118897(3);
    if (found)
        dat_16f6b0 = 3;
    if (dat_33706a.teams_left <= 1) {
        dat_33706a.round_running = 0;
        dat_33706a.controls_locked = 1;
        dat_33706a.worms[dat_33706a.current_worm].jump_phase = 0;
        dat_33706a.unlock_wait = 0;
        dat_33706a.settle_ticks = 50;
        if (dat_33706a.teams_left == 1)
            dat_16f6b4 = 75;
    }
}

/* 0x118a3e: the next worm that is in the game and has not surrendered: teams in
 * turn after current_team, each from the worm after its team_last_worm. The
 * current worm if there is none. */
int sub_118a3e(void)
{
    int team, member, worm, found;
    int i, j;

    found = -1;
    team = dat_33706a.current_team;
    i = 0;
    for (; i < 4; i++) {
        team = (team + 1) & 3;
        member = dat_33706a.team_last_worm[team];
        j = 0;
        for (; j < 4; j++) {
            member = (member + 1) & 3;
            worm = member + team * 4;
            if (dat_33706a.worms[worm].x != 0
                && dat_33706a.worms[worm].surrendered == 0) {
                j = 4;
                found = worm;
                i = j;
            }
        }
    }
    return found >= 0 ? found : dat_33706a.current_worm;
}

/* 0x118ac6: makes that worm the current one and its team current_team, and
 * remembers it in team_last_worm. */
void sub_118ac6(void)
{
    int team, member, worm, found;
    int j, i;

    found = -1;
    team = dat_33706a.current_team;
    i = 0;
    for (; i < 4; i++) {
        team = (team + 1) & 3;
        member = dat_33706a.team_last_worm[team];
        j = 0;
        for (; j < 4; j++) {
            member = (member + 1) & 3;
            worm = member + team * 4;
            if (dat_33706a.worms[worm].x != 0
                && dat_33706a.worms[worm].surrendered == 0) {
                j = 4;
                found = worm;
                dat_33706a.team_last_worm[team] = member;
                i = j;
            }
        }
    }
    if (found >= 0) {
        dat_33706a.current_worm = found;
        dat_33706a.current_team = team;
    }
}

/* 0x118b57: writes the fuse and the bounce into the lines of the three timed
 * weapons, with dat_17278c set meanwhile. */
void sub_118b57(void)
{
    int saved;

    saved = dat_17278c;
    dat_17278c = 1;
    sub_11a3d5(dat_33706a.bounce, dat_164374[1], dat_164374[1] + 25);
    sub_11a38d(dat_33706a.fuse_ticks, dat_164374[1], 15);
    sub_11a3d5(dat_33706a.bounce, dat_164374[10], dat_164374[10] + 28);
    sub_11a38d(dat_33706a.fuse_ticks, dat_164374[10], 18);
    sub_11a3d5(dat_33706a.bounce, dat_164374[11], dat_164374[11] + 28);
    sub_11a38d(dat_33706a.fuse_ticks, dat_164374[11], 18);
    dat_17278c = saved;
}

/* 0x118bed: starts the next worm's turn: clears the current one, keeps its
 * weapon and settings with it, goes to the next and restores that one's. */
void sub_118bed(void)
{
    int worm;

    worm = dat_33706a.current_worm;
    sub_11870d();
    dat_33706a.wind_change_pending = 0;
    dat_33706a.worms[worm].speed_x = 0;
    dat_33706a.worms[worm].speed_y = 0;
    dat_33706a.worms[worm].bounce_roll = 0;
    dat_33706a.worms[worm].picture_dx = 0;
    dat_33706a.worms[worm].picture_dy = 0;
    dat_33706a.worms[worm].walk_step = 0;
    dat_33706a.worms[worm].walking = 0;
    dat_33706a.worms[worm].animation = 0;
    dat_33706a.worms[worm].anim_frame = 0;
    dat_33706a.worms[worm].aim_animation = 0;
    dat_33706a.worms[worm].refresh_ticks = 1;
    dat_33706a.worms[worm].pending_damage = 0;
    dat_33706a.worms[worm].moved_this_turn = 0;
    if (dat_33706a.stock_index == 18)
        dat_33706a.stock_index = 5;
    if (dat_33706a.stock_index == 19)
        dat_33706a.stock_index = 9;
    if (dat_33706a.stock_index == 20)
        dat_33706a.stock_index = 3;
    if (dat_33706a.stock[dat_33706a.current_team * 22 + dat_33706a.stock_index] == 0
        || dat_33706a.worms[worm].weapon == 43
        || dat_33706a.worms[worm].weapon == 11
        || dat_33706a.worms[worm].weapon == 51
        || dat_33706a.worms[worm].weapon == 38
        || dat_33706a.worms[worm].weapon == 22
        || dat_33706a.worms[worm].weapon == 31
        || dat_33706a.worms[worm].weapon == 52
        || dat_33706a.reset_weapon != 0) {
        dat_33706a.reset_weapon = 0;
        dat_33706a.worms[worm].weapon = 0;
        dat_33706a.stock_index = 0;
    }
    dat_33706a.worms[worm].saved_panel_entry = dat_33706a.stock_index;
    dat_33706a.worms[worm].weapon = 4;
    dat_33706a.worms[worm].refresh_ticks = 1;
    dat_33706a.worms[worm].saved_aim = dat_33706a.aim_angle;
    dat_33706a.worms[worm].saved_fuse = dat_33706a.fuse_ticks;
    dat_33706a.worms[worm].saved_bounce = dat_33706a.bounce;
    sub_118ac6();
    dat_33706a.aim_angle = dat_33706a.worms[dat_33706a.current_worm].saved_aim;
    dat_33706a.fuse_ticks = dat_33706a.worms[dat_33706a.current_worm].saved_fuse;
    dat_33706a.bounce = dat_33706a.worms[dat_33706a.current_worm].saved_bounce;
    sub_118b57();
    sub_1144c0();
    sub_11451c();
    sub_114578();
    dat_33706a.pointer_qx =
        dat_33706a.worms[dat_33706a.current_worm].x / 512 * 4;
    dat_33706a.pointer_qy =
        dat_33706a.worms[dat_33706a.current_worm].y / 512 * 4;
    sub_11862a();
    dat_33706a.view_follow_mode = 3;
    dat_33706a.changing_worm = 1;
    dat_16f3b4[dat_33706a.worms[dat_33706a.current_worm].saved_panel_entry].select();
    dat_33706a.changing_worm = 0;
    dat_16dcdf = 75;
    if (sub_13962e() == 1) {
        dat_33706a.unlock_wait = 0;
        dat_33706a.controls_locked = 1;
        dat_16f6cc = 1;
    }
    dat_33706a.acted_this_turn = 0;
}

/* 0x118e53: the same at the end of a turn: it counts the turns, announces the
 * reinforcements the teams' stock holds for this one, and says so when the
 * next turn starts. */
void sub_118e53(void)
{
    int worm;

    worm = dat_33706a.current_worm;
    if (dat_335518 <= 0) {
        sub_13d102();
        sub_110065();
        sub_13d13e();
    }
    sub_11870d();
    dat_33706a.turns_played++;
    if ((dat_171b6c * dat_16dcd3 == dat_33706a.turns_played
         && dat_33706a.stock[10] != 0)
        || (dat_171b68 * dat_16dcd3 == dat_33706a.turns_played
            && dat_33706a.stock[11] != 0)
        || (dat_171b70 * dat_16dcd3 == dat_33706a.turns_played
            && dat_33706a.stock[1] != 0)) {
        sub_11a30c(dat_1641f0, dat_33706a.current_worm, 75);
        sub_13b472(66, sub_118357(dat_33706a.current_worm), 64, sub_118a3e());
    }
    dat_33706a.drop_turns++;
    dat_33706a.worms[worm].speed_x = 0;
    dat_33706a.worms[worm].speed_y = 0;
    dat_33706a.worms[worm].bounce_roll = 0;
    dat_33706a.worms[worm].picture_dx = 0;
    dat_33706a.worms[worm].picture_dy = 0;
    dat_33706a.worms[worm].walk_step = 0;
    dat_33706a.worms[worm].walking = 0;
    dat_33706a.worms[worm].animation = 0;
    dat_33706a.worms[worm].anim_frame = 0;
    dat_33706a.worms[worm].aim_animation = 0;
    dat_33706a.worms[worm].refresh_ticks = 1;
    dat_33706a.worms[worm].pending_damage = 0;
    dat_33706a.worms[worm].moved_this_turn = 0;
    if (dat_33706a.stock_index == 18)
        dat_33706a.stock_index = 5;
    if (dat_33706a.stock_index == 19)
        dat_33706a.stock_index = 9;
    if (dat_33706a.stock_index == 20)
        dat_33706a.stock_index = 3;
    if (dat_33706a.stock[dat_33706a.current_team * 22 + dat_33706a.stock_index] == 0
        || dat_33706a.worms[worm].weapon == 43
        || dat_33706a.worms[worm].weapon == 11
        || dat_33706a.worms[worm].weapon == 51
        || dat_33706a.worms[worm].weapon == 38
        || dat_33706a.worms[worm].weapon == 22
        || dat_33706a.worms[worm].weapon == 31
        || dat_33706a.worms[worm].weapon == 52
        || dat_33706a.reset_weapon != 0) {
        dat_33706a.reset_weapon = 0;
        dat_33706a.worms[worm].weapon = 0;
        dat_33706a.stock_index = 0;
    }
    dat_33706a.worms[worm].saved_panel_entry = dat_33706a.stock_index;
    dat_33706a.worms[worm].weapon = 4;
    dat_33706a.worms[worm].refresh_ticks = 1;
    dat_33706a.worms[worm].saved_aim = dat_33706a.aim_angle;
    dat_33706a.worms[worm].saved_fuse = dat_33706a.fuse_ticks;
    dat_33706a.worms[worm].saved_bounce = dat_33706a.bounce;
    sub_118ac6();
    dat_33706a.aim_angle = dat_33706a.worms[dat_33706a.current_worm].saved_aim;
    dat_33706a.fuse_ticks = dat_33706a.worms[dat_33706a.current_worm].saved_fuse;
    dat_33706a.bounce = dat_33706a.worms[dat_33706a.current_worm].saved_bounce;
    sub_118b57();
    sub_1144c0();
    sub_11451c();
    sub_114578();
    dat_33706a.pointer_qx =
        dat_33706a.worms[dat_33706a.current_worm].x / 512 * 4;
    dat_33706a.pointer_qy =
        dat_33706a.worms[dat_33706a.current_worm].y / 512 * 4;
    sub_11862a();
    dat_33706a.view_follow_mode = 3;
    sub_11a30c(dat_164175, dat_33706a.current_worm, 50);
    dat_33706a.changing_worm = 1;
    dat_16f3b4[dat_33706a.worms[dat_33706a.current_worm].saved_panel_entry].select();
    dat_33706a.changing_worm = 0;
    dat_16dcdf = 75;
    if (sub_13962e() == 1) {
        dat_33706a.unlock_wait = 0;
        dat_33706a.controls_locked = 1;
        dat_16f6cc = 1;
    }
    dat_33706a.acted_this_turn = 0;
}

/* 0x119182: once a tick, moves the turn along: ends the match, and when a turn
 * is over starts the next one, first sliding the view if the next worm is far
 * from its centre. The next worm is held in `member`: where no worm can be
 * next, the view is measured from the search's last member, as the original
 * does (EBX). It ends in a jump to the epilogue in 0x118413. */
void sub_119182(void)
{
    int team, member, worm, found;
    int i, j, dx, dy, cx, cy, dist;

    found = -1;
    team = dat_33706a.current_team;
    i = 0;
    for (; i < 4; i++) {
        team = (team + 1) & 3;
        member = dat_33706a.team_last_worm[team];
        j = 0;
        for (; j < 4; j++) {
            member = (member + 1) & 3;
            worm = member + team * 4;
            if (dat_33706a.worms[worm].x != 0
                && dat_33706a.worms[worm].surrendered == 0) {
                j = 4;
                found = worm;
                i = j;
            }
        }
    }
    if (found >= 0)
        member = found;
    dat_33706a.choosing_point = 0;
    if (dat_16f6b8 == 0 && dat_16f6c0 != 0 && dat_33706a.damage_dealt == 0)
        sub_1188e8();
    if (dat_16dcc7 != 0 && dat_16f6bc >= 2 && dat_16f6c0 != 0 && dat_16f6c8 < 3
        && dat_33706a.damage_dealt == 0 && dat_16dcc3 == 0 && dat_16f6b8 == 0)
        sub_1182e5();
    if (dat_33706a.settle_ticks == 0) {
        dat_16dd6f = 0;
        sub_11fc4a();
    }
    if (dat_33706a.settle_ticks == 0)
        sub_112282();
    if (dat_33706a.settle_ticks == 0 && dat_33706a.shotgun_shots == 1
        && dat_33706a.turn_ticks_left != 0
        && dat_33706a.worms[dat_33706a.current_worm].x != 0) {
        sub_129dd7();
        dat_33706a.turn_actions_left = 1;
        dat_16f6bc = 0;
        dat_33706a.turn_clock_stopped = 0;
        dat_33706a.settle_ticks = 50;
        dat_33706a.damage_dealt = 0;
        sub_119612();
    }
    if (dat_33706a.settle_ticks == 0)
        sub_118413();
    if (dat_33706a.round_running != 0 && dat_16dcc3 == 0) {
        if (dat_16f6c8 != 2)
            sub_118975();
        if (dat_33706a.round_running != 0 && dat_33706a.settle_ticks == 0) {
            dat_33706a.turn_ended = 1;
            sub_131c49(dat_33706a.drop_turns);
        }
        if (dat_33706a.settle_ticks == 0
            && (dat_17278c == 0 || sub_124b89() > 0)) {
            cx = dat_33706a.view_qx / 4 + 160;
            dx = dat_33706a.worms[member].x / 512;
            dx -= cx;
            cy = dat_33706a.view_qy / 4 + 84;
            dy = dat_33706a.worms[member].y / 512;
            dy -= cy;
            dist = dx * dx;
            dist += dy * dy;
            if (dist <= 0x10000
                || dat_33706a.zoom != 0x10000 || dat_171bac == 0)
                sub_118e53();
            else
                dat_33706a.pan_zooming = 1;
            dat_33706a.pan_phase = 1;
            dat_33706a.turn_ticks_left = dat_33706a.turn_ticks;
        }
    }
}

/* 0x11941c: once a tick, runs the countdowns that end a match and a turn, and
 * the zoom out and back that takes the view to the next worm, with 0x118e53 on
 * its first step. It ends in a jump to the epilogue in 0x118413. The second
 * sound is given a team's first worm where the first one is given the current
 * worm, as in the original. */
void sub_11941c(void)
{
    if (dat_16f6b4 > 0) {
        dat_33706a.settle_ticks = 100;
        if (--dat_16f6b4 == 0) {
            if (dat_16f6a0[dat_16f6b0] == 0) {
                dat_16f6b4 = -1;
                sub_13b472(61, sub_118357(dat_33706a.current_worm), 255,
                           dat_33706a.current_worm);
            } else {
                sub_13b472(67, sub_118357(dat_33706a.current_worm), 255,
                           dat_16f6b0 * 4);
            }
        }
    }
    if (dat_33706a.mine_drop_ticks != 0) {
        if (--dat_33706a.mine_drop_ticks == 0) {
            dat_33706a.turn_actions_left = 0;
            dat_33706a.controls_locked = 1;
            dat_33706a.worms[dat_33706a.current_worm].jump_phase = 0;
            dat_33706a.worms[dat_33706a.current_worm].walking = 0;
            dat_33706a.settle_ticks = 50;
        }
    }
    if (dat_33706a.unlock_wait != 0) {
        if (--dat_33706a.unlock_wait == 0)
            dat_33706a.controls_locked = 0;
    }
    if (dat_16f6c8 == 3 && dat_16f6bc == dat_16f6c4)
        dat_16f6c8 = 4;
    if (dat_33706a.pan_phase != 0 && dat_33706a.pan_zooming == 0) {
        dat_33706a.turn_ticks_left = dat_33706a.turn_ticks;
        dat_33706a.controls_locked = 1;
        if (dat_33706a.view_target_qx - dat_33706a.view_qx
            + (dat_33706a.view_target_qy - dat_33706a.view_qy) < 0x400) {
            dat_33706a.pan_phase = 0;
            dat_33706a.unlock_wait = 50;
        }
    }
    if (dat_33706a.pan_zooming != 0) {
        dat_33706a.controls_locked = 1;
        dat_33706a.view_follow_mode = 2;
        dat_33706a.pan_phase += 16;
        if (dat_33706a.pan_phase >= 0x801) {
            dat_33706a.pan_phase = 0;
            dat_33706a.view_follow_mode = 0;
            dat_33706a.pan_zooming = 0;
            dat_33706a.unlock_wait = 50;
        } else if (dat_33706a.pan_phase == 17) {
            sub_118e53();
        }
        dat_33706a.zoom =
            dat_165caf[dat_33706a.pan_phase] * 2 / 3 + 0x10000;
    }
}

/* 0x119612: aims the view at the current worm, as 0x11862a does, with no
 * bounds. */
void sub_119612(void)
{
    dat_33706a.view_target_qx =
        dat_33706a.worms[dat_33706a.current_worm].x / 512 * 4 - 640;
    dat_33706a.view_target_qy =
        dat_33706a.worms[dat_33706a.current_worm].y / 512 * 4 - 448;
}

/* 0x119661: takes one of the chosen weapon from the team's stock, unless it has
 * none or no end of it. */
void sub_119661(void)
{
    if (dat_33706a.stock[dat_33706a.current_team * 22 + dat_33706a.stock_index] > 0)
        dat_33706a.stock[dat_33706a.current_team * 22 + dat_33706a.stock_index]--;
}

/* 0x11969a: once settle_ticks has run out: with end_turn_choice at 1 ends the
 * turn's activity, with 2 takes the current worm's team out (it has given up);
 * a sound either way. Until then it holds the key at 0x342c11 down. */
void sub_11969a(void)
{
    int worm;

    if (dat_33706a.settle_ticks == 0) {
        dat_33706a.reset_weapon = 1;
        if (dat_33706a.end_turn_choice == 1) {
            dat_33706a.turn_actions_left = 0;
            dat_33706a.settle_ticks = 50;
            dat_33706a.controls_locked = 1;
            dat_33706a.unlock_wait = 0;
        } else if (dat_33706a.end_turn_choice == 2) {
            worm = dat_33706a.current_worm & ~3;
            dat_33706a.turn_actions_left = 0;
            dat_33706a.settle_ticks = 50;
            dat_33706a.controls_locked = 1;
            dat_33706a.worms[worm].surrendered = 1;
            dat_33706a.worms[worm + 1].surrendered = 1;
            dat_33706a.worms[worm + 2].surrendered = 1;
            dat_33706a.worms[worm + 3].surrendered = 1;
            dat_164c0b[17] = dat_33706a.current_worm / 4 + '1';
            sub_11a326(dat_164c0b);
        }
        sub_13b472(50, sub_118357(dat_33706a.current_worm), 255,
                   dat_33706a.current_worm);
    } else {
        dat_33706a.shot_power = 16;
        dat_33706a.fire_key_held = 0;
        dat_342bd8[57] = 0;
    }
}

/* 0x1197ab: uses up one of the chosen weapon and writes its line again, and
 * shows it unless the stock has no end. */
void sub_1197ab(void)
{
    sub_119661();
    sub_11a21b(dat_33706a.weapon_line);
    if (dat_33706a.stock[dat_33706a.current_team * 22 + dat_33706a.stock_index] >= 0)
        sub_11a326(dat_33706a.weapon_line);
}

/* 0x1197ed: whether anything of the landscape, the cell map aside (its mask is
 * cleared first), lies on the two diagonals of a 9x9 square at the current
 * worm, shifted by twice its facing. */
int sub_1197ed(void)
{
    int found;
    int x, y, i;

    found = 0;
    dat_33706a.cell_mask = 0;
    x = dat_33706a.worms[dat_33706a.current_worm].x / 512;
    x -= 4;
    x += dat_33706a.worms[dat_33706a.current_worm].facing * 2;
    if (dat_33706a.worms[dat_33706a.current_worm].facing < 0)
        x--;
    y = dat_33706a.worms[dat_33706a.current_worm].y / 512 - 13;
    for (i = 0; i < 9; i++) {
        found |= SOLID(x + i, y + i);
        found |= SOLID(9 - i + x, y + i);
    }
    return found;
}

/* 0x11994a: fires: what the current worm's weapon says, using up the weapon.
 * Weapons that need one of the records at 0x338032 or 0x338176 free do nothing
 * while it is taken. It ends in a jump to the epilogue in 0x118413. The cases'
 * order is that of the original's code. */
void sub_11994a(void)
{
    int worm, none, anim;

    dat_16f6d0 = 1;
    switch (WORM.weapon) {
    case 0:
        if (dat_33706a.shots[0].x == 0) {
            WORM.animation = WORM.aim_animation;
            WORM.anim_frame = 0;
            sub_1197ab();
            sub_118323();
            sub_13b472(43, sub_118357(dat_33706a.current_worm), 255,
                       dat_33706a.current_worm);
        }
        break;
    case 4:
        if (dat_33706a.timed_shots[0].x == 0) {
            WORM.animation = 5;
            WORM.anim_frame = 0;
            sub_1197ab();
            sub_118323();
        }
        break;
    case 36:
        if (dat_33706a.timed_shots[0].x == 0) {
            WORM.animation = 37;
            WORM.anim_frame = 0;
            sub_1197ab();
            sub_118323();
        }
        break;
    case 67:
        WORM.animation = 68;
        WORM.anim_frame = 0;
        sub_1197ab();
        sub_118323();
        break;
    case 54:
        WORM.animation = 55;
        WORM.anim_frame = 0;
        sub_1197ab();
        if (dat_33706a.stock[dat_33706a.current_team * 22 + dat_33706a.stock_index]
            == 0) {
            worm = dat_33706a.current_worm & ~3;
            dat_33706a.worms[worm].alt_weapon_3 = 0;
            dat_33706a.worms[worm + 1].alt_weapon_3 = 0;
            dat_33706a.worms[worm + 2].alt_weapon_3 = 0;
            dat_33706a.worms[worm + 3].alt_weapon_3 = 0;
        }
        sub_118323();
        break;
    case 6:
        if (dat_33706a.shots[0].x == 0) {
            dat_33706a.shot_power = 17;
            WORM.animation = WORM.aim_animation;
            WORM.anim_frame = 0;
            dat_16f6bc = 0;
            if (dat_33706a.shotgun_paid == 0) {
                dat_33706a.shotgun_paid = 1;
                sub_1197ab();
            }
            sub_118323();
            dat_33706a.weapon_locked = 1;
            dat_33706a.shotgun_shots++;
            sub_13b472(12, sub_118357(dat_33706a.current_worm), 255,
                       dat_33706a.current_worm);
        }
        break;
    case 39:
        if (dat_33706a.shots[0].x == 0) {
            dat_33706a.shot_power = 16;
            anim = WORM.aim_animation;
            WORM.animation = anim;
            WORM.anim_frame = dat_16e1dc[anim].first_frame * 16 + 16;
            dat_33706a.burst_ticks = 84;
            dat_33706a.idle_ticks = 500;
            sub_1197ab();
            sub_118323();
        }
        break;
    case 47:
        if (dat_33706a.shots[0].x == 0) {
            dat_33706a.shot_power = 16;
            anim = WORM.aim_animation;
            WORM.animation = anim;
            WORM.anim_frame = dat_16e1dc[anim].first_frame * 16 + 16;
            dat_33706a.burst_ticks = 72;
            dat_33706a.idle_ticks = 500;
            sub_1197ab();
            sub_118323();
        }
        break;
    case 11:
        if (dat_33706a.timed_shots[0].x == 0) {
            sub_12ba66(11);
            dat_33706a.shot_power = 16;
            dat_33706a.weapon_locked = 1;
            sub_1197ab();
            sub_118323();
            dat_33706a.one_shot_used = 1;
            dat_172208 = 1;
        }
        break;
    case 51:
        if (dat_33706a.shot_power != 16) {
            sub_13b472(38, sub_118357(dat_33706a.current_worm), 255,
                       dat_33706a.current_worm);
            dat_33706a.mine_drop_ticks = 250;
            sub_130479(WORM.draw_x, WORM.y - 512);
            dat_33706a.shot_power = 16;
            dat_33706a.weapon_locked = 1;
            sub_1197ab();
            sub_118323();
            dat_33706a.one_shot_used = 1;
        }
        break;
    case 16:
        sub_1197ab();
        sub_118323();
        dat_342bd8[57] = 1;
        dat_33706a.self_move_weapon_used = 1;
        dat_33706a.shot_power = 17;
        dat_33706a.dig_ticks = 21;
        dat_33706a.dig_stop_requested = 0;
        dat_33706a.fire_key_held = 1;
        WORM.anim_frame = 0;
        if (dat_33706a.aim_angle > 16)
            WORM.animation = 19;
        else if (dat_33706a.aim_angle < -16)
            WORM.animation = 18;
        else
            WORM.animation = 17;
        break;
    case 20:
        sub_1197ab();
        sub_118323();
        dat_342bd8[57] = 1;
        dat_33706a.self_move_weapon_used = 1;
        dat_33706a.shot_power = 17;
        dat_33706a.dig_ticks = 21;
        dat_33706a.dig_stop_requested = 0;
        dat_33706a.fire_key_held = 1;
        WORM.animation = 21;
        WORM.anim_frame = 0;
        break;
    case 25:
        dat_33706a.fire_punch_used = 1;
        sub_1197ab();
        sub_118323();
        dat_33706a.shot_power = 17;
        WORM.anim_frame = 0;
        WORM.animation = 26;
        break;
    case 31:
        sub_1197ab();
        sub_118323();
        dat_33706a.shot_power = 17;
        WORM.anim_frame = 0;
        WORM.animation = 32;
        dat_33706a.self_move_weapon_used = 1;
        dat_33706a.kamikaze_state = 0;
        dat_33706a.kamikaze_ticks = 0;
        break;
    case 34:
        sub_1197ab();
        sub_118323();
        dat_33706a.shot_power = 17;
        WORM.anim_frame = 0;
        WORM.animation = 35;
        sub_13b472(22, sub_118357(dat_33706a.current_worm), 255,
                   dat_33706a.current_worm);
        break;
    case 52:
        sub_118323();
        dat_33706a.shot_power = 17;
        WORM.anim_frame = 0;
        WORM.animation = 53;
        break;
    case 43:
        if (dat_33706a.shots[0].x == 0) {
            sub_1197ab();
            sub_118323();
            WORM.animation = WORM.aim_animation;
            WORM.anim_frame = 0;
            dat_33706a.homing_unread_1946 = 4;
            dat_33706a.homing_ticks = dat_33706a.shot_power / 3;
            dat_33706a.homing_unread_194e = 0;
            sub_13b472(43, sub_118357(dat_33706a.current_worm), 255,
                       dat_33706a.current_worm);
        }
        break;
    case 56:
        if (dat_172224 == 0 && !sub_1197ed()) {
            dat_33706a.rope_state = 1;
            dat_33706a.shot_power = 16;
            sub_12d136(56);
            dat_33706a.settle_ticks = 50;
            dat_33706a.line_x = WORM.x;
            dat_33706a.line_y = WORM.y - 0x800;
            dat_33706a.line_end_x = dat_33706a.line_x;
            dat_33706a.line_end_y = dat_33706a.line_y;
        } else {
            dat_33706a.shot_power = 16;
            dat_33706a.turn_clock_stopped = 0;
        }
        break;
    case 62:
        sub_13b472(38, sub_118357(dat_33706a.current_worm), 255,
                   dat_33706a.current_worm);
        sub_1339da();
        dat_33706a.turn_actions_left = 0;
        dat_33706a.controls_locked = 1;
        dat_33706a.unlock_wait = 0;
        dat_33706a.shot_power = 16;
        dat_33706a.one_shot_used = 1;
        dat_33706a.turn_clock_stopped = 1;
        sub_1197ab();
        none = dat_33706a.stock[dat_33706a.current_team * 22 + dat_33706a.stock_index] == 0;
        if (none) {
            worm = dat_33706a.current_worm & ~3;
            dat_33706a.worms[worm].alt_weapon_9 = 0;
            dat_33706a.worms[worm + 1].alt_weapon_9 = 0;
            dat_33706a.worms[worm + 2].alt_weapon_9 = 0;
            dat_33706a.worms[worm + 3].alt_weapon_9 = 0;
        }
        sub_118323();
        break;
    }
}

/* 0x11a21b: writes the team's stock of the chosen weapon into its line: "(0)",
 * nothing for no end of it, "(-)" while its reinforcement is still to come, or
 * the number, "+" above 9. It ends in a jump to the epilogue in 0x118413. */
void sub_11a21b(char *text)
{
    int count, row;

    row = dat_33706a.current_team * 22;
    text += dat_16e08c[dat_33706a.stock_index];
    if (dat_33706a.stock[row + dat_33706a.stock_index] == 0) {
        *text++ = '(';
        *text++ = '0';
        *text = ')';
    } else if (dat_33706a.stock[row + dat_33706a.stock_index] == -1) {
        *text++ = ' ';
        *text++ = ' ';
        *text = ' ';
    } else {
        *text++ = '(';
        count = dat_33706a.stock[row + dat_33706a.stock_index];
        if ((dat_33706a.stock_index == 10
             && dat_171b6c * dat_16dcd3 > dat_33706a.turns_played)
            || (dat_33706a.stock_index == 11
                && dat_171b68 * dat_16dcd3 > dat_33706a.turns_played)
            || (dat_33706a.stock_index == 1
                && dat_171b70 * dat_16dcd3 > dat_33706a.turns_played))
            *text++ = '-';
        else if (count > 9)
            *text++ = '+';
        else
            *text++ = count + '0';
        *text = ')';
    }
}

/* 0x11a30c: queues a message with 0x111989, unless dat_17278c is set. */
void sub_11a30c(char *text, int n, int time)
{
    if (dat_17278c == 0)
        sub_111989(text, dat_1c5150 + 20 * 320, n, time);
}

/* 0x11a326: shows a line for 200 ticks (inferred), unless dat_17278c is set. */
void sub_11a326(const char *text)
{
    if (dat_17278c == 0) {
        sub_111915(text, dat_1c5150 + 20 * 320);
        dat_3354fc = 200;
    }
}

/* 0x11a349: shows a line, twice as long and with two more settings. While
 * dat_17278c is set only the landscape's line is shown. */
void sub_11a349(char *text)
{
    if (dat_17278c == 0 || text == dat_164322) {
        sub_111915(text, dat_1c5150 + 20 * 320);
        dat_33550c = 0x1400;
        dat_3354fc = 400;
        dat_3354e4 = 1;
    }
}

/* 0x11a38d: sets the fuse, 50 ticks a second, writing the seconds' digit at
 * `column` of the weapon's line, which it shows with no time limit
 * (inferred). */
void sub_11a38d(int fuse, char *line, int column)
{
    line[column] = fuse / 50 + '0';
    sub_11a349(line);
    dat_33706a.fuse_ticks = fuse;
    if (dat_17278c == 0)
        dat_3354fc = -1;
    dat_33706a.acted_this_turn = 1;
}

/* 0x11a3d5: sets the bounce, writing which into the weapon's line at `at`. */
void sub_11a3d5(int bounce, char *line, char *at)
{
    int i;

    if (bounce != 0) {
        for (i = 0; i < 12; i++)
            at[i] = dat_164bf1[i];
    } else {
        for (i = 0; i < 12; i++)
            at[i] = dat_164bfe[i];
    }
    sub_11a349(line);
    dat_33706a.bounce = bounce;
    if (dat_17278c == 0)
        dat_3354fc = -1;
    dat_33706a.acted_this_turn = 1;
}

/* 0x11a431: chooses a weapon for the current worm: `weapon` becomes its weapon
 * and `time` its weapon_damage. With a stock index of 0 or more the line is
 * also kept, with its stock written into it. The line is then shown. */
void sub_11a431(int time, int weapon, int stock, char *line)
{
    if (weapon != 63)
        dat_33706a.bungee_state = 0;
    if (weapon != 56)
        dat_33706a.rope_state = 0;
    dat_33706a.reset_weapon = 0;
    dat_33706a.end_turn_choice = 0;
    dat_33706a.acted_this_tick = 1;
    dat_33706a.turn_actions_left = 1;
    dat_33706a.choosing_point = 0;
    dat_33706a.placing_girder = 0;
    dat_33706a.homing_target_x = 960;
    dat_33706a.view_follow_mode = 0;
    dat_33706a.kamikaze_flying = 0;
    dat_33706a.teleport_pointer = 0;
    WORM.weapon_damage = time;
    WORM.weapon = weapon;
    WORM.refresh_ticks = 1;
    if (stock >= 0) {
        dat_33706a.stock_index = stock;
        dat_33706a.weapon_line = line;
        sub_11a21b(line);
    }
    if (dat_33706a.changing_worm == 0 && dat_17278c == 0) {
        sub_11a326(line);
        dat_3354fc = -1;
    } else {
        sub_11a30c(line, 0, -1);
    }
}

/* 0x11a51b */
void sub_11a51b(void)
{
    sub_11a431(50, 0, 0, dat_164374[0]);
}

/* 0x11a52e */
void sub_11a52e(void)
{
    sub_11a3d5(dat_33706a.bounce, dat_164374[1], dat_164374[1] + 25);
    sub_11a38d(dat_33706a.fuse_ticks, dat_164374[1], 15);
    sub_11a431(50, 4, 2, dat_164374[1]);
}

/* 0x11a56f */
void sub_11a56f(void)
{
    sub_11a431(25, 6, 4, dat_164374[2]);
}

/* 0x11a588 */
void sub_11a588(void)
{
    sub_11a431(75, 11, 8, dat_164374[3]);
}

/* 0x11a5a8 */
void sub_11a5a8(void)
{
    sub_11a431(75, 62, 19, dat_164374[24]);
}

/* 0x11a5bc: with the worm's alt_weapon_9 set, 0x11a5a8's weapon. */
void sub_11a5bc(void)
{
    if (WORM.alt_weapon_9 != 0)
        sub_11a5a8();
    else
        sub_11a431(75, 51, 9, dat_164374[18]);
}

/* 0x11a5f4 */
void sub_11a5f4(void)
{
    sub_11a431(15, 16, 12, dat_164374[4]);
    dat_33706a.aim_angle = 0;
}

/* 0x11a61c */
void sub_11a61c(void)
{
    sub_11a431(15, 20, 13, dat_164374[5]);
}

/* 0x11a638: not before turns_played has reached dat_171b68 times dat_16dcd3. */
void sub_11a638(void)
{
    if (dat_171b68 * dat_16dcd3 <= dat_33706a.turns_played) {
        sub_11a431(0, 22, 11, dat_164374[6]);
        dat_33706a.choosing_point = 1;
        dat_33706a.teleport_pointer = 1;
        dat_33706a.teleport_out_ticks = 0;
        dat_33706a.teleport_in_ticks = 0;
        dat_33706a.pointer_qx = dat_33706a.view_qx + 640;
        dat_33706a.pointer_qy = dat_33706a.view_qy + 320;
    }
}

/* 0x11a6a8 */
void sub_11a6a8(void)
{
    sub_11a431(30, 25, 6, dat_164374[7]);
}

/* 0x11a6c8 */
void sub_11a6c8(void)
{
    sub_11a431(50, 31, 17, dat_164374[8]);
    dat_33706a.kamikaze_state = 0;
    dat_33706a.kamikaze_ticks = 0;
    dat_33706a.aim_angle = 0;
}

/* 0x11a6f7 */
void sub_11a6f7(void)
{
    sub_11a431(30, 34, 7, dat_164374[9]);
}

/* 0x11a70b: with the worm's alt_weapon_3 set, 0x11a768's weapon. */
void sub_11a70b(void)
{
    if (WORM.alt_weapon_3 != 0) {
        sub_11a768();
    } else {
        sub_11a3d5(dat_33706a.bounce, dat_164374[10], dat_164374[10] + 28);
        sub_11a38d(dat_33706a.fuse_ticks, dat_164374[10], 18);
        sub_11a431(30, 36, 3, dat_164374[10]);
    }
}

/* 0x11a768 */
void sub_11a768(void)
{
    sub_11a3d5(dat_33706a.bounce, dat_164374[11], dat_164374[11] + 28);
    sub_11a38d(dat_33706a.fuse_ticks, dat_164374[11], 18);
    sub_11a431(50, 54, 20, dat_164374[11]);
}

/* 0x11a7b0 */
void sub_11a7b0(void)
{
    sub_11a3d5(dat_33706a.bounce, dat_164374[12], dat_164374[12] + 28);
    sub_11a38d(dat_33706a.fuse_ticks, dat_164374[12], 18);
    sub_11a431(50, 67, 21, dat_164374[12]);
}

/* 0x11a7ec: not before turns_played has reached dat_171b6c times dat_16dcd3. */
void sub_11a7ec(void)
{
    if (dat_171b6c * dat_16dcd3 <= dat_33706a.turns_played) {
        sub_11a431(30, 38, 10, dat_164374[13]);
        dat_33706a.pointer_qx = dat_33706a.view_qx + 640;
        dat_33706a.choosing_point = 1;
        dat_33706a.pointer_qy = dat_33706a.view_qy + 320;
    }
}

/* 0x11a849: with the worm's alt_weapon_5 set, 0x11a88a's weapon. */
void sub_11a849(void)
{
    if (WORM.alt_weapon_5 != 0) {
        sub_11a88a();
    } else {
        sub_11a431(5, 39, 5, dat_164374[14]);
        dat_33706a.burst_hit_x = 0;
    }
}

/* 0x11a88a */
void sub_11a88a(void)
{
    sub_11a431(5, 47, 18, dat_164374[17]);
    dat_33706a.burst_hit_x = 0;
}

/* 0x11a8b2: not before turns_played has reached dat_171b70 times dat_16dcd3. */
void sub_11a8b2(void)
{
    if (dat_171b70 * dat_16dcd3 <= dat_33706a.turns_played) {
        sub_11a431(50, 43, 1, dat_164374[16]);
        dat_33706a.choosing_point = 1;
        dat_33706a.homing_target_x = 0;
        dat_33706a.pointer_qx = dat_33706a.view_qx + 640;
        dat_33706a.pointer_qy = dat_33706a.view_qy + 336;
    }
}

/* 0x11a919: sets bungee_state, which choosing another weapon clears. */
void sub_11a919(void)
{
    dat_33706a.bungee_state = 1;
    sub_11a431(0, 63, 15, dat_164374[19]);
}

/* 0x11a93d: the same with rope_state. */
void sub_11a93d(void)
{
    dat_33706a.rope_state = 1;
    sub_11a431(0, 56, 14, dat_164374[20]);
}

/* 0x11a961 */
void sub_11a961(void)
{
    dat_33706a.girder_shape = 4;
    sub_1182c7();
    sub_11a431(0, 20, 16, dat_164374[15]);
    dat_33706a.choosing_point = 1;
    dat_33706a.pointer_qx = dat_33706a.view_qx + 640;
    dat_33706a.placing_girder = 1;
    dat_33706a.reset_weapon = 1;
    dat_33706a.pointer_qy = dat_33706a.view_qy + 336;
}

/* 0x11a9bf */
void sub_11a9bf(void)
{
    sub_11a431(0, 52, -1, dat_164374[21]);
}

/* 0x11a9d8: chooses what 0x11969a does with end_turn_choice at 1, ending the
 * turn's activity. */
void sub_11a9d8(void)
{
    sub_11a431(0, 61, -1, dat_164374[22]);
    dat_33706a.end_turn_choice = 1;
}

/* 0x11a9ff: the same with 2, giving up. */
void sub_11a9ff(void)
{
    sub_11a431(0, 61, -1, dat_164374[23]);
    dat_33706a.end_turn_choice = 2;
}

/* 0x11aa26: the keys that act on the weapons. While a timed weapon is chosen,
 * keys 1 to 5 set its fuse and the keys of - and = its bounce. F1 to F11 each
 * choose a weapon, and a second weapon when pressed again. At the end
 * choosing_point is cleared if the team has none of the weapon in stock. */
void sub_11aa26(void)
{
    dat_33706a.fkey_pressed = 0;
    if (WORM.weapon == 4) {
        if (dat_342bd8[0x02] != 0)
            sub_11a38d(50, dat_164374[1], 15);
        if (dat_342bd8[0x03] != 0)
            sub_11a38d(100, dat_164374[1], 15);
        if (dat_342bd8[0x04] != 0)
            sub_11a38d(150, dat_164374[1], 15);
        if (dat_342bd8[0x05] != 0)
            sub_11a38d(200, dat_164374[1], 15);
        if (dat_342bd8[0x06] != 0)
            sub_11a38d(250, dat_164374[1], 15);
        if (dat_342bd8[0x0c] != 0)
            sub_11a3d5(1, dat_164374[1], dat_164374[1] + 25);
        if (dat_342bd8[0x0d] != 0)
            sub_11a3d5(0, dat_164374[1], dat_164374[1] + 25);
    }
    if (WORM.weapon == 36) {
        if (dat_342bd8[0x02] != 0)
            sub_11a38d(50, dat_164374[10], 18);
        if (dat_342bd8[0x03] != 0)
            sub_11a38d(100, dat_164374[10], 18);
        if (dat_342bd8[0x04] != 0)
            sub_11a38d(150, dat_164374[10], 18);
        if (dat_342bd8[0x05] != 0)
            sub_11a38d(200, dat_164374[10], 18);
        if (dat_342bd8[0x06] != 0)
            sub_11a38d(250, dat_164374[10], 18);
        if (dat_342bd8[0x0c] != 0)
            sub_11a3d5(1, dat_164374[10], dat_164374[10] + 28);
        if (dat_342bd8[0x0d] != 0)
            sub_11a3d5(0, dat_164374[10], dat_164374[10] + 28);
    }
    if (WORM.weapon == 54) {
        if (dat_342bd8[0x02] != 0)
            sub_11a38d(50, dat_164374[11], 18);
        if (dat_342bd8[0x03] != 0)
            sub_11a38d(100, dat_164374[11], 18);
        if (dat_342bd8[0x04] != 0)
            sub_11a38d(150, dat_164374[11], 18);
        if (dat_342bd8[0x05] != 0)
            sub_11a38d(200, dat_164374[11], 18);
        if (dat_342bd8[0x06] != 0)
            sub_11a38d(250, dat_164374[11], 18);
        if (dat_342bd8[0x0c] != 0)
            sub_11a3d5(1, dat_164374[11], dat_164374[11] + 28);
        if (dat_342bd8[0x0d] != 0)
            sub_11a3d5(0, dat_164374[11], dat_164374[11] + 28);
    }
    if (WORM.weapon == 67) {
        if (dat_342bd8[0x02] != 0)
            sub_11a38d(50, dat_164374[12], 18);
        if (dat_342bd8[0x03] != 0)
            sub_11a38d(100, dat_164374[12], 18);
        if (dat_342bd8[0x04] != 0)
            sub_11a38d(150, dat_164374[12], 18);
        if (dat_342bd8[0x05] != 0)
            sub_11a38d(200, dat_164374[12], 18);
        if (dat_342bd8[0x06] != 0)
            sub_11a38d(250, dat_164374[12], 18);
        if (dat_342bd8[0x0c] != 0)
            sub_11a3d5(1, dat_164374[12], dat_164374[12] + 28);
        if (dat_342bd8[0x0d] != 0)
            sub_11a3d5(0, dat_164374[12], dat_164374[12] + 28);
    }
    if (dat_342bd8[0x3b] != 0) {
        dat_33706a.acted_this_turn = 1;
        dat_33706a.fkey_pressed = 0x3b;
        if (dat_33706a.fkey_prev != dat_33706a.fkey_pressed) {
            if (dat_33706a.fkey_pressed == dat_33706a.fkey_last)
                dat_33706a.fkey_toggle_f1 ^= 1;
            dat_33706a.fkey_last = dat_33706a.fkey_pressed;
            if (dat_33706a.fkey_toggle_f1 == 0)
                sub_11a51b();
            else
                sub_11a8b2();
        }
    }
    if (dat_342bd8[0x3c] != 0) {
        dat_33706a.acted_this_turn = 1;
        dat_33706a.fkey_pressed = 0x3c;
        if (dat_33706a.fkey_prev != dat_33706a.fkey_pressed) {
            if (dat_33706a.fkey_pressed == dat_33706a.fkey_last)
                dat_33706a.fkey_toggle_f2 ^= 1;
            dat_33706a.fkey_last = dat_33706a.fkey_pressed;
            if (dat_33706a.fkey_toggle_f2 == 0)
                sub_11a52e();
            else
                sub_11a70b();
        }
    }
    if (dat_342bd8[0x3d] != 0) {
        dat_33706a.acted_this_turn = 1;
        dat_33706a.fkey_pressed = 0x3d;
        if (dat_33706a.fkey_prev != dat_33706a.fkey_pressed) {
            if (dat_33706a.fkey_pressed == dat_33706a.fkey_last)
                dat_33706a.fkey_toggle_f3 ^= 1;
            dat_33706a.fkey_last = dat_33706a.fkey_pressed;
            if (dat_33706a.fkey_toggle_f3 == 0)
                sub_11a56f();
            else
                sub_11a849();
        }
    }
    if (dat_342bd8[0x3e] != 0) {
        dat_33706a.acted_this_turn = 1;
        dat_33706a.fkey_pressed = 0x3e;
        if (dat_33706a.fkey_prev != dat_33706a.fkey_pressed) {
            if (dat_33706a.fkey_pressed == dat_33706a.fkey_last)
                dat_33706a.fkey_toggle_f4 ^= 1;
            dat_33706a.fkey_last = dat_33706a.fkey_pressed;
            if (dat_33706a.fkey_toggle_f4 == 0)
                sub_11a6a8();
            else
                sub_11a6f7();
        }
    }
    if (dat_342bd8[0x3f] != 0) {
        dat_33706a.acted_this_turn = 1;
        dat_33706a.fkey_pressed = 0x3f;
        if (dat_33706a.fkey_prev != dat_33706a.fkey_pressed) {
            if (dat_33706a.fkey_pressed == dat_33706a.fkey_last)
                dat_33706a.fkey_toggle_f5 ^= 1;
            dat_33706a.fkey_last = dat_33706a.fkey_pressed;
            if (dat_33706a.fkey_toggle_f5 == 0)
                sub_11a588();
            else
                sub_11a5bc();
        }
    }
    if (dat_342bd8[0x40] != 0) {
        dat_33706a.acted_this_turn = 1;
        dat_33706a.fkey_pressed = 0x40;
        if (dat_33706a.fkey_prev != dat_33706a.fkey_pressed) {
            if (dat_33706a.fkey_pressed == dat_33706a.fkey_last)
                dat_33706a.fkey_toggle_f6 ^= 1;
            dat_33706a.fkey_last = dat_33706a.fkey_pressed;
            if (dat_33706a.fkey_toggle_f6 == 0)
                sub_11a7ec();
            else
                sub_11a638();
        }
    }
    if (dat_342bd8[0x41] != 0) {
        dat_33706a.acted_this_turn = 1;
        dat_33706a.fkey_pressed = 0x41;
        if (dat_33706a.fkey_prev != dat_33706a.fkey_pressed) {
            if (dat_33706a.fkey_pressed == dat_33706a.fkey_last)
                dat_33706a.fkey_toggle_f7 ^= 1;
            dat_33706a.fkey_last = dat_33706a.fkey_pressed;
            if (dat_33706a.fkey_toggle_f7 == 0)
                sub_11a5f4();
            else
                sub_11a61c();
        }
    }
    if (dat_342bd8[0x42] != 0) {
        dat_33706a.acted_this_turn = 1;
        dat_33706a.fkey_pressed = 0x42;
        if (dat_33706a.fkey_prev != dat_33706a.fkey_pressed) {
            if (dat_33706a.fkey_pressed == dat_33706a.fkey_last)
                dat_33706a.fkey_toggle_f8 ^= 1;
            dat_33706a.fkey_last = dat_33706a.fkey_pressed;
            if (dat_33706a.fkey_toggle_f8 == 0)
                sub_11a919();
            else
                sub_11a93d();
        }
    }
    if (dat_342bd8[0x43] != 0) {
        dat_33706a.acted_this_turn = 1;
        dat_33706a.fkey_pressed = 0x43;
        if (dat_33706a.fkey_prev != dat_33706a.fkey_pressed) {
            if (dat_33706a.fkey_pressed == dat_33706a.fkey_last)
                dat_33706a.fkey_toggle_f9 ^= 1;
            dat_33706a.fkey_last = dat_33706a.fkey_pressed;
            if (dat_33706a.fkey_toggle_f9 == 0)
                sub_11a961();
            else
                sub_11a9d8();
        }
    }
    if (dat_342bd8[0x44] != 0) {
        dat_33706a.acted_this_turn = 1;
        dat_33706a.fkey_pressed = 0x44;
        if (dat_33706a.fkey_prev != dat_33706a.fkey_pressed) {
            if (dat_33706a.fkey_pressed == dat_33706a.fkey_last)
                dat_33706a.fkey_toggle_f10 ^= 1;
            dat_33706a.fkey_last = dat_33706a.fkey_pressed;
            if (dat_33706a.fkey_toggle_f10 == 0)
                sub_11a6c8();
            else
                sub_11a9ff();
        }
    }
    if (dat_342bd8[0x57] != 0) {
        dat_33706a.acted_this_turn = 1;
        dat_33706a.fkey_pressed = 0x57;
        if (dat_33706a.fkey_prev != dat_33706a.fkey_pressed) {
            if (dat_33706a.fkey_pressed == dat_33706a.fkey_last)
                dat_33706a.fkey_toggle_f11 ^= 1;
            dat_33706a.fkey_last = dat_33706a.fkey_pressed;
            if (dat_33706a.fkey_toggle_f11 == 0)
                sub_11a9bf();
            else
                sub_11a7b0();
        }
    }
    if (dat_33706a.stock[dat_33706a.current_team * 22 + dat_33706a.stock_index] == 0)
        dat_33706a.choosing_point = 0;
    dat_33706a.fkey_prev = dat_33706a.fkey_pressed;
}

/* 0x11b1ae: while the worm's jump_phase is 66: lifts it by 8 pixels if it is
 * blocked both 4 and 8 pixels up (inferred), and sets it off to the side its
 * facing says, upwards, with a sound. It ends in the call and what follows
 * it in 0x11969a. */
void sub_11b1ae(int worm)
{
    dat_33706a.acted_this_tick = 1;
    if (dat_33706a.worms[worm].jump_phase == 66) {
        if (sub_12a374(worm, dat_33706a.worms[worm].x / 512,
                       dat_33706a.worms[worm].y / 512 - 4) == 0
            && sub_12a374(worm, dat_33706a.worms[worm].x / 512,
                          dat_33706a.worms[worm].y / 512 - 8) == 0)
            dat_33706a.worms[worm].y -= 0x800;
        if (dat_33706a.worms[worm].facing == 0)
            dat_33706a.worms[worm].facing = -1;
        dat_33706a.worms[worm].last_facing =
            dat_33706a.worms[worm].facing;
        dat_33706a.worms[worm].speed_x =
            dat_33706a.worms[worm].facing * 486;
        dat_33706a.worms[worm].speed_y = -1023;
        dat_33706a.worms[worm].jump_launched = 1;
        sub_13b472(sub_128021(0, 1) + 32, sub_118357(worm), 255, worm);
    }
}

/* 0x11b2bb: after a step: if the cell map has another worm's bit ahead of this
 * one, at its height, one cell on, or 8 pixels up and one cell on: if the two
 * face the same way (the other's facing of 0 counting as -1) and the spot 3
 * pixels up and four steps on is not solid (off the landscape counts as not
 * solid), moves this worm to a whole pixel and answers -0x10000; else answers
 * -0x20001 if the other worm is not below. Then, if 0x12a374 holds here but not 8 pixels
 * up, it moves the worm 4 pixels up. Returns `result` where no case changes
 * it. */
int sub_11b2bb(int result, int worm)
{
    int x, y, mask, found, direction, other;
    uint16_t *cell;

    x = dat_33706a.worms[worm].x / 512;
    y = dat_33706a.worms[worm].y / 512;
    if (dat_33706a.worms[worm].facing > 0)
        direction = 1;
    else
        direction = -1;
    dat_33706a.cell_mask = (1 << worm) ^ 0xffff;
    mask = dat_33706a.cell_mask;
    cell = dat_196350[y / 2] + x / 2;
    found = mask & (cell[0] | cell[direction * 2]);
    cell = dat_196350[(y - 8) / 2] + x / 2;
    found |= mask & cell[direction * 2];
    if (found != 0) {
        other = 0;
        while ((found & 1) == 0) {
            if (other++ >= 16)
                break;
            found >>= 1;
        }
        dat_33706a.cell_mask = 0;
        if ((dat_33706a.worms[worm].facing
                 == dat_33706a.worms[other].facing
             || (dat_33706a.worms[other].facing == 0 && direction == -1))
            && !SOLID(dat_33706a.worms[worm].facing * 4 + x, y - 3)) {
            dat_33706a.worms[worm].y = y << 9;
            result = -0x10000;
        } else if (dat_33706a.worms[other].y / 512 <= y) {
            result = -0x20001;
        }
        dat_33706a.cell_mask = mask;
        if (sub_12a374(worm, x, y) != 0 && result > -0x20000
            && sub_12a374(worm, x, y - 8) == 0) {
            y -= 4;
            dat_33706a.worms[worm].y = y << 9;
            dat_33706a.worms[worm].speed_y = 0;
        }
    }
    return result;
}

/* 0x11b566: one step of a worm that walks, in `direction` (inferred). Nothing
 * happens while turn_actions_left and retreat_ticks are 0, unless its weapon is
 * 11 or 51. */
void sub_11b566(int worm, int direction)
{
    int x, y, result, out0, out1;

    if (dat_33706a.turn_actions_left != 0 || dat_33706a.worms[worm].weapon == 11
        || dat_33706a.worms[worm].weapon == 51
        || dat_33706a.retreat_ticks != 0) {
        dat_33706a.acted_this_tick = 1;
        x = dat_33706a.worms[worm].x / 512;
        y = dat_33706a.worms[worm].y / 512;
        result = sub_12a346(worm, x, y, &out0, &out1, direction);
        if (worm == dat_33706a.current_worm)
            result = sub_11b2bb(result, worm);
        if (result > -0x20000
            || direction != dat_33706a.worms[worm].facing) {
            dat_33706a.worms[worm].last_facing =
                dat_33706a.worms[worm].facing;
            if (direction != dat_33706a.worms[worm].facing)
                dat_33706a.walk_step_wait = 4;
            if (dat_33706a.walk_step_wait != 0) {
                dat_33706a.walk_step_wait--;
                dat_33706a.worms[worm].anim_frame = 0;
            } else {
                dat_33706a.worms[worm].walk_step = direction * 176;
            }
            dat_33706a.worms[worm].walking = 1;
            dat_33706a.worms[worm].facing = direction;
        }
        if (result <= -0x20000) {
            dat_33706a.worms[worm].draw_x =
                dat_33706a.worms[worm].x;
            dat_33706a.worms[worm].draw_y =
                dat_33706a.worms[worm].y;
        }
    }
}

/* 0x11b6b2: with the right weapon and shot_power at 16, the keys of the up and
 * down arrows (by their scan codes, 0x48 and 0x50) move aim_angle one step
 * within -64 and 64. For weapons 16 and 31 the step then becomes 32, wrapping,
 * with a pause of 8 ticks. */
void sub_11b6b2(void)
{
    int turn;

    if (dat_33706a.aim_step_wait != 0)
        dat_33706a.aim_step_wait--;
    if (dat_33706a.aim_step_wait == 0 && dat_33706a.burst_ticks == 0
        && dat_33706a.shot_power == 16 && dat_33706a.choosing_point == 0
        && (WORM.weapon == 0 || WORM.weapon == 4 || WORM.weapon == 36
            || WORM.weapon == 67 || WORM.weapon == 11
            || WORM.weapon == 54 || WORM.weapon == 16
            || WORM.weapon == 31 || WORM.weapon == 39
            || WORM.weapon == 47 || WORM.weapon == 43
            || WORM.weapon == 6 || WORM.weapon == 56)) {
        turn = 0;
        if (dat_342bd8[0x48] != 0 && dat_33706a.aim_angle < 64) {
            turn = 1;
            dat_33706a.acted_this_tick = 1;
            dat_33706a.aim_angle++;
            sub_1182c7();
            WORM.refresh_ticks = 1;
        }
        if (dat_342bd8[0x50] != 0 && dat_33706a.aim_angle > -64) {
            dat_33706a.acted_this_tick = 1;
            dat_33706a.aim_angle--;
            sub_1182c7();
            turn = -1;
            WORM.refresh_ticks = 1;
        }
        if (WORM.weapon == 16) {
            dat_33706a.aim_step_wait = 8;
            if (turn > 0) {
                if (dat_33706a.aim_angle-- < 32)
                    dat_33706a.aim_angle += 32;
            }
            if (turn < 0) {
                if (dat_33706a.aim_angle++ > -32)
                    dat_33706a.aim_angle -= 32;
            }
        } else if (WORM.weapon == 31) {
            dat_33706a.aim_step_wait = 8;
            if (turn > 0) {
                if (dat_33706a.aim_angle-- < 64)
                    dat_33706a.aim_angle += 32;
            }
            if (turn < 0) {
                if (dat_33706a.aim_angle++ > -64)
                    dat_33706a.aim_angle -= 32;
            }
        }
    }
}

/* 0x11b8a1: while dig_ticks is set, the key of scan code 0x39 sets
 * dig_stop_requested, unless fire_key_held is set. At dig_ticks 1 it ends what
 * the current worm is doing (inferred): moves it to the animation 41 entries
 * on, or for weapon 20 to none, and nudges it as dig_step_y says. */
void sub_11b8a1(void)
{
    if (dat_33706a.dig_ticks == 0)
        return;
    if (dat_342bd8[0x39] != 0 && dat_33706a.fire_key_held == 0)
        dat_33706a.dig_stop_requested = 1;
    if (dat_33706a.dig_ticks != 1)
        return;
    WORM.refresh_ticks = 1;
    if (WORM.weapon == 20) {
        WORM.animation = 0;
        WORM.anim_frame = 0;
        WORM.picture_dx = 0;
        WORM.picture_dy = 0;
    } else {
        WORM.animation = WORM.animation + 41;
        WORM.anim_frame = dat_16e1dc[WORM.animation].first_frame << 4;
        WORM.picture_dx = dat_16e1dc[WORM.animation].offset_x;
        WORM.picture_dy = dat_16e1dc[WORM.animation].offset_y;
    }
    dat_33706a.shot_power = 16;
    dat_33706a.dig_ticks = 0;
    dat_33706a.dig_step_x = 0;
    dat_33706a.turn_actions_left = 0;
    dat_33706a.settle_ticks = 50;
    if (dat_33706a.dig_step_y != 0) {
        if (WORM.weapon == 20) {
            WORM.y -= 0x200;
            WORM.x += WORM.facing << 10;
        } else if (dat_33706a.dig_step_y >= 0) {
            WORM.y -= 0x600;
        }
    }
}

/* 0x11ba43: whether the landscape is solid anywhere on a diagonal of 8 pixels
 * about the point at a quarter of pointer_qx and pointer_qy. */
int sub_11ba43(void)
{
    int x, y, i, px, py, found;

    found = 0;
    x = dat_33706a.pointer_qx / 4 - 2;
    y = dat_33706a.pointer_qy / 4 - 2;
    for (i = 0; i < 8 && !found; i++) {
        py = y + i;
        px = x + i;
        if (py >= 0)
            found = SOLID(px, py);
    }
    return found;
}

/* 0x11bafe: one tick of weapon 22, the teleport: runs the countdowns
 * teleport_out_ticks and teleport_in_ticks, and starts it once the team has one
 * in stock, dat_3354e0 is set and the point chosen is clear. */
void sub_11bafe(void)
{
    if (dat_33706a.teleport_out_ticks != 0) {
        if (--dat_33706a.teleport_out_ticks == 0)
            WORM.animation = 23;
        else if (dat_33706a.teleport_out_ticks == 12)
            sub_13b472(18, sub_118357(dat_33706a.current_worm), 255,
                       dat_33706a.current_worm);
    }
    if (dat_33706a.teleport_in_ticks != 0 && --dat_33706a.teleport_in_ticks == 0) {
        WORM.animation = 24;
        WORM.speed_y = 0x300;
        dat_33706a.turn_actions_left = 0;
        dat_33706a.settle_ticks = 1600;
        sub_13b472(18, sub_118357(dat_33706a.current_worm), 255,
                   dat_33706a.current_worm);
    }
    if (dat_33706a.one_shot_used == 0
        && dat_33706a.stock[dat_33706a.current_worm / 4 * 22
                                 + dat_33706a.stock_index] != 0
        && dat_3354e0 != 0 && dat_3354e8 == 0 && dat_16dd67 == 0
        && WORM.weapon == 22 && !sub_11ba43()) {
        dat_33706a.one_shot_used = 1;
        sub_119612();
        sub_118323();
        sub_1182c7();
        dat_33706a.shot_power = 17;
        dat_33706a.turn_clock_stopped = 1;
        dat_33706a.choosing_point = 0;
        dat_33706a.idle_ticks = 500;
        WORM.anim_frame = 0;
        WORM.animation = 0;
        WORM.moved_this_turn = 1;
        WORM.anim_frame = 0;
        dat_33706a.teleport_out_ticks = 75;
        sub_119661();
        sub_11a21b(dat_33706a.weapon_line);
        sub_11a326(dat_33706a.weapon_line);
        sub_13b472(49, sub_118357(dat_33706a.current_worm), 255,
                   dat_33706a.current_worm);
    }
}

/* 0x11bd19: the same for weapon 38, after the countdown airstrike_wait. */
void sub_11bd19(void)
{
    if (dat_33706a.airstrike_wait != 0 && --dat_33706a.airstrike_wait == 0) {
        dat_33706a.turn_actions_left = 0;
        sub_12b62c();
    }
    if (dat_33706a.one_shot_used == 0 && dat_3354e0 != 0 && dat_3354e8 == 0
        && dat_16dd67 == 0 && WORM.weapon == 38
        && dat_33706a.stock[dat_33706a.current_worm / 4 * 22
                                 + dat_33706a.stock_index] != 0) {
        dat_33706a.one_shot_used = 1;
        sub_13b472(66, sub_118357(dat_33706a.current_worm), 255,
                   dat_33706a.current_worm);
        sub_1182c7();
        dat_33706a.turn_clock_stopped = 1;
        dat_33706a.shot_power = 16;
        dat_33706a.choosing_point = 0;
        dat_33706a.idle_ticks = 500;
        dat_33706a.airstrike_wait = 1;
        dat_33706a.airstrike_started = 1;
        WORM.anim_frame = 0;
        sub_119661();
        sub_11a21b(dat_33706a.weapon_line);
        sub_11a326(dat_33706a.weapon_line);
        sub_118323();
    }
}

/* 0x11be4d: with weapon 43 and choosing_point set, once dat_3354e0 is: takes
 * the point at a quarter of pointer_qx and pointer_qy as the target
 * (inferred). */
void sub_11be4d(void)
{
    if (dat_3354e0 != 0 && dat_3354e8 == 0 && WORM.weapon == 43
        && dat_33706a.choosing_point != 0) {
        sub_119612();
        sub_1182c7();
        dat_33706a.shot_power = 16;
        dat_33706a.homing_target_set = 1;
        dat_33706a.homing_target_x = dat_33706a.pointer_qx / 4;
        dat_33706a.homing_target_y = dat_33706a.pointer_qy / 4 - 2;
        dat_33706a.idle_ticks = 500;
        dat_33706a.choosing_point = 0;
    }
}

/* 0x11beed: moves a three-way blink on: clears label_hidden of every worm, or
 * sets it, or sets it for all but the current worm's team, and waits 12
 * ticks. */
void sub_11beed(void)
{
    int i, first;

    dat_33706a.blink_phase = (dat_33706a.blink_phase + 1) % 3;
    if (dat_33706a.blink_phase == 0) {
        for (i = 0; i < 16; i++)
            dat_33706a.worms[i].label_hidden = 0;
    } else if (dat_33706a.blink_phase == 1) {
        for (i = 0; i < 16; i++)
            dat_33706a.worms[i].label_hidden = 1;
        first = dat_33706a.current_worm & ~3;
        for (i = first; i < first + 4; i++)
            dat_33706a.worms[i].label_hidden = 0;
    } else if (dat_33706a.blink_phase == 2) {
        for (i = 0; i < 16; i++)
            dat_33706a.worms[i].label_hidden = 1;
    }
    dat_33706a.settle_ticks = 12;
}

/* 0x11bfa1: one tick of the current worm's turn under the player's hands: the
 * clock and the countdowns, the keys that move, aim, fire, jump (Enter) and
 * pass the view on (Alt with M, inferred). */
void sub_11bfa1(void)
{
    int worm, sound, team, i;

    if ((dat_33706a.turn_ticks_left == 0 && dat_33706a.settle_ticks == 0
         && dat_33706a.time_out_handled != 0)
        || (dat_33706a.turn_actions_left == 0 && dat_33706a.settle_ticks == 0))
        sub_119182();
    if (dat_33706a.turn_ticks_left != 0 && dat_33706a.turn_ticks_left <= 300
        && dat_33706a.turn_ticks_left % 50 == 0 && dat_33706a.turn_clock_stopped == 0)
        sub_13b472(30, sub_118357(dat_33706a.current_worm), 255,
                   dat_33706a.current_worm);
    worm = dat_33706a.current_worm;
    if (dat_33706a.worms[worm].jump_phase != 0)
        sub_11b1ae(worm);
    if (dat_33706a.retreat_ticks != 0) {
        dat_33706a.turn_actions_left = 1;
        dat_33706a.controls_locked = 0;
        dat_342bd8[0x39] = 0;
        dat_172208 = 1;
        if (--dat_33706a.retreat_ticks == 0) {
            dat_33706a.turn_actions_left = 0;
            dat_33706a.controls_locked = 1;
        }
    }
    if (dat_33706a.controls_locked == 0) {
        dat_33706a.acted_this_tick = 0;
        if (dat_33706a.turn_ticks_left == 0 && dat_33706a.settle_ticks == 0
            && dat_33706a.time_out_handled == 0) {
            dat_33706a.turn_clock_stopped = 1;
            dat_33706a.controls_locked = 1;
            sub_11a30c(dat_16414c, 0, 50);
            dat_33706a.settle_ticks = 50;
            dat_33706a.time_out_handled = 1;
            dat_33706a.placing_girder = 0;
            sub_13b472(45, sub_118357(dat_33706a.current_worm), 255,
                       dat_33706a.current_worm);
        }
        if (dat_1719c0 == 70)
            dat_33706a.turn_ticks_left = 3549;
        sub_11b8a1();
        sub_11bafe();
        sub_11bd19();
        sub_11be4d();
        if (dat_33706a.bungee_state == 1
            && dat_33706a.stock[dat_33706a.current_team * 22
                                     + dat_33706a.stock_index] != 0)
            sub_134a2f();
        if (dat_342bd8[0x53] != 0 && dat_33706a.settle_ticks == 0)
            sub_11beed();
        if (dat_342bd8[0x39] == 0)
            dat_33706a.fire_key_held = 0;
        if (dat_342bd8[0x2e] != 0)
            sub_119612();
        if (dat_33706a.worms[worm].weapon == 38
            || dat_33706a.worms[worm].weapon == 22)
            dat_342bd8[0x39] = 0;
        if (dat_33706a.worms[worm].animation == 15
            || (dat_33706a.worms[worm].animation == 0
                && dat_33706a.worms[worm].jump_phase == 0)) {
            if (dat_33706a.turn_actions_left != 0 && dat_33706a.turn_ticks_left > 150
                && dat_33706a.idle_ticks-- <= 0
                && dat_33706a.worms[worm].jump_phase == 0) {
                dat_33706a.worms[worm].animation = 15;
                dat_33706a.worms[worm].anim_frame = 0;
                dat_33706a.idle_ticks = 500;
            }
            if (dat_342bd8[0x39] != 0 && dat_33706a.end_turn_choice != 0)
                sub_11969a();
            if (dat_342bd8[0x39] != 0)
                sub_1182c7();
            if (dat_342bd8[0x39] != 0
                && dat_33706a.worms[worm].facing != 0
                && dat_33706a.turn_actions_left != 0
                && (dat_33706a.stock[worm / 4 * 22 + dat_33706a.stock_index]
                        != 0
                    || dat_33706a.worms[worm].weapon == 52
                    || dat_33706a.shotgun_paid != 0)
                && dat_33706a.placing_girder == 0 && dat_33706a.turn_ticks_left > 2
                && dat_33706a.teleport_out_ticks == 0 && dat_33706a.teleport_in_ticks == 0
                && abs(dat_33706a.worms[worm].speed_y) < 256) {
                WORM.refresh_ticks = 1;
                dat_33706a.fire_key_held = 1;
                dat_33706a.turn_clock_stopped = 1;
                if (dat_33706a.worms[worm].weapon == 43) {
                    if (dat_33706a.homing_target_x != 0) {
                        dat_33706a.acted_this_tick = 1;
                        dat_33706a.settle_ticks = 50;
                        dat_33706a.shot_power += 2;
                    } else {
                        dat_33706a.turn_clock_stopped = 0;
                    }
                } else {
                    dat_33706a.acted_this_tick = 1;
                    dat_33706a.settle_ticks = 50;
                    if (dat_33706a.shot_power == 16
                        && (dat_33706a.worms[worm].weapon == 0
                            || dat_33706a.worms[worm].weapon == 43
                            || dat_33706a.worms[worm].weapon == 4
                            || dat_33706a.worms[worm].weapon == 36
                            || dat_33706a.worms[worm].weapon == 67
                            || dat_33706a.worms[worm].weapon == 54)) {
                        /* One of three sounds; no other value comes back. */
                        switch (sub_128021(0, 2)) {
                        case 0:
                            sound = 51;
                            break;
                        case 1:
                            sound = 22;
                            break;
                        case 2:
                            sound = 58;
                            break;
                        }
                        sub_13b472(sound, sub_118357(dat_33706a.current_worm), 255,
                                   dat_33706a.current_worm);
                    }
                    dat_33706a.shot_power += 2;
                    if (dat_33706a.worms[worm].weapon == 6
                        || dat_33706a.worms[worm].weapon == 34
                        || dat_33706a.worms[worm].weapon == 25
                        || dat_33706a.worms[worm].weapon == 31
                        || dat_33706a.worms[worm].weapon == 51
                        || dat_33706a.worms[worm].weapon == 47
                        || dat_33706a.worms[worm].weapon == 52
                        || dat_33706a.worms[worm].weapon == 16
                        || dat_33706a.worms[worm].weapon == 20
                        || dat_33706a.worms[worm].weapon == 56
                        || dat_33706a.worms[worm].weapon == 62
                        || dat_33706a.worms[worm].weapon == 39) {
                        dat_33706a.shot_power = 17;
                        dat_342bd8[0x39] = 0;
                    }
                }
            }
            if (dat_33706a.bungee_state != 0) {
                dat_33706a.shot_power = 16;
                dat_342bd8[0x39] = 0;
                dat_33706a.turn_clock_stopped = 0;
            } else if ((dat_33706a.one_shot_used == 0 && dat_33706a.shot_power != 16
                        && dat_342bd8[0x39] == 0)
                       || dat_33706a.shot_power > 150) {
                sub_11994a();
                dat_342bd8[0x1c] = 0;
            }
            if (dat_33706a.turn_actions_left != 0
                && (dat_33706a.acted_this_turn == 0 || dat_33706a.retreat_ticks == 0)) {
                sub_11b6b2();
                if (dat_33706a.weapon_locked == 0 && dat_33706a.shot_power == 16)
                    sub_11aa26();
            }
            dat_33706a.worms[worm].walk_step = 0;
            dat_33706a.worms[worm].walking = 0;
            if (dat_342bd8[0x4b] != 0 || dat_342bd8[0x4d] != 0)
                dat_33706a.sight_hidden = 1;
            if (dat_33706a.worms[worm].speed_y <= 0x200
                && dat_33706a.worms[worm].speed_y >= 0
                && dat_33706a.turn_actions_left != 0 && dat_33706a.turn_ticks_left != 0
                && dat_33706a.fire_key_held == 0 && dat_33706a.teleport_out_ticks == 0
                && dat_33706a.teleport_in_ticks == 0 && dat_33706a.choosing_point == 0) {
                if (dat_342bd8[0x4b] != 0
                    && dat_33706a.worms[worm].jump_phase == 0)
                    sub_11b566(worm, -1);
                if (dat_342bd8[0x4d] != 0
                    && dat_33706a.worms[worm].jump_phase == 0)
                    sub_11b566(worm, 1);
                if (dat_342bd8[0x1c] != 0
                    && dat_33706a.worms[worm].speed_y == 0
                    && dat_33706a.worms[worm].jump_phase == 0
                    && dat_33706a.worms[worm].thrown == 0
                    && sub_12a374(worm,
                                  dat_33706a.worms[worm].x / 512,
                                  dat_33706a.worms[worm].y / 512 + 1)
                           != 0
                    && dat_342bd8[0x39] == 0) {
                    dat_33706a.acted_this_tick = 1;
                    dat_33706a.jump_stall_ticks = 0;
                    dat_33706a.worms[worm].jump_phase = 0x92;
                    dat_33706a.worms[worm].walk_step = 0;
                    sub_1182c7();
                }
                dat_33706a.cell_mask = 0xffff;
            }
            if (dat_171b7c != 0 && dat_33706a.acted_this_turn == 0
                && dat_342bd8[0x38] != 0 && dat_342bd8[0x32] != 0
                && dat_16f6d4 == 0 && dat_1726d4 == 0) {
                team = dat_33706a.current_team;
                i = 0;
                do {
                    sub_118bed();
                    WORM.moved_this_turn = 0;
                } while (team != dat_33706a.current_team && i++ < 16);
                dat_33706a.acted_this_tick = 0;
                sub_119612();
                dat_16f6d4 = 25;
            }
        }
        if (dat_33706a.acted_this_tick != 0) {
            if (dat_33706a.retreat_ticks != 0)
                dat_172250 = 25;
            dat_33706a.acted_this_turn = 1;
            dat_33706a.worms[worm].moved_this_turn = 1;
            dat_33706a.idle_ticks = 500;
            if (dat_33706a.worms[worm].animation == 15) {
                dat_33706a.worms[worm].animation = 0;
                dat_33706a.worms[worm].anim_frame = 0;
            }
        }
        if (dat_16f6d4 != 0)
            dat_16f6d4--;
    } else {
        WORM.walking = 0;
    }
}

/* 0x11c78b: a worm that was thrown (thrown set, moving sideways) hits
 * another whose cell is its own, two to a side or four up in the cell map: if
 * that one is at rest it is sent flying at the same speed, with a sound.
 * Returns whether it met one. */
int sub_11c78b(int worm)
{
    uint16_t (*row)[480];
    int column, found, other, hit;

    hit = 0;
    if (dat_33706a.kamikaze_flying == 0 && dat_33706a.worms[worm].thrown != 0
        && dat_33706a.worms[worm].speed_x != 0) {
        dat_33706a.cell_mask = (1 << worm) ^ 0xffff;
        row = &dat_196350[dat_33706a.worms[worm].y / 512 / 2];
        column = dat_33706a.worms[worm].x / 512 / 2;
        found = (row[0][column] & dat_33706a.cell_mask) | (row[0][column - 2] & dat_33706a.cell_mask)
                | (row[-4][column] & dat_33706a.cell_mask) | (row[0][column + 2] & dat_33706a.cell_mask);
        if (found != 0) {
            other = 0;
            while ((found & 1) == 0) {
                if (other++ >= 16)
                    break;
                found >>= 1;
            }
            hit = 1;
            if (dat_33706a.worms[other].speed_x == 0
                && dat_33706a.worms[other].speed_y == 0
                && dat_33706a.worms[other].animation == 0) {
                dat_33706a.worms[other].speed_x =
                    dat_33706a.worms[worm].speed_x;
                dat_33706a.worms[other].speed_y = 0;
                dat_33706a.worms[other].thrown = 1;
                dat_33706a.worms[other].jump_phase = 0;
                if (dat_33706a.worms[worm].speed_x > 0)
                    dat_33706a.worms[other].facing = 1;
                else
                    dat_33706a.worms[other].facing = -1;
                dat_33706a.worms[other].last_facing =
                    dat_33706a.worms[other].facing;
                sub_13b472(sub_128021(0, 2) + 6, sub_118357(worm), 255, worm);
            }
        }
    }
    return hit;
}

/* 0x11c928 */
void sub_11c928(int worm)
{
    dat_33706a.worms[worm].jump_launched = 0;
    dat_33706a.worms[worm].anim_frame = 0;
    dat_33706a.worms[worm].refresh_ticks = 1;
    dat_33706a.worms[worm].animation = 0;
    dat_33706a.worms[worm].jump_phase = 0;
    dat_33706a.worms[worm].speed_x = 0;
}

/* 0x11c95e */
void sub_11c95e(int worm)
{
    dat_33706a.worms[worm].animation = 30;
    dat_33706a.worms[worm].anim_frame = 0;
    dat_33706a.worms[worm].speed_x = 0;
}

/* 0x11c982 */
void sub_11c982(int worm)
{
    dat_33706a.worms[worm].thrown = 0;
    dat_33706a.worms[worm].speed_x = 0;
    dat_33706a.worms[worm].speed_y = 0;
    dat_33706a.worms[worm].ground_slope = 0;
    dat_33706a.worms[worm].animation = 12;
    dat_33706a.worms[worm].anim_frame = 0;
}

/* 0x11c9b8 */
void sub_11c9b8(int worm)
{
    dat_33706a.worms[worm].speed_x = 0;
    dat_33706a.worms[worm].speed_y = 0;
    dat_33706a.worms[worm].jump_phase = 0;
    dat_33706a.worms[worm].animation = 14;
    dat_33706a.worms[worm].anim_frame = 0;
    sub_13b472(25, sub_118357(worm), 255, worm);
}

/* 0x11ca06 */
void sub_11ca06(int worm)
{
    dat_33706a.worms[worm].speed_x = 0;
    dat_33706a.worms[worm].speed_y = 0;
    dat_33706a.worms[worm].thrown = 0;
    dat_33706a.worms[worm].animation = 13;
    dat_33706a.worms[worm].anim_frame = 0;
    sub_13b472(20, sub_118357(worm), 255, worm);
}

/* 0x11ca4c: what a flying worm at (x, y) in pixels does about the landscape:
 * it grunts when it starts up against a ceiling, bounces off a wall, and with
 * `landed` set comes down, leaving its body drawn into the landscape if it was
 * thrown and is slow. It then stops or slows the slides. The abs() around a
 * comparison is the original's. */
void sub_11ca4c(int worm, int landed, int x, int y)
{
    int column, bounced;

    sub_11c78b(worm);
    bounced = 0;
    dat_33706a.cell_mask = 0;
    if (SOLID(x, y - 8) && dat_33706a.worms[worm].speed_y < 0) {
        if (dat_33706a.fire_punch_used == 0)
            dat_33706a.worms[worm].speed_y =
                -dat_33706a.worms[worm].speed_y;
        if (abs(dat_33706a.worms[worm].speed_y > 64))
            sub_13b472(sub_128021(0, 2) + 3, sub_118357(worm), 255, worm);
    }
    if ((SOLID(x - 3, y - 4)
         && dat_33706a.worms[worm].speed_x < 0)
        || (SOLID(x + 4, y - 4)
            && dat_33706a.worms[worm].speed_x > 0)) {
        bounced = 1;
        dat_33706a.worms[worm].speed_x =
            -dat_33706a.worms[worm].speed_x * 60 / 100;
        dat_33706a.worms[worm].x =
            (x << 9) | (dat_33706a.worms[worm].x & 0x1ff);
        if (dat_33706a.worms[worm].thrown != 0) {
            dat_33706a.worms[worm].facing =
                -dat_33706a.worms[worm].facing;
            dat_33706a.worms[worm].last_facing =
                dat_33706a.worms[worm].facing;
        }
    }
    if (landed != 0) {
        bounced = 1;
        if (dat_33706a.worms[worm].jump_phase != 0
            && dat_33706a.worms[worm].speed_y > 0x600)
            sub_11c9b8(worm);
        if (dat_33706a.worms[worm].thrown != 0) {
            if (dat_33706a.worms[worm].facing > 0)
                column = dat_33706a.worms[worm].draw_x / 512 - 13
                         - dat_33706a.worms[worm].picture_dx;
            else
                column = dat_33706a.worms[worm].picture_dx
                         + (dat_33706a.worms[worm].draw_x / 512 - 3);
            sub_12f526(dat_33706a.worms[worm].picture, dat_2addb0, column,
                       dat_33706a.worms[worm].picture_dy
                           + (dat_33706a.worms[worm].draw_y / 512 - 12),
                       16, 16, 320, 960);
            if (abs(dat_33706a.worms[worm].speed_x) < 256
                && dat_33706a.worms[worm].speed_y > 0x700) {
                sub_11ca06(worm);
            } else {
                if (dat_33706a.worms[worm].speed_y > 0x200)
                    sub_13b472(sub_128021(0, 2) + 3, sub_118357(worm), 255,
                               worm);
                if (dat_16ddb3 != 0)
                    dat_33706a.worms[worm].bounce_roll = 1;
            }
        }
        if (dat_33706a.worms[worm].animation == 29)
            sub_11c95e(worm);
        dat_33706a.worms[worm].speed_y = 0;
        dat_33706a.worms[worm].y =
            (y << 9) | (dat_33706a.worms[worm].y & 0x1ff);
    }
    if (dat_33706a.worms[worm].jump_phase != 0) {
        if (dat_33706a.worms[worm].speed_x == 0
            || dat_33706a.worms[worm].speed_y == 0)
            dat_33706a.jump_stall_ticks++;
        if ((abs(dat_33706a.worms[worm].speed_x) < 0x380
             && dat_33706a.worms[worm].speed_y == 0)
            || dat_33706a.jump_stall_ticks > 4)
            sub_11c928(worm);
    }
    if (dat_33706a.worms[worm].thrown != 0) {
        if ((SOLID(x, y) || SOLID(x, y + 1) || bounced != 0)
            && abs(dat_33706a.worms[worm].speed_x) < 102
            && abs(dat_33706a.worms[worm].speed_y) < 102)
            sub_11c982(worm);
    }
    if (dat_33706a.worms[worm].speed_y == 0)
        dat_33706a.worms[worm].speed_x =
            dat_33706a.worms[worm].speed_x * dat_33706a.ground_friction / 256;
}

/* 0x11cfe9: one tick of the worms' movement. One worm a tick, in turn, falls
 * if nothing is under it, and the current one if it is at rest. Then every
 * worm that is moving moves: it is lifted out of the landscape, falls, flies
 * by 0x12a406 or 0x12b02a, and is taken out if it has left the landscape. */
void sub_11cfe9(void)
{
    int x;
    int y;
    int old_x;
    int worm;
    int old_y;
    int hit;
    int out1;
    int out0;

    dat_33706a.cell_mask = 0;
    dat_33706a.fall_check_worm++;
    dat_33706a.fall_check_worm &= 15;
    worm = dat_33706a.fall_check_worm;
    if (worm != dat_33706a.current_worm
        && dat_33706a.worms[worm].x != 0
        && dat_33706a.worms[worm].thrown == 0
        && !SOLID(dat_33706a.worms[dat_33706a.fall_check_worm].x / 512,
                  dat_33706a.worms[dat_33706a.fall_check_worm].y
                      / 512)) {
        dat_33706a.worms[dat_33706a.fall_check_worm].speed_y += 0x200;
    } else if (worm == dat_33706a.current_worm && WORM.x != 0
               && WORM.thrown == 0 && WORM.speed_y == 0
               && WORM.walking == 0 && WORM.jump_phase == 0
               && !SOLID(
                   dat_33706a.worms[dat_33706a.fall_check_worm].x / 512,
                   dat_33706a.worms[dat_33706a.fall_check_worm].y
                       / 512)) {
        dat_33706a.worms[dat_33706a.fall_check_worm].speed_y += 0x80;
    }
    for (worm = 0; worm < 16; worm++) {
        if (dat_33706a.worms[worm].x != 0
            && (dat_33706a.worms[worm].speed_x != 0
                || dat_33706a.worms[worm].speed_y != 0
                || dat_33706a.worms[worm].walk_step != 0
                || dat_33706a.worms[worm].animation != 0
                || dat_33706a.worms[worm].jump_launched != 0
                || dat_33706a.worms[worm].thrown != 0)) {
            if (dat_33706a.worms[worm].walk_step != 0
                || dat_33706a.worms[worm].speed_x != 0
                || dat_33706a.worms[worm].thrown != 0
                || dat_33706a.worms[worm].animation != 0)
                dat_33706a.worms[worm].label_hidden = 1;
            dat_33706a.worms[worm].x +=
                dat_33706a.worms[worm].walk_step;
            dat_33706a.worms[worm].walk_step = 0;
            if (worm == dat_33706a.current_worm && dat_33706a.dig_ticks != 0
                && dat_33706a.worms[worm].weapon == 20
                && !SOLID(dat_33706a.worms[worm].x / 512,
                          dat_33706a.worms[worm].y / 512 + 5)) {
                if (dat_33706a.drill_piece_phase++ % 3 == 0)
                    sub_11e41c(worm);
                dat_33706a.worms[worm].y += 0x400;
            }
            if (worm != dat_33706a.current_worm
                || (dat_33706a.dig_ticks == 0 && dat_33706a.teleport_in_ticks == 0
                    && dat_33706a.worms[worm].animation != 24
                    && dat_33706a.kamikaze_flying == 0)) {
                x = dat_33706a.worms[worm].x / 512;
                y = dat_33706a.worms[worm].y / 512;
                if (y > 8) {
                    while (dat_2addb0[y * 960 + x] != 128) {
                        y--;
                        dat_33706a.worms[worm].y = y << 9;
                        dat_33706a.worms[worm].speed_y = 0;
                    }
                }
                dat_33706a.worms[worm].x +=
                    dat_33706a.worms[worm].speed_x;
                dat_33706a.worms[worm].y +=
                    dat_33706a.worms[worm].speed_y;
                dat_33706a.cell_mask = 0;
                old_x = x;
                old_y = y;
                if (!SOLID(x, y + 1) || y < 8)
                    dat_33706a.worms[worm].speed_y +=
                        dat_33706a.gravity;
                x = dat_33706a.worms[worm].x / 512;
                y = dat_33706a.worms[worm].y / 512;
                if (dat_33706a.kamikaze_flying == 0) {
                    if (worm == dat_33706a.current_worm
                        && dat_33706a.worms[worm].jump_phase != 0
                        && dat_33706a.worms[worm].speed_y < 0)
                        hit = sub_12b02a(&x, &y, old_x, old_y, &out1, &out0);
                    else
                        hit = sub_12a406(worm, &x, &y, old_x, old_y, &out1,
                                         &out0);
                    dat_33706a.cell_mask = 0;
                } else {
                    hit = sub_12b02a(&x, &y, old_x, old_y, &out1, &out0);
                }
                if (y > 8
                    && (worm != dat_33706a.current_worm
                        || dat_33706a.fire_punch_rising == 0
                        || dat_33706a.worms[worm].speed_y >= 0))
                    sub_11ca4c(worm, hit, x, y);
                if (dat_33706a.worms[worm].jump_phase > 65) {
                    dat_33706a.worms[worm].y = y << 9;
                    dat_33706a.worms[worm].speed_y = 0;
                }
                if (dat_33706a.worms[worm].speed_y > 0x800) {
                    if (worm == dat_33706a.current_worm
                        && dat_33706a.released_from_line == 0) {
                        dat_33706a.turn_actions_left = 0;
                        if (dat_171b8c != 0 && dat_33706a.fall_damage_done == 0) {
                            dat_33706a.fall_damage_done = 1;
                            sub_11f494(worm,
                                       dat_33706a.worms[worm].speed_y
                                               / 512
                                           + sub_128021(-1, 2));
                        }
                    }
                    dat_33706a.worms[worm].thrown = 1;
                    dat_33706a.worms[worm].jump_phase = 0;
                }
                if (worm == dat_33706a.current_worm && hit != 0)
                    dat_33706a.released_from_line = 0;
                if (dat_33706a.worms[worm].x < 0
                    || dat_33706a.worms[worm].x > 960 * 512
                    || y > 382) {
                    dat_16f6bc++;
                    sub_11849f(worm);
                }
            }
        }
    }
}

/* 0x11d67a: puts a worm's picture back when a move ends, and returns a number
 * the cases leave in one local. With animation at 10 the worm is first drawn
 * out and its position cleared. With dat_171b80 set, a weapon whose picture
 * was in its last stage starts retreat_ticks. */
int sub_11d67a(int worm)
{
    int n, old, found;

    if (dat_33706a.worms[worm].animation == 10) {
        if (dat_33706a.worms[worm].facing > 0)
            n = -8;
        else
            n = 2;
        sub_12b335(dat_33706a.worms[worm].x - ((n + 12) << 9),
                   dat_33706a.worms[worm].y - 0x3000, 25, 30, 10);
        if ((uint32_t)dat_33706a.worms[worm].x < 960 * 512
            && dat_33706a.worms[worm].y < 382 * 512)
            sub_130edd(dat_33706a.worms[worm].x,
                       dat_33706a.worms[worm].y, worm);
        dat_33706a.worms[worm].x = 0;
    }
    dat_33706a.worms[worm].refresh_ticks = 2;
    if (dat_33706a.dig_ticks != 0
        && (dat_33706a.worms[worm].weapon == 16
            || dat_33706a.worms[worm].weapon == 20)) {
        if (dat_33706a.dig_stop_requested != 0)
            dat_33706a.dig_ticks = 1;
        else
            dat_33706a.dig_ticks--;
        n = dat_33706a.worms[worm].animation;
        dat_33706a.worms[worm].anim_frame = (dat_16e1dc[n].first_frame + 6)
                                               << 4;
        dat_33706a.worms[worm].y += dat_33706a.dig_step_y;
        if (dat_33706a.worms[worm].facing == 1)
            dat_33706a.worms[worm].x += dat_33706a.dig_step_x;
        else
            dat_33706a.worms[worm].x -= dat_33706a.dig_step_x;
        dat_33706a.worms[worm].draw_x =
            dat_33706a.worms[worm].x;
        dat_33706a.worms[worm].draw_y =
            dat_33706a.worms[worm].y;
    } else if (dat_33706a.worms[worm].animation >= 25
               && dat_33706a.worms[worm].animation <= 29) {
        if (dat_33706a.worms[worm].speed_y < -102)
            n = 27;
        if (abs(dat_33706a.worms[worm].speed_y) <= 102)
            n = 28;
        if (dat_33706a.worms[worm].speed_y > 102)
            n = 29;
        dat_33706a.worms[worm].animation = n;
        dat_33706a.worms[worm].anim_frame = dat_16e1dc[n].first_frame << 4;
    } else {
        old = dat_33706a.worms[worm].animation;
        dat_33706a.worms[worm].animation = 0;
        n = dat_33706a.worms[worm].weapon;
        dat_33706a.worms[worm].picture_dx = dat_16e1dc[n].offset_x;
        dat_33706a.worms[worm].picture_dy = dat_16e1dc[n].offset_y;
        dat_33706a.worms[worm].anim_frame = dat_16e1dc[n].first_frame << 4;
        if (dat_171b80 != 0) {
            found = 0;
            switch ((unsigned)n) {
            case 0:
                if (old >= 1 && old <= 3)
                    found = 1;
                break;
            case 43:
                if (old >= 44 && old <= 46)
                    found = 1;
                break;
            case 4:
                if (old == 5)
                    found = 1;
                break;
            case 36:
                if (old == 37)
                    found = 1;
                break;
            case 54:
                if (old == 55)
                    found = 1;
                break;
            case 67:
                if (old == 68)
                    found = 1;
                break;
            case 25:
                if (old == 30)
                    found = 1;
                break;
            case 34:
                if (old == 35)
                    found = 1;
                break;
            case 39:
                if (old >= 40 && old <= 42)
                    found = 1;
                break;
            }
            if (found != 0) {
                dat_33706a.settle_ticks = 50;
                dat_33706a.retreat_ticks = dat_171b80 * 50;
            }
        }
    }
    return n;
}

/* 0x11d980: the sprite of a worm in flight, and its offset from the worm in
 * picture_dx and picture_dy: rolling if it was thrown, somersaulting after a
 * jump otherwise (the pictures' meaning inferred). */
int sub_11d980(int worm)
{
    int frame;

    dat_33706a.settle_ticks = 50;
    if (dat_33706a.worms[worm].thrown != 0) {
        dat_33706a.worms[worm].jump_phase = 0;
        if (dat_33706a.worms[worm].bounce_roll != 0) {
            dat_33706a.worms[worm].anim_frame =
                (dat_33706a.worms[worm].anim_frame + 2) & 63;
            frame = dat_33706a.worms[worm].anim_frame / 16 + 311;
            dat_33706a.worms[worm].picture_dx = -4;
            dat_33706a.worms[worm].picture_dy = -2;
        } else {
            dat_33706a.worms[worm].anim_frame =
                (dat_33706a.worms[worm].anim_frame + 4) & 127;
            frame = dat_33706a.worms[worm].anim_frame / 16 + 303;
            dat_33706a.worms[worm].picture_dx = -4;
            dat_33706a.worms[worm].picture_dy = -2;
        }
    } else {
        dat_33706a.worms[worm].jump_phase -= 4;
        if (dat_33706a.worms[worm].jump_phase <= 1)
            dat_33706a.worms[worm].jump_phase += 64;
        frame = 9 - (dat_33706a.worms[worm].jump_phase - 1) / 16 + 530;
        dat_33706a.worms[worm].picture_dx = -3;
        dat_33706a.worms[worm].picture_dy = 0;
    }
    return frame;
}

/* 0x11da8d: returns what it puts in aim_animation, or 0 for a weapon
 * without. */
int sub_11da8d(int worm)
{
    int sprite;

    sprite = 0;
    switch ((unsigned)dat_33706a.worms[worm].weapon) {
    case 0:
        if (dat_33706a.aim_angle > 16)
            sprite = 3;
        else if (dat_33706a.aim_angle < -16)
            sprite = 2;
        else
            sprite = 1;
        dat_33706a.worms[worm].aim_animation = sprite;
        break;
    case 43:
        if (dat_33706a.aim_angle > 16)
            sprite = 46;
        else if (dat_33706a.aim_angle < -16)
            sprite = 45;
        else
            sprite = 44;
        dat_33706a.worms[worm].aim_animation = sprite;
        break;
    case 6:
        if (dat_33706a.aim_angle > 16)
            sprite = 9;
        else if (dat_33706a.aim_angle < -16)
            sprite = 8;
        else
            sprite = 7;
        dat_33706a.worms[worm].aim_animation = sprite;
        break;
    case 39:
        if (dat_33706a.aim_angle > 16)
            sprite = 42;
        else if (dat_33706a.aim_angle < -16)
            sprite = 41;
        else
            sprite = 40;
        dat_33706a.worms[worm].aim_animation = sprite;
        break;
    case 47:
        if (dat_33706a.aim_angle > 16)
            sprite = 50;
        else if (dat_33706a.aim_angle < -16)
            sprite = 49;
        else
            sprite = 48;
        dat_33706a.worms[worm].aim_animation = sprite;
        break;
    case 16:
        sprite = 17;
        if (dat_33706a.dig_step_x != 0) {
            if (dat_33706a.aim_angle > 16)
                sprite = 19;
            else if (dat_33706a.aim_angle < -16)
                sprite = 18;
        }
        dat_33706a.worms[worm].aim_animation = sprite;
        break;
    }
    return sprite;
}

/* 0x11dbf1: fills in entry n of the table at 0x16e1dc, and the offsets at
 * 0x16f6dc, for an aim in the direction of (dx, dy): sideways, up, down or
 * diagonal, in the mirrored sheet for a negative dx. */
void sub_11dbf1(int n, int dx, int dy)
{
    int picture, offset_x, offset_y, part;

    if (dx != 0 && dy == 0) {
        picture = 0x37e;
        if (dx > 0)
            offset_x = -7;
        else
            offset_x = -11;
        part = 32;
        offset_y = 0;
        dat_16f6dc = 0;
        dat_16f6e0 = -2;
        dat_16f6e4 = 0;
        dat_16f6e8 = 0;
    } else if (dx == 0 && dy != 0) {
        if (dy > 0) {
            picture = 0x380;
            if (WORM.facing == -1)
                offset_x = 2;
            else
                offset_x = 0;
            offset_y = -9;
            part = 64;
            dat_16f6dc = -5;
            dat_16f6e0 = -2;
            dat_16f6e4 = -14;
            dat_16f6e8 = 6;
        } else {
            picture = 0x37c;
            offset_x = 3;
            offset_y = 10;
            part = 0;
            dat_16f6dc = -4;
            dat_16f6e0 = -2;
            dat_16f6e4 = -11;
            dat_16f6e8 = -4;
        }
    } else if (dx != 0 && dy != 0) {
        if (dy > 0) {
            picture = 0x37f;
            if (dx > 0) {
                dat_16f6e4 = -2;
                offset_x = -1;
            } else {
                offset_x = -5;
                dat_16f6e4 = -6;
            }
            offset_y = -3;
            part = 48;
            dat_16f6dc = 0;
            dat_16f6e0 = 0;
            dat_16f6e8 = 10;
        } else {
            picture = 0x37d;
            if (dx > 0) {
                offset_x = -2;
                dat_16f6e4 = 0;
            } else {
                offset_x = -6;
                dat_16f6e4 = -4;
            }
            offset_y = 3;
            part = 16;
            dat_16f6dc = 0;
            dat_16f6e0 = -7;
            dat_16f6e8 = -6;
        }
    }
    dat_16e1dc[n].offset_x = offset_x;
    dat_16e1dc[n].offset_y = offset_y;
    dat_16e1dc[n].first_frame = picture;
    dat_16e1dc[n].last_frame = picture + 1;
    if (dx < 0)
        dat_16f6d8 = dat_26edf0[384] + 224 + part;
    else
        dat_16f6d8 = dat_201db0[384] + 224 + part;
}

/* 0x11dddb: what the current worm's weapon does when its animation reaches
 * entry n (inferred): most weapons are let go here. */
void sub_11dddb(int n)
{
    int worm, offset;

    worm = dat_33706a.current_worm;
    switch ((unsigned)n) {
    case 5:
        sub_12ba66(4);
        dat_33706a.shot_power = 16;
        dat_33706a.settle_ticks = 50;
        dat_33706a.turn_actions_left--;
        break;
    case 37:
        sub_12ba66(36);
        dat_33706a.shot_power = 16;
        dat_33706a.settle_ticks = 50;
        dat_33706a.turn_actions_left--;
        break;
    case 68:
        sub_12ba66(67);
        dat_33706a.shot_power = 16;
        dat_33706a.settle_ticks = 50;
        dat_33706a.turn_actions_left--;
        break;
    case 55:
        sub_12ba66(54);
        dat_33706a.shot_power = 16;
        dat_33706a.settle_ticks = 50;
        dat_33706a.turn_actions_left--;
        break;
    case 1:
    case 2:
    case 3:
        sub_12d136(0);
        dat_33706a.shot_power = 16;
        dat_33706a.settle_ticks = 50;
        dat_33706a.turn_actions_left--;
        break;
    case 44:
    case 45:
    case 46:
        sub_12d136(2);
        dat_33706a.choosing_point = 0;
        dat_33706a.shot_power = 16;
        dat_33706a.settle_ticks = 50;
        dat_33706a.turn_actions_left--;
        break;
    case 7:
    case 8:
    case 9:
        sub_12d136(1);
        dat_33706a.shot_power = 16;
        dat_33706a.settle_ticks = 50;
        dat_33706a.turn_actions_left--;
        break;
    case 39:
        sub_12d136(1);
        dat_33706a.shot_power = 16;
        dat_33706a.settle_ticks = 50;
        dat_33706a.turn_actions_left--;
        break;
    case 47:
        sub_12d136(1);
        dat_33706a.shot_power = 16;
        dat_33706a.settle_ticks = 50;
        dat_33706a.turn_actions_left--;
        break;
    case 22:
        dat_33706a.shot_power = 16;
        dat_33706a.worms[worm].x =
            (dat_33706a.pointer_qx / 4 + 4) << 9;
        dat_33706a.worms[worm].y =
            (dat_33706a.pointer_qy / 4 + 2) << 9;
        dat_33706a.worms[worm].draw_x =
            dat_33706a.worms[worm].x;
        dat_33706a.worms[worm].draw_y =
            dat_33706a.worms[worm].y;
        sub_119612();
        dat_33706a.teleport_in_ticks = 75;
        dat_33706a.settle_ticks = 50;
        break;
    case 26:
        dat_33706a.shot_power = 16;
        sub_11e6d6(worm);
        dat_33706a.punch_piece_phase = 0;
        dat_33706a.fire_punch_rising = 1;
        if (sub_12a374(worm, dat_33706a.worms[worm].x / 512,
                       dat_33706a.worms[worm].y / 512 - 4) == 0)
            dat_33706a.worms[worm].y -= 0x800;
        dat_33706a.worms[worm].speed_y = -1535;
        dat_33706a.settle_ticks = 50;
        dat_33706a.turn_actions_left = 0;
        sub_13b472(52, sub_118357(worm), 255, worm);
        break;
    case 32:
        dat_33706a.kamikaze_flying = 1;
        dat_33706a.worms[worm].animation = 33;
        dat_33706a.worms[worm].anim_frame = 0;
        if (dat_33706a.kamikaze_state == 0) {
            dat_33706a.kamikaze_state = 1;
            dat_33706a.kamikaze_ticks = 0;
        }
        dat_33706a.settle_ticks = 50;
        n++;
        dat_33706a.turn_actions_left = 0;
        sub_11dbf1(n, dat_33706a.aim_dx * 0x8800 / 256,
                   -(dat_33706a.aim_dy * 0x8800 / 256));
        dat_33706a.worms[worm].anim_frame = dat_16e1dc[n].first_frame << 4;
        break;
    case 33:
        if (dat_33706a.worms[worm].speed_x == 0
            && abs(dat_33706a.worms[worm].speed_y) < 128)
            sub_13b472(37, sub_118357(dat_33706a.current_worm), 255,
                       dat_33706a.current_worm);
        dat_33706a.worms[worm].speed_x =
            dat_33706a.aim_dx * 0x8800 / 256;
        dat_33706a.worms[worm].speed_y =
            -(dat_33706a.aim_dy * 0x8800 / 256);
        dat_33706a.worms[worm].anim_frame = dat_16e1dc[n].first_frame << 4;
        dat_33706a.settle_ticks = 50;
        break;
    case 35:
        sub_12d136(34);
        dat_33706a.shot_power = 16;
        dat_33706a.turn_actions_left = 0;
        dat_33706a.settle_ticks = 50;
        break;
    case 53:
        dat_33706a.shot_power = 16;
        dat_33706a.turn_actions_left = 0;
        dat_33706a.settle_ticks = 50;
        offset = -0xc00;
        if (dat_33706a.worms[worm].facing > 0)
            offset = 0xa00;
        if (sub_12d870(dat_33706a.worms[worm].x + offset,
                       dat_33706a.worms[worm].y - 0x800, 0x1000,
                       0x2400)
            != 0) {
            dat_33706a.worms[dat_33706a.found_worm].thrown = 1;
            dat_33706a.worms[dat_33706a.found_worm].anim_frame = 0;
            dat_33706a.worms[dat_33706a.found_worm].facing =
                dat_33706a.worms[worm].facing;
            dat_33706a.worms[dat_33706a.found_worm].speed_x =
                dat_33706a.worms[worm].facing << 9;
            dat_33706a.worms[dat_33706a.found_worm].speed_y = 0;
            sub_13b472(sub_128021(0, 2) + 3,
                       sub_118357(dat_33706a.current_worm), 64,
                       dat_33706a.current_worm);
        }
        break;
    case 64:
        dat_33706a.worms[worm].animation = 65;
        dat_33706a.worms[worm].anim_frame = 0;
        dat_33706a.settle_ticks = 50;
        sub_13b472(46, sub_118357(dat_33706a.current_worm), 255,
                   dat_33706a.current_worm);
        break;
    case 65:
        dat_33706a.bungee_state = 3;
        dat_33706a.worms[worm].animation = 0;
        dat_33706a.worms[worm].anim_frame = 0;
        dat_33706a.settle_ticks = 50;
        break;
    }
}

/* 0x11e41c: draws a piece into the landscape beside where the worm was,
 * facing its way. */
void sub_11e41c(int worm)
{
    const uint8_t *picture;
    int x, y;

    x = dat_33706a.worms[worm].draw_x / 512;
    y = dat_33706a.worms[worm].draw_y / 512 - 3;
    if (dat_33706a.worms[worm].facing == 1) {
        picture = dat_201db0[688] + 240;
        x -= 2;
    } else {
        picture = dat_26edf0[688] + 240;
        x -= 14;
    }
    sub_12f526(picture, dat_2addb0, x, y - 2, 16, 8, 320, 960);
}

/* 0x11e490: one tick of a worm that digs (inferred), with entry n of the table
 * at 0x16e1dc its animation: whoever is just ahead is thrown back and hurt by
 * weapon_damage of the current worm, and when the animation reaches its seventh
 * step the worm digs and drops. */
void sub_11e490(int worm, int n)
{
    int x, y, offset, direction;

    x = dat_33706a.worms[worm].draw_x / 512;
    y = dat_33706a.worms[worm].draw_y / 512;
    if (dat_33706a.worms[worm].facing == 1)
        offset = 2;
    else
        offset = -4;
    if (sub_12d870((x + offset) << 9, y << 9, 0x1400, 0x1400) != 0) {
        dat_33706a.worms[dat_33706a.found_worm].thrown = 1;
        dat_33706a.worms[dat_33706a.found_worm].anim_frame = 0;
        dat_33706a.worms[dat_33706a.found_worm].y -= 0x200;
        if (dat_33706a.worms[dat_33706a.found_worm].x
            < WORM.x)
            direction = -1;
        else
            direction = 1;
        dat_33706a.worms[dat_33706a.found_worm].speed_x =
            direction * 0x300;
        sub_11f494(dat_33706a.found_worm, WORM.weapon_damage);
    }
    dat_33706a.dig_step_x = 0;
    if (dat_33706a.worms[worm].anim_frame
        == (dat_16e1dc[n].first_frame + 6) << 4) {
        if (SOLID(x, y + 4))
            sub_13b472(53, sub_118357(worm), 255, worm);
        dat_33706a.dig_step_y = 0x600;
        sub_11e41c(worm);
        if (sub_12a374(worm, x + 8, y + 10) == 0) {
            dat_33706a.worms[worm].speed_y += dat_33706a.gravity;
            dat_33706a.worms[worm].y +=
                dat_33706a.worms[worm].speed_y;
            dat_33706a.worms[worm].draw_y =
                dat_33706a.worms[worm].y;
        } else {
            dat_33706a.worms[worm].speed_y = 0;
        }
    }
    if (y > 376)
        dat_33706a.dig_ticks = 1;
}

/* 0x11e6d6: every third call, draws another piece into the landscape under a
 * rising worm. */
void sub_11e6d6(int worm)
{
    const uint8_t *picture;
    int left, x, y;

    if (dat_33706a.worms[worm].facing == 1) {
        picture = dat_201db0[688] + 304;
        left = -4;
    } else {
        picture = dat_26edf0[688] + 304;
        left = -12;
    }
    x = dat_33706a.worms[worm].draw_x / 512 + left;
    y = dat_33706a.worms[worm].draw_y / 512 - 15;
    if (dat_33706a.punch_piece_phase == 0
        && dat_33706a.worms[worm].speed_y < 0)
        sub_12f526(picture, dat_2addb0, x, y, 16, 14, 320, 960);
    dat_33706a.punch_piece_phase = (dat_33706a.punch_piece_phase + 1) % 3;
}

/* 0x11e77f: one tick of a worm that flies sideways across the landscape
 * (inferred): whoever is just ahead is thrown and hurt, once; after it has hit
 * the landscape it blows up; and at the landscape's sides it is taken out. It
 * draws the picture 0x11dbf1 chose along the way. */
void sub_11e77f(int worm)
{
    const uint8_t *picture;
    int hit_x, offset, hit_y, x, y;

    offset = 0;
    dat_33706a.cell_mask = 0;
    x = dat_33706a.worms[worm].x / 512;
    y = dat_33706a.worms[worm].y / 512 - 6;
    picture = dat_16f6d8;
    if (dat_33706a.worms[worm].facing == -1)
        x -= 12;
    else
        offset = 8;
    hit_x = (x + 5 + dat_33706a.worms[worm].facing * (dat_16f6e4 + 8)) << 9;
    hit_y = (y + 2 + dat_16f6e8) << 9;
    if (sub_12d870(hit_x, hit_y, 0x1400, 0x1400) != 0
        && dat_33706a.worms[dat_33706a.found_worm].thrown == 0) {
        dat_33706a.worms[dat_33706a.found_worm].thrown = 1;
        dat_33706a.worms[dat_33706a.found_worm].speed_x =
            dat_33706a.worms[worm].facing * 0x600;
        dat_33706a.worms[dat_33706a.found_worm].speed_y = -0xa00;
        dat_33706a.worms[dat_33706a.found_worm].facing =
            dat_33706a.worms[worm].facing;
        dat_33706a.worms[dat_33706a.found_worm].y -= 0x200;
        sub_11f494(dat_33706a.found_worm, 30);
        sub_13b472(11, sub_118357(dat_33706a.current_worm), 0x80,
                   dat_33706a.current_worm);
    }
    if (dat_33706a.kamikaze_state != 0) {
        dat_33706a.kamikaze_ticks++;
        if (SOLID(x + offset, y + 6)) {
            if (dat_33706a.kamikaze_state > 0)
                dat_33706a.kamikaze_state = 2;
            if (dat_33706a.kamikaze_state <= 0 || dat_33706a.kamikaze_ticks > 25) {
                sub_12b335(dat_33706a.worms[worm].x - 0x3000,
                           dat_33706a.worms[worm].y - 0x4000,
                           0x26, 0x32, 0);
                dat_33706a.kamikaze_state = 0;
                dat_33706a.kamikaze_flying = 0;
                dat_33706a.worms[worm].x = 0;
                dat_33706a.worms[worm].energy = 0;
                dat_33706a.worms[worm].pending_damage = 0;
                dat_33706a.shot_power = 16;
                dat_33706a.turn_actions_left = 0;
            }
        } else if (dat_33706a.kamikaze_state == 2 && dat_33706a.kamikaze_ticks > 25) {
            dat_33706a.kamikaze_state = -dat_33706a.kamikaze_state;
        }
    }
    sub_12ae82(x, y, dat_33706a.worms[worm].speed_x,
               dat_33706a.worms[worm].speed_y);
    x += dat_16f6dc * dat_33706a.worms[worm].facing;
    y += dat_16f6e0;
    if (x > 0 && x < 952 && y > 8 && y < 382) {
        sub_12f526(picture, dat_2addb0, x, y - 2, 16, 14, 320, 960);
    } else {
        if (x <= 0)
            sub_12f526(picture, dat_2addb0, -2, y - 2, 16, 14, 320, 960);
        dat_33706a.worms[worm].x = 0x78200;
        sub_11849f(worm);
    }
    dat_33706a.cell_mask = 0xffff;
}

/* 0x11eae5: marks the point of the 320x168 view that shows (x, y) of the
 * landscape. Nothing calls it. */
void sub_11eae5(int x, int y)
{
    x -= dat_33706a.view_qx / 4;
    y -= dat_33706a.view_qy / 4;
    if (x > 0 && x < 320 && y > 0 && y < 168)
        dat_25b2f0[y * 320 + x] = 1;
}

/* 0x11eb40: one tick of a worm that tunnels along (inferred), level, uphill or
 * downhill by the aim, with entry n of the table at 0x16e1dc its animation:
 * whoever is just ahead is thrown back and hurt by weapon_damage of the current
 * worm, and at every whole frame from the seventh on it draws into the
 * landscape and the worm drops. */
void sub_11eb40(int worm, int n)
{
    const uint8_t *picture;
    int box_x;
    int step_y;
    int box_y;
    int left;
    int frame_row;
    int step_x;
    int slope;
    int x;
    int y;
    int direction;
    int facing;

    box_y = -3;
    dat_33706a.turn_ticks_left++;
    facing = dat_33706a.worms[worm].facing;
    slope = 0;
    dat_33706a.dig_step_y = 0;
    if (facing == 1) {
        picture = dat_201db0[690];
        left = -2;
        box_x = 6;
    } else {
        picture = dat_26edf0[690];
        left = -14;
        box_x = -6;
    }
    frame_row = (dat_33706a.worms[worm].anim_frame / 16
                 - dat_16e1dc[n].first_frame) * 16 - 96;
    if (facing == 1) {
        step_x = 7;
        step_y = 9;
    } else {
        step_x = 5;
        step_y = 9;
    }
    if (facing == 1
        && dat_33706a.aim_angle <= -16) {
        dat_33706a.dig_step_y = 0x400;
        slope = 2;
        frame_row += 80;
        box_y = 0;
        left += facing;
        step_x = 5;
        step_y = 10;
    }
    if (facing == 1
        && dat_33706a.aim_angle >= 16) {
        dat_33706a.dig_step_y = -0x400;
        slope = -1;
        box_y = -8;
        frame_row += 160;
        left -= 3;
        step_x = 10;
        step_y = 13;
    }
    if (facing == -1
        && dat_33706a.aim_angle >= 16) {
        dat_33706a.dig_step_y = -0x400;
        slope = -1;
        box_y = -8;
        frame_row += 160;
        left += 3;
        step_x = 2;
        step_y = 11;
    }
    if (facing == -1
        && dat_33706a.aim_angle <= -16) {
        dat_33706a.dig_step_y = 0x400;
        slope = 2;
        frame_row += 80;
        left--;
        box_y = 0;
        step_x = 8;
        step_y = 11;
    }
    x = dat_33706a.worms[worm].draw_x / 512;
    y = dat_33706a.worms[worm].draw_y / 512;
    if (sub_12d870((x + box_x) << 9, (y + box_y) << 9, 0x600, 0x1400) != 0) {
        dat_33706a.worms[dat_33706a.found_worm].thrown = 1;
        dat_33706a.worms[dat_33706a.found_worm].anim_frame = 0;
        dat_33706a.worms[dat_33706a.found_worm].y -= 0x200;
        if (dat_33706a.worms[dat_33706a.found_worm].x
            < WORM.x)
            direction = -1;
        else
            direction = 1;
        dat_33706a.worms[dat_33706a.found_worm].speed_x =
            direction * 0x300;
        dat_33706a.worms[dat_33706a.found_worm].facing = direction;
        dat_33706a.worms[dat_33706a.found_worm].speed_y = -0x180;
        sub_11f494(dat_33706a.found_worm, WORM.weapon_damage);
        sub_13b472(sub_128021(0, 2) + 3, sub_118357(worm), 255, worm);
    }
    if ((dat_16e1dc[n].first_frame + 6) * 16
        == dat_33706a.worms[worm].anim_frame)
        sub_13b472(44, sub_118357(worm), 32, worm);
    if ((dat_16e1dc[n].first_frame + 6) * 16
            <= dat_33706a.worms[worm].anim_frame
        && (dat_33706a.worms[worm].anim_frame & 15) == 0) {
        dat_33706a.dig_step_x = 0x600;
        x = dat_33706a.worms[worm].draw_x / 512 + left;
        y = dat_33706a.worms[worm].draw_y / 512 - 11 + slope;
        sub_12f526(picture + frame_row, dat_2addb0, x, y, 16, 13, 320, 960);
        x += step_x;
        y += step_y;
        if (slope == 0)
            y += 4;
        if (sub_12a374(worm, x, y) == 0 || y > 382)
            dat_33706a.dig_ticks = 1;
    }
}

/* 0x11ef72: one tick of the animation of a worm, entry n of the table at
 * 0x16e1dc: runs what the weapons do while it plays, plays their sounds,
 * advances it, goes on to the next at its end (0x11d67a) and lets the weapon
 * act at its frame. Entry 0 stands for the one numbered by the weapon.
 * Returns the frame. */
int sub_11ef72(int worm, int n)
{
    int frame;

    if (worm != dat_33706a.current_worm
        || (worm == dat_33706a.current_worm && WORM.animation != 0))
        dat_33706a.settle_ticks = 50;
    if (dat_33706a.worms[worm].weapon == 16
        && dat_33706a.dig_ticks != 0
        && dat_33706a.worms[worm].anim_frame != 0)
        sub_11eb40(worm, n);
    if (dat_33706a.worms[worm].weapon == 20
        && dat_33706a.dig_ticks != 0)
        sub_11e490(worm, n);
    if (dat_33706a.fire_punch_rising != 0 && WORM.speed_y != 0)
        sub_11e6d6(worm);
    if (dat_33706a.worms[worm].weapon == 31
        && dat_33706a.kamikaze_flying != 0)
        sub_11e77f(worm);
    if (dat_33706a.worms[worm].animation == 13
        && (dat_16e1dc[n].first_frame + 28) * 16
               == dat_33706a.worms[worm].anim_frame)
        sub_13b472(10, sub_118357(worm), 255, worm);
    if (dat_33706a.worms[worm].animation == 25
        && (dat_16e1dc[n].first_frame + 6) * 16
               == dat_33706a.worms[worm].anim_frame)
        sub_13b472(52, sub_118357(worm), 255, worm);
    if (dat_33706a.worms[worm].animation == 15
        && (dat_16e1dc[n].first_frame + 5) * 16
               == dat_33706a.worms[worm].anim_frame) {
        if (dat_33706a.turn_ticks_left > 500) {
            if (sub_128021(0, 1) == 0)
                sub_13b472(28, sub_118357(worm), 255, worm);
            else
                sub_13b472(48, sub_118357(worm), 255, worm);
        } else if (dat_33706a.turn_ticks_left > 150) {
            sub_13b472(34, sub_118357(worm), 255, worm);
        }
    }
    if (dat_33706a.worms[worm].animation == 0) {
        dat_33706a.worms[worm].anim_frame +=
            dat_16e1dc[dat_33706a.worms[worm].weapon].frame_step;
        dat_33706a.worms[worm].picture_dx =
            dat_16e1dc[dat_33706a.worms[worm].weapon].offset_x;
        dat_33706a.worms[worm].picture_dy =
            dat_16e1dc[dat_33706a.worms[worm].weapon].offset_y;
    } else {
        dat_33706a.worms[worm].anim_frame += dat_16e1dc[n].frame_step;
        dat_33706a.worms[worm].picture_dx = dat_16e1dc[n].offset_x;
        dat_33706a.worms[worm].picture_dy = dat_16e1dc[n].offset_y;
    }
    if (dat_16e1dc[n].frame_step > 0) {
        if (dat_33706a.worms[worm].anim_frame < dat_16e1dc[n].first_frame * 16)
            dat_33706a.worms[worm].anim_frame = dat_16e1dc[n].first_frame * 16;
        if (dat_33706a.worms[worm].anim_frame >= dat_16e1dc[n].last_frame * 16)
            n = sub_11d67a(worm);
    } else {
        if (dat_33706a.worms[worm].anim_frame < dat_16e1dc[n].last_frame * 16)
            dat_33706a.worms[worm].anim_frame = dat_16e1dc[n].first_frame * 16;
        if (dat_33706a.worms[worm].anim_frame - 4
            <= dat_16e1dc[n].last_frame * 16)
            n = sub_11d67a(worm);
    }
    frame = dat_33706a.worms[worm].anim_frame / 16;
    if (dat_16e1dc[n].action_frame * 16 <= dat_33706a.worms[worm].anim_frame
        && dat_33706a.shot_power != 16)
        sub_11dddb(n);
    return frame;
}

/* 0x11f2dd: one tick of a worm's walking animation (inferred), the entry of the
 * table at 0x16e1dc numbered by its weapon, at walking times its speed. At
 * its first frame the worm's position is taken over, and there or when the
 * worm has turned 0x12a346 is asked about it. Returns the frame. n is not
 * read: the caller passes 0, having chosen this over 0x11ef72 for it. */
int sub_11f2dd(int worm, int n)
{
    int weapon, frame, x, y, out0, out1, direction;

    weapon = dat_33706a.worms[worm].weapon;
    dat_33706a.worms[worm].anim_frame +=
        dat_16e1dc[weapon].frame_step * dat_33706a.worms[worm].walking;
    if (dat_33706a.worms[worm].anim_frame < dat_16e1dc[weapon].first_frame * 16)
        dat_33706a.worms[worm].anim_frame =
            dat_16e1dc[weapon].first_frame * 16;
    if (dat_33706a.worms[worm].anim_frame
        >= dat_16e1dc[weapon].last_frame * 16)
        dat_33706a.worms[worm].anim_frame =
            dat_16e1dc[weapon].first_frame * 16;
    if (dat_33706a.worms[worm].anim_frame
        == dat_16e1dc[weapon].first_frame * 16) {
        dat_33706a.worms[worm].draw_x =
            dat_33706a.worms[worm].x;
        dat_33706a.worms[worm].draw_y =
            dat_33706a.worms[worm].y;
    }
    if (dat_33706a.worms[worm].anim_frame
            == dat_16e1dc[weapon].first_frame * 16
        || dat_33706a.worms[worm].facing
            != dat_33706a.worms[worm].last_facing) {
        x = dat_33706a.worms[worm].x / 512;
        y = dat_33706a.worms[worm].y / 512;
        direction = dat_33706a.worms[worm].facing;
        dat_33706a.worms[worm].ground_slope =
            sub_12a346(worm, x, y, &out0, &out1, direction);
    }
    frame = dat_33706a.worms[worm].anim_frame / 16;
    dat_33706a.worms[worm].picture_dx = dat_16e1dc[weapon].offset_x;
    dat_33706a.worms[worm].picture_dy = dat_16e1dc[weapon].offset_y;
    if (worm == dat_33706a.current_worm) {
        frame += dat_33706a.slope_frame_offset;
        if (dat_33706a.slope_frame_offset == 5)
            dat_33706a.worms[worm].picture_dy += 3;
        if (dat_33706a.slope_frame_offset == 10)
            dat_33706a.worms[worm].picture_dy--;
        dat_33706a.slope_frame_offset = 0;
    }
    return frame;
}

/* 0x11f494: adds to the damage a worm has taken. With damage_dealt set, one
 * that has taken as much as its energy is finished at once: label_hidden marks
 * it (inferred). */
void sub_11f494(int worm, int damage)
{
    dat_33706a.worms[worm].pending_damage += damage;
    if (dat_33706a.damage_dealt != 0
        && dat_33706a.worms[worm].pending_damage
            >= dat_33706a.worms[worm].energy) {
        dat_33706a.worms[worm].energy = 0;
        dat_33706a.worms[worm].pending_damage = 0;
        dat_33706a.worms[worm].label_hidden = 1;
    }
}

/* 0x11f4d7: what the current worm's rush (inferred), with the worm at (x, y) in
 * 1/512 pixel, does to a worm just ahead: that one is thrown up and away,
 * lifted if it has no landscape just above its position, and hurt by
 * weapon_damage. It also leaves where it happened in impact_x to
 * impact_picture. */
void sub_11f4d7(int x, int y)
{
    int offset;

    offset = -0x1200;
    if (WORM.facing > 0)
        offset = 0x800;
    if (sub_12d870(x + offset, y - 0x800, 0x1000, 0x4000) != 0) {
        dat_33706a.worms[dat_33706a.found_worm].thrown = 1;
        dat_33706a.worms[dat_33706a.found_worm].speed_x =
            WORM.facing * 0x300;
        dat_33706a.worms[dat_33706a.found_worm].speed_y = -0x400;
        dat_33706a.cell_mask = 0;
        if (!SOLID(dat_33706a.worms[dat_33706a.found_worm].x / 512,
                   dat_33706a.worms[dat_33706a.found_worm].y / 512
                       - 2))
            dat_33706a.worms[dat_33706a.found_worm].y -= 0x400;
        dat_33706a.cell_mask = 0xffff;
        dat_33706a.worms[dat_33706a.found_worm].facing =
            WORM.facing;
        dat_33706a.impact_picture = dat_201db0[38] + 240;
        dat_33706a.impact_x = WORM.x;
        if (WORM.facing <= 0)
            dat_33706a.impact_x -= 0x1c00;
        dat_33706a.impact_y = WORM.y + 0xe00;
        dat_33706a.impact_frame = 1;
        sub_11f494(dat_33706a.found_worm, WORM.weapon_damage);
        sub_13b472(11, sub_118357(dat_33706a.current_worm), 255,
                   dat_33706a.current_worm);
    }
}

/* 0x11f6a8: takes over the position of a worm that is moving, running the
 * rush at animation 27, and moves it on while kamikaze_flying is set. */
void sub_11f6a8(int worm)
{
    if (dat_33706a.worms[worm].jump_phase != 0
        || dat_33706a.worms[worm].animation != 0
        || dat_33706a.worms[worm].thrown != 0) {
        dat_33706a.worms[worm].draw_x =
            dat_33706a.worms[worm].x;
        dat_33706a.worms[worm].draw_y =
            dat_33706a.worms[worm].y;
        if (dat_33706a.worms[worm].animation == 27)
            sub_11f4d7(dat_33706a.worms[worm].x,
                       dat_33706a.worms[worm].y);
    }
    if (dat_33706a.kamikaze_flying != 0) {
        dat_33706a.worms[worm].x +=
            dat_33706a.worms[worm].speed_x;
        if (dat_33706a.worms[worm].weapon == 31)
            dat_33706a.worms[worm].y +=
                dat_33706a.worms[worm].speed_y;
        dat_33706a.worms[worm].draw_x =
            dat_33706a.worms[worm].x;
        dat_33706a.worms[worm].draw_y =
            dat_33706a.worms[worm].y;
    }
}

/* 0x11f765: counts death_wait down, and looks over the worms still in the
 * game: the first at animation 10 starts it again, with a call of 0x11825b,
 * and ends the loop; those before it without energy have refresh_ticks set. */
void sub_11f765(void)
{
    int i;

    if (dat_33706a.death_wait != 0) {
        dat_33706a.settle_ticks = 50;
        dat_33706a.death_wait--;
    }
    i = 0;
    for (; i < 16; i++) {
        if (dat_33706a.worms[i].x != 0) {
            if (dat_33706a.worms[i].animation == 10) {
                sub_11825b();
                dat_33706a.settle_ticks = 50;
                dat_33706a.death_wait = 128;
                i = 16;
            } else if (dat_33706a.worms[i].energy == 0) {
                dat_33706a.worms[i].refresh_ticks = 1;
            }
        }
    }
}

/* 0x11f7e4: notes that the current worm has hurt worm dat_17222c - 1
 * (inferred): sets flags for what is remarkable about it, and leaves in the
 * victim's last_attacker who it was. */
void sub_11f7e4(void)
{
    int victim;

    victim = dat_17222c - 1;
    if (dat_33706a.first_blood == 0 && victim / 4 != dat_33706a.current_team)
        dat_33706a.first_blood = 1;
    if (victim == dat_33706a.current_worm)
        dat_33706a.hurt_self = 1;
    if (victim / 4 == dat_33706a.current_team) {
        dat_33706a.hurt_own_team = 1;
    } else {
        if (sub_128021(0, 1) == 0) {
            dat_16f6f0 = victim;
            dat_33706a.hurt_enemy = 1;
        }
        if (dat_172230 == WORM.weapon_damage)
            dat_33706a.full_damage_hit = 1;
    }
    if (victim == dat_33706a.last_victim) {
        dat_16f6f8 = dat_33706a.last_victim;
        dat_33706a.same_victim_again = 1;
    }
    dat_33706a.last_victim = victim;
    dat_33706a.worms[victim].last_attacker = dat_33706a.current_worm;
}

/* 0x11f8c7: sets dat_343658 if the other worms still in the game together lose
 * more than the current one: of each, its damage up to its energy. */
void sub_11f8c7(void)
{
    int i, own, others;

    others = 0;
    dat_343658 = 0;
    i = dat_33706a.current_worm;
    if (dat_33706a.worms[i].pending_damage > dat_33706a.worms[i].energy)
        own = dat_33706a.worms[i].energy;
    else
        own = dat_33706a.worms[i].pending_damage;
    for (i = 0; i < 16; i++) {
        if (dat_33706a.worms[i].x != 0
            && i != dat_33706a.current_worm)
            others += dat_33706a.worms[i].pending_damage
                              > dat_33706a.worms[i].energy
                          ? dat_33706a.worms[i].energy
                          : dat_33706a.worms[i].pending_damage;
    }
    if (others > own)
        dat_343658 = 1;
}

/* 0x11f943: when a turn's damage has been dealt, picks the remark about it by
 * the flags 0x11f7e4 and others left (inferred), says it in the current worm's
 * name or that of one of the worms noted, and calls 0x11825b. Some weapons and
 * worm_killed rule some of the remarks out. */
void sub_11f943(void)
{
    int pick;

    if (dat_17222c > 0)
        sub_11f7e4();
    if (WORM.weapon == 38 || WORM.weapon == 36 || WORM.weapon == 67
        || WORM.weapon == 54 || WORM.weapon == 47
        || WORM.weapon == 39) {
        dat_33706a.near_miss_other = 0;
        dat_33706a.full_damage_hit = 0;
        dat_33706a.long_shot_hit = 0;
    }
    if (dat_33706a.worm_killed != 0) {
        dat_33706a.long_shot_hit = 0;
        dat_33706a.hurt_enemy = 0;
        dat_33706a.same_victim_again = 0;
        dat_33706a.full_damage_hit = 0;
    }
    if (dat_33706a.first_blood == 1) {
        sub_13b472(60, sub_118357(dat_33706a.current_worm), 255,
                   dat_33706a.current_worm);
        dat_33706a.first_blood = -1;
    } else if (dat_33706a.hurt_self != 0 && dat_343658 == 0) {
        sub_13b472(15, sub_118357(dat_33706a.current_worm), 255,
                   dat_33706a.current_worm);
    } else if (dat_33706a.hurt_own_team != 0 && dat_33706a.hurt_self == 0) {
        if (sub_128021(0, 1) == 0)
            sub_13b472(2, sub_118357(dat_33706a.current_worm), 255,
                       dat_33706a.current_worm);
        else
            sub_13b472(19, sub_118357(dat_33706a.current_worm), 255,
                       dat_33706a.current_worm);
    } else if (dat_33706a.long_shot_hit != 0) {
        sub_13b472(54, sub_118357(dat_33706a.current_worm), 255,
                   dat_33706a.current_worm);
    } else if (dat_33706a.first_worm_out != 0) {
        sub_13b472(38, sub_118357(dat_33706a.current_worm), 255,
                   dat_33706a.current_worm);
    } else if (dat_33706a.full_damage_hit != 0) {
        sub_13b472(9, sub_118357(dat_33706a.current_worm), 255,
                   dat_33706a.current_worm);
    } else if (dat_33706a.revenge_hit != 0) {
        sub_13b472(0, sub_118357(dat_33706a.current_worm), 255,
                   dat_33706a.current_worm);
    } else if (dat_33706a.worm_left_landscape != 0) {
        sub_13b472(57, sub_118357(dat_33706a.current_worm), 255,
                   dat_33706a.current_worm);
    } else if (dat_33706a.same_victim_again != 0) {
        sub_13b472(39, sub_118357(dat_33706a.current_worm), 255, dat_16f6f8);
    } else if (dat_33706a.near_miss_own != 0) {
        sub_13b472(24, sub_118357(dat_33706a.current_worm), 255,
                   dat_33706a.current_worm);
    } else if (dat_33706a.near_miss_other == 1) {
        sub_13b472(41, sub_118357(dat_33706a.current_worm), 255, dat_16f6f4);
    } else if (dat_33706a.hurt_enemy != 0) {
        pick = sub_128021(0, 2);
        if (pick == 0)
            sub_13b472(27, sub_118357(dat_33706a.current_worm), 255,
                       dat_16f6f0);
        if (pick == 1)
            sub_13b472(35, sub_118357(dat_33706a.current_worm), 255,
                       dat_16f6f0);
        if (pick == 2)
            sub_13b472(36, sub_118357(dat_33706a.current_worm), 255,
                       dat_16f6f0);
    }
    sub_11825b();
}

/* 0x11fc4a: deals out the damage the worms have taken: each one's energy drops
 * by it, to 0 at least, with what 0x11138d and 0x11129c do about that, and
 * damage_display starts the display of it. At the first call damage_dealt is
 * set, which makes later damage that takes a worm's energy finish it
 * (0x11f494), and before that the remark is made. */
void sub_11fc4a(void)
{
    int i, lost;

    sub_11f8c7();
    i = 0;
    while (i < 16) {
        dat_33706a.worms[i].label_hidden = 0;
        if (dat_33706a.worms[i].pending_damage != 0) {
            lost = dat_33706a.worms[i].pending_damage;
            if (lost >= dat_33706a.worms[i].energy) {
                lost = dat_33706a.worms[i].energy;
                dat_33706a.worms[i].energy = 0;
                dat_33706a.worm_killed = 1;
            } else {
                dat_33706a.worms[i].energy -= lost;
            }
            dat_33706a.worms[i].pending_damage = 0;
            sub_11138d(i);
            dat_33706a.worms[i].damage_display = 0x9600;
            sub_11129c(i, lost);
            dat_33706a.settle_ticks = 50;
            dat_16f6a0[i / 4] = 1;
        }
        i++;
    }
    if (dat_33706a.damage_dealt == 0)
        sub_11f943();
    dat_16f398 = 0;
    dat_33706a.damage_dealt = 1;
    dat_33706a.self_move_weapon_used = 0;
}

/* 0x11fd16: one tick of all 16 worms: says goodbye to one that died, counts
 * down the damage display, starts the death of one without energy and a fall,
 * runs the animation of each that is doing something, moves it and chooses its
 * picture in the two sheets. */
void sub_11fd16(void)
{
    int i, n, frame, row_column, dead;

    dead = dat_33706a.dying_worm;
    if (dat_33706a.farewell_ticks != 0) {
        if (--dat_33706a.farewell_ticks == 0) {
            sub_11825b();
            if (sub_128021(0, 1) == 0)
                sub_13b472(1, sub_118357(dead), 255, dead);
            else
                sub_13b472(47, sub_118357(dead), 255, dead);
        }
    }
    if (WORM.walking != 0) {
        if (WORM.ground_slope > 0x4000)
            dat_33706a.slope_frame_offset = 5;
        if (WORM.ground_slope < -0x4000)
            dat_33706a.slope_frame_offset = 10;
    } else {
        dat_33706a.slope_frame_offset = 0;
    }
    sub_11f765();
    for (i = 0; i < 16; i++) {
        if (dat_33706a.worms[i].x != 0
            && (dat_33706a.worms[i].speed_x != 0
                || dat_33706a.worms[i].animation != 0
                || dat_33706a.worms[i].jump_phase != 0
                || dat_33706a.worms[i].thrown != 0
                || dat_33706a.worms[i].walking != 0
                || dat_33706a.worms[i].speed_y != 0
                || dat_33706a.worms[i].refresh_ticks != 0
                || dat_33706a.worms[i].anim_frame != 0
                || dat_33706a.worms[i].damage_display != 0)) {
            if (dat_33706a.worms[i].refresh_ticks != 0)
                dat_33706a.worms[i].refresh_ticks--;
            if (dat_33706a.worms[i].damage_display != 0
                && dat_33706a.worms[i].walk_step == 0
                && dat_33706a.worms[i].speed_x == 0
                && dat_33706a.worms[i].thrown == 0
                && dat_33706a.teleport_in_ticks == 0
                && (dat_33706a.worms[i].animation == 15
                    || dat_33706a.worms[i].animation == 0)) {
                dat_33706a.settle_ticks = 50;
                dat_33706a.worms[i].damage_display -= 0x170;
                if (dat_33706a.worms[i].damage_display <= 0) {
                    dat_33706a.worms[i].damage_display = 0;
                    dat_33706a.worms[i].label_hidden = 0;
                }
            }
            if (dat_33706a.worms[i].energy == 0
                && dat_33706a.worms[i].animation == 0
                && dat_33706a.worms[i].speed_x == 0
                && dat_33706a.worms[i].damage_display == 0
                && dat_33706a.death_wait == 0) {
                dat_33706a.worms[i].animation = 10;
                dat_33706a.worms[i].anim_frame = 0;
                dat_33706a.death_wait = 128;
                sub_11a30c(dat_16419e, i, 50);
                dat_33706a.dying_worm = i;
                dat_33706a.farewell_ticks = 48;
            }
            if (dat_33706a.worms[i].jump_phase == 0
                && dat_33706a.worms[i].speed_y > 0x300
                && dat_33706a.worms[i].thrown == 0
                && dat_33706a.worms[i].animation == 0)
                dat_33706a.worms[i].jump_phase = 64;
            if (dat_33706a.worms[i].jump_phase != 0
                || dat_33706a.worms[i].thrown != 0) {
                frame = sub_11d980(i);
            } else {
                n = dat_33706a.worms[i].animation;
                if (n == 0 && dat_33706a.worms[i].walking == 0) {
                    dat_33706a.worms[i].anim_frame = 0;
                    dat_33706a.worms[i].draw_x =
                        dat_33706a.worms[i].x;
                    dat_33706a.worms[i].draw_y =
                        dat_33706a.worms[i].y;
                }
                if (dat_33706a.worms[i].speed_x == 0
                    && dat_33706a.worms[i].walk_step == 0 && n == 0)
                    n = sub_11da8d(i);
                if (n != 0)
                    frame = sub_11ef72(i, n);
                else
                    frame = sub_11f2dd(i, n);
                if (i == dat_33706a.current_worm) {
                    if (dat_33706a.current_worm_blasted != 0
                        && dat_33706a.worms[i].animation == 0
                        && dat_33706a.worms[i].weapon != 6) {
                        dat_33706a.worms[i].picture_dx = 0;
                        frame = 0;
                        dat_33706a.worms[i].picture_dy = 0;
                    }
                    if (dat_342bd8[0x39] != 0 && dat_33706a.turn_ticks_left != 0
                        && dat_33706a.turn_actions_left != 0
                        && dat_33706a.worms[i].animation == 0
                        && (dat_33706a.worms[i].weapon == 4
                            || dat_33706a.worms[i].weapon == 36)) {
                        dat_33706a.worms[i].picture_dx = 0;
                        dat_33706a.worms[i].picture_dy = -3;
                        frame = 500;
                    }
                }
            }
            sub_11f6a8(i);
            row_column = frame / 20 * (16 * 320) + frame % 20 * 16;
            if (dat_33706a.worms[i].facing > 0)
                dat_33706a.worms[i].picture = dat_201db0[0] + row_column;
            else
                dat_33706a.worms[i].picture = dat_26edf0[0] + row_column;
            sub_12a1eb(i);
            dat_33706a.worms[i].picture_right = dat_201db0[0] + row_column;
        }
    }
}

/* 0x1200d1: draws what is shown over a worm: its name and its energy, from
 * pictures kept per worm in the sheet at 0x1c8350, three to a row, and, while
 * damage_display runs, the damage rising above them. */
void sub_1200d1(int worm)
{
    int rise, width;

    if (dat_33706a.worms[worm].damage_display != 0) {
        rise = 75 - dat_33706a.worms[worm].damage_display / 512;
        if (rise > 40)
            rise = 40;
        sub_118076(dat_1c8350 + 6 * 320 + 20 + worm / 3 * (12 * 320)
                       + worm % 3 * 100,
                   dat_33706a.worms[worm].x / 512
                       - ((3 - dat_33706a.worms[worm].damage_digits) * 5 / 2
                          + 7),
                   dat_33706a.worms[worm].y / 512 - rise - 14,
                   15, 6);
    }
    width = dat_33706a.worms[worm].name_length * 5;
    sub_118076(dat_1c8350 + worm / 3 * (12 * 320)
                   + worm % 3 * 100,
               dat_33706a.worms[worm].x / 512
                   - width / 2,
               dat_33706a.worms[worm].y / 512 - 20, width, 6);
    sub_118076(dat_1c8350 + 6 * 320 + worm / 3 * (12 * 320)
                   + worm % 3 * 100,
               dat_33706a.worms[worm].x / 512
                   - ((3 - dat_33706a.worms[worm].energy_digits) * 5 / 2 + 7),
               dat_33706a.worms[worm].y / 512 - 14, 15, 6);
}

/* 0x1202d9: draws the 16 worms from the sheet of this frame's picture,
 * picture_right, or from the mirrored one for a worm that faces left, and calls
 * 0x1200d1 for one without label_hidden while zoom is 0x10000. The current
 * worm is left out while teleport_in_ticks is set. */
void sub_1202d9(void)
{
    uint8_t *picture;
    int i, x, y, left;

    for (i = 0; i < 16; i++) {
        if (dat_33706a.worms[i].x != 0) {
            if (dat_33706a.worms[i].label_hidden == 0
                && dat_33706a.zoom == 0x10000)
                sub_1200d1(i);
            picture = dat_33706a.worms[i].picture_right;
            if (dat_33706a.worms[i].facing > 0) {
                left = 3 - dat_33706a.worms[i].picture_dx;
            } else {
                left = dat_33706a.worms[i].picture_dx + 13;
                picture = picture - dat_201db0[0] + dat_26edf0[0];
            }
            x = dat_33706a.worms[i].draw_x / 512 - left;
            y = dat_33706a.worms[i].picture_dy
                + (dat_33706a.worms[i].draw_y / 512 - 12);
            if (i != dat_33706a.current_worm || dat_33706a.teleport_in_ticks == 0)
                sub_118076(picture, x, y, 16, 16);
        }
    }
}
