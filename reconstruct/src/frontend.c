/* WRMS.EXE (Worms, Team17, 1995), code object, 0x120417-0x128003: the VGA's
 * retraces and palette, the palette's fades, text in the 10-pixel font, the
 * table of lines on the view, the front end's screens (the table of teams, a
 * team's names and typing them, its flag, the weapons' starting stocks, the
 * audio options, the custom files, loading and saving, the ranking, the game
 * options, the challenge mode and the worm options), the round's time, the quit
 * options, the results of a round and of a match, the statistics, the credits
 * and the artists of the custom levels, the main menu, the front end's tick,
 * the opening of its screens, what is set up for a round, what is counted per
 * worm and per side, the start of a match, the wait before a demonstration,
 * the time left drawn over the view, the front end's pointer, a check of the
 * credits, and the front end's screen sliding in and over the view. */
/* One translation unit, which starts at 0x1203b1 with data in the code object
 * (initial values of automatic arrays, not in this file) and ends after
 * 0x127ce5 and by 0x128055 (docs/units.md). It is cut at 0x128003, the
 * candidate the data favours; that is not shown. Compiled with -ox, without
 * -oa (docs/bytematching.md). The original's shared epilogue that most jumps
 * of 0x1204f8-0x127ce5 reach is at 0x12118d, in 0x121069, and ours keeps its
 * copy there too. A jump into a tail that itself ends in a jump matches only
 * when everything between has the original's length. */
/* wcc-flags: -zq -ox -s -5r */
#include <conio.h>
#include <i86.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "worms.h"

#pragma intrinsic(inp, outp)
#pragma intrinsic(strcat)

extern int32_t pal_fade_dirty, pal_fade_stepped;

/* The characters of glyphs 0x2e onwards; no terminator. */
extern char menu_font_chars[17];
/* The palette that the 32-step fades work from. */
extern uint8_t pal_fade_source[0x400];

/* Per entry of menu_labels: while it is not 0, 0x120c75 and 0x120d09 draw the
 * line from the font's second sheet. */
extern int32_t menu_label_highlights[32];


/* Whether the line at the bottom of the view is shown. */
extern int32_t menu_bottom_line_shown;

/* Lines of text the screens show. */
extern char menu_text_copyright[], menu_text_team17[], menu_text_play_game[],
    menu_text_team_entry[], menu_text_exit_to_dos[], menu_text_worm_options[], menu_text_credits[], menu_text_worm_rankings[],
    menu_text_challenge_rankings[], menu_text_main_spaces[], menu_text_exit_to_dos_ask[], menu_text_select_team[],
    menu_text_select_teams[], menu_text_league_header[], menu_text_start[], menu_text_up_padded[], menu_text_down[],
    menu_text_name_exists[], menu_text_last[], menu_text_clear[], menu_text_clear_team_ask[];


/* The lines that are changed while the cheat is on, and what each of three of
 * the lines of menu_weapon_lines reads with the cheat on and off. */
extern char menu_text_minigun[11], menu_text_uzi[11], menu_text_banana[11], menu_text_cluster[11],
    menu_text_sheep[11], menu_text_mines[11];
/* The stocks 20, 18 and 19, in that order, kept while the cheat is off. */
extern int32_t menu_kept_banana_stock, menu_kept_minigun_stock, menu_kept_sheep_stock;
/* How much of each code has been typed, and the two codes. */
extern int32_t menu_code_on_typed, menu_code_off_typed;
extern uint8_t menu_code_on[6], menu_code_off[6];
extern char menu_text_weapon_options[];

/* The lines of the audio options, and of the screen with three switches. */
extern char *menu_audio_lines[7];
extern char *menu_video_lines[3];
/* On the audio screen: two more volumes (inferred), a sound effect and a
 * track, both numbers that the screen steps through. */
extern int32_t menu_test_effect, menu_test_music;
extern char menu_text_audio_options[], menu_text_video_options[];


/* On the list of custom files, the name of the kind that is listed, and 1 for
 * the first kind or 0 for the second. The lines of the screen for loading and
 * saving. */
extern char menu_file_kind_text[11];
extern int32_t menu_file_kind_first;
extern char *menu_status_lines[5];
extern char menu_text_display_custom[], menu_text_up[], menu_custom_gfx_glob[], menu_text_landscape_files[],
    menu_text_speechpack_files[], menu_text_load_save_options[], menu_file_mode_read[];

/* gfx_planar_mode as it was when the settings were last saved. */
/* Which of the three things the screen that asks was asked to do. The action
 * that is about to be done: 1 saves and 2 loads, in the low half, once the high
 * half, a countdown, is used up (0x1231b4 clears it). And ticks until the
 * screen closes after an action. */
extern int32_t menu_asked_action, menu_pending_action, menu_close_wait;
extern char menu_text_save_status_ask[], menu_text_load_status_ask[], menu_text_default_status_ask[];

/* The eight lines of the ranking. */
extern char *menu_ranking_lines[8];

/* The ranking: per worm of saved_settings.teams, which it is (team in the high half,
 * name number in the low) and its score, kills of it in the low half and
 * in the high half kills as a percentage of matches (inferred). */
typedef struct {
    int32_t worm;
    int32_t score;
} rank_t;
STATIC_ASSERT(rank_t_size, sizeof(rank_t) == 8);
extern rank_t menu_worm_ranking[80];

extern char menu_text_loading_status[], menu_text_worm_rankings_title[], menu_text_rankings_header[];

/* The first page of the game options: its settings (meanings inferred from
 * their values; worms.h has some), and its eleven lines. */
extern char *menu_game_lines_1[11];
extern char menu_text_game_options[], menu_text_clear_league_ask[];

/* The second page's eleven lines (worms.h has its settings). */
extern char *menu_game_lines_2[11];
extern char menu_text_game_options_2[];

/* The third page's five lines (worms.h has its settings). */
extern char *menu_game_lines_3[5];
extern char menu_text_game_options_3[], menu_password_line_blank[], menu_password_label[], menu_text_play[];
/* The line with the password, "PASSWORD:" with what is typed from its 10th
 * character, up to 8. */
extern char menu_password_line[];
/* Whether a password is being typed, and how many characters it has. */
extern int32_t menu_password_typing, menu_password_length;
extern char menu_text_challenge_rankings_title[];

/* The lines of the ten records of the rankings that are shown. */
extern char *menu_record_lines[10];


/* Ten lines of the screen of the challenge mode, and the five of the worm
 * options. */
extern char *menu_congrats_lines[10], *menu_options_lines[5];
extern char menu_text_worm_options_title[];

/* Three lines with a time in them: the round's, the round's again for the
 * challenge mode, and the match's with the number of rounds, which is
 * match_rounds_played. */
extern char menu_round_time_line[], menu_challenge_time_line[], menu_match_time_line[];
/* The values 0x124fb0 sets aside. */
extern int32_t panel_saved_y, panel_saved_speed, panel_saved_open, panel_saved_visible, panel_saved_flip;
extern char menu_text_round_drawn[], menu_text_after_time_out[], menu_text_sudden_death[], menu_text_quit_options[],
    menu_text_draw_round[], menu_text_resume_game[], menu_text_resume_challenge[], menu_text_exit_to_main[];

/* The line each of the three results puts the winners' names into, as an
 * automatic array starts: Watcom keeps such initial values at the start of the
 * object's code (docs/units.md). The names go over the first 8 characters. */
typedef struct {
    char text[24];
} line24_t;
typedef struct {
    char text[28];
} line28_t;
STATIC_ASSERT(line24_t_size, sizeof(line24_t) == 24);
STATIC_ASSERT(line28_t_size, sizeof(line28_t) == 28);
extern const line24_t menu_round_winner_template, menu_match_winner_template;
extern const line28_t menu_challenge_winner_template;

/* Lines with a number in them: the round's, with and without "(AFTER TIME
 * OUT)", the challenge's, the same two, and the score. */
extern char menu_round_timeout_line[], menu_round_line[], menu_challenge_timeout_line[], menu_challenge_line[],
    menu_score_line[];
/* A line that takes the next password from its 19th character. */
extern char *menu_next_password_line;
extern char menu_text_continue_challenge[], menu_text_display_rankings[], menu_text_result_after_time_out[], menu_text_match_result[];

/* The text that takes an award's number, as an automatic array starts. */
typedef struct {
    char text[7];
} text7_t;
STATIC_ASSERT(text7_t_size, sizeof(text7_t) == 7);
extern const text7_t menu_kills_template;

/* On the screen of the statistics: ticks until it closes after saving, ticks of
 * the countdown that saves, and a flag that takes "EXIT" out of use
 * (inferred; nothing found sets it). */
extern int32_t menu_stats_close_wait, menu_stats_save_wait, menu_stats_exit_off;
/* The credits' lines and the lines naming the artists of the custom levels:
 * each character of the credits' is moved up by the line's number plus 1. */
extern char *menu_staff_lines[11];
extern char *menu_artist_lines[11];
extern char menu_text_worm_of_match[], menu_text_best_shot[], menu_text_most_violent[], menu_text_most_useless[],
    menu_text_save_status[], menu_exit_line_fmt[], menu_text_game_credits[], menu_text_custom_artists[];

/* The line being typed into: where its name starts and how long the name may
 * be. menu_cursor: where the cursor is. */
extern char *menu_name_text;
extern int32_t menu_name_max_length;
extern int32_t menu_cursor;
/* Ticks for which no key is taken (inferred). */
extern int32_t menu_key_wait;

/* The pictures of the flags: 13x14 pixels each, side by side every 16 pixels
 * of 320-wide lines. */
extern uint8_t menu_flag_pictures[];



/* Per side: how many worms it had after the last turn. */
extern int32_t match_worms_alive[4];
/* 4 less match_leader_count, or 0 once the match is decided (0x127483). */
extern int32_t match_sides_behind;
/* Seconds of 50 ticks without a press before a demonstration starts
 * (inferred), the tick that wait began at, and a flag that holds it off. */
extern int32_t menu_demo_delay, menu_idle_since, menu_input_seen;
/* What 0x127a8d keeps of game.controls_locked and unlock_wait while
 * menu_overlay_open is set. */
extern int32_t menu_saved_controls_locked, menu_saved_unlock_wait;
/* Cleared with menu_highlighted. */
extern int32_t menu_cleared_word;

/* The initial values of 0x127338's counts. */
typedef struct {
    int32_t n[4];
} counts4_t;
STATIC_ASSERT(counts4_t_size, sizeof(counts4_t) == 16);
extern const counts4_t match_zero_counts;
/* The two characters the time left is drawn from, and a terminator: the
 * initial value of 0x1276dd's. */
typedef struct {
    char text[3];
} text3_t;
STATIC_ASSERT(text3_t_size, sizeof(text3_t) == 3);
extern const text3_t view_clock_text_init;

void gfx_wait_in_retrace(void);
void gfx_wait_out_of_retrace(void);
void pal_fade_start(int target);
void pal_fade_out_steps(void);
void pal_fade_in_steps(void);
void menu_league_fill_lines(void);
void menu_league_sort(void);
int menu_names_equal(const char *a, const char *b, int n);
void menu_weapon_line_stock(int n);
void menu_draw_weapon_options(void);
void menu_set_cheat(int on);
void menu_audio_line_value(int line);
void menu_draw_audio_options(void);
void menu_video_line_value(int line);
void menu_draw_video_options(void);
void menu_draw_custom_files(void);
void menu_draw_load_save(void);
int file_save_status(void);
void file_default_status(void);
void menu_draw_status_confirm(void);
void menu_rank_worms(void);
void menu_draw_worm_rankings(void);
void menu_game_option_value(int line);
void menu_draw_game_options(void);
void menu_option_write_on_off(char **lines, int on, int line);
void menu_option_write_digit(char **lines, int value, int line);
void menu_option_write_level(char **lines, int level, int line);
void menu_game_options2_format_line(int line);
void menu_game_options2_draw(void);
void menu_game_options3_format_line(int line);
void menu_game_options3_draw(void);
void menu_challenge_mission_draw(void);
void menu_password_begin(void);
int menu_password_find_mission(void);
void menu_password_type_key(void);
void menu_challenge_rankings_format(void);
void menu_challenge_rankings_draw(void);
void menu_challenge_complete_draw(void);
void menu_worm_options_draw(void);
void menu_round_drawn_draw(void);
int menu_draw_winning_teams(int mask, int y);
void menu_round_result_draw(int mask);
void menu_match_result_draw(int mask);
void menu_match_awards_draw(void);
void menu_match_stats_draw(void);
void menu_credits_decipher_line(int n);
void menu_credits_draw(void);
void menu_team_edit_end_typing(void);
void menu_team_edit_next_line(void);
void menu_team_edit_draw_flag(void);
void menu_team_edit_tick(void);
void menu_main_tick(void);
void menu_exit_dos_tick(void);
void match_set_worm_energy(void);
void match_stats_count_turn(int worm);
int match_count_gone_worms(int team);
void match_record_league(int winners);
int match_check_round_over(void);

/* 0x120417: waits for a vertical retrace to be under way. */
void gfx_wait_in_retrace(void)
{
    while ((inp(0x3da) & 8) == 0)
        ;
}

/* 0x120426: waits for the display to be out of a vertical retrace. */
void gfx_wait_out_of_retrace(void)
{
    while ((inp(0x3da) & 8) != 0)
        ;
}

/* 0x120435: waits for the next vertical retrace to begin: it ends in a jump
 * back to 0x120417. */
void gfx_wait_retrace(void)
{
    gfx_wait_out_of_retrace();
    gfx_wait_in_retrace();
}

/* 0x12043c: sets one colour of the VGA's palette. No caller was found. */
void pal_set_colour(uint8_t index, uint8_t red, uint8_t green, uint8_t blue)
{
    outp(0x3c8, index);
    outp(0x3c9, red);
    outp(0x3c9, green);
    outp(0x3c9, blue);
}

/* 0x120453: at the next retrace, loads the VGA's palette from 256 entries of
 * 4 bytes, the fourth unused and the others scaled down to 6 bits, or makes it
 * black for a null pointer. */
void pal_load_vga(const uint8_t *palette)
{
    int i;

    gfx_wait_retrace();
    outp(0x3c8, 0);
    if (palette == 0) {
        for (i = 0; i < 768;) {
            i++;
            outp(0x3c9, 0);
        }
    } else {
        for (i = 0; i < 1024; i++) {
            if (i & 3)
                outp(0x3c9, palette[i] >> 2);
        }
    }
}

/* 0x1204a0: sets the VGA's overscan colour to 0 through the BIOS. */
void pal_overscan_black(void)
{
    union REGS regs;

    regs.w.ax = 0x1001;
    regs.w.bx = 0;
    int386(0x10, &regs, &regs);
}

/* 0x1204c9: whether the fade to black has reached level 0: pal_fade_level is 0 and
 * pal_fade_out_started is not (what they stand for is inferred, docs/structures.md). */
int pal_is_faded_out(void)
{
    if (pal_fade_level == 0 && pal_fade_out_started != 0)
        return 1;
    return 0;
}

/* 0x1204e4: starts a fade towards `target`: the level, pal_fade_level, goes there
 * from where it is. */
void pal_fade_start(int target)
{
    int time;

    time = game.tick_count;
    pal_fade_goal = target;
    pal_fade_last_tick = time;
}

/* 0x1204f8 */
void pal_fade_to_dim(void)
{
    pal_fade_last_tick = game.tick_count;
    pal_fade_goal = 80;
}

/* 0x120510 */
void pal_fade_out(void)
{
    pal_fade_last_tick = game.tick_count;
    pal_fade_goal = 0;
}

/* 0x12051a: makes the palette as shown, pal_shown, the one to fade, and
 * starts all of it fading to black from the full level. */
void pal_fade_out_all(void)
{
    int i;

    for (i = 0; i < 0x400; i++)
        pal_base[i] = pal_shown[i];
    pal_fade_level = 255;
    pal_fade_last_tick = game.tick_count;
    pal_fade_colours = 256;
    pal_fade_goal = 0;
    pal_fade_out_started = 1;
}

/* 0x12056c */
void pal_fade_in(void)
{
    pal_fade_last_tick = game.tick_count;
    pal_fade_goal = 255;
}

/* 0x120579: starts a fade from the palette at pal_base to `palette`. */
void pal_fade_to_palette(uint8_t *palette)
{
    pal_fade_palette = palette;
    pal_fade_level = 0;
    pal_fade_start(255);
}

/* 0x120593: loads the palette into the VGA if a fade step has changed it. */
void pal_upload_if_changed(void)
{
    if (pal_fade_dirty != 0) {
        pal_fade_dirty = 0;
        pal_load_vga(pal_shown);
    }
}

/* 0x1205b1: one step of a fade, by the time since the last one: moves the
 * level towards its target and computes pal_shown from the first pal_fade_colours
 * colours of pal_base, either scaled by the level out of 255 or moved that
 * far towards the palette at pal_fade_palette. At the target, a fade to a palette
 * makes what is shown the one at pal_base. */
void pal_fade_step(void)
{
    int step, i;

    pal_fade_stepped = 0;
    step = (int)(game.tick_count - pal_fade_last_tick) * 288 / 50;
    if (step != 0 && pal_fade_level != pal_fade_goal) {
        pal_fade_last_tick = game.tick_count;
        if (pal_fade_level != pal_fade_goal) {
            if (pal_fade_level > pal_fade_goal) {
                pal_fade_level -= step;
                if (pal_fade_level < pal_fade_goal)
                    pal_fade_level = pal_fade_goal;
            } else {
                pal_fade_level += step;
                if (pal_fade_level > pal_fade_goal)
                    pal_fade_level = pal_fade_goal;
            }
            if (pal_fade_palette == 0) {
                for (i = 0; i < pal_fade_colours * 4; i++)
                    pal_shown[i] = pal_base[i] * pal_fade_level / 255;
            } else {
                for (i = 0; i < pal_fade_colours * 4; i++)
                    pal_shown[i] = (pal_fade_palette[i] - pal_base[i])
                                    * pal_fade_level / 255 + pal_base[i];
            }
            pal_fade_stepped = 1;
            pal_fade_dirty = 1;
        }
        if (pal_fade_level == pal_fade_goal) {
            if (pal_fade_palette != 0) {
                for (i = 0; i < 0x400; i++)
                    pal_base[i] = pal_shown[i];
            }
            pal_fade_colours = 0xb0;
            pal_fade_palette = 0;
        }
    }
}

/* 0x120718: fades towards `target` and returns when the level is there, taking
 * one off the time of the last step each round, so that the fade moves however
 * fast the loop is. */
void pal_fade_wait(int target)
{
    int time;

    time = game.tick_count;
    pal_fade_goal = target;
    pal_fade_last_tick = time;
    while (pal_fade_level != pal_fade_goal) {
        pal_fade_step();
        pal_upload_if_changed();
        pal_fade_last_tick--;
    }
}

/* 0x12074d: fades the palette as shown to black in 32 steps. */
void pal_fade_out_steps(void)
{
    int i, level;

    for (i = 0; i < 0x400; i++)
        pal_fade_source[i] = pal_shown[i];
    for (level = 0; level < 32; level++) {
        for (i = 0; i < 0x400; i++)
            pal_shown[i] = pal_fade_source[i] * (31 - level) / 31;
        pal_load_vga(pal_shown);
    }
}

/* 0x1207aa: fades from black to the palette 0x12074d kept, in 32 steps. */
void pal_fade_in_steps(void)
{
    int i, level;

    for (level = 0; level < 32; level++) {
        for (i = 0; i < 0x400; i++)
            pal_shown[i] = pal_fade_source[i] * level / 31;
        pal_load_vga(pal_shown);
    }
}

/* 0x1207ed: the font's glyph for a character: 0 for a space, the capitals from
 * 1, the digits 1 to 9 from 0x22 and 0 after them, then the characters of the
 * table at 0x171d00, and 0x3f for any other. */
int gfx_font_glyph(char c)
{
    int i;

    if (c == ' ')
        return 0;
    if (c >= 'A' && c <= 'Z')
        return c - 0x40;
    if (c == '0')
        return 0x2b;
    if (c >= '1' && c <= '9')
        return c - 0xf;
    for (i = 0; i < sizeof(menu_font_chars) && c != menu_font_chars[i]; i++)
        ;
    return i + 0x2e;
}

/* 0x120842: draws a string into a 320-wide buffer, 10 pixels a character, from
 * the font's sheet menu_font_sheet. A '_' is a '-' drawn 4 lines lower. */
void gfx_draw_text(uint8_t *dst, char *text)
{
    int sheet;
    int glyph, drop;

    sheet = menu_font_sheet;
    for (; *text != 0; text++) {
        if (*text != ' ') {
            if (*text == '_') {
                glyph = gfx_font_glyph('-');
                drop = 4 * 320;
            } else {
                glyph = gfx_font_glyph(*text);
                drop = 0;
            }
            if (glyph < 64)
                gfx_blit_glyph10(menu_font + glyph / 32 * (10 * 320)
                               + glyph % 32 * 10 + sheet * (20 * 320),
                           dst + drop, 10, 0);
        }
        dst += 10;
    }
}

/* 0x1208f1: draws a string centred in the view, at line y. */
void screen_draw_text_centred(int y, char *text)
{
    gfx_draw_text(menu_text_view + y * 320 + 160 - strlen(text) * 10 / 2, text);
}

/* 0x12092c: draws a string centred on (x, y) of the view. */
void screen_draw_text_at(int x, int y, char *text)
{
    gfx_draw_text(menu_text_view + y * 320 + x - strlen(text) * 10 / 2, text);
}

/* 0x120969: makes entry n of the table at 0x343cfc the string, centred at
 * column x with its top at line y. A negative x or y keeps the centre or the
 * line that the entry had. */
void screen_set_label(int n, int x, int y, char *text)
{
    if (n < 32) {
        if (x < 0)
            x = menu_labels[n].x + strlen(menu_labels[n].text) * 10 / 2;
        if (y < 0)
            y = menu_labels[n].y;
        menu_labels[n].x = x - strlen(text) * 10 / 2;
        menu_labels[n].y = y;
        menu_labels[n].width = strlen(text) * 10;
        menu_labels[n].height = 10;
        menu_labels[n].text = text;
    }
}

/* 0x120a30: adds a line, centred in the view at line y: draws it and puts it
 * in the next entry of the table. Entry 31 is reused once the table is full. */
void screen_add_label_centred(int y, char *text)
{
    gfx_draw_text(menu_text_view + y * 320 + 160 - strlen(text) * 10 / 2, text);
    menu_last_label &= 31;
    if (menu_last_label < 31)
        menu_last_label++;
    screen_set_label(menu_last_label, 160, y, text);
}

/* 0x120aa3: the same, centred at column x. */
void screen_add_label_at(int x, int y, char *text)
{
    gfx_draw_text(menu_text_view + y * 320 + x - strlen(text) * 10 / 2, text);
    menu_last_label &= 31;
    if (menu_last_label < 31)
        menu_last_label++;
    screen_set_label(menu_last_label, x, y, text);
}

/* 0x120b1c: the entry whose rectangle has (x, y) inside it, or 0. menu_pointer_on_label
 * says whether there is one. */
int screen_label_at_point(int x, int y)
{
    int i;

    menu_pointer_on_label = 0;
    for (i = 1; i <= menu_last_label; i++) {
        if (x > menu_labels[i].x
            && x < menu_labels[i].x + menu_labels[i].width
            && y > menu_labels[i].y
            && y < menu_labels[i].y + menu_labels[i].height) {
            menu_pointer_on_label = 1;
            return i;
        }
    }
    return 0;
}

/* 0x120b92: draws entry n where it is. */
void screen_draw_label(int n)
{
    if (n != 0)
        gfx_draw_text(menu_text_view + menu_labels[n].y * 320 + menu_labels[n].x,
                   menu_labels[n].text);
}

/* 0x120bd1: erases entry n: copies its rectangle, widened to whole 4-byte
 * words, from the picture at 0x1dcf50. */
void screen_erase_label(int n)
{
    uint8_t *src, *dst;
    int x, row, skew, width;

    if (n != 0) {
        src = menu_background + menu_labels[n].y * 320 + menu_labels[n].x;
        dst = menu_text_view + menu_labels[n].y * 320 + menu_labels[n].x;
        skew = (uintptr_t)dst & 3;
        dst -= skew;
        src -= skew;
        width = skew + menu_labels[n].width;
        for (row = 0; row < menu_labels[n].height; row++) {
            for (x = 0; x < width; x += 4)
                *(uint32_t *)(dst + x) = *(uint32_t *)(src + x);
            src += 320;
            dst += 320;
        }
    }
}

/* 0x120c75: raises or lowers entry n's count and redraws it, from the second
 * sheet while the count is not 0. */
void screen_label_highlight(int n, int add)
{
    if (n != 0) {
        if (add != 0)
            menu_label_highlights[n]++;
        else
            menu_label_highlights[n]--;
        if (menu_label_highlights[n] != 0) {
            menu_font_sheet = 1;
            screen_draw_label(n);
            menu_font_sheet = 0;
        } else {
            screen_draw_label(n);
        }
    }
}

/* 0x120cc6: clears the counts. */
void screen_clear_highlights(void)
{
    int i;

    for (i = 0; i < 32;)
        menu_label_highlights[i++] = 0;
}

/* 0x120cdd: moves the highlight from the entry at 0x171d15 to entry n. */
void screen_move_highlight(int n)
{
    if (n != menu_highlighted) {
        screen_label_highlight(menu_highlighted, 0);
        screen_label_highlight(n, 1);
        menu_highlighted = n;
    }
}

/* 0x120d09: erases entry n and draws it again, from the sheet its count
 * selects. */
void screen_redraw_label(int n)
{
    if (n != 0) {
        if (menu_label_highlights[n] != 0) {
            menu_font_sheet = 1;
            screen_erase_label(n);
            screen_draw_label(n);
            menu_font_sheet = 0;
        } else {
            screen_erase_label(n);
            screen_draw_label(n);
        }
    }
}

/* 0x120d4b: whether two or more of the 16 records have a first field that is
 * not 0. */
int menu_enough_teams(void)
{
    int i, count;

    count = 0;
    for (i = 0; i < 16; i++) {
        if (saved_settings.teams[i].named[0] != 0)
            count++;
    }
    return count >= 2;
}

/* 0x120d73: draws a screen and starts music track 16. */
void menu_open_main(void)
{
    if (challenge_mode != 0) {
        challenge_restore_settings();
        challenge_mode = 0;
        challenge_settings_kept = 0;
    }
    menu_sample_set_browsed = 0;
    game_paused = 0;
    game.zoom_change = 1;
    menu_pointer_frozen = 0;
    game.typing_code = 0;
    input_keys_held[0x39] = 0;
    input_keys[0x39] = 0;
    view_reset_power_wind_bars();
    game.wind_change_pending = 1;
    game.round_running = 0;
    demo_running = 0;
    menu_draw_background();
    menu_last_label = 0;
    screen_draw_text_at(160, 0, menu_text_copyright);
    screen_draw_text_at(160, 12, menu_text_team17);
    if (menu_enough_teams()) {
        menu_pointer_x = 160;
        menu_pointer_y = 54;
        screen_add_label_centred(48, menu_text_play_game);
    } else {
        menu_pointer_x = 160;
        menu_pointer_y = 66;
        screen_add_label_centred(48, menu_text_blank);
    }
    screen_add_label_centred(60, menu_text_team_entry);
    screen_add_label_centred(150, menu_text_exit_to_dos);
    screen_add_label_centred(72, menu_text_worm_options);
    if (net_game != 0)
        screen_add_label_centred(96, menu_text_credits);
    else
        screen_add_label_centred(120, menu_text_credits);
    screen_add_label_centred(84, menu_text_worm_rankings);
    if (net_game == 0) {
        screen_add_label_centred(96, menu_text_challenge_mode);
        screen_add_label_centred(108, menu_text_challenge_rankings);
    }
    screen_draw_text_at(160, 24, menu_text_main_spaces);
    menu_screen = 1;
    menu_slide_rows = 168;
    menu_slide_pos = -168;
    menu_screen_shown = 1;
    menu_screen_opened_tick = game.tick_count;
    input_tick_save();
    cd_change_track(16, 255);
    input_tick_restore();
}

/* 0x120f49: draws a screen with two choices. It ends in 0x122366's code at
 * 0x1223b8. */
void menu_open_exit_to_dos(void)
{
    menu_draw_background();
    menu_last_label = 0;
    screen_draw_text_centred(78, menu_text_exit_to_dos_ask);
    screen_add_label_at(144, 90, menu_text_yes);
    screen_add_label_at(176, 90, menu_text_no);
    menu_pointer_x = 176;
    menu_pointer_y = 96;
    menu_screen = 2;
    menu_slide_rows = 168;
    menu_slide_pos = -168;
    menu_screen_shown = 1;
    menu_screen_opened_tick = game.tick_count;
}

/* 0x120fde: clears the teams' counts. */
void menu_clear_league_stats(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        saved_settings.league_records[i].played = 0;
        saved_settings.league_records[i].won = 0;
        saved_settings.league_records[i].lost = 0;
        saved_settings.league_records[i].worms_killed = 0;
        saved_settings.league_records[i].worms_lost = 0;
        saved_settings.league_records[i].points = 0;
    }
}

/* 0x121013: writes the magnitude of `value` in decimal into the `width`
 * characters at dst, right aligned and filled with spaces. */
void menu_format_number(char *dst, int value, int width)
{
    int digit;

    if (value < 0)
        value = -value;
    width--;
    if (value == 0)
        dst[width--] = '0';
    while (value != 0 && width >= 0) {
        digit = value % 10;
        dst[width--] = digit + '0';
        value /= 10;
    }
    while (width >= 0)
        dst[width--] = ' ';
}

/* 0x121069: fills in the table's 16 lines: the name's first 8 characters, four
 * of the counts, and the difference of the last two, with its sign just before
 * the first digit. It has the epilogue at 0x12118d that others jump to. */
void menu_league_fill_lines(void)
{
    int i, j, difference, sign;

    i = 0;
    while (i < 16) {
        for (j = 0; j < 8; j++)
            menu_league_lines[i][j] = saved_settings.teams[i].name[0][j];
        menu_format_number(menu_league_lines[i] + 9, saved_settings.league_records[i].played, 4);
        menu_format_number(menu_league_lines[i] + 13, saved_settings.league_records[i].won, 4);
        menu_format_number(menu_league_lines[i] + 17, saved_settings.league_records[i].worms_killed, 4);
        menu_format_number(menu_league_lines[i] + 21, saved_settings.league_records[i].worms_lost, 4);
        difference = saved_settings.league_records[i].worms_killed - saved_settings.league_records[i].worms_lost;
        menu_format_number(menu_league_lines[i] + 25, difference, 4);
        sign = 25;
        if (menu_league_lines[i][sign + 1] == ' ')
            sign++;
        if (menu_league_lines[i][sign + 1] == ' ')
            sign++;
        if (difference > 0)
            menu_league_lines[i][sign] = '+';
        if (difference < 0)
            menu_league_lines[i][sign] = '-';
        i++;
    }
}

/* 0x121194: sorts the teams: those whose played is not 0 first, by points
 * from the highest and then played from the lowest; and a team moves down
 * past one with a higher named[0] (0x1709e0). At most 255 passes are made. */
void menu_league_sort(void)
{
    int i, again, passes, swap;

    for (i = 0; i < 16; i++)
        menu_team_order[i] = i;
    again = 1;
    passes = 0;
    while (again != 0 && ++passes < 256) {
        again = 0;
        for (i = 0; i < 15; i++) {
            if ((saved_settings.league_records[menu_team_order[i]].points
                     < saved_settings.league_records[menu_team_order[i + 1]].points
                 && saved_settings.league_records[menu_team_order[i + 1]].played != 0)
                || (saved_settings.league_records[menu_team_order[i]].played == 0
                    && saved_settings.league_records[menu_team_order[i + 1]].played != 0)
                || (saved_settings.league_records[menu_team_order[i]].points
                        == saved_settings.league_records[menu_team_order[i + 1]].points
                    && saved_settings.league_records[menu_team_order[i]].played
                           > saved_settings.league_records[menu_team_order[i + 1]].played
                    && saved_settings.league_records[menu_team_order[i + 1]].played != 0)
                || saved_settings.teams[menu_team_order[i]].named[0]
                       < saved_settings.teams[menu_team_order[i + 1]].named[0]) {
                swap = menu_team_order[i];
                again = 1;
                menu_team_order[i] = menu_team_order[i + 1];
                menu_team_order[i + 1] = swap;
            }
        }
    }
}

/* 0x12128d: draws the page of the table. A team whose named[0] is 0 is shown
 * as the line at 0x160b55, and one with its bit in menu_teams_chosen_mask is highlighted.
 * It ends in a jump to the last call in 0x122aa6. */
void menu_draw_team_select(void)
{
    int i, y, team;
    char *text;

    menu_draw_background();
    menu_last_label = 0;
    if (challenge_mode != 0)
        screen_draw_text_centred(0, menu_text_select_team);
    else
        screen_draw_text_centred(0, menu_text_select_teams);
    screen_draw_text_centred(24, menu_text_league_header);
    y = 42;
    i = 0;
    while (i < 8) {
        team = menu_team_order[menu_teams_page * 8 + i];
        text = menu_league_lines[team];
        if (saved_settings.teams[team].named[0] == 0)
            screen_add_label_at(160, y, menu_text_blank);
        else
            screen_add_label_at(160, y, text);
        y += 12;
        i++;
        if (menu_teams_chosen_mask & (1 << team))
            screen_label_highlight(i, 1);
    }
    screen_add_label_at(280, 150, menu_text_exit);
    screen_add_label_at(200, 150, menu_text_start);
    if (challenge_mode != 0) {
        if (menu_teams_chosen < 1)
            screen_erase_label(10);
    } else {
        if (menu_teams_chosen < 2)
            screen_erase_label(10);
    }
    if (challenge_mode != 0) {
        screen_add_label_at(120, 150, menu_text_blank);
    } else {
        switch (saved_settings.friendly) {
        case 0:
            screen_add_label_at(120, 150, menu_text_league);
            break;
        case 1:
            screen_add_label_at(120, 150, menu_text_friendly);
            break;
        }
    }
    if (menu_teams_page != 0)
        screen_add_label_at(40, 150, menu_text_up_padded);
    else
        screen_add_label_at(40, 150, menu_text_down);
}

/* 0x1213e0: opens the table's screen at its first page. */
void menu_open_team_select(void)
{
    menu_teams_page = 0;
    menu_teams_chosen_mask = 0;
    menu_teams_chosen = 0;
    menu_pointer_x = 280;
    menu_pointer_y = 156;
    menu_league_sort();
    menu_league_fill_lines();
    menu_draw_team_select();
    screen_clear_highlights();
    menu_screen = 10;
    menu_slide_rows = 168;
    menu_slide_pos = -168;
    menu_screen_shown = 1;
    menu_screen_opened_tick = game.tick_count;
}

/* 0x12145d: one tick of the table's screen with a button held: chooses and
 * drops teams, leaves by lines 9 and 10 of the screen, changes line 11 and
 * turns the page by line 12. All but the leaving waits 35 ticks between
 * presses. */
void menu_tick_team_select(void)
{
    int direction, elapsed, i, team, mask, chosen;

    if (challenge_mode != 0)
        saved_settings.team_limit = 1;
    else
        saved_settings.team_limit = 4;
    if (input_mouse_left != 0 || input_mouse_right != 0) {
        if (input_mouse_left != 0)
            direction = 1;
        else
            direction = -1;
        elapsed = game.tick_count - menu_repeat_tick;
        if (elapsed > 35) {
            menu_repeat_tick = game.tick_count;
            for (i = 0; i < 8; i++) {
                if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == i + 1) {
                    team = menu_team_order[menu_teams_page * 8 + i];
                    if (saved_settings.teams[team].named[0] != 0) {
                        if (menu_teams_chosen_mask == 0)
                            menu_first_team = team;
                        if (saved_settings.team_controls[menu_first_team] == 3 || challenge_mode == 0) {
                            mask = 1 << team;
                            chosen = menu_teams_chosen_mask ^ mask;
                            if (menu_teams_chosen_mask & mask) {
                                menu_teams_chosen_mask = chosen;
                                menu_teams_chosen--;
                                screen_label_highlight(i + 1, 0);
                            } else if (menu_teams_chosen < saved_settings.team_limit) {
                                menu_teams_chosen++;
                                menu_teams_chosen_mask = chosen;
                                screen_label_highlight(i + 1, 1);
                            }
                            if (menu_teams_chosen > 1
                                || (challenge_mode != 0 && menu_teams_chosen >= 1))
                                screen_draw_label(10);
                            else
                                screen_erase_label(10);
                        }
                    }
                }
            }
        }
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 9) {
            menu_screen_shown = 0;
            menu_screen = 1;
            challenge_mode = 0;
        }
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 10) {
            if (challenge_mode != 0 && menu_teams_chosen >= 1) {
                menu_screen_shown = 0;
                menu_screen = 43;
                snd_play(26, 0x80, 255, 0);
            } else if (menu_teams_chosen > 1) {
                demo_running = 0;
                menu_screen_shown = 0;
                menu_screen = -1;
                pal_fade_out();
                snd_play(26, 0x80, 255, 0);
            }
        }
        if (elapsed > 35 && screen_label_at_point(menu_pointer_x, menu_pointer_y) == 11
            && challenge_mode == 0) {
            saved_settings.friendly += direction;
            if (saved_settings.friendly > 1)
                saved_settings.friendly = 0;
            if (saved_settings.friendly < 0)
                saved_settings.friendly = 1;
            switch (saved_settings.friendly) {
            case 0:
                menu_labels[11].text = menu_text_league;
                break;
            case 1:
                menu_labels[11].text = menu_text_friendly;
                break;
            }
            screen_redraw_label(11);
        }
        if (elapsed > 35 && screen_label_at_point(menu_pointer_x, menu_pointer_y) == 12) {
            menu_teams_page ^= 1;
            menu_draw_team_select();
        }
    } else {
        menu_repeat_tick = 0;
    }
}

/* 0x12174c: sets up the four sides from the teams chosen for them: the names,
 * each team name's width at 5 pixels a character, and two values per team. A
 * side without a team gets blank names. */
void match_copy_team_sides(void)
{
    int side, team, i, worm;

    side = 0;
    while (side < 4) {
        team = match_side_teams[side];
        if (team >= 0) {
            if (demo_running != 0)
                match_side_controls[side] = 0;
            else
                match_side_controls[side] = saved_settings.team_controls[team];
            match_side_energies[side] = saved_settings.team_energies[team];
            i = 0;
            while (i < 16) {
                if (i < 8)
                    team_names[side * 16 + i] = saved_settings.teams[team].name[0][i];
                else
                    team_names[side * 16 + i] = ' ';
                for (worm = 0; worm < 4; worm++)
                    worm_names[side * 64 + worm * 16 + i] =
                        saved_settings.teams[team].name[worm + 1][i];
                i++;
            }
            for (i = 7; i > 0 && team_names[side * 16 + i] == ' '; i--)
                ;
            team_name_widths[side] = (i + 1) * 5;
        } else {
            match_side_controls[side] = 3;
            for (i = 0; i < 16; i++) {
                team_names[side * 16 + i] = ' ';
                worm_names[side * 64 + i] = ' ';
                worm_names[side * 64 + 16 + i] = ' ';
                worm_names[side * 64 + 32 + i] = ' ';
                worm_names[side * 64 + 48 + i] = ' ';
            }
            team_name_widths[side] = 5;
        }
        side++;
    }
    worm_draw_name_labels();
    view_render_team_names();
}

/* 0x121904: whether the n characters at a and at b are the same. */
int menu_names_equal(const char *a, const char *b, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        if (*a != *b)
            return 0;
        b++;
        a++;
    }
    return 1;
}

/* 0x121926: whether the n characters at text are all spaces. */
int menu_name_is_blank(const char *text, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        if (*text != ' ')
            return 0;
        text++;
    }
    return 1;
}

/* 0x12194a: whether a name that is not blank is taken: among the 16 team names
 * for entry 0, else among all their worms' names, leaving out the one at
 * (team, entry). */
int menu_name_taken(const char *name, int team, int entry)
{
    int length, first, end, i, j;
    const team_t *record;

    if (entry != 0)
        length = 16;
    else
        length = 8;
    if (!menu_name_is_blank(name, length)) {
        if (entry != 0) {
            first = 1;
            end = 5;
        } else {
            first = 0;
            end = 1;
        }
        for (i = 0, record = saved_settings.teams; i < 16; record++, i++) {
            for (j = first; j < end; j++) {
                if ((i != team || j != entry)
                    && menu_names_equal(name, record->name[j], length))
                    return 1;
            }
        }
    }
    return 0;
}

/* 0x121a2b: writes the names of team menu_edited_team into the five lines, from
 * their 14th character. */
void menu_team_names_to_lines(void)
{
    int length, j, i;

    for (i = 0; i < 5; i++) {
        if (i != 0)
            length = 16;
        else
            length = 8;
        for (j = 0; j < length; j++)
            menu_team_name_lines[i][j + 13] = saved_settings.teams[menu_edited_team].name[i][j];
    }
}

/* 0x121a9b: takes the five names of team menu_edited_team back from the lines of the
 * screen. Each name's flag says whether it is not blank, and a blank name's
 * counts are cleared. The team's own flag is then cleared if four or more of
 * the five are blank, and else set if the team's name is not. */
void menu_team_names_from_lines(void)
{
    int length, j, i, blank;

    blank = 0;
    i = 0;
    for (; i < 5; i++) {
        if (i != 0)
            length = 16;
        else
            length = 8;
        for (j = 0; j < length; j++)
            saved_settings.teams[menu_edited_team].name[i][j] = menu_team_name_lines[i][j + 13];
        if (menu_name_is_blank(saved_settings.teams[menu_edited_team].name[i], length) == 0)
            saved_settings.teams[menu_edited_team].named[i] = 1;
        else
            saved_settings.teams[menu_edited_team].named[i] = 0;
        if (saved_settings.teams[menu_edited_team].named[i] == 0) {
            saved_settings.teams[menu_edited_team].matches[i] = 0;
            saved_settings.teams[menu_edited_team].kills[i] = 0;
            saved_settings.teams[menu_edited_team].deaths[i] = 0;
            blank++;
        }
    }
    if (blank >= 4)
        saved_settings.teams[menu_edited_team].named[0] = 0;
    else if (!menu_name_is_blank(saved_settings.teams[menu_edited_team].name[0], 8))
        saved_settings.teams[menu_edited_team].named[0] = 1;
}

/* 0x121be1: shows the line at 0x161638 at line 156 of the view, once. */
void menu_show_name_exists(void)
{
    if (menu_bottom_line_shown == 0) {
        screen_draw_text_at(160, 156, menu_text_name_exists);
        menu_bottom_line_shown = 1;
    }
}

/* 0x121c0d: erases that line: copies its 10 lines of pixels from the picture
 * at 0x1dcf50. */
void menu_hide_name_exists(void)
{
    uint8_t *src, *dst;
    int i;

    if (menu_bottom_line_shown != 0) {
        src = menu_background;
        dst = menu_text_view;
        src += 156 * 320;
        dst += 156 * 320;
        for (i = 0; i < 10 * 320; i += 4)
            *(uint32_t *)(dst + i) = *(uint32_t *)(src + i);
        menu_bottom_line_shown = 0;
    }
}

/* 0x121c51: right aligns the part before the first space of 8 characters. n is
 * that part's length, then the number of spaces before it. */
void menu_right_align_name(const char *src, char *dst)
{
    int n, i;

    n = 0;
    while (n < 8 && src[n] != ' ')
        n++;
    n = 8 - n;
    i = 0;
    while (i < n)
        dst[i++] = ' ';
    while (i < 8) {
        dst[i] = src[i - n];
        i++;
    }
}

/* 0x121ca1: draws the screen of team menu_edited_team. */
void menu_draw_team_edit(void)
{
    int i, y;

    menu_league_fill_lines();
    menu_bottom_line_shown = 0;
    menu_team_names_to_lines();
    menu_draw_background();
    menu_last_label = 0;
    screen_add_label_at(160, 6, menu_team_name_lines[0]);
    menu_right_align_name(saved_settings.team_flags[menu_edited_team].name, menu_sample_set_line + 16);
    y = 42;
    for (i = 1; i < 5; i++) {
        screen_add_label_at(160, y, menu_team_name_lines[i]);
        y += 12;
    }
    screen_add_label_at(55, 24, menu_control_names[saved_settings.team_controls[menu_edited_team]]);
    screen_add_label_at(55, 138, menu_text_last);
    screen_add_label_at(55, 126, menu_text_next);
    screen_add_label_at(265, 132, menu_text_exit);
    menu_format_number(menu_energy_line + 7, saved_settings.team_energies[menu_edited_team], 3);
    screen_add_label_at(232, 24, menu_energy_line);
    screen_add_label_at(160, 132, menu_text_clear);
    screen_add_label_at(160, 96, menu_gravestone_line);
    screen_add_label_at(160, 108, menu_sample_set_line);
    menu_team_edit_draw_flag();
}

/* 0x121df5: blanks the names of team menu_edited_team and clears what is kept for
 * it, and sets its saved_settings.team_controls to 3 and its saved_settings.team_energies to 100. */
void menu_clear_team(void)
{
    int i, j;

    for (i = 0; i < 5; i++) {
        j = 0;
        while (j < 16) {
            saved_settings.teams[menu_edited_team].name[i][j] = ' ';
            j++;
        }
        saved_settings.teams[menu_edited_team].matches[i] = 0;
        saved_settings.teams[menu_edited_team].kills[i] = 0;
        saved_settings.teams[menu_edited_team].deaths[i] = 0;
        saved_settings.teams[menu_edited_team].named[i] = 0;
    }
    saved_settings.league_records[menu_edited_team].played = 0;
    saved_settings.league_records[menu_edited_team].won = 0;
    saved_settings.league_records[menu_edited_team].lost = 0;
    saved_settings.league_records[menu_edited_team].worms_killed = 0;
    saved_settings.league_records[menu_edited_team].worms_lost = 0;
    saved_settings.league_records[menu_edited_team].points = 0;
    saved_settings.team_controls[menu_edited_team] = 3;
    saved_settings.team_energies[menu_edited_team] = 100;
}

/* 0x121ead: opens the screen of team menu_edited_team. */
void menu_open_team_edit(void)
{
    menu_pointer_x = 265;
    menu_pointer_y = 150;
    menu_typing_line = 0;
    menu_draw_team_edit();
    menu_screen = 3;
    menu_slide_rows = 168;
    menu_slide_pos = -168;
    menu_screen_shown = 1;
    file_list_pos = -1;
    menu_screen_opened_tick = game.tick_count;
}

/* 0x121f16: draws another screen with two choices. */
void menu_open_clear_team(void)
{
    menu_pointer_frozen = 0;
    menu_draw_background();
    menu_last_label = 0;
    screen_draw_text_centred(78, menu_text_clear_team_ask);
    screen_add_label_at(144, 90, menu_text_yes);
    screen_add_label_at(176, 90, menu_text_no);
    menu_pointer_x = 176;
    menu_pointer_y = 96;
    menu_screen = 15;
    menu_slide_rows = 168;
    menu_slide_pos = -168;
    menu_screen_shown = 1;
    menu_screen_opened_tick = game.tick_count;
}

/* 0x121fb1: one tick of the screen of a team's names with a button held: line
 * 1 blanks the team, and lines 1 and 2 leave the screen (inferred). */
void menu_tick_clear_team(void)
{
    if (input_mouse_left != 0) {
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 1) {
            menu_clear_team();
            menu_screen_shown = 0;
            menu_screen = 3;
        }
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 2) {
            menu_screen_shown = 0;
            menu_screen = 3;
        }
    }
}

/* 0x122021: writes a stock into 3 characters: " ON" if it is negative, "OFF"
 * if it is 0, else the number. */
void menu_format_stock(char *dst, int value)
{
    if (value < 0) {
        dst[0] = ' ';
        dst[1] = 'O';
        dst[2] = 'N';
    } else if (value == 0) {
        dst[0] = 'O';
        dst[1] = 'F';
        dst[2] = 'F';
    } else {
        menu_format_number(dst, value, 3);
    }
}

/* 0x12204e: writes the stock of line n at the 12th character of the line. With
 * the cheat on, lines 3, 5 and 9 show the stocks 20, 18 and 19. */
void menu_weapon_line_stock(int n)
{
    int stock;

    stock = n;
    if (menu_cheat_on != 0) {
        switch (n) {
        case 3:
            stock = 20;
            break;
        case 5:
            stock = 18;
            break;
        case 9:
            stock = 19;
            break;
        }
    }
    if (n < 18)
        menu_format_stock(menu_weapon_lines[n] + 11, saved_settings.weapon_stocks[stock]);
}

/* 0x1220a0: draws the screen: 18 lines in two columns. */
void menu_draw_weapon_options(void)
{
    int i, y;

    menu_draw_background();
    screen_draw_text_at(160, 0, menu_text_weapon_options);
    menu_last_label = 0;
    y = 24;
    i = 0;
    while (i < 18) {
        menu_weapon_line_stock(i);
        screen_add_label_at(80, y, menu_weapon_lines[i++]);
        menu_weapon_line_stock(i);
        screen_add_label_at(240, y, menu_weapon_lines[i]);
        i++;
        y += 12;
    }
    screen_add_label_at(160, 144, menu_text_exit);
}

/* 0x122122: with the cheat on, sets three values of every worm. */
void match_cheat_worm_weapons(void)
{
    int i;

    if (menu_cheat_on != 0)
        for (i = 0; i < 16; i++) {
            game.worms[i].alt_weapon_5 = 1;
            game.worms[i].alt_weapon_3 = 1;
            game.worms[i].alt_weapon_9 = 1;
        }
}

/* 0x122153: gives every team the starting stocks 18 to 20. */
void weapon_set_cheat_stocks(void)
{
    int team;

    for (team = 0; team < 4; team++) {
        game.stock[team * 22 + 20] = saved_settings.weapon_stocks[20];
        game.stock[team * 22 + 18] = saved_settings.weapon_stocks[18];
        game.stock[team * 22 + 19] = saved_settings.weapon_stocks[19];
    }
}

/* 0x1222e1: turns the cheat on or off, if that is a change: the stocks 18 to
 * 20, three of the screen's lines, and the screen if it is shown. It stands
 * here in the source, ahead of 0x122211: for the tail call in 0x122299 the
 * compiler moves the code from its entry to the first jump behind that
 * function, and leaves the other arm and the end here, at 0x122186. */
void menu_set_cheat(int on)
{
    int i;

    if (on != menu_cheat_on) {
        menu_cheat_on = on;
        if (on != 0) {
            match_cheat_on();
            saved_settings.weapon_stocks[20] = menu_kept_banana_stock;
            saved_settings.weapon_stocks[18] = menu_kept_minigun_stock;
            saved_settings.weapon_stocks[19] = menu_kept_sheep_stock;
            weapon_set_cheat_stocks();
            for (i = 0; i < 11; i++) {
                menu_weapon_lines[3][i] = menu_text_banana[i];
                menu_weapon_lines[5][i] = menu_text_minigun[i];
                menu_weapon_lines[9][i] = menu_text_sheep[i];
            }
        } else {
            match_cheat_off();
            menu_kept_banana_stock = saved_settings.weapon_stocks[20];
            saved_settings.weapon_stocks[20] = 0;
            menu_kept_minigun_stock = saved_settings.weapon_stocks[18];
            saved_settings.weapon_stocks[18] = 0;
            menu_kept_sheep_stock = saved_settings.weapon_stocks[19];
            saved_settings.weapon_stocks[19] = 0;
            weapon_set_cheat_stocks();
            for (i = 0; i < 11; i++) {
                menu_weapon_lines[3][i] = menu_text_cluster[i];
                menu_weapon_lines[5][i] = menu_text_uzi[i];
                menu_weapon_lines[9][i] = menu_text_mines[i];
            }
        }
        if (menu_screen == 6 && menu_overlay_open != 0)
            menu_draw_weapon_options();
    }
}

/* 0x122211: takes a key and returns 1 when the first code has been typed, 2
 * when the second has, and else 0. */
int menu_read_cheat_code(void)
{
    uint8_t key;

    key = input_get_key();
    if (key != 0) {
        if (key == menu_code_on[menu_code_on_typed])
            menu_code_on_typed++;
        else
            menu_code_on_typed = 0;
        if (key == menu_code_off[menu_code_off_typed])
            menu_code_off_typed++;
        else
            menu_code_off_typed = 0;
    }
    if (menu_code_on_typed > 5) {
        menu_code_on_typed = 0;
        menu_code_off_typed = 0;
        return 1;
    }
    if (menu_code_off_typed > 5) {
        menu_code_on_typed = 0;
        menu_code_off_typed = 0;
        return 2;
    }
    return 0;
}

/* 0x122299: on the screen of stocks, or on screen 0 while neither match_preview_ticks
 * nor menu_overlay_open is set, looks for the codes. */
void menu_check_cheat_codes(void)
{
    if ((menu_screen == 6 && menu_overlay_open != 0)
        || (match_preview_ticks == 0 && menu_overlay_open == 0 && menu_screen == 0)) {
        switch (menu_read_cheat_code()) {
        case 1:
            menu_set_cheat(1);
            break;
        case 2:
            menu_set_cheat(0);
            break;
        }
    }
}

/* 0x122366: opens the screen of stocks. */
void menu_open_weapon_options(void)
{
    menu_pointer_x = 160;
    menu_pointer_y = 150;
    menu_draw_weapon_options();
    menu_screen = 6;
    menu_slide_rows = 168;
    menu_slide_pos = -168;
    menu_screen_shown = 1;
    menu_screen_opened_tick = game.tick_count;
}

/* 0x1223c2: one tick of the screen of stocks with a button held: either button
 * steps the stock of the line pointed at, within -1 to 9, once in 36 ticks;
 * line 19 leaves the screen. */
void menu_tick_weapon_options(void)
{
    int elapsed, i, step, stock;

    if (input_mouse_left != 0 || input_mouse_right != 0) {
        if (input_mouse_left != 0)
            step = 1;
        else
            step = -1;
        elapsed = game.tick_count - menu_repeat_tick;
        if (elapsed > 35)
            menu_repeat_tick = game.tick_count;
        if (elapsed > 35) {
            for (i = 0; i < 18; i++) {
                if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == i + 1 && i < 18) {
                    stock = i;
                    if (menu_cheat_on != 0) {
                        switch (i) {
                        case 3:
                            stock = 20;
                            break;
                        case 5:
                            stock = 18;
                            break;
                        case 9:
                            stock = 19;
                            break;
                        }
                    }
                    saved_settings.weapon_stocks[stock] += step;
                    if (saved_settings.weapon_stocks[stock] < -1)
                        saved_settings.weapon_stocks[stock] = 9;
                    if (saved_settings.weapon_stocks[stock] > 9)
                        saved_settings.weapon_stocks[stock] = -1;
                    menu_weapon_line_stock(i);
                    screen_redraw_label(i + 1);
                }
            }
        }
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 19) {
            menu_screen_shown = 0;
            menu_screen = 4;
        }
    } else {
        menu_repeat_tick = 0;
    }
}

/* 0x122519: writes the value of a line of the audio options into it. */
void menu_audio_line_value(int line)
{
    char *name;

    switch (line) {
    case 0:
        menu_format_number(menu_audio_lines[line] + 22, saved_settings.music_volume, 2);
        break;
    case 1:
        menu_format_number(menu_audio_lines[line] + 22, saved_settings.effects_volume, 2);
        break;
    case 2:
        menu_format_number(menu_audio_lines[line] + 22, menu_test_effect, 2);
        menu_format_number(menu_audio_lines[line] + 18, 68, 2);
        break;
    case 3:
        menu_format_number(menu_audio_lines[line] + 22, menu_test_music, 2);
        menu_format_number(menu_audio_lines[line] + 18, 16, 2);
        break;
    case 4:
        menu_format_number(menu_audio_lines[line] + 22, saved_settings.audio_quality, 2);
        break;
    case 6:
        name = landscape_names[file_list_pos];
        if (menu_sample_set_browsed == 0)
            menu_right_align_name(saved_settings.team_flags[match_side_teams[0]].name, menu_audio_lines[line] + 16);
        else
            menu_right_align_name(name, menu_audio_lines[line] + 16);
        break;
    }
}

/* 0x12261c: draws the audio options: 7 lines. It ends in a jump to the last
 * call of 0x1220a0. */
void menu_draw_audio_options(void)
{
    int i, y;

    menu_draw_background();
    screen_draw_text_centred(12, menu_text_audio_options);
    menu_last_label = 0;
    i = 0;
    while (i < 7) {
        menu_audio_line_value(i);
        /* The conditional does nothing; this function's match and those of
         * the functions sharing its end need it. */
        y = (i == 6 ? 6 : i) * 12 + 48;
        screen_add_label_at(160, y, menu_audio_lines[i]);
        i++;
    }
    screen_add_label_at(160, 144, menu_text_exit);
}

/* 0x122670: opens the audio options. */
void menu_open_audio_options(void)
{
    menu_pointer_x = 160;
    menu_pointer_y = 150;
    menu_test_effect = 0;
    menu_test_music = 0;
    file_list_matching(menu_custom_sfx_glob);
    menu_draw_audio_options();
    menu_screen = 7;
    menu_slide_rows = 168;
    menu_slide_pos = -168;
    menu_screen_shown = 1;
    menu_screen_opened_tick = game.tick_count;
}

/* 0x122701: one tick of the audio options with a button held: either button
 * steps the value of the line pointed at, once in 36 ticks, and lets it be
 * heard; line 8 leaves the screen. */
void menu_tick_audio_options(void)
{
    int elapsed, i, step, sound;

    if (input_mouse_left != 0 || input_mouse_right != 0) {
        if (input_mouse_left != 0)
            step = 1;
        else
            step = -1;
        elapsed = game.tick_count - menu_repeat_tick;
        if (elapsed > 35)
            menu_repeat_tick = game.tick_count;
        if (elapsed > 35) {
            for (i = 0; i < 7; i++) {
                if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == i + 1) {
                    switch (i) {
                    case 0:
                        saved_settings.music_volume += step;
                        if (saved_settings.music_volume < 0)
                            saved_settings.music_volume = 10;
                        if (saved_settings.music_volume > 10)
                            saved_settings.music_volume = 0;
                        input_tick_save();
                        cd_set_volume(saved_settings.music_volume * 255 / 10);
                        input_tick_restore();
                        break;
                    case 1:
                        saved_settings.effects_volume += step;
                        if (saved_settings.effects_volume < 0)
                            saved_settings.effects_volume = 10;
                        if (saved_settings.effects_volume > 10)
                            saved_settings.effects_volume = 0;
                        menu_overlay_open = 0;
                        snd_play(random_range(0, 2) + 3, 128, 255, 0);
                        menu_overlay_open = 1;
                        break;
                    case 2:
                        menu_test_effect += step;
                        if (menu_test_effect < 0)
                            menu_test_effect = 68;
                        if (menu_test_effect >= 69)
                            menu_test_effect = 0;
                        menu_overlay_open = 0;
                        sound = menu_test_effect;
                        if (sound == 59)
                            sound = 3;
                        snd_play(sound, 128, 255, 0);
                        menu_overlay_open = 1;
                        break;
                    case 3:
                        menu_test_music += step;
                        if (menu_test_music < 0)
                            menu_test_music = 16;
                        if (menu_test_music > 16)
                            menu_test_music = 0;
                        input_tick_save();
                        cd_change_track(menu_track_numbers[menu_test_music],
                                   saved_settings.music_volume * 255 / 10);
                        input_tick_restore();
                        break;
                    case 4:
                        saved_settings.audio_quality += step;
                        if (saved_settings.audio_quality < 0)
                            saved_settings.audio_quality = 10;
                        if (saved_settings.audio_quality > 10)
                            saved_settings.audio_quality = 0;
                        snd_set_output_rate(saved_settings.audio_quality * 1000 + 5000);
                        break;
                    case 5:
                        input_tick_save();
                        cd_change_track(menu_track_numbers[16], saved_settings.music_volume * 255 / 10);
                        input_tick_restore();
                        break;
                    case 6:
                        file_list_pos += step;
                        if (file_list_pos < 0)
                            file_list_pos = file_list_count - 1;
                        file_list_pos %= file_list_count;
                        snd_bank_load_team(0, landscape_names[file_list_pos]);
                        snd_bank_hashes[0] = 0;
                        game.current_worm = 0;
                        menu_sample_set_browsed = 1;
                        break;
                    }
                    menu_audio_line_value(i);
                    screen_redraw_label(i + 1);
                }
            }
        }
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 8) {
            input_tick_save();
            cd_change_track(menu_track_numbers[0], saved_settings.music_volume * 255 / 10);
            input_tick_restore();
            menu_screen_shown = 0;
            menu_screen = 4;
        }
    } else {
        menu_repeat_tick = 0;
    }
}

/* 0x122a31: writes " ON" or "OFF" at the 25th character of a switch's line. */
void menu_video_line_value(int line)
{
    switch (line) {
    case 0:
        if (saved_settings.full_motion_video != 0) {
            menu_video_lines[line][24] = ' ';
            menu_video_lines[line][25] = 'O';
            menu_video_lines[line][26] = 'N';
        } else {
            menu_video_lines[line][24] = 'O';
            menu_video_lines[line][25] = 'F';
            menu_video_lines[line][26] = 'F';
        }
        break;
    case 1:
        if (gfx_planar_mode != 0) {
            menu_video_lines[line][24] = ' ';
            menu_video_lines[line][25] = 'O';
            menu_video_lines[line][26] = 'N';
        } else {
            menu_video_lines[line][24] = 'O';
            menu_video_lines[line][25] = 'F';
            menu_video_lines[line][26] = 'F';
        }
        break;
    case 2:
        if (saved_settings.zoom_between_turns != 0) {
            menu_video_lines[line][24] = ' ';
            menu_video_lines[line][25] = 'O';
            menu_video_lines[line][26] = 'N';
        } else {
            menu_video_lines[line][24] = 'O';
            menu_video_lines[line][25] = 'F';
            menu_video_lines[line][26] = 'F';
        }
        break;
    }
}

/* 0x122aa6: draws the screen with the three switches. After its last call it
 * jumps to the epilogue in 0x121069. */
void menu_draw_video_options(void)
{
    int y, i;

    menu_draw_background();
    screen_draw_text_centred(12, menu_text_video_options);
    menu_last_label = 0;
    for (i = 0, y = 48; i < 3; i++, y += 24) {
        menu_video_line_value(i);
        screen_add_label_at(160, y, menu_video_lines[i]);
    }
    screen_add_label_at(160, 144, menu_text_exit);
}

/* 0x122b0e: opens the screen with the three switches. */
void menu_open_video_options(void)
{
    menu_pointer_x = 160;
    menu_pointer_y = 150;
    menu_draw_video_options();
    menu_screen = 9;
    menu_slide_rows = 168;
    menu_slide_pos = -168;
    menu_screen_shown = 1;
    menu_screen_opened_tick = game.tick_count;
}

/* 0x122b48: one tick of that screen with a button held: flips the switch
 * pointed at, once in 36 ticks, the second with the palette faded out around
 * the change; line 4 leaves the screen. */
void menu_tick_video_options(void)
{
    int elapsed, i;

    if (input_mouse_left != 0 || input_mouse_right != 0) {
        elapsed = game.tick_count - menu_repeat_tick;
        if (elapsed > 35)
            menu_repeat_tick = game.tick_count;
        if (elapsed > 35) {
            for (i = 0; i < 3; i++) {
                if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == i + 1) {
                    switch (i) {
                    case 0:
                        saved_settings.full_motion_video ^= 1;
                        break;
                    case 1:
                        gfx_planar_mode ^= 1;
                        pal_fade_out_steps();
                        gfx_video_mode_set = 0;
                        gfx_present_buffer_set_mode(gfx_planar_mode);
                        pal_fade_in_steps();
                        break;
                    case 2:
                        saved_settings.zoom_between_turns ^= 1;
                        break;
                    }
                    menu_video_line_value(i);
                    screen_redraw_label(i + 1);
                }
            }
        }
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 4) {
            menu_screen_shown = 0;
            menu_screen = 4;
        }
    } else {
        menu_repeat_tick = 0;
    }
}

/* 0x122c34: draws the list of custom files: 8 names from file_list_pos. */
void menu_draw_custom_files(void)
{
    char name[9];
    const char *entry;
    int i, j;

    menu_draw_background();
    screen_draw_text_centred(12, menu_text_display_custom);
    menu_last_label = 0;
    name[8] = 0;
    entry = landscape_names[file_list_pos];
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++)
            name[j] = entry[j];
        screen_draw_text_at(160, i * 12 + 48, name);
        entry += 8;
    }
    screen_add_label_at(55, 36, menu_text_up);
    screen_add_label_at(55, i * 12 + 48, menu_text_down);
    screen_add_label_at(265, i * 12 + 48, menu_text_exit);
    screen_add_label_at(265, 36, menu_file_kind_text);
}

/* 0x122cf0: opens the list of custom files with the first kind. */
void menu_open_custom_files(void)
{
    file_list_pos = 0;
    file_list_matching(menu_custom_gfx_glob);
    menu_file_kind_first = 1;
    menu_pointer_x = 265;
    menu_pointer_y = 150;
    menu_draw_custom_files();
    menu_screen = 40;
    menu_slide_rows = 168;
    menu_slide_pos = -168;
    menu_screen_shown = 1;
    menu_screen_opened_tick = game.tick_count;
}

/* 0x122d5e: one tick of that list with a button held: lines 1 and 2 scroll it,
 * once in 6 ticks; line 4 changes the kind of file, once in 26; line 3 leaves
 * the screen. */
void menu_tick_custom_files(void)
{
    int elapsed;

    if (input_mouse_left != 0 || input_mouse_right != 0) {
        elapsed = game.tick_count - menu_repeat_tick;
        if (elapsed > 5) {
            if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 1) {
                file_list_pos--;
                if (file_list_pos < 0)
                    file_list_pos = 0;
                menu_draw_custom_files();
                menu_repeat_tick = game.tick_count;
            }
            if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 2) {
                if (file_list_pos < file_list_count - 8)
                    file_list_pos++;
                menu_draw_custom_files();
                menu_repeat_tick = game.tick_count;
            }
        }
        if (elapsed > 25) {
            if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 4) {
                menu_file_kind_first ^= 1;
                if (menu_file_kind_first != 0) {
                    rt_sprintf(menu_file_kind_text, menu_text_landscape_files);
                    file_list_pos = 0;
                    file_list_matching(menu_custom_gfx_glob);
                } else {
                    rt_sprintf(menu_file_kind_text, menu_text_speechpack_files);
                    file_list_pos = 0;
                    file_list_matching(menu_custom_sfx_glob);
                }
                menu_draw_custom_files();
                menu_repeat_tick = game.tick_count;
            }
        }
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 3) {
            menu_screen_shown = 0;
            menu_screen = 12;
        }
    } else {
        menu_repeat_tick = 0;
    }
}

/* 0x122ebd: draws the screen for loading and saving: 5 lines. */
void menu_draw_load_save(void)
{
    int i, y;

    menu_draw_background();
    screen_draw_text_centred(12, menu_text_load_save_options);
    menu_last_label = 0;
    for (i = 0, y = 60; i < 5; i++, y += 12)
        screen_add_label_at(160, y, menu_status_lines[i]);
    screen_add_label_at(160, 144, menu_text_exit);
}

/* 0x122f06: opens the screen for loading and saving. */
void menu_open_load_save(void)
{
    menu_pointer_x = 160;
    menu_pointer_y = 150;
    menu_draw_load_save();
    menu_screen = 12;
    menu_slide_rows = 168;
    menu_slide_pos = -168;
    menu_screen_shown = 1;
    menu_screen_opened_tick = game.tick_count;
}

/* 0x122f40: whether the file can be opened for reading. */
int file_exists(const char *name)
{
    FILE *file;

    file = fopen(name, menu_file_mode_read);
    if (file != 0) {
        fclose(file);
        return 1;
    }
    return 0;
}

/* 0x122f5b: puts the settings into effect: two volumes, and the video mode if
 * it is not the one saved. */
void menu_apply_status(void)
{
    input_tick_save();
    cd_set_volume(saved_settings.music_volume * 255 / 10);
    input_tick_restore();
    snd_set_output_rate(saved_settings.audio_quality * 1000 + 5000);
    if (saved_settings.saved_double_buffer != gfx_planar_mode) {
        gfx_planar_mode ^= 1;
        pal_fade_out_steps();
        gfx_video_mode_set = 0;
        gfx_present_buffer_set_mode(gfx_planar_mode);
        pal_fade_in_steps();
    }
}

/* 0x122fdf: saves the settings. Returns 0. */
int file_save_status(void)
{
    saved_settings.saved_double_buffer = gfx_planar_mode;
    if (file_settings_path != 0)
        file_save(file_settings_path, &saved_settings, sizeof(saved_t));
    return 0;
}

/* 0x12300b: saves the second block to the same file. Returns 0. */
int file_save_kept_status(void)
{
    saved_settings.saved_double_buffer = gfx_planar_mode;
    if (file_settings_path != 0)
        file_save(file_settings_path, &challenge_settings_backup, sizeof(saved_t));
    return 0;
}

/* 0x123037: if the file is there, sets the defaults, loads it over them and
 * puts the settings into effect. Returns 0. */
int file_load_status(void)
{
    if (file_settings_path != 0 && file_exists(file_settings_path) != 0) {
        saved_settings = file_default_saves;
        file_load(file_settings_path, &saved_settings);
        menu_apply_status();
    }
    return 0;
}

/* 0x12307c: sets the defaults and puts them into effect. */
void file_default_status(void)
{
    saved_settings = file_default_saves;
    menu_apply_status();
}

/* 0x123099: one tick of the screen with a button held: lines 1 to 3 choose
 * what is to be done; lines 5 and 6 leave the screen. */
void menu_tick_load_save(void)
{
    int i;

    if (input_mouse_left != 0 || input_mouse_right != 0) {
        i = 0;
        while (i < 3) {
            if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == i + 1) {
                menu_asked_action = i;
                menu_screen_shown = 0;
                menu_screen = 14;
            }
            i++;
        }
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 5) {
            menu_screen_shown = 0;
            menu_screen = 40;
        }
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 6) {
            menu_screen_shown = 0;
            menu_screen = 4;
        }
    } else {
        menu_repeat_tick = 0;
    }
}

/* 0x123146: draws what was chosen as a question, and two answers. */
void menu_draw_status_confirm(void)
{
    menu_draw_background();
    menu_last_label = 0;
    switch (menu_asked_action) {
    case 0:
        screen_draw_text_centred(78, menu_text_save_status_ask);
        break;
    case 1:
        screen_draw_text_centred(78, menu_text_load_status_ask);
        break;
    case 2:
        screen_draw_text_centred(78, menu_text_default_status_ask);
        break;
    }
    screen_add_label_at(144, 90, menu_text_yes);
    screen_add_label_at(176, 90, menu_text_no);
}

/* 0x1231b4: opens the screen that asks. */
void menu_open_status_confirm(void)
{
    menu_draw_status_confirm();
    menu_pending_action = 0;
    menu_pointer_x = 176;
    menu_pointer_y = 96;
    menu_screen = 14;
    menu_slide_rows = 168;
    menu_slide_pos = -168;
    menu_screen_shown = 1;
    menu_screen_opened_tick = game.tick_count;
}

/* 0x123212: one tick of the screen that asks: counts down to the action and to
 * leaving, and else, with the button held, takes the answer. */
void menu_tick_status_confirm(void)
{
    if (menu_close_wait != 0) {
        menu_close_wait--;
        if (menu_close_wait == 0) {
            menu_screen_shown = 0;
            menu_screen = 12;
        }
    } else if (menu_pending_action != 0) {
        if (menu_pending_action > 2) {
            menu_pending_action -= 0x10000;
        } else {
            if (menu_pending_action == 1)
                file_save_status();
            if (menu_pending_action == 2)
                file_load_status();
            menu_screen_shown = 0;
            menu_screen = 12;
        }
    } else if (input_mouse_left != 0) {
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 1) {
            switch (menu_asked_action) {
            case 0:
                menu_pending_action = 0x20001;
                screen_draw_text_centred(114, menu_text_saving_status);
                break;
            case 1:
                menu_pending_action = 0x20002;
                screen_draw_text_centred(114, menu_text_loading_status);
                break;
            case 2:
                file_default_status();
                menu_screen_shown = 0;
                menu_screen = 12;
                break;
            }
        }
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 2) {
            menu_screen_shown = 0;
            menu_screen = 12;
        }
    }
}

/* 0x12334b: ranks the 80 worms of saved_settings.teams, those with matches at 0 last,
 * and writes the first eight into the lines: the worm's name, the team's and
 * the points, with a '-' before them if the score is negative. */
void menu_rank_worms(void)
{
    int team, i, j, worm, n;
    rank_t swap;

    n = 0;
    team = 0;
    while (team < 20) {
        for (worm = 1; worm < 5; worm++) {
            menu_worm_ranking[n].worm = team << 16 | worm;
            if (saved_settings.teams[team].matches[worm] != 0) {
                menu_worm_ranking[n].score =
                    (saved_settings.teams[team].kills[worm] * 100
                     / saved_settings.teams[team].matches[worm]) << 16
                    | saved_settings.teams[team].kills[worm];
                if (menu_worm_ranking[n].score > 9999 << 16)
                    menu_worm_ranking[n].score =
                        saved_settings.teams[team].kills[worm] | 9999 << 16;
            } else {
                menu_worm_ranking[n].score = 0xf0000001;
            }
            n++;
        }
        team++;
    }
    while (n != 0) {
        n = 0;
        for (i = 0; i < 79; i++) {
            if (menu_worm_ranking[i].score < menu_worm_ranking[i + 1].score) {
                swap = menu_worm_ranking[i];
                menu_worm_ranking[i] = menu_worm_ranking[i + 1];
                menu_worm_ranking[i + 1] = swap;
                n = 1;
            }
        }
    }
    i = 0;
    while (i < 8) {
        if (menu_worm_ranking[i].score != 0xf0000001) {
            team = menu_worm_ranking[i].worm >> 16;
            worm = menu_worm_ranking[i].worm & 0xffff;
            j = 0;
            while (j < 16) {
                menu_ranking_lines[i][j] = saved_settings.teams[team].name[worm][j];
                if (j < 8)
                    menu_ranking_lines[i][17 + j] = saved_settings.teams[team].name[0][j];
                j++;
            }
            menu_format_number(menu_ranking_lines[i] + 25, menu_worm_ranking[i].score >> 16, 5);
            j = 25;
            while (menu_ranking_lines[i][j] == ' ' && j < 30)
                j++;
            if (menu_worm_ranking[i].score < 0)
                menu_ranking_lines[i][j - 1] = '-';
        } else {
            j = 0;
            while (j < 16) {
                menu_ranking_lines[i][j] = '-';
                if (j < 8)
                    menu_ranking_lines[i][17 + j] = '-';
                j++;
            }
            menu_format_number(menu_ranking_lines[i] + 25, 0, 5);
        }
        i++;
    }
}

/* 0x12356b: draws the ranking. */
void menu_draw_worm_rankings(void)
{
    int y, i;

    menu_draw_background();
    menu_last_label = 0;
    screen_draw_text_at(160, 0, menu_text_worm_rankings_title);
    screen_draw_text_at(160, 24, menu_text_rankings_header);
    for (i = 0, y = 42; i < 8; i++, y += 12)
        screen_draw_text_at(160, y, menu_ranking_lines[i]);
    screen_add_label_at(160, 144, menu_text_exit);
}

/* 0x1235c8: ranks the worms and opens the screen. */
void menu_open_worm_rankings(void)
{
    menu_pointer_x = 160;
    menu_pointer_y = 150;
    menu_rank_worms();
    menu_draw_worm_rankings();
    menu_screen = 16;
    menu_slide_rows = 168;
    menu_slide_pos = -168;
    menu_screen_shown = 1;
    menu_screen_opened_tick = game.tick_count;
}

/* 0x123607: one tick of the ranking's screen: line 1 leaves it. */
void menu_tick_worm_rankings(void)
{
    if (input_mouse_left != 0 || input_mouse_right != 0) {
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 1) {
            menu_screen_shown = 0;
            menu_screen = 1;
        }
    } else {
        menu_repeat_tick = 0;
    }
}

/* 0x12364a: draws the question and opens its screen. */
void menu_open_clear_league(void)
{
    menu_pointer_x = 176;
    menu_pointer_y = 96;
    menu_draw_background();
    menu_last_label = 0;
    screen_draw_text_centred(78, menu_text_clear_league_ask);
    screen_add_label_at(144, 90, menu_text_yes);
    screen_add_label_at(176, 90, menu_text_no);
    menu_screen = 8;
    menu_slide_rows = 168;
    menu_slide_pos = -168;
    menu_screen_shown = 1;
    menu_screen_opened_tick = game.tick_count;
}

/* 0x1236c3: one tick of that screen: line 1 clears the counts, line 2 does
 * not, and both leave. */
void menu_tick_clear_league(void)
{
    if (input_mouse_left != 0) {
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 1) {
            menu_clear_league_stats();
            menu_screen_shown = 0;
            menu_screen = 5;
        }
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 2) {
            menu_screen_shown = 0;
            menu_screen = 5;
        }
    }
}

/* 0x123755: writes the value of one of the first page's lines into it. Line 8
 * has none. The code map lists no jump table at 0x123729. */
void menu_game_option_value(int line)
{
    switch (line) {
    case 0:
        menu_format_number(menu_game_lines_1[line] + 27, saved_settings.rounds_to_win, 3);
        break;
    case 1:
        if (saved_settings.round_minutes < 35) {
            menu_format_number(menu_game_lines_1[line] + 27, saved_settings.round_minutes, 3);
        } else {
            menu_game_lines_1[line][27] = 'O';
            menu_game_lines_1[line][28] = 'F';
            menu_game_lines_1[line][29] = 'F';
        }
        break;
    case 2:
        if (saved_settings.turn_seconds < 70) {
            menu_format_number(menu_game_lines_1[line] + 27, saved_settings.turn_seconds, 3);
        } else {
            menu_game_lines_1[line][27] = 'O';
            menu_game_lines_1[line][28] = 'F';
            menu_game_lines_1[line][29] = 'F';
        }
        break;
    case 3:
        if (saved_settings.random_placing != 0) {
            menu_game_lines_1[line][24] = 'R';
            menu_game_lines_1[line][25] = 'A';
            menu_game_lines_1[line][26] = 'N';
            menu_game_lines_1[line][27] = 'D';
            menu_game_lines_1[line][28] = 'O';
            menu_game_lines_1[line][29] = 'M';
        } else {
            menu_game_lines_1[line][24] = ' ';
            menu_game_lines_1[line][25] = 'T';
            menu_game_lines_1[line][26] = 'E';
            menu_game_lines_1[line][27] = 'A';
            menu_game_lines_1[line][28] = 'M';
            menu_game_lines_1[line][29] = 'S';
        }
        break;
    case 4:
        if (saved_settings.max_mines != 0) {
            menu_format_number(menu_game_lines_1[line] + 27, saved_settings.max_mines, 3);
        } else {
            menu_game_lines_1[line][27] = 'O';
            menu_game_lines_1[line][28] = 'F';
            menu_game_lines_1[line][29] = 'F';
        }
        break;
    case 5:
        if (saved_settings.action_replay != 0) {
            menu_game_lines_1[line][27] = ' ';
            menu_game_lines_1[line][28] = 'O';
            menu_game_lines_1[line][29] = 'N';
        } else {
            menu_game_lines_1[line][27] = 'O';
            menu_game_lines_1[line][28] = 'F';
            menu_game_lines_1[line][29] = 'F';
        }
        break;
    case 6:
        if (saved_settings.round_time_shown != 0) {
            menu_game_lines_1[line][27] = ' ';
            menu_game_lines_1[line][28] = 'O';
            menu_game_lines_1[line][29] = 'N';
        } else {
            menu_game_lines_1[line][27] = 'O';
            menu_game_lines_1[line][28] = 'F';
            menu_game_lines_1[line][29] = 'F';
        }
        break;
    case 7:
        if (saved_settings.sudden_death != 0) {
            menu_game_lines_1[line][27] = ' ';
            menu_game_lines_1[line][28] = 'O';
            menu_game_lines_1[line][29] = 'N';
        } else {
            menu_game_lines_1[line][27] = 'O';
            menu_game_lines_1[line][28] = 'F';
            menu_game_lines_1[line][29] = 'F';
        }
        break;
    case 8:
        break;
    case 9:
        if (saved_settings.banzai != 0) {
            menu_game_lines_1[line][27] = ' ';
            menu_game_lines_1[line][28] = 'O';
            menu_game_lines_1[line][29] = 'N';
        } else {
            menu_game_lines_1[line][27] = 'O';
            menu_game_lines_1[line][28] = 'F';
            menu_game_lines_1[line][29] = 'F';
        }
        break;
    case 10:
        if (saved_settings.action_tracking != 0) {
            menu_game_lines_1[line][27] = ' ';
            menu_game_lines_1[line][28] = 'O';
            menu_game_lines_1[line][29] = 'N';
        } else {
            menu_game_lines_1[line][27] = 'O';
            menu_game_lines_1[line][28] = 'F';
            menu_game_lines_1[line][29] = 'F';
        }
        break;
    }
}

/* 0x1238e2: draws the first page of the game options. It ends in a jump to
 * 0x122b04, in 0x122aa6. */
void menu_draw_game_options(void)
{
    int i, y;

    menu_draw_background();
    screen_draw_text_at(160, 0, menu_text_game_options);
    menu_last_label = 0;
    i = 0;
    while (i < 11) {
        menu_game_option_value(i);
        if (i < 8)
            y = i * 12 + 15;
        else if (i == 8)
            y = 140;
        else
            y = (i - 1) * 12 + 15;
        screen_add_label_at(160, y, menu_game_lines_1[i]);
        i++;
    }
    screen_add_label_at(215, 157, menu_text_exit);
    screen_add_label_at(105, 157, menu_text_next);
}

/* 0x123974: opens the first page. */
void menu_open_game_options(void)
{
    menu_pointer_x = 105;
    menu_pointer_y = 161;
    menu_draw_game_options();
    menu_screen = 5;
    menu_slide_rows = 168;
    menu_slide_pos = -168;
    menu_screen_shown = 1;
    menu_screen_opened_tick = game.tick_count;
}

/* 0x1239dd: one tick of the first page. With a button held, every 36 ticks,
 * the line pointed at steps its setting, up with the button of input_mouse_left and
 * down with the other; line 9 goes to screen 8. Lines 12 and 13 leave for the
 * screens 4 and 41. Its jumps reach 0x1224f0, in 0x1223c2, and 0x122a20, in
 * 0x122701, among others. */
void menu_game_options_tick(void)
{
    int step, elapsed, i;

    if (input_mouse_left != 0 || input_mouse_right != 0) {
        if (input_mouse_left != 0)
            step = 1;
        else
            step = -1;
        elapsed = game.tick_count - menu_repeat_tick;
        if (elapsed > 35)
            menu_repeat_tick = game.tick_count;
        if (elapsed > 35) {
            for (i = 0; i < 11; i++) {
                if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == i + 1) {
                    switch (i) {
                    case 0:
                        saved_settings.rounds_to_win += step;
                        if (saved_settings.rounds_to_win < 1)
                            saved_settings.rounds_to_win = 9;
                        if (saved_settings.rounds_to_win > 9)
                            saved_settings.rounds_to_win = 1;
                        break;
                    case 1:
                        saved_settings.round_minutes += step * 5;
                        if (saved_settings.round_minutes < 5)
                            saved_settings.round_minutes = 35;
                        if (saved_settings.round_minutes > 35)
                            saved_settings.round_minutes = 5;
                        break;
                    case 2:
                        saved_settings.turn_seconds += step * 10;
                        if (saved_settings.turn_seconds < 10)
                            saved_settings.turn_seconds = 70;
                        if (saved_settings.turn_seconds > 70)
                            saved_settings.turn_seconds = 10;
                        game.turn_ticks = saved_settings.turn_seconds * 50;
                        break;
                    case 3:
                        saved_settings.random_placing ^= 1;
                        break;
                    case 4:
                        saved_settings.max_mines += step;
                        if (saved_settings.max_mines < 0)
                            saved_settings.max_mines = 8;
                        if (saved_settings.max_mines > 8)
                            saved_settings.max_mines = 0;
                        break;
                    case 5:
                        saved_settings.action_replay ^= 1;
                        break;
                    case 6:
                        saved_settings.round_time_shown ^= 1;
                        break;
                    case 7:
                        saved_settings.sudden_death ^= 1;
                        break;
                    case 8:
                        menu_screen_shown = 0;
                        menu_screen = 8;
                        break;
                    case 9:
                        saved_settings.banzai ^= 1;
                        break;
                    case 10:
                        saved_settings.action_tracking ^= 1;
                        break;
                    }
                    menu_game_option_value(i);
                    screen_redraw_label(i + 1);
                }
            }
        }
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 12) {
            menu_screen_shown = 0;
            menu_screen = 4;
        }
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 13) {
            menu_screen_shown = 0;
            menu_screen = 41;
        }
    } else {
        menu_repeat_tick = 0;
    }
}

/* 0x123c02: writes " ON" or "OFF" at the 28th character of a line. */
void menu_option_write_on_off(char **lines, int on, int line)
{
    if (on != 0) {
        lines[line][27] = ' ';
        lines[line][28] = 'O';
        lines[line][29] = 'N';
    } else {
        lines[line][27] = 'O';
        lines[line][28] = 'F';
        lines[line][29] = 'F';
    }
}

/* 0x123c31: the same, with one digit, or "OFF" for 0. */
void menu_option_write_digit(char **lines, int value, int line)
{
    if (value == 0) {
        lines[line][27] = 'O';
        lines[line][28] = 'F';
        lines[line][29] = 'F';
    } else {
        lines[line][27] = ' ';
        lines[line][28] = ' ';
        lines[line][29] = value + '0';
    }
}

/* 0x123c75: the same, with one of four levels by name. */
void menu_option_write_level(char **lines, int level, int line)
{
    switch (level) {
    case 0:
        lines[line][27] = 'O';
        lines[line][28] = 'F';
        lines[line][29] = 'F';
        break;
    case 1:
        lines[line][27] = 'M';
        lines[line][28] = 'I';
        lines[line][29] = 'N';
        break;
    case 2:
        lines[line][27] = 'M';
        lines[line][28] = 'E';
        lines[line][29] = 'D';
        break;
    case 3:
        lines[line][27] = 'M';
        lines[line][28] = 'A';
        lines[line][29] = 'X';
        break;
    }
}

/* 0x123d01: writes the value of one of the second page's lines into it. */
void menu_game_options2_format_line(int line)
{
    switch (line) {
    case 0:
        menu_option_write_digit(menu_game_lines_2, saved_settings.teleport_delay, line);
        break;
    case 1:
        menu_option_write_digit(menu_game_lines_2, saved_settings.airstrike_delay, line);
        break;
    case 2:
        menu_option_write_digit(menu_game_lines_2, saved_settings.homing_delay, line);
        break;
    case 3:
        menu_option_write_level(menu_game_lines_2, saved_settings.crate_drops, line);
        break;
    case 4:
        menu_option_write_level(menu_game_lines_2, saved_settings.wind_strength, line);
        break;
    case 5:
        menu_option_write_on_off(menu_game_lines_2, saved_settings.worm_select, line);
        break;
    case 6:
        menu_option_write_digit(menu_game_lines_2, saved_settings.worm_retreat, line);
        break;
    case 7:
        menu_option_write_on_off(menu_game_lines_2, saved_settings.girder_restrict, line);
        break;
    case 8:
        menu_option_write_on_off(menu_game_lines_2, saved_settings.flamelets, line);
        break;
    case 9:
        menu_option_write_on_off(menu_game_lines_2, saved_settings.fall_damage, line);
        break;
    case 10:
        menu_option_write_on_off(menu_game_lines_2, saved_settings.stockpiling, line);
        break;
    }
}

/* 0x123d95: draws the second page of the game options. */
void menu_game_options2_draw(void)
{
    int i, y;

    menu_draw_background();
    screen_draw_text_at(160, 0, menu_text_game_options_2);
    menu_last_label = 0;
    for (i = 0, y = 15; i < 11; i++, y += 12) {
        menu_game_options2_format_line(i);
        screen_add_label_at(160, y, menu_game_lines_2[i]);
    }
    screen_add_label_at(215, 157, menu_text_exit);
    screen_add_label_at(105, 157, menu_text_next);
}

/* 0x123deb: opens the second page. */
void menu_game_options2_open(void)
{
    menu_pointer_x = 105;
    menu_pointer_y = 161;
    menu_game_options2_draw();
    menu_screen = 41;
    menu_slide_rows = 168;
    menu_slide_pos = -168;
    menu_screen_shown = 1;
    menu_screen_opened_tick = game.tick_count;
}

/* 0x123e51: one tick of the second page, as 0x1239dd of the first: lines 1 to
 * 5 and 7 step through 0 to 3, the others flip. */
void menu_game_options2_tick(void)
{
    int step, elapsed, i;

    if (input_mouse_left != 0 || input_mouse_right != 0) {
        if (input_mouse_left != 0)
            step = 1;
        else
            step = -1;
        elapsed = game.tick_count - menu_repeat_tick;
        if (elapsed > 35)
            menu_repeat_tick = game.tick_count;
        if (elapsed > 35) {
            for (i = 0; i < 11; i++) {
                if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == i + 1) {
                    switch (i) {
                    case 0:
                        saved_settings.teleport_delay = (saved_settings.teleport_delay + step) & 3;
                        break;
                    case 1:
                        saved_settings.airstrike_delay = (saved_settings.airstrike_delay + step) & 3;
                        break;
                    case 2:
                        saved_settings.homing_delay = (saved_settings.homing_delay + step) & 3;
                        break;
                    case 3:
                        saved_settings.crate_drops = (saved_settings.crate_drops + step) & 3;
                        break;
                    case 4:
                        saved_settings.wind_strength = (saved_settings.wind_strength + step) & 3;
                        break;
                    case 5:
                        saved_settings.worm_select ^= 1;
                        break;
                    case 6:
                        saved_settings.worm_retreat = (saved_settings.worm_retreat + step) & 3;
                        break;
                    case 7:
                        saved_settings.girder_restrict ^= 1;
                        break;
                    case 8:
                        saved_settings.flamelets ^= 1;
                        break;
                    case 9:
                        saved_settings.fall_damage ^= 1;
                        break;
                    case 10:
                        saved_settings.stockpiling ^= 1;
                        break;
                    }
                    menu_game_options2_format_line(i);
                    screen_redraw_label(i + 1);
                }
            }
        }
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 12) {
            menu_screen_shown = 0;
            menu_screen = 4;
        }
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 13) {
            menu_screen_shown = 0;
            menu_screen = 42;
        }
    } else {
        menu_repeat_tick = 0;
    }
}

/* 0x124011: writes the value of one of the third page's lines into it. It has
 * two jump tables end to end, 5 entries at 0x123fe9 and 5 at 0x123ffd. */
void menu_game_options3_format_line(int line)
{
    switch (line) {
    case 0:
        menu_option_write_level(menu_game_lines_3, saved_settings.booby_traps, line);
        break;
    case 1:
        menu_option_write_on_off(menu_game_lines_3, saved_settings.dud_mines, line);
        break;
    case 2:
        switch (saved_settings.mine_delay) {
        case 0:
            menu_game_lines_3[line][27] = 'O';
            menu_game_lines_3[line][28] = 'F';
            menu_game_lines_3[line][29] = 'F';
            break;
        case 1:
            menu_game_lines_3[line][27] = ' ';
            menu_game_lines_3[line][28] = ' ';
            menu_game_lines_3[line][29] = '1';
            break;
        case 2:
            menu_game_lines_3[line][27] = ' ';
            menu_game_lines_3[line][28] = ' ';
            menu_game_lines_3[line][29] = '2';
            break;
        case 3:
            menu_game_lines_3[line][27] = ' ';
            menu_game_lines_3[line][28] = ' ';
            menu_game_lines_3[line][29] = '3';
            break;
        case 4:
            menu_game_lines_3[line][27] = ' ';
            menu_game_lines_3[line][28] = ' ';
            menu_game_lines_3[line][29] = 'R';
            break;
        }
        break;
    case 3:
        menu_option_write_on_off(menu_game_lines_3, saved_settings.same_landscape, line);
        break;
    case 4:
        menu_option_write_on_off(menu_game_lines_3, saved_settings.level_compat, line);
        break;
    }
}

/* 0x124127: draws the third page of the game options. It ends in a jump to
 * 0x122aff, in 0x122aa6. */
void menu_game_options3_draw(void)
{
    int i, y;

    menu_draw_background();
    screen_draw_text_at(160, 0, menu_text_game_options_3);
    menu_last_label = 0;
    for (i = 0, y = 51; i < 5; i++, y += 12) {
        menu_game_options3_format_line(i);
        screen_add_label_at(160, y, menu_game_lines_3[i]);
    }
    screen_add_label_at(160, 147, menu_text_exit);
}

/* 0x124187: opens the third page. */
void menu_game_options3_open(void)
{
    menu_pointer_x = 160;
    menu_pointer_y = 151;
    menu_game_options3_draw();
    menu_screen = 42;
    menu_slide_rows = 168;
    menu_slide_pos = -168;
    menu_screen_shown = 1;
    menu_screen_opened_tick = game.tick_count;
}

/* 0x1241d5: one tick of the third page, as 0x1239dd of the first: line 1 steps
 * through 0 to 3, line 3 through 0 to 4, the others flip. */
void menu_game_options3_tick(void)
{
    int step, elapsed, i;

    if (input_mouse_left != 0 || input_mouse_right != 0) {
        if (input_mouse_left != 0)
            step = 1;
        else
            step = -1;
        elapsed = game.tick_count - menu_repeat_tick;
        if (elapsed > 35)
            menu_repeat_tick = game.tick_count;
        if (elapsed > 35) {
            for (i = 0; i < 5; i++) {
                if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == i + 1) {
                    switch (i) {
                    case 0:
                        saved_settings.booby_traps = (saved_settings.booby_traps + step) & 3;
                        break;
                    case 1:
                        saved_settings.dud_mines ^= 1;
                        break;
                    case 2:
                        saved_settings.mine_delay += step;
                        if (saved_settings.mine_delay < 0)
                            saved_settings.mine_delay = 4;
                        saved_settings.mine_delay %= 5;
                        break;
                    case 3:
                        saved_settings.same_landscape ^= 1;
                        break;
                    case 4:
                        saved_settings.level_compat ^= 1;
                        break;
                    }
                    menu_game_options3_format_line(i);
                    screen_redraw_label(i + 1);
                }
            }
        }
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 6) {
            menu_screen_shown = 0;
            menu_screen = 4;
        }
    } else {
        menu_repeat_tick = 0;
    }
}

/* 0x124300: draws the chosen mission's text and its password. It ends in a
 * jump to 0x122b04, in 0x122aa6. */
void menu_challenge_mission_draw(void)
{
    int i, y;

    menu_draw_background();
    screen_draw_text_at(160, 0, menu_text_challenge_mode);
    menu_last_label = 0;
    for (i = 0, y = 42; i < 8; i++, y += 12)
        screen_draw_text_centred(y, challenge_missions[challenge_mission].text[i]);
    screen_draw_text_centred(24, challenge_missions[challenge_mission].title);
    rt_sprintf(menu_password_line, menu_password_line_blank);
    screen_add_label_at(100, 153, menu_password_line);
    rt_sprintf(menu_password_line, menu_password_label);
    strcat(menu_password_line, challenge_missions[challenge_mission].password);
    screen_redraw_label(1);
    screen_add_label_at(265, 153, menu_text_play);
}

/* 0x1243ec: opens the screen of the mission. */
void menu_challenge_mission_open(void)
{
    menu_pointer_x = 265;
    menu_pointer_y = 157;
    menu_challenge_mission_draw();
    menu_screen = 43;
    menu_slide_rows = 168;
    menu_slide_pos = -168;
    menu_screen_shown = 1;
    menu_screen_opened_tick = game.tick_count;
}

/* 0x124426: starts typing a password. */
void menu_password_begin(void)
{
    rt_sprintf(menu_password_line, menu_password_label);
    menu_password_typing = 1;
    menu_pointer_frozen = 1;
    menu_password_length = 0;
}

/* 0x124456: looks the typed password up and chooses its mission. Returns 0 if
 * there is one. */
int menu_password_find_mission(void)
{
    int result, i;

    result = 1;
    i = 0;
    while (i < 25 && result != 0) {
        result = strcmp(menu_password_line + 9, challenge_missions[i].password);
        i++;
        if (result == 0)
            challenge_mission = i - 1;
    }
    return result;
}

/* 0x124499: takes a key of the password: a capital, a digit or a space is
 * added, 8 takes the last one away, and 10 ends: with a mission's password,
 * its screen is left for screen 43. */
void menu_password_type_key(void)
{
    uint8_t c;
    int length;

    c = input_get_key();
    length = 8;
    if (c == 0)
        return;
    if (((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == ' ')
        && menu_password_length < length) {
        menu_password_line[9 + menu_password_length] = c;
        menu_password_line[10 + menu_password_length] = 0;
        if (menu_password_length < length)
            menu_password_length++;
    } else if (c == 8 && menu_password_length != 0) {
        menu_password_length--;
        menu_password_line[9 + menu_password_length] = ' ';
        menu_password_line[10 + menu_password_length] = 0;
    } else if (c == 10) {
        menu_password_typing = 0;
        menu_pointer_frozen = 0;
        if (menu_password_find_mission() == 0) {
            menu_screen_shown = 0;
            menu_screen = 43;
        }
    }
    screen_redraw_label(1);
}

/* 0x12456b: one tick of the password's screen: line 1 starts typing, line 2
 * leaves; and takes a key while typing. */
void menu_challenge_mission_tick(void)
{
    if (input_mouse_left != 0 || input_mouse_right != 0) {
        if ((int)(game.tick_count - menu_repeat_tick) > 35)
            menu_repeat_tick = game.tick_count;
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 1) {
            menu_password_begin();
            screen_redraw_label(1);
        }
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 2) {
            demo_running = 0;
            menu_screen_shown = 0;
            menu_screen = -1;
            pal_fade_out();
        }
    } else {
        menu_repeat_tick = 0;
    }
    if (menu_password_typing != 0)
        menu_password_type_key();
}

/* 0x12460d: writes the rankings' lines. */
void menu_challenge_rankings_format(void)
{
    int i, j;

    for (i = 0; i < 10; i++)
        for (j = 0; j < 20; j++)
            menu_record_lines[i][j] = ' ';
    i = 0;
    while (i < 10) {
        for (j = 0; j < 8; j++)
            menu_record_lines[i][j] = saved_settings.rankings[i].name[j];
        menu_format_number(menu_record_lines[i] + 12, saved_settings.rankings[i].score, 5);
        menu_format_number(menu_record_lines[i] + 22, saved_settings.rankings[i].mission * 100 / 25, 2);
        i++;
    }
}

/* 0x1246b4: draws the rankings of the challenge mode. */
void menu_challenge_rankings_draw(void)
{
    int i, y;

    menu_draw_background();
    menu_challenge_rankings_format();
    screen_draw_text_at(160, 0, menu_text_challenge_rankings_title);
    menu_last_label = 0;
    for (i = 0, y = 24; i < 10; i++, y += 12)
        screen_draw_text_centred(y, menu_record_lines[i]);
    screen_add_label_at(160, 153, menu_text_exit);
}

/* 0x124711: opens the rankings. */
void menu_challenge_rankings_open(void)
{
    challenge_record_score();
    menu_pointer_x = 160;
    menu_pointer_y = 157;
    menu_challenge_rankings_draw();
    menu_screen = 44;
    menu_slide_rows = 168;
    menu_slide_pos = -168;
    menu_screen_shown = 1;
    menu_screen_opened_tick = game.tick_count;
}

/* 0x124750: one tick of the rankings: line 1 leaves them. */
void menu_challenge_rankings_tick(void)
{
    if (input_mouse_left != 0 || input_mouse_right != 0) {
        if ((int)(game.tick_count - menu_repeat_tick) > 35)
            menu_repeat_tick = game.tick_count;
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 1) {
            demo_running = 0;
            menu_screen_shown = 0;
            menu_screen = 1;
        }
    } else {
        menu_repeat_tick = 0;
    }
}

/* 0x1247b3: draws the ten lines under "CHALLENGE MODE". */
void menu_challenge_complete_draw(void)
{
    int i, y;

    menu_draw_background();
    screen_draw_text_at(160, 0, menu_text_challenge_mode);
    menu_last_label = 0;
    for (i = 0, y = 24; i < 10; i++, y += 12)
        screen_draw_text_at(160, y, menu_congrats_lines[i]);
    screen_add_label_at(160, 147, menu_text_continue);
}

/* 0x124808: opens that screen and starts a tune. */
void menu_challenge_complete_open(void)
{
    menu_pointer_x = 160;
    menu_pointer_y = 151;
    menu_challenge_complete_draw();
    menu_screen = 45;
    menu_slide_rows = 168;
    menu_slide_pos = -168;
    menu_screen_shown = 1;
    menu_screen_opened_tick = game.tick_count;
    input_tick_save();
    cd_change_track(menu_track_numbers[14], saved_settings.music_volume * 255 / 10);
    input_tick_restore();
}

/* 0x124896: one tick of that screen: line 1 goes on to screen 44. */
void menu_challenge_complete_tick(void)
{
    if (input_mouse_left != 0 || input_mouse_right != 0) {
        if ((int)(game.tick_count - menu_repeat_tick) > 35)
            menu_repeat_tick = game.tick_count;
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 1) {
            demo_running = 0;
            menu_screen_shown = 0;
            menu_screen = 44;
        }
    } else {
        menu_repeat_tick = 0;
    }
}

/* 0x1248fe: draws the screen of the worm options. */
void menu_worm_options_draw(void)
{
    int i, y;

    menu_draw_background();
    menu_last_label = 0;
    screen_draw_text_at(160, 12, menu_text_worm_options_title);
    for (i = 0, y = 48; i < 5; i++, y += 12)
        screen_add_label_at(160, y, menu_options_lines[i]);
    screen_add_label_at(160, 144, menu_text_exit);
}

/* 0x12494c: opens it. */
void menu_worm_options_open(void)
{
    menu_pointer_x = 160;
    menu_pointer_y = 150;
    menu_worm_options_draw();
    menu_screen = 4;
    menu_slide_rows = 168;
    menu_slide_pos = -168;
    menu_screen_shown = 1;
    menu_screen_opened_tick = game.tick_count;
}

/* 0x124986: one tick of it: each of its six lines goes to a screen. */
void menu_worm_options_tick(void)
{
    if (input_mouse_left != 0) {
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 1) {
            menu_screen_shown = 0;
            menu_screen = 5;
        }
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 2) {
            menu_screen_shown = 0;
            menu_screen = 6;
        }
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 3) {
            menu_screen_shown = 0;
            menu_screen = 12;
        }
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 4) {
            menu_screen_shown = 0;
            menu_screen = 7;
        }
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 5) {
            menu_screen_shown = 0;
            menu_screen = 9;
        }
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 6) {
            menu_screen_shown = 0;
            menu_screen = 1;
        }
    }
}

/* 0x124a85: counts a tick of the round and of the match, and of the time left
 * if the round's time is not off. */
void match_clock_tick(void)
{
    if (menu_overlay_open == 0 && match_preview_ticks == 0 && game_paused == 0
        && game.round_running != 0 && match_round_time_left >= 0) {
        if (saved_settings.round_minutes < 35 && match_round_time_left != 0)
            match_round_time_left--;
        match_round_ticks++;
        match_ticks++;
    }
}

/* 0x124aec: sets the round's time: 3000 ticks per step of the option, 15000
 * with match_sudden_death set, and 250 more. With demo_running set it is 6000, and once,
 * one time in six, 14000. */
void match_round_time_reset(void)
{
    if (demo_running != 0) {
        match_round_time_left = 6000;
        if (demo_long_round == 0 && random_range(0, 5) == 0) {
            match_round_time_left = 14000;
            demo_long_round = 1;
        }
    } else {
        match_round_time_left = saved_settings.round_minutes * 3000;
    }
    if (match_sudden_death != 0)
        match_round_time_left = 15000;
    match_round_ticks = 0;
    match_round_time_left += 250;
}

/* 0x124b79: starts the match's time and the round's. */
void match_clock_start(void)
{
    match_ticks = 0;
    match_round_time_reset();
}

/* 0x124b89: the round's time left in seconds of 50 ticks. */
int match_round_seconds_left(void)
{
    match_round_timed_out = match_round_time_left / 50 == 0;
    return match_round_time_left / 50;
}

/* 0x124bba: writes the round's time, minutes and seconds of 50 ticks, into a
 * line and draws it at y. */
void menu_draw_round_time(int y)
{
    int total, minutes, seconds;

    total = match_round_ticks / 50;
    minutes = total / 60;
    seconds = total % 60;
    if (challenge_mode != 0) {
        menu_format_number(menu_challenge_time_line + 17, minutes, 2);
        if (menu_challenge_time_line[17] == ' ')
            menu_challenge_time_line[17] = '0';
        menu_format_number(menu_challenge_time_line + 20, seconds, 2);
        if (menu_challenge_time_line[20] == ' ')
            menu_challenge_time_line[20] = '0';
        screen_draw_text_at(160, y, menu_challenge_time_line);
    } else {
        menu_format_number(menu_round_time_line + 13, minutes, 2);
        if (menu_round_time_line[13] == ' ')
            menu_round_time_line[13] = '0';
        menu_format_number(menu_round_time_line + 16, seconds, 2);
        if (menu_round_time_line[16] == ' ')
            menu_round_time_line[16] = '0';
        screen_draw_text_at(160, y, menu_round_time_line);
    }
}

/* 0x124cac: the same with the match's time and its number of rounds, with an
 * 'S' behind "ROUND" for more than one. */
void menu_draw_match_time(int y)
{
    int total, minutes, seconds;

    total = match_ticks / 50;
    minutes = total / 60;
    seconds = total % 60;
    menu_format_number(menu_match_time_line + 6, minutes, 2);
    if (menu_match_time_line[6] == ' ')
        menu_match_time_line[6] = '0';
    menu_format_number(menu_match_time_line + 9, seconds, 2);
    if (menu_match_time_line[9] == ' ')
        menu_match_time_line[9] = '0';
    menu_format_number(menu_match_time_line + 13, match_rounds_played, 2);
    if (menu_match_time_line[13] == ' ')
        menu_match_time_line[13] = '0';
    if (match_rounds_played > 1)
        menu_match_time_line[21] = 'S';
    else
        menu_match_time_line[21] = ' ';
    screen_draw_text_at(160, y, menu_match_time_line);
}

/* 0x124d7a: draws "ROUND DRAWN", whether the time ran out, the round's time and
 * how the match goes on. */
void menu_round_drawn_draw(void)
{
    menu_draw_background();
    menu_last_label = 0;
    screen_draw_text_centred(48, menu_text_round_drawn);
    if (match_round_timed_out != 0)
        screen_draw_text_centred(60, menu_text_after_time_out);
    menu_draw_round_time(84);
    if (saved_settings.sudden_death != 0 && match_sudden_death == 0)
        screen_add_label_at(160, 144, menu_text_sudden_death);
    else
        screen_add_label_at(160, 144, menu_text_continue_match);
}

/* 0x124dea: opens that screen. It takes an argument that it does not read:
 * 0x12789e passes the winners' bits. */
void menu_round_drawn_open(int unused)
{
    menu_pointer_x = 160;
    menu_pointer_y = 150;
    menu_round_drawn_draw();
    menu_screen = 20;
    menu_slide_rows = 168;
    menu_slide_pos = -168;
    menu_screen_shown = 1;
    menu_screen_opened_tick = game.tick_count;
    game.round_running = 1;
    game.controls_locked = 1;
    game.unlock_wait = 0;
}

/* 0x124e5a: one tick of it: line 1 goes on, into sudden death, with the round's
 * time carried over, if that option is set and it has not begun. */
void menu_round_drawn_tick(void)
{
    int time;

    if (input_mouse_left != 0) {
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 1) {
            if (saved_settings.sudden_death != 0 && match_sudden_death == 0) {
                match_sudden_death_pending = 1;
                match_sudden_death = 1;
                game.round_running = 1;
                time = match_round_ticks;
                match_round_time_reset();
                match_round_ticks += time;
                match_round_timed_out = 0;
                menu_screen_shown = 0;
                menu_screen = -3;
                view_aim_at_current_worm_free();
                pal_fade_in();
            } else {
                game.round_running = 0;
                demo_running = 0;
                menu_screen_shown = 0;
                menu_screen = -2;
                pal_fade_out();
            }
        }
    }
}

/* 0x124f09: draws the quit options; in the challenge mode (inferred) the
 * first two are blank. */
void menu_quit_options_draw(void)
{
    menu_draw_background();
    screen_draw_text_at(160, 12, menu_text_quit_options);
    menu_last_label = 0;
    if (challenge_mode == 0) {
        screen_add_label_at(160, 48, menu_text_sudden_death);
        screen_add_label_at(160, 72, menu_text_draw_round);
        screen_add_label_at(160, 96, menu_text_resume_game);
    } else {
        screen_add_label_at(160, 48, menu_text_blank);
        screen_add_label_at(160, 72, menu_text_blank);
        screen_add_label_at(160, 84, menu_text_resume_challenge);
    }
    screen_add_label_at(160, 144, menu_text_exit_to_main);
}

/* 0x124fb0: sets five settings aside and gives them other values. */
void menu_quit_stash_panel_state(void)
{
    panel_saved_y = panel_y;
    panel_y = 176;
    panel_saved_speed = panel_slide_speed;
    panel_slide_speed = 0;
    panel_saved_open = panel_open;
    panel_open = 0;
    panel_saved_visible = panel_visible;
    panel_visible = 0;
    panel_saved_flip = panel_flip_page;
    panel_flip_page = 0;
}

/* 0x12500c: puts them back. */
void menu_quit_restore_panel_state(void)
{
    panel_y = panel_saved_y;
    panel_slide_speed = panel_saved_speed;
    panel_open = panel_saved_open;
    panel_visible = panel_saved_visible;
    panel_flip_page = panel_saved_flip;
}

/* 0x12503f: opens the quit options. */
void menu_quit_options_open(void)
{
    game_paused = 1;
    menu_quit_stash_panel_state();
    if (challenge_mode != 0) {
        menu_pointer_x = 160;
        menu_pointer_y = 90;
    } else {
        menu_pointer_x = 160;
        menu_pointer_y = 102;
    }
    menu_quit_options_draw();
    menu_screen = 30;
    menu_slide_rows = 168;
    menu_slide_pos = -168;
    menu_screen_shown = 1;
    menu_screen_opened_tick = game.tick_count;
}

/* 0x1250c5: one tick of them: lines 1 and 2, not there in the challenge mode,
 * start sudden death and draw the round; line 3 resumes and line 4 leaves for
 * the main menu. */
void menu_quit_options_tick(void)
{
    int time;

    if (input_mouse_left != 0) {
        if (challenge_mode == 0 && screen_label_at_point(menu_pointer_x, menu_pointer_y) == 1) {
            input_tick_save();
            cd_resume();
            cd_volume_restore();
            input_tick_restore();
            msg_weapon_line_wait = 50;
            match_sudden_death_pending = 1;
            game_paused = 0;
            game.choosing_point = menu_saved_choosing_point;
            match_sudden_death = 1;
            game.round_running = 1;
            time = match_round_ticks;
            match_round_time_reset();
            match_round_ticks += time;
            match_round_timed_out = 0;
            menu_screen_shown = 0;
            menu_screen = -3;
            game.worms[game.current_worm].moved_this_turn = 1;
            pal_fade_in();
        }
        if (challenge_mode == 0 && screen_label_at_point(menu_pointer_x, menu_pointer_y) == 2) {
            game_paused = 0;
            demo_running = 0;
            menu_screen_shown = 0;
            menu_screen = -2;
            match_redo_round_flag = 1;
            landscape_force_new = 1;
            pal_fade_out();
        }
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 3) {
            input_tick_save();
            cd_resume();
            cd_volume_restore();
            input_tick_restore();
            game.choosing_point = menu_saved_choosing_point;
            msg_weapon_line_wait = 50;
            game_paused = 0;
            game.round_running = 1;
            menu_screen_shown = 0;
            menu_screen = -3;
            game.worms[game.current_worm].moved_this_turn = 1;
            menu_quit_restore_panel_state();
            pal_fade_in();
        }
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 4) {
            game.zoom_change = 1;
            game.round_running = 0;
            menu_screen_shown = 0;
            menu_screen = 1;
            game_paused = 0;
            replay_state = 0;
            replay_recording = 0;
            replay_playing = 0;
            replay_pos = 0;
        }
    }
}

/* 0x1252b5: for each of the four sides in `mask` that has a team, draws a
 * line with the team's name, which of the three lines y tells, and moves y
 * down by 12. Returns y. */
int menu_draw_winning_teams(int mask, int y)
{
    line24_t round = menu_round_winner_template;
    line24_t match = menu_match_winner_template;
    line28_t challenge = menu_challenge_winner_template;
    char *line;
    int i, j, team;

    if (y == 85)
        line = challenge.text;
    else if (y == 72)
        line = match.text;
    else
        line = round.text;
    i = 0;
    while (i < 4) {
        if ((mask & 1 << i) != 0 && (team = match_side_teams[i]) >= 0) {
            for (j = 0; j < 8; j++)
                line[j] = saved_settings.teams[team].name[0][j];
            screen_draw_text_centred(y, line);
            y += 12;
        }
        i++;
    }
    return y;
}

/* 0x125370: draws the result of a round, or in the challenge mode of a
 * mission. With "AFTER TIME OUT" the mission's number is the one from 0, one
 * less than without. The last arm ends in 0x125f27, the last call and
 * epilogue of 0x125edd. */
void menu_round_result_draw(int mask)
{
    menu_draw_background();
    menu_last_label = 0;
    if (challenge_mode != 0) {
        menu_format_number(menu_challenge_line + 10, challenge_mission + 1, 2);
        if (menu_challenge_line[10] == ' ')
            menu_challenge_line[10] = '0';
        menu_format_number(menu_challenge_timeout_line + 10, challenge_mission, 2);
        if (menu_challenge_timeout_line[10] == ' ')
            menu_challenge_timeout_line[10] = '0';
        if (match_round_timed_out != 0)
            screen_draw_text_centred(18, menu_challenge_timeout_line);
        else
            screen_draw_text_centred(18, menu_challenge_line);
        menu_draw_round_time(48);
        menu_draw_winning_teams(mask, 85);
        if (match_team_tallies[0].rounds_won != 0) {
            challenge_add_points();
            if (challenge_mission + 1 == 25)
                screen_add_label_at(160, 144, menu_text_continue);
            else
                screen_add_label_at(160, 144, menu_text_continue_challenge);
            if (challenge_mission + 1 != 25) {
                rt_sprintf(menu_next_password_line + 18,
                           challenge_missions[challenge_mission + 1].password);
                screen_draw_text_at(160, 114, menu_next_password_line);
            }
        } else {
            screen_add_label_at(160, 144, menu_text_display_rankings);
            menu_format_number(menu_score_line + 15, challenge_points, 5);
            screen_draw_text_centred(114, menu_score_line);
        }
    } else {
        menu_format_number(menu_round_line + 6, match_rounds_played, 2);
        if (menu_round_line[6] == ' ')
            menu_round_line[6] = '0';
        menu_format_number(menu_round_timeout_line + 6, match_rounds_played, 2);
        if (menu_round_timeout_line[6] == ' ')
            menu_round_timeout_line[6] = '0';
        if (match_round_timed_out != 0)
            screen_draw_text_centred(24, menu_round_timeout_line);
        else
            screen_draw_text_centred(24, menu_round_line);
        menu_draw_round_time(48);
        menu_draw_winning_teams(mask, 84);
        screen_add_label_at(160, 144, menu_text_continue_match);
    }
}

/* 0x125572: opens that screen with its tune; after the last mission, goes to
 * the end of the challenge mode instead. The two calls of 0x110096 share the
 * tail of 0x124808 at 0x124883. */
void menu_round_result_open(int mask)
{
    int level;

    if (challenge_mode != 0 && match_team_tallies[0].rounds_won != 0 && challenge_mission + 1 == 25) {
        menu_challenge_complete_open();
    } else {
        menu_pointer_x = 160;
        menu_pointer_y = 150;
        menu_round_result_draw(mask);
        menu_screen = 21;
        menu_slide_rows = 168;
        menu_slide_pos = -168;
        menu_screen_shown = 1;
        menu_screen_opened_tick = game.tick_count;
        input_tick_save();
        level = saved_settings.music_volume * 255 / 10;
        if (challenge_mode == 0 || match_team_tallies[0].rounds_won != 0)
            cd_change_track(menu_track_numbers[13], level);
        else
            cd_change_track(menu_track_numbers[15], level);
        input_tick_restore();
    }
}

/* 0x125636: one tick of it: line 1 goes on, in the challenge mode to the next
 * mission, the end or the rankings. */
void menu_round_result_tick(void)
{
    if (input_mouse_left != 0) {
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 1) {
            if (challenge_mode != 0) {
                if (match_team_tallies[0].rounds_won != 0) {
                    challenge_mission++;
                    menu_screen_shown = 0;
                    if (challenge_mission != 25)
                        menu_screen = 43;
                    else
                        menu_screen = 45;
                } else {
                    menu_screen_shown = 0;
                    menu_screen = 44;
                }
            } else {
                demo_running = 0;
                menu_screen_shown = 0;
                menu_screen = -2;
                pal_fade_out();
            }
        }
    }
}

/* 0x1256e5: draws the result of a match. */
void menu_match_result_draw(int mask)
{
    menu_draw_background();
    menu_last_label = 0;
    if (match_round_timed_out != 0 && match_leader_count > 1)
        screen_draw_text_centred(0, menu_text_result_after_time_out);
    else
        screen_draw_text_centred(0, menu_text_match_result);
    menu_draw_match_time(36);
    menu_draw_winning_teams(mask, 72);
    screen_add_label_at(160, 144, menu_text_match_statistics);
    input_tick_save();
    cd_change_track(menu_track_numbers[14], saved_settings.music_volume * 255 / 10);
    input_tick_restore();
}

/* 0x12577d: opens that screen. */
void menu_match_result_open(int mask)
{
    menu_pointer_x = 160;
    menu_pointer_y = 150;
    menu_match_result_draw(mask);
    menu_screen = 22;
    menu_slide_rows = 168;
    menu_slide_pos = -168;
    menu_screen_shown = 1;
    menu_screen_opened_tick = game.tick_count;
}

/* 0x1257b7: one tick of it: line 1 goes on to screen 23. */
void menu_match_result_tick(void)
{
    if (input_mouse_left != 0) {
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 1) {
            menu_screen_shown = 0;
            menu_screen = 23;
        }
    }
}

/* 0x125821: finds the worms of the match's four awards and draws each that
 * has one: its name and a number. A tie goes to the later worm. Unless a
 * switch of the table's screen or demo_running is set, the match's counts are
 * added to the teams' records. A fifth value is looked for and never used.
 * It ends in a jump to the epilogue at 0x12118d. */
void menu_match_awards_draw(void)
{
    int last;
    text7_t kills;
    char name[17];
    int violent_worm, shot_value, best_worm, k, violent_value, shot_worm, value,
        useless_worm, c, n, unused_value, best_value, count, useless_value, i;

    best_value = 0;
    shot_value = 0;
    violent_value = 0;
    useless_value = 0x7fffffff;
    kills = menu_kills_template;
    best_worm = 0;
    count = match_team_count * 4;
    shot_worm = 0;
    violent_worm = 0;
    useless_worm = 0;
    unused_value = 0;
    for (i = 0; i < count; i++) {
        if (match_worm_stats[i].status != 0 && match_worm_stats[i].turns != 0) {
            value = ((match_worm_stats[i].damage_dealt - match_worm_stats[i].damage_taken) << 16)
                    + match_worm_stats[i].damage_dealt;
            if (value >= best_value) {
                best_worm = i;
                best_value = value;
            }
            value = (1 - game.worms[i].surrendered)
                    | match_worm_stats[i].damage_dealt << 8;
            if (value <= useless_value) {
                useless_worm = i;
                useless_value = value;
            }
            value = (match_worm_stats[i].most_kills_in_turn << 16) + match_worm_stats[i].damage_dealt;
            if (value >= shot_value) {
                shot_worm = i;
                shot_value = value;
            }
            value = (match_worm_stats[i].kills << 16) + match_worm_stats[i].damage_dealt;
            if (value >= violent_value) {
                violent_worm = i;
                violent_value = value;
            }
            value = match_worm_stats[i].times_hurt << 16;
            value += 0xffff - match_worm_stats[i].damage_dealt;
            if (value >= unused_value)
                unused_value = value;
            if (saved_settings.friendly == 0 && demo_running == 0) {
                saved_settings.teams[match_side_teams[i / 4]].deaths[i % 4 + 1] +=
                    match_worm_stats[i].deaths;
                saved_settings.teams[match_side_teams[i / 4]].kills[i % 4 + 1] +=
                    match_worm_stats[i].kills;
                saved_settings.teams[match_side_teams[i / 4]].matches[i % 4 + 1]++;
            }
        }
    }

    n = 0;
    k = 0;
    for (; k < 4; k++) {
        for (last = 0, i = 0; i < 16; i++) {
            switch (k) {
            case 0:
                c = worm_names[best_worm * 16 + i];
                if (best_value == 0)
                    c = '-';
                break;
            case 1:
                c = worm_names[shot_worm * 16 + i];
                if (shot_value == 0)
                    c = '-';
                break;
            case 2:
                c = worm_names[violent_worm * 16 + i];
                if (violent_value == 0)
                    c = '-';
                break;
            case 3:
                c = worm_names[useless_worm * 16 + i];
                if (useless_value == 0x7fffffff)
                    c = '-';
                break;
            }
            if (c != ' ')
                last = i;
            name[i] = c;
        }
        name[last + 1] = 0;
        last = 0;
        switch (k) {
        case 0:
            if (best_value != 0) {
                menu_format_number(kills.text + 1, match_worm_stats[best_worm].kills, 2);
                last = 1;
            }
            break;
        case 1:
            if (shot_value != 0) {
                menu_format_number(kills.text + 1, match_worm_stats[shot_worm].most_kills_in_turn, 2);
                last = 1;
            }
            break;
        case 2:
            if (violent_value != 0) {
                menu_format_number(kills.text + 1, match_worm_stats[violent_worm].kills,
                           2);
                last = 1;
            }
            break;
        case 3:
            if (useless_value != 0x7fffffff) {
                menu_format_number(kills.text + 1, match_worm_stats[useless_worm].kills,
                           2);
                last = 1;
            }
            break;
        }
        if (last != 0) {
            switch (k) {
            case 0:
                screen_draw_text_centred(24 + n * 24 + n * 6, menu_text_worm_of_match);
                break;
            case 1:
                screen_draw_text_centred(24 + n * 24 + n * 6, menu_text_best_shot);
                break;
            case 2:
                screen_draw_text_centred(24 + n * 24 + n * 6, menu_text_most_violent);
                break;
            case 3:
                screen_draw_text_centred(24 + n * 24 + n * 6, menu_text_most_useless);
                break;
            }
            screen_draw_text_at(90, 36 + n * 24 + n * 6, name);
            screen_draw_text_at(260, 36 + n * 24 + n * 6, kills.text);
            n++;
        }
    }
}

/* 0x125c57: draws the screen of the statistics; the two choices are left out
 * while it is saving or about to close. */
void menu_match_stats_draw(void)
{
    menu_draw_background();
    menu_last_label = 0;
    screen_draw_text_centred(0, menu_text_match_statistics);
    menu_match_awards_draw();
    if (menu_stats_close_wait == 0 && menu_stats_save_wait == 0) {
        screen_add_label_at(266, 144, menu_text_exit);
        screen_add_label_at(114, 144, menu_text_save_status);
    }
}

/* 0x125cb4: opens that screen with its tune. */
void menu_match_stats_open(void)
{
    menu_pointer_x = 120;
    menu_pointer_y = 150;
    menu_stats_save_wait = 0;
    menu_stats_close_wait = 0;
    menu_match_stats_draw();
    menu_screen = 23;
    menu_slide_rows = 168;
    menu_slide_pos = -168;
    menu_screen_shown = 1;
    menu_screen_opened_tick = game.tick_count;
    input_tick_save();
    cd_change_track(menu_track_numbers[12], saved_settings.music_volume * 255 / 10);
    input_tick_restore();
}

/* 0x125d4e: one tick of it: line 1 leaves, line 2 saves the status after 4
 * ticks, with the screen left 100 or so ticks later. */
void menu_match_stats_tick(void)
{
    if (menu_stats_save_wait != 0) {
        menu_stats_save_wait--;
        if (menu_stats_save_wait == 0) {
            menu_screen_shown = 0;
            menu_screen = 1;
        } else if (menu_stats_save_wait > 96) {
            menu_match_stats_draw();
        }
    } else if (menu_stats_close_wait != 0) {
        menu_stats_close_wait--;
        if (menu_stats_close_wait == 0) {
            file_save_status();
            menu_screen_shown = 0;
            menu_screen = 1;
        } else {
            menu_match_stats_draw();
            screen_draw_text_centred(144, menu_text_saving_status);
        }
    } else if (input_mouse_left != 0) {
        if (menu_stats_exit_off == 0 && screen_label_at_point(menu_pointer_x, menu_pointer_y) == 1) {
            menu_screen_shown = 0;
            menu_screen = 1;
        }
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 2)
            menu_stats_close_wait = 4;
    }
}

/* 0x125e33: deciphers line n of the credits, up to 32 characters. */
void menu_credits_decipher_line(int n)
{
    int i;

    for (i = 0; i < 32 && menu_staff_lines[n][i] != 0; i++)
        menu_staff_lines[n][i] += n + 1;
}

/* 0x125e5f: prints every line of the credits deciphered and exits; nothing
 * found calls it. */
void menu_credits_print_and_exit(void)
{
    int i;

    gfx_set_bios_mode(3);
    input_remove_keyboard();
    input_remove_timer();
    snd_shutdown();
    for (i = 0; i < 11; i++) {
        menu_credits_decipher_line(i);
        printf(menu_exit_line_fmt, menu_staff_lines[i]);
    }
    exit(1);
}

/* 0x125eb1: enciphers line n; nothing found calls it. */
void menu_credits_encipher_line(int n)
{
    int i;

    for (i = 0; i < 32 && menu_staff_lines[n][i] != 0; i++)
        menu_staff_lines[n][i] -= n + 1;
}

/* 0x125edd: draws the credits. 0x125370 and 0x125fa7 jump to its last call
 * and epilogue. */
void menu_credits_draw(void)
{
    int i, y;

    menu_draw_background();
    screen_draw_text_at(160, 0, menu_text_game_credits);
    menu_last_label = 0;
    for (i = 0, y = 18; i < 11; i++, y += 12)
        screen_draw_text_centred(y, menu_staff_lines[i]);
    screen_add_label_at(160, 150, menu_text_next);
}

/* 0x125f35: opens the screen of the credits. It ends in 0x122366's code at
 * 0x12239b. */
void menu_credits_open(void)
{
    menu_pointer_x = 160;
    menu_pointer_y = 156;
    menu_credits_draw();
    menu_screen = 11;
    menu_slide_rows = 168;
    menu_slide_pos = -168;
    menu_screen_shown = 1;
    menu_screen_opened_tick = game.tick_count;
}

/* 0x125f6f: one tick of it: line 1 goes on to screen 46. */
void menu_credits_tick(void)
{
    if (input_mouse_left != 0) {
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 1) {
            menu_screen_shown = 0;
            menu_screen = 46;
        }
    }
}

/* 0x125fa7: draws the artists of the custom levels. It ends in a jump into
 * 0x125edd, to its last call. */
void menu_artists_draw(void)
{
    int i, y;

    menu_draw_background();
    screen_draw_text_at(160, 0, menu_text_custom_artists);
    menu_last_label = 0;
    for (i = 0, y = 18; i < 11; i++, y += 12)
        screen_draw_text_centred(y, menu_artist_lines[i]);
    screen_add_label_at(160, 150, menu_text_exit);
}

/* 0x125ff1: opens the screen of the custom levels' artists. It ends in
 * 0x122366's code at 0x12239b. */
void menu_artists_open(void)
{
    menu_pointer_x = 160;
    menu_pointer_y = 156;
    menu_artists_draw();
    menu_screen = 46;
    menu_slide_rows = 168;
    menu_slide_pos = -168;
    menu_screen_shown = 1;
    menu_screen_opened_tick = game.tick_count;
}

/* 0x12602b: one tick of it: line 1 leaves for screen 1. */
void menu_artists_tick(void)
{
    int line;

    if (input_mouse_left != 0) {
        line = screen_label_at_point(menu_pointer_x, menu_pointer_y);
        if (line == 1) {
            menu_screen = line;
            menu_screen_shown = 0;
        }
    }
}

/* 0x12605b: starts typing into line 1 to 5 of the screen of a team's names, the
 * cursor after what is there: the first name takes 8 characters, the others
 * 16. Any other number stops typing. A blank name is read one character before
 * its start. */
void menu_team_edit_begin_typing(int line)
{
    menu_typing_line = line;
    menu_name_max_length = 16;
    if (line >= 1 && line <= 5) {
        menu_name_text = menu_team_name_lines[line - 1] + 13;
        if (line == 1)
            menu_name_max_length = 8;
        menu_pointer_frozen = 1;
    } else {
        menu_typing_line = 0;
        menu_pointer_frozen = 0;
    }
    if (menu_typing_line != 0) {
        menu_cursor = menu_name_max_length - 1;
        while (menu_name_text[menu_cursor] == ' ' && menu_cursor >= 0)
            menu_cursor--;
        menu_cursor++;
        menu_name_text[menu_cursor] = '_';
        screen_label_highlight(menu_typing_line, 1);
        screen_redraw_label(menu_typing_line);
        menu_name_text[menu_cursor] = ' ';
    } else {
        menu_pointer_frozen = 0;
    }
}

/* 0x126141: if the team's name is blank while it is being typed, stops typing,
 * leaves for screen 15 and returns 1; else returns 0. No caller was found. */
int menu_team_edit_reject_blank_name(void)
{
    int line;

    line = menu_typing_line - 1;
    if (line == 0 && menu_name_is_blank(menu_team_name_lines[line] + 13, 8)) {
        menu_typing_line = 0;
        menu_screen_shown = 0;
        menu_screen = 15;
        return 1;
    }
    return 0;
}

/* 0x126189: if a line is being typed into, takes the names back and stops. */
void menu_team_edit_end_typing(void)
{
    if (menu_typing_line != 0) {
        menu_team_names_from_lines();
        screen_label_highlight(menu_typing_line, 0);
        screen_redraw_label(menu_typing_line);
        menu_typing_line = 0;
    }
}

/* 0x1261ba: stops typing unless the name typed is taken: then shows the line
 * that says so and returns 0; else returns 1. */
int menu_team_edit_try_end_typing(void)
{
    if (menu_typing_line != 0) {
        if (menu_name_taken(menu_name_text, menu_edited_team, menu_typing_line - 1)) {
            menu_show_name_exists();
            return 0;
        }
        menu_hide_name_exists();
        menu_team_edit_end_typing();
    }
    return 1;
}

/* 0x1261f9: goes on to type into the next line, unless the name typed is
 * taken. */
void menu_team_edit_next_line(void)
{
    if (menu_typing_line != 0) {
        if (menu_name_taken(menu_name_text, menu_edited_team, menu_typing_line - 1)) {
            menu_show_name_exists();
        } else {
            menu_team_names_from_lines();
            screen_label_highlight(menu_typing_line, 0);
            screen_redraw_label(menu_typing_line);
            menu_team_edit_begin_typing(++menu_typing_line);
        }
    }
}

/* 0x126256: one tick of typing: takes a key. A character from ' ' to 'Z' is
 * added; 8 takes the last one away, with a shift key held all of them; 10 goes
 * on to the next line. Then draws the line with the cursor, if it changed. */
void menu_team_edit_type_key(void)
{
    uint8_t c;
    int at;

    if (menu_typing_line == 0)
        return;
    if (!(menu_key_wait == 0)) {
        menu_key_wait--;
        return;
    }
    c = input_get_key();
    if (c != 0) {
        if (c >= ' ' && c <= 'Z' && menu_cursor < menu_name_max_length) {
            menu_name_text[menu_cursor] = c;
            menu_cursor++;
            menu_name_changed = 1;
            menu_hide_name_exists();
        }
        if (c == 8 && menu_cursor != 0) {
            menu_name_text[--menu_cursor] = ' ';
            if (input_keys[0x2a] != 0 || input_keys[0x36] != 0) {
                while (menu_cursor != 0)
                    menu_name_text[--menu_cursor] = ' ';
            }
            menu_name_changed = 1;
            menu_hide_name_exists();
        }
        if (c == 10) {
            menu_pointer_frozen = 1;
            menu_team_edit_next_line();
            menu_name_changed = 1;
        }
    }
    if (menu_typing_line != 0 && menu_name_changed != 0) {
        at = menu_cursor;
        menu_name_text[at] = '_';
        screen_redraw_label(menu_typing_line);
        menu_name_text[at] = ' ';
    }
}

/* 0x12639c: while menu_overlay_open is set and a line is being typed into, clears the
 * keys of scan codes 0x21 and 0x32 (F and M). No caller was found. */
void menu_team_edit_clear_f_m_keys(void)
{
    if (menu_overlay_open != 0 && menu_typing_line != 0) {
        input_keys[0x21] = 0;
        input_keys[0x32] = 0;
    }
}

/* 0x1263bd: draws the flag of team menu_edited_team on the view, at (268, 94). The
 * number of the flag is in the team's record in saved_settings.team_flags. */
void menu_team_edit_draw_flag(void)
{
    int x, y;
    const uint8_t *src;
    uint8_t *dst;

    src = menu_flag_pictures + saved_settings.team_flags[menu_edited_team].flag * 16;
    dst = menu_text_view + 94 * 320 + 268;
    for (y = 0; y < 14; y++) {
        for (x = 0; x < 13; x++)
            dst[x] = src[x];
        src += 320;
        dst += 320;
    }
}

/* 0x126423: one tick of the screen of a team's names: takes a key, and with a
 * button held, once in 36 ticks: lines 1 to 5 start typing into that line;
 * line 6 steps a value of 0 to 3, 7 and 8 go to the team before and after, 10
 * steps a number of 75 to 500 by 25, 11 blanks the team, 12 steps the flag and
 * 13 the name of a picture. Line 9 leaves, whether or not the 36 ticks have
 * passed; before they have, the original tests a line number that has not been
 * set. Its jumps go to the epilogue at 0x12118d, in 0x121069. */
void menu_team_edit_tick(void)
{
    int elapsed, step, line, i;
    const char *name;

    elapsed = game.tick_count - menu_repeat_tick;
    menu_team_edit_type_key();
    if (input_mouse_left != 0 || input_mouse_right != 0) {
        if (input_mouse_left != 0)
            step = 1;
        else
            step = -1;
        if (elapsed > 35) {
            line = screen_label_at_point(menu_pointer_x, menu_pointer_y);
            if (line < 6 && line != menu_typing_line) {
                if (menu_team_edit_try_end_typing()) {
                    input_flush_keys();
                    menu_team_edit_begin_typing(line);
                    if (menu_typing_line != 0)
                        menu_pointer_frozen = 1;
                }
            }
            if (line == 6) {
                saved_settings.team_controls[menu_edited_team] += step;
                if (saved_settings.team_controls[menu_edited_team] > 3)
                    saved_settings.team_controls[menu_edited_team] = 0;
                if (saved_settings.team_controls[menu_edited_team] < 0)
                    saved_settings.team_controls[menu_edited_team] = 3;
                screen_set_label(6, -1, -1, menu_control_names[saved_settings.team_controls[menu_edited_team]]);
                screen_redraw_label(6);
                menu_repeat_tick = game.tick_count;
            }
            if (line == 7) {
                if (menu_team_edit_try_end_typing()) {
                    menu_edited_team = (menu_edited_team - 1) & 15;
                    menu_draw_team_edit();
                    screen_redraw_label(line);
                    menu_repeat_tick = game.tick_count;
                }
            }
            if (line == 8) {
                if (menu_team_edit_try_end_typing()) {
                    menu_edited_team = (menu_edited_team + 1) & 15;
                    menu_draw_team_edit();
                    screen_redraw_label(line);
                    menu_repeat_tick = game.tick_count;
                }
            }
            if (line == 10) {
                saved_settings.team_energies[menu_edited_team] += step * 25;
                if (saved_settings.team_energies[menu_edited_team] > 500)
                    saved_settings.team_energies[menu_edited_team] = 75;
                if (saved_settings.team_energies[menu_edited_team] < 75)
                    saved_settings.team_energies[menu_edited_team] = 500;
                menu_format_number(menu_energy_line + 7, saved_settings.team_energies[menu_edited_team], 3);
                screen_redraw_label(10);
                menu_repeat_tick = game.tick_count;
            }
            if (line == 11) {
                menu_clear_team();
                menu_draw_team_edit();
                screen_redraw_label(line);
                menu_repeat_tick = game.tick_count;
            }
            if (line == 12) {
                saved_settings.team_flags[menu_edited_team].flag += step;
                if (saved_settings.team_flags[menu_edited_team].flag < 0)
                    saved_settings.team_flags[menu_edited_team].flag = 7;
                saved_settings.team_flags[menu_edited_team].flag %= 8;
                menu_team_edit_draw_flag();
                menu_repeat_tick = game.tick_count;
            }
            if (line == 13) {
                if (file_list_pos == -1)
                    file_list_matching(menu_custom_sfx_glob);
                file_list_pos += step;
                if (file_list_pos < 0)
                    file_list_pos = file_list_count - 1;
                file_list_pos = file_list_pos % file_list_count;
                name = landscape_names[file_list_pos];
                menu_right_align_name(name, menu_sample_set_line + 16);
                for (i = 0; i < 8; i++)
                    saved_settings.team_flags[menu_edited_team].name[i] = name[i];
                screen_redraw_label(13);
                menu_repeat_tick = game.tick_count;
            }
        }
        if (line == 9) {
            if (menu_team_edit_try_end_typing()) {
                menu_screen_shown = 0;
                menu_screen = 1;
            }
        }
    } else {
        menu_repeat_tick = 0;
    }
}

/* 0x126783: one tick of the main menu. Lines 1 and 7, which need 0x120d4b's
 * answer, go to screen 10, 7 to the challenge mode from its first mission; 7
 * and 8 are not looked at while net_game is set. */
void menu_main_tick(void)
{
    if (input_mouse_left != 0) {
        if (menu_enough_teams() && screen_label_at_point(menu_pointer_x, menu_pointer_y) == 1) {
            menu_screen_shown = 0;
            menu_screen = 10;
            challenge_mode = 0;
        }
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 2) {
            menu_screen_shown = 0;
            menu_screen = 3;
        }
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 3) {
            menu_screen_shown = 0;
            menu_screen = 2;
        }
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 4) {
            menu_screen_shown = 0;
            menu_screen = 4;
        }
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 5) {
            menu_screen_shown = 0;
            menu_screen = 11;
        }
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 6) {
            menu_screen_shown = 0;
            menu_screen = 16;
        }
        if (net_game == 0 && menu_enough_teams()) {
            if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 7) {
                menu_screen_shown = 0;
                menu_screen = 10;
                challenge_mode = 1;
                challenge_mission = 0;
            }
            if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 8) {
                menu_screen_shown = 0;
                menu_screen = 44;
            }
        }
    }
}

/* 0x126905: one tick of a screen with two lines: line 1 starts a fade
 * (0x12051a), line 2 leaves for screen 1. */
void menu_exit_dos_tick(void)
{
    if (input_mouse_left != 0) {
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 1)
            pal_fade_out_all();
        if (screen_label_at_point(menu_pointer_x, menu_pointer_y) == 2) {
            menu_screen_shown = 0;
            menu_screen = 1;
        }
    }
}

/* 0x126a11: one tick of the front end, unless pal_fade_out_started is set: highlights the
 * line pointed at, except where screens 3 and 10 leave the highlight as it is,
 * and calls the current screen's tick. */
void menu_screen_tick(void)
{
    int line;

    if (pal_fade_out_started != 0)
        return;
    line = screen_label_at_point(menu_pointer_x, menu_pointer_y);
    if (!((menu_screen == 10 && line <= 8 && line != 0)
          || (menu_screen == 3 && line <= 5 && line != 0)
          || (menu_screen == 10 && line == 10 && menu_teams_chosen <= 1
              && (challenge_mode == 0 || menu_teams_chosen < 1))))
        screen_move_highlight(line);
    switch (menu_screen) {
    case 1:
        menu_main_tick();
        break;
    case 2:
        menu_exit_dos_tick();
        break;
    case 3:
        menu_team_edit_tick();
        break;
    case 4:
        menu_worm_options_tick();
        break;
    case 5:
        menu_game_options_tick();
        break;
    case 6:
        menu_tick_weapon_options();
        break;
    case 7:
        menu_tick_audio_options();
        break;
    case 8:
        menu_tick_clear_league();
        break;
    case 9:
        menu_tick_video_options();
        break;
    case 10:
        menu_tick_team_select();
        break;
    case 11:
        menu_credits_tick();
        break;
    case 12:
        menu_tick_load_save();
        break;
    case 14:
        menu_tick_status_confirm();
        break;
    case 15:
        menu_tick_clear_team();
        break;
    case 16:
        menu_tick_worm_rankings();
        break;
    case 20:
        menu_round_drawn_tick();
        break;
    case 21:
        menu_round_result_tick();
        break;
    case 22:
        menu_match_result_tick();
        break;
    case 23:
        menu_match_stats_tick();
        break;
    case 30:
        menu_quit_options_tick();
        break;
    case 40:
        menu_tick_custom_files();
        break;
    case 41:
        menu_game_options2_tick();
        break;
    case 42:
        menu_game_options3_tick();
        break;
    case 43:
        menu_challenge_mission_tick();
        break;
    case 44:
        menu_challenge_rankings_tick();
        break;
    case 45:
        menu_challenge_complete_tick();
        break;
    case 46:
        menu_artists_tick();
        break;
    }
}

/* 0x126bac: opens the screen menu_screen, if it is one that is opened so. Each
 * number is looked at in turn, also after a screen has been opened. */
void menu_screen_open(void)
{
    if (menu_screen == 1)
        menu_open_main();
    if (menu_screen == 2)
        menu_open_exit_to_dos();
    if (menu_screen == 3)
        menu_open_team_edit();
    if (menu_screen == 4)
        menu_worm_options_open();
    if (menu_screen == 5)
        menu_open_game_options();
    if (menu_screen == 6)
        menu_open_weapon_options();
    if (menu_screen == 7)
        menu_open_audio_options();
    if (menu_screen == 8)
        menu_open_clear_league();
    if (menu_screen == 9)
        menu_open_video_options();
    if (menu_screen == 10)
        menu_open_team_select();
    if (menu_screen == 11)
        menu_credits_open();
    if (menu_screen == 12)
        menu_open_load_save();
    if (menu_screen == 14)
        menu_open_status_confirm();
    if (menu_screen == 15)
        menu_open_clear_team();
    if (menu_screen == 16)
        menu_open_worm_rankings();
    if (menu_screen == 23)
        menu_match_stats_open();
    if (menu_screen == 40)
        menu_open_custom_files();
    if (menu_screen == 41)
        menu_game_options2_open();
    if (menu_screen == 42)
        menu_game_options3_open();
    if (menu_screen == 43)
        menu_challenge_mission_open();
    if (menu_screen == 44)
        menu_challenge_rankings_open();
    if (menu_screen == 45)
        menu_challenge_complete_open();
    if (menu_screen == 46)
        menu_artists_open();
}

/* 0x126cee: gives each side's worms the value of match_side_energies as their energy
 * (energy, inferred). */
void match_set_worm_energy(void)
{
    int i, j, value;

    for (i = 0; i < 4; i++) {
        value = match_side_energies[i];
        match_team_energies[i] = value;
        for (j = 0; j < 4; j++) {
            game.worms[i * 4 + j].energy = value;
            worm_draw_energy_label(i * 4 + j);
        }
    }
}

/* 0x126d38: sets up the sides' worms: a worm of a team with a name for it is
 * counted in match_worm_stats, any other worm of such a team has three fields
 * cleared; for sides from match_team_count on, only x of both is cleared. */
void match_setup_sides(void)
{
    int i, j;

    match_cheat_worm_weapons();
    match_set_worm_energy();
    for (i = 0; i < 4; i++) {
        if (i >= match_team_count) {
            for (j = 0; j < 4; j++) {
                game.worms[i * 4 + j].x = 0;
                match_worm_stats[i * 4 + j].status = 0;
            }
        } else {
            for (j = 0; j < 4; j++) {
                if (saved_settings.teams[match_side_teams[i]].named[j + 1] != 0) {
                    match_worm_stats[i * 4 + j].status = 1;
                    match_worm_stats[i * 4 + j].last_energy =
                        game.worms[i * 4 + j].energy;
                } else {
                    game.worms[i * 4 + j].x = 0;
                    game.worms[i * 4 + j].speed_x = 0;
                    game.worms[i * 4 + j].speed_y = 0;
                    match_worm_stats[i * 4 + j].status = 0;
                }
            }
        }
    }
}

/* 0x126def: sets up a round: in the challenge mode the mission, then one of
 * 0x1137fb and 0x113896, the sides, the round's values and time, and as many
 * draws from 0x135992 as a first draw of 5 to 10, drawn anew at each test,
 * says; and counts the round. */
void match_round_start(void)
{
    int i;

    if (challenge_mode != 0) {
        challenge_setup_mission(challenge_mission);
        match_rounds_won[0] = 0;
        match_rounds_won[1] = 0;
        match_team_tallies[0].rounds_won = 0;
        match_team_tallies[1].rounds_won = 0;
    }
    landscape_reuse_state = 1;
    game.turns_played = 0;
    if (match_redo_round_flag != 0) {
        match_redo_round_flag = 0;
        if (saved_settings.stockpiling == 0)
            weapon_stock_fill();
    } else if (saved_settings.stockpiling != 0) {
        weapon_stock_add();
    } else {
        weapon_stock_fill();
    }
    match_copy_team_sides();
    match_round_result = 0;
    match_sudden_death = 0;
    game.turn_ticks = saved_settings.turn_seconds * 50;
    for (i = 0; i < ai_rng_range(5, 10); i++)
        landscape_seed += ai_rng_range(0, 0x7fff);
    game.round_running = 1;
    ai_worm = -1;
    match_round_setup_pending = 1;
    turn_counted_worm = -1;
    turn_next_tick = 0;
    turn_direct_hits = 0;
    match_round_time_reset();
    match_round_timed_out = 0;
    match_rounds_played++;
}

/* 0x126f12: starts what is counted per worm: all 16 count. */
void match_stats_reset(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        match_worm_stats[i].status = 1;
        match_worm_stats[i].kills = 0;
        match_worm_stats[i].most_kills_in_turn = 0;
        match_worm_stats[i].damage_dealt = 0;
        match_worm_stats[i].damage_taken = 0;
        match_worm_stats[i].times_hurt = 0;
        match_worm_stats[i].enemies_hurt = 0;
        match_worm_stats[i].deaths_unread = 0;
        match_worm_stats[i].direct_hit_turns = 0;
        match_worm_stats[i].deaths = 0;
        match_worm_stats[i].turns = 0;
    }
}

/* 0x126f6c: counts what the turn of `worm` did: for every worm still counted
 * whose energy changed, what it lost, and for `worm` what it took from other
 * sides' worms and how many of them it finished off, the most in one turn too.
 * Then adds the turn's time and counts the turn. */
void match_stats_count_turn(int worm)
{
    int kills, team, i;

    kills = match_worm_stats[worm].kills;
    team = worm / 4;
    for (i = 0; i < match_team_count * 4; i++) {
        if (match_worm_stats[i].status == 1
            && match_worm_stats[i].last_energy != game.worms[i].energy) {
            if (i / 4 != team) {
                match_worm_stats[worm].enemies_hurt++;
                match_worm_stats[worm].damage_dealt +=
                    match_worm_stats[i].last_energy - game.worms[i].energy;
            }
            match_worm_stats[i].damage_taken +=
                match_worm_stats[i].last_energy - game.worms[i].energy;
            match_worm_stats[i].times_hurt++;
            if (game.worms[i].energy == 0) {
                match_worm_stats[i].status = 2;
                match_worm_stats[i].deaths++;
                if (i / 4 != team)
                    match_worm_stats[worm].kills++;
                match_worm_stats[i].deaths_unread++;
            }
            match_worm_stats[i].last_energy = game.worms[i].energy;
        }
    }
    kills = match_worm_stats[worm].kills - kills;
    if (kills > match_worm_stats[worm].most_kills_in_turn)
        match_worm_stats[worm].most_kills_in_turn = kills;
    match_worm_stats[worm].direct_hit_turns += turn_direct_hits;
    match_worm_stats[worm].turns++;
}

/* 0x1270df: starts a match: the sides, drawn for a demonstration, else the
 * teams chosen (the bits of menu_teams_chosen_mask), and its first round. */
void match_start(void)
{
    int i, n;

    weapon_stock_keep_infinite();
    landscape_force_new = 1;
    match_rounds_played = 0;
    if (demo_running != 0)
        menu_teams_chosen = random_range(2, 4);
    if (challenge_mode != 0) {
        menu_teams_chosen = 2;
        menu_teams_chosen_mask |= 0x80000;
    }
    match_team_count = menu_teams_chosen;
    match_team_tallies[3].rounds_won = 0;
    match_team_tallies[2].rounds_won = 0;
    match_team_tallies[1].rounds_won = 0;
    match_team_tallies[0].rounds_won = 0;
    match_stats_reset();
    for (i = 0; i < 4; i++) {
        match_rounds_won[i] = 0;
        match_worms_killed[i] = 0;
        match_worms_lost[i] = 0;
        match_side_teams[i] = -1;
    }
    if (demo_running != 0) {
        n = random_range(0, 3);
        for (i = 0; i < match_team_count; i++) {
            match_side_teams[i] = n + 16;
            n = (n + 1) & 3;
        }
    } else {
        for (i = 0, n = 0; i < match_team_count; i++, n++) {
            while ((menu_teams_chosen_mask & (1 << n)) == 0)
                n++;
            match_side_teams[i] = n;
        }
    }
    match_clock_start();
    match_round_start();
    cd_film_due = 1;
}

/* 0x12721c: unless replay_state is 2 or 3: after menu_demo_delay seconds on a screen
 * of the front end with nothing pressed, starts a demonstration between 2 to
 * saved_settings.team_limit teams. */
void menu_demo_idle_tick(void)
{
    int past, i, delay;

    past = menu_screen > 1;
    if (replay_state == 2 || replay_state == 3)
        return;
    delay = menu_demo_delay;
    if (game.round_running != 0 || past || menu_screen >= 20)
        menu_idle_since = game.tick_count;
    if (menu_overlay_open == 0 || menu_input_seen != 0 || menu_name_changed != 0 || menu_typing_line != 0)
        menu_idle_since = game.tick_count;
    if (delay * 50 + menu_idle_since < (int32_t)game.tick_count
        && menu_screen > 0) {
        demo_running = 1;
        menu_teams_chosen = ai_rng_range(2, saved_settings.team_limit);
        menu_teams_chosen_mask = 0;
        for (i = 0; i < menu_teams_chosen; i++)
            menu_teams_chosen_mask |= 1 << i;
        menu_screen_shown = 0;
        menu_screen = -1;
        pal_fade_out();
    }
}

/* 0x127338: once a turn is over (another worm is the current one, or the
 * round's tick has stopped), counts what each side lost in it, and calls
 * 0x126f6c for the worm whose turn it was. Returns that worm's successor, -1
 * before the first turn, or -2 once the round is over. */
int turn_track_change(void)
{
    counts4_t alive = match_zero_counts;
    int i, lost;

    if (turn_counted_worm == -2)
        return turn_counted_worm;
    if (game.full_damage_hit != 0)
        turn_direct_hits = 1;
    if ((game.current_worm != turn_counted_worm
         && (int32_t)game.tick_count >= turn_next_tick)
        || game.round_running == 0) {
        if (turn_counted_worm == -1) {
            for (i = 0; i < 4;)
                match_worms_alive[i++] = 4;
        } else {
            i = 0;
            while (i < 16) {
                if (game.worms[i].x != 0)
                    alive.n[i / 4]++;
                i++;
            }
            for (i = 0; i < match_team_count; i++) {
                lost = match_worms_alive[i] - alive.n[i];
                if (lost != 0) {
                    match_worms_lost[i] += lost;
                    if (i != turn_counted_worm / 4)
                        match_worms_killed[turn_counted_worm / 4] += lost;
                }
                match_worms_alive[i] = alive.n[i];
            }
            match_stats_count_turn(turn_counted_worm);
        }
        turn_counted_worm = game.current_worm;
        turn_direct_hits = 0;
        turn_next_tick = game.tick_count;
    }
    if (game.round_running == 0) {
        turn_counted_worm = -2;
        turn_direct_hits = 0;
    }
    return turn_counted_worm;
}

/* 0x127483: orders the sides: those with a worm left by their worms' energy
 * (2000 added for each), the rest by what others lost in their turns; with
 * saved_settings.sudden_death set, only whether a worm is left counts. match_leader_count takes the
 * number that share the first place. While 4 less that is more than 0 and not
 * ruled out by saved_settings.sudden_death, returns their bits; else 0. */
int match_find_winners(void)
{
    int order[4];
    int i, team, swapped, top, winners, t;

    i = 0;
    while (i < 4) {
        if (match_side_teams[i] >= 0) {
            if (saved_settings.sudden_death != 0)
                order[i] = i;
            else
                order[i] = ((match_worms_killed[i] << 4) | i) & 0xff;
        } else {
            order[i] = -1;
        }
        i++;
    }
    for (i = 0; i < 16; i++) {
        if (game.worms[i].x != 0
            && game.worms[i].surrendered == 0) {
            team = i / 4;
            if (saved_settings.sudden_death != 0)
                order[team] = team + 0x10000;
            else
                order[team] += (game.worms[i].energy + 2000) << 8;
        }
    }
    swapped = 1;
    while (swapped != 0) {
        swapped = 0;
        for (i = 0; i < 3; i++) {
            if (order[i] < order[i + 1]) {
                t = order[i];
                order[i] = order[i + 1];
                order[i + 1] = t;
                swapped = 1;
            }
        }
    }
    top = order[0] & ~0xf;
    match_leader_count = 0;
    winners = 0;
    if (top != 0) {
        for (i = 0; i < 4; i++) {
            if ((order[i] & ~0xf) == top) {
                winners |= 1 << (order[i] & 0xf);
                match_leader_count++;
            }
        }
    }
    match_sides_behind = match_team_count - match_leader_count;
    if (saved_settings.sudden_death != 0 && match_leader_count > 1)
        match_sides_behind = 0;
    if (match_sides_behind > 0)
        return winners;
    match_sides_behind = 0;
    return 0;
}

/* 0x1275e1: how many of a team's four worms have x clear. No caller was
 * found. */
int match_count_gone_worms(int team)
{
    int i, n;

    n = 0;
    for (i = team * 4; i < team * 4 + 4; i++) {
        if (game.worms[i].x == 0)
            n++;
    }
    return n;
}

/* 0x127616: adds a round to what is counted for the teams that played it, with
 * the sides of the bits of `winners` first: nothing for a demonstration, or
 * with saved_settings.friendly set. */
void match_record_league(int winners)
{
    int i, team;

    if (saved_settings.friendly != 0 || demo_running != 0)
        return;
    for (i = 0; i < 4; i++) {
        team = match_side_teams[i];
        if (team >= 0) {
            if ((winners & (1 << i)) != 0)
                saved_settings.league_records[team].won++;
            else
                saved_settings.league_records[team].lost++;
            saved_settings.league_records[team].played++;
            saved_settings.league_records[team].worms_killed += match_worms_killed[i];
            saved_settings.league_records[team].worms_lost += match_worms_lost[i];
            saved_settings.league_records[team].points = saved_settings.league_records[team].won << 16;
            saved_settings.league_records[team].points +=
                saved_settings.league_records[team].worms_killed - saved_settings.league_records[team].worms_lost;
        }
    }
}

/* 0x1276dd: with saved_settings.round_time_shown set and saved_settings.round_minutes not 35, takes the round's time
 * left as minutes, or from 59 down as seconds, to two digits; and draws the
 * two characters at the top of the view, y lines down or cut off above it.
 * Seconds are drawn for the first half of each second only. */
void view_draw_round_timer(int y)
{
    text3_t time = view_clock_text_init;
    int left, value, seconds, c;
    const uint8_t *glyph;

    left = match_round_seconds_left();
    seconds = 0;
    if (saved_settings.round_time_shown != 0 && saved_settings.round_minutes != 35) {
        value = left;
        if (value < 0)
            value = 0;
        if (value > 99 * 60)
            value = 99 * 60;
        if (value > 59)
            value /= 60;
        else
            seconds = 1;
        menu_format_number(time.text, value, 2);
        if (time.text[0] == ' ')
            time.text[0] = '0';
    }
    if (y > -10) {
        if (seconds == 0 || match_round_time_left % 50 < 25) {
            c = gfx_font_glyph(time.text[0]);
            if (c < 64) {
                glyph = menu_font + c / 32 * (10 * 320) + c % 32 * 10;
                if (y < 0) {
                    glyph += -y * 320;
                    gfx_blit_glyph10(glyph, gfx_screen_buffer + 150, y + 10, 0);
                } else {
                    gfx_blit_glyph10(glyph, gfx_screen_buffer + 150 + y * 320, 10, 0);
                }
            }
            c = gfx_font_glyph(time.text[1]);
            if (c < 64) {
                glyph = menu_font + c / 32 * (10 * 320) + c % 32 * 10;
                if (y < 0) {
                    glyph += -y * 320;
                    gfx_blit_glyph10(glyph, gfx_screen_buffer + 160, y + 10, 0);
                } else {
                    gfx_blit_glyph10(glyph, gfx_screen_buffer + 160 + y * 320, 10, 0);
                }
            }
        }
    }
}

/* 0x12789e: once the round's tick has stopped (round_running clear and nothing
 * left of settle_ticks): finds who has won (0x127483), counts it, keeps what
 * 0x127a8d keeps, and opens the screen of the result: a round's, a match's, or
 * with match_round_time_left at -1 or in a demonstration the main menu. Returns 0. */
int match_check_round_over(void)
{
    int i, winners;

    if (match_round_time_left == -1) {
        match_copy_team_sides();
        game.round_running = 0;
        game.settle_ticks = 0;
    }
    if (match_round_seconds_left() == 0 && game.turn_ended != 0) {
        game.round_running = 0;
        game.settle_ticks = 0;
    }
    game.turn_ended = 0;
    if (game.settle_ticks != 0 || replay_state == 2 || replay_state == 3)
        return 0;
    if (game.round_running != 0)
        return 0;
    match_round_result = 1;
    winners = match_find_winners();
    if (match_leader_count == 0)
        match_sudden_death = 1;
    if (winners != 0) {
        match_round_result = 2;
        i = 0;
        while (i < 4) {
            if ((winners & (1 << i)) != 0) {
                match_rounds_won[i]++;
                if (match_rounds_won[i] >= saved_settings.rounds_to_win || demo_running != 0)
                    match_round_result = 3;
            }
            i++;
        }
        if (match_round_result == 3)
            match_record_league(winners);
        if ((winners & 1) != 0)
            match_team_tallies[0].rounds_won++;
        if ((winners & 2) != 0)
            match_team_tallies[1].rounds_won++;
        if ((winners & 4) != 0)
            match_team_tallies[2].rounds_won++;
        if ((winners & 8) != 0)
            match_team_tallies[3].rounds_won++;
    }
    menu_overlay_open = 1;
    menu_pointer_reset();
    menu_saved_controls_locked = game.controls_locked;
    game.controls_locked = 1;
    game.unlock_wait = 0;
    if (match_round_time_left == -1 || demo_running != 0) {
        if (demo_running != 0)
            menu_demo_delay = 5;
        menu_open_main();
    } else {
        switch (match_round_result) {
        case 1:
            menu_round_drawn_open(winners);
            break;
        case 2:
            menu_round_result_open(winners);
            break;
        case 3:
            menu_match_result_open(winners);
            break;
        }
    }
    pal_fade_to_dim();
    return 0;
}

/* 0x127a63: clears what the front end counts for a screen that is opened. */
void menu_replay_cancel(void)
{
    replay_state = 0;
    replay_recording = 0;
    replay_playing = 0;
    replay_pos = 0;
    replay_worms_out = -16;
}

/* 0x127a8d: the front end's part of a tick of the game: counts the turn, opens
 * the menu of a round for Esc (a key in a demonstration ends it), starts a
 * match or a round that a screen has asked for by its number -1 to -3, ticks
 * the screen shown and the wait for a demonstration. */
void menu_game_tick(void)
{
    int key;

    menu_name_changed = 0;
    turn_track_change();
    saved_settings.action_replay = game_action_replay_on != 0;
    if (demo_running != 0 && (key = input_get_key()) != 0) {
        menu_demo_delay = 30;
        input_keys[1] = 1;
    }
    if (menu_screen == 0 && menu_slide_pos >= 168 && pal_fade_level == 255) {
        if (menu_overlay_open != 0) {
            game.controls_locked = menu_saved_controls_locked;
            menu_overlay_open = 0;
            game.unlock_wait = menu_saved_unlock_wait;
        }
        if (input_keys[1] != 0 && match_preview_ticks == 0 && match_decided == 0
            && replay_state != 3) {
            game.typing_code = 0;
            menu_overlay_open = 1;
            menu_saved_choosing_point = game.choosing_point;
            menu_pointer_reset();
            menu_saved_controls_locked = game.controls_locked;
            game.controls_locked = 1;
            menu_saved_unlock_wait = game.unlock_wait;
            game.unlock_wait = 0;
            if (demo_running != 0)
                menu_open_main();
            else
                menu_quit_options_open();
            pal_fade_to_dim();
        } else {
            match_check_round_over();
        }
    }
    if (menu_screen == -1 && menu_slide_pos >= 168 && pal_fade_level == 0) {
        view_draw_frame();
        match_start();
        menu_overlay_open = 0;
        game.controls_locked = 0;
        game.unlock_wait = 0;
        menu_screen = 0;
    }
    if (menu_screen == -2 && menu_slide_pos >= 168 && pal_fade_level == 0) {
        view_draw_frame();
        match_round_start();
        menu_overlay_open = 0;
        game.controls_locked = 0;
        game.unlock_wait = 0;
        menu_screen = 0;
    }
    if (menu_screen == -3 && menu_slide_pos >= 168 && pal_fade_level == pal_fade_goal) {
        view_draw_frame();
        menu_overlay_open = 0;
        game.controls_locked = 0;
        game.unlock_wait = 0;
        menu_screen = 0;
    }
    if (menu_overlay_open != 0)
        menu_slide_tick();
    menu_check_cheat_codes();
    game_action_replay_on = saved_settings.action_replay != 0;
    menu_demo_idle_tick();
}

/* 0x127cb1: clears the highlights of menu_labels, and copies the 320x168
 * picture at 0x1dcf50 over the view. */
void menu_draw_background(void)
{
    int i;

    screen_clear_highlights();
    menu_highlighted = 0;
    menu_cleared_word = 0;
    menu_typing_line = 0;
    for (i = 0; i < 168 * 320; i += 4)
        *(int32_t *)(menu_text_view + i) = *(const int32_t *)(menu_background + i);
}

/* 0x127ce5: unless menu_pointer_frozen is set, moves the front end's pointer by what
 * the mouse has moved, within 0 to 317 and 0 to 167, and notes whether the
 * mouse moved or a button is held. */
void menu_pointer_move(void)
{
    int x, y;

    if (menu_pointer_frozen != 0)
        return;
    x = input_mouse_x - input_mouse_prev_x;
    y = input_mouse_y - input_mouse_prev_y;
    if (x != 0 || y != 0 || input_mouse_left != 0 || input_mouse_right != 0)
        menu_input_seen = 1;
    else
        menu_input_seen = 0;
    menu_pointer_x += x;
    menu_pointer_y += y;
    if (menu_pointer_x < 0)
        menu_pointer_x = 0;
    if (menu_pointer_y < 0)
        menu_pointer_y = 0;
    if (menu_pointer_y > 167)
        menu_pointer_y = 167;
    if (menu_pointer_x > 317)
        menu_pointer_x = 317;
}


/* Nine lines of the credits, 40 characters and a terminator each. */
extern char menu_credit_lines[9][41];

/* Copies `rows` lines of 320 pixels (inferred from its callers). */
extern void gfx_overlay_rows(const uint8_t *src, uint8_t *dst, int rows);

uint32_t menu_text_checksum(const char *text);

/* 0x127dac: draws the front end's pointer, 16x14 pixels, where it is. */
void menu_pointer_draw(void)
{
    gfx_blit_masked_clipped(gfx_sprite_sheet[545] + 272, gfx_screen_buffer, menu_pointer_x, menu_pointer_y, 16, 14, 320, 320);
}

/* 0x127ddc: a checksum of a string: each character is exclusive-ored in and the
 * sum turned right by a bit. */
uint32_t menu_text_checksum(const char *text)
{
    uint32_t sum;

    sum = 0;
    for (; *text != 0; text++) {
        sum ^= (uint8_t)*text;
        sum = (sum >> 1) | ((sum & 1) << 31);
    }
    return sum;
}

/* 0x127dff: exits with status 1 if the nine lines of the credits are not the
 * ones their checksums were made from. */
void menu_credits_verify(void)
{
    if (menu_text_checksum(menu_credit_lines[0]) + menu_text_checksum(menu_credit_lines[1])
            + menu_text_checksum(menu_credit_lines[2]) + menu_text_checksum(menu_credit_lines[3])
            + menu_text_checksum(menu_credit_lines[4]) + menu_text_checksum(menu_credit_lines[5])
            + menu_text_checksum(menu_credit_lines[6]) + menu_text_checksum(menu_credit_lines[7])
            + menu_text_checksum(menu_credit_lines[8])
        != 0x685d4392) {
        gfx_set_bios_mode(3);
        input_remove_keyboard();
        input_remove_timer();
        snd_shutdown();
        exit(1);
    }
}

/* 0x127e98: clears choosing_point and puts the front end's pointer at
 * (160, 100). */
void menu_pointer_reset(void)
{
    game.choosing_point = 0;
    menu_pointer_x = 160;
    menu_pointer_y = 100;
}

/* 0x127ebd: one tick of the front end: its screen slides in by 5 lines a tick
 * while menu_screen_shown is set, and then is ticked; or slides out, and then the next
 * is opened. */
void menu_slide_tick(void)
{
    menu_replay_cancel();
    menu_screen_opened_tick = game.tick_count;
    if (menu_screen_shown != 0) {
        if (menu_slide_pos < 0) {
            menu_slide_pos += 5;
            if (menu_slide_pos > 0)
                menu_slide_pos = 0;
        }
        if (menu_slide_pos == 0) {
            menu_pointer_move();
            menu_screen_tick();
        }
    } else if (menu_slide_pos < 168) {
        screen_draw_label(menu_highlighted);
        menu_slide_pos += 5;
        if (menu_slide_pos > 168) {
            menu_pointer_on_label = 0;
            menu_slide_pos = 168;
        }
    } else {
        menu_screen_open();
    }
}

/* 0x127f59: while menu_overlay_open is set, copies what of the front end's screen has
 * slid into the view, and draws the pointer once it is all there. */
void menu_slide_blit(void)
{
    int rows;

    if (menu_overlay_open == 0)
        return;
    if (menu_screen_shown != 0) {
        if (menu_slide_pos < 0)
            rows = menu_slide_pos + 168;
        else
            rows = 168;
        if (rows > 0)
            gfx_overlay_rows(menu_text_view + (168 - rows) * 320, gfx_screen_buffer, rows);
        if (menu_slide_pos == 0 && menu_pointer_frozen == 0)
            menu_pointer_draw();
    } else if (menu_slide_pos < 168) {
        rows = 168 - menu_slide_pos;
        if (rows > 0)
            gfx_overlay_rows(menu_text_view, gfx_screen_buffer + menu_slide_pos * 320, rows);
    }
}
