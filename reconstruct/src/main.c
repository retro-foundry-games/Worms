/* WRMS.EXE (Worms, Team17, 1995), code object, 0x110010-0x1160a9: part of one
 * translation unit from 0x11017c at least (docs/units.md). No tie reaches the
 * routines before it or after 0x115e1e. Its jump tables are at 0 modulo 4, so
 * the object starts at 0x110010 or 0x11017c; which is not shown. It ends
 * after 0x115e1e and by 0x1160a9: 0x11609b, which 0x115e1e installs, is kept
 * in it, which is not shown. */
/* wcc-flags: -zq -ox -s -5r */
#include <math.h>
#include <process.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "worms.h"

#pragma intrinsic(strcat)

/* One queued message. */
typedef struct {
    char *text;
    int32_t n;
    int32_t time;
} message_t;
STATIC_ASSERT(message_t_size, sizeof(message_t) == 0x0c);

typedef struct {
    int32_t write_pos;
    int32_t queued;
    int32_t read_pos;
    int32_t shown;
    int32_t showing;
} queue_state_t;
STATIC_ASSERT(queue_state_t_size, sizeof(queue_state_t) == 0x14);

/* A bar to redraw: how much of its 133 pixels is filled, and where. */
typedef struct {
    int32_t width;
    int32_t pitch;
    uint8_t *dst;
} bar_t;
STATIC_ASSERT(bar_t_size, sizeof(bar_t) == 0x0c);


/* The words a landscape can be asked for by, and two further codes are among
 * the text below. */
/* File names, in the data object. */
extern char file_path_mars_layer2[], file_path_mars_layer3[], file_path_mars_mlayer2[], file_path_mars_mlayer3[], file_path_hell_back1[];
extern char file_path_hell_back2[];
extern char file_path_set4_back2[], file_path_set4_back1[], file_path_set2_back1[], file_path_set1_back1[], file_path_set1_back2[];
extern char file_path_water[];
extern char file_path_mars_snot[], file_path_hell_lava[], file_path_forest_coltab[], file_path_forest_land[], file_path_snow_coltab[];
extern char file_path_snow_land[];
extern char file_path_mars_coltab[], file_path_mars_land[], file_path_hell_coltab[], file_path_hell_land[], file_path_desert_coltab[];
extern char file_path_desert_land[];
extern char file_path_beach_coltab[], file_path_beach_land[], file_path_candy_coltab[], file_path_candy_land[], file_path_nam_coltab[];
extern char file_path_nam_land[];
extern char file_path_junk_coltab[], file_path_junk_land[], file_path_geiger_coltab[], file_path_geiger_land[], file_path_set1_coltab[];
extern char file_path_set1_land[];
extern char file_path_set2_coltab[], file_path_set2_land[], file_path_set3_coltab[], file_path_set3_land[], file_path_set4_coltab[];
extern char file_path_set4_land[];
/* Text in the data object. */
extern char game_cd_check_path_fmt[], game_cd_insert_text[], game_cd_insert_newline[], game_cd_run_again_text[], landscape_custom_gfx_glob[];
extern char landscape_custom_gfx_fmt[];
extern char landscape_code_blank[], landscape_custom_name_fmt[], landscape_pcx_suffix[];
/* Message templates and their fixed parts, 40 characters each. */
extern char msg_get_em_part[41], msg_ex_worm_part[41], msg_team_no_more_part[41];
/* Lines of 40 characters and a terminator: the weapon names and the source
 * they are copied from. */
extern char panel_weapon_line_sources[25][41];
extern int32_t panel_bar_reset_a, panel_bar_reset_b;
extern int32_t view_top_bar_last_tick;
extern int32_t match_worms_present;
extern int32_t game_after_film_flag;
extern char *msg_demo_lines[];
extern queue_state_t msg_queue_state;
/* Per team: the value shown and the value it moves to. */
extern int32_t view_bar_redraw_bits;
extern bar_t panel_bar_redraws[6];
extern message_t msg_queue_entries[4];
extern uint8_t pal_match_copy[];
extern uint8_t panel_team_names[];
extern uint8_t panel_bottom_picture[];
extern int32_t msg_unread_value, msg_cycle_index;

extern void match_setup_sides(void);
extern void crate_restore_all_under(void);
extern void gfx_copy_screen_planar(const uint8_t *src, uint8_t *dst);
extern char landscape_code_forest[];
extern char landscape_code_mars[];
extern char landscape_code_arctic[];
extern char landscape_code_desert[];
extern char landscape_code_hades[];
extern char landscape_code_beach[];
extern char landscape_code_candy[];
extern char landscape_code_tropics[];
extern char landscape_code_junk[];
extern char landscape_code_alien[];
extern char landscape_code_666[];
extern char landscape_code_money[];
extern char landscape_code_warzone[];
extern char landscape_code_graveyard[];
extern char landscape_code_alps[];
extern char landscape_code_all[];
extern char landscape_code_1471[];
extern char msg_pause_line[];
extern char msg_pause_worm_name[];
extern char msg_pause_land_code[];
extern char msg_worm_on[];
extern char msg_cheat_on[];
extern char msg_cheat_off[];
extern char msg_centred_comment[];
extern int32_t panel_hover_column;
extern char *msg_round_slogans[];
extern int32_t landscape_change_locked;
extern int32_t game_pause_blink;
extern int32_t cd_volume_fade;
extern int32_t game_pause_key_wait;
extern int32_t landscape_code_tries;
extern int32_t landscape_request_wait;
extern int32_t panel_last_tick;
extern int32_t panel_blink_phase;
extern int32_t panel_icons_due;
extern int32_t panel_pointer_due;
extern int32_t match_extra_stock;
extern uint8_t panel_icons[];
extern int32_t panel_pointer_y;
extern int32_t panel_pointer_x;
extern int32_t game_unread_value;
extern int rt_strcmp(const char *a, const char *b);

void worm_init_all(void);
void panel_select_first_stocked(void);
void worm_draw_energy_label(int n);
void gfx_copy_rect_288(const uint8_t *src, uint8_t *dst, int width, int height, int pitch);
void view_copy_wind_rows(int start, int split, int left, int right, const uint8_t *src, uint8_t *dst);
void gfx_copy_rows_149(const uint8_t *src, uint8_t *dst);
void gfx_copy_rows_58(const uint8_t *src, uint8_t *dst);
void landscape_pick_custom_picture(void);

extern int32_t demo_sign_blink;

extern void view_draw_worms(void);
extern void weapon_timed_shot_draw(void);
extern void weapon_shots_draw(void);
extern void weapon_debris_draw(void);
extern void weapon_girder_draw(void);
extern void crate_draw(void);
extern void weapon_sheep_draw(void);

/* File names, in the data object. */
extern char file_path_loading_wrw[], file_path_loading_wct[], file_path_logo1_wrw[], file_path_logo1_wct[], file_path_logo2_wrw[];
extern char file_path_logo2_wct[];
extern int32_t game_drawing_frame;
/* The squares of 0 to 255. */
extern int32_t game_squares[256];
extern uint8_t panel_wind_bar_picture[];

extern void weapon_particles_draw(void);
extern void rope_draw(void);
extern void gfx_copy_view_linear(const uint8_t *src, uint8_t *dst);
extern void gfx_copy_view_planar(const uint8_t *src, uint8_t *dst);
/* Copies to the four planes of unchained video memory. */
extern void gfx_copy_rows_planar(const uint8_t *src, uint8_t *dst, int count);
extern void gfx_overlay_msg_line(const uint8_t *src, uint8_t *dst);

void screen_show_picture(int wait, const uint8_t *src);

/* "WORMSCD" and the text printed on the way out. */
extern char game_env_wormscd[], game_exit_mode_fmt[];
extern uint32_t game_tick_limit, game_catchup_tick;

extern void turn_player_tick(void);
extern void worm_move_all(void);
extern void worm_tick_all(void);
extern void weapon_shots_tick(void);
extern void weapon_girder_tick(void);
extern void crate_tick(void);
extern void rope_tick(void);
extern void weapon_sheep_tick(void);
extern void rope_bungee_tick(void);
extern void net_start(void);
extern void net_stop(void);
extern void game_abort_exit(void);
extern void net_tick(void);
extern void net_apply_frame(void);
/* Returns the recording's value in place of `value` while one plays. */
/* The runtime's: time, getenv and _harderr, by what the calls pass. */
extern int rt_time(int *timer);
extern char *rt_getenv(const char *name);
extern void rt_harderr(int (__far *handler)(unsigned deverr));

void game_catch_up_ticks(void);
void input_read_keys(void);
int __far game_critical_error_handler(unsigned deverr);

/* The program's name for the player of the films, its arguments and the
 * name 0x110356 gives it, in the data object. */
extern char game_film_path_fmt[], game_film_player_fmt[], game_film_arg_modex[], game_film_arg_quiet[];
extern char game_film_arg_novideo[], game_film_loader_dos4gw[], game_film_cinadd[];
/* The names of the files 0x110ea5 loads. */
extern char file_path_worms_sprites[], file_path_icons[], file_path_scorbutd[], file_path_scorbdat[];
extern char file_path_kodata[], file_path_font1[], file_path_font2[], file_path_wlogo[];
extern char file_path_frontfnt[], file_path_cross[], file_path_mars_layer2_caps[], file_path_mars_layer3_caps[];
/* Two settings that 0x110ea5 clears. */
extern int32_t match_spare_stock, menu_spare_setting;
/* The track cd_tunes was last asked to play, -1 for none (inferred). */
extern int32_t cd_tune_playing;
/* The films 0x1103a0 chooses among by cd_film_index. */
extern char *cd_film_names[12];
/* The tick counter, put aside while a film plays. */
extern int32_t cd_film_saved_ticks;

void cd_play_film(const char *name, int fade);

/* 0x110010: runs the CD's volume from `from` to `to` in steps of 8. */
void cd_fade_volume(int from, int to)
{
    int step, level;

    if (from == to)
        return;
    input_tick_save();
    if (from > to)
        step = -8;
    else
        step = 8;
    from &= -abs(step);
    to &= -abs(step);
    for (level = from; level != to; level += step) {
        gfx_wait_retrace();
        cd_set_volume(level);
    }
    input_tick_restore();
}

/* 0x110065: starts the current track again. */
void cd_restart_track(void)
{
    input_tick_save();
    cd_stop();
    cd_play_track(cd_tunes[cd_tune_playing].track);
    cd_track_ticks_left = cd_tunes[cd_tune_playing].ticks;
    input_tick_restore();
}

/* 0x110096: unless it is playing already, fades the CD out, plays entry
 * `track` of cd_tunes and fades in to `level` times opt_music_volume tenths. An
 * entry without a track only gets the first calls. */
void cd_change_track(int track, int level)
{
    if (cd_tunes[track].track == 0) {
        input_tick_save();
        cd_stop();
        cd_tune_playing = track;
    } else if (track != cd_tune_playing || cd_track_ticks_left == 0) {
        input_tick_save();
        cd_fade_volume(cd_get_volume(), 0);
        cd_stop();
        cd_play_track(cd_tunes[track].track);
        cd_tune_playing = track;
        cd_track_ticks_left = cd_tunes[track].ticks;
        cd_fade_volume(0, opt_music_volume * level / 10);
    } else {
        return;
    }
    input_tick_restore();
}

/* 0x110123: shows the screen's buffer. */
void gfx_present_buffer(void)
{
    if (gfx_planar_mode) {
        gfx_copy_screen_planar(gfx_screen_buffer, (uint8_t *)0xa0000);
        gfx_copy_screen_planar(gfx_screen_buffer, (uint8_t *)0xa4000);
        gfx_copy_screen_planar(gfx_screen_buffer, (uint8_t *)0xa8000);
        gfx_copy_screen_planar(gfx_screen_buffer, (uint8_t *)0xac000);
    } else {
        gfx_copy_screen(gfx_screen_buffer, (uint8_t *)0xa0000);
    }
}

/* 0x11017c: plays the film of a name from the CD with another program, and
 * puts the sound and the screen back; with `fade` it fades back in. */
void cd_play_film(const char *name, int fade)
{
    char film[128];
    char player[64];
    int i;

    cd_film_saved_ticks = input_timer_ticks;
    pal_fade_colours = 0x100;
    pal_fade_wait(0);
    for (i = 0; i < 64000; i += 4)
        *(uint32_t *)&gfx_screen_buffer[i] = 0;
    gfx_present_buffer();
    input_remove_keyboard();
    input_remove_timer();
    snd_shutdown();
    cd_fade_volume(cd_get_volume(), 0);
    cd_pause();
    sprintf(film, game_film_path_fmt, cd_path, name);
    sprintf(player, game_film_player_fmt, cd_path);
    if (gfx_planar_mode)
        spawnlp(P_WAIT, game_film_loader_dos4gw, game_film_loader_dos4gw, player, game_film_arg_novideo,
                game_film_arg_quiet, game_film_arg_modex, film, NULL);
    else
        spawnlp(P_WAIT, game_film_loader_dos4gw, game_film_loader_dos4gw, player, game_film_arg_novideo,
                game_film_arg_quiet, film, NULL);
    pal_load_vga(NULL);
    input_install_timer();
    input_install_keyboard();
    snd_init(opt_audio_quality * 1000 + 5000);
    match_preview_ticks = 1;
    view_top_bar_slide = 40;
    menu_overlay_open = 1;
    game_state.turn_clock_stopped = 1;
    input_mouse_init();
    input_mouse_poll();
    view_draw_bottom_panel();
    view_reset_power_wind_bars();
    view_draw_frame();
    if (game_after_film_flag)
        for (i = 0; i < 50560; i += 4)
            *(uint32_t *)&gfx_screen_buffer[i] = 0;
    gfx_present_buffer();
    pal_fade_colours = 0x100;
    if (fade)
        pal_fade_wait(0xff);
    pal_fade_colours = 0xb0;
    match_preview_ticks = 0;
    menu_overlay_open = 0;
    game_state.turn_clock_stopped = 0;
    input_timer_ticks = cd_film_saved_ticks;
}

/* 0x110356: nothing seen calls it. */
void cd_play_cinadd_film(void)
{
    if (gfx_planar_mode) {
        gfx_video_mode_set = 1;
        gfx_set_mode_x();
    }
    game_after_film_flag = 1;
    cd_play_film(game_film_cinadd, 1);
    cd_film_index = game_state.random_state % 10u;
}

/* 0x1103a0: if one is due, plays the next of the films. */
void cd_play_next_film(void)
{
    if (cd_film_due && opt_full_motion_video) {
        if (demo_running)
            cd_film_index = (cd_film_index + 1) % 12;
        else
            cd_film_index = (cd_film_index + 1) % 9;
        if (cd_film_index == 0 && demo_running == 0)
            cd_film_index++;
        cd_play_film(cd_film_names[cd_film_index], 0);
    }
    cd_film_due = 0;
}

/* 0x11041d */
void match_replay_save_state(void)
{
    game_replay_start = game_state;
}

/* 0x110437 */
void match_replay_restore_state(void)
{
    game_state = game_replay_start;
    worm_cellmap_update_all();
}

/* 0x110456 */
void weapon_clear_strong_bonuses(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        game_state.team_bonuses[i].strong_shell = 0;
        game_state.team_bonuses[i].strong_bomblets = 0;
        game_state.team_bonuses[i].strong_walker = 0;
    }
}

/* 0x110477: sets the state's starting values. */
void game_init_state(void)
{
    weapon_clear_strong_bonuses();
    game_state.retreat_ticks = 0;
    game_state.acted_this_turn = 0;
    game_state.zoom_change = 0;
    game_state.wind_change_pending = 0;
    landscape_undo_on = 0;
    game_state.worm_in_blast = 0;
    game_state.cell_mask = 0xffff;
    gfx_planar_mode = 0;
    gfx_page_offset = 0;
    game_state.view_target_qx = 0;
    game_state.view_qx = 0;
    game_state.view_target_qy = 0;
    game_state.view_qy = 0;
    input_mouse_x = 0x200;
    input_mouse_y = 0x200;
    input_mouse_left = 0;
    input_mouse_right = 0;
    input_mouse_prev_x = 0x200;
    input_mouse_prev_y = 0x200;
    input_mouse_left_prev = 0;
    input_mouse_right_prev = 0;
    view_sprite_count = 0;
    landscape_theme = 0;
    landscape_theme_loaded = 0;
    game_state.random_state = 0;
    game_state.random_addend = 0;
    game_state.tick_count = 0;
    game_state.unused_186e = 0;
    game_state.turn_ticks_left = 0x1356;
    game_state.current_worm = 0;
    game_state.current_team = 0;
    game_state.arrow_wait = 150;
    game_state.arrow_speed_y = 0;
    game_state.arrow_y = 0;
    game_state.shot_power = 16;
    game_state.aim_dx = 0;
    game_state.aim_dy = 0;
    game_state.aim_angle = 0;
    game_state.fuse_ticks = 150;
    game_state.idle_ticks = 500;
    game_state.typing_code = 0;
    game_state.code_cursor = 0;
    game_state.wind = 0;
    game_state.wind_shown = 0;
    game_state.wind_bar_start = 0;
    game_state.power_shown = 16;
    game_state.power_bar_start = 16;
    game_state.found_worm = 0;
    game_state.acted_this_tick = 0;
    game_state.power_drawn = 16;
    game_state.wind_drawn = 16;
    game_state.view_follow_mode = 0;
    game_state.settle_ticks = 0;
    game_state.turn_actions_left = 0;
    game_state.turn_ticks = 0x513;
    game_state.round_running = 1;
    game_state.dig_ticks = 0;
    game_state.choosing_point = 0;
    game_state.pointer_qx = 0;
    game_state.pointer_qy = 0;
    game_state.impact_x = 0;
    game_state.impact_y = 0;
    game_state.impact_frame = 0;
    game_state.impact_picture = 0;
    game_state.kamikaze_flying = 0;
    game_state.dig_step_x = 0;
    game_state.dig_step_y = 0;
    game_state.aim_step_wait = 0;
    game_state.slope_frame_offset = 0;
    game_state.zoom = 0x10000;
    game_state.view_x = 0;
    game_state.view_y = 0;
    game_state.kamikaze_state = 0;
    game_state.kamikaze_ticks = 0;
    game_state.death_wait = 0;
    game_state.teleport_out_ticks = 0;
    game_state.teleport_in_ticks = 0;
    game_state.airstrike_wait = 0;
    game_state.burst_ticks = 0;
    game_state.homing_target_x = 0;
    game_state.homing_target_y = 0;
    game_state.homing_target_set = 0;
    game_state.line_length = 150;
    game_state.rope_state = 0;
    game_state.bungee_state = 0;
    game_state.bungee_length = 0;
    game_state.homing_unread_1946 = 4;
    game_state.homing_ticks = 64;
    game_state.homing_unread_194e = 0;
    game_state.gravity = 61;
    game_state.ground_friction = 230;
    game_state.wind_max = 16;
    game_state.burst_hit_x = 0;
    game_state.burst_hit_y = 0;
    game_state.shake_size = 0;
    game_state.shake_dy = 0;
    game_state.shake_dx = 0;
    game_state.shake_phase = 0;
    game_state.girder_shape = 0;
    game_state.placing_girder = 0;
    game_state.stock_index = 0;
    game_state.weapon_line = 0;
    game_state.drop_turns = 0;
    game_state.pan_phase = 0;
    game_state.pan_zooming = 0;
    game_state.controls_locked = 0;
    game_state.teleport_pointer = 0;
    game_state.mine_pushed = 0;
    game_state.bounce = 0;
    game_state.turn_clock_stopped = 0;
    game_state.line_x = 0;
    game_state.line_y = 0;
    game_state.line_end_x = 0;
    game_state.line_end_y = 0;
    game_state.line_anchor_x = 0;
    game_state.line_anchor_y = 0;
    game_state.line_prev_x = 0;
    game_state.line_prev_y = 0;
    game_state.line_step_x = 0;
    game_state.line_step_y = 0;
    game_state.current_worm_blasted = 0;
    game_state.damage_dealt = 0;
    game_state.reset_weapon = 0;
    game_state.fire_punch_rising = 0;
    game_state.airstrike_started = 0;
    game_state.one_shot_used = 0;
    game_state.fire_punch_used = 0;
    game_state.fall_check_worm = 0;
    game_state.walk_step_wait = 0;
    game_state.sight_hidden = 0;
    game_state.jump_stall_ticks = 0;
    game_state.fire_key_held = 1;
    game_state.fkey_pressed = 0;
    game_state.fkey_prev = 0;
    game_state.fkey_last = 0;
    game_state.squash_dx = 0;
    game_state.squash_dy = 0;
    game_state.squash_ticks = 0;
    game_state.worm_killed = 0;
    game_state.dying_worm = 0;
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
    game_state.unused_1a5a = 0;
    game_state.unused_1a5e = 0;
    game_state.farewell_ticks = 0;
    game_state.dig_stop_requested = 0;
    game_state.released_from_line = 0;
    game_state.turn_ended = 0;
    game_state.punch_piece_phase = 0;
    game_state.drill_piece_phase = 0;
    game_state.blink_phase = 0;
    game_state.time_out_handled = 0;
    game_state.self_move_weapon_used = 0;
    game_state.end_turn_choice = 0;
    game_state.changing_worm = 0;
    game_state.unlock_wait = 0;
    game_state.mine_drop_ticks = 0;
    game_state.shotgun_shots = 0;
    game_state.shotgun_paid = 0;
    game_state.weapon_locked = 0;
    game_state.long_shot_hit = 0;
    game_state.long_shot_wait = -1;
    game_state.full_damage_hit = 0;
    game_state.first_worm_out = 0;
    game_state.hurt_self = 0;
    game_state.hurt_own_team = 0;
    game_state.nearby_cry_ticks = 0;
    game_state.first_blood = 0;
    game_state.worm_left_landscape = 0;
    game_state.hurt_enemy = 0;
    game_state.near_miss_own = 0;
    game_state.near_miss_other = 0;
    game_state.revenge_hit = 0;
    game_state.same_victim_again = 0;
    game_state.last_victim = 16;
    game_state.teams_left = 0;
    game_state.team_out_announced[0] = 0;
    game_state.team_out_announced[1] = 0;
    game_state.team_out_announced[2] = 0;
    game_state.team_out_announced[3] = 0;
    game_state.team_last_worm[0] = 3;
    game_state.team_last_worm[1] = 3;
    game_state.team_last_worm[2] = 3;
    game_state.team_last_worm[3] = 3;
    game_state.walker_turn_wait = 0;
    game_state.walker_jump_sound_wait = 0;
    game_state.walker_hold_frame = 0;
    game_state.fall_damage_done = 0;
    game_state.turns_played = 0;
}

/* 0x11099e: clears the first byte of each of 176 four-byte entries and scales
 * the other three by 3/4. */
void pal_darken_quarter(void)
{
    int i;
    int r, g, b;

    for (i = 0; i < 0x2c0; i += 4) {
        r = pal_base[i + 1];
        g = pal_base[i + 2];
        b = pal_base[i + 3];
        pal_base[i] = 0;
        pal_base[i + 1] = r * 192 / 256;
        pal_base[i + 2] = g * 192 / 256;
        pal_base[i + 3] = b * 192 / 256;
    }
}

/* 0x110a38 */
void landscape_load_back_layers(int theme)
{
    if (theme != landscape_backdrop_loaded) {
        switch (theme) {
        case 0:
            file_load(file_path_mars_layer2, landscape_near_layer);
            file_load(file_path_mars_layer3, landscape_far_layer);
            break;
        case 1:
            file_load(file_path_mars_mlayer2, landscape_near_layer);
            file_load(file_path_mars_mlayer3, landscape_far_layer);
            break;
        case 2:
            file_load(file_path_hell_back1, landscape_near_layer);
            file_load(file_path_hell_back2, landscape_far_layer);
            break;
        case 3:
            file_load(file_path_set4_back2, landscape_near_layer);
            file_load(file_path_set4_back1, landscape_far_layer);
            break;
        case 4:
            file_load(file_path_set4_back2, landscape_near_layer);
            file_load(file_path_set2_back1, landscape_far_layer);
            break;
        case 5:
            file_load(file_path_set1_back1, landscape_near_layer);
            file_load(file_path_set1_back2, landscape_far_layer);
            break;
        }
        landscape_backdrop_loaded = theme;
    }
}

/* 0x110b0a */
void landscape_load_water(unsigned int water)
{
    if (water != landscape_water_loaded) {
        switch (water) {
        case 0:
            file_load(file_path_water, view_water_frames);
            break;
        case 1:
            file_load(file_path_mars_snot, view_water_frames);
            break;
        case 2:
            file_load(file_path_hell_lava, view_water_frames);
            break;
        }
        landscape_water_loaded = water;
    }
}

/* 0x110b94 */
void landscape_load_theme(void)
{
    int level;
    int i;

    input_tick_save();
    level = cd_get_volume();
    cd_fade_volume(level, 0);
    cd_pause();
    input_tick_restore();
    landscape_theme_loaded = landscape_theme;
    switch (landscape_theme_loaded) {
    case 0:
        file_load(file_path_forest_coltab, pal_base);
        file_load(file_path_forest_land, landscape_object_sheet);
        landscape_load_back_layers(0);
        landscape_load_water(0);
        break;
    case 1:
        file_load(file_path_snow_coltab, pal_base);
        file_load(file_path_snow_land, landscape_object_sheet);
        landscape_load_back_layers(0);
        landscape_load_water(0);
        break;
    case 2:
        file_load(file_path_mars_coltab, pal_base);
        file_load(file_path_mars_land, landscape_object_sheet);
        landscape_load_back_layers(1);
        landscape_load_water(1);
        break;
    case 3:
        file_load(file_path_hell_coltab, pal_base);
        file_load(file_path_hell_land, landscape_object_sheet);
        landscape_load_back_layers(2);
        landscape_load_water(2);
        break;
    case 4:
        file_load(file_path_desert_coltab, pal_base);
        file_load(file_path_desert_land, landscape_object_sheet);
        landscape_load_back_layers(0);
        landscape_load_water(0);
        break;
    case 5:
        file_load(file_path_beach_coltab, pal_base);
        file_load(file_path_beach_land, landscape_object_sheet);
        landscape_load_back_layers(0);
        landscape_load_water(0);
        break;
    case 6:
        file_load(file_path_candy_coltab, pal_base);
        file_load(file_path_candy_land, landscape_object_sheet);
        landscape_load_back_layers(0);
        landscape_load_water(0);
        break;
    case 7:
        file_load(file_path_nam_coltab, pal_base);
        file_load(file_path_nam_land, landscape_object_sheet);
        landscape_load_back_layers(0);
        landscape_load_water(0);
        break;
    case 8:
        file_load(file_path_junk_coltab, pal_base);
        file_load(file_path_junk_land, landscape_object_sheet);
        landscape_load_back_layers(0);
        landscape_load_water(0);
        break;
    case 9:
        file_load(file_path_geiger_coltab, pal_base);
        file_load(file_path_geiger_land, landscape_object_sheet);
        landscape_load_back_layers(1);
        landscape_load_water(0);
        break;
    case 10:
        file_load(file_path_set1_coltab, pal_base);
        file_load(file_path_set1_land, landscape_object_sheet);
        landscape_load_back_layers(5);
        landscape_load_water(0);
        break;
    case 11:
        file_load(file_path_set2_coltab, pal_base);
        file_load(file_path_set2_land, landscape_object_sheet);
        landscape_load_back_layers(4);
        landscape_load_water(0);
        break;
    case 12:
        file_load(file_path_set3_coltab, pal_base);
        file_load(file_path_set3_land, landscape_object_sheet);
        landscape_load_back_layers(0);
        landscape_load_water(0);
        break;
    case 13:
        file_load(file_path_set4_coltab, pal_base);
        file_load(file_path_set4_land, landscape_object_sheet);
        landscape_load_back_layers(3);
        landscape_load_water(0);
        break;
    case -1:
        if (landscape_file_backdrop != 0x8888)
            landscape_load_back_layers(landscape_file_backdrop);
        landscape_load_water(landscape_file_water);
        break;
    }
    pal_base[0] = 0;
    pal_base[1] = 0;
    pal_base[2] = 0;
    pal_base[3] = 0;
    if (match_preview_ticks) {
        for (i = 0; i < 0x400; i++)
            pal_match_copy[i] = pal_base[i];
        pal_darken_quarter();
    }
    input_tick_save();
    if (game_after_film_flag == 0) {
        cd_resume();
        cd_fade_volume(0, level);
    } else {
        game_after_film_flag = 0;
        cd_change_track(16, 0);
        cd_fade_volume(0, opt_music_volume * 255 / 10);
    }
    input_tick_restore();
}

/* 0x110e85 */
void gfx_zero_transparent_bytes(uint8_t *p, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        if (*p == 128)
            *p = 0;
        p++;
    }
}

/* 0x110ea5: loads what the game keeps in memory, sets five of the options and
 * blacks out the first colour of the palette. */
void file_load_resident_data(void)
{
    file_load(file_path_water, view_water_frames);
    file_load(file_path_worms_sprites, gfx_sprite_sheet);
    file_load(file_path_icons, panel_icons);
    file_load(file_path_scorbutd, panel_bottom_picture);
    file_load(file_path_scorbdat, panel_power_bar_picture);
    file_load(file_path_kodata, panel_bar_sheet);
    file_load(file_path_font1, gfx_font8);
    file_load(file_path_font2, gfx_team_fonts);
    file_load(file_path_wlogo, menu_background);
    file_load(file_path_frontfnt, menu_font);
    file_load(file_path_cross, gfx_cross_pictures);
    file_load(file_path_mars_coltab, pal_base);
    file_load(file_path_mars_coltab, pal_fixed_colours);
    file_load(file_path_mars_layer2_caps, landscape_near_layer);
    file_load(file_path_mars_layer3_caps, landscape_far_layer);
    opt_audio_quality = 7;
    opt_max_mines = 8;
    opt_banzai = 0;
    opt_action_tracking = 1;
    menu_spare_setting = 0;
    match_spare_stock = 0;
    file_load_status();
    pal_base[0] = 0;
    pal_base[1] = 0;
    pal_base[2] = 0;
    pal_base[3] = 0;
}

/* 0x110fe9 */
void worm_arrow_reset(void)
{
    game_state.worms[game_state.current_worm].moved_this_turn = 0;
    game_state.worms[game_state.current_worm].last_facing = 0;
    game_state.arrow_y = game_state.worms[game_state.current_worm].y - 0x4000;
    game_state.arrow_speed_y = 1;
    game_state.arrow_wait = 0;
}

/* 0x11103b */
void worm_arrow_bounce(void)
{
    if (game_state.arrow_wait == 0 && game_state.arrow_y > -0xa000) {
        if (game_state.worms[game_state.current_worm].moved_this_turn != 0 || match_preview_ticks != 0) {
            game_state.arrow_speed_y -= 85;
            if (game_state.arrow_y < 0)
                game_state.arrow_wait = 0;
        }
        game_state.arrow_y += game_state.arrow_speed_y;
        game_state.arrow_speed_y += game_state.gravity;
        if (game_state.arrow_y > game_state.worms[game_state.current_worm].y) {
            game_state.arrow_speed_y = game_state.gravity * 24;
            game_state.arrow_speed_y = -game_state.arrow_speed_y;
            game_state.arrow_y = game_state.worms[game_state.current_worm].y;
        }
    }
}

/* 0x1110f9 */
void worm_arrow_draw(void)
{
    if (game_state.arrow_wait == 0 && game_state.worms[game_state.current_worm].x != 0)
        view_queue_sprite(gfx_sprite_sheet[545] + 304, game_state.worms[game_state.current_worm].x / 512 - 8,
                   game_state.arrow_y / 512 - 38, 16, 16);
}

/* 0x11115c */
void view_draw_panel_tab(void)
{
    gfx_blit_masked_clipped(gfx_sprite_sheet[561] + 288, gfx_screen_buffer, 44, 161, 20, 7, 320, 320);
}

/* 0x11118a. */
void view_draw_turn_timer(void)
{
    int value;
    int row;

    value = game_state.turn_ticks_left / 50;
    if (value < 0)
        value = 0;
    if ((opt_turn_seconds != 70 || match_preview_ticks != 0) && (match_preview_ticks & 15) < 8) {
        row = (panel_y - 40) * 320;
        gfx_blit_sprite(gfx_sprite_sheet[0] + 240 + value / 10 * 8, gfx_screen_buffer + 16 + row, 8, 15);
        gfx_blit_sprite(gfx_sprite_sheet[0] + 240 + value % 10 * 8, gfx_screen_buffer + 24 + row, 8, 15);
    }
}

/* 0x111245: copies one 5x6 glyph from a 296-wide font to a 320-wide surface. */
void gfx_draw_small_glyph(int c, uint8_t *dst, const uint8_t *font)
{
    int x, y;

    font += (c - 32) * 5;
    for (y = 0; y < 6; y++) {
        for (x = 0; x < 5; x++)
            dst[x] = font[x];
        dst += 320;
        font += 296;
    }
}

/* 0x11129c: draws the number of up to three digits of value, blank before its
 * first digit, on record n's picture, and keeps the count of digits. */
void worm_draw_damage_label(int n, int value)
{
    const uint8_t *font;
    int divisor;
    int digits;
    int i;
    int c;

    digits = 0;
    font = gfx_team_fonts + n / 4 * 1776;
    divisor = 100;
    for (i = 0; i < 3; i++) {
        c = value / divisor % 10 + '0';
        if (c == '0' && digits == 0 && i < 2)
            c = ' ';
        else
            digits++;
        gfx_draw_small_glyph(c, view_worm_labels + n / 3 * 3840 + n % 3 * 100 + 1940 + i * 5, font);
        divisor /= 10;
    }
    game_state.worms[n].damage_digits = digits;
}

/* 0x11138d: the same for worm n's energy, 20 pixels further left. */
void worm_draw_energy_label(int n)
{
    int divisor;
    const uint8_t *font;
    int digits;
    int i;
    int c;

    digits = 0;
    font = gfx_team_fonts + n / 4 * 1776;
    divisor = 100;
    i = 0;
    while (i < 3) {
        c = game_state.worms[n].energy / divisor % 10 + '0';
        if (c == '0' && digits == 0 && i < 2)
            c = ' ';
        else
            digits++;
        gfx_draw_small_glyph(c, view_worm_labels + n / 3 * 3840 + n % 3 * 100 + 1920 + i * 5, font);
        divisor /= 10;
        i++;
    }
    game_state.worms[n].energy_digits = digits;
}

/* 0x11147f: measures the sixteen worm names and draws them on the name sheet. */
void worm_draw_name_labels(void)
{
    int n;
    int i;
    int ch;

    n = 0;
    while (n < 16) {
        for (i = 15; worm_names[n * 16 + i] == ' '; i--)
            ;
        game_state.worms[n].name_length = i + 1;
        n++;
    }
    for (i = 0; i < 7200; )
        view_worm_labels[i++] = 0x80;
    n = 0;
    while (n < 16) {
        for (i = 0; i < 16; i++) {
            ch = worm_names[n * 16 + i];
            gfx_draw_small_glyph(ch, view_worm_labels + n / 3 * 3840 + n % 3 * 100 + i * 5,
                gfx_team_fonts + n / 4 * 1776);
        }
        if (game_state.worms[n].x != 0)
            worm_draw_energy_label(n);
        n++;
    }
}

/* 0x11158f: draws the four team names. */
void view_render_team_names(void)
{
    int team;
    int i;
    int ch;

    i = 0;
    while (i < 1920)
        panel_team_names[i++] = 0x80;
    for (team = 0; team < 4; team++) {
        for (i = 0; i < 16; i++) {
            ch = team_names[team * 16 + i];
            gfx_draw_small_glyph(ch, panel_team_names + team * 80 + i * 5, gfx_team_fonts + team * 1776);
        }
    }
}

/* 0x11162c: the four team names on the strip under the picture. */
void view_draw_team_names(int y)
{
    y -= 6;
    gfx_blit_masked_clipped(panel_team_names, gfx_screen_buffer, 18, y, team_name_widths[0], 6, 320, 320);
    gfx_blit_masked_clipped(panel_team_names + 80, gfx_screen_buffer, 304 - team_name_widths[1], y, team_name_widths[1], 6, 320, 320);
    y += 21;
    gfx_blit_masked_clipped(panel_team_names + 160, gfx_screen_buffer, 18, y, team_name_widths[2], 6, 320, 320);
    gfx_blit_masked_clipped(panel_team_names + 240, gfx_screen_buffer, 304 - team_name_widths[3], y, team_name_widths[3], 6, 320, 320);
}

/* 0x1116ed: four steps of dx along the ground from (x, y). */
int worm_ground_slope(int x, int y, int *out_x, int *out_y, int dx)
{
    int i;
    int start;

    start = y;
    i = 0;
    while (i < 4) {
        x += dx;
        if (SOLID(x, y)) {
            while (SOLID(x, y) && y > 0)
                y--;
        } else {
            while (!SOLID(x, y) && y < 400)
                y++;
            y--;
        }
        i++;
    }
    *out_x = x;
    *out_y = y;
    if (SOLID(x, y - 4))
        return -0x20001;
    return ((y - start) << 16) / 4;
}

/* 0x111915: 40 characters of the 8-wide font. */
void msg_render_line(const char *text, uint8_t *dst)
{
    int i;
    int c;

    for (i = 0; i < 40; i++) {
        c = (uint8_t)text[i];
        if (c == 0)
            c = ' ';
        gfx_copy_glyph8(gfx_font8 + (c - 32) * 8, dst + i * 8);
    }
    msg_scroll = 0;
    msg_unread_value = 0;
    if (replay_playing)
        msg_time_left = 25;
    else
        msg_time_left = 50;
    msg_state = 0;
}

/* 0x111989: queues a message. The second argument is not used. */
void msg_enqueue(char *text, uint8_t *unused, int n, int time)
{
    msg_queue_entries[msg_queue_state.write_pos].n = n;
    msg_queue_entries[msg_queue_state.write_pos].text = text;
    msg_queue_entries[msg_queue_state.write_pos++].time = time;
    msg_queue_state.write_pos %= 4;
    msg_queue_state.queued++;
}

/* 0x1119dd: shows the oldest queued message. `row` is the name's offset in
 * the names. */
void msg_show_next(void)
{
    int pos, row, i, time, n;
    char *text;

    n = msg_queue_entries[msg_queue_state.read_pos].n;
    text = msg_queue_entries[msg_queue_state.read_pos].text;
    time = msg_queue_entries[msg_queue_state.read_pos++].time;
    msg_queue_state.read_pos %= 4;
    msg_queue_state.shown++;
    if (text == msg_get_em) {
        row = n * 16;
        pos = (40 - (game_state.worms[n].name_length + 8)) / 2;
        for (i = 0; i < 40; i++)
            text[i] = ' ';
        for (i = 0; i < 9; i++)
            text[pos + i] = msg_get_em_part[i];
        for (i = 0; i < game_state.worms[n].name_length; i++)
            text[pos + 8 + i] = worm_names[row + i];
    }
    if (text == msg_ex_worm) {
        row = n * 16;
        pos = (40 - (game_state.worms[n].name_length + 14)) / 2;
        for (i = 0; i < 40; i++)
            text[i] = ' ';
        for (i = 0; i < game_state.worms[n].name_length; i++)
            text[pos + i] = worm_names[row + i];
        for (i = 0; i < 14; i++)
            *(text + pos + 1 + i + game_state.worms[n].name_length) = msg_ex_worm_part[i];
    }
    if (text == msg_team_no_more) {
        /* team_name_widths is a team name's width in pixels, 5 a character. */
        row = n / 4 * 16;
        pos = (40 - (team_name_widths[n / 4] / 5 + 22)) / 2;
        for (i = 0; i < 40; i++)
            text[i] = ' ';
        for (i = 0; i < team_name_widths[n / 4] / 5; i++)
            *(text + i + pos) = team_names[row + i];
        for (i = 0; i < 22; i++)
            *(text + i + pos + team_name_widths[n / 4] / 5) = msg_team_no_more_part[i];
    }
    msg_render_line(text, msg_strip + 20 * 320);
    msg_time_left = time;
}

/* 0x111c5c: one tick of the message line. */
void msg_tick(void)
{
    int n;

    if (msg_queue_state.queued > msg_queue_state.shown && (msg_state == 2 || msg_queue_state.showing == 0)) {
        msg_queue_state.showing = 1;
        msg_show_next();
    } else if (msg_state == 2) {
        if (demo_running) {
            msg_queue_state.showing = 0;
            n = msg_cycle_index % 16;
            msg_cycle_index = n;
            msg_cycle_index = ++n;
            msg_render_line(msg_demo_lines[n], msg_strip + 20 * 320);
            msg_time_left = 100;
        } else {
            msg_queue_state.showing = 0;
        }
    }
    if (msg_time_left == -1)
        msg_queue_state.showing = 0;
    if (msg_queue_state.showing && msg_time_left != -1)
        game_state.settle_ticks = 50;
    if (msg_state == 1 && msg_time_left > 0)
        msg_time_left--;
    if (msg_time_left != 0 && msg_state == 0) {
        msg_scroll += 256;
        if (msg_scroll > 0x1400) {
            msg_scroll = 0x1400;
            msg_state = 1;
        }
    }
    if (msg_time_left == 0 && msg_state != 0) {
        msg_scroll -= 256;
        if (msg_scroll < 0) {
            msg_state = 2;
            msg_scroll = 0;
        }
    }
}

/* 0x111dc5 */
void view_draw_power_bar(const uint8_t *src, uint8_t *dst)
{
    int start;
    int end;
    int y, x;

    if (game_state.shot_power != game_state.power_drawn && game_state.shot_power != 17
        && game_state.turn_actions_left != 0) {
        game_state.power_drawn = game_state.power_shown;
        start = game_state.power_bar_start - 16;
        end = (game_state.power_shown - 16) * 150 / 134;
        if (end > 149)
            end = 149;
        dst += 0xea65;
        for (y = 0; y < 6; y++) {
            for (x = start; x < end; x++)
                dst[x] = src[x + 0x780];
            for (x = end; x < 149; x++)
                dst[x] = src[x];
            dst += 320;
            src += 320;
        }
    }
}

/* 0x111ea0: copies a rectangle out of a 288-wide source. */
void gfx_copy_rect_288(const uint8_t *src, uint8_t *dst, int width, int height, int pitch)
{
    int dwords;
    uint8_t *d;
    int x;
    const uint8_t *s;
    int y;
    int words;

    dwords = width & ~3;
    words = width & ~1;
    if (dwords != 0) {
        s = src;
        d = dst;
        for (y = 0; y < height; y++) {
            for (x = 0; x < dwords; x += 4)
                *(uint32_t *)(d + x) = *(const uint32_t *)(s + x);
            s += 288;
            d += pitch;
        }
    }
    if (dwords < words) {
        s = src;
        d = dst;
        for (y = 0; y < height; y++) {
            for (x = dwords; x < words; x += 2)
                *(uint16_t *)(d + x) = *(const uint16_t *)(s + x);
            s += 288;
            d += pitch;
        }
    }
    if (words < width) {
        d = dst;
        s = src + words;
        for (y = 0; y < height; y++) {
            d[words] = *s;
            s += 288;
            d += pitch;
        }
    }
}

/* 0x111fc8: draws the bars marked in view_bar_redraw_bits from the sheet at panel_bar_sheet
 * (288 bytes a row): the full part of each bar, then the empty part. */
void view_draw_energy_bars(void)
{
    int i;
    uint8_t *dst;
    int width;
    int pitch;

    i = 0;
    while (i < 6) {
        if ((1 << i) & view_bar_redraw_bits) {
            dst = panel_bar_redraws[i].dst;
            width = panel_bar_redraws[i].width;
            pitch = panel_bar_redraws[i].pitch;
            switch (i) {
            case 0:
                gfx_copy_rect_288(panel_bar_sheet + 14 * 288, dst, width, 14, pitch);
                gfx_copy_rect_288(panel_bar_sheet + width, dst + width, 133 - width, 14, pitch);
                break;
            case 1:
                gfx_copy_rect_288(panel_bar_sheet + 155 + (133 - width) + 14 * 288, dst + 288 - width, width, 14, pitch);
                gfx_copy_rect_288(panel_bar_sheet + 155, dst + 155, 133 - width, 14, pitch);
                break;
            case 2:
                gfx_copy_rect_288(panel_bar_sheet + 42 * 288, dst, width, 7, pitch);
                gfx_copy_rect_288(panel_bar_sheet + width + 28 * 288, dst + width, 133 - width, 7, pitch);
                break;
            case 3:
                gfx_copy_rect_288(panel_bar_sheet + 49 * 288, dst + pitch * 7, width, 7, pitch);
                gfx_copy_rect_288(panel_bar_sheet + width + 35 * 288, dst + pitch * 7 + width, 133 - width, 7, pitch);
                break;
            case 4:
                gfx_copy_rect_288(panel_bar_sheet + 155 + (133 - width) + 42 * 288, dst + 288 - width, width, 7, pitch);
                gfx_copy_rect_288(panel_bar_sheet + 155 + 28 * 288, dst + 155, 133 - width, 7, pitch);
                break;
            case 5:
                gfx_copy_rect_288(panel_bar_sheet + 155 + (133 - width) + 49 * 288, dst + 155 + pitch * 7 + 133 - width, width, 7, pitch);
                gfx_copy_rect_288(panel_bar_sheet + 155 + 35 * 288, dst + 155 + pitch * 7, 133 - width, 7, pitch);
                break;
            }
        }
        i++;
    }
    view_bar_redraw_bits = 0;
}

/* 0x1121b2: moves *shown towards *total, by full * rate * 2 / 100, and marks
 * the bar for redrawing. */
void view_step_energy_bar(int32_t *shown, int32_t *total, int slot, uint8_t *dst, int pitch, int rate,
                int full)
{
    int width;

    rate = full * (rate * 2) / 100;
    if (*shown != *total) {
        if (*shown < *total) {
            *shown += rate;
            if (*shown > *total)
                *shown = *total;
        } else {
            *shown -= rate;
            if (*shown < *total)
                *shown = *total;
        }
        game_state.settle_ticks = 50;
        width = 133 - *shown * 133 / (full * 4);
        if (width < 0)
            width = 0;
        if (slot > 1)
            view_bar_redraw_bits &= 0xfc;
        else
            view_bar_redraw_bits &= 3;
        view_bar_redraw_bits |= 1 << slot;
        panel_bar_redraws[slot].width = width;
        panel_bar_redraws[slot].dst = dst;
        panel_bar_redraws[slot].pitch = pitch;
    }
}

/* 0x112282: totals energy over each team's four worms. */
void match_total_team_energy(void)
{
    int i;

    match_team_tallies[0].bar_total = 0;
    match_team_tallies[1].bar_total = 0;
    match_team_tallies[2].bar_total = 0;
    match_team_tallies[3].bar_total = 0;
    i = 0;
    while (i < 4) {
        if (game_state.worms[i].x != 0)
            match_team_tallies[0].bar_total += game_state.worms[i].energy;
        if (game_state.worms[i + 4].x != 0)
            match_team_tallies[1].bar_total += game_state.worms[i + 4].energy;
        if (game_state.worms[i + 8].x != 0)
            match_team_tallies[2].bar_total += game_state.worms[i + 8].energy;
        if (game_state.worms[i + 12].x != 0)
            match_team_tallies[3].bar_total += game_state.worms[i + 12].energy;
        i++;
    }
    if (match_team_tallies[0].bar_total != 0 && match_team_tallies[0].bar_total < 10)
        match_team_tallies[0].bar_total = 10;
    if (match_team_tallies[1].bar_total != 0 && match_team_tallies[1].bar_total < 10)
        match_team_tallies[1].bar_total = 10;
    if (match_team_tallies[2].bar_total != 0 && match_team_tallies[2].bar_total < 10)
        match_team_tallies[2].bar_total = 10;
    if (match_team_tallies[3].bar_total != 0 && match_team_tallies[3].bar_total < 10)
        match_team_tallies[3].bar_total = 10;
}

/* 0x1123b8 */
void view_update_energy_bars(uint8_t *dst, int pitch)
{
    int rate;

    rate = game_state.tick_count - view_bars_last_tick;
    view_bars_last_tick = game_state.tick_count;
    if (rate > 4)
        rate = 4;
    else if (rate == 0)
        rate = 1;
    if (match_team_count == 2) {
        view_step_energy_bar(&match_team_tallies[0].bar_shown, &match_team_tallies[0].bar_total, 0, dst, pitch, rate, match_team_energies[0]);
        view_step_energy_bar(&match_team_tallies[1].bar_shown, &match_team_tallies[1].bar_total, 1, dst, pitch, rate, match_team_energies[1]);
    }
    if (match_team_count >= 3) {
        view_step_energy_bar(&match_team_tallies[0].bar_shown, &match_team_tallies[0].bar_total, 2, dst, pitch, rate, match_team_energies[0]);
        view_step_energy_bar(&match_team_tallies[1].bar_shown, &match_team_tallies[1].bar_total, 4, dst, pitch, rate, match_team_energies[1]);
        view_step_energy_bar(&match_team_tallies[2].bar_shown, &match_team_tallies[2].bar_total, 3, dst, pitch, rate, match_team_energies[2]);
        view_step_energy_bar(&match_team_tallies[3].bar_shown, &match_team_tallies[3].bar_total, 5, dst, pitch, rate, match_team_energies[3]);
    }
}

/* 0x1124be */
void turn_change_wind(void)
{
    if (game_state.wind_change_pending != 0) {
        if (menu_overlay_open != 0)
            game_state.wind = 0;
        else
            game_state.wind = ai_rng_range(-game_state.wind_max, game_state.wind_max);
        game_state.wind_drawn = -400;
        game_state.wind_change_pending = 0;
    }
}

/* 0x11250a: six rows of 58 pixels, from one source up to `split` and from
 * another after it. */
void view_copy_wind_rows(int start, int split, int left, int right, const uint8_t *src, uint8_t *dst)
{
    const uint8_t *a;
    const uint8_t *b;
    int x, y;

    for (y = 0; y < 6; y++) {
        a = src + left;
        for (x = start; x < split; x++)
            dst[x] = a[x];
        b = src + right;
        for (x = split; x < 58; x++)
            dst[x] = b[x];
        dst += 320;
        src += 320;
    }
}

/* 0x1125a1 */
void view_draw_wind_bar(const uint8_t *src, uint8_t *dst)
{
    int start;
    int value;

    if (game_state.wind != game_state.wind_drawn) {
        game_state.wind_drawn = game_state.wind_shown;
        start = game_state.wind_bar_start;
        if (game_state.wind_max == 0)
            value = 0;
        else
            value = game_state.wind_shown * 58 / game_state.wind_max;
        dst += 0xdc00;
        if (value <= 0) {
            value = -value;
            if (value > 58)
                value = 58;
            view_copy_wind_rows(start, 58 - value, 0, 0x780, src, dst + 165);
            view_copy_wind_rows(start, 0, 0x7ba, 58, src, dst + 255);
        } else {
            if (value > 58)
                value = 58;
            view_copy_wind_rows(start, value, 0x7ba, 58, src, dst + 255);
            view_copy_wind_rows(start, 58, 0, 0x780, src, dst + 165);
        }
    }
}

/* 0x11267e: mirrors 784 rows of twenty 16-pixel cells, cell by cell. */
void gfx_mirror_sprite_sheet(void)
{
    int x, y;
    int i;

    y = 0;
    for (; y < 784; y++) {
        for (i = 0; i < 20; i++) {
            for (x = 0; x < 16; x++)
                gfx_sprite_sheet_mirrored[y][i * 16 + x] = gfx_sprite_sheet[y][15 - x + i * 16];
        }
    }
}

/* 0x1126f3: slides the 288x14 panel in or out at the top of the screen. */
void view_slide_energy_strip(void)
{
    uint8_t *dst;
    const uint8_t *src;
    int ticks;
    int top;
    int x, row;
    uint16_t *d16;
    const uint16_t *s16;

    ticks = game_state.tick_count - view_top_bar_last_tick;
    if (ticks < 0 || ticks > 50)
        ticks = 0;
    view_top_bar_last_tick = game_state.tick_count;
    if (menu_overlay_open != 0 || match_preview_ticks != 0) {
        view_top_bar_slide += ticks;
        if (view_top_bar_slide > 40)
            view_top_bar_slide = 40;
    } else {
        view_top_bar_slide -= ticks;
        if (view_top_bar_slide < 0)
            view_top_bar_slide = 0;
    }
    top = game_state.view_y / 5 + view_top_bar_slide;
    top = 16 - top;
    view_draw_round_timer(top + 2);
    view_draw_round_wins(top);
    view_draw_team_names(top);
    src = panel_energy_bars;
    if (top < 0) {
        top = -top;
        src += top * 288;
        dst = gfx_screen_buffer + 16;
    } else {
        dst = gfx_screen_buffer + top * 320 + 16;
        top = 0;
    }
    for (row = top; row < 14; row++) {
        for (x = 0; x < 132; x += 4) {
            *(uint32_t *)(dst + x) = *(const uint32_t *)(src + x);
            *(uint32_t *)(dst + x + 154) = *(const uint32_t *)(src + x + 154);
        }
        d16 = (uint16_t *)(dst + 132);
        s16 = (const uint16_t *)(src + 132);
        d16[0] = s16[0];
        d16[77] = s16[77];
        dst += 320;
        src += 288;
    }
}

/* 0x112857 */
void view_draw_bottom_panel(void)
{
    int i;

    for (i = 0; i < 0x2800; i += 4)
        *(uint32_t *)(gfx_screen_buffer + 168 * 320 + i) = *(uint32_t *)(panel_bottom_picture + i);
}

/* 0x112872: six rows of 149 bytes between 320-wide surfaces. */
void gfx_copy_rows_149(const uint8_t *src, uint8_t *dst)
{
    int x, y;

    for (y = 0; y < 6; y++) {
        for (x = 0; x < 149; x++)
            dst[x] = src[x];
        dst += 320;
        src += 320;
    }
}

/* 0x1128c0: the same, 58 bytes a row. */
void gfx_copy_rows_58(const uint8_t *src, uint8_t *dst)
{
    int x, y;

    for (y = 0; y < 6; y++) {
        for (x = 0; x < 58; x++)
            dst[x] = src[x];
        dst += 320;
        src += 320;
    }
}

/* 0x112904. */
void view_reset_power_wind_bars(void)
{
    if (gfx_planar_mode == 0) {
        gfx_copy_rows_149(panel_power_bar_picture, (uint8_t *)0xaea65);
        gfx_copy_rows_58(panel_power_bar_picture, (uint8_t *)0xadca5);
        gfx_copy_rows_58(panel_power_bar_picture, (uint8_t *)0xadcff);
    } else {
        gfx_copy_rows_149(panel_power_bar_picture, gfx_screen_buffer + 0xea65);
        gfx_copy_rows_58(panel_power_bar_picture, gfx_screen_buffer + 0xdca5);
        gfx_copy_rows_58(panel_power_bar_picture, gfx_screen_buffer + 0xdcff);
    }
    game_state.shot_power = 16;
    game_state.power_shown = 16;
    game_state.power_bar_start = 16;
    game_state.wind_change_pending = 0;
    game_state.wind = 0;
    game_state.wind_shown = 0;
    game_state.wind_bar_start = 0;
    game_state.wind_drawn = 0;
    panel_bar_reset_a = 2;
    panel_bar_reset_b = 1;
}

/* 0x1129b6: puts the back buffer on the screen, in one of two video modes. */
void gfx_present_buffer_set_mode(void)
{
    if (gfx_planar_mode != 0) {
        if (gfx_video_mode_set == 0) {
            gfx_video_mode_set = 1;
            gfx_set_mode_x();
        }
        gfx_copy_screen_planar(gfx_screen_buffer, (uint8_t *)0xa0000);
        gfx_copy_screen_planar(gfx_screen_buffer, (uint8_t *)0xa4000);
        gfx_copy_screen_planar(gfx_screen_buffer, (uint8_t *)0xa8000);
        gfx_copy_screen_planar(gfx_screen_buffer, (uint8_t *)0xac000);
    } else {
        if (gfx_video_mode_set == 0) {
            gfx_video_mode_set = 1;
            gfx_set_bios_mode(0x13);
            pal_load_vga(0);
        }
        gfx_copy_screen(gfx_screen_buffer, (uint8_t *)0xa0000);
    }
    input_mouse_init();
}

/* 0x112a53: `text` stays in EAX, where 0x11a21b reads it. */
void panel_write_weapon_stock(char *text, int weapon)
{
    game_state.stock_index = weapon;
    weapon_line_write_stock(text);
}

/* 0x112a5e */
void panel_init_weapon_lines(void)
{
    int i;

    for (i = 0; i < 40; i++) {
        panel_weapon_lines[0][i] = panel_weapon_line_sources[0][i];
        panel_weapon_lines[1][i] = panel_weapon_line_sources[1][i];
        panel_weapon_lines[2][i] = panel_weapon_line_sources[2][i];
        panel_weapon_lines[3][i] = panel_weapon_line_sources[3][i];
        panel_weapon_lines[4][i] = panel_weapon_line_sources[4][i];
        panel_weapon_lines[5][i] = panel_weapon_line_sources[5][i];
        panel_weapon_lines[6][i] = panel_weapon_line_sources[6][i];
        panel_weapon_lines[7][i] = panel_weapon_line_sources[7][i];
        panel_weapon_lines[8][i] = panel_weapon_line_sources[8][i];
        panel_weapon_lines[9][i] = panel_weapon_line_sources[9][i];
        panel_weapon_lines[10][i] = panel_weapon_line_sources[10][i];
        panel_weapon_lines[11][i] = panel_weapon_line_sources[11][i];
        panel_weapon_lines[13][i] = panel_weapon_line_sources[13][i];
        panel_weapon_lines[14][i] = panel_weapon_line_sources[14][i];
        panel_weapon_lines[15][i] = panel_weapon_line_sources[15][i];
        panel_weapon_lines[16][i] = panel_weapon_line_sources[16][i];
        panel_weapon_lines[17][i] = panel_weapon_line_sources[17][i];
        panel_weapon_lines[18][i] = panel_weapon_line_sources[18][i];
        panel_weapon_lines[19][i] = panel_weapon_line_sources[19][i];
        panel_weapon_lines[20][i] = panel_weapon_line_sources[20][i];
        panel_weapon_lines[21][i] = panel_weapon_line_sources[21][i];
        panel_weapon_lines[22][i] = panel_weapon_line_sources[22][i];
        panel_weapon_lines[23][i] = panel_weapon_line_sources[23][i];
        panel_weapon_lines[24][i] = panel_weapon_line_sources[24][i];
        panel_weapon_lines[12][i] = panel_weapon_line_sources[12][i];
    }
    panel_write_weapon_stock(panel_weapon_lines[0], 0);
    panel_write_weapon_stock(panel_weapon_lines[1], 2);
    panel_write_weapon_stock(panel_weapon_lines[2], 4);
    panel_write_weapon_stock(panel_weapon_lines[3], 8);
    panel_write_weapon_stock(panel_weapon_lines[4], 12);
    panel_write_weapon_stock(panel_weapon_lines[5], 13);
    panel_write_weapon_stock(panel_weapon_lines[6], 11);
    panel_write_weapon_stock(panel_weapon_lines[7], 6);
    panel_write_weapon_stock(panel_weapon_lines[8], 17);
    panel_write_weapon_stock(panel_weapon_lines[9], 7);
    panel_write_weapon_stock(panel_weapon_lines[10], 3);
    panel_write_weapon_stock(panel_weapon_lines[11], 20);
    panel_write_weapon_stock(panel_weapon_lines[13], 10);
    panel_write_weapon_stock(panel_weapon_lines[14], 5);
    panel_write_weapon_stock(panel_weapon_lines[15], 16);
    panel_write_weapon_stock(panel_weapon_lines[16], 1);
    panel_write_weapon_stock(panel_weapon_lines[17], 18);
    panel_write_weapon_stock(panel_weapon_lines[18], 9);
    panel_write_weapon_stock(panel_weapon_lines[19], 15);
    panel_write_weapon_stock(panel_weapon_lines[20], 14);
    panel_write_weapon_stock(panel_weapon_lines[24], 19);
    panel_write_weapon_stock(panel_weapon_lines[12], 21);
    game_state.stock_index = 0;
}

/* 0x112ce8: counts the records in use. */
void match_count_worms(void)
{
    int i;

    match_worms_present = 0;
    for (i = 0; i < 16; i++) {
        if (game_state.worms[i].x != 0)
            match_worms_present++;
    }
}

/* 0x112d10: exits unless the CD's file is there with its size. */
void cd_check_disc(void)
{
    char name[32];

    rt_sprintf(name, game_cd_check_path_fmt, cd_path);
    if (file_length(name) != 0x1996) {
        gfx_set_bios_mode(3);
        rt_printf(game_cd_insert_text);
        rt_printf(game_cd_insert_newline);
        rt_printf(game_cd_run_again_text);
        input_remove_keyboard();
        input_remove_timer();
        snd_shutdown();
        cd_stop();
        rt_exit(1);
    }
}

/* 0x112d8f: picks one of the user's landscape pictures. */
void landscape_pick_custom_picture(void)
{
    char name[256];
    const uint8_t *p;
    int last;
    int i;

    if (demo_running != 0 && net_game == 0 && random_range(0, 3) == 0) {
        if (file_list_count == 0)
            file_list_matching(landscape_custom_gfx_glob);
        last = file_list_count - 1;
        if (last < 0)
            last = 0;
        p = landscape_names[random_range(0, last)];
        for (i = 0; *p != ' ' && i < 8; i++)
            name[i] = *p++;
        name[i] = 0;
        rt_sprintf(file_name_buffer, landscape_custom_gfx_fmt, name);
        landscape_from_file = 1;
    }
}

/* 0x112e3c: sets a round up. */
void match_setup_round(int seed)
{
    int i;
    int flag;

    input_tick_save();
    pal_overscan_black();
    pal_fade_wait(0);
    crate_restore_all_under();
    game_state.burst_ticks = 0;
    game_state.dig_ticks = 0;
    game_state.fire_punch_rising = 0;
    game_state.teleport_in_ticks = 0;
    game_state.impact_frame = 0;
    game_state.mine_drop_ticks = 0;
    game_state.death_wait = 0;
    game_state.shake_size = 0;
    game_state.kamikaze_flying = 0;
    match_clear_round();
    turn_reset_state();
    replay_sign_blink = 0;
    menu_pointer_on_label = 0;
    match_decided = 0;
    game_state.aim_angle = 0;
    game_state.round_running = 1;
    game_state.turn_actions_left = 1;
    game_state.acted_this_tick = 0;
    game_state.settle_ticks = 0;
    game_state.view_follow_mode = 0;
    game_state.current_worm = 0;
    game_state.current_team = 0;
    game_state.pan_zooming = 0;
    game_state.pan_phase = 0;
    game_state.zoom = 0x20000;
    game_state.zoom_change = 0;
    game_state.turn_ticks_left = game_state.turn_ticks;
    panel_pointer_qx = 640;
    panel_pointer_qy = 16;
    worm_init_all();
    landscape_file_track = -1;
    if (challenge_mode != 0) {
        landscape_find_custom_picture(challenge_missions[challenge_mission].name);
        if (landscape_from_file != 0) {
            rt_sprintf(landscape_code_prompt_line + 26, landscape_code_blank);
            rt_sprintf(landscape_code_prompt_line + 26, challenge_missions[challenge_mission].name);
            for (i = 0; i < 14; i++)
                landscape_code_shown_line[26 + i] = landscape_code_prompt_line[26 + i];
        }
    }
    landscape_pick_custom_picture();
    flag = landscape_from_file;
    if (flag != 0)
        landscape_load_file();
    if (flag == 0 || landscape_failed != 0) {
        landscape_generate(seed);
        if (landscape_theme == 1 || landscape_theme == 6 || landscape_theme == 9)
            game_state.ground_friction = 248;
        else
            game_state.ground_friction = 230;
    }
    snd_reload_team_banks();
    cd_check_disc();
    landscape_slippery = game_state.ground_friction == 248;
    match_setup_sides();
    match_count_worms();
    match_team_tallies[0].bar_shown = match_team_energies[0] * 4;
    match_team_tallies[1].bar_shown = match_team_energies[1] * 4;
    match_team_tallies[0].bar_total = 0;
    match_team_tallies[1].bar_total = 0;
    match_team_tallies[2].bar_shown = match_team_energies[2] * 4;
    match_team_tallies[2].bar_total = 0;
    match_team_tallies[3].bar_total = 0;
    match_team_tallies[3].bar_shown = match_team_energies[3] * 4;
    for (i = 0; i < 0xfc0; i++)
        panel_energy_bars[i] = panel_bar_sheet[i];
    panel_init_weapon_lines();
    view_update_energy_bars(panel_energy_bars, 288);
    view_slide_energy_strip();
    view_draw_bottom_panel();
    view_reset_power_wind_bars();
    game_state.view_target_qx = 0x500;
    game_state.view_target_qy = 0x3a0;
    game_state.view_qx = 0x500;
    game_state.view_qy = 0x3a0;
    gfx_present_buffer_set_mode();
    match_total_team_energy();
    game_state.zoom_change = 0;
    game_state.zoom = 0x20000;
    game_state.arrow_wait = 1;
    game_state.arrow_y = -0xa000;
    if (game_cheat_on != 0)
        match_cheat_on();
    else
        match_cheat_off();
    panel_set_entry5_variant();
    panel_set_entry3_variant();
    panel_set_entry9_variant();
    if (challenge_mode != 0)
        challenge_set_alt_weapons();
    pal_fade_in();
    input_tick_restore();
}

/* 0x113137: makes up a ten-digit landscape code and pads the prompt around it. */
void landscape_make_random_code(void)
{
    int pad;
    int i;

    for (i = 0; i < 14;)
        landscape_code_prompt_line[26 + i++] = ' ';
    for (i = 0; i < 10; i++)
        landscape_code_prompt_line[26 + i] = random_range(0, 9) + '0';
    pad = random_range(0, 5);
    for (i = 0; i < pad; i++)
        landscape_code_prompt_line[36 - pad + i] = ' ';
    landscape_code_prompt_line[36 - pad] = 0;
}

/* 0x11319f */
void landscape_blank_shown_code(void)
{
    int i;

    for (i = 0; i < 14;)
        landscape_code_shown_line[26 + i++] = ' ';
}

/* 0x1131b2: looks for a named landscape picture. */
void landscape_find_custom_picture(char *name)
{
    rt_sprintf(file_name_buffer, landscape_custom_name_fmt, name);
    strcat(file_name_buffer, landscape_pcx_suffix);
    if (net_game == 0 && file_can_open(file_name_buffer) != 0)
        landscape_from_file = 1;
}

/* 0x113216: one key of the landscape code being typed. */
void landscape_code_key(void)
{
    int c;
    int i;

    if (game_state.typing_code == 0)
        return;
    c = input_get_key();
    if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || c == 1 || c == ' ') {
        if (c != 1) {
            if (game_state.code_cursor >= 10)
                game_state.code_cursor = 9;
            landscape_code_prompt_line[26 + game_state.code_cursor] = c;
            if (game_state.code_cursor < 10)
                game_state.code_cursor++;
        }
        msg_render_line(landscape_code_prompt_line, msg_strip + 20 * 320);
    }
    if (c == 8 && game_state.code_cursor != 0) {
        if (game_state.code_cursor != 9 || (uint8_t)landscape_code_prompt_line[26 + game_state.code_cursor] == ' ')
            game_state.code_cursor--;
        landscape_code_prompt_line[26 + game_state.code_cursor] = ' ';
        msg_render_line(landscape_code_prompt_line, msg_strip + 20 * 320);
    }
    if (c == '\n') {
        menu_pointer_frozen = 0;
        landscape_forced_theme = -1;
        game_state.typing_code = 0;
        landscape_generating = 1;
        landscape_code_prompt_line[26 + game_state.code_cursor] = 0;
        landscape_code_shown_line[26 + game_state.code_cursor] = 0;
        match_clear_round();
        landscape_seed = rng_hash_code(landscape_code_prompt_line + 26);
        if (!rt_strcmp(landscape_code_forest, landscape_code_prompt_line + 26)) {
            landscape_forced_theme = 0;
            landscape_blank_shown_code();
        } else if (!rt_strcmp(landscape_code_mars, landscape_code_prompt_line + 26)) {
            landscape_forced_theme = 2;
            landscape_blank_shown_code();
        } else if (!rt_strcmp(landscape_code_arctic, landscape_code_prompt_line + 26)) {
            landscape_forced_theme = 1;
            landscape_blank_shown_code();
        } else if (!rt_strcmp(landscape_code_desert, landscape_code_prompt_line + 26)) {
            landscape_forced_theme = 4;
            landscape_blank_shown_code();
        } else if (!rt_strcmp(landscape_code_hades, landscape_code_prompt_line + 26)) {
            landscape_forced_theme = 3;
            landscape_blank_shown_code();
        } else if (!rt_strcmp(landscape_code_beach, landscape_code_prompt_line + 26)) {
            landscape_forced_theme = 5;
            landscape_blank_shown_code();
        } else if (!rt_strcmp(landscape_code_candy, landscape_code_prompt_line + 26)) {
            landscape_forced_theme = 6;
            landscape_blank_shown_code();
        } else if (!rt_strcmp(landscape_code_tropics, landscape_code_prompt_line + 26)) {
            landscape_forced_theme = 7;
            landscape_blank_shown_code();
        } else if (!rt_strcmp(landscape_code_junk, landscape_code_prompt_line + 26)) {
            landscape_forced_theme = 8;
            landscape_blank_shown_code();
        } else if (!rt_strcmp(landscape_code_alien, landscape_code_prompt_line + 26)) {
            landscape_forced_theme = 9;
            landscape_blank_shown_code();
        } else if (!rt_strcmp(landscape_code_666, landscape_code_prompt_line + 26)) {
            landscape_forced_theme = 3;
            landscape_code_666_flag = 1;
            landscape_blank_shown_code();
        } else if (opt_level_compat == 0) {
            if (!rt_strcmp(landscape_code_money, landscape_code_prompt_line + 26)) {
                landscape_forced_theme = 10;
                landscape_blank_shown_code();
            } else if (!rt_strcmp(landscape_code_warzone, landscape_code_prompt_line + 26)) {
                landscape_forced_theme = 11;
                landscape_blank_shown_code();
            } else if (!rt_strcmp(landscape_code_graveyard, landscape_code_prompt_line + 26)) {
                landscape_forced_theme = 12;
                landscape_blank_shown_code();
            } else if (!rt_strcmp(landscape_code_alps, landscape_code_prompt_line + 26)) {
                landscape_forced_theme = 13;
                landscape_blank_shown_code();
            }
        }
        if (!rt_strcmp(landscape_code_all, landscape_code_prompt_line + 26)) {
            landscape_forced_theme = -1;
            landscape_make_random_code();
            landscape_seed = rng_hash_code(landscape_code_prompt_line + 26);
        } else if (!rt_strcmp(landscape_code_1471, landscape_code_prompt_line + 26)) {
            for (i = 0; i < 14; i++)
                landscape_code_shown_line[26 + i] = landscape_code_prompt_line[26 + i] = landscape_last_code[i];
            landscape_seed = rng_hash_code(landscape_code_prompt_line + 26);
        } else if (opt_level_compat == 0) {
            landscape_find_custom_picture(landscape_code_prompt_line + 26);
        }
        if (landscape_forced_theme == -1) {
            for (i = 0; i < 14;)
                landscape_code_shown_line[26 + i++] = ' ';
            for (i = 0; i < 14; i++)
                landscape_code_shown_line[26 + i] = landscape_code_prompt_line[26 + i];
            match_setup_round(landscape_seed);
            if (landscape_failed != 0)
                landscape_try_codes();
            game_state.turn_ticks_left = 0x225;
            game_state.controls_locked = 1;
            game_state.unlock_wait = 0;
        } else {
            landscape_regen_pending = 1;
        }
        landscape_generating = 0;
    }
    msg_scroll = 0x1400;
    msg_time_left = 100;
    msg_state = 1;
}

/* 0x113635: sets the 16 worms up. */
void worm_init_all(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        game_state.worms[i].picture = gfx_sprite_sheet[0];
        game_state.worms[i].picture_right = gfx_sprite_sheet[0];
        game_state.worms[i].x = 1;
        game_state.worms[i].draw_x = 1;
        game_state.worms[i].draw_y = 10;
        game_state.worms[i].anim_frame = 0;
        game_state.worms[i].animation = 0;
        game_state.worms[i].aim_animation = 0;
        game_state.worms[i].y = 0;
        game_state.worms[i].picture_dx = 0;
        game_state.worms[i].picture_dy = 0;
        game_state.worms[i].walk_step = 0;
        game_state.worms[i].facing = 0;
        game_state.worms[i].last_facing = 0;
        game_state.worms[i].jump_phase = 0;
        game_state.worms[i].bounce_roll = 0;
        game_state.worms[i].walking = 0;
        game_state.worms[i].speed_x = 0;
        game_state.worms[i].saved_panel_entry = 0;
        game_state.worms[i].pending_damage = 0;
        game_state.worms[i].damage_display = 0;
        game_state.worms[i].thrown = 0;
        game_state.worms[i].label_hidden = 0;
        game_state.worms[i].surrendered = 0;
        game_state.worms[i].moved_this_turn = 0;
        game_state.worms[i].saved_aim = 0;
        game_state.worms[i].alt_weapon_5 = 0;
        game_state.worms[i].alt_weapon_3 = 0;
        game_state.worms[i].alt_weapon_9 = 0;
        game_state.worms[i].speed_y = 0x100;
        game_state.worms[i].weapon = 4;
        game_state.worms[i].weapon_damage = 50;
        game_state.worms[i].energy = match_team_energies[i / 4];
        game_state.worms[i].refresh_ticks = 16;
        game_state.worms[i].last_attacker = -1;
        game_state.worms[i].saved_fuse = 150;
        game_state.worms[i].saved_bounce = 1;
    }
    game_state.fuse_ticks = 150;
    game_state.bounce = 1;
    match_team_loss_flags[0] = 0;
    match_team_loss_flags[1] = 0;
    match_team_loss_flags[2] = 0;
    match_team_loss_flags[3] = 0;
    game_state.team_last_worm[0] = 3;
    game_state.team_last_worm[1] = 3;
    game_state.team_last_worm[2] = 3;
    game_state.team_last_worm[3] = 3;
    game_state.current_team = (random_range(0, match_team_count - 1) - 1) & 3;
    turn_advance_worm();
    game_state.worms[game_state.current_worm].weapon = 0;
    game_state.stock_index = 0;
    game_state.weapon_line = panel_weapon_lines[0];
    worm_draw_name_labels();
    view_render_team_names();
}

/* 0x1137fb: every team gets the 22 stock counts. */
void weapon_stock_fill(void)
{
    int i;

    for (i = 0; i < 21; i++) {
        game_state.stock[i] = match_weapon_stocks[i];
        game_state.stock[22 + i] = match_weapon_stocks[i];
        game_state.stock[44 + i] = match_weapon_stocks[i];
        game_state.stock[66 + i] = match_weapon_stocks[i];
    }
    game_state.stock[21] = match_extra_stock;
    game_state.stock[43] = match_extra_stock;
    game_state.stock[65] = match_extra_stock;
    game_state.stock[87] = match_extra_stock;
}

/* 0x11383f: keeps the counts that are -1 and zeroes the rest. */
void weapon_stock_keep_infinite(void)
{
    int i;
    int n;

    i = 0;
    while (i < 21) {
        n = match_weapon_stocks[i];
        if (n != -1)
            n = 0;
        game_state.stock[i] = n;
        game_state.stock[22 + i] = n;
        game_state.stock[44 + i] = n;
        game_state.stock[66 + i] = n;
        i++;
    }
    n = match_extra_stock;
    if (n != -1)
        n = 0;
    game_state.stock[21] = n;
    game_state.stock[43] = n;
    game_state.stock[65] = n;
    game_state.stock[87] = n;
}

/* 0x113896: adds the stock counts that are not -1. */
void weapon_stock_add(void)
{
    int i;
    int n;

    i = 0;
    while (i < 21) {
        n = match_weapon_stocks[i];
        if (n != -1) {
            game_state.stock[i] += n;
            game_state.stock[22 + i] += n;
            game_state.stock[44 + i] += n;
            game_state.stock[66 + i] += n;
        }
        i++;
    }
    n = match_extra_stock;
    if (n != -1) {
        game_state.stock[21] += n;
        game_state.stock[43] += n;
        game_state.stock[65] += n;
        game_state.stock[87] += n;
    }
}

/* 0x113934: clears what a round leaves behind. */
void match_clear_round(void)
{
    int i;

    turn_reset_state();
    match_end_sound_wait = -1;
    weapon_clear_strong_bonuses();
    replay_reset_state();
    game_paused = 0;
    game_state.last_victim = 16;
    view_bars_last_tick = 0;
    game_state.round_running = 1;
    game_state.turn_actions_left = 1;
    game_state.settle_ticks = 0;
    panel_hover_refresh_ticks = 100;
    worm_cellmap_clear();
    worm_init_all();
    gfx_mirror_sprite_sheet();
    i = 0;
    for (; i < 0x3200; i++)
        msg_strip[i] = 0x80;
    game_unread_value = 0x50000;
    msg_tick();
    input_mouse_init();
    game_state.first_blood = 0;
    game_state.drop_turns = 0;
    crate_next_drop_time = random_range(2, 5);
    crate_drop_count = 0;
    game_state.drop_turns = 0;
    game_state.pan_phase = 0;
    game_state.bounce = 1;
    i = 0;
    for (; i < 4; i++)
        game_state.team_out_announced[i] = 0;
    for (i = 0; i < 10; i++)
        game_state.bomblets[i].x = 0;
    for (i = 0; i < 8; i++)
        game_state.shots[i].x = 0;
    game_state.timed_shots[0].x = 0;
    for (i = 0; i < 32; i++)
        game_state.death_debris[i].x = 0;
    for (i = 0; i < 5; i++)
        game_state.crates[i].x = 0;
    i = 0;
    for (; i < 8; i++)
        weapon_particle_sets[i] = 0;
    i = 0;
    for (; i < 8; i++)
        weapon_debris_sets[i] = 0;
    for (i = 0; i < 128; i++)
        weapon_debris[i].x = 0;
    game_state.walkers[0].x = 0;
    for (i = 0; i < 24; i++) {
        game_state.mines[i].x = 0;
        game_state.mines[i].speed_x = 0;
        game_state.mines[i].speed_y = 0;
        game_state.mines[i].spin = 0;
        game_state.mines[i].fuse = 0;
    }
    for (i = 0; i < 1024; i++)
        weapon_particles[i].x = 0;
    for (i = 0; i < 8; i++) {
        weapon_particle_colours[i * 4] = 0x41;
        weapon_particle_colours[i * 4 + 1] = 0x42;
        weapon_particle_colours[i * 4 + 2] = 0x43;
        weapon_particle_colours[i * 4 + 3] = 0x44;
    }
}

/* 0x113b27: moves two values a step towards their targets. */
void view_step_power_wind_shown(void)
{
    if (game_state.shot_power != game_state.power_shown) {
        if (game_state.power_shown > game_state.shot_power) {
            game_state.power_shown -= 2;
            if (game_state.power_shown < game_state.shot_power)
                game_state.power_shown = game_state.shot_power;
        } else {
            game_state.power_shown += 2;
            if (game_state.power_shown > game_state.shot_power)
                game_state.power_shown = game_state.shot_power;
        }
    }
    if (game_state.wind != game_state.wind_shown) {
        if (game_state.wind_shown > game_state.wind)
            game_state.wind_shown--;
        else
            game_state.wind_shown++;
    }
}

/* 0x113b8e. */
void view_zoom_tick(void)
{
    if (input_keys[56] != 0)
        return;
    if (menu_overlay_open == 0 && match_preview_ticks == 0 && game_paused == 0) {
        if (input_keys[50] != 0 && game_state.zoom == 0x10000 && game_state.zoom_change == 0)
            game_state.zoom_change = 1;
        if (input_keys[50] != 0 && game_state.zoom == 0x20000 && game_state.zoom_change == 0)
            game_state.zoom_change = 2;
    }
    if (game_state.zoom_change == 0)
        return;
    if (game_state.zoom_change == 1) {
        game_state.zoom += 0x600;
        if (game_state.zoom >= 0x20000) {
            game_state.zoom_change = 0;
            game_state.zoom = 0x20000;
        }
    } else {
        game_state.zoom -= 0x600;
        if (game_state.zoom <= 0x10000) {
            game_state.zoom_change = 0;
            game_state.zoom = 0x10000;
        }
    }
    if (input_keys[50] == 0)
        view_aim_at_current_worm();
    game_state.arrow_wait = 0;
}

/* 0x113c99: a blinking 48x8 sign. */
void view_draw_pause_sign(void)
{
    uint8_t *p;

    game_pause_blink++;
    game_pause_blink &= 63;
    if (match_round_time_left >= 0 && menu_overlay_open == 0) {
        if (game_pause_blink < 32) {
            p = gfx_sprite_sheet[0];
            gfx_blit_masked_clipped(p + 48 * 320 + 272, gfx_screen_buffer, 136, 100, 48, 8, 320, 320);
        } else {
            p = gfx_sprite_sheet[0];
            gfx_blit_masked_clipped(p + 56 * 320 + 272, gfx_screen_buffer, 136, 100, 48, 8, 320, 320);
        }
    }
}

/* 0x113d25: counts up to limit. The code map does not list it. */
int game_count_to(int limit)
{
    int n;

    for (n = 0; n < limit; n++)
        ;
    return n;
}

/* 0x113d33: one step of the volume fade. */
void cd_volume_fade_step(void)
{
    if (cd_volume_fade != 0)
        cd_volume_fade--;
    if (cd_volume_fade != 0) {
        if (opt_music_volume * 255 / 10 > cd_volume_fade)
            cd_set_volume(opt_music_volume * 255 / 10 - cd_volume_fade);
    }
}

/* 0x113d7b */
void cd_volume_restore(void)
{
    cd_volume_fade = 0;
    cd_fade_volume(0, opt_music_volume * 255 / 10);
}

/* 0x113daa: times the weapon message and handles the pause key. */
void game_pause_tick(void)
{
    int i;

    input_tick_save();
    cd_volume_fade_step();
    input_tick_restore();
    if (msg_weapon_line_wait != 0) {
        msg_weapon_line_wait--;
        if (msg_weapon_line_wait == 0) {
            msg_show(game_state.weapon_line);
            panel_chosen_column = -1;
            if (demo_running == 0)
                msg_time_left = -1;
        }
    }
    if (game_state.round_running == 0 || game_state.typing_code != 0 || menu_overlay_open != 0
        || demo_running != 0)
        return;
    if (game_pause_key_wait != 0)
        game_pause_key_wait--;
    if (game_paused != 0)
        msg_time_left = 50;
    if (input_keys[25] != 0 && game_pause_key_wait == 0) {
        game_paused ^= 1;
        game_pause_key_wait = 12;
        if (game_paused == 0) {
            input_tick_save();
            cd_resume();
            cd_volume_restore();
            input_tick_restore();
            game_state.worms[game_state.current_worm].moved_this_turn = 1;
            msg_show(msg_worm_on);
            msg_weapon_line_wait = 50;
        } else {
            msg_weapon_line_wait = 0;
            worm_arrow_reset();
            i = 0;
            while (i < 16) {
                msg_pause_worm_name[i] = ' ';
                i++;
            }
            for (i = 0; i < game_state.worms[game_state.current_worm].name_length; i++)
                msg_pause_worm_name[i] = worm_names[game_state.current_worm * 16 + i];
            for (i = 0; i < 10; i++)
                msg_pause_land_code[i] = landscape_code_shown_line[26 + i];
            msg_show(msg_pause_line);
            input_tick_save();
            cd_fade_volume(cd_get_volume(), 0);
            cd_pause();
            input_tick_restore();
        }
    }
}

/* 0x113f55 */
void view_draw_replay_sign(void)
{
    if (replay_sign_blink != 0 && menu_overlay_open == 0) {
        replay_sign_blink = (replay_sign_blink & 7) + 1;
        if (replay_sign_blink > 3)
            gfx_blit_sprite(gfx_sprite_sheet[46] + 240, gfx_screen_buffer + 12 * 320 + 8, 16, 18);
    }
}

/* 0x113f98: tries up to 128 landscape codes while landscape_failed stays set. */
void landscape_try_codes(void)
{
    int i;

    landscape_failed = 1;
    landscape_code_tries = 0;
    while (landscape_failed != 0 && landscape_code_tries < 128) {
        if (landscape_code_tries < 64) {
            landscape_make_random_code();
        } else {
            landscape_code_prompt_line[26] = (landscape_code_prompt_line[26] - 45) % 10 + '0';
            landscape_code_prompt_line[27] = (landscape_code_prompt_line[27] - 41) % 10 + '0';
            landscape_code_prompt_line[28] = (landscape_code_prompt_line[28] - 45) % 10 + '0';
        }
        landscape_seed = rng_hash_code(landscape_code_prompt_line + 26);
        for (i = 0; i < 14; i++)
            landscape_code_shown_line[26 + i] = landscape_code_prompt_line[26 + i];
        match_setup_round(landscape_seed);
        landscape_code_tries++;
    }
    if (landscape_code_666_flag != 0) {
        landscape_forced_theme = 0;
        landscape_code_666_flag = 0;
    }
}

/* 0x114080: centres one of 45 texts in a 40-character line and queues it. */
void msg_queue_random_quip(void)
{
    const char *text;
    const char *p;
    const char *end;
    int n;
    int pos;

    text = msg_round_slogans[random_range(0, 45)];
    for (n = 0; n < 40; )
        msg_centred_comment[n++] = ' ';
    p = text;
    n = 0;
    while (*p != 0) {
        p++;
        n++;
    }
    pos = (40 - n) / 2;
    for (p = text, end = text + n; p != end; )
        msg_centred_comment[pos++] = *p++;
    msg_queue(msg_centred_comment, 0, 200);
}

/* 0x1140ee: the screen between two rounds. */
void match_intermission_tick(int seed)
{
    int i;

    if (landscape_request_wait != 0) {
        landscape_request_wait--;
        input_mouse_right = 0;
    }
    if (match_round_setup_pending != 0) {
        match_round_setup_pending = 0;
        panel_slide_speed = 0;
        panel_visible = 0;
        panel_y = 176;
        input_tick_save();
        cd_tune_playing = -1;
        cd_fade_volume(cd_get_volume(), 0);
        cd_stop();
        input_tick_restore();
    }
    if (match_preview_ticks == 0 || menu_overlay_open != 0)
        return;
    if (landscape_change_locked == 0 && input_keys[57] != 0 && game_state.typing_code == 0 && demo_running == 0) {
        input_flush_keys();
        menu_pointer_frozen = 1;
        landscape_reuse_state = 0;
        game_state.typing_code = 1;
        for (i = 26; i < 40; i++)
            landscape_code_prompt_line[i] = ' ';
        landscape_code_prompt_line[26] = '?';
        msg_render_line(landscape_code_prompt_line, msg_strip + 20 * 320);
        game_state.code_cursor = 0;
    } else if (game_state.typing_code == 0 && menu_overlay_open == 0 && match_round_time_left >= 0) {
        msg_show_long(landscape_code_shown_line);
        msg_time_left = 1;
    } else if (demo_running != 0) {
        match_preview_ticks = game_state.turn_ticks_left = 99;
    } else {
        match_preview_ticks = game_state.turn_ticks_left = 0x225;
    }
    if (landscape_change_locked == 0 && (input_keys[77] != 0 || input_mouse_right != 0 || landscape_regen_pending != 0)
        && game_state.typing_code == 0) {
        landscape_request_wait = 10;
        if (input_mouse_right != 0 && opt_same_landscape != 0 && landscape_reuse_state == 2)
            landscape_reuse_state = 0;
        for (i = 0; i < 14; i++)
            landscape_code_saved_line[26 + i] = landscape_code_prompt_line[26 + i];
        landscape_regen_pending = 0;
        landscape_make_random_code();
        seed = rng_hash_code(landscape_code_prompt_line + 26);
        for (i = 0; i < 14; i++)
            landscape_code_shown_line[26 + i] = landscape_code_prompt_line[26 + i];
        landscape_generating = 1;
        if (screen_loading_shown == 0)
            view_draw_frame();
        if (landscape_forced_theme < 0) {
            match_setup_round(seed);
            if (landscape_failed != 0)
                landscape_try_codes();
        } else {
            landscape_try_codes();
        }
        landscape_generating = 0;
        if (challenge_mode != 0)
            landscape_change_locked = 1;
        if (demo_running != 0)
            match_preview_ticks = game_state.turn_ticks_left = 99;
        else
            match_preview_ticks = game_state.turn_ticks_left = 0x225;
        game_state.controls_locked = 1;
        game_state.unlock_wait = 0;
    }
    if (game_state.typing_code != 0)
        return;
    match_preview_ticks--;
    if (match_preview_ticks != 0 && input_mouse_left == 0 && input_keys[75] == 0)
        return;
    input_tick_save();
    if (demo_running != 0) {
        if (demo_long_round != 0)
            cd_change_track(17, 255);
        else
            cd_change_track(16, 255);
    } else if (landscape_file_track != -1) {
        cd_change_track(18, 255);
        landscape_file_track = -1;
    } else {
        cd_change_track(landscape_theme, 255);
    }
    input_tick_restore();
    landscape_change_locked = 0;
    demo_long_round = 0;
    game_state.wind_change_pending = 1;
    match_preview_ticks = 0;
    game_state.turn_ticks_left = game_state.turn_ticks;
    game_state.unlock_wait = 100;
    game_state.zoom_change = 2;
    pal_fade_to_palette(pal_match_copy);
    msg_time_left = 1;
    msg_state = 1;
    msg_queue_random_quip();
    msg_queue(msg_get_em, game_state.current_worm, 50);
    for (i = 0; i < 12; i++)
        landscape_last_code[i] = landscape_code_prompt_line[26 + i];
    panel_open_wait = 25;
    msg_weapon_line_wait = 350;
}

/* 0x1144c0: entry 5 takes entry 25 or 28, by a flag of the current worm. */
void panel_set_entry5_variant(void)
{
    int from;

    if (game_state.worms[game_state.current_worm].alt_weapon_5 != 0)
        from = 25;
    else
        from = 28;
    panel_entries[5].text = panel_entries[from].text;
    panel_entries[5].select = panel_entries[from].select;
    panel_entries[5].icon = panel_entries[from].icon;
    panel_entries[5].weapon = panel_entries[from].weapon;
}

/* 0x11451c */
void panel_set_entry3_variant(void)
{
    int from;

    if (game_state.worms[game_state.current_worm].alt_weapon_3 != 0)
        from = 24;
    else
        from = 27;
    panel_entries[3].text = panel_entries[from].text;
    panel_entries[3].select = panel_entries[from].select;
    panel_entries[3].icon = panel_entries[from].icon;
    panel_entries[3].weapon = panel_entries[from].weapon;
}

/* 0x114578 */
void panel_set_entry9_variant(void)
{
    int from;

    if (game_state.worms[game_state.current_worm].alt_weapon_9 != 0)
        from = 26;
    else
        from = 29;
    panel_entries[9].text = panel_entries[from].text;
    panel_entries[9].select = panel_entries[from].select;
    panel_entries[9].icon = panel_entries[from].icon;
    panel_entries[9].weapon = panel_entries[from].weapon;
}

/* 0x1145d4: turns the cheat on. */
void match_cheat_on(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        game_state.worms[i].alt_weapon_5 = 1;
        game_state.worms[i].alt_weapon_3 = 1;
        game_state.worms[i].alt_weapon_9 = 1;
    }
    panel_set_entry3_variant();
    panel_set_entry5_variant();
    panel_set_entry9_variant();
    if (game_cheat_on == 0)
        msg_show_long(msg_cheat_on);
    game_cheat_on = 1;
    game_state.stock[20] = -1;
    game_state.stock[42] = -1;
    game_state.stock[64] = -1;
    game_state.stock[86] = -1;
    game_state.stock[19] = -1;
    game_state.stock[41] = -1;
    game_state.stock[63] = -1;
    game_state.stock[85] = -1;
}

/* 0x114662: takes the first of 19 entries whose weapon the team has, or the
 * skipped turn. */
void panel_select_first_stocked(void)
{
    int saved;
    int i;

    saved = demo_running;
    demo_running = 1;
    i = 0;
    for (; i < 19; i++) {
        if (game_state.stock[game_state.current_team * 22 + panel_entries[i].weapon] != 0) {
            panel_entries[i].select();
            demo_running = saved;
            return;
        }
    }
    if (i == 19) {
        weapon_choose_skip_go();
        game_state.stock_index = 61;
        game_state.weapon_line = panel_weapon_lines[22];
    }
    demo_running = saved;
}

/* 0x1146e1: turns the cheat off. */
void match_cheat_off(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        game_state.worms[i].alt_weapon_5 = 0;
        game_state.worms[i].alt_weapon_3 = 0;
        game_state.worms[i].alt_weapon_9 = 0;
    }
    panel_set_entry3_variant();
    panel_set_entry5_variant();
    panel_set_entry9_variant();
    if (game_cheat_on != 0) {
        msg_show_long(msg_cheat_off);
        panel_select_first_stocked();
    }
    game_cheat_on = 0;
}

/* 0x114737: opens the weapon panel, or closes it. */
void panel_toggle(void)
{
    if (panel_open == 0) {
        panel_last_tick = game_state.tick_count;
        game_state.acted_this_turn = 1;
        game_state.worms[game_state.current_worm].walking = 0;
        game_state.controls_locked = 1;
        panel_slide_speed = -2;
        panel_open = 1;
        panel_page = 0;
        panel_flip_page = 0;
        panel_chosen_column = -1;
        panel_hover_column = 0;
        game_state.placing_girder = 0;
        game_state.choosing_point = 0;
        panel_visible = 1;
        msg_weapon_line_wait = 0;
        msg_time_left = -1;
        msg_scroll = 0x1400;
        msg_state = 1;
    } else {
        panel_slide_speed = 2;
        panel_flip_page = 1;
    }
    snd_play(30, snd_pan_for_worm(game_state.current_worm), 255, game_state.current_worm);
}

/* 0x114817: puts the panel away at once. */
void panel_hide_now(void)
{
    msg_weapon_line_wait = 0;
    panel_slide_speed = 0;
    panel_open = 0;
    panel_visible = 0;
    panel_flip_page = 0;
    panel_y = 176;
}

/* 0x114847: takes the entry under the cursor, if it may be taken. The original
 * tests the icon twice. */
void panel_take_entry(void)
{
    int weapon;

    weapon = panel_entries[panel_page * 12 + panel_chosen_column].weapon;
    if (panel_entries[panel_page * 12 + panel_chosen_column].icon < 0) {
        if (weapon != -1)
            return;
        if (panel_entries[panel_page * 12 + panel_chosen_column].icon < 0)
            return;
    }
    if (weapon != -1 && game_state.stock[game_state.current_team * 22 + weapon] == 0)
        return;
    if (panel_entries[panel_page * 12 + panel_chosen_column].weapon == 10
        && opt_airstrike_delay * match_team_count > game_state.turns_played)
        return;
    if (panel_entries[panel_page * 12 + panel_chosen_column].weapon == 11
        && opt_teleport_delay * match_team_count > game_state.turns_played)
        return;
    if (panel_entries[panel_page * 12 + panel_chosen_column].weapon == 1
        && opt_homing_delay * match_team_count > game_state.turns_played)
        return;
    msg_weapon_line_wait = 0;
    panel_slide_speed = 2;
    panel_open = 0;
    game_state.unlock_wait = 50;
    panel_flip_page = 0;
    game_state.shot_power = 16;
    input_mouse_left_prev = 1;
    input_mouse_left = 1;
    input_keys[57] = 0;
    if (menu_overlay_open != 0) {
        weapon_choose_bazooka();
    } else if (panel_entries[panel_page * 12 + panel_chosen_column].icon >= 0) {
        panel_entries[panel_page * 12 + panel_chosen_column].select();
        game_state.turn_clock_stopped = 0;
    }
    snd_play(30, snd_pan_for_worm(game_state.current_worm), 255, game_state.current_worm);
}

/* 0x114a32: draws the page's 12 icons, the one under the cursor blinking. */
void panel_draw_icons(void)
{
    int x;
    int n;
    int blink;

    if (panel_icons_due == 0)
        return;
    n = panel_page * 12;
    x = 16;
    while (x < 304) {
        if (panel_entries[n].icon >= 0) {
            blink = 0;
            if (n == panel_page * 12 + panel_hover_column && panel_slide_speed == 0
                && panel_blink_phase < 8)
                blink = 0x3c00;
            gfx_blit_masked_clipped(panel_icons + panel_entries[n].icon + blink,
                       gfx_screen_buffer, x, panel_y, 24, 24, 320, 320);
        }
        n++;
        x += 24;
    }
    panel_icons_due = 0;
}

/* 0x114ae1: slides the panel. */
void panel_slide(void)
{
    int ticks;

    ticks = game_state.tick_count - panel_last_tick;
    panel_last_tick = game_state.tick_count;
    if (ticks == 0)
        ticks = 1;
    panel_y += ticks * panel_slide_speed;
    if (panel_y < 132) {
        panel_slide_speed = 0;
        panel_y = 132;
    }
    if (panel_y > 176) {
        panel_y = 176;
        if (panel_flip_page != 0 && game_state.turn_ticks_left != 0) {
            panel_slide_speed = -2;
            panel_chosen_column = -1;
            panel_page = (panel_page + 1) & 1;
        } else {
            panel_slide_speed = 0;
            panel_visible = 0;
            if (game_state.turn_ticks_left == 0) {
                panel_open = 0;
                panel_flip_page = 0;
                panel_page = 0;
                game_state.turn_actions_left = 0;
                msg_queue(msg_times_up, 0, 50);
                game_state.turn_clock_stopped = 1;
                game_state.settle_ticks = 50;
                game_state.time_out_handled = 1;
                snd_play(45, snd_pan_for_worm(game_state.current_worm), 255,
                           game_state.current_worm);
            }
        }
    }
    panel_blink_phase = (panel_blink_phase + 1) & 15;
    panel_icons_due = 1;
}

/* 0x114c24: draws the pointer. */
void panel_draw_pointer(void)
{
    if (panel_pointer_due != 0) {
        gfx_blit_masked_clipped(gfx_sprite_sheet[545] + 256, gfx_screen_buffer, panel_pointer_x, panel_pointer_y, 16, 13, 320, 320);
        panel_pointer_due = 0;
    }
}

/* 0x114c65: follows the pointer over the panel. */
void panel_track_pointer(void)
{
    int x;
    int y;

    if (panel_pointer_qx < 0x40)
        panel_pointer_qx = 0x40;
    if (panel_pointer_qx > 0x4a0)
        panel_pointer_qx = 0x4a0;
    if (panel_pointer_qy < 0)
        panel_pointer_qy = 0;
    if (panel_pointer_qy > 0x48)
        panel_pointer_qy = 0x48;
    x = panel_pointer_qx / 4;
    y = panel_pointer_qy / 4 + panel_y;
    menu_pointer_on_label = 0;
    if (menu_overlay_open == 0) {
        panel_pointer_x = x;
        panel_pointer_y = y;
        panel_pointer_due = 1;
    }
    panel_hover_column = (x - 16) / 24;
    if (panel_hover_column != panel_chosen_column || panel_hover_refresh_ticks != 0) {
        panel_chosen_column = panel_hover_column;
        if (panel_entries[panel_page * 12 + panel_hover_column].no_hover_select == 0
            && panel_entries[panel_page * 12 + panel_hover_column].weapon != -1) {
            game_state.stock_index = panel_entries[panel_page * 12 + panel_hover_column].weapon;
            game_state.weapon_line = panel_entries[panel_page * 12 + panel_hover_column].text;
            weapon_line_write_stock(game_state.weapon_line);
        }
        msg_show_long(panel_entries[panel_page * 12 + panel_hover_column].text);
        msg_time_left = -1;
    }
    if (panel_hover_refresh_ticks != 0)
        panel_hover_refresh_ticks--;
}

/* 0x114de0: one tick of the weapon panel: may open it by itself, then runs it. */
void panel_tick(void)
{
    int value;
    int moving;

    value = match_side_controls[game_state.current_worm / 4];
    if (panel_open_wait != 0)
        panel_open_wait--;
    if (game_state.turn_actions_left == 0 || game_paused != 0)
        return;
    moving = abs(game_state.worms[game_state.current_worm].speed_y) > 0x200;
    if (input_mouse_right != 0 && panel_open_wait == 0 && match_preview_ticks == 0 && panel_slide_speed == 0
        && menu_overlay_open == 0 && replay_state != 3 && game_state.weapon_locked == 0
        && game_state.shotgun_shots == 0 && game_state.shot_power == 16 && demo_running == 0
        && ai_playing == 0 && value == 3 && game_state.rope_state != 2
        && game_state.teleport_out_ticks == 0 && game_state.teleport_in_ticks == 0 && !moving
        && game_state.burst_ticks == 0
        && (game_state.retreat_ticks == 0 || game_state.acted_this_turn == 0))
        panel_toggle();
    if (panel_open != 0 || panel_slide_speed != 0)
        panel_slide();
    if (panel_y != 132)
        return;
    panel_track_pointer();
    if (input_mouse_left != 0 && menu_overlay_open == 0)
        panel_take_entry();
    if (game_state.turn_ticks_left == 0) {
        panel_slide_speed = 2;
        panel_open = 0;
    }
}

/* 0x114f76: draws rounds_won of each team's match_team_tallies as a picture, at the two
 * sides of the screen: larger ones with two teams, 9x9 with more. It ends in
 * 0x11162c's last call. */
void view_draw_round_wins(int y)
{
    if (match_team_count == 2) {
        if (match_team_tallies[0].rounds_won != 0)
            gfx_blit_masked_clipped(gfx_sprite_sheet[768] + (match_team_tallies[0].rounds_won - 1) * 16, gfx_screen_buffer,
                       2, y, 12, 16, 320, 320);
        if (match_team_tallies[1].rounds_won != 0)
            gfx_blit_masked_clipped(gfx_sprite_sheet[768] + (match_team_tallies[1].rounds_won - 1) * 16, gfx_screen_buffer,
                       305, y, 12, 16, 320, 320);
    } else if (match_team_count >= 3) {
        if (match_team_tallies[0].rounds_won != 0)
            gfx_blit_masked_clipped(gfx_sprite_sheet[148] + 208 + (match_team_tallies[0].rounds_won - 1) * 12,
                       gfx_screen_buffer, 7, y - 1, 9, 9, 320, 320);
        if (match_team_tallies[2].rounds_won != 0)
            gfx_blit_masked_clipped(gfx_sprite_sheet[148] + 208 + (match_team_tallies[2].rounds_won - 1) * 12,
                       gfx_screen_buffer, 7, y + 7, 9, 9, 320, 320);
        if (match_team_tallies[1].rounds_won != 0)
            gfx_blit_masked_clipped(gfx_sprite_sheet[148] + 208 + (match_team_tallies[1].rounds_won - 1) * 12,
                       gfx_screen_buffer, 305, y - 1, 9, 9, 320, 320);
        if (match_team_count == 4 && match_team_tallies[3].rounds_won != 0)
            gfx_blit_masked_clipped(gfx_sprite_sheet[148] + 208 + (match_team_tallies[3].rounds_won - 1) * 12,
                       gfx_screen_buffer, 305, y + 7, 9, 9, 320, 320);
    }
}

/* 0x1150fc: draws the status line's label. */
void view_draw_status_label(void)
{
    if (match_round_time_left < 0)
        return;
    if (challenge_mode != 0) {
        gfx_blit_masked_clipped(gfx_sprite_sheet[599], gfx_screen_buffer, 125, 10, 76, 8, 320, 320);
    } else if (landscape_generating == 0) {
        gfx_blit_masked_clipped(gfx_sprite_sheet[599], gfx_screen_buffer, 73, 10, 128, 8, 320, 320);
        gfx_blit_masked_clipped(gfx_sprite_sheet[752] + 224, gfx_screen_buffer, 201, 10, 46, 8, 320, 320);
    } else {
        gfx_blit_masked_clipped(gfx_sprite_sheet[744] + 112, gfx_screen_buffer, 76, 10, 168, 8, 320, 320);
    }
}

/* 0x1151c1: a blinking 32x8 sign. */
void view_draw_blink_sign_32x8(void)
{
    demo_sign_blink++;
    demo_sign_blink &= 63;
    if (demo_running != 0 && menu_overlay_open == 0 && view_demo_sign_hidden == 0) {
        if (demo_sign_blink < 32)
            gfx_blit_masked_clipped(gfx_sprite_sheet[64] + 272, gfx_screen_buffer, 144, 32, 32, 8, 320, 320);
        else
            gfx_blit_masked_clipped(gfx_sprite_sheet[72] + 272, gfx_screen_buffer, 144, 32, 32, 8, 320, 320);
    }
}

/* 0x11524c */
void view_draw_objects(void)
{
    view_sprite_count = 0;
    worm_arrow_draw();
    weapon_blasts_draw();
    weapon_debris_draw();
    weapon_draw_target_pointer();
    weapon_girder_draw();
    weapon_impact_draw();
    weapon_draw_sight();
    weapon_draw_homing_target();
    weapon_sheep_draw();
    view_draw_worms();
    crate_draw();
    weapon_shots_draw();
    weapon_mines_draw();
    weapon_bomblets_draw();
    weapon_timed_shot_draw();
    worm_death_debris_draw();
}

/* 0x1152a7 */
void game_tick_view_and_panel(void)
{
    view_clamp_position();
    panel_tick();
    if (match_preview_ticks == 0)
        view_update_energy_bars(panel_energy_bars, 288);
    turn_change_wind();
}

/* 0x1152d1: draws a frame and puts it on the screen. */
void view_draw_frame(void)
{
    game_drawing_frame = 1;
    view_draw();
    view_draw_objects();
    weapon_particles_draw();
    view_draw_queued();
    if (game_state.turn_clock_stopped == 0 && menu_overlay_open == 0 && match_round_time_left >= 0)
        view_draw_turn_timer();
    view_draw_energy_bars();
    panel_draw_icons();
    panel_draw_pointer();
    rope_draw();
    view_slide_energy_strip();
    if (net_strip_shown == 0) {
        if (msg_state != 2 && menu_overlay_open == 0 && panel_slide_speed == 0)
            gfx_overlay_msg_line(msg_strip + msg_scroll / 512 * 640, gfx_screen_buffer + 158 * 320);
    } else {
        gfx_overlay_msg_line(net_strip_shown, gfx_screen_buffer + 158 * 320);
    }
    if (match_preview_ticks != 0 && menu_overlay_open == 0)
        view_draw_status_label();
    view_draw_replay_sign();
    view_draw_blink_sign_32x8();
    menu_slide_blit();
    view_draw_panel_tab();
    if (game_paused != 0)
        view_draw_pause_sign();
    pal_upload_if_changed();
    if (gfx_planar_mode != 0) {
        view_draw_wind_bar(panel_wind_bar_picture, gfx_screen_buffer);
        gfx_copy_rows_planar(gfx_screen_buffer + 176 * 320, (uint8_t *)(gfx_page_offset + 0xa3700), 240);
        view_draw_power_bar(panel_power_bar_picture, gfx_screen_buffer);
        gfx_copy_rows_planar(gfx_screen_buffer + 187 * 320, (uint8_t *)(gfx_page_offset + 0xa3a70), 240);
        gfx_copy_view_planar(gfx_screen_buffer, (uint8_t *)(gfx_page_offset + 0xa0000));
        gfx_flip_page();
    } else {
        view_draw_wind_bar(panel_wind_bar_picture, (uint8_t *)0xa0000);
        view_draw_power_bar(panel_power_bar_picture, (uint8_t *)0xa0000);
        gfx_copy_view_linear(gfx_screen_buffer, (uint8_t *)0xa0000);
    }
    game_drawing_frame = 0;
}

/* 0x115477: shows a picture and fades it in; with `wait`, holds it and fades
 * it out again. */
void screen_show_picture(int wait, const uint8_t *src)
{
    int i;

    if (gfx_planar_mode != 0) {
        gfx_copy_view_planar(src, (uint8_t *)0xa0000);
        gfx_copy_view_planar(src, (uint8_t *)0xa4000);
        gfx_copy_view_planar(src, (uint8_t *)0xa8000);
        gfx_copy_view_planar(src, (uint8_t *)0xac000);
    } else {
        gfx_copy_screen(src, (uint8_t *)0xa0000);
    }
    pal_fade_colours = 0x100;
    pal_fade_wait(255);
    if (wait != 0) {
        for (i = 0; i < 150; i++)
            gfx_wait_retrace();
        pal_fade_colours = 0x100;
        pal_fade_wait(0);
    }
}

/* 0x115502: shows the loading screen. */
void screen_show_loading(void)
{
    int i;

    file_load(file_path_loading_wrw, gfx_screen_buffer);
    file_load(file_path_loading_wct, pal_base);
    for (i = 0; i < 0x400;)
        pal_shown[i++] = 0;
    pal_fade_level = 0;
    screen_show_picture(0, gfx_screen_buffer);
    pal_fade_colours = 0x100;
    for (i = 0; i < 0x2c0; i++) {
        pal_shown[i] = 0;
        pal_base[i] = 0;
    }
    pal_fade_colours = 0xb0;
    pal_fade_level = 0;
    screen_loading_shown = 1;
}

/* 0x115591: the two logos. */
void screen_show_logos(void)
{
    file_load(file_path_logo1_wrw, gfx_screen_buffer);
    file_load(file_path_logo1_wct, pal_base);
    screen_show_picture(1, gfx_screen_buffer);
    file_load(file_path_logo2_wrw, gfx_screen_buffer);
    file_load(file_path_logo2_wct, pal_base);
    screen_show_picture(1, gfx_screen_buffer);
}

/* 0x1155ee */
void game_reset_tick_count(void)
{
    int i;

    for (i = 0; i < 25; i++)
        gfx_wait_retrace();
    for (i = 0; i < 0x400;)
        pal_shown[i++] = 0;
    game_state.tick_count = 0;
    input_timer_ticks = 0;
}

/* 0x11561e: moves the pointer, or scrolls by it. */
void input_move_pointer(void)
{
    if (panel_visible != 0) {
        panel_pointer_qx += input_mouse_x - input_mouse_prev_x;
        panel_pointer_qy += input_mouse_y - input_mouse_prev_y;
    }
    if (game_state.choosing_point == 0 || game_state.turn_clock_stopped != 0)
        return;
    game_state.pointer_qx += (input_mouse_x - input_mouse_prev_x) * 4;
    game_state.pointer_qy += (input_mouse_y - input_mouse_prev_y) * 4;
    if (game_state.pointer_qx < 0)
        game_state.pointer_qx = 0;
    if (game_state.pointer_qx > 0xed4)
        game_state.pointer_qx = 0xed4;
    if (game_state.pointer_qy < 0x20)
        game_state.pointer_qy = 0x20;
    if (game_state.pointer_qy > 0x600)
        game_state.pointer_qy = 0x600;
    if (game_state.placing_girder == 0)
        return;
    if (game_state.pointer_qy < 0xa8)
        game_state.pointer_qy = 0xa8;
    if (game_state.pointer_qx - game_state.view_target_qx > 0x480)
        game_state.view_target_qx = game_state.pointer_qx - 0x480;
    if (game_state.pointer_qx - game_state.view_target_qx < 0x80)
        game_state.view_target_qx = game_state.pointer_qx - 0x80;
    if (game_state.pointer_qy - game_state.view_target_qy > 0x220)
        game_state.view_target_qy = game_state.pointer_qy - 0x220;
    if (game_state.pointer_qy - game_state.view_target_qy < 0x80)
        game_state.view_target_qy = game_state.pointer_qy - 0x80;
}

/* Widens the box to take in the point. */
#define BOUND(x, y)                                                       \
    {                                                                     \
        if (left > (x))                                                   \
            left = (x);                                                   \
        if (right < (x))                                                  \
            right = (x);                                                  \
        if (top > (y))                                                    \
            top = (y);                                                    \
        if (bottom < (y))                                                 \
            bottom = (y);                                                 \
    }

/* 0x1157b1: once the mouse has been still for a while, points the view at the
 * middle of what is moving. */
void view_follow_moving(void)
{
    int top, left, bottom, right;
    int i;
    int moving;

    left = 0x78000;
    top = 0x32000;
    right = 0;
    bottom = 0;
    if (menu_overlay_open != 0 || match_preview_ticks != 0)
        return;
    if (abs((input_mouse_prev_x - input_mouse_x) * 8) > 0x40
        || abs((input_mouse_prev_y - input_mouse_y) * 8) > 0x40)
        view_hold_ticks = 100;
    if (view_hold_ticks != 0)
        view_hold_ticks--;
    if (opt_action_tracking == 0 || view_hold_ticks != 0)
        return;
    for (i = 0; i < 16; i++) {
        moving = game_state.worms[i].speed_x != 0
            || abs(game_state.worms[i].speed_y) > 0x100
            || game_state.worms[i].thrown != 0
            || game_state.worms[i].animation == 10;
        if (game_state.worms[i].x != 0 && moving)
            BOUND(game_state.worms[i].x, game_state.worms[i].y)
    }
    i = 0;
    if (game_state.walkers[i].x != 0)
        BOUND(game_state.walkers[i].x, game_state.walkers[i].y)
    for (i = 0; i < 24; i++) {
        if (game_state.mines[i].x != 0) {
            if ((abs(game_state.mines[i].speed_x) & ~0x1ff) != 0
                || (abs(game_state.mines[i].speed_y) & ~0x1ff) != 0)
                moving = 1;
            else
                moving = 0;
            if (moving || game_state.mines[i].view_follow_ticks > 0) {
                if (game_state.mines[i].view_follow_ticks == 0)
                    game_state.mines[i].view_follow_ticks = 7;
                BOUND(game_state.mines[i].x, game_state.mines[i].y)
            }
        }
    }
    for (i = 0; i < 10; i++) {
        moving = (abs(game_state.bomblets[i].speed_x) & ~0xff) != 0
            || (abs(game_state.bomblets[i].speed_y) & ~0xff) != 0;
        if (game_state.bomblets[i].x != 0 && moving)
            BOUND(game_state.bomblets[i].x, game_state.bomblets[i].y)
    }
    if (left > right || top > bottom)
        return;
    game_state.view_target_qx = (left + right) / 2 / 512 * 4 - 0x280;
    game_state.view_target_qy = (top + bottom) / 2 / 512 * 4 - 0x1a0;
}

/* 0x115a95: fills the table of squares. */
void game_init_square_table(void)
{
    int i;

    for (i = 0; i < 256; i++)
        game_squares[i] = i * i;
}

/* 0x115ab4: the square root of the magnitude, by search up to 0x10000. */
int game_isqrt(int value)
{
    int result;
    int n, step;
    int i;

    n = 0x80;
    step = 0x80;
    value = abs(value);
    if (value > 0x10000) {
        result = sqrt(value);
    } else {
        for (i = 0; i < 7; i++) {
            step /= 2;
            if (value < game_squares[n])
                n -= step;
            else
                n += step;
        }
        result = n;
    }
    return result;
}

/* 0x115b19: a worm in play whose pending_damage leaves it energy gets one less
 * than its energy as pending_damage; then the teams' totals are redone. */
void worm_cap_pending_damage(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        if (game_state.worms[i].x != 0 && game_state.worms[i].surrendered == 0
            && game_state.worms[i].energy - game_state.worms[i].pending_damage > 0)
            game_state.worms[i].pending_damage = game_state.worms[i].energy - 1;
    }
    worm_deal_damage();
    match_total_team_energy();
    game_state.damage_dealt = 0;
    match_sudden_death_pending = 0;
}

/* 0x115b73: seeds the random numbers from the clock. */
void rng_seed_from_clock(void)
{
    unsigned int seed;

    seed = net_seed_or(rt_time(0));
    random_seed((seed & 0xffff) | seed << 16);
    landscape_make_random_code();
}

/* 0x115b99: one tick of the game. */
void game_tick(void)
{
    game_pause_tick();
    if (match_round_setup_pending != 0) {
        match_preview_ticks = 1;
        input_mouse_right = 1;
        panel_open_wait = 25;
        match_intermission_tick(landscape_seed);
    }
    if (game_paused == 0 && menu_overlay_open == 0) {
        if (game_state.settle_ticks != 0)
            game_state.settle_ticks--;
        if (game_state.turn_ticks_left != 0 && game_state.turn_clock_stopped == 0
            && game_state.pan_phase == 0 && menu_overlay_open == 0 && opt_turn_seconds != 70
            && game_state.unlock_wait == 0)
            game_state.turn_ticks_left--;
        if (opt_turn_seconds == 70 && match_preview_ticks != 0 && menu_overlay_open == 0)
            game_state.turn_ticks_left--;
        if (game_state.arrow_wait != 0)
            game_state.arrow_wait--;
        match_clock_tick();
        view_shake_step();
        ai_tick();
        input_replay_tick();
        view_follow_moving();
        view_follow_target();
        msg_tick();
        if (game_state.typing_code == 0)
            turn_player_tick();
        worm_tick_all();
        worm_move_all();
        weapon_mines_tick();
        weapon_blasts_tick();
        worm_arrow_bounce();
        weapon_shots_tick();
        weapon_girder_tick();
        weapon_impact_tick();
        weapon_timed_shot_tick();
        worm_death_debris_tick();
        weapon_bomblets_tick();
        crate_tick();
        view_step_power_wind_shown();
        rope_tick();
        rope_bungee_tick();
        weapon_sheep_tick();
        if (game_state.typing_code == 0)
            view_zoom_tick();
        turn_tick_countdowns();
        match_intermission_tick(landscape_seed);
        input_move_pointer();
        if (cd_track_ticks_left != 0)
            cd_track_ticks_left--;
    } else {
        if (cd_track_ticks_left != 0)
            cd_track_ticks_left--;
        view_zoom_tick();
        msg_tick();
    }
    if (cd_track_ticks_left <= 0 && menu_overlay_open != 0) {
        input_tick_save();
        cd_restart_track();
        input_tick_restore();
    }
    menu_game_tick();
    pal_fade_step();
    input_mouse_drop_motion();
    if (match_sudden_death_pending != 0 && menu_overlay_open == 0)
        worm_cap_pending_damage();
    landscape_code_key();
    cd_play_next_film();
    game_tick_view_and_panel();
}

/* 0x115da3: runs the ticks that are due since the last call, drawing a frame
 * whenever the timer has been caught up with. */
void game_catch_up_ticks(void)
{
    uint32_t end;
    uint32_t due;

    if (game_state.tick_count >= game_catchup_tick) {
        game_catchup_tick = game_state.tick_count;
    } else {
        input_timer_ticks = game_state.tick_count;
        end = game_tick_limit;
        while (end > game_state.tick_count) {
            if ((int32_t)game_state.tick_count > input_timer_ticks)
                input_timer_ticks = game_state.tick_count;
            while (game_state.tick_count == input_timer_ticks)
                ;
            due = input_timer_ticks;
            if (due > end)
                due = end;
            while (due > game_state.tick_count) {
                game_tick();
                game_state.tick_count++;
            }
            view_draw_frame();
        }
        input_timer_ticks = game_state.tick_count;
    }
}

/* The tick the loop may run to: the recording's while one plays. */
#define LIMIT() (net_game != 0 ? net_frames[net_first_machine].number : (uint32_t)input_timer_ticks)

/* 0x115e1e: the program: sets up, runs the game until told to leave, puts the
 * machine back and prints the way out. It ends in a jump to 0x111479. */
void game_main(void)
{
    int i;

    if (rt_getenv(game_env_wormscd) != 0)
        cd_path = rt_getenv(game_env_wormscd);
    game_init_state();
    rt_harderr(game_critical_error_handler);
    input_mouse_require();
    input_install_timer();
    net_start();
    input_remove_timer();
    rng_seed_from_clock();
    cd_init();
    file_load_status();
    opt_audio_quality = 10;
    snd_init(15000);
    gfx_set_bios_mode(0x13);
    pal_load_vga(0);
    gfx_wait_vretrace();
    input_install_timer();
    input_install_keyboard();
    match_clear_round();
    game_reset_tick_count();
    cd_check_disc();
    file_load_resident_data();
    match_clear_round();
    cd_film_index = random_range(0, 8);
    match_round_setup_pending = 1;
    gfx_video_mode_set = 1;
    match_preview_ticks = 1;
    input_mouse_left = 1;
    input_mouse_left = 1; /* twice: the match needs it */
    input_timer_ticks = 1;
    game_state.tick_count = 0;
    view_top_bar_slide = 40;
    for (i = 0; i < 0x2c0; i++) {
        pal_base[i] = 0;
        pal_shown[i] = 0;
    }
    pal_fade_palette = pal_base;
    pal_fade_wait(0);
    gfx_video_mode_set = 0;
    while (!pal_is_faded_out() && (input_keys[56] == 0 || input_keys[25] == 0)) {
        if (input_timer_ticks < (int32_t)game_state.tick_count)
            input_timer_ticks = game_state.tick_count;
        while (game_state.tick_count == input_timer_ticks)
            ;
        input_mouse_poll();
        input_read_keys();
        net_tick();
        if (LIMIT() <= game_state.tick_count)
            game_abort_exit();
        game_tick_limit = LIMIT();
        while (game_state.tick_count < game_tick_limit) {
            net_apply_frame();
            game_tick();
            game_state.tick_count++;
            game_catch_up_ticks();
        }
        view_draw_frame();
    }
    gfx_set_bios_mode(3);
    input_remove_keyboard();
    input_remove_timer();
    snd_shutdown();
    cd_fade_volume(cd_get_volume(), 0);
    cd_stop();
    net_stop();
    rt_printf(game_exit_mode_fmt, gfx_planar_mode);
}

/* 0x116054: takes the keyboard's state. Tab turns on what Alt and M do. */
void input_read_keys(void)
{
    int i;

    for (i = 0; i < 256; i += 4)
        *(uint32_t *)&input_keys[i] = *(volatile uint32_t *)&input_keys_held[i];
    if (input_keys[15] != 0)
        input_keys[50] = input_keys[56] = 1;
}

/* 0x116086 */
void input_mouse_drop_motion(void)
{
    input_mouse_x = input_mouse_prev_x;
    input_mouse_y = input_mouse_prev_y;
}

/* 0x11609b: the critical error handler. */
int __far game_critical_error_handler(unsigned deverr)
{
    if (deverr & 0xf000)
        return 0;
    return 2;
}
