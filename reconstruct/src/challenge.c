/* WRMS.EXE (Worms, Team17, 1995), code object, 0x13fd79-0x1402c9: the saved
 * settings put away and brought back around the challenge mode, the set-up of a
 * mission, and the points and rankings of that mode. An object starts after
 * 0x13f8b9 and by 0x13fda5 (docs/units.md); this file starts at 0x13fd79, as
 * 0x13fcba and 0x13fd6a use the network object's data, which is not shown. */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>

#include "worms.h"

/* 0x13fd79: puts the saved block away. */
void challenge_save_settings(void)
{
    challenge_settings_backup = saved_settings;
}

/* 0x13fd91: brings it back. */
void challenge_restore_settings(void)
{
    saved_settings = challenge_settings_backup;
}

/* 0x13fda5: names 0 to n of a team count; the others are blanked. */
void challenge_set_team_size(int team, int n)
{
    int i, j;

    for (i = 0; i < 5; i++) {
        if (i > n) {
            j = 0;
            while (j < 16) {
                saved_settings.teams[team].name[i][j] = ' ';
                j++;
            }
            saved_settings.teams[team].named[i] = 0;
        } else {
            saved_settings.teams[team].named[i] = 1;
        }
    }
}

/* 0x13fe04 */
void challenge_set_alt_weapons(void)
{
    int i;

    if (saved_settings.weapon_stocks[20] != 0) {
        for (i = 0; i < 16; i++)
            game.worms[i].alt_weapon_3 = 1;
        panel_set_entry3_variant();
    }
    if (saved_settings.weapon_stocks[19] != 0) {
        for (i = 0; i < 16; i++)
            game.worms[i].alt_weapon_9 = 1;
        panel_set_entry9_variant();
    }
    if (saved_settings.weapon_stocks[18] != 0) {
        for (i = 0; i < 16; i++)
            game.worms[i].alt_weapon_5 = 1;
        panel_set_entry5_variant();
    }
}

/* 0x13fe80: the first mission since the settings were brought back puts them
 * away and clears the points. */
void challenge_setup_mission(int mission)
{
    int i, count;

    if (challenge_settings_kept == 0) {
        challenge_save_settings();
        challenge_settings_kept = 1;
        challenge_points = 0;
    }
    challenge_restore_settings();
    menu_clear_league_stats();
    saved_settings.airstrike_delay = challenge_missions[mission].options[0];
    saved_settings.homing_delay = challenge_missions[mission].options[1];
    saved_settings.teleport_delay = challenge_missions[mission].options[2];
    saved_settings.crate_drops = challenge_missions[mission].options[3];
    saved_settings.wind_strength = challenge_missions[mission].options[4];
    saved_settings.worm_select = challenge_missions[mission].options[5];
    saved_settings.fall_damage = challenge_missions[mission].options[6];
    saved_settings.stockpiling = challenge_missions[mission].options[7];
    saved_settings.booby_traps = challenge_missions[mission].options[8];
    saved_settings.dud_mines = challenge_missions[mission].options[9];
    saved_settings.mine_delay = challenge_missions[mission].options[10];
    saved_settings.weapon_stocks[0] = challenge_missions[mission].stocks[0];
    saved_settings.weapon_stocks[4] = challenge_missions[mission].stocks[1];
    saved_settings.weapon_stocks[10] = challenge_missions[mission].stocks[2];
    saved_settings.weapon_stocks[15] = challenge_missions[mission].stocks[3];
    saved_settings.weapon_stocks[1] = challenge_missions[mission].stocks[4];
    saved_settings.weapon_stocks[9] = challenge_missions[mission].stocks[5];
    saved_settings.weapon_stocks[12] = challenge_missions[mission].stocks[6];
    saved_settings.weapon_stocks[19] = challenge_missions[mission].stocks[7];
    saved_settings.weapon_stocks[2] = challenge_missions[mission].stocks[8];
    saved_settings.weapon_stocks[8] = challenge_missions[mission].stocks[9];
    saved_settings.weapon_stocks[13] = challenge_missions[mission].stocks[10];
    saved_settings.girder_restrict = 1;
    saved_settings.level_compat = 0;
    saved_settings.weapon_stocks[16] = challenge_missions[mission].stocks[11];
    saved_settings.same_landscape = 0;
    saved_settings.weapon_stocks[3] = challenge_missions[mission].stocks[12];
    saved_settings.random_placing = 1;
    saved_settings.weapon_stocks[11] = challenge_missions[mission].stocks[13];
    saved_settings.banzai = 0;
    saved_settings.weapon_stocks[14] = challenge_missions[mission].stocks[14];
    saved_settings.weapon_stocks[15] = challenge_missions[mission].stocks[3];
    saved_settings.weapon_stocks[20] = challenge_missions[mission].stocks[16];
    saved_settings.weapon_stocks[18] = challenge_missions[mission].stocks[17];
    saved_settings.max_mines = challenge_missions[mission].stocks[15];
    saved_settings.rounds_to_win = 2;
    saved_settings.weapon_stocks[5] = -1;
    saved_settings.weapon_stocks[6] = -1;
    saved_settings.weapon_stocks[7] = -1;
    saved_settings.weapon_stocks[17] = -1;
    saved_settings.turn_seconds = challenge_missions[mission].turn_time;
    saved_settings.team_controls[19] = challenge_missions[mission].enemy_control;
    saved_settings.team_energies[19] = challenge_missions[mission].enemy_energy;
    saved_settings.team_flags[19].flag = challenge_missions[mission].flag;
    for (i = 0; i < 8; i++)
        saved_settings.team_flags[19].name[i] = challenge_missions[mission].flag_name[i];
    for (i = 0; i < 16; i++) {
        saved_settings.teams[19].name[0][i] = challenge_missions[mission].team_name[0][i];
        saved_settings.teams[19].name[1][i] = challenge_missions[mission].team_name[1][i];
        saved_settings.teams[19].name[2][i] = challenge_missions[mission].team_name[2][i];
        saved_settings.teams[19].name[3][i] = challenge_missions[mission].team_name[3][i];
        saved_settings.teams[19].name[4][i] = challenge_missions[mission].team_name[4][i];
    }
    count = challenge_missions[mission].player_worms;
    saved_settings.team_energies[match_side_teams[0]] = challenge_missions[mission].player_energy;
    challenge_set_team_size(match_side_teams[0], count);
    challenge_set_team_size(19, challenge_missions[mission].enemy_worms);
    match_team_count = 2;
}

/* 0x14013c: sorts the 11 records of the rankings by their scores, the highest
 * first. Only the 8 characters of the names go with them. */
void challenge_sort_rankings(void)
{
    int i, j, k;
    int32_t score, other;
    char c, d;

    for (i = 0; i < 11; i++) {
        for (j = 0; j < 11; j++) {
            if (saved_settings.rankings[j].score < saved_settings.rankings[i].score) {
                score = saved_settings.rankings[j].score;
                saved_settings.rankings[j].score = saved_settings.rankings[i].score;
                saved_settings.rankings[i].score = score;
                score = saved_settings.rankings[i].mission;
                other = saved_settings.rankings[j].mission;
                saved_settings.rankings[j].mission = score;
                saved_settings.rankings[i].mission = other;
                for (k = 0; k < 8; k++) {
                    c = saved_settings.rankings[j].name[k];
                    d = saved_settings.rankings[i].name[k];
                    saved_settings.rankings[j].name[k] = d;
                    saved_settings.rankings[i].name[k] = c;
                }
            }
        }
    }
}

/* 0x1401ba: the mission's points, less one for every second of the round but no
 * less than half of them, and 100 more than its energy for every worm of the
 * first 4 whose x is not 0. */
void challenge_add_points(void)
{
    int i, points;

    points = challenge_missions[challenge_mission].points;
    points -= match_round_ticks / 50;
    if (points < challenge_missions[challenge_mission].points / 2)
        points = challenge_missions[challenge_mission].points / 2;
    for (i = 0; i < 4; i++) {
        if (game.worms[i].x != 0)
            points += game.worms[i].energy + 100;
    }
    challenge_points += points;
}

/* 0x140223: with challenge_mode set, enters the points under the first side's
 * team's name into the rankings, saves them with the settings put away and
 * clears the points. */
void challenge_record_score(void)
{
    int i, j;

    if (challenge_mode != 0) {
        saved_settings.rankings[10].mission = challenge_mission + 1;
        saved_settings.rankings[10].score = challenge_points;
        for (i = 0; i < 8; i++)
            saved_settings.rankings[10].name[i] = saved_settings.teams[match_side_teams[0]].name[0][i];
        challenge_sort_rankings();
        for (i = 0; i < 11; i++) {
            challenge_settings_backup.rankings[i].score = saved_settings.rankings[i].score;
            challenge_settings_backup.rankings[i].mission = saved_settings.rankings[i].mission;
            for (j = 0; j < 8; j++)
                challenge_settings_backup.rankings[i].name[j] = saved_settings.rankings[i].name[j];
        }
        file_save_kept_status();
        challenge_points = 0;
    }
}
