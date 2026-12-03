/* WRMS.EXE (Worms, Team17, 1995), code object, 0x13fd79-0x1402c9: the saved
 * settings put away and brought back around the challenge mode, the set-up of a
 * mission, and the points and rankings of that mode. An object starts after
 * 0x13f8b9 and by 0x13fda5 (docs/units.md); this file starts at 0x13fd79, as
 * 0x13fcba and 0x13fd6a use the network object's data, which is not shown. */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>

#include "worms.h"

/* 0x13fd79: puts the saved block away. */
void sub_13fd79(void)
{
    dat_357dbc = *(saved_t *)dat_1709e0;
}

/* 0x13fd91: brings it back. */
void sub_13fd91(void)
{
    *(saved_t *)dat_1709e0 = dat_357dbc;
}

/* 0x13fda5: names 0 to n of a team count; the others are blanked. */
void sub_13fda5(int team, int n)
{
    int i, j;

    for (i = 0; i < 5; i++) {
        if (i > n) {
            j = 0;
            while (j < 16) {
                dat_1709e0[team].name[i][j] = ' ';
                j++;
            }
            dat_1709e0[team].named[i] = 0;
        } else {
            dat_1709e0[team].named[i] = 1;
        }
    }
}

/* 0x13fe04 */
void sub_13fe04(void)
{
    int i;

    if (dat_1719e4[20] != 0) {
        for (i = 0; i < 16; i++)
            dat_33706a.worms[i].alt_weapon_3 = 1;
        sub_11451c();
    }
    if (dat_1719e4[19] != 0) {
        for (i = 0; i < 16; i++)
            dat_33706a.worms[i].alt_weapon_9 = 1;
        sub_114578();
    }
    if (dat_1719e4[18] != 0) {
        for (i = 0; i < 16; i++)
            dat_33706a.worms[i].alt_weapon_5 = 1;
        sub_1144c0();
    }
}

/* 0x13fe80: the first mission since the settings were brought back puts them
 * away and clears the points. */
void sub_13fe80(int mission)
{
    int i, count;

    if (dat_1745f2 == 0) {
        sub_13fd79();
        dat_1745f2 = 1;
        dat_172938 = 0;
    }
    sub_13fd91();
    sub_120fde();
    dat_171b6c = dat_17293c[mission].options[0];
    dat_171b70 = dat_17293c[mission].options[1];
    dat_171b68 = dat_17293c[mission].options[2];
    dat_171b74 = dat_17293c[mission].options[3];
    dat_171b78 = dat_17293c[mission].options[4];
    dat_171b7c = dat_17293c[mission].options[5];
    dat_171b8c = dat_17293c[mission].options[6];
    dat_171b90 = dat_17293c[mission].options[7];
    dat_171b94 = dat_17293c[mission].options[8];
    dat_171b98 = dat_17293c[mission].options[9];
    dat_171b9c = dat_17293c[mission].options[10];
    dat_1719e4[0] = dat_17293c[mission].stocks[0];
    dat_1719e4[4] = dat_17293c[mission].stocks[1];
    dat_1719e4[10] = dat_17293c[mission].stocks[2];
    dat_1719e4[15] = dat_17293c[mission].stocks[3];
    dat_1719e4[1] = dat_17293c[mission].stocks[4];
    dat_1719e4[9] = dat_17293c[mission].stocks[5];
    dat_1719e4[12] = dat_17293c[mission].stocks[6];
    dat_1719e4[19] = dat_17293c[mission].stocks[7];
    dat_1719e4[2] = dat_17293c[mission].stocks[8];
    dat_1719e4[8] = dat_17293c[mission].stocks[9];
    dat_1719e4[13] = dat_17293c[mission].stocks[10];
    dat_171b84 = 1;
    dat_171ba4 = 0;
    dat_1719e4[16] = dat_17293c[mission].stocks[11];
    dat_171ba0 = 0;
    dat_1719e4[3] = dat_17293c[mission].stocks[12];
    dat_1719b0 = 1;
    dat_1719e4[11] = dat_17293c[mission].stocks[13];
    dat_171a40 = 0;
    dat_1719e4[14] = dat_17293c[mission].stocks[14];
    dat_1719e4[15] = dat_17293c[mission].stocks[3];
    dat_1719e4[20] = dat_17293c[mission].stocks[16];
    dat_1719e4[18] = dat_17293c[mission].stocks[17];
    dat_171a3c = dat_17293c[mission].stocks[15];
    dat_1719b8 = 2;
    dat_1719e4[5] = -1;
    dat_1719e4[6] = -1;
    dat_1719e4[7] = -1;
    dat_1719e4[17] = -1;
    dat_1719c0 = dat_17293c[mission].turn_time;
    dat_171728[19] = dat_17293c[mission].enemy_control;
    dat_171778[19] = dat_17293c[mission].enemy_energy;
    dat_171a50[19].flag = dat_17293c[mission].flag;
    for (i = 0; i < 8; i++)
        dat_171a50[19].name[i] = dat_17293c[mission].flag_name[i];
    for (i = 0; i < 16; i++) {
        dat_1709e0[19].name[0][i] = dat_17293c[mission].team_name[0][i];
        dat_1709e0[19].name[1][i] = dat_17293c[mission].team_name[1][i];
        dat_1709e0[19].name[2][i] = dat_17293c[mission].team_name[2][i];
        dat_1709e0[19].name[3][i] = dat_17293c[mission].team_name[3][i];
        dat_1709e0[19].name[4][i] = dat_17293c[mission].team_name[4][i];
    }
    count = dat_17293c[mission].player_worms;
    dat_171778[dat_171d3c[0]] = dat_17293c[mission].player_energy;
    sub_13fda5(dat_171d3c[0], count);
    sub_13fda5(19, dat_17293c[mission].enemy_worms);
    dat_16dcd3 = 2;
}

/* 0x14013c: sorts the 11 records of the rankings by their scores, the highest
 * first. Only the 8 characters of the names go with them. */
void sub_14013c(void)
{
    int i, j, k;
    int32_t score, other;
    char c, d;

    for (i = 0; i < 11; i++) {
        for (j = 0; j < 11; j++) {
            if (dat_171bb0[j].score < dat_171bb0[i].score) {
                score = dat_171bb0[j].score;
                dat_171bb0[j].score = dat_171bb0[i].score;
                dat_171bb0[i].score = score;
                score = dat_171bb0[i].mission;
                other = dat_171bb0[j].mission;
                dat_171bb0[j].mission = score;
                dat_171bb0[i].mission = other;
                for (k = 0; k < 8; k++) {
                    c = dat_171bb0[j].name[k];
                    d = dat_171bb0[i].name[k];
                    dat_171bb0[j].name[k] = d;
                    dat_171bb0[i].name[k] = c;
                }
            }
        }
    }
}

/* 0x1401ba: the mission's points, less one for every second of the round but no
 * less than half of them, and 100 more than its energy for every worm of the
 * first 4 whose x is not 0. */
void sub_1401ba(void)
{
    int i, points;

    points = dat_17293c[dat_1745f6].points;
    points -= dat_17206f / 50;
    if (points < dat_17293c[dat_1745f6].points / 2)
        points = dat_17293c[dat_1745f6].points / 2;
    for (i = 0; i < 4; i++) {
        if (dat_33706a.worms[i].x != 0)
            points += dat_33706a.worms[i].energy + 100;
    }
    dat_172938 += points;
}

/* 0x140223: with dat_16f6fc set, enters the points under the first side's
 * team's name into the rankings, saves them with the settings put away and
 * clears the points. */
void sub_140223(void)
{
    int i, j;

    if (dat_16f6fc != 0) {
        dat_171bb0[10].mission = dat_1745f6 + 1;
        dat_171bb0[10].score = dat_172938;
        for (i = 0; i < 8; i++)
            dat_171bb0[10].name[i] = dat_1709e0[dat_171d3c[0]].name[0][i];
        sub_14013c();
        for (i = 0; i < 11; i++) {
            dat_357dbc.ranking[i].score = dat_171bb0[i].score;
            dat_357dbc.ranking[i].mission = dat_171bb0[i].mission;
            for (j = 0; j < 8; j++)
                dat_357dbc.ranking[i].name[j] = dat_171bb0[i].name[j];
        }
        sub_12300b();
        dat_172938 = 0;
    }
}
