/* WRMS.EXE (Worms, Team17, 1995), code object, 0x1183b9-0x1203b1. Part of the
 * translation unit whose epilogue is in 0x118413 (docs/units.md), as far as
 * its last tie, 0x1202d9's jump to it. Another object than view.c's,
 * which may reach as far as 0x118413 (docs/units.md). */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>
#include <stdlib.h>

#include "worms.h"

/* "REINFORCEMENT ARRIVED!" and the line a turn starts with. */
extern char msg_reinforcement[];
/* "TEAM 0 HAS GIVEN UP!", whose byte 17 is the team's digit. */
extern char msg_team_given_up[];

/* Per weapon: where in its line the stock is written. */
extern int32_t weapon_stock_columns[];
/* The two texts for a weapon's bounce, 12 bytes each of which are copied. */
extern char weapon_text_min_bounce[], weapon_text_max_bounce[];

extern void weapon_sheep_start(void);
extern void rope_forget(void);
extern void crate_drop(int arg);
void weapon_choose_sheep(void);
void weapon_choose_banana_bomb(void);
void weapon_choose_minigun(void);
void weapon_kamikaze_tick(int worm);
void view_mark_point(int x, int y);
void weapon_blowtorch_tick(int worm, int n);
int worm_animate(int worm, int n);
int worm_walk_animate(int worm, int n);
void weapon_fire_punch_hit(int x, int y);
void worm_update_draw_pos(int worm);

extern int32_t worm_select_wait;

extern void rope_bungee_check_fall(void);
/* One step of a flight from (old_x, old_y) towards (*x, *y), inferred: both
 * move *x and *y and return whether something was hit. */

/* 0x1183b9: 0x118357 for a position x in 1/512 pixel. The original computes the
 * view's column first. */
int snd_pan_at_x(int x)
{
    int column, result;

    column = game_state.view_qx / 4;
    result = x / 512 - column;
    if (result < 0)
        result = 0;
    if (result > 320)
        result = 320;
    return (320 - result) * 255 / 320;
}

/* 0x118413: announces each team whose worms have no energy left, once. */
void match_announce_teams_out(void)
{
    int team, i, energy;

    for (team = 0; team < match_team_count; team++) {
        energy = 0;
        i = 0;
        for (; i < 4; i++)
            energy += game_state.worms[team * 4 + i].energy;
        if (energy == 0 && game_state.team_out_announced[team] == 0) {
            game_state.team_out_announced[team] = 1;
            msg_queue(msg_team_no_more, team * 4, 50);
            game_state.settle_ticks = 50;
        }
    }
}

/* 0x11849f: takes a worm out of the game, with a sound if it left the 960
 * pixels of width or fell below row 382. The jbe makes a negative x count as
 * outside. */
void worm_take_out(int worm)
{
    game_state.worm_killed = 1;
    if ((uint32_t)game_state.worms[worm].x > 960 * 512) {
        snd_play(42, snd_pan_for_worm(worm), 255, worm);
        game_state.worm_left_landscape = 1;
    } else if (game_state.worms[worm].y > 382 * 512) {
        if (landscape_theme == 2)
            snd_play(65, snd_pan_for_worm(worm), 255, worm);
        else if (landscape_theme == 3)
            snd_play(64, snd_pan_for_worm(worm), 255, worm);
        else
            snd_play(14, snd_pan_for_worm(worm), 255, worm);
        game_state.worm_left_landscape = 1;
    }
    if ((worm & 3) == 0)
        game_state.first_worm_out = 1;
    match_team_loss_flags[worm / 4] = 1;
    game_state.worms[worm].walk_step = 0;
    game_state.worms[worm].speed_x = 0;
    game_state.worms[worm].speed_y = 0;
    game_state.worms[worm].x = 0;
    game_state.worms[worm].energy = 0;
    game_state.worms[worm].pending_damage = 0;
    game_state.worms[worm].damage_display = 0;
    game_state.worms[worm].thrown = 0;
    game_state.shot_power = 16;
    if (worm == game_state.current_worm) {
        if (--game_state.turn_actions_left < 0)
            game_state.turn_actions_left = 0;
    }
    game_state.worms[worm].weapon = 4;
    game_state.worms[worm].animation = 0;
    game_state.worms[worm].anim_frame = 0;
    game_state.kamikaze_flying = 0;
    game_state.settle_ticks = 50;
    msg_queue(msg_ex_worm, worm, 50);
}

/* 0x11862a: aims the view at the current worm. */
void view_aim_at_current_worm(void)
{
    game_state.view_target_qx =
        game_state.worms[game_state.current_worm].x / 512 * 4 - 640;
    game_state.view_target_qy =
        game_state.worms[game_state.current_worm].y / 512 * 4 - 448;
    if (game_state.view_target_qx < 0)
        game_state.view_target_qx = 0;
    if (game_state.view_target_qy < 0)
        game_state.view_target_qy = 0;
    if (game_state.view_target_qx > 0xa00)
        game_state.view_target_qx = 0xa00;
    game_state.worms[game_state.current_worm].last_facing = 0;
    game_state.arrow_y =
        game_state.worms[game_state.current_worm].y - 0x4000;
    game_state.arrow_speed_y = 1;
    game_state.arrow_wait = 1;
    if (game_state.pan_phase != 0)
        game_state.turn_ticks_left = game_state.turn_ticks;
}

/* 0x11870d: sets the state up for a turn (inferred), keeping the weapon
 * chosen. */
void turn_reset_state(void)
{
    int weapon;

    weapon = game_state.stock_index;
    game_state.retreat_ticks = 0;
    game_state.acted_this_turn = 0;
    worm_sight_off = 0;
    game_state.burst_ticks = 0;
    weapon_airstrike_bombs = 0;
    game_state.fall_damage_done = 0;
    worm_fired = 0;
    panel_hide_now();
    panel_init_weapon_lines();
    game_state.stock_index = weapon;
    ai_owns_turn = 0;
    game_state.teleport_out_ticks = 0;
    game_state.teleport_in_ticks = 0;
    crate_blast_sound_wait = 0;
    view_hold_ticks = 0;
    game_state.released_from_line = 0;
    rope_forget();
    game_state.worm_killed = 0;
    game_state.farewell_ticks = 0;
    game_state.drill_piece_phase = 0;
    game_state.fire_punch_rising = 0;
    game_state.damage_dealt = 0;
    game_state.airstrike_started = 0;
    game_state.current_worm_blasted = 0;
    game_state.self_move_weapon_used = 0;
    game_state.unlock_wait = 50;
    game_state.shotgun_shots = 0;
    game_state.shotgun_paid = 0;
    game_state.homing_target_x = 0;
    game_state.homing_target_y = 0;
    game_state.time_out_handled = 0;
    game_state.one_shot_used = 0;
    game_state.fkey_last = 0;
    game_state.fkey_toggle_f1 = 0;
    game_state.fkey_toggle_f2 = 0;
    game_state.fkey_toggle_f3 = 0;
    game_state.fkey_toggle_f4 = 0;
    game_state.fkey_toggle_f5 = 0;
    game_state.fkey_toggle_f6 = 0;
    game_state.fkey_toggle_f7 = 0;
    game_state.fkey_toggle_f8 = 0;
    game_state.fkey_toggle_f9 = 0;
    game_state.fkey_toggle_f10 = 0;
    game_state.fkey_toggle_f11 = 0;
    game_state.fkey_toggle_spare1 = 0;
    game_state.fkey_toggle_spare2 = 0;
    game_state.burst_hit_x = 0;
    game_state.placing_girder = 0;
    game_state.girder_shape = 4;
    game_state.choosing_point = 0;
    game_state.view_follow_mode = 0;
    game_state.turn_actions_left = 1;
    game_state.wind_change_pending = 1;
    game_state.turn_clock_stopped = 0;
    game_state.weapon_locked = 0;
    game_state.fire_key_held = 0;
    game_state.shot_power = 16;
    turn_clear_event_flags();
    game_state.end_turn_choice = 0;
    replay_reset_state();
}

/* 0x118897: whether some worm of a team is in the game, has not surrendered and
 * has energy above pending_damage. */
int match_team_alive(int team)
{
    int found, i, end;

    end = team * 4 + 4;
    found = 0;
    for (i = team * 4; i < end && !found; i++) {
        if (game_state.worms[i].x != 0
            && game_state.worms[i].surrendered == 0
            && game_state.worms[i].energy
               > game_state.worms[i].pending_damage)
            found = 1;
    }
    return found;
}

/* 0x1188e8: counts the teams 0x118897 holds for; with one or none, sets
 * match_decided and calls 0x1182e5. */
void match_count_teams_left(void)
{
    int found;

    game_state.teams_left = found = match_team_alive(0);
    if (found)
        match_last_team = 0;
    game_state.teams_left += found = match_team_alive(1);
    if (found)
        match_last_team = 1;
    game_state.teams_left += found = match_team_alive(2);
    if (found)
        match_last_team = 2;
    game_state.teams_left += found = match_team_alive(3);
    if (found)
        match_last_team = 3;
    if (game_state.teams_left <= 1) {
        match_decided = 1;
        turn_replay_end_record();
    }
}

/* 0x118975: the same count; with one team or none it ends the turn's activity
 * (inferred), and with exactly one sets match_end_sound_wait to 75. */
void match_end_round_if_won(void)
{
    int found;

    game_state.teams_left = found = match_team_alive(0);
    if (found)
        match_last_team = 0;
    game_state.teams_left += found = match_team_alive(1);
    if (found)
        match_last_team = 1;
    game_state.teams_left += found = match_team_alive(2);
    if (found)
        match_last_team = 2;
    game_state.teams_left += found = match_team_alive(3);
    if (found)
        match_last_team = 3;
    if (game_state.teams_left <= 1) {
        game_state.round_running = 0;
        game_state.controls_locked = 1;
        game_state.worms[game_state.current_worm].jump_phase = 0;
        game_state.unlock_wait = 0;
        game_state.settle_ticks = 50;
        if (game_state.teams_left == 1)
            match_end_sound_wait = 75;
    }
}

/* 0x118a3e: the next worm that is in the game and has not surrendered: teams in
 * turn after current_team, each from the worm after its team_last_worm. The
 * current worm if there is none. */
int turn_next_worm(void)
{
    int team, member, worm, found;
    int i, j;

    found = -1;
    team = game_state.current_team;
    i = 0;
    for (; i < 4; i++) {
        team = (team + 1) & 3;
        member = game_state.team_last_worm[team];
        j = 0;
        for (; j < 4; j++) {
            member = (member + 1) & 3;
            worm = member + team * 4;
            if (game_state.worms[worm].x != 0
                && game_state.worms[worm].surrendered == 0) {
                j = 4;
                found = worm;
                i = j;
            }
        }
    }
    return found >= 0 ? found : game_state.current_worm;
}

/* 0x118ac6: makes that worm the current one and its team current_team, and
 * remembers it in team_last_worm. */
void turn_advance_worm(void)
{
    int team, member, worm, found;
    int j, i;

    found = -1;
    team = game_state.current_team;
    i = 0;
    for (; i < 4; i++) {
        team = (team + 1) & 3;
        member = game_state.team_last_worm[team];
        j = 0;
        for (; j < 4; j++) {
            member = (member + 1) & 3;
            worm = member + team * 4;
            if (game_state.worms[worm].x != 0
                && game_state.worms[worm].surrendered == 0) {
                j = 4;
                found = worm;
                game_state.team_last_worm[team] = member;
                i = j;
            }
        }
    }
    if (found >= 0) {
        game_state.current_worm = found;
        game_state.current_team = team;
    }
}

/* 0x118b57: writes the fuse and the bounce into the lines of the three timed
 * weapons, with demo_running set meanwhile. */
void weapon_refresh_timed_lines(void)
{
    int saved;

    saved = demo_running;
    demo_running = 1;
    weapon_set_bounce(game_state.bounce, panel_weapon_lines[1], panel_weapon_lines[1] + 25);
    weapon_set_fuse(game_state.fuse_ticks, panel_weapon_lines[1], 15);
    weapon_set_bounce(game_state.bounce, panel_weapon_lines[10], panel_weapon_lines[10] + 28);
    weapon_set_fuse(game_state.fuse_ticks, panel_weapon_lines[10], 18);
    weapon_set_bounce(game_state.bounce, panel_weapon_lines[11], panel_weapon_lines[11] + 28);
    weapon_set_fuse(game_state.fuse_ticks, panel_weapon_lines[11], 18);
    demo_running = saved;
}

/* 0x118bed: starts the next worm's turn: clears the current one, keeps its
 * weapon and settings with it, goes to the next and restores that one's. */
void turn_switch_worm(void)
{
    int worm;

    worm = game_state.current_worm;
    turn_reset_state();
    game_state.wind_change_pending = 0;
    game_state.worms[worm].speed_x = 0;
    game_state.worms[worm].speed_y = 0;
    game_state.worms[worm].bounce_roll = 0;
    game_state.worms[worm].picture_dx = 0;
    game_state.worms[worm].picture_dy = 0;
    game_state.worms[worm].walk_step = 0;
    game_state.worms[worm].walking = 0;
    game_state.worms[worm].animation = 0;
    game_state.worms[worm].anim_frame = 0;
    game_state.worms[worm].aim_animation = 0;
    game_state.worms[worm].refresh_ticks = 1;
    game_state.worms[worm].pending_damage = 0;
    game_state.worms[worm].moved_this_turn = 0;
    if (game_state.stock_index == 18)
        game_state.stock_index = 5;
    if (game_state.stock_index == 19)
        game_state.stock_index = 9;
    if (game_state.stock_index == 20)
        game_state.stock_index = 3;
    if (game_state.stock[game_state.current_team * 22 + game_state.stock_index] == 0
        || game_state.worms[worm].weapon == 43
        || game_state.worms[worm].weapon == 11
        || game_state.worms[worm].weapon == 51
        || game_state.worms[worm].weapon == 38
        || game_state.worms[worm].weapon == 22
        || game_state.worms[worm].weapon == 31
        || game_state.worms[worm].weapon == 52
        || game_state.reset_weapon != 0) {
        game_state.reset_weapon = 0;
        game_state.worms[worm].weapon = 0;
        game_state.stock_index = 0;
    }
    game_state.worms[worm].saved_panel_entry = game_state.stock_index;
    game_state.worms[worm].weapon = 4;
    game_state.worms[worm].refresh_ticks = 1;
    game_state.worms[worm].saved_aim = game_state.aim_angle;
    game_state.worms[worm].saved_fuse = game_state.fuse_ticks;
    game_state.worms[worm].saved_bounce = game_state.bounce;
    turn_advance_worm();
    game_state.aim_angle = game_state.worms[game_state.current_worm].saved_aim;
    game_state.fuse_ticks = game_state.worms[game_state.current_worm].saved_fuse;
    game_state.bounce = game_state.worms[game_state.current_worm].saved_bounce;
    weapon_refresh_timed_lines();
    panel_set_entry5_variant();
    panel_set_entry3_variant();
    panel_set_entry9_variant();
    game_state.pointer_qx =
        game_state.worms[game_state.current_worm].x / 512 * 4;
    game_state.pointer_qy =
        game_state.worms[game_state.current_worm].y / 512 * 4;
    view_aim_at_current_worm();
    game_state.view_follow_mode = 3;
    game_state.changing_worm = 1;
    panel_entries[game_state.worms[game_state.current_worm].saved_panel_entry].select();
    game_state.changing_worm = 0;
    panel_hover_refresh_ticks = 75;
    if (ai_team_is_computer() == 1) {
        game_state.unlock_wait = 0;
        game_state.controls_locked = 1;
        ai_owns_turn = 1;
    }
    game_state.acted_this_turn = 0;
}

/* 0x118e53: the same at the end of a turn: it counts the turns, announces the
 * reinforcements the teams' stock holds for this one, and says so when the
 * next turn starts. */
void turn_start_next(void)
{
    int worm;

    worm = game_state.current_worm;
    if (cd_track_ticks_left <= 0) {
        input_tick_save();
        cd_restart_track();
        input_tick_restore();
    }
    turn_reset_state();
    game_state.turns_played++;
    if ((opt_airstrike_delay * match_team_count == game_state.turns_played
         && game_state.stock[10] != 0)
        || (opt_teleport_delay * match_team_count == game_state.turns_played
            && game_state.stock[11] != 0)
        || (opt_homing_delay * match_team_count == game_state.turns_played
            && game_state.stock[1] != 0)) {
        msg_queue(msg_reinforcement, game_state.current_worm, 75);
        snd_play(66, snd_pan_for_worm(game_state.current_worm), 64, turn_next_worm());
    }
    game_state.drop_turns++;
    game_state.worms[worm].speed_x = 0;
    game_state.worms[worm].speed_y = 0;
    game_state.worms[worm].bounce_roll = 0;
    game_state.worms[worm].picture_dx = 0;
    game_state.worms[worm].picture_dy = 0;
    game_state.worms[worm].walk_step = 0;
    game_state.worms[worm].walking = 0;
    game_state.worms[worm].animation = 0;
    game_state.worms[worm].anim_frame = 0;
    game_state.worms[worm].aim_animation = 0;
    game_state.worms[worm].refresh_ticks = 1;
    game_state.worms[worm].pending_damage = 0;
    game_state.worms[worm].moved_this_turn = 0;
    if (game_state.stock_index == 18)
        game_state.stock_index = 5;
    if (game_state.stock_index == 19)
        game_state.stock_index = 9;
    if (game_state.stock_index == 20)
        game_state.stock_index = 3;
    if (game_state.stock[game_state.current_team * 22 + game_state.stock_index] == 0
        || game_state.worms[worm].weapon == 43
        || game_state.worms[worm].weapon == 11
        || game_state.worms[worm].weapon == 51
        || game_state.worms[worm].weapon == 38
        || game_state.worms[worm].weapon == 22
        || game_state.worms[worm].weapon == 31
        || game_state.worms[worm].weapon == 52
        || game_state.reset_weapon != 0) {
        game_state.reset_weapon = 0;
        game_state.worms[worm].weapon = 0;
        game_state.stock_index = 0;
    }
    game_state.worms[worm].saved_panel_entry = game_state.stock_index;
    game_state.worms[worm].weapon = 4;
    game_state.worms[worm].refresh_ticks = 1;
    game_state.worms[worm].saved_aim = game_state.aim_angle;
    game_state.worms[worm].saved_fuse = game_state.fuse_ticks;
    game_state.worms[worm].saved_bounce = game_state.bounce;
    turn_advance_worm();
    game_state.aim_angle = game_state.worms[game_state.current_worm].saved_aim;
    game_state.fuse_ticks = game_state.worms[game_state.current_worm].saved_fuse;
    game_state.bounce = game_state.worms[game_state.current_worm].saved_bounce;
    weapon_refresh_timed_lines();
    panel_set_entry5_variant();
    panel_set_entry3_variant();
    panel_set_entry9_variant();
    game_state.pointer_qx =
        game_state.worms[game_state.current_worm].x / 512 * 4;
    game_state.pointer_qy =
        game_state.worms[game_state.current_worm].y / 512 * 4;
    view_aim_at_current_worm();
    game_state.view_follow_mode = 3;
    msg_queue(msg_get_em, game_state.current_worm, 50);
    game_state.changing_worm = 1;
    panel_entries[game_state.worms[game_state.current_worm].saved_panel_entry].select();
    game_state.changing_worm = 0;
    panel_hover_refresh_ticks = 75;
    if (ai_team_is_computer() == 1) {
        game_state.unlock_wait = 0;
        game_state.controls_locked = 1;
        ai_owns_turn = 1;
    }
    game_state.acted_this_turn = 0;
}

/* 0x119182: once a tick, moves the turn along: ends the match, and when a turn
 * is over starts the next one, first sliding the view if the next worm is far
 * from its centre. The next worm is held in `member`: where no worm can be
 * next, the view is measured from the search's last member, as the original
 * does (EBX). It ends in a jump to the epilogue in 0x118413. */
void turn_tick(void)
{
    int team, member, worm, found;
    int i, j, dx, dy, cx, cy, dist;

    found = -1;
    team = game_state.current_team;
    i = 0;
    for (; i < 4; i++) {
        team = (team + 1) & 3;
        member = game_state.team_last_worm[team];
        j = 0;
        for (; j < 4; j++) {
            member = (member + 1) & 3;
            worm = member + team * 4;
            if (game_state.worms[worm].x != 0
                && game_state.worms[worm].surrendered == 0) {
                j = 4;
                found = worm;
                i = j;
            }
        }
    }
    if (found >= 0)
        member = found;
    game_state.choosing_point = 0;
    if (match_decided == 0 && replay_recorded != 0 && game_state.damage_dealt == 0)
        match_count_teams_left();
    if (game_action_replay_on != 0 && replay_worms_out >= 2 && replay_recorded != 0 && replay_state < 3
        && game_state.damage_dealt == 0 && menu_overlay_open == 0 && match_decided == 0)
        turn_replay_end_record();
    if (game_state.settle_ticks == 0) {
        landscape_undo_on = 0;
        worm_deal_damage();
    }
    if (game_state.settle_ticks == 0)
        match_total_team_energy();
    if (game_state.settle_ticks == 0 && game_state.shotgun_shots == 1
        && game_state.turn_ticks_left != 0
        && game_state.worms[game_state.current_worm].x != 0) {
        replay_reset_state();
        game_state.turn_actions_left = 1;
        replay_worms_out = 0;
        game_state.turn_clock_stopped = 0;
        game_state.settle_ticks = 50;
        game_state.damage_dealt = 0;
        view_aim_at_current_worm_free();
    }
    if (game_state.settle_ticks == 0)
        match_announce_teams_out();
    if (game_state.round_running != 0 && menu_overlay_open == 0) {
        if (replay_state != 2)
            match_end_round_if_won();
        if (game_state.round_running != 0 && game_state.settle_ticks == 0) {
            game_state.turn_ended = 1;
            crate_drop(game_state.drop_turns);
        }
        if (game_state.settle_ticks == 0
            && (demo_running == 0 || match_round_seconds_left() > 0)) {
            cx = game_state.view_qx / 4 + 160;
            dx = game_state.worms[member].x / 512;
            dx -= cx;
            cy = game_state.view_qy / 4 + 84;
            dy = game_state.worms[member].y / 512;
            dy -= cy;
            dist = dx * dx;
            dist += dy * dy;
            if (dist <= 0x10000
                || game_state.zoom != 0x10000 || opt_zoom_between_turns == 0)
                turn_start_next();
            else
                game_state.pan_zooming = 1;
            game_state.pan_phase = 1;
            game_state.turn_ticks_left = game_state.turn_ticks;
        }
    }
}

/* 0x11941c: once a tick, runs the countdowns that end a match and a turn, and
 * the zoom out and back that takes the view to the next worm, with 0x118e53 on
 * its first step. It ends in a jump to the epilogue in 0x118413. The second
 * sound is given a team's first worm where the first one is given the current
 * worm, as in the original. */
void turn_tick_countdowns(void)
{
    if (match_end_sound_wait > 0) {
        game_state.settle_ticks = 100;
        if (--match_end_sound_wait == 0) {
            if (match_team_loss_flags[match_last_team] == 0) {
                match_end_sound_wait = -1;
                snd_play(61, snd_pan_for_worm(game_state.current_worm), 255,
                           game_state.current_worm);
            } else {
                snd_play(67, snd_pan_for_worm(game_state.current_worm), 255,
                           match_last_team * 4);
            }
        }
    }
    if (game_state.mine_drop_ticks != 0) {
        if (--game_state.mine_drop_ticks == 0) {
            game_state.turn_actions_left = 0;
            game_state.controls_locked = 1;
            game_state.worms[game_state.current_worm].jump_phase = 0;
            game_state.worms[game_state.current_worm].walking = 0;
            game_state.settle_ticks = 50;
        }
    }
    if (game_state.unlock_wait != 0) {
        if (--game_state.unlock_wait == 0)
            game_state.controls_locked = 0;
    }
    if (replay_state == 3 && replay_worms_out == replay_worms_out_goal)
        replay_state = 4;
    if (game_state.pan_phase != 0 && game_state.pan_zooming == 0) {
        game_state.turn_ticks_left = game_state.turn_ticks;
        game_state.controls_locked = 1;
        if (game_state.view_target_qx - game_state.view_qx
            + (game_state.view_target_qy - game_state.view_qy) < 0x400) {
            game_state.pan_phase = 0;
            game_state.unlock_wait = 50;
        }
    }
    if (game_state.pan_zooming != 0) {
        game_state.controls_locked = 1;
        game_state.view_follow_mode = 2;
        game_state.pan_phase += 16;
        if (game_state.pan_phase >= 0x801) {
            game_state.pan_phase = 0;
            game_state.view_follow_mode = 0;
            game_state.pan_zooming = 0;
            game_state.unlock_wait = 50;
        } else if (game_state.pan_phase == 17) {
            turn_start_next();
        }
        game_state.zoom =
            math_sines_4096[game_state.pan_phase] * 2 / 3 + 0x10000;
    }
}

/* 0x119612: aims the view at the current worm, as 0x11862a does, with no
 * bounds. */
void view_aim_at_current_worm_free(void)
{
    game_state.view_target_qx =
        game_state.worms[game_state.current_worm].x / 512 * 4 - 640;
    game_state.view_target_qy =
        game_state.worms[game_state.current_worm].y / 512 * 4 - 448;
}

/* 0x119661: takes one of the chosen weapon from the team's stock, unless it has
 * none or no end of it. */
void weapon_take_from_stock(void)
{
    if (game_state.stock[game_state.current_team * 22 + game_state.stock_index] > 0)
        game_state.stock[game_state.current_team * 22 + game_state.stock_index]--;
}

/* 0x11969a: once settle_ticks has run out: with end_turn_choice at 1 ends the
 * turn's activity, with 2 takes the current worm's team out (it has given up);
 * a sound either way. Until then it holds the key at 0x342c11 down. */
void turn_skip_or_surrender(void)
{
    int worm;

    if (game_state.settle_ticks == 0) {
        game_state.reset_weapon = 1;
        if (game_state.end_turn_choice == 1) {
            game_state.turn_actions_left = 0;
            game_state.settle_ticks = 50;
            game_state.controls_locked = 1;
            game_state.unlock_wait = 0;
        } else if (game_state.end_turn_choice == 2) {
            worm = game_state.current_worm & ~3;
            game_state.turn_actions_left = 0;
            game_state.settle_ticks = 50;
            game_state.controls_locked = 1;
            game_state.worms[worm].surrendered = 1;
            game_state.worms[worm + 1].surrendered = 1;
            game_state.worms[worm + 2].surrendered = 1;
            game_state.worms[worm + 3].surrendered = 1;
            msg_team_given_up[17] = game_state.current_worm / 4 + '1';
            msg_show(msg_team_given_up);
        }
        snd_play(50, snd_pan_for_worm(game_state.current_worm), 255,
                   game_state.current_worm);
    } else {
        game_state.shot_power = 16;
        game_state.fire_key_held = 0;
        input_keys[57] = 0;
    }
}

/* 0x1197ab: uses up one of the chosen weapon and writes its line again, and
 * shows it unless the stock has no end. */
void weapon_use_up(void)
{
    weapon_take_from_stock();
    weapon_line_write_stock(game_state.weapon_line);
    if (game_state.stock[game_state.current_team * 22 + game_state.stock_index] >= 0)
        msg_show(game_state.weapon_line);
}

/* 0x1197ed: whether anything of the landscape, the cell map aside (its mask is
 * cleared first), lies on the two diagonals of a 9x9 square at the current
 * worm, shifted by twice its facing. */
int rope_launch_blocked(void)
{
    int found;
    int x, y, i;

    found = 0;
    game_state.cell_mask = 0;
    x = game_state.worms[game_state.current_worm].x / 512;
    x -= 4;
    x += game_state.worms[game_state.current_worm].facing * 2;
    if (game_state.worms[game_state.current_worm].facing < 0)
        x--;
    y = game_state.worms[game_state.current_worm].y / 512 - 13;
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
void weapon_fire(void)
{
    int worm, none, anim;

    worm_fired = 1;
    switch (WORM.weapon) {
    case 0:
        if (game_state.shots[0].x == 0) {
            WORM.animation = WORM.aim_animation;
            WORM.anim_frame = 0;
            weapon_use_up();
            turn_replay_start_record();
            snd_play(43, snd_pan_for_worm(game_state.current_worm), 255,
                       game_state.current_worm);
        }
        break;
    case 4:
        if (game_state.timed_shots[0].x == 0) {
            WORM.animation = 5;
            WORM.anim_frame = 0;
            weapon_use_up();
            turn_replay_start_record();
        }
        break;
    case 36:
        if (game_state.timed_shots[0].x == 0) {
            WORM.animation = 37;
            WORM.anim_frame = 0;
            weapon_use_up();
            turn_replay_start_record();
        }
        break;
    case 67:
        WORM.animation = 68;
        WORM.anim_frame = 0;
        weapon_use_up();
        turn_replay_start_record();
        break;
    case 54:
        WORM.animation = 55;
        WORM.anim_frame = 0;
        weapon_use_up();
        if (game_state.stock[game_state.current_team * 22 + game_state.stock_index]
            == 0) {
            worm = game_state.current_worm & ~3;
            game_state.worms[worm].alt_weapon_3 = 0;
            game_state.worms[worm + 1].alt_weapon_3 = 0;
            game_state.worms[worm + 2].alt_weapon_3 = 0;
            game_state.worms[worm + 3].alt_weapon_3 = 0;
        }
        turn_replay_start_record();
        break;
    case 6:
        if (game_state.shots[0].x == 0) {
            game_state.shot_power = 17;
            WORM.animation = WORM.aim_animation;
            WORM.anim_frame = 0;
            replay_worms_out = 0;
            if (game_state.shotgun_paid == 0) {
                game_state.shotgun_paid = 1;
                weapon_use_up();
            }
            turn_replay_start_record();
            game_state.weapon_locked = 1;
            game_state.shotgun_shots++;
            snd_play(12, snd_pan_for_worm(game_state.current_worm), 255,
                       game_state.current_worm);
        }
        break;
    case 39:
        if (game_state.shots[0].x == 0) {
            game_state.shot_power = 16;
            anim = WORM.aim_animation;
            WORM.animation = anim;
            WORM.anim_frame = worm_animations[anim].first_frame * 16 + 16;
            game_state.burst_ticks = 84;
            game_state.idle_ticks = 500;
            weapon_use_up();
            turn_replay_start_record();
        }
        break;
    case 47:
        if (game_state.shots[0].x == 0) {
            game_state.shot_power = 16;
            anim = WORM.aim_animation;
            WORM.animation = anim;
            WORM.anim_frame = worm_animations[anim].first_frame * 16 + 16;
            game_state.burst_ticks = 72;
            game_state.idle_ticks = 500;
            weapon_use_up();
            turn_replay_start_record();
        }
        break;
    case 11:
        if (game_state.timed_shots[0].x == 0) {
            weapon_fire_timed(11);
            game_state.shot_power = 16;
            game_state.weapon_locked = 1;
            weapon_use_up();
            turn_replay_start_record();
            game_state.one_shot_used = 1;
            worm_sight_off = 1;
        }
        break;
    case 51:
        if (game_state.shot_power != 16) {
            snd_play(38, snd_pan_for_worm(game_state.current_worm), 255,
                       game_state.current_worm);
            game_state.mine_drop_ticks = 250;
            weapon_mine_place(WORM.draw_x, WORM.y - 512);
            game_state.shot_power = 16;
            game_state.weapon_locked = 1;
            weapon_use_up();
            turn_replay_start_record();
            game_state.one_shot_used = 1;
        }
        break;
    case 16:
        weapon_use_up();
        turn_replay_start_record();
        input_keys[57] = 1;
        game_state.self_move_weapon_used = 1;
        game_state.shot_power = 17;
        game_state.dig_ticks = 21;
        game_state.dig_stop_requested = 0;
        game_state.fire_key_held = 1;
        WORM.anim_frame = 0;
        if (game_state.aim_angle > 16)
            WORM.animation = 19;
        else if (game_state.aim_angle < -16)
            WORM.animation = 18;
        else
            WORM.animation = 17;
        break;
    case 20:
        weapon_use_up();
        turn_replay_start_record();
        input_keys[57] = 1;
        game_state.self_move_weapon_used = 1;
        game_state.shot_power = 17;
        game_state.dig_ticks = 21;
        game_state.dig_stop_requested = 0;
        game_state.fire_key_held = 1;
        WORM.animation = 21;
        WORM.anim_frame = 0;
        break;
    case 25:
        game_state.fire_punch_used = 1;
        weapon_use_up();
        turn_replay_start_record();
        game_state.shot_power = 17;
        WORM.anim_frame = 0;
        WORM.animation = 26;
        break;
    case 31:
        weapon_use_up();
        turn_replay_start_record();
        game_state.shot_power = 17;
        WORM.anim_frame = 0;
        WORM.animation = 32;
        game_state.self_move_weapon_used = 1;
        game_state.kamikaze_state = 0;
        game_state.kamikaze_ticks = 0;
        break;
    case 34:
        weapon_use_up();
        turn_replay_start_record();
        game_state.shot_power = 17;
        WORM.anim_frame = 0;
        WORM.animation = 35;
        snd_play(22, snd_pan_for_worm(game_state.current_worm), 255,
                   game_state.current_worm);
        break;
    case 52:
        turn_replay_start_record();
        game_state.shot_power = 17;
        WORM.anim_frame = 0;
        WORM.animation = 53;
        break;
    case 43:
        if (game_state.shots[0].x == 0) {
            weapon_use_up();
            turn_replay_start_record();
            WORM.animation = WORM.aim_animation;
            WORM.anim_frame = 0;
            game_state.homing_unread_1946 = 4;
            game_state.homing_ticks = game_state.shot_power / 3;
            game_state.homing_unread_194e = 0;
            snd_play(43, snd_pan_for_worm(game_state.current_worm), 255,
                       game_state.current_worm);
        }
        break;
    case 56:
        if (rope_retry_wait == 0 && !rope_launch_blocked()) {
            game_state.rope_state = 1;
            game_state.shot_power = 16;
            weapon_fire_shot(56);
            game_state.settle_ticks = 50;
            game_state.line_x = WORM.x;
            game_state.line_y = WORM.y - 0x800;
            game_state.line_end_x = game_state.line_x;
            game_state.line_end_y = game_state.line_y;
        } else {
            game_state.shot_power = 16;
            game_state.turn_clock_stopped = 0;
        }
        break;
    case 62:
        snd_play(38, snd_pan_for_worm(game_state.current_worm), 255,
                   game_state.current_worm);
        weapon_sheep_start();
        game_state.turn_actions_left = 0;
        game_state.controls_locked = 1;
        game_state.unlock_wait = 0;
        game_state.shot_power = 16;
        game_state.one_shot_used = 1;
        game_state.turn_clock_stopped = 1;
        weapon_use_up();
        none = game_state.stock[game_state.current_team * 22 + game_state.stock_index] == 0;
        if (none) {
            worm = game_state.current_worm & ~3;
            game_state.worms[worm].alt_weapon_9 = 0;
            game_state.worms[worm + 1].alt_weapon_9 = 0;
            game_state.worms[worm + 2].alt_weapon_9 = 0;
            game_state.worms[worm + 3].alt_weapon_9 = 0;
        }
        turn_replay_start_record();
        break;
    }
}

/* 0x11a21b: writes the team's stock of the chosen weapon into its line: "(0)",
 * nothing for no end of it, "(-)" while its reinforcement is still to come, or
 * the number, "+" above 9. It ends in a jump to the epilogue in 0x118413. */
void weapon_line_write_stock(char *text)
{
    int count, row;

    row = game_state.current_team * 22;
    text += weapon_stock_columns[game_state.stock_index];
    if (game_state.stock[row + game_state.stock_index] == 0) {
        *text++ = '(';
        *text++ = '0';
        *text = ')';
    } else if (game_state.stock[row + game_state.stock_index] == -1) {
        *text++ = ' ';
        *text++ = ' ';
        *text = ' ';
    } else {
        *text++ = '(';
        count = game_state.stock[row + game_state.stock_index];
        if ((game_state.stock_index == 10
             && opt_airstrike_delay * match_team_count > game_state.turns_played)
            || (game_state.stock_index == 11
                && opt_teleport_delay * match_team_count > game_state.turns_played)
            || (game_state.stock_index == 1
                && opt_homing_delay * match_team_count > game_state.turns_played))
            *text++ = '-';
        else if (count > 9)
            *text++ = '+';
        else
            *text++ = count + '0';
        *text = ')';
    }
}

/* 0x11a30c: queues a message with 0x111989, unless demo_running is set. */
void msg_queue(char *text, int n, int time)
{
    if (demo_running == 0)
        msg_enqueue(text, msg_strip + 20 * 320, n, time);
}

/* 0x11a326: shows a line for 200 ticks (inferred), unless demo_running is set. */
void msg_show(const char *text)
{
    if (demo_running == 0) {
        msg_render_line(text, msg_strip + 20 * 320);
        msg_time_left = 200;
    }
}

/* 0x11a349: shows a line, twice as long and with two more settings. While
 * demo_running is set only the landscape's line is shown. */
void msg_show_long(char *text)
{
    if (demo_running == 0 || text == landscape_code_shown_line) {
        msg_render_line(text, msg_strip + 20 * 320);
        msg_scroll = 0x1400;
        msg_time_left = 400;
        msg_state = 1;
    }
}

/* 0x11a38d: sets the fuse, 50 ticks a second, writing the seconds' digit at
 * `column` of the weapon's line, which it shows with no time limit
 * (inferred). */
void weapon_set_fuse(int fuse, char *line, int column)
{
    line[column] = fuse / 50 + '0';
    msg_show_long(line);
    game_state.fuse_ticks = fuse;
    if (demo_running == 0)
        msg_time_left = -1;
    game_state.acted_this_turn = 1;
}

/* 0x11a3d5: sets the bounce, writing which into the weapon's line at `at`. */
void weapon_set_bounce(int bounce, char *line, char *at)
{
    int i;

    if (bounce != 0) {
        for (i = 0; i < 12; i++)
            at[i] = weapon_text_min_bounce[i];
    } else {
        for (i = 0; i < 12; i++)
            at[i] = weapon_text_max_bounce[i];
    }
    msg_show_long(line);
    game_state.bounce = bounce;
    if (demo_running == 0)
        msg_time_left = -1;
    game_state.acted_this_turn = 1;
}

/* 0x11a431: chooses a weapon for the current worm: `weapon` becomes its weapon
 * and `time` its weapon_damage. With a stock index of 0 or more the line is
 * also kept, with its stock written into it. The line is then shown. */
void weapon_choose(int time, int weapon, int stock, char *line)
{
    if (weapon != 63)
        game_state.bungee_state = 0;
    if (weapon != 56)
        game_state.rope_state = 0;
    game_state.reset_weapon = 0;
    game_state.end_turn_choice = 0;
    game_state.acted_this_tick = 1;
    game_state.turn_actions_left = 1;
    game_state.choosing_point = 0;
    game_state.placing_girder = 0;
    game_state.homing_target_x = 960;
    game_state.view_follow_mode = 0;
    game_state.kamikaze_flying = 0;
    game_state.teleport_pointer = 0;
    WORM.weapon_damage = time;
    WORM.weapon = weapon;
    WORM.refresh_ticks = 1;
    if (stock >= 0) {
        game_state.stock_index = stock;
        game_state.weapon_line = line;
        weapon_line_write_stock(line);
    }
    if (game_state.changing_worm == 0 && demo_running == 0) {
        msg_show(line);
        msg_time_left = -1;
    } else {
        msg_queue(line, 0, -1);
    }
}

/* 0x11a51b */
void weapon_choose_bazooka(void)
{
    weapon_choose(50, 0, 0, panel_weapon_lines[0]);
}

/* 0x11a52e */
void weapon_choose_grenade(void)
{
    weapon_set_bounce(game_state.bounce, panel_weapon_lines[1], panel_weapon_lines[1] + 25);
    weapon_set_fuse(game_state.fuse_ticks, panel_weapon_lines[1], 15);
    weapon_choose(50, 4, 2, panel_weapon_lines[1]);
}

/* 0x11a56f */
void weapon_choose_shotgun(void)
{
    weapon_choose(25, 6, 4, panel_weapon_lines[2]);
}

/* 0x11a588 */
void weapon_choose_dynamite(void)
{
    weapon_choose(75, 11, 8, panel_weapon_lines[3]);
}

/* 0x11a5a8 */
void weapon_choose_sheep(void)
{
    weapon_choose(75, 62, 19, panel_weapon_lines[24]);
}

/* 0x11a5bc: with the worm's alt_weapon_9 set, 0x11a5a8's weapon. */
void weapon_choose_mine_or_sheep(void)
{
    if (WORM.alt_weapon_9 != 0)
        weapon_choose_sheep();
    else
        weapon_choose(75, 51, 9, panel_weapon_lines[18]);
}

/* 0x11a5f4 */
void weapon_choose_blowtorch(void)
{
    weapon_choose(15, 16, 12, panel_weapon_lines[4]);
    game_state.aim_angle = 0;
}

/* 0x11a61c */
void weapon_choose_drill(void)
{
    weapon_choose(15, 20, 13, panel_weapon_lines[5]);
}

/* 0x11a638: not before turns_played has reached opt_teleport_delay times match_team_count. */
void weapon_choose_teleport(void)
{
    if (opt_teleport_delay * match_team_count <= game_state.turns_played) {
        weapon_choose(0, 22, 11, panel_weapon_lines[6]);
        game_state.choosing_point = 1;
        game_state.teleport_pointer = 1;
        game_state.teleport_out_ticks = 0;
        game_state.teleport_in_ticks = 0;
        game_state.pointer_qx = game_state.view_qx + 640;
        game_state.pointer_qy = game_state.view_qy + 320;
    }
}

/* 0x11a6a8 */
void weapon_choose_fire_punch(void)
{
    weapon_choose(30, 25, 6, panel_weapon_lines[7]);
}

/* 0x11a6c8 */
void weapon_choose_kamikaze(void)
{
    weapon_choose(50, 31, 17, panel_weapon_lines[8]);
    game_state.kamikaze_state = 0;
    game_state.kamikaze_ticks = 0;
    game_state.aim_angle = 0;
}

/* 0x11a6f7 */
void weapon_choose_dragonball(void)
{
    weapon_choose(30, 34, 7, panel_weapon_lines[9]);
}

/* 0x11a70b: with the worm's alt_weapon_3 set, 0x11a768's weapon. */
void weapon_choose_cluster_or_banana(void)
{
    if (WORM.alt_weapon_3 != 0) {
        weapon_choose_banana_bomb();
    } else {
        weapon_set_bounce(game_state.bounce, panel_weapon_lines[10], panel_weapon_lines[10] + 28);
        weapon_set_fuse(game_state.fuse_ticks, panel_weapon_lines[10], 18);
        weapon_choose(30, 36, 3, panel_weapon_lines[10]);
    }
}

/* 0x11a768 */
void weapon_choose_banana_bomb(void)
{
    weapon_set_bounce(game_state.bounce, panel_weapon_lines[11], panel_weapon_lines[11] + 28);
    weapon_set_fuse(game_state.fuse_ticks, panel_weapon_lines[11], 18);
    weapon_choose(50, 54, 20, panel_weapon_lines[11]);
}

/* 0x11a7b0 */
void weapon_choose_mole_bomb(void)
{
    weapon_set_bounce(game_state.bounce, panel_weapon_lines[12], panel_weapon_lines[12] + 28);
    weapon_set_fuse(game_state.fuse_ticks, panel_weapon_lines[12], 18);
    weapon_choose(50, 67, 21, panel_weapon_lines[12]);
}

/* 0x11a7ec: not before turns_played has reached opt_airstrike_delay times match_team_count. */
void weapon_choose_airstrike(void)
{
    if (opt_airstrike_delay * match_team_count <= game_state.turns_played) {
        weapon_choose(30, 38, 10, panel_weapon_lines[13]);
        game_state.pointer_qx = game_state.view_qx + 640;
        game_state.choosing_point = 1;
        game_state.pointer_qy = game_state.view_qy + 320;
    }
}

/* 0x11a849: with the worm's alt_weapon_5 set, 0x11a88a's weapon. */
void weapon_choose_uzi_or_minigun(void)
{
    if (WORM.alt_weapon_5 != 0) {
        weapon_choose_minigun();
    } else {
        weapon_choose(5, 39, 5, panel_weapon_lines[14]);
        game_state.burst_hit_x = 0;
    }
}

/* 0x11a88a */
void weapon_choose_minigun(void)
{
    weapon_choose(5, 47, 18, panel_weapon_lines[17]);
    game_state.burst_hit_x = 0;
}

/* 0x11a8b2: not before turns_played has reached opt_homing_delay times match_team_count. */
void weapon_choose_homing_missile(void)
{
    if (opt_homing_delay * match_team_count <= game_state.turns_played) {
        weapon_choose(50, 43, 1, panel_weapon_lines[16]);
        game_state.choosing_point = 1;
        game_state.homing_target_x = 0;
        game_state.pointer_qx = game_state.view_qx + 640;
        game_state.pointer_qy = game_state.view_qy + 336;
    }
}

/* 0x11a919: sets bungee_state, which choosing another weapon clears. */
void weapon_choose_bungee(void)
{
    game_state.bungee_state = 1;
    weapon_choose(0, 63, 15, panel_weapon_lines[19]);
}

/* 0x11a93d: the same with rope_state. */
void weapon_choose_ninja_rope(void)
{
    game_state.rope_state = 1;
    weapon_choose(0, 56, 14, panel_weapon_lines[20]);
}

/* 0x11a961 */
void weapon_choose_girders(void)
{
    game_state.girder_shape = 4;
    worm_default_facing();
    weapon_choose(0, 20, 16, panel_weapon_lines[15]);
    game_state.choosing_point = 1;
    game_state.pointer_qx = game_state.view_qx + 640;
    game_state.placing_girder = 1;
    game_state.reset_weapon = 1;
    game_state.pointer_qy = game_state.view_qy + 336;
}

/* 0x11a9bf */
void weapon_choose_prod(void)
{
    weapon_choose(0, 52, -1, panel_weapon_lines[21]);
}

/* 0x11a9d8: chooses what 0x11969a does with end_turn_choice at 1, ending the
 * turn's activity. */
void weapon_choose_skip_go(void)
{
    weapon_choose(0, 61, -1, panel_weapon_lines[22]);
    game_state.end_turn_choice = 1;
}

/* 0x11a9ff: the same with 2, giving up. */
void weapon_choose_surrender(void)
{
    weapon_choose(0, 61, -1, panel_weapon_lines[23]);
    game_state.end_turn_choice = 2;
}

/* 0x11aa26: the keys that act on the weapons. While a timed weapon is chosen,
 * keys 1 to 5 set its fuse and the keys of - and = its bounce. F1 to F11 each
 * choose a weapon, and a second weapon when pressed again. At the end
 * choosing_point is cleared if the team has none of the weapon in stock. */
void weapon_keys(void)
{
    game_state.fkey_pressed = 0;
    if (WORM.weapon == 4) {
        if (input_keys[0x02] != 0)
            weapon_set_fuse(50, panel_weapon_lines[1], 15);
        if (input_keys[0x03] != 0)
            weapon_set_fuse(100, panel_weapon_lines[1], 15);
        if (input_keys[0x04] != 0)
            weapon_set_fuse(150, panel_weapon_lines[1], 15);
        if (input_keys[0x05] != 0)
            weapon_set_fuse(200, panel_weapon_lines[1], 15);
        if (input_keys[0x06] != 0)
            weapon_set_fuse(250, panel_weapon_lines[1], 15);
        if (input_keys[0x0c] != 0)
            weapon_set_bounce(1, panel_weapon_lines[1], panel_weapon_lines[1] + 25);
        if (input_keys[0x0d] != 0)
            weapon_set_bounce(0, panel_weapon_lines[1], panel_weapon_lines[1] + 25);
    }
    if (WORM.weapon == 36) {
        if (input_keys[0x02] != 0)
            weapon_set_fuse(50, panel_weapon_lines[10], 18);
        if (input_keys[0x03] != 0)
            weapon_set_fuse(100, panel_weapon_lines[10], 18);
        if (input_keys[0x04] != 0)
            weapon_set_fuse(150, panel_weapon_lines[10], 18);
        if (input_keys[0x05] != 0)
            weapon_set_fuse(200, panel_weapon_lines[10], 18);
        if (input_keys[0x06] != 0)
            weapon_set_fuse(250, panel_weapon_lines[10], 18);
        if (input_keys[0x0c] != 0)
            weapon_set_bounce(1, panel_weapon_lines[10], panel_weapon_lines[10] + 28);
        if (input_keys[0x0d] != 0)
            weapon_set_bounce(0, panel_weapon_lines[10], panel_weapon_lines[10] + 28);
    }
    if (WORM.weapon == 54) {
        if (input_keys[0x02] != 0)
            weapon_set_fuse(50, panel_weapon_lines[11], 18);
        if (input_keys[0x03] != 0)
            weapon_set_fuse(100, panel_weapon_lines[11], 18);
        if (input_keys[0x04] != 0)
            weapon_set_fuse(150, panel_weapon_lines[11], 18);
        if (input_keys[0x05] != 0)
            weapon_set_fuse(200, panel_weapon_lines[11], 18);
        if (input_keys[0x06] != 0)
            weapon_set_fuse(250, panel_weapon_lines[11], 18);
        if (input_keys[0x0c] != 0)
            weapon_set_bounce(1, panel_weapon_lines[11], panel_weapon_lines[11] + 28);
        if (input_keys[0x0d] != 0)
            weapon_set_bounce(0, panel_weapon_lines[11], panel_weapon_lines[11] + 28);
    }
    if (WORM.weapon == 67) {
        if (input_keys[0x02] != 0)
            weapon_set_fuse(50, panel_weapon_lines[12], 18);
        if (input_keys[0x03] != 0)
            weapon_set_fuse(100, panel_weapon_lines[12], 18);
        if (input_keys[0x04] != 0)
            weapon_set_fuse(150, panel_weapon_lines[12], 18);
        if (input_keys[0x05] != 0)
            weapon_set_fuse(200, panel_weapon_lines[12], 18);
        if (input_keys[0x06] != 0)
            weapon_set_fuse(250, panel_weapon_lines[12], 18);
        if (input_keys[0x0c] != 0)
            weapon_set_bounce(1, panel_weapon_lines[12], panel_weapon_lines[12] + 28);
        if (input_keys[0x0d] != 0)
            weapon_set_bounce(0, panel_weapon_lines[12], panel_weapon_lines[12] + 28);
    }
    if (input_keys[0x3b] != 0) {
        game_state.acted_this_turn = 1;
        game_state.fkey_pressed = 0x3b;
        if (game_state.fkey_prev != game_state.fkey_pressed) {
            if (game_state.fkey_pressed == game_state.fkey_last)
                game_state.fkey_toggle_f1 ^= 1;
            game_state.fkey_last = game_state.fkey_pressed;
            if (game_state.fkey_toggle_f1 == 0)
                weapon_choose_bazooka();
            else
                weapon_choose_homing_missile();
        }
    }
    if (input_keys[0x3c] != 0) {
        game_state.acted_this_turn = 1;
        game_state.fkey_pressed = 0x3c;
        if (game_state.fkey_prev != game_state.fkey_pressed) {
            if (game_state.fkey_pressed == game_state.fkey_last)
                game_state.fkey_toggle_f2 ^= 1;
            game_state.fkey_last = game_state.fkey_pressed;
            if (game_state.fkey_toggle_f2 == 0)
                weapon_choose_grenade();
            else
                weapon_choose_cluster_or_banana();
        }
    }
    if (input_keys[0x3d] != 0) {
        game_state.acted_this_turn = 1;
        game_state.fkey_pressed = 0x3d;
        if (game_state.fkey_prev != game_state.fkey_pressed) {
            if (game_state.fkey_pressed == game_state.fkey_last)
                game_state.fkey_toggle_f3 ^= 1;
            game_state.fkey_last = game_state.fkey_pressed;
            if (game_state.fkey_toggle_f3 == 0)
                weapon_choose_shotgun();
            else
                weapon_choose_uzi_or_minigun();
        }
    }
    if (input_keys[0x3e] != 0) {
        game_state.acted_this_turn = 1;
        game_state.fkey_pressed = 0x3e;
        if (game_state.fkey_prev != game_state.fkey_pressed) {
            if (game_state.fkey_pressed == game_state.fkey_last)
                game_state.fkey_toggle_f4 ^= 1;
            game_state.fkey_last = game_state.fkey_pressed;
            if (game_state.fkey_toggle_f4 == 0)
                weapon_choose_fire_punch();
            else
                weapon_choose_dragonball();
        }
    }
    if (input_keys[0x3f] != 0) {
        game_state.acted_this_turn = 1;
        game_state.fkey_pressed = 0x3f;
        if (game_state.fkey_prev != game_state.fkey_pressed) {
            if (game_state.fkey_pressed == game_state.fkey_last)
                game_state.fkey_toggle_f5 ^= 1;
            game_state.fkey_last = game_state.fkey_pressed;
            if (game_state.fkey_toggle_f5 == 0)
                weapon_choose_dynamite();
            else
                weapon_choose_mine_or_sheep();
        }
    }
    if (input_keys[0x40] != 0) {
        game_state.acted_this_turn = 1;
        game_state.fkey_pressed = 0x40;
        if (game_state.fkey_prev != game_state.fkey_pressed) {
            if (game_state.fkey_pressed == game_state.fkey_last)
                game_state.fkey_toggle_f6 ^= 1;
            game_state.fkey_last = game_state.fkey_pressed;
            if (game_state.fkey_toggle_f6 == 0)
                weapon_choose_airstrike();
            else
                weapon_choose_teleport();
        }
    }
    if (input_keys[0x41] != 0) {
        game_state.acted_this_turn = 1;
        game_state.fkey_pressed = 0x41;
        if (game_state.fkey_prev != game_state.fkey_pressed) {
            if (game_state.fkey_pressed == game_state.fkey_last)
                game_state.fkey_toggle_f7 ^= 1;
            game_state.fkey_last = game_state.fkey_pressed;
            if (game_state.fkey_toggle_f7 == 0)
                weapon_choose_blowtorch();
            else
                weapon_choose_drill();
        }
    }
    if (input_keys[0x42] != 0) {
        game_state.acted_this_turn = 1;
        game_state.fkey_pressed = 0x42;
        if (game_state.fkey_prev != game_state.fkey_pressed) {
            if (game_state.fkey_pressed == game_state.fkey_last)
                game_state.fkey_toggle_f8 ^= 1;
            game_state.fkey_last = game_state.fkey_pressed;
            if (game_state.fkey_toggle_f8 == 0)
                weapon_choose_bungee();
            else
                weapon_choose_ninja_rope();
        }
    }
    if (input_keys[0x43] != 0) {
        game_state.acted_this_turn = 1;
        game_state.fkey_pressed = 0x43;
        if (game_state.fkey_prev != game_state.fkey_pressed) {
            if (game_state.fkey_pressed == game_state.fkey_last)
                game_state.fkey_toggle_f9 ^= 1;
            game_state.fkey_last = game_state.fkey_pressed;
            if (game_state.fkey_toggle_f9 == 0)
                weapon_choose_girders();
            else
                weapon_choose_skip_go();
        }
    }
    if (input_keys[0x44] != 0) {
        game_state.acted_this_turn = 1;
        game_state.fkey_pressed = 0x44;
        if (game_state.fkey_prev != game_state.fkey_pressed) {
            if (game_state.fkey_pressed == game_state.fkey_last)
                game_state.fkey_toggle_f10 ^= 1;
            game_state.fkey_last = game_state.fkey_pressed;
            if (game_state.fkey_toggle_f10 == 0)
                weapon_choose_kamikaze();
            else
                weapon_choose_surrender();
        }
    }
    if (input_keys[0x57] != 0) {
        game_state.acted_this_turn = 1;
        game_state.fkey_pressed = 0x57;
        if (game_state.fkey_prev != game_state.fkey_pressed) {
            if (game_state.fkey_pressed == game_state.fkey_last)
                game_state.fkey_toggle_f11 ^= 1;
            game_state.fkey_last = game_state.fkey_pressed;
            if (game_state.fkey_toggle_f11 == 0)
                weapon_choose_prod();
            else
                weapon_choose_mole_bomb();
        }
    }
    if (game_state.stock[game_state.current_team * 22 + game_state.stock_index] == 0)
        game_state.choosing_point = 0;
    game_state.fkey_prev = game_state.fkey_pressed;
}

/* 0x11b1ae: while the worm's jump_phase is 66: lifts it by 8 pixels if it is
 * blocked both 4 and 8 pixels up (inferred), and sets it off to the side its
 * facing says, upwards, with a sound. It ends in the call and what follows
 * it in 0x11969a. */
void worm_jump_launch(int worm)
{
    game_state.acted_this_tick = 1;
    if (game_state.worms[worm].jump_phase == 66) {
        if (worm_pixel_solid_for(worm, game_state.worms[worm].x / 512,
                       game_state.worms[worm].y / 512 - 4) == 0
            && worm_pixel_solid_for(worm, game_state.worms[worm].x / 512,
                          game_state.worms[worm].y / 512 - 8) == 0)
            game_state.worms[worm].y -= 0x800;
        if (game_state.worms[worm].facing == 0)
            game_state.worms[worm].facing = -1;
        game_state.worms[worm].last_facing =
            game_state.worms[worm].facing;
        game_state.worms[worm].speed_x =
            game_state.worms[worm].facing * 486;
        game_state.worms[worm].speed_y = -1023;
        game_state.worms[worm].jump_launched = 1;
        snd_play(random_range(0, 1) + 32, snd_pan_for_worm(worm), 255, worm);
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
int worm_walk_past_worm(int result, int worm)
{
    int x, y, mask, found, direction, other;
    uint16_t *cell;

    x = game_state.worms[worm].x / 512;
    y = game_state.worms[worm].y / 512;
    if (game_state.worms[worm].facing > 0)
        direction = 1;
    else
        direction = -1;
    game_state.cell_mask = (1 << worm) ^ 0xffff;
    mask = game_state.cell_mask;
    cell = landscape_cells[y / 2] + x / 2;
    found = mask & (cell[0] | cell[direction * 2]);
    cell = landscape_cells[(y - 8) / 2] + x / 2;
    found |= mask & cell[direction * 2];
    if (found != 0) {
        other = 0;
        while ((found & 1) == 0) {
            if (other++ >= 16)
                break;
            found >>= 1;
        }
        game_state.cell_mask = 0;
        if ((game_state.worms[worm].facing
                 == game_state.worms[other].facing
             || (game_state.worms[other].facing == 0 && direction == -1))
            && !SOLID(game_state.worms[worm].facing * 4 + x, y - 3)) {
            game_state.worms[worm].y = y << 9;
            result = -0x10000;
        } else if (game_state.worms[other].y / 512 <= y) {
            result = -0x20001;
        }
        game_state.cell_mask = mask;
        if (worm_pixel_solid_for(worm, x, y) != 0 && result > -0x20000
            && worm_pixel_solid_for(worm, x, y - 8) == 0) {
            y -= 4;
            game_state.worms[worm].y = y << 9;
            game_state.worms[worm].speed_y = 0;
        }
    }
    return result;
}

/* 0x11b566: one step of a worm that walks, in `direction` (inferred). Nothing
 * happens while turn_actions_left and retreat_ticks are 0, unless its weapon is
 * 11 or 51. */
void worm_walk_step(int worm, int direction)
{
    int x, y, result, out0, out1;

    if (game_state.turn_actions_left != 0 || game_state.worms[worm].weapon == 11
        || game_state.worms[worm].weapon == 51
        || game_state.retreat_ticks != 0) {
        game_state.acted_this_tick = 1;
        x = game_state.worms[worm].x / 512;
        y = game_state.worms[worm].y / 512;
        result = worm_ground_step_no_cells(worm, x, y, &out0, &out1, direction);
        if (worm == game_state.current_worm)
            result = worm_walk_past_worm(result, worm);
        if (result > -0x20000
            || direction != game_state.worms[worm].facing) {
            game_state.worms[worm].last_facing =
                game_state.worms[worm].facing;
            if (direction != game_state.worms[worm].facing)
                game_state.walk_step_wait = 4;
            if (game_state.walk_step_wait != 0) {
                game_state.walk_step_wait--;
                game_state.worms[worm].anim_frame = 0;
            } else {
                game_state.worms[worm].walk_step = direction * 176;
            }
            game_state.worms[worm].walking = 1;
            game_state.worms[worm].facing = direction;
        }
        if (result <= -0x20000) {
            game_state.worms[worm].draw_x =
                game_state.worms[worm].x;
            game_state.worms[worm].draw_y =
                game_state.worms[worm].y;
        }
    }
}

/* 0x11b6b2: with the right weapon and shot_power at 16, the keys of the up and
 * down arrows (by their scan codes, 0x48 and 0x50) move aim_angle one step
 * within -64 and 64. For weapons 16 and 31 the step then becomes 32, wrapping,
 * with a pause of 8 ticks. */
void weapon_aim_keys(void)
{
    int turn;

    if (game_state.aim_step_wait != 0)
        game_state.aim_step_wait--;
    if (game_state.aim_step_wait == 0 && game_state.burst_ticks == 0
        && game_state.shot_power == 16 && game_state.choosing_point == 0
        && (WORM.weapon == 0 || WORM.weapon == 4 || WORM.weapon == 36
            || WORM.weapon == 67 || WORM.weapon == 11
            || WORM.weapon == 54 || WORM.weapon == 16
            || WORM.weapon == 31 || WORM.weapon == 39
            || WORM.weapon == 47 || WORM.weapon == 43
            || WORM.weapon == 6 || WORM.weapon == 56)) {
        turn = 0;
        if (input_keys[0x48] != 0 && game_state.aim_angle < 64) {
            turn = 1;
            game_state.acted_this_tick = 1;
            game_state.aim_angle++;
            worm_default_facing();
            WORM.refresh_ticks = 1;
        }
        if (input_keys[0x50] != 0 && game_state.aim_angle > -64) {
            game_state.acted_this_tick = 1;
            game_state.aim_angle--;
            worm_default_facing();
            turn = -1;
            WORM.refresh_ticks = 1;
        }
        if (WORM.weapon == 16) {
            game_state.aim_step_wait = 8;
            if (turn > 0) {
                if (game_state.aim_angle-- < 32)
                    game_state.aim_angle += 32;
            }
            if (turn < 0) {
                if (game_state.aim_angle++ > -32)
                    game_state.aim_angle -= 32;
            }
        } else if (WORM.weapon == 31) {
            game_state.aim_step_wait = 8;
            if (turn > 0) {
                if (game_state.aim_angle-- < 64)
                    game_state.aim_angle += 32;
            }
            if (turn < 0) {
                if (game_state.aim_angle++ > -64)
                    game_state.aim_angle -= 32;
            }
        }
    }
}

/* 0x11b8a1: while dig_ticks is set, the key of scan code 0x39 sets
 * dig_stop_requested, unless fire_key_held is set. At dig_ticks 1 it ends what
 * the current worm is doing (inferred): moves it to the animation 41 entries
 * on, or for weapon 20 to none, and nudges it as dig_step_y says. */
void weapon_dig_stop(void)
{
    if (game_state.dig_ticks == 0)
        return;
    if (input_keys[0x39] != 0 && game_state.fire_key_held == 0)
        game_state.dig_stop_requested = 1;
    if (game_state.dig_ticks != 1)
        return;
    WORM.refresh_ticks = 1;
    if (WORM.weapon == 20) {
        WORM.animation = 0;
        WORM.anim_frame = 0;
        WORM.picture_dx = 0;
        WORM.picture_dy = 0;
    } else {
        WORM.animation = WORM.animation + 41;
        WORM.anim_frame = worm_animations[WORM.animation].first_frame << 4;
        WORM.picture_dx = worm_animations[WORM.animation].offset_x;
        WORM.picture_dy = worm_animations[WORM.animation].offset_y;
    }
    game_state.shot_power = 16;
    game_state.dig_ticks = 0;
    game_state.dig_step_x = 0;
    game_state.turn_actions_left = 0;
    game_state.settle_ticks = 50;
    if (game_state.dig_step_y != 0) {
        if (WORM.weapon == 20) {
            WORM.y -= 0x200;
            WORM.x += WORM.facing << 10;
        } else if (game_state.dig_step_y >= 0) {
            WORM.y -= 0x600;
        }
    }
}

/* 0x11ba43: whether the landscape is solid anywhere on a diagonal of 8 pixels
 * about the point at a quarter of pointer_qx and pointer_qy. */
int weapon_teleport_target_solid(void)
{
    int x, y, i, px, py, found;

    found = 0;
    x = game_state.pointer_qx / 4 - 2;
    y = game_state.pointer_qy / 4 - 2;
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
 * in stock, input_mouse_left is set and the point chosen is clear. */
void weapon_teleport_tick(void)
{
    if (game_state.teleport_out_ticks != 0) {
        if (--game_state.teleport_out_ticks == 0)
            WORM.animation = 23;
        else if (game_state.teleport_out_ticks == 12)
            snd_play(18, snd_pan_for_worm(game_state.current_worm), 255,
                       game_state.current_worm);
    }
    if (game_state.teleport_in_ticks != 0 && --game_state.teleport_in_ticks == 0) {
        WORM.animation = 24;
        WORM.speed_y = 0x300;
        game_state.turn_actions_left = 0;
        game_state.settle_ticks = 1600;
        snd_play(18, snd_pan_for_worm(game_state.current_worm), 255,
                   game_state.current_worm);
    }
    if (game_state.one_shot_used == 0
        && game_state.stock[game_state.current_worm / 4 * 22
                                 + game_state.stock_index] != 0
        && input_mouse_left != 0 && input_mouse_left_prev == 0 && panel_visible == 0
        && WORM.weapon == 22 && !weapon_teleport_target_solid()) {
        game_state.one_shot_used = 1;
        view_aim_at_current_worm_free();
        turn_replay_start_record();
        worm_default_facing();
        game_state.shot_power = 17;
        game_state.turn_clock_stopped = 1;
        game_state.choosing_point = 0;
        game_state.idle_ticks = 500;
        WORM.anim_frame = 0;
        WORM.animation = 0;
        WORM.moved_this_turn = 1;
        WORM.anim_frame = 0;
        game_state.teleport_out_ticks = 75;
        weapon_take_from_stock();
        weapon_line_write_stock(game_state.weapon_line);
        msg_show(game_state.weapon_line);
        snd_play(49, snd_pan_for_worm(game_state.current_worm), 255,
                   game_state.current_worm);
    }
}

/* 0x11bd19: the same for weapon 38, after the countdown airstrike_wait. */
void weapon_airstrike_tick(void)
{
    if (game_state.airstrike_wait != 0 && --game_state.airstrike_wait == 0) {
        game_state.turn_actions_left = 0;
        weapon_airstrike_start();
    }
    if (game_state.one_shot_used == 0 && input_mouse_left != 0 && input_mouse_left_prev == 0
        && panel_visible == 0 && WORM.weapon == 38
        && game_state.stock[game_state.current_worm / 4 * 22
                                 + game_state.stock_index] != 0) {
        game_state.one_shot_used = 1;
        snd_play(66, snd_pan_for_worm(game_state.current_worm), 255,
                   game_state.current_worm);
        worm_default_facing();
        game_state.turn_clock_stopped = 1;
        game_state.shot_power = 16;
        game_state.choosing_point = 0;
        game_state.idle_ticks = 500;
        game_state.airstrike_wait = 1;
        game_state.airstrike_started = 1;
        WORM.anim_frame = 0;
        weapon_take_from_stock();
        weapon_line_write_stock(game_state.weapon_line);
        msg_show(game_state.weapon_line);
        turn_replay_start_record();
    }
}

/* 0x11be4d: with weapon 43 and choosing_point set, once input_mouse_left is: takes
 * the point at a quarter of pointer_qx and pointer_qy as the target
 * (inferred). */
void weapon_homing_take_target(void)
{
    if (input_mouse_left != 0 && input_mouse_left_prev == 0 && WORM.weapon == 43
        && game_state.choosing_point != 0) {
        view_aim_at_current_worm_free();
        worm_default_facing();
        game_state.shot_power = 16;
        game_state.homing_target_set = 1;
        game_state.homing_target_x = game_state.pointer_qx / 4;
        game_state.homing_target_y = game_state.pointer_qy / 4 - 2;
        game_state.idle_ticks = 500;
        game_state.choosing_point = 0;
    }
}

/* 0x11beed: moves a three-way blink on: clears label_hidden of every worm, or
 * sets it, or sets it for all but the current worm's team, and waits 12
 * ticks. */
void worm_cycle_labels(void)
{
    int i, first;

    game_state.blink_phase = (game_state.blink_phase + 1) % 3;
    if (game_state.blink_phase == 0) {
        for (i = 0; i < 16; i++)
            game_state.worms[i].label_hidden = 0;
    } else if (game_state.blink_phase == 1) {
        for (i = 0; i < 16; i++)
            game_state.worms[i].label_hidden = 1;
        first = game_state.current_worm & ~3;
        for (i = first; i < first + 4; i++)
            game_state.worms[i].label_hidden = 0;
    } else if (game_state.blink_phase == 2) {
        for (i = 0; i < 16; i++)
            game_state.worms[i].label_hidden = 1;
    }
    game_state.settle_ticks = 12;
}

/* 0x11bfa1: one tick of the current worm's turn under the player's hands: the
 * clock and the countdowns, the keys that move, aim, fire, jump (Enter) and
 * pass the view on (Alt with M, inferred). */
void turn_player_tick(void)
{
    int worm, sound, team, i;

    if ((game_state.turn_ticks_left == 0 && game_state.settle_ticks == 0
         && game_state.time_out_handled != 0)
        || (game_state.turn_actions_left == 0 && game_state.settle_ticks == 0))
        turn_tick();
    if (game_state.turn_ticks_left != 0 && game_state.turn_ticks_left <= 300
        && game_state.turn_ticks_left % 50 == 0 && game_state.turn_clock_stopped == 0)
        snd_play(30, snd_pan_for_worm(game_state.current_worm), 255,
                   game_state.current_worm);
    worm = game_state.current_worm;
    if (game_state.worms[worm].jump_phase != 0)
        worm_jump_launch(worm);
    if (game_state.retreat_ticks != 0) {
        game_state.turn_actions_left = 1;
        game_state.controls_locked = 0;
        input_keys[0x39] = 0;
        worm_sight_off = 1;
        if (--game_state.retreat_ticks == 0) {
            game_state.turn_actions_left = 0;
            game_state.controls_locked = 1;
        }
    }
    if (game_state.controls_locked == 0) {
        game_state.acted_this_tick = 0;
        if (game_state.turn_ticks_left == 0 && game_state.settle_ticks == 0
            && game_state.time_out_handled == 0) {
            game_state.turn_clock_stopped = 1;
            game_state.controls_locked = 1;
            msg_queue(msg_times_up, 0, 50);
            game_state.settle_ticks = 50;
            game_state.time_out_handled = 1;
            game_state.placing_girder = 0;
            snd_play(45, snd_pan_for_worm(game_state.current_worm), 255,
                       game_state.current_worm);
        }
        if (opt_turn_seconds == 70)
            game_state.turn_ticks_left = 3549;
        weapon_dig_stop();
        weapon_teleport_tick();
        weapon_airstrike_tick();
        weapon_homing_take_target();
        if (game_state.bungee_state == 1
            && game_state.stock[game_state.current_team * 22
                                     + game_state.stock_index] != 0)
            rope_bungee_check_fall();
        if (input_keys[0x53] != 0 && game_state.settle_ticks == 0)
            worm_cycle_labels();
        if (input_keys[0x39] == 0)
            game_state.fire_key_held = 0;
        if (input_keys[0x2e] != 0)
            view_aim_at_current_worm_free();
        if (game_state.worms[worm].weapon == 38
            || game_state.worms[worm].weapon == 22)
            input_keys[0x39] = 0;
        if (game_state.worms[worm].animation == 15
            || (game_state.worms[worm].animation == 0
                && game_state.worms[worm].jump_phase == 0)) {
            if (game_state.turn_actions_left != 0 && game_state.turn_ticks_left > 150
                && game_state.idle_ticks-- <= 0
                && game_state.worms[worm].jump_phase == 0) {
                game_state.worms[worm].animation = 15;
                game_state.worms[worm].anim_frame = 0;
                game_state.idle_ticks = 500;
            }
            if (input_keys[0x39] != 0 && game_state.end_turn_choice != 0)
                turn_skip_or_surrender();
            if (input_keys[0x39] != 0)
                worm_default_facing();
            if (input_keys[0x39] != 0
                && game_state.worms[worm].facing != 0
                && game_state.turn_actions_left != 0
                && (game_state.stock[worm / 4 * 22 + game_state.stock_index]
                        != 0
                    || game_state.worms[worm].weapon == 52
                    || game_state.shotgun_paid != 0)
                && game_state.placing_girder == 0 && game_state.turn_ticks_left > 2
                && game_state.teleport_out_ticks == 0 && game_state.teleport_in_ticks == 0
                && abs(game_state.worms[worm].speed_y) < 256) {
                WORM.refresh_ticks = 1;
                game_state.fire_key_held = 1;
                game_state.turn_clock_stopped = 1;
                if (game_state.worms[worm].weapon == 43) {
                    if (game_state.homing_target_x != 0) {
                        game_state.acted_this_tick = 1;
                        game_state.settle_ticks = 50;
                        game_state.shot_power += 2;
                    } else {
                        game_state.turn_clock_stopped = 0;
                    }
                } else {
                    game_state.acted_this_tick = 1;
                    game_state.settle_ticks = 50;
                    if (game_state.shot_power == 16
                        && (game_state.worms[worm].weapon == 0
                            || game_state.worms[worm].weapon == 43
                            || game_state.worms[worm].weapon == 4
                            || game_state.worms[worm].weapon == 36
                            || game_state.worms[worm].weapon == 67
                            || game_state.worms[worm].weapon == 54)) {
                        /* One of three sounds; no other value comes back. */
                        switch (random_range(0, 2)) {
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
                        snd_play(sound, snd_pan_for_worm(game_state.current_worm), 255,
                                   game_state.current_worm);
                    }
                    game_state.shot_power += 2;
                    if (game_state.worms[worm].weapon == 6
                        || game_state.worms[worm].weapon == 34
                        || game_state.worms[worm].weapon == 25
                        || game_state.worms[worm].weapon == 31
                        || game_state.worms[worm].weapon == 51
                        || game_state.worms[worm].weapon == 47
                        || game_state.worms[worm].weapon == 52
                        || game_state.worms[worm].weapon == 16
                        || game_state.worms[worm].weapon == 20
                        || game_state.worms[worm].weapon == 56
                        || game_state.worms[worm].weapon == 62
                        || game_state.worms[worm].weapon == 39) {
                        game_state.shot_power = 17;
                        input_keys[0x39] = 0;
                    }
                }
            }
            if (game_state.bungee_state != 0) {
                game_state.shot_power = 16;
                input_keys[0x39] = 0;
                game_state.turn_clock_stopped = 0;
            } else if ((game_state.one_shot_used == 0 && game_state.shot_power != 16
                        && input_keys[0x39] == 0)
                       || game_state.shot_power > 150) {
                weapon_fire();
                input_keys[0x1c] = 0;
            }
            if (game_state.turn_actions_left != 0
                && (game_state.acted_this_turn == 0 || game_state.retreat_ticks == 0)) {
                weapon_aim_keys();
                if (game_state.weapon_locked == 0 && game_state.shot_power == 16)
                    weapon_keys();
            }
            game_state.worms[worm].walk_step = 0;
            game_state.worms[worm].walking = 0;
            if (input_keys[0x4b] != 0 || input_keys[0x4d] != 0)
                game_state.sight_hidden = 1;
            if (game_state.worms[worm].speed_y <= 0x200
                && game_state.worms[worm].speed_y >= 0
                && game_state.turn_actions_left != 0 && game_state.turn_ticks_left != 0
                && game_state.fire_key_held == 0 && game_state.teleport_out_ticks == 0
                && game_state.teleport_in_ticks == 0 && game_state.choosing_point == 0) {
                if (input_keys[0x4b] != 0
                    && game_state.worms[worm].jump_phase == 0)
                    worm_walk_step(worm, -1);
                if (input_keys[0x4d] != 0
                    && game_state.worms[worm].jump_phase == 0)
                    worm_walk_step(worm, 1);
                if (input_keys[0x1c] != 0
                    && game_state.worms[worm].speed_y == 0
                    && game_state.worms[worm].jump_phase == 0
                    && game_state.worms[worm].thrown == 0
                    && worm_pixel_solid_for(worm,
                                  game_state.worms[worm].x / 512,
                                  game_state.worms[worm].y / 512 + 1)
                           != 0
                    && input_keys[0x39] == 0) {
                    game_state.acted_this_tick = 1;
                    game_state.jump_stall_ticks = 0;
                    game_state.worms[worm].jump_phase = 0x92;
                    game_state.worms[worm].walk_step = 0;
                    worm_default_facing();
                }
                game_state.cell_mask = 0xffff;
            }
            if (opt_worm_select != 0 && game_state.acted_this_turn == 0
                && input_keys[0x38] != 0 && input_keys[0x32] != 0
                && worm_select_wait == 0 && ai_playing == 0) {
                team = game_state.current_team;
                i = 0;
                do {
                    turn_switch_worm();
                    WORM.moved_this_turn = 0;
                } while (team != game_state.current_team && i++ < 16);
                game_state.acted_this_tick = 0;
                view_aim_at_current_worm_free();
                worm_select_wait = 25;
            }
        }
        if (game_state.acted_this_tick != 0) {
            if (game_state.retreat_ticks != 0)
                view_hold_ticks = 25;
            game_state.acted_this_turn = 1;
            game_state.worms[worm].moved_this_turn = 1;
            game_state.idle_ticks = 500;
            if (game_state.worms[worm].animation == 15) {
                game_state.worms[worm].animation = 0;
                game_state.worms[worm].anim_frame = 0;
            }
        }
        if (worm_select_wait != 0)
            worm_select_wait--;
    } else {
        WORM.walking = 0;
    }
}

/* 0x11c78b: a worm that was thrown (thrown set, moving sideways) hits
 * another whose cell is its own, two to a side or four up in the cell map: if
 * that one is at rest it is sent flying at the same speed, with a sound.
 * Returns whether it met one. */
int worm_thrown_hits_worm(int worm)
{
    uint16_t (*row)[480];
    int column, found, other, hit;

    hit = 0;
    if (game_state.kamikaze_flying == 0 && game_state.worms[worm].thrown != 0
        && game_state.worms[worm].speed_x != 0) {
        game_state.cell_mask = (1 << worm) ^ 0xffff;
        row = &landscape_cells[game_state.worms[worm].y / 512 / 2];
        column = game_state.worms[worm].x / 512 / 2;
        found = (row[0][column] & game_state.cell_mask) | (row[0][column - 2] & game_state.cell_mask)
                | (row[-4][column] & game_state.cell_mask) | (row[0][column + 2] & game_state.cell_mask);
        if (found != 0) {
            other = 0;
            while ((found & 1) == 0) {
                if (other++ >= 16)
                    break;
                found >>= 1;
            }
            hit = 1;
            if (game_state.worms[other].speed_x == 0
                && game_state.worms[other].speed_y == 0
                && game_state.worms[other].animation == 0) {
                game_state.worms[other].speed_x =
                    game_state.worms[worm].speed_x;
                game_state.worms[other].speed_y = 0;
                game_state.worms[other].thrown = 1;
                game_state.worms[other].jump_phase = 0;
                if (game_state.worms[worm].speed_x > 0)
                    game_state.worms[other].facing = 1;
                else
                    game_state.worms[other].facing = -1;
                game_state.worms[other].last_facing =
                    game_state.worms[other].facing;
                snd_play(random_range(0, 2) + 6, snd_pan_for_worm(worm), 255, worm);
            }
        }
    }
    return hit;
}

/* 0x11c928 */
void worm_end_jump(int worm)
{
    game_state.worms[worm].jump_launched = 0;
    game_state.worms[worm].anim_frame = 0;
    game_state.worms[worm].refresh_ticks = 1;
    game_state.worms[worm].animation = 0;
    game_state.worms[worm].jump_phase = 0;
    game_state.worms[worm].speed_x = 0;
}

/* 0x11c95e */
void worm_land_fire_punch(int worm)
{
    game_state.worms[worm].animation = 30;
    game_state.worms[worm].anim_frame = 0;
    game_state.worms[worm].speed_x = 0;
}

/* 0x11c982 */
void worm_stop_thrown(int worm)
{
    game_state.worms[worm].thrown = 0;
    game_state.worms[worm].speed_x = 0;
    game_state.worms[worm].speed_y = 0;
    game_state.worms[worm].ground_slope = 0;
    game_state.worms[worm].animation = 12;
    game_state.worms[worm].anim_frame = 0;
}

/* 0x11c9b8 */
void worm_land_jump_hard(int worm)
{
    game_state.worms[worm].speed_x = 0;
    game_state.worms[worm].speed_y = 0;
    game_state.worms[worm].jump_phase = 0;
    game_state.worms[worm].animation = 14;
    game_state.worms[worm].anim_frame = 0;
    snd_play(25, snd_pan_for_worm(worm), 255, worm);
}

/* 0x11ca06 */
void worm_land_thrown_hard(int worm)
{
    game_state.worms[worm].speed_x = 0;
    game_state.worms[worm].speed_y = 0;
    game_state.worms[worm].thrown = 0;
    game_state.worms[worm].animation = 13;
    game_state.worms[worm].anim_frame = 0;
    snd_play(20, snd_pan_for_worm(worm), 255, worm);
}

/* 0x11ca4c: what a flying worm at (x, y) in pixels does about the landscape:
 * it grunts when it starts up against a ceiling, bounces off a wall, and with
 * `landed` set comes down, leaving its body drawn into the landscape if it was
 * thrown and is slow. It then stops or slows the slides. The abs() around a
 * comparison is the original's. */
void worm_collide_landscape(int worm, int landed, int x, int y)
{
    int column, bounced;

    worm_thrown_hits_worm(worm);
    bounced = 0;
    game_state.cell_mask = 0;
    if (SOLID(x, y - 8) && game_state.worms[worm].speed_y < 0) {
        if (game_state.fire_punch_used == 0)
            game_state.worms[worm].speed_y =
                -game_state.worms[worm].speed_y;
        if (abs(game_state.worms[worm].speed_y > 64))
            snd_play(random_range(0, 2) + 3, snd_pan_for_worm(worm), 255, worm);
    }
    if ((SOLID(x - 3, y - 4)
         && game_state.worms[worm].speed_x < 0)
        || (SOLID(x + 4, y - 4)
            && game_state.worms[worm].speed_x > 0)) {
        bounced = 1;
        game_state.worms[worm].speed_x =
            -game_state.worms[worm].speed_x * 60 / 100;
        game_state.worms[worm].x =
            (x << 9) | (game_state.worms[worm].x & 0x1ff);
        if (game_state.worms[worm].thrown != 0) {
            game_state.worms[worm].facing =
                -game_state.worms[worm].facing;
            game_state.worms[worm].last_facing =
                game_state.worms[worm].facing;
        }
    }
    if (landed != 0) {
        bounced = 1;
        if (game_state.worms[worm].jump_phase != 0
            && game_state.worms[worm].speed_y > 0x600)
            worm_land_jump_hard(worm);
        if (game_state.worms[worm].thrown != 0) {
            if (game_state.worms[worm].facing > 0)
                column = game_state.worms[worm].draw_x / 512 - 13
                         - game_state.worms[worm].picture_dx;
            else
                column = game_state.worms[worm].picture_dx
                         + (game_state.worms[worm].draw_x / 512 - 3);
            landscape_cut_shape(game_state.worms[worm].picture, landscape_pixels, column,
                       game_state.worms[worm].picture_dy
                           + (game_state.worms[worm].draw_y / 512 - 12),
                       16, 16, 320, 960);
            if (abs(game_state.worms[worm].speed_x) < 256
                && game_state.worms[worm].speed_y > 0x700) {
                worm_land_thrown_hard(worm);
            } else {
                if (game_state.worms[worm].speed_y > 0x200)
                    snd_play(random_range(0, 2) + 3, snd_pan_for_worm(worm), 255,
                               worm);
                if (landscape_slippery != 0)
                    game_state.worms[worm].bounce_roll = 1;
            }
        }
        if (game_state.worms[worm].animation == 29)
            worm_land_fire_punch(worm);
        game_state.worms[worm].speed_y = 0;
        game_state.worms[worm].y =
            (y << 9) | (game_state.worms[worm].y & 0x1ff);
    }
    if (game_state.worms[worm].jump_phase != 0) {
        if (game_state.worms[worm].speed_x == 0
            || game_state.worms[worm].speed_y == 0)
            game_state.jump_stall_ticks++;
        if ((abs(game_state.worms[worm].speed_x) < 0x380
             && game_state.worms[worm].speed_y == 0)
            || game_state.jump_stall_ticks > 4)
            worm_end_jump(worm);
    }
    if (game_state.worms[worm].thrown != 0) {
        if ((SOLID(x, y) || SOLID(x, y + 1) || bounced != 0)
            && abs(game_state.worms[worm].speed_x) < 102
            && abs(game_state.worms[worm].speed_y) < 102)
            worm_stop_thrown(worm);
    }
    if (game_state.worms[worm].speed_y == 0)
        game_state.worms[worm].speed_x =
            game_state.worms[worm].speed_x * game_state.ground_friction / 256;
}

/* 0x11cfe9: one tick of the worms' movement. One worm a tick, in turn, falls
 * if nothing is under it, and the current one if it is at rest. Then every
 * worm that is moving moves: it is lifted out of the landscape, falls, flies
 * by 0x12a406 or 0x12b02a, and is taken out if it has left the landscape. */
void worm_move_all(void)
{
    int x;
    int y;
    int old_x;
    int worm;
    int old_y;
    int hit;
    int out1;
    int out0;

    game_state.cell_mask = 0;
    game_state.fall_check_worm++;
    game_state.fall_check_worm &= 15;
    worm = game_state.fall_check_worm;
    if (worm != game_state.current_worm
        && game_state.worms[worm].x != 0
        && game_state.worms[worm].thrown == 0
        && !SOLID(game_state.worms[game_state.fall_check_worm].x / 512,
                  game_state.worms[game_state.fall_check_worm].y
                      / 512)) {
        game_state.worms[game_state.fall_check_worm].speed_y += 0x200;
    } else if (worm == game_state.current_worm && WORM.x != 0
               && WORM.thrown == 0 && WORM.speed_y == 0
               && WORM.walking == 0 && WORM.jump_phase == 0
               && !SOLID(
                   game_state.worms[game_state.fall_check_worm].x / 512,
                   game_state.worms[game_state.fall_check_worm].y
                       / 512)) {
        game_state.worms[game_state.fall_check_worm].speed_y += 0x80;
    }
    for (worm = 0; worm < 16; worm++) {
        if (game_state.worms[worm].x != 0
            && (game_state.worms[worm].speed_x != 0
                || game_state.worms[worm].speed_y != 0
                || game_state.worms[worm].walk_step != 0
                || game_state.worms[worm].animation != 0
                || game_state.worms[worm].jump_launched != 0
                || game_state.worms[worm].thrown != 0)) {
            if (game_state.worms[worm].walk_step != 0
                || game_state.worms[worm].speed_x != 0
                || game_state.worms[worm].thrown != 0
                || game_state.worms[worm].animation != 0)
                game_state.worms[worm].label_hidden = 1;
            game_state.worms[worm].x +=
                game_state.worms[worm].walk_step;
            game_state.worms[worm].walk_step = 0;
            if (worm == game_state.current_worm && game_state.dig_ticks != 0
                && game_state.worms[worm].weapon == 20
                && !SOLID(game_state.worms[worm].x / 512,
                          game_state.worms[worm].y / 512 + 5)) {
                if (game_state.drill_piece_phase++ % 3 == 0)
                    weapon_drill_carve(worm);
                game_state.worms[worm].y += 0x400;
            }
            if (worm != game_state.current_worm
                || (game_state.dig_ticks == 0 && game_state.teleport_in_ticks == 0
                    && game_state.worms[worm].animation != 24
                    && game_state.kamikaze_flying == 0)) {
                x = game_state.worms[worm].x / 512;
                y = game_state.worms[worm].y / 512;
                if (y > 8) {
                    while (landscape_pixels[y * 960 + x] != 128) {
                        y--;
                        game_state.worms[worm].y = y << 9;
                        game_state.worms[worm].speed_y = 0;
                    }
                }
                game_state.worms[worm].x +=
                    game_state.worms[worm].speed_x;
                game_state.worms[worm].y +=
                    game_state.worms[worm].speed_y;
                game_state.cell_mask = 0;
                old_x = x;
                old_y = y;
                if (!SOLID(x, y + 1) || y < 8)
                    game_state.worms[worm].speed_y +=
                        game_state.gravity;
                x = game_state.worms[worm].x / 512;
                y = game_state.worms[worm].y / 512;
                if (game_state.kamikaze_flying == 0) {
                    if (worm == game_state.current_worm
                        && game_state.worms[worm].jump_phase != 0
                        && game_state.worms[worm].speed_y < 0)
                        hit = landscape_trace_line(&x, &y, old_x, old_y, &out1, &out0);
                    else
                        hit = worm_trace_line_for(worm, &x, &y, old_x, old_y, &out1,
                                         &out0);
                    game_state.cell_mask = 0;
                } else {
                    hit = landscape_trace_line(&x, &y, old_x, old_y, &out1, &out0);
                }
                if (y > 8
                    && (worm != game_state.current_worm
                        || game_state.fire_punch_rising == 0
                        || game_state.worms[worm].speed_y >= 0))
                    worm_collide_landscape(worm, hit, x, y);
                if (game_state.worms[worm].jump_phase > 65) {
                    game_state.worms[worm].y = y << 9;
                    game_state.worms[worm].speed_y = 0;
                }
                if (game_state.worms[worm].speed_y > 0x800) {
                    if (worm == game_state.current_worm
                        && game_state.released_from_line == 0) {
                        game_state.turn_actions_left = 0;
                        if (opt_fall_damage != 0 && game_state.fall_damage_done == 0) {
                            game_state.fall_damage_done = 1;
                            worm_add_damage(worm,
                                       game_state.worms[worm].speed_y
                                               / 512
                                           + random_range(-1, 2));
                        }
                    }
                    game_state.worms[worm].thrown = 1;
                    game_state.worms[worm].jump_phase = 0;
                }
                if (worm == game_state.current_worm && hit != 0)
                    game_state.released_from_line = 0;
                if (game_state.worms[worm].x < 0
                    || game_state.worms[worm].x > 960 * 512
                    || y > 382) {
                    replay_worms_out++;
                    worm_take_out(worm);
                }
            }
        }
    }
}

/* 0x11d67a: puts a worm's picture back when a move ends, and returns a number
 * the cases leave in one local. With animation at 10 the worm is first drawn
 * out and its position cleared. With opt_worm_retreat set, a weapon whose picture
 * was in its last stage starts retreat_ticks. */
int worm_animation_end(int worm)
{
    int n, old, found;

    if (game_state.worms[worm].animation == 10) {
        if (game_state.worms[worm].facing > 0)
            n = -8;
        else
            n = 2;
        weapon_blast_add(game_state.worms[worm].x - ((n + 12) << 9),
                   game_state.worms[worm].y - 0x3000, 25, 30, 10);
        if ((uint32_t)game_state.worms[worm].x < 960 * 512
            && game_state.worms[worm].y < 382 * 512)
            worm_death_debris_add(game_state.worms[worm].x,
                       game_state.worms[worm].y, worm);
        game_state.worms[worm].x = 0;
    }
    game_state.worms[worm].refresh_ticks = 2;
    if (game_state.dig_ticks != 0
        && (game_state.worms[worm].weapon == 16
            || game_state.worms[worm].weapon == 20)) {
        if (game_state.dig_stop_requested != 0)
            game_state.dig_ticks = 1;
        else
            game_state.dig_ticks--;
        n = game_state.worms[worm].animation;
        game_state.worms[worm].anim_frame = (worm_animations[n].first_frame + 6)
                                               << 4;
        game_state.worms[worm].y += game_state.dig_step_y;
        if (game_state.worms[worm].facing == 1)
            game_state.worms[worm].x += game_state.dig_step_x;
        else
            game_state.worms[worm].x -= game_state.dig_step_x;
        game_state.worms[worm].draw_x =
            game_state.worms[worm].x;
        game_state.worms[worm].draw_y =
            game_state.worms[worm].y;
    } else if (game_state.worms[worm].animation >= 25
               && game_state.worms[worm].animation <= 29) {
        if (game_state.worms[worm].speed_y < -102)
            n = 27;
        if (abs(game_state.worms[worm].speed_y) <= 102)
            n = 28;
        if (game_state.worms[worm].speed_y > 102)
            n = 29;
        game_state.worms[worm].animation = n;
        game_state.worms[worm].anim_frame = worm_animations[n].first_frame << 4;
    } else {
        old = game_state.worms[worm].animation;
        game_state.worms[worm].animation = 0;
        n = game_state.worms[worm].weapon;
        game_state.worms[worm].picture_dx = worm_animations[n].offset_x;
        game_state.worms[worm].picture_dy = worm_animations[n].offset_y;
        game_state.worms[worm].anim_frame = worm_animations[n].first_frame << 4;
        if (opt_worm_retreat != 0) {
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
                game_state.settle_ticks = 50;
                game_state.retreat_ticks = opt_worm_retreat * 50;
            }
        }
    }
    return n;
}

/* 0x11d980: the sprite of a worm in flight, and its offset from the worm in
 * picture_dx and picture_dy: rolling if it was thrown, somersaulting after a
 * jump otherwise (the pictures' meaning inferred). */
int worm_flight_frame(int worm)
{
    int frame;

    game_state.settle_ticks = 50;
    if (game_state.worms[worm].thrown != 0) {
        game_state.worms[worm].jump_phase = 0;
        if (game_state.worms[worm].bounce_roll != 0) {
            game_state.worms[worm].anim_frame =
                (game_state.worms[worm].anim_frame + 2) & 63;
            frame = game_state.worms[worm].anim_frame / 16 + 311;
            game_state.worms[worm].picture_dx = -4;
            game_state.worms[worm].picture_dy = -2;
        } else {
            game_state.worms[worm].anim_frame =
                (game_state.worms[worm].anim_frame + 4) & 127;
            frame = game_state.worms[worm].anim_frame / 16 + 303;
            game_state.worms[worm].picture_dx = -4;
            game_state.worms[worm].picture_dy = -2;
        }
    } else {
        game_state.worms[worm].jump_phase -= 4;
        if (game_state.worms[worm].jump_phase <= 1)
            game_state.worms[worm].jump_phase += 64;
        frame = 9 - (game_state.worms[worm].jump_phase - 1) / 16 + 530;
        game_state.worms[worm].picture_dx = -3;
        game_state.worms[worm].picture_dy = 0;
    }
    return frame;
}

/* 0x11da8d: returns what it puts in aim_animation, or 0 for a weapon
 * without. */
int worm_aim_animation(int worm)
{
    int sprite;

    sprite = 0;
    switch ((unsigned)game_state.worms[worm].weapon) {
    case 0:
        if (game_state.aim_angle > 16)
            sprite = 3;
        else if (game_state.aim_angle < -16)
            sprite = 2;
        else
            sprite = 1;
        game_state.worms[worm].aim_animation = sprite;
        break;
    case 43:
        if (game_state.aim_angle > 16)
            sprite = 46;
        else if (game_state.aim_angle < -16)
            sprite = 45;
        else
            sprite = 44;
        game_state.worms[worm].aim_animation = sprite;
        break;
    case 6:
        if (game_state.aim_angle > 16)
            sprite = 9;
        else if (game_state.aim_angle < -16)
            sprite = 8;
        else
            sprite = 7;
        game_state.worms[worm].aim_animation = sprite;
        break;
    case 39:
        if (game_state.aim_angle > 16)
            sprite = 42;
        else if (game_state.aim_angle < -16)
            sprite = 41;
        else
            sprite = 40;
        game_state.worms[worm].aim_animation = sprite;
        break;
    case 47:
        if (game_state.aim_angle > 16)
            sprite = 50;
        else if (game_state.aim_angle < -16)
            sprite = 49;
        else
            sprite = 48;
        game_state.worms[worm].aim_animation = sprite;
        break;
    case 16:
        sprite = 17;
        if (game_state.dig_step_x != 0) {
            if (game_state.aim_angle > 16)
                sprite = 19;
            else if (game_state.aim_angle < -16)
                sprite = 18;
        }
        game_state.worms[worm].aim_animation = sprite;
        break;
    }
    return sprite;
}

/* 0x11dbf1: fills in entry n of the table at 0x16e1dc, and the offsets at
 * 0x16f6dc, for an aim in the direction of (dx, dy): sideways, up, down or
 * diagonal, in the mirrored sheet for a negative dx. */
void weapon_kamikaze_picture(int n, int dx, int dy)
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
        weapon_kamikaze_draw_dx = 0;
        weapon_kamikaze_draw_dy = -2;
        weapon_kamikaze_hit_dx = 0;
        weapon_kamikaze_hit_dy = 0;
    } else if (dx == 0 && dy != 0) {
        if (dy > 0) {
            picture = 0x380;
            if (WORM.facing == -1)
                offset_x = 2;
            else
                offset_x = 0;
            offset_y = -9;
            part = 64;
            weapon_kamikaze_draw_dx = -5;
            weapon_kamikaze_draw_dy = -2;
            weapon_kamikaze_hit_dx = -14;
            weapon_kamikaze_hit_dy = 6;
        } else {
            picture = 0x37c;
            offset_x = 3;
            offset_y = 10;
            part = 0;
            weapon_kamikaze_draw_dx = -4;
            weapon_kamikaze_draw_dy = -2;
            weapon_kamikaze_hit_dx = -11;
            weapon_kamikaze_hit_dy = -4;
        }
    } else if (dx != 0 && dy != 0) {
        if (dy > 0) {
            picture = 0x37f;
            if (dx > 0) {
                weapon_kamikaze_hit_dx = -2;
                offset_x = -1;
            } else {
                offset_x = -5;
                weapon_kamikaze_hit_dx = -6;
            }
            offset_y = -3;
            part = 48;
            weapon_kamikaze_draw_dx = 0;
            weapon_kamikaze_draw_dy = 0;
            weapon_kamikaze_hit_dy = 10;
        } else {
            picture = 0x37d;
            if (dx > 0) {
                offset_x = -2;
                weapon_kamikaze_hit_dx = 0;
            } else {
                offset_x = -6;
                weapon_kamikaze_hit_dx = -4;
            }
            offset_y = 3;
            part = 16;
            weapon_kamikaze_draw_dx = 0;
            weapon_kamikaze_draw_dy = -7;
            weapon_kamikaze_hit_dy = -6;
        }
    }
    worm_animations[n].offset_x = offset_x;
    worm_animations[n].offset_y = offset_y;
    worm_animations[n].first_frame = picture;
    worm_animations[n].last_frame = picture + 1;
    if (dx < 0)
        weapon_kamikaze_sheet_pos = gfx_sprite_sheet_mirrored[384] + 224 + part;
    else
        weapon_kamikaze_sheet_pos = gfx_sprite_sheet[384] + 224 + part;
}

/* 0x11dddb: what the current worm's weapon does when its animation reaches
 * entry n (inferred): most weapons are let go here. */
void weapon_animation_action(int n)
{
    int worm, offset;

    worm = game_state.current_worm;
    switch ((unsigned)n) {
    case 5:
        weapon_fire_timed(4);
        game_state.shot_power = 16;
        game_state.settle_ticks = 50;
        game_state.turn_actions_left--;
        break;
    case 37:
        weapon_fire_timed(36);
        game_state.shot_power = 16;
        game_state.settle_ticks = 50;
        game_state.turn_actions_left--;
        break;
    case 68:
        weapon_fire_timed(67);
        game_state.shot_power = 16;
        game_state.settle_ticks = 50;
        game_state.turn_actions_left--;
        break;
    case 55:
        weapon_fire_timed(54);
        game_state.shot_power = 16;
        game_state.settle_ticks = 50;
        game_state.turn_actions_left--;
        break;
    case 1:
    case 2:
    case 3:
        weapon_fire_shot(0);
        game_state.shot_power = 16;
        game_state.settle_ticks = 50;
        game_state.turn_actions_left--;
        break;
    case 44:
    case 45:
    case 46:
        weapon_fire_shot(2);
        game_state.choosing_point = 0;
        game_state.shot_power = 16;
        game_state.settle_ticks = 50;
        game_state.turn_actions_left--;
        break;
    case 7:
    case 8:
    case 9:
        weapon_fire_shot(1);
        game_state.shot_power = 16;
        game_state.settle_ticks = 50;
        game_state.turn_actions_left--;
        break;
    case 39:
        weapon_fire_shot(1);
        game_state.shot_power = 16;
        game_state.settle_ticks = 50;
        game_state.turn_actions_left--;
        break;
    case 47:
        weapon_fire_shot(1);
        game_state.shot_power = 16;
        game_state.settle_ticks = 50;
        game_state.turn_actions_left--;
        break;
    case 22:
        game_state.shot_power = 16;
        game_state.worms[worm].x =
            (game_state.pointer_qx / 4 + 4) << 9;
        game_state.worms[worm].y =
            (game_state.pointer_qy / 4 + 2) << 9;
        game_state.worms[worm].draw_x =
            game_state.worms[worm].x;
        game_state.worms[worm].draw_y =
            game_state.worms[worm].y;
        view_aim_at_current_worm_free();
        game_state.teleport_in_ticks = 75;
        game_state.settle_ticks = 50;
        break;
    case 26:
        game_state.shot_power = 16;
        weapon_fire_punch_carve(worm);
        game_state.punch_piece_phase = 0;
        game_state.fire_punch_rising = 1;
        if (worm_pixel_solid_for(worm, game_state.worms[worm].x / 512,
                       game_state.worms[worm].y / 512 - 4) == 0)
            game_state.worms[worm].y -= 0x800;
        game_state.worms[worm].speed_y = -1535;
        game_state.settle_ticks = 50;
        game_state.turn_actions_left = 0;
        snd_play(52, snd_pan_for_worm(worm), 255, worm);
        break;
    case 32:
        game_state.kamikaze_flying = 1;
        game_state.worms[worm].animation = 33;
        game_state.worms[worm].anim_frame = 0;
        if (game_state.kamikaze_state == 0) {
            game_state.kamikaze_state = 1;
            game_state.kamikaze_ticks = 0;
        }
        game_state.settle_ticks = 50;
        n++;
        game_state.turn_actions_left = 0;
        weapon_kamikaze_picture(n, game_state.aim_dx * 0x8800 / 256,
                   -(game_state.aim_dy * 0x8800 / 256));
        game_state.worms[worm].anim_frame = worm_animations[n].first_frame << 4;
        break;
    case 33:
        if (game_state.worms[worm].speed_x == 0
            && abs(game_state.worms[worm].speed_y) < 128)
            snd_play(37, snd_pan_for_worm(game_state.current_worm), 255,
                       game_state.current_worm);
        game_state.worms[worm].speed_x =
            game_state.aim_dx * 0x8800 / 256;
        game_state.worms[worm].speed_y =
            -(game_state.aim_dy * 0x8800 / 256);
        game_state.worms[worm].anim_frame = worm_animations[n].first_frame << 4;
        game_state.settle_ticks = 50;
        break;
    case 35:
        weapon_fire_shot(34);
        game_state.shot_power = 16;
        game_state.turn_actions_left = 0;
        game_state.settle_ticks = 50;
        break;
    case 53:
        game_state.shot_power = 16;
        game_state.turn_actions_left = 0;
        game_state.settle_ticks = 50;
        offset = -0xc00;
        if (game_state.worms[worm].facing > 0)
            offset = 0xa00;
        if (weapon_box_hits_other_worm(game_state.worms[worm].x + offset,
                       game_state.worms[worm].y - 0x800, 0x1000,
                       0x2400)
            != 0) {
            game_state.worms[game_state.found_worm].thrown = 1;
            game_state.worms[game_state.found_worm].anim_frame = 0;
            game_state.worms[game_state.found_worm].facing =
                game_state.worms[worm].facing;
            game_state.worms[game_state.found_worm].speed_x =
                game_state.worms[worm].facing << 9;
            game_state.worms[game_state.found_worm].speed_y = 0;
            snd_play(random_range(0, 2) + 3,
                       snd_pan_for_worm(game_state.current_worm), 64,
                       game_state.current_worm);
        }
        break;
    case 64:
        game_state.worms[worm].animation = 65;
        game_state.worms[worm].anim_frame = 0;
        game_state.settle_ticks = 50;
        snd_play(46, snd_pan_for_worm(game_state.current_worm), 255,
                   game_state.current_worm);
        break;
    case 65:
        game_state.bungee_state = 3;
        game_state.worms[worm].animation = 0;
        game_state.worms[worm].anim_frame = 0;
        game_state.settle_ticks = 50;
        break;
    }
}

/* 0x11e41c: draws a piece into the landscape beside where the worm was,
 * facing its way. */
void weapon_drill_carve(int worm)
{
    const uint8_t *picture;
    int x, y;

    x = game_state.worms[worm].draw_x / 512;
    y = game_state.worms[worm].draw_y / 512 - 3;
    if (game_state.worms[worm].facing == 1) {
        picture = gfx_sprite_sheet[688] + 240;
        x -= 2;
    } else {
        picture = gfx_sprite_sheet_mirrored[688] + 240;
        x -= 14;
    }
    landscape_cut_shape(picture, landscape_pixels, x, y - 2, 16, 8, 320, 960);
}

/* 0x11e490: one tick of a worm that digs (inferred), with entry n of the table
 * at 0x16e1dc its animation: whoever is just ahead is thrown back and hurt by
 * weapon_damage of the current worm, and when the animation reaches its seventh
 * step the worm digs and drops. */
void weapon_drill_tick(int worm, int n)
{
    int x, y, offset, direction;

    x = game_state.worms[worm].draw_x / 512;
    y = game_state.worms[worm].draw_y / 512;
    if (game_state.worms[worm].facing == 1)
        offset = 2;
    else
        offset = -4;
    if (weapon_box_hits_other_worm((x + offset) << 9, y << 9, 0x1400, 0x1400) != 0) {
        game_state.worms[game_state.found_worm].thrown = 1;
        game_state.worms[game_state.found_worm].anim_frame = 0;
        game_state.worms[game_state.found_worm].y -= 0x200;
        if (game_state.worms[game_state.found_worm].x
            < WORM.x)
            direction = -1;
        else
            direction = 1;
        game_state.worms[game_state.found_worm].speed_x =
            direction * 0x300;
        worm_add_damage(game_state.found_worm, WORM.weapon_damage);
    }
    game_state.dig_step_x = 0;
    if (game_state.worms[worm].anim_frame
        == (worm_animations[n].first_frame + 6) << 4) {
        if (SOLID(x, y + 4))
            snd_play(53, snd_pan_for_worm(worm), 255, worm);
        game_state.dig_step_y = 0x600;
        weapon_drill_carve(worm);
        if (worm_pixel_solid_for(worm, x + 8, y + 10) == 0) {
            game_state.worms[worm].speed_y += game_state.gravity;
            game_state.worms[worm].y +=
                game_state.worms[worm].speed_y;
            game_state.worms[worm].draw_y =
                game_state.worms[worm].y;
        } else {
            game_state.worms[worm].speed_y = 0;
        }
    }
    if (y > 376)
        game_state.dig_ticks = 1;
}

/* 0x11e6d6: every third call, draws another piece into the landscape under a
 * rising worm. */
void weapon_fire_punch_carve(int worm)
{
    const uint8_t *picture;
    int left, x, y;

    if (game_state.worms[worm].facing == 1) {
        picture = gfx_sprite_sheet[688] + 304;
        left = -4;
    } else {
        picture = gfx_sprite_sheet_mirrored[688] + 304;
        left = -12;
    }
    x = game_state.worms[worm].draw_x / 512 + left;
    y = game_state.worms[worm].draw_y / 512 - 15;
    if (game_state.punch_piece_phase == 0
        && game_state.worms[worm].speed_y < 0)
        landscape_cut_shape(picture, landscape_pixels, x, y, 16, 14, 320, 960);
    game_state.punch_piece_phase = (game_state.punch_piece_phase + 1) % 3;
}

/* 0x11e77f: one tick of a worm that flies sideways across the landscape
 * (inferred): whoever is just ahead is thrown and hurt, once; after it has hit
 * the landscape it blows up; and at the landscape's sides it is taken out. It
 * draws the picture 0x11dbf1 chose along the way. */
void weapon_kamikaze_tick(int worm)
{
    const uint8_t *picture;
    int hit_x, offset, hit_y, x, y;

    offset = 0;
    game_state.cell_mask = 0;
    x = game_state.worms[worm].x / 512;
    y = game_state.worms[worm].y / 512 - 6;
    picture = weapon_kamikaze_sheet_pos;
    if (game_state.worms[worm].facing == -1)
        x -= 12;
    else
        offset = 8;
    hit_x = (x + 5 + game_state.worms[worm].facing * (weapon_kamikaze_hit_dx + 8)) << 9;
    hit_y = (y + 2 + weapon_kamikaze_hit_dy) << 9;
    if (weapon_box_hits_other_worm(hit_x, hit_y, 0x1400, 0x1400) != 0
        && game_state.worms[game_state.found_worm].thrown == 0) {
        game_state.worms[game_state.found_worm].thrown = 1;
        game_state.worms[game_state.found_worm].speed_x =
            game_state.worms[worm].facing * 0x600;
        game_state.worms[game_state.found_worm].speed_y = -0xa00;
        game_state.worms[game_state.found_worm].facing =
            game_state.worms[worm].facing;
        game_state.worms[game_state.found_worm].y -= 0x200;
        worm_add_damage(game_state.found_worm, 30);
        snd_play(11, snd_pan_for_worm(game_state.current_worm), 0x80,
                   game_state.current_worm);
    }
    if (game_state.kamikaze_state != 0) {
        game_state.kamikaze_ticks++;
        if (SOLID(x + offset, y + 6)) {
            if (game_state.kamikaze_state > 0)
                game_state.kamikaze_state = 2;
            if (game_state.kamikaze_state <= 0 || game_state.kamikaze_ticks > 25) {
                weapon_blast_add(game_state.worms[worm].x - 0x3000,
                           game_state.worms[worm].y - 0x4000,
                           0x26, 0x32, 0);
                game_state.kamikaze_state = 0;
                game_state.kamikaze_flying = 0;
                game_state.worms[worm].x = 0;
                game_state.worms[worm].energy = 0;
                game_state.worms[worm].pending_damage = 0;
                game_state.shot_power = 16;
                game_state.turn_actions_left = 0;
            }
        } else if (game_state.kamikaze_state == 2 && game_state.kamikaze_ticks > 25) {
            game_state.kamikaze_state = -game_state.kamikaze_state;
        }
    }
    view_follow_point(x, y, game_state.worms[worm].speed_x,
               game_state.worms[worm].speed_y);
    x += weapon_kamikaze_draw_dx * game_state.worms[worm].facing;
    y += weapon_kamikaze_draw_dy;
    if (x > 0 && x < 952 && y > 8 && y < 382) {
        landscape_cut_shape(picture, landscape_pixels, x, y - 2, 16, 14, 320, 960);
    } else {
        if (x <= 0)
            landscape_cut_shape(picture, landscape_pixels, -2, y - 2, 16, 14, 320, 960);
        game_state.worms[worm].x = 0x78200;
        worm_take_out(worm);
    }
    game_state.cell_mask = 0xffff;
}

/* 0x11eae5: marks the point of the 320x168 view that shows (x, y) of the
 * landscape. Nothing calls it. */
void view_mark_point(int x, int y)
{
    x -= game_state.view_qx / 4;
    y -= game_state.view_qy / 4;
    if (x > 0 && x < 320 && y > 0 && y < 168)
        gfx_screen_buffer[y * 320 + x] = 1;
}

/* 0x11eb40: one tick of a worm that tunnels along (inferred), level, uphill or
 * downhill by the aim, with entry n of the table at 0x16e1dc its animation:
 * whoever is just ahead is thrown back and hurt by weapon_damage of the current
 * worm, and at every whole frame from the seventh on it draws into the
 * landscape and the worm drops. */
void weapon_blowtorch_tick(int worm, int n)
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
    game_state.turn_ticks_left++;
    facing = game_state.worms[worm].facing;
    slope = 0;
    game_state.dig_step_y = 0;
    if (facing == 1) {
        picture = gfx_sprite_sheet[690];
        left = -2;
        box_x = 6;
    } else {
        picture = gfx_sprite_sheet_mirrored[690];
        left = -14;
        box_x = -6;
    }
    frame_row = (game_state.worms[worm].anim_frame / 16
                 - worm_animations[n].first_frame) * 16 - 96;
    if (facing == 1) {
        step_x = 7;
        step_y = 9;
    } else {
        step_x = 5;
        step_y = 9;
    }
    if (facing == 1
        && game_state.aim_angle <= -16) {
        game_state.dig_step_y = 0x400;
        slope = 2;
        frame_row += 80;
        box_y = 0;
        left += facing;
        step_x = 5;
        step_y = 10;
    }
    if (facing == 1
        && game_state.aim_angle >= 16) {
        game_state.dig_step_y = -0x400;
        slope = -1;
        box_y = -8;
        frame_row += 160;
        left -= 3;
        step_x = 10;
        step_y = 13;
    }
    if (facing == -1
        && game_state.aim_angle >= 16) {
        game_state.dig_step_y = -0x400;
        slope = -1;
        box_y = -8;
        frame_row += 160;
        left += 3;
        step_x = 2;
        step_y = 11;
    }
    if (facing == -1
        && game_state.aim_angle <= -16) {
        game_state.dig_step_y = 0x400;
        slope = 2;
        frame_row += 80;
        left--;
        box_y = 0;
        step_x = 8;
        step_y = 11;
    }
    x = game_state.worms[worm].draw_x / 512;
    y = game_state.worms[worm].draw_y / 512;
    if (weapon_box_hits_other_worm((x + box_x) << 9, (y + box_y) << 9, 0x600, 0x1400) != 0) {
        game_state.worms[game_state.found_worm].thrown = 1;
        game_state.worms[game_state.found_worm].anim_frame = 0;
        game_state.worms[game_state.found_worm].y -= 0x200;
        if (game_state.worms[game_state.found_worm].x
            < WORM.x)
            direction = -1;
        else
            direction = 1;
        game_state.worms[game_state.found_worm].speed_x =
            direction * 0x300;
        game_state.worms[game_state.found_worm].facing = direction;
        game_state.worms[game_state.found_worm].speed_y = -0x180;
        worm_add_damage(game_state.found_worm, WORM.weapon_damage);
        snd_play(random_range(0, 2) + 3, snd_pan_for_worm(worm), 255, worm);
    }
    if ((worm_animations[n].first_frame + 6) * 16
        == game_state.worms[worm].anim_frame)
        snd_play(44, snd_pan_for_worm(worm), 32, worm);
    if ((worm_animations[n].first_frame + 6) * 16
            <= game_state.worms[worm].anim_frame
        && (game_state.worms[worm].anim_frame & 15) == 0) {
        game_state.dig_step_x = 0x600;
        x = game_state.worms[worm].draw_x / 512 + left;
        y = game_state.worms[worm].draw_y / 512 - 11 + slope;
        landscape_cut_shape(picture + frame_row, landscape_pixels, x, y, 16, 13, 320, 960);
        x += step_x;
        y += step_y;
        if (slope == 0)
            y += 4;
        if (worm_pixel_solid_for(worm, x, y) == 0 || y > 382)
            game_state.dig_ticks = 1;
    }
}

/* 0x11ef72: one tick of the animation of a worm, entry n of the table at
 * 0x16e1dc: runs what the weapons do while it plays, plays their sounds,
 * advances it, goes on to the next at its end (0x11d67a) and lets the weapon
 * act at its frame. Entry 0 stands for the one numbered by the weapon.
 * Returns the frame. */
int worm_animate(int worm, int n)
{
    int frame;

    if (worm != game_state.current_worm
        || (worm == game_state.current_worm && WORM.animation != 0))
        game_state.settle_ticks = 50;
    if (game_state.worms[worm].weapon == 16
        && game_state.dig_ticks != 0
        && game_state.worms[worm].anim_frame != 0)
        weapon_blowtorch_tick(worm, n);
    if (game_state.worms[worm].weapon == 20
        && game_state.dig_ticks != 0)
        weapon_drill_tick(worm, n);
    if (game_state.fire_punch_rising != 0 && WORM.speed_y != 0)
        weapon_fire_punch_carve(worm);
    if (game_state.worms[worm].weapon == 31
        && game_state.kamikaze_flying != 0)
        weapon_kamikaze_tick(worm);
    if (game_state.worms[worm].animation == 13
        && (worm_animations[n].first_frame + 28) * 16
               == game_state.worms[worm].anim_frame)
        snd_play(10, snd_pan_for_worm(worm), 255, worm);
    if (game_state.worms[worm].animation == 25
        && (worm_animations[n].first_frame + 6) * 16
               == game_state.worms[worm].anim_frame)
        snd_play(52, snd_pan_for_worm(worm), 255, worm);
    if (game_state.worms[worm].animation == 15
        && (worm_animations[n].first_frame + 5) * 16
               == game_state.worms[worm].anim_frame) {
        if (game_state.turn_ticks_left > 500) {
            if (random_range(0, 1) == 0)
                snd_play(28, snd_pan_for_worm(worm), 255, worm);
            else
                snd_play(48, snd_pan_for_worm(worm), 255, worm);
        } else if (game_state.turn_ticks_left > 150) {
            snd_play(34, snd_pan_for_worm(worm), 255, worm);
        }
    }
    if (game_state.worms[worm].animation == 0) {
        game_state.worms[worm].anim_frame +=
            worm_animations[game_state.worms[worm].weapon].frame_step;
        game_state.worms[worm].picture_dx =
            worm_animations[game_state.worms[worm].weapon].offset_x;
        game_state.worms[worm].picture_dy =
            worm_animations[game_state.worms[worm].weapon].offset_y;
    } else {
        game_state.worms[worm].anim_frame += worm_animations[n].frame_step;
        game_state.worms[worm].picture_dx = worm_animations[n].offset_x;
        game_state.worms[worm].picture_dy = worm_animations[n].offset_y;
    }
    if (worm_animations[n].frame_step > 0) {
        if (game_state.worms[worm].anim_frame < worm_animations[n].first_frame * 16)
            game_state.worms[worm].anim_frame = worm_animations[n].first_frame * 16;
        if (game_state.worms[worm].anim_frame >= worm_animations[n].last_frame * 16)
            n = worm_animation_end(worm);
    } else {
        if (game_state.worms[worm].anim_frame < worm_animations[n].last_frame * 16)
            game_state.worms[worm].anim_frame = worm_animations[n].first_frame * 16;
        if (game_state.worms[worm].anim_frame - 4
            <= worm_animations[n].last_frame * 16)
            n = worm_animation_end(worm);
    }
    frame = game_state.worms[worm].anim_frame / 16;
    if (worm_animations[n].action_frame * 16 <= game_state.worms[worm].anim_frame
        && game_state.shot_power != 16)
        weapon_animation_action(n);
    return frame;
}

/* 0x11f2dd: one tick of a worm's walking animation (inferred), the entry of the
 * table at 0x16e1dc numbered by its weapon, at walking times its speed. At
 * its first frame the worm's position is taken over, and there or when the
 * worm has turned 0x12a346 is asked about it. Returns the frame. n is not
 * read: the caller passes 0, having chosen this over 0x11ef72 for it. */
int worm_walk_animate(int worm, int n)
{
    int weapon, frame, x, y, out0, out1, direction;

    weapon = game_state.worms[worm].weapon;
    game_state.worms[worm].anim_frame +=
        worm_animations[weapon].frame_step * game_state.worms[worm].walking;
    if (game_state.worms[worm].anim_frame < worm_animations[weapon].first_frame * 16)
        game_state.worms[worm].anim_frame =
            worm_animations[weapon].first_frame * 16;
    if (game_state.worms[worm].anim_frame
        >= worm_animations[weapon].last_frame * 16)
        game_state.worms[worm].anim_frame =
            worm_animations[weapon].first_frame * 16;
    if (game_state.worms[worm].anim_frame
        == worm_animations[weapon].first_frame * 16) {
        game_state.worms[worm].draw_x =
            game_state.worms[worm].x;
        game_state.worms[worm].draw_y =
            game_state.worms[worm].y;
    }
    if (game_state.worms[worm].anim_frame
            == worm_animations[weapon].first_frame * 16
        || game_state.worms[worm].facing
            != game_state.worms[worm].last_facing) {
        x = game_state.worms[worm].x / 512;
        y = game_state.worms[worm].y / 512;
        direction = game_state.worms[worm].facing;
        game_state.worms[worm].ground_slope =
            worm_ground_step_no_cells(worm, x, y, &out0, &out1, direction);
    }
    frame = game_state.worms[worm].anim_frame / 16;
    game_state.worms[worm].picture_dx = worm_animations[weapon].offset_x;
    game_state.worms[worm].picture_dy = worm_animations[weapon].offset_y;
    if (worm == game_state.current_worm) {
        frame += game_state.slope_frame_offset;
        if (game_state.slope_frame_offset == 5)
            game_state.worms[worm].picture_dy += 3;
        if (game_state.slope_frame_offset == 10)
            game_state.worms[worm].picture_dy--;
        game_state.slope_frame_offset = 0;
    }
    return frame;
}

/* 0x11f494: adds to the damage a worm has taken. With damage_dealt set, one
 * that has taken as much as its energy is finished at once: label_hidden marks
 * it (inferred). */
void worm_add_damage(int worm, int damage)
{
    game_state.worms[worm].pending_damage += damage;
    if (game_state.damage_dealt != 0
        && game_state.worms[worm].pending_damage
            >= game_state.worms[worm].energy) {
        game_state.worms[worm].energy = 0;
        game_state.worms[worm].pending_damage = 0;
        game_state.worms[worm].label_hidden = 1;
    }
}

/* 0x11f4d7: what the current worm's rush (inferred), with the worm at (x, y) in
 * 1/512 pixel, does to a worm just ahead: that one is thrown up and away,
 * lifted if it has no landscape just above its position, and hurt by
 * weapon_damage. It also leaves where it happened in impact_x to
 * impact_picture. */
void weapon_fire_punch_hit(int x, int y)
{
    int offset;

    offset = -0x1200;
    if (WORM.facing > 0)
        offset = 0x800;
    if (weapon_box_hits_other_worm(x + offset, y - 0x800, 0x1000, 0x4000) != 0) {
        game_state.worms[game_state.found_worm].thrown = 1;
        game_state.worms[game_state.found_worm].speed_x =
            WORM.facing * 0x300;
        game_state.worms[game_state.found_worm].speed_y = -0x400;
        game_state.cell_mask = 0;
        if (!SOLID(game_state.worms[game_state.found_worm].x / 512,
                   game_state.worms[game_state.found_worm].y / 512
                       - 2))
            game_state.worms[game_state.found_worm].y -= 0x400;
        game_state.cell_mask = 0xffff;
        game_state.worms[game_state.found_worm].facing =
            WORM.facing;
        game_state.impact_picture = gfx_sprite_sheet[38] + 240;
        game_state.impact_x = WORM.x;
        if (WORM.facing <= 0)
            game_state.impact_x -= 0x1c00;
        game_state.impact_y = WORM.y + 0xe00;
        game_state.impact_frame = 1;
        worm_add_damage(game_state.found_worm, WORM.weapon_damage);
        snd_play(11, snd_pan_for_worm(game_state.current_worm), 255,
                   game_state.current_worm);
    }
}

/* 0x11f6a8: takes over the position of a worm that is moving, running the
 * rush at animation 27, and moves it on while kamikaze_flying is set. */
void worm_update_draw_pos(int worm)
{
    if (game_state.worms[worm].jump_phase != 0
        || game_state.worms[worm].animation != 0
        || game_state.worms[worm].thrown != 0) {
        game_state.worms[worm].draw_x =
            game_state.worms[worm].x;
        game_state.worms[worm].draw_y =
            game_state.worms[worm].y;
        if (game_state.worms[worm].animation == 27)
            weapon_fire_punch_hit(game_state.worms[worm].x,
                       game_state.worms[worm].y);
    }
    if (game_state.kamikaze_flying != 0) {
        game_state.worms[worm].x +=
            game_state.worms[worm].speed_x;
        if (game_state.worms[worm].weapon == 31)
            game_state.worms[worm].y +=
                game_state.worms[worm].speed_y;
        game_state.worms[worm].draw_x =
            game_state.worms[worm].x;
        game_state.worms[worm].draw_y =
            game_state.worms[worm].y;
    }
}

/* 0x11f765: counts death_wait down, and looks over the worms still in the
 * game: the first at animation 10 starts it again, with a call of 0x11825b,
 * and ends the loop; those before it without energy have refresh_ticks set. */
void worm_death_wait_tick(void)
{
    int i;

    if (game_state.death_wait != 0) {
        game_state.settle_ticks = 50;
        game_state.death_wait--;
    }
    i = 0;
    for (; i < 16; i++) {
        if (game_state.worms[i].x != 0) {
            if (game_state.worms[i].animation == 10) {
                turn_clear_event_flags();
                game_state.settle_ticks = 50;
                game_state.death_wait = 128;
                i = 16;
            } else if (game_state.worms[i].energy == 0) {
                game_state.worms[i].refresh_ticks = 1;
            }
        }
    }
}

/* 0x11f7e4: notes that the current worm has hurt worm worm_hurt_most - 1
 * (inferred): sets flags for what is remarkable about it, and leaves in the
 * victim's last_attacker who it was. */
void turn_note_victim(void)
{
    int victim;

    victim = worm_hurt_most - 1;
    if (game_state.first_blood == 0 && victim / 4 != game_state.current_team)
        game_state.first_blood = 1;
    if (victim == game_state.current_worm)
        game_state.hurt_self = 1;
    if (victim / 4 == game_state.current_team) {
        game_state.hurt_own_team = 1;
    } else {
        if (random_range(0, 1) == 0) {
            worm_remark_victim = victim;
            game_state.hurt_enemy = 1;
        }
        if (worm_hurt_most_amount == WORM.weapon_damage)
            game_state.full_damage_hit = 1;
    }
    if (victim == game_state.last_victim) {
        worm_remark_last_victim = game_state.last_victim;
        game_state.same_victim_again = 1;
    }
    game_state.last_victim = victim;
    game_state.worms[victim].last_attacker = game_state.current_worm;
}

/* 0x11f8c7: sets turn_others_lost_more if the other worms still in the game together lose
 * more than the current one: of each, its damage up to its energy. */
void turn_compare_damage(void)
{
    int i, own, others;

    others = 0;
    turn_others_lost_more = 0;
    i = game_state.current_worm;
    if (game_state.worms[i].pending_damage > game_state.worms[i].energy)
        own = game_state.worms[i].energy;
    else
        own = game_state.worms[i].pending_damage;
    for (i = 0; i < 16; i++) {
        if (game_state.worms[i].x != 0
            && i != game_state.current_worm)
            others += game_state.worms[i].pending_damage
                              > game_state.worms[i].energy
                          ? game_state.worms[i].energy
                          : game_state.worms[i].pending_damage;
    }
    if (others > own)
        turn_others_lost_more = 1;
}

/* 0x11f943: when a turn's damage has been dealt, picks the remark about it by
 * the flags 0x11f7e4 and others left (inferred), says it in the current worm's
 * name or that of one of the worms noted, and calls 0x11825b. Some weapons and
 * worm_killed rule some of the remarks out. */
void turn_damage_remark(void)
{
    int pick;

    if (worm_hurt_most > 0)
        turn_note_victim();
    if (WORM.weapon == 38 || WORM.weapon == 36 || WORM.weapon == 67
        || WORM.weapon == 54 || WORM.weapon == 47
        || WORM.weapon == 39) {
        game_state.near_miss_other = 0;
        game_state.full_damage_hit = 0;
        game_state.long_shot_hit = 0;
    }
    if (game_state.worm_killed != 0) {
        game_state.long_shot_hit = 0;
        game_state.hurt_enemy = 0;
        game_state.same_victim_again = 0;
        game_state.full_damage_hit = 0;
    }
    if (game_state.first_blood == 1) {
        snd_play(60, snd_pan_for_worm(game_state.current_worm), 255,
                   game_state.current_worm);
        game_state.first_blood = -1;
    } else if (game_state.hurt_self != 0 && turn_others_lost_more == 0) {
        snd_play(15, snd_pan_for_worm(game_state.current_worm), 255,
                   game_state.current_worm);
    } else if (game_state.hurt_own_team != 0 && game_state.hurt_self == 0) {
        if (random_range(0, 1) == 0)
            snd_play(2, snd_pan_for_worm(game_state.current_worm), 255,
                       game_state.current_worm);
        else
            snd_play(19, snd_pan_for_worm(game_state.current_worm), 255,
                       game_state.current_worm);
    } else if (game_state.long_shot_hit != 0) {
        snd_play(54, snd_pan_for_worm(game_state.current_worm), 255,
                   game_state.current_worm);
    } else if (game_state.first_worm_out != 0) {
        snd_play(38, snd_pan_for_worm(game_state.current_worm), 255,
                   game_state.current_worm);
    } else if (game_state.full_damage_hit != 0) {
        snd_play(9, snd_pan_for_worm(game_state.current_worm), 255,
                   game_state.current_worm);
    } else if (game_state.revenge_hit != 0) {
        snd_play(0, snd_pan_for_worm(game_state.current_worm), 255,
                   game_state.current_worm);
    } else if (game_state.worm_left_landscape != 0) {
        snd_play(57, snd_pan_for_worm(game_state.current_worm), 255,
                   game_state.current_worm);
    } else if (game_state.same_victim_again != 0) {
        snd_play(39, snd_pan_for_worm(game_state.current_worm), 255, worm_remark_last_victim);
    } else if (game_state.near_miss_own != 0) {
        snd_play(24, snd_pan_for_worm(game_state.current_worm), 255,
                   game_state.current_worm);
    } else if (game_state.near_miss_other == 1) {
        snd_play(41, snd_pan_for_worm(game_state.current_worm), 255, worm_remark_near_miss);
    } else if (game_state.hurt_enemy != 0) {
        pick = random_range(0, 2);
        if (pick == 0)
            snd_play(27, snd_pan_for_worm(game_state.current_worm), 255,
                       worm_remark_victim);
        if (pick == 1)
            snd_play(35, snd_pan_for_worm(game_state.current_worm), 255,
                       worm_remark_victim);
        if (pick == 2)
            snd_play(36, snd_pan_for_worm(game_state.current_worm), 255,
                       worm_remark_victim);
    }
    turn_clear_event_flags();
}

/* 0x11fc4a: deals out the damage the worms have taken: each one's energy drops
 * by it, to 0 at least, with what 0x11138d and 0x11129c do about that, and
 * damage_display starts the display of it. At the first call damage_dealt is
 * set, which makes later damage that takes a worm's energy finish it
 * (0x11f494), and before that the remark is made. */
void worm_deal_damage(void)
{
    int i, lost;

    turn_compare_damage();
    i = 0;
    while (i < 16) {
        game_state.worms[i].label_hidden = 0;
        if (game_state.worms[i].pending_damage != 0) {
            lost = game_state.worms[i].pending_damage;
            if (lost >= game_state.worms[i].energy) {
                lost = game_state.worms[i].energy;
                game_state.worms[i].energy = 0;
                game_state.worm_killed = 1;
            } else {
                game_state.worms[i].energy -= lost;
            }
            game_state.worms[i].pending_damage = 0;
            worm_draw_energy_label(i);
            game_state.worms[i].damage_display = 0x9600;
            worm_draw_damage_label(i, lost);
            game_state.settle_ticks = 50;
            match_team_loss_flags[i / 4] = 1;
        }
        i++;
    }
    if (game_state.damage_dealt == 0)
        turn_damage_remark();
    replay_sign_blink = 0;
    game_state.damage_dealt = 1;
    game_state.self_move_weapon_used = 0;
}

/* 0x11fd16: one tick of all 16 worms: says goodbye to one that died, counts
 * down the damage display, starts the death of one without energy and a fall,
 * runs the animation of each that is doing something, moves it and chooses its
 * picture in the two sheets. */
void worm_tick_all(void)
{
    int i, n, frame, row_column, dead;

    dead = game_state.dying_worm;
    if (game_state.farewell_ticks != 0) {
        if (--game_state.farewell_ticks == 0) {
            turn_clear_event_flags();
            if (random_range(0, 1) == 0)
                snd_play(1, snd_pan_for_worm(dead), 255, dead);
            else
                snd_play(47, snd_pan_for_worm(dead), 255, dead);
        }
    }
    if (WORM.walking != 0) {
        if (WORM.ground_slope > 0x4000)
            game_state.slope_frame_offset = 5;
        if (WORM.ground_slope < -0x4000)
            game_state.slope_frame_offset = 10;
    } else {
        game_state.slope_frame_offset = 0;
    }
    worm_death_wait_tick();
    for (i = 0; i < 16; i++) {
        if (game_state.worms[i].x != 0
            && (game_state.worms[i].speed_x != 0
                || game_state.worms[i].animation != 0
                || game_state.worms[i].jump_phase != 0
                || game_state.worms[i].thrown != 0
                || game_state.worms[i].walking != 0
                || game_state.worms[i].speed_y != 0
                || game_state.worms[i].refresh_ticks != 0
                || game_state.worms[i].anim_frame != 0
                || game_state.worms[i].damage_display != 0)) {
            if (game_state.worms[i].refresh_ticks != 0)
                game_state.worms[i].refresh_ticks--;
            if (game_state.worms[i].damage_display != 0
                && game_state.worms[i].walk_step == 0
                && game_state.worms[i].speed_x == 0
                && game_state.worms[i].thrown == 0
                && game_state.teleport_in_ticks == 0
                && (game_state.worms[i].animation == 15
                    || game_state.worms[i].animation == 0)) {
                game_state.settle_ticks = 50;
                game_state.worms[i].damage_display -= 0x170;
                if (game_state.worms[i].damage_display <= 0) {
                    game_state.worms[i].damage_display = 0;
                    game_state.worms[i].label_hidden = 0;
                }
            }
            if (game_state.worms[i].energy == 0
                && game_state.worms[i].animation == 0
                && game_state.worms[i].speed_x == 0
                && game_state.worms[i].damage_display == 0
                && game_state.death_wait == 0) {
                game_state.worms[i].animation = 10;
                game_state.worms[i].anim_frame = 0;
                game_state.death_wait = 128;
                msg_queue(msg_ex_worm, i, 50);
                game_state.dying_worm = i;
                game_state.farewell_ticks = 48;
            }
            if (game_state.worms[i].jump_phase == 0
                && game_state.worms[i].speed_y > 0x300
                && game_state.worms[i].thrown == 0
                && game_state.worms[i].animation == 0)
                game_state.worms[i].jump_phase = 64;
            if (game_state.worms[i].jump_phase != 0
                || game_state.worms[i].thrown != 0) {
                frame = worm_flight_frame(i);
            } else {
                n = game_state.worms[i].animation;
                if (n == 0 && game_state.worms[i].walking == 0) {
                    game_state.worms[i].anim_frame = 0;
                    game_state.worms[i].draw_x =
                        game_state.worms[i].x;
                    game_state.worms[i].draw_y =
                        game_state.worms[i].y;
                }
                if (game_state.worms[i].speed_x == 0
                    && game_state.worms[i].walk_step == 0 && n == 0)
                    n = worm_aim_animation(i);
                if (n != 0)
                    frame = worm_animate(i, n);
                else
                    frame = worm_walk_animate(i, n);
                if (i == game_state.current_worm) {
                    if (game_state.current_worm_blasted != 0
                        && game_state.worms[i].animation == 0
                        && game_state.worms[i].weapon != 6) {
                        game_state.worms[i].picture_dx = 0;
                        frame = 0;
                        game_state.worms[i].picture_dy = 0;
                    }
                    if (input_keys[0x39] != 0 && game_state.turn_ticks_left != 0
                        && game_state.turn_actions_left != 0
                        && game_state.worms[i].animation == 0
                        && (game_state.worms[i].weapon == 4
                            || game_state.worms[i].weapon == 36)) {
                        game_state.worms[i].picture_dx = 0;
                        game_state.worms[i].picture_dy = -3;
                        frame = 500;
                    }
                }
            }
            worm_update_draw_pos(i);
            row_column = frame / 20 * (16 * 320) + frame % 20 * 16;
            if (game_state.worms[i].facing > 0)
                game_state.worms[i].picture = gfx_sprite_sheet[0] + row_column;
            else
                game_state.worms[i].picture = gfx_sprite_sheet_mirrored[0] + row_column;
            worm_cellmap_update(i);
            game_state.worms[i].picture_right = gfx_sprite_sheet[0] + row_column;
        }
    }
}

/* 0x1200d1: draws what is shown over a worm: its name and its energy, from
 * pictures kept per worm in the sheet at 0x1c8350, three to a row, and, while
 * damage_display runs, the damage rising above them. */
void view_draw_worm_labels(int worm)
{
    int rise, width;

    if (game_state.worms[worm].damage_display != 0) {
        rise = 75 - game_state.worms[worm].damage_display / 512;
        if (rise > 40)
            rise = 40;
        view_queue_sprite(view_worm_labels + 6 * 320 + 20 + worm / 3 * (12 * 320)
                       + worm % 3 * 100,
                   game_state.worms[worm].x / 512
                       - ((3 - game_state.worms[worm].damage_digits) * 5 / 2
                          + 7),
                   game_state.worms[worm].y / 512 - rise - 14,
                   15, 6);
    }
    width = game_state.worms[worm].name_length * 5;
    view_queue_sprite(view_worm_labels + worm / 3 * (12 * 320)
                   + worm % 3 * 100,
               game_state.worms[worm].x / 512
                   - width / 2,
               game_state.worms[worm].y / 512 - 20, width, 6);
    view_queue_sprite(view_worm_labels + 6 * 320 + worm / 3 * (12 * 320)
                   + worm % 3 * 100,
               game_state.worms[worm].x / 512
                   - ((3 - game_state.worms[worm].energy_digits) * 5 / 2 + 7),
               game_state.worms[worm].y / 512 - 14, 15, 6);
}

/* 0x1202d9: draws the 16 worms from the sheet of this frame's picture,
 * picture_right, or from the mirrored one for a worm that faces left, and calls
 * 0x1200d1 for one without label_hidden while zoom is 0x10000. The current
 * worm is left out while teleport_in_ticks is set. */
void view_draw_worms(void)
{
    uint8_t *picture;
    int i, x, y, left;

    for (i = 0; i < 16; i++) {
        if (game_state.worms[i].x != 0) {
            if (game_state.worms[i].label_hidden == 0
                && game_state.zoom == 0x10000)
                view_draw_worm_labels(i);
            picture = game_state.worms[i].picture_right;
            if (game_state.worms[i].facing > 0) {
                left = 3 - game_state.worms[i].picture_dx;
            } else {
                left = game_state.worms[i].picture_dx + 13;
                picture = picture - gfx_sprite_sheet[0] + gfx_sprite_sheet_mirrored[0];
            }
            x = game_state.worms[i].draw_x / 512 - left;
            y = game_state.worms[i].picture_dy
                + (game_state.worms[i].draw_y / 512 - 12);
            if (i != game_state.current_worm || game_state.teleport_in_ticks == 0)
                view_queue_sprite(picture, x, y, 16, 16);
        }
    }
}
