/* WRMS.EXE (Worms, Team17, 1995), code object, 0x1183b9-0x11e77f. Part of the
 * translation unit whose epilogue is in 0x118413 (docs/units.md). */
#include <stdint.h>
#include <stdlib.h>

#include "worms.h"

extern int32_t dat_17220c, dat_172228;
/* "REINFORCEMENT ARRIVED!" and the line a turn starts with. */
extern char dat_1641f0[];
/* A table of int32_t read at dat_33706a.field_198a. It is not aligned. */
extern int32_t dat_165caf[];
extern int32_t dat_171bac;
/* "TEAM 0 HAS GIVEN UP!", whose byte 17 is the team's digit. */
extern char dat_164c0b[];

/* Per weapon: where in its line the stock is written. */
extern int32_t dat_16e08c[];
extern int32_t dat_172224;
/* The two texts for a weapon's bounce, 12 bytes each of which are copied. */
extern char dat_164bf1[], dat_164bfe[];

extern void sub_130479(int arg, int y);
extern void sub_1339da(void);
extern void sub_13295e(void);
extern int sub_124b89(void);
extern void sub_131c49(int arg);
extern int sub_13962e(void);
void sub_11a5a8(void);
void sub_11a768(void);
void sub_11a88a(void);
extern void sub_12b62c(void);

extern int32_t dat_16f6d4, dat_171b7c;

extern void sub_134a2f(void);
extern int32_t dat_171b80, dat_171b8c;
/* One step of a flight from (old_x, old_y) towards (*x, *y), inferred: both
 * move *x and *y and return whether something was hit. */
extern int sub_12a406(int worm, int *x, int *y, int old_x, int old_y,
                      int *out1, int *out0);
extern int sub_12b02a(int *x, int *y, int old_x, int old_y, int *out1,
                      int *out0);
extern void sub_130edd(int x, int y, int worm);

/* 0x1183b9: 0x118357 for a position x in 1/512 pixel. The original computes the
 * view's column first. */
int sub_1183b9(int x)
{
    int column, result;

    column = dat_33706a.field_1b32 / 4;
    result = x / 512 - column;
    if (result < 0)
        result = 0;
    if (result > 320)
        result = 320;
    return (320 - result) * 255 / 320;
}

/* 0x118413: announces each team whose worms have no energy left, once. The
 * original enters the inner loop at its test and holds the loops' offsets in
 * other registers. */
void sub_118413(void)
{
    int team, i, energy;

    for (team = 0; team < dat_16dcd3; team++) {
        energy = 0;
        for (i = 0; i < 4; i++)
            energy += dat_33706a.field_04d8[team * 4 + i].field_64;
        if (energy == 0 && dat_33706a.field_1af2[team] == 0) {
            dat_33706a.field_1af2[team] = 1;
            sub_11a30c(dat_1641c7, team * 4, 50);
            dat_33706a.field_1b12 = 50;
        }
    }
}

/* 0x11849f: takes a worm out of the game, with a sound if it left the 960
 * pixels of width or fell below row 382. The jbe makes a negative x count as
 * outside. */
void sub_11849f(int worm)
{
    dat_33706a.field_1a1e = 1;
    if ((uint32_t)dat_33706a.field_04d8[worm].field_18 > 960 * 512) {
        sub_13b472(42, sub_118357(worm), 255, worm);
        dat_33706a.field_1ac2 = 1;
    } else if (dat_33706a.field_04d8[worm].field_1c > 382 * 512) {
        if (dat_3354d0 == 2)
            sub_13b472(65, sub_118357(worm), 255, worm);
        else if (dat_3354d0 == 3)
            sub_13b472(64, sub_118357(worm), 255, worm);
        else
            sub_13b472(14, sub_118357(worm), 255, worm);
        dat_33706a.field_1ac2 = 1;
    }
    if ((worm & 3) == 0)
        dat_33706a.field_1aae = 1;
    dat_16f6a0[worm / 4] = 1;
    dat_33706a.field_04d8[worm].field_28 = 0;
    dat_33706a.field_04d8[worm].field_10 = 0;
    dat_33706a.field_04d8[worm].field_14 = 0;
    dat_33706a.field_04d8[worm].field_18 = 0;
    dat_33706a.field_04d8[worm].field_64 = 0;
    dat_33706a.field_04d8[worm].field_68 = 0;
    dat_33706a.field_04d8[worm].field_6c = 0;
    dat_33706a.field_04d8[worm].field_38 = 0;
    dat_33706a.field_188a = 16;
    if (worm == dat_33706a.field_1876) {
        if (--dat_33706a.field_18ce < 0)
            dat_33706a.field_18ce = 0;
    }
    dat_33706a.field_04d8[worm].field_48 = 4;
    dat_33706a.field_04d8[worm].field_04 = 0;
    dat_33706a.field_04d8[worm].field_00 = 0;
    dat_33706a.field_18fa = 0;
    dat_33706a.field_1b12 = 50;
    sub_11a30c(dat_16419e, worm, 50);
}

/* 0x11862a: aims the view at the current worm. Register allocation and the end
 * differ. */
void sub_11862a(void)
{
    dat_33706a.field_1b2a =
        dat_33706a.field_04d8[dat_33706a.field_1876].field_18 / 512 * 4 - 640;
    dat_33706a.field_1b2e =
        dat_33706a.field_04d8[dat_33706a.field_1876].field_1c / 512 * 4 - 448;
    if (dat_33706a.field_1b2a < 0)
        dat_33706a.field_1b2a = 0;
    if (dat_33706a.field_1b2e < 0)
        dat_33706a.field_1b2e = 0;
    if (dat_33706a.field_1b2a > 0xa00)
        dat_33706a.field_1b2a = 0xa00;
    dat_33706a.field_04d8[dat_33706a.field_1876].field_34 = 0;
    dat_33706a.field_1882 = 1;
    dat_33706a.field_187e = 1;
    dat_33706a.field_1886 =
        dat_33706a.field_04d8[dat_33706a.field_1876].field_1c - 0x4000;
    if (dat_33706a.field_198a != 0)
        dat_33706a.field_1872 = dat_33706a.field_18d2;
}

/* 0x11870d: sets the state up for a turn (inferred), keeping the weapon
 * chosen. The original saves EBP too and holds its constants in other
 * registers. */
void sub_11870d(void)
{
    int weapon;

    dat_33706a.field_1b46 = 0;
    dat_33706a.field_1b4a = 0;
    dat_172208 = 0;
    dat_33706a.field_1926 = 0;
    dat_172228 = 0;
    dat_33706a.field_1b3e = 0;
    dat_16f6d0 = 0;
    weapon = dat_33706a.field_197e;
    sub_114817();
    sub_112a5e();
    dat_33706a.field_197e = weapon;
    dat_16f6cc = 0;
    dat_33706a.field_191a = 0;
    dat_33706a.field_191e = 0;
    dat_17220c = 0;
    dat_172250 = 0;
    dat_33706a.field_1a6a = 0;
    sub_13295e();
    dat_33706a.field_1a1e = 0;
    dat_33706a.field_1a62 = 0;
    dat_33706a.field_1a76 = 0;
    dat_33706a.field_19d2 = 0;
    dat_33706a.field_1b0e = 0;
    dat_33706a.field_19d6 = 0;
    dat_33706a.field_19ca = 0;
    dat_33706a.field_1a82 = 0;
    dat_33706a.field_1a8e = 50;
    dat_33706a.field_1a96 = 0;
    dat_33706a.field_1a9a = 0;
    dat_33706a.field_192a = 0;
    dat_33706a.field_192e = 0;
    dat_33706a.field_1a7e = 0;
    dat_33706a.field_19da = 0;
    dat_33706a.field_1a0e = 0;
    dat_33706a.field_1a26 = 0;
    dat_33706a.field_1a2a = 0;
    dat_33706a.field_1a2e = 0;
    dat_33706a.field_1a32 = 0;
    dat_33706a.field_1a36 = 0;
    dat_33706a.field_1a3a = 0;
    dat_33706a.field_1a3e = 0;
    dat_33706a.field_1a42 = 0;
    dat_33706a.field_1a46 = 0;
    dat_33706a.field_1a4a = 0;
    dat_33706a.field_1a4e = 0;
    dat_33706a.field_1a52 = 0;
    dat_33706a.field_1a56 = 0;
    dat_33706a.field_195e = 0;
    dat_33706a.field_197a = 0;
    dat_33706a.field_1976 = 4;
    dat_33706a.field_18de = 0;
    dat_33706a.field_1b3a = 0;
    dat_33706a.field_199e = 0;
    dat_33706a.field_1a9e = 0;
    dat_33706a.field_1a02 = 0;
    dat_33706a.field_188a = 16;
    dat_33706a.field_18ce = 1;
    dat_33706a.field_185c = 1;
    sub_11825b();
    dat_33706a.field_1a86 = 0;
    sub_129dd7();
}

/* 0x118897: whether some worm of a team is in the game, has field_7c clear and
 * has field_64 above field_68. */
int sub_118897(int team)
{
    int found, i, end;

    end = team * 4 + 4;
    found = 0;
    for (i = team * 4; i < end && !found; i++) {
        if (dat_33706a.field_04d8[i].field_18 != 0
            && dat_33706a.field_04d8[i].field_7c == 0
            && dat_33706a.field_04d8[i].field_64
               > dat_33706a.field_04d8[i].field_68)
            found = 1;
    }
    return found;
}

/* 0x1188e8: counts the teams 0x118897 holds for; with one or none, sets
 * dat_16f6b8 and calls 0x1182e5. */
void sub_1188e8(void)
{
    int found;

    dat_33706a.field_1ade = found = sub_118897(0);
    if (found)
        dat_16f6b0 = 0;
    dat_33706a.field_1ade += found = sub_118897(1);
    if (found)
        dat_16f6b0 = 1;
    dat_33706a.field_1ade += found = sub_118897(2);
    if (found)
        dat_16f6b0 = 2;
    dat_33706a.field_1ade += found = sub_118897(3);
    if (found)
        dat_16f6b0 = 3;
    if (dat_33706a.field_1ade <= 1) {
        dat_16f6b8 = 1;
        sub_1182e5();
    }
}

/* 0x118975: the same count; with one team or none it ends the turn's activity
 * (inferred), and with exactly one sets dat_16f6b4 to 75. */
void sub_118975(void)
{
    int found;

    dat_33706a.field_1ade = found = sub_118897(0);
    if (found)
        dat_16f6b0 = 0;
    dat_33706a.field_1ade += found = sub_118897(1);
    if (found)
        dat_16f6b0 = 1;
    dat_33706a.field_1ade += found = sub_118897(2);
    if (found)
        dat_16f6b0 = 2;
    dat_33706a.field_1ade += found = sub_118897(3);
    if (found)
        dat_16f6b0 = 3;
    if (dat_33706a.field_1ade <= 1) {
        dat_33706a.field_18d6 = 0;
        dat_33706a.field_1b16 = 1;
        dat_33706a.field_04d8[dat_33706a.field_1876].field_3c = 0;
        dat_33706a.field_1a8e = 0;
        dat_33706a.field_1b12 = 50;
        if (dat_33706a.field_1ade == 1)
            dat_16f6b4 = 75;
    }
}

/* 0x118a3e: the next worm that is in the game and has field_7c clear: teams in
 * turn after field_187a, each from the worm after its field_19e2. The current
 * worm if there is none. The original enters both loops at their tests and ends
 * in a jump to the epilogue in 0x118413. */
int sub_118a3e(void)
{
    int team, member, worm, found;
    int i, j;

    found = -1;
    team = dat_33706a.field_187a;
    for (i = 0; i < 4; i++) {
        team = (team + 1) & 3;
        member = dat_33706a.field_19e2[team];
        for (j = 0; j < 4; j++) {
            member = (member + 1) & 3;
            worm = member + team * 4;
            if (dat_33706a.field_04d8[worm].field_18 != 0
                && dat_33706a.field_04d8[worm].field_7c == 0) {
                j = 4;
                found = worm;
                i = j;
            }
        }
    }
    return found >= 0 ? found : dat_33706a.field_1876;
}

/* 0x118ac6: makes that worm the current one and its team field_187a, and
 * remembers it in field_19e2. The original enters both loops at their tests and
 * ends in a jump into 0x118a3e. */
void sub_118ac6(void)
{
    int team, member, worm, found;
    int i, j;

    found = -1;
    team = dat_33706a.field_187a;
    for (i = 0; i < 4; i++) {
        team = (team + 1) & 3;
        member = dat_33706a.field_19e2[team];
        for (j = 0; j < 4; j++) {
            member = (member + 1) & 3;
            worm = member + team * 4;
            if (dat_33706a.field_04d8[worm].field_18 != 0
                && dat_33706a.field_04d8[worm].field_7c == 0) {
                j = 4;
                found = worm;
                dat_33706a.field_19e2[team] = member;
                i = j;
            }
        }
    }
    if (found >= 0) {
        dat_33706a.field_1876 = found;
        dat_33706a.field_187a = team;
    }
}

/* 0x118b57: writes the fuse and the bounce into the lines of the three timed
 * weapons, with dat_17278c set meanwhile. */
void sub_118b57(void)
{
    int saved;

    saved = dat_17278c;
    dat_17278c = 1;
    sub_11a3d5(dat_33706a.field_199a, dat_164374[1], dat_164374[1] + 25);
    sub_11a38d(dat_33706a.field_189a, dat_164374[1], 15);
    sub_11a3d5(dat_33706a.field_199a, dat_164374[10], dat_164374[10] + 28);
    sub_11a38d(dat_33706a.field_189a, dat_164374[10], 18);
    sub_11a3d5(dat_33706a.field_199a, dat_164374[11], dat_164374[11] + 28);
    sub_11a38d(dat_33706a.field_189a, dat_164374[11], 18);
    dat_17278c = saved;
}

/* 0x118bed: starts the next worm's turn: clears the current one, keeps its
 * weapon and settings with it, goes to the next and restores that one's. It
 * ends in a jump to the epilogue in 0x118413. The original saves ESI too and
 * allocates and orders the stores differently. */
void sub_118bed(void)
{
    int worm;

    worm = dat_33706a.field_1876;
    sub_11870d();
    dat_33706a.field_185c = 0;
    dat_33706a.field_04d8[worm].field_10 = 0;
    dat_33706a.field_04d8[worm].field_14 = 0;
    dat_33706a.field_04d8[worm].field_44 = 0;
    dat_33706a.field_04d8[worm].field_9c = 0;
    dat_33706a.field_04d8[worm].field_a0 = 0;
    dat_33706a.field_04d8[worm].field_28 = 0;
    dat_33706a.field_04d8[worm].field_50 = 0;
    dat_33706a.field_04d8[worm].field_04 = 0;
    dat_33706a.field_04d8[worm].field_00 = 0;
    dat_33706a.field_04d8[worm].field_08 = 0;
    dat_33706a.field_04d8[worm].field_78 = 1;
    dat_33706a.field_04d8[worm].field_68 = 0;
    dat_33706a.field_04d8[worm].field_84 = 0;
    if (dat_33706a.field_197e == 18)
        dat_33706a.field_197e = 5;
    if (dat_33706a.field_197e == 19)
        dat_33706a.field_197e = 9;
    if (dat_33706a.field_197e == 20)
        dat_33706a.field_197e = 3;
    if (dat_33706a.field_1208[dat_33706a.field_187a * 22 + dat_33706a.field_197e] == 0
        || dat_33706a.field_04d8[worm].field_48 == 43
        || dat_33706a.field_04d8[worm].field_48 == 11
        || dat_33706a.field_04d8[worm].field_48 == 51
        || dat_33706a.field_04d8[worm].field_48 == 38
        || dat_33706a.field_04d8[worm].field_48 == 22
        || dat_33706a.field_04d8[worm].field_48 == 31
        || dat_33706a.field_04d8[worm].field_48 == 52
        || dat_33706a.field_19ce != 0) {
        dat_33706a.field_19ce = 0;
        dat_33706a.field_04d8[worm].field_48 = 0;
        dat_33706a.field_197e = 0;
    }
    dat_33706a.field_04d8[worm].field_4c = dat_33706a.field_197e;
    dat_33706a.field_04d8[worm].field_48 = 4;
    dat_33706a.field_04d8[worm].field_78 = 1;
    dat_33706a.field_04d8[worm].field_80 = dat_33706a.field_1896;
    dat_33706a.field_04d8[worm].field_88 = dat_33706a.field_189a;
    dat_33706a.field_04d8[worm].field_8c = dat_33706a.field_199a;
    sub_118ac6();
    dat_33706a.field_1896 = dat_33706a.field_04d8[dat_33706a.field_1876].field_80;
    dat_33706a.field_189a = dat_33706a.field_04d8[dat_33706a.field_1876].field_88;
    dat_33706a.field_199a = dat_33706a.field_04d8[dat_33706a.field_1876].field_8c;
    sub_118b57();
    sub_1144c0();
    sub_11451c();
    sub_114578();
    dat_33706a.field_18e2 =
        dat_33706a.field_04d8[dat_33706a.field_1876].field_18 / 512 * 4;
    dat_33706a.field_18e6 =
        dat_33706a.field_04d8[dat_33706a.field_1876].field_1c / 512 * 4;
    sub_11862a();
    dat_33706a.field_1b3a = 3;
    dat_33706a.field_1a8a = 1;
    dat_16f3b4[dat_33706a.field_04d8[dat_33706a.field_1876].field_4c].select();
    dat_33706a.field_1a8a = 0;
    dat_16dcdf = 75;
    if (sub_13962e() == 1) {
        dat_33706a.field_1a8e = 0;
        dat_33706a.field_1b16 = 1;
        dat_16f6cc = 1;
    }
    dat_33706a.field_1b4a = 0;
}

/* 0x118e53: the same at the end of a turn: it counts the turns, announces the
 * reinforcements the teams' stock holds for this one, and says so when the next
 * turn starts. Register allocation and the order of a few stores differ. */
void sub_118e53(void)
{
    int worm;

    worm = dat_33706a.field_1876;
    if (dat_335518 <= 0) {
        sub_13d102();
        sub_110065();
        sub_13d13e();
    }
    sub_11870d();
    dat_33706a.field_1b42++;
    if ((dat_171b6c * dat_16dcd3 == dat_33706a.field_1b42
         && dat_33706a.field_1208[10] != 0)
        || (dat_171b68 * dat_16dcd3 == dat_33706a.field_1b42
            && dat_33706a.field_1208[11] != 0)
        || (dat_171b70 * dat_16dcd3 == dat_33706a.field_1b42
            && dat_33706a.field_1208[1] != 0)) {
        sub_11a30c(dat_1641f0, dat_33706a.field_1876, 75);
        sub_13b472(66, sub_118357(dat_33706a.field_1876), 64, sub_118a3e());
    }
    dat_33706a.field_1986++;
    dat_33706a.field_04d8[worm].field_10 = 0;
    dat_33706a.field_04d8[worm].field_14 = 0;
    dat_33706a.field_04d8[worm].field_44 = 0;
    dat_33706a.field_04d8[worm].field_9c = 0;
    dat_33706a.field_04d8[worm].field_a0 = 0;
    dat_33706a.field_04d8[worm].field_28 = 0;
    dat_33706a.field_04d8[worm].field_50 = 0;
    dat_33706a.field_04d8[worm].field_04 = 0;
    dat_33706a.field_04d8[worm].field_00 = 0;
    dat_33706a.field_04d8[worm].field_08 = 0;
    dat_33706a.field_04d8[worm].field_68 = 0;
    dat_33706a.field_04d8[worm].field_84 = 0;
    dat_33706a.field_04d8[worm].field_78 = 1;
    if (dat_33706a.field_197e == 18)
        dat_33706a.field_197e = 5;
    if (dat_33706a.field_197e == 19)
        dat_33706a.field_197e = 9;
    if (dat_33706a.field_197e == 20)
        dat_33706a.field_197e = 3;
    if (dat_33706a.field_1208[dat_33706a.field_187a * 22 + dat_33706a.field_197e] == 0
        || dat_33706a.field_04d8[worm].field_48 == 43
        || dat_33706a.field_04d8[worm].field_48 == 11
        || dat_33706a.field_04d8[worm].field_48 == 51
        || dat_33706a.field_04d8[worm].field_48 == 38
        || dat_33706a.field_04d8[worm].field_48 == 22
        || dat_33706a.field_04d8[worm].field_48 == 31
        || dat_33706a.field_04d8[worm].field_48 == 52
        || dat_33706a.field_19ce != 0) {
        dat_33706a.field_19ce = 0;
        dat_33706a.field_04d8[worm].field_48 = 0;
        dat_33706a.field_197e = 0;
    }
    dat_33706a.field_04d8[worm].field_4c = dat_33706a.field_197e;
    dat_33706a.field_04d8[worm].field_48 = 4;
    dat_33706a.field_04d8[worm].field_78 = 1;
    dat_33706a.field_04d8[worm].field_80 = dat_33706a.field_1896;
    dat_33706a.field_04d8[worm].field_88 = dat_33706a.field_189a;
    dat_33706a.field_04d8[worm].field_8c = dat_33706a.field_199a;
    sub_118ac6();
    dat_33706a.field_1896 = dat_33706a.field_04d8[dat_33706a.field_1876].field_80;
    dat_33706a.field_189a = dat_33706a.field_04d8[dat_33706a.field_1876].field_88;
    dat_33706a.field_199a = dat_33706a.field_04d8[dat_33706a.field_1876].field_8c;
    sub_118b57();
    sub_1144c0();
    sub_11451c();
    sub_114578();
    dat_33706a.field_18e2 =
        dat_33706a.field_04d8[dat_33706a.field_1876].field_18 / 512 * 4;
    dat_33706a.field_18e6 =
        dat_33706a.field_04d8[dat_33706a.field_1876].field_1c / 512 * 4;
    sub_11862a();
    dat_33706a.field_1b3a = 3;
    sub_11a30c(dat_164175, dat_33706a.field_1876, 50);
    dat_33706a.field_1a8a = 1;
    dat_16f3b4[dat_33706a.field_04d8[dat_33706a.field_1876].field_4c].select();
    dat_33706a.field_1a8a = 0;
    dat_16dcdf = 75;
    if (sub_13962e() == 1) {
        dat_33706a.field_1a8e = 0;
        dat_33706a.field_1b16 = 1;
        dat_16f6cc = 1;
    }
    dat_33706a.field_1b4a = 0;
}

/* 0x119182: once a tick, moves the turn along: ends the match, and when a turn
 * is over starts the next one, first sliding the view if the next worm is far
 * from its centre. `next` is not set if no worm can be next, in the original
 * too. It ends in a jump to the epilogue in 0x118413. The original enters the
 * search's loops at their tests; same length. */
void sub_119182(void)
{
    int team, member, worm, found, next;
    int i, j, dx, dy;

    found = -1;
    team = dat_33706a.field_187a;
    for (i = 0; i < 4; i++) {
        team = (team + 1) & 3;
        member = dat_33706a.field_19e2[team];
        for (j = 0; j < 4; j++) {
            member = (member + 1) & 3;
            worm = member + team * 4;
            if (dat_33706a.field_04d8[worm].field_18 != 0
                && dat_33706a.field_04d8[worm].field_7c == 0) {
                j = 4;
                found = worm;
                i = j;
            }
        }
    }
    if (found >= 0)
        next = found;
    dat_33706a.field_18de = 0;
    if (dat_16f6b8 == 0 && dat_16f6c0 != 0 && dat_33706a.field_1b0e == 0)
        sub_1188e8();
    if (dat_16dcc7 != 0 && dat_16f6bc >= 2 && dat_16f6c0 != 0 && dat_16f6c8 < 3
        && dat_33706a.field_1b0e == 0 && dat_16dcc3 == 0 && dat_16f6b8 == 0)
        sub_1182e5();
    if (dat_33706a.field_1b12 == 0) {
        dat_16dd6f = 0;
        sub_11fc4a();
    }
    if (dat_33706a.field_1b12 == 0)
        sub_112282();
    if (dat_33706a.field_1b12 == 0 && dat_33706a.field_1a96 == 1
        && dat_33706a.field_1872 != 0
        && dat_33706a.field_04d8[dat_33706a.field_1876].field_18 != 0) {
        sub_129dd7();
        dat_16f6bc = 0;
        dat_33706a.field_199e = 0;
        dat_33706a.field_1b0e = 0;
        dat_33706a.field_18ce = 1;
        dat_33706a.field_1b12 = 50;
        sub_119612();
    }
    if (dat_33706a.field_1b12 == 0)
        sub_118413();
    if (dat_33706a.field_18d6 != 0 && dat_16dcc3 == 0) {
        if (dat_16f6c8 != 2)
            sub_118975();
        if (dat_33706a.field_18d6 != 0 && dat_33706a.field_1b12 == 0) {
            dat_33706a.field_1a6e = 1;
            sub_131c49(dat_33706a.field_1986);
        }
        if (dat_33706a.field_1b12 == 0
            && (dat_17278c == 0 || sub_124b89() > 0)) {
            dx = dat_33706a.field_04d8[next].field_18 / 512
                 - (dat_33706a.field_1b32 / 4 + 160);
            dy = dat_33706a.field_04d8[next].field_1c / 512
                 - (dat_33706a.field_1b36 / 4 + 84);
            if (dx * dx + dy * dy > 0x10000
                && dat_33706a.field_1b1e == 0x10000 && dat_171bac != 0)
                dat_33706a.field_198e = 1;
            else
                sub_118e53();
            dat_33706a.field_198a = 1;
            dat_33706a.field_1872 = dat_33706a.field_18d2;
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
        dat_33706a.field_1b12 = 100;
        if (--dat_16f6b4 == 0) {
            if (dat_16f6a0[dat_16f6b0] == 0) {
                dat_16f6b4 = -1;
                sub_13b472(61, sub_118357(dat_33706a.field_1876), 255,
                           dat_33706a.field_1876);
            } else {
                sub_13b472(67, sub_118357(dat_33706a.field_1876), 255,
                           dat_16f6b0 * 4);
            }
        }
    }
    if (dat_33706a.field_1a92 != 0) {
        if (--dat_33706a.field_1a92 == 0) {
            dat_33706a.field_18ce = 0;
            dat_33706a.field_1b16 = 1;
            dat_33706a.field_04d8[dat_33706a.field_1876].field_3c = 0;
            dat_33706a.field_04d8[dat_33706a.field_1876].field_50 = 0;
            dat_33706a.field_1b12 = 50;
        }
    }
    if (dat_33706a.field_1a8e != 0) {
        if (--dat_33706a.field_1a8e == 0)
            dat_33706a.field_1b16 = 0;
    }
    if (dat_16f6c8 == 3 && dat_16f6bc == dat_16f6c4)
        dat_16f6c8 = 4;
    if (dat_33706a.field_198a != 0 && dat_33706a.field_198e == 0) {
        dat_33706a.field_1872 = dat_33706a.field_18d2;
        dat_33706a.field_1b16 = 1;
        if (dat_33706a.field_1b2a - dat_33706a.field_1b32
            + (dat_33706a.field_1b2e - dat_33706a.field_1b36) < 0x400) {
            dat_33706a.field_198a = 0;
            dat_33706a.field_1a8e = 50;
        }
    }
    if (dat_33706a.field_198e != 0) {
        dat_33706a.field_1b16 = 1;
        dat_33706a.field_1b3a = 2;
        dat_33706a.field_198a += 16;
        if (dat_33706a.field_198a >= 0x801) {
            dat_33706a.field_198a = 0;
            dat_33706a.field_1b3a = 0;
            dat_33706a.field_198e = 0;
            dat_33706a.field_1a8e = 50;
        } else if (dat_33706a.field_198a == 17) {
            sub_118e53();
        }
        dat_33706a.field_1b1e =
            dat_165caf[dat_33706a.field_198a] * 2 / 3 + 0x10000;
    }
}

/* 0x119612: aims the view at the current worm, as 0x11862a does, with no
 * bounds. */
void sub_119612(void)
{
    dat_33706a.field_1b2a =
        dat_33706a.field_04d8[dat_33706a.field_1876].field_18 / 512 * 4 - 640;
    dat_33706a.field_1b2e =
        dat_33706a.field_04d8[dat_33706a.field_1876].field_1c / 512 * 4 - 448;
}

/* 0x119661: takes one of the chosen weapon from the team's stock, unless it has
 * none or no end of it. */
void sub_119661(void)
{
    if (dat_33706a.field_1208[dat_33706a.field_187a * 22 + dat_33706a.field_197e] > 0)
        dat_33706a.field_1208[dat_33706a.field_187a * 22 + dat_33706a.field_197e]--;
}

/* 0x11969a: once field_1b12 has run out: with field_1a86 at 1 ends the turn's
 * activity, with 2 takes the current worm's team out (it has given up); a
 * sound either way. Until then it holds the key at 0x342c11 down. It ends in a
 * jump to the epilogue in 0x118413. The original makes one zero from two equal
 * registers and assigns others differently. */
void sub_11969a(void)
{
    int worm;

    if (dat_33706a.field_1b12 == 0) {
        dat_33706a.field_19ce = 1;
        if (dat_33706a.field_1a86 == 1) {
            dat_33706a.field_18ce = 0;
            dat_33706a.field_1b16 = 1;
            dat_33706a.field_1b12 = 50;
            dat_33706a.field_1a8e = 0;
        } else if (dat_33706a.field_1a86 == 2) {
            worm = dat_33706a.field_1876 & ~3;
            dat_33706a.field_18ce = 0;
            dat_33706a.field_1b16 = 1;
            dat_33706a.field_1b12 = 50;
            dat_33706a.field_04d8[worm].field_7c = 1;
            dat_33706a.field_04d8[worm + 1].field_7c = 1;
            dat_33706a.field_04d8[worm + 2].field_7c = 1;
            dat_33706a.field_04d8[worm + 3].field_7c = 1;
            dat_164c0b[17] = dat_33706a.field_1876 / 4 + '1';
            sub_11a326(dat_164c0b);
        }
        sub_13b472(50, sub_118357(dat_33706a.field_1876), 255,
                   dat_33706a.field_1876);
    } else {
        dat_33706a.field_188a = 16;
        dat_33706a.field_1a02 = 0;
        dat_342bd8[57] = 0;
    }
}

/* 0x1197ab: uses up one of the chosen weapon and writes its line again, and
 * shows it unless the stock has no end. */
void sub_1197ab(void)
{
    sub_119661();
    sub_11a21b(dat_33706a.field_1982);
    if (dat_33706a.field_1208[dat_33706a.field_187a * 22 + dat_33706a.field_197e] >= 0)
        sub_11a326(dat_33706a.field_1982);
}

/* 0x1197ed: whether anything of the landscape, the cell map aside (its mask is
 * cleared first), lies on the two diagonals of a 9x9 square at the current
 * worm, shifted by twice its field_30. It ends in a jump to the epilogue in
 * 0x118413. The original walks the square with less spilled strength
 * reduction. */
int sub_1197ed(void)
{
    int found;
    int x, x2, y, end;

    found = 0;
    dat_33706a.field_1864 = 0;
    x = dat_33706a.field_04d8[dat_33706a.field_1876].field_18 / 512 - 4
        + dat_33706a.field_04d8[dat_33706a.field_1876].field_30 * 2;
    if (dat_33706a.field_04d8[dat_33706a.field_1876].field_30 < 0)
        x--;
    y = dat_33706a.field_04d8[dat_33706a.field_1876].field_1c / 512 - 13;
    x2 = x + 9;
    for (end = y + 9; y != end; y++) {
        found |= SOLID(x, y);
        found |= SOLID(x2, y);
        x++;
        x2--;
    }
    return found;
}

/* 0x11994a: fires: what the current worm's field_48 says, using up the weapon.
 * Weapons that need one of the records at 0x338032 or 0x338176 free do nothing
 * while it is taken. It ends in a jump to the epilogue in 0x118413. The cases'
 * order is that of the original's code, which is 3 bytes longer: it reuses the
 * worm's index in other places, allocates and orders stores differently, and
 * adds the weapon to the team's row before scaling. */
void sub_11994a(void)
{
    int worm, none;

    dat_16f6d0 = 1;
    switch (WORM.field_48) {
    case 0:
        if (dat_33706a.field_0fc8[0].field_00 == 0) {
            WORM.field_04 = WORM.field_08;
            WORM.field_00 = 0;
            sub_1197ab();
            sub_118323();
            sub_13b472(43, sub_118357(dat_33706a.field_1876), 255,
                       dat_33706a.field_1876);
        }
        break;
    case 4:
        if (dat_33706a.field_0fc8[9].field_00 == 0) {
            WORM.field_04 = 5;
            WORM.field_00 = 0;
            sub_1197ab();
            sub_118323();
        }
        break;
    case 36:
        if (dat_33706a.field_0fc8[9].field_00 == 0) {
            WORM.field_04 = 37;
            WORM.field_00 = 0;
            sub_1197ab();
            sub_118323();
        }
        break;
    case 67:
        WORM.field_04 = 68;
        WORM.field_00 = 0;
        sub_1197ab();
        sub_118323();
        break;
    case 54:
        WORM.field_04 = 55;
        WORM.field_00 = 0;
        sub_1197ab();
        if (dat_33706a.field_1208[dat_33706a.field_187a * 22 + dat_33706a.field_197e]
            == 0) {
            worm = dat_33706a.field_1876 & ~3;
            dat_33706a.field_04d8[worm].field_94 = 0;
            dat_33706a.field_04d8[worm + 1].field_94 = 0;
            dat_33706a.field_04d8[worm + 2].field_94 = 0;
            dat_33706a.field_04d8[worm + 3].field_94 = 0;
        }
        sub_118323();
        break;
    case 6:
        if (dat_33706a.field_0fc8[0].field_00 == 0) {
            dat_33706a.field_188a = 17;
            WORM.field_04 = WORM.field_08;
            WORM.field_00 = 0;
            dat_16f6bc = 0;
            if (dat_33706a.field_1a9a == 0) {
                dat_33706a.field_1a9a = 1;
                sub_1197ab();
            }
            sub_118323();
            dat_33706a.field_1a9e = 1;
            dat_33706a.field_1a96++;
            sub_13b472(12, sub_118357(dat_33706a.field_1876), 255,
                       dat_33706a.field_1876);
        }
        break;
    case 39:
        if (dat_33706a.field_0fc8[0].field_00 == 0) {
            dat_33706a.field_188a = 16;
            WORM.field_04 = WORM.field_08;
            WORM.field_00 = dat_16e1dc[WORM.field_04].field_00 * 16 + 16;
            dat_33706a.field_1926 = 84;
            dat_33706a.field_189e = 500;
            sub_1197ab();
            sub_118323();
        }
        break;
    case 47:
        if (dat_33706a.field_0fc8[0].field_00 == 0) {
            dat_33706a.field_188a = 16;
            WORM.field_04 = WORM.field_08;
            WORM.field_00 = dat_16e1dc[WORM.field_04].field_00 * 16 + 16;
            dat_33706a.field_1926 = 72;
            dat_33706a.field_189e = 500;
            sub_1197ab();
            sub_118323();
        }
        break;
    case 11:
        if (dat_33706a.field_0fc8[9].field_00 == 0) {
            sub_12ba66(11);
            dat_33706a.field_188a = 16;
            dat_33706a.field_1a9e = 1;
            sub_1197ab();
            sub_118323();
            dat_33706a.field_19da = 1;
            dat_172208 = 1;
        }
        break;
    case 51:
        if (dat_33706a.field_188a != 16) {
            sub_13b472(38, sub_118357(dat_33706a.field_1876), 255,
                       dat_33706a.field_1876);
            dat_33706a.field_1a92 = 250;
            sub_130479(WORM.field_20, WORM.field_1c - 512);
            dat_33706a.field_188a = 16;
            dat_33706a.field_1a9e = 1;
            sub_1197ab();
            sub_118323();
            dat_33706a.field_19da = 1;
        }
        break;
    case 16:
        sub_1197ab();
        sub_118323();
        dat_33706a.field_1a82 = 1;
        dat_33706a.field_1a02 = 1;
        dat_342bd8[57] = 1;
        dat_33706a.field_18da = 21;
        dat_33706a.field_1a66 = 0;
        dat_33706a.field_188a = 17;
        WORM.field_00 = 0;
        if (dat_33706a.field_1896 > 16)
            WORM.field_04 = 19;
        else if (dat_33706a.field_1896 < -16)
            WORM.field_04 = 18;
        else
            WORM.field_04 = 17;
        break;
    case 20:
        sub_1197ab();
        sub_118323();
        dat_342bd8[57] = 1;
        dat_33706a.field_18da = 21;
        dat_33706a.field_1a82 = 1;
        dat_33706a.field_188a = 17;
        dat_33706a.field_1a66 = 0;
        dat_33706a.field_1a02 = 1;
        WORM.field_04 = 21;
        WORM.field_00 = 0;
        break;
    case 25:
        dat_33706a.field_19de = 1;
        sub_1197ab();
        sub_118323();
        dat_33706a.field_188a = 17;
        WORM.field_00 = 0;
        WORM.field_04 = 26;
        break;
    case 31:
        sub_1197ab();
        sub_118323();
        dat_33706a.field_188a = 17;
        WORM.field_00 = 0;
        WORM.field_04 = 32;
        dat_33706a.field_1a82 = 1;
        dat_33706a.field_190e = 0;
        dat_33706a.field_1912 = 0;
        break;
    case 34:
        sub_1197ab();
        sub_118323();
        dat_33706a.field_188a = 17;
        WORM.field_00 = 0;
        WORM.field_04 = 35;
        sub_13b472(22, sub_118357(dat_33706a.field_1876), 255,
                   dat_33706a.field_1876);
        break;
    case 52:
        sub_118323();
        dat_33706a.field_188a = 17;
        WORM.field_00 = 0;
        WORM.field_04 = 53;
        break;
    case 43:
        if (dat_33706a.field_0fc8[0].field_00 == 0) {
            sub_1197ab();
            sub_118323();
            WORM.field_04 = WORM.field_08;
            WORM.field_00 = 0;
            dat_33706a.field_1946 = 4;
            dat_33706a.field_194a = dat_33706a.field_188a / 3;
            dat_33706a.field_194e = 0;
            sub_13b472(43, sub_118357(dat_33706a.field_1876), 255,
                       dat_33706a.field_1876);
        }
        break;
    case 56:
        if (dat_172224 == 0 && !sub_1197ed()) {
            dat_33706a.field_193a = 1;
            dat_33706a.field_188a = 16;
            sub_12d136(56);
            dat_33706a.field_1b12 = 50;
            dat_33706a.field_19a2 = WORM.field_18;
            dat_33706a.field_19a6 = WORM.field_1c - 0x800;
            dat_33706a.field_19aa = dat_33706a.field_19a2;
            dat_33706a.field_19ae = dat_33706a.field_19a6;
        } else {
            dat_33706a.field_188a = 16;
            dat_33706a.field_199e = 0;
        }
        break;
    case 62:
        sub_13b472(38, sub_118357(dat_33706a.field_1876), 255,
                   dat_33706a.field_1876);
        sub_1339da();
        dat_33706a.field_18ce = 0;
        dat_33706a.field_1a8e = 0;
        dat_33706a.field_1b16 = 1;
        dat_33706a.field_188a = 16;
        dat_33706a.field_19da = 1;
        dat_33706a.field_199e = 1;
        sub_1197ab();
        none = dat_33706a.field_1208[dat_33706a.field_187a * 22 + dat_33706a.field_197e] == 0;
        if (none) {
            worm = dat_33706a.field_1876 & ~3;
            dat_33706a.field_04d8[worm].field_98 = 0;
            dat_33706a.field_04d8[worm + 1].field_98 = 0;
            dat_33706a.field_04d8[worm + 2].field_98 = 0;
            dat_33706a.field_04d8[worm + 3].field_98 = 0;
        }
        sub_118323();
        break;
    }
}

/* 0x11a21b: writes the team's stock of the chosen weapon into its line: "(0)",
 * nothing for no end of it, "(-)" while its reinforcement is still to come, or
 * the number, "+" above 9. It ends in a jump to the epilogue in 0x118413. The
 * original adds the weapon to the team's row before scaling and allocates
 * differently. */
void sub_11a21b(char *text)
{
    int count;

    text += dat_16e08c[dat_33706a.field_197e];
    count = dat_33706a.field_1208[dat_33706a.field_187a * 22 + dat_33706a.field_197e];
    if (count == 0) {
        text[0] = '(';
        text[1] = '0';
        text[2] = ')';
    } else if (count == -1) {
        text[0] = ' ';
        text[1] = ' ';
        text[2] = ' ';
    } else {
        *text++ = '(';
        count = dat_33706a.field_1208[dat_33706a.field_187a * 22 + dat_33706a.field_197e];
        if ((dat_33706a.field_197e == 10
             && dat_171b6c * dat_16dcd3 > dat_33706a.field_1b42)
            || (dat_33706a.field_197e == 11
                && dat_171b68 * dat_16dcd3 > dat_33706a.field_1b42)
            || (dat_33706a.field_197e == 1
                && dat_171b70 * dat_16dcd3 > dat_33706a.field_1b42))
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
        sub_111989(text, dat_1c6a50, n, time);
}

/* 0x11a326: shows a line for 200 ticks (inferred), unless dat_17278c is set. */
void sub_11a326(const char *text)
{
    if (dat_17278c == 0) {
        sub_111915(text, dat_1c6a50);
        dat_3354fc = 200;
    }
}

/* 0x11a349: shows a line, twice as long and with two more settings. While
 * dat_17278c is set only the landscape's line is shown. */
void sub_11a349(char *text)
{
    if (dat_17278c == 0 || text == dat_164322) {
        sub_111915(text, dat_1c6a50);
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
    dat_33706a.field_189a = fuse;
    if (dat_17278c == 0)
        dat_3354fc = -1;
    dat_33706a.field_1b4a = 1;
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
    dat_33706a.field_199a = bounce;
    if (dat_17278c == 0)
        dat_3354fc = -1;
    dat_33706a.field_1b4a = 1;
}

/* 0x11a431: chooses a weapon for the current worm: `weapon` becomes its
 * field_48 and `time` its field_70. With a stock index of 0 or more the line is
 * also kept, with its stock written into it. The line is then shown. The
 * original makes the zeros in two registers and loads and stores the rest in
 * another order. */
void sub_11a431(int time, int weapon, int stock, char *line)
{
    if (weapon != 63)
        dat_33706a.field_193e = 0;
    if (weapon != 56)
        dat_33706a.field_193a = 0;
    dat_33706a.field_19ce = 0;
    dat_33706a.field_1a86 = 0;
    dat_33706a.field_18de = 0;
    dat_33706a.field_197a = 0;
    dat_33706a.field_1b3a = 0;
    dat_33706a.field_18fa = 0;
    dat_33706a.field_1992 = 0;
    dat_33706a.field_192a = 960;
    dat_33706a.field_18c2 = 1;
    dat_33706a.field_18ce = 1;
    WORM.field_70 = time;
    WORM.field_48 = weapon;
    WORM.field_78 = 1;
    if (stock >= 0) {
        dat_33706a.field_197e = stock;
        dat_33706a.field_1982 = line;
        sub_11a21b(line);
    }
    if (dat_33706a.field_1a8a == 0 && dat_17278c == 0) {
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
    sub_11a3d5(dat_33706a.field_199a, dat_164374[1], dat_164374[1] + 25);
    sub_11a38d(dat_33706a.field_189a, dat_164374[1], 15);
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

/* 0x11a5bc: with the worm's field_98 set, 0x11a5a8's weapon. */
void sub_11a5bc(void)
{
    if (WORM.field_98 != 0)
        sub_11a5a8();
    else
        sub_11a431(75, 51, 9, dat_164374[18]);
}

/* 0x11a5f4 */
void sub_11a5f4(void)
{
    sub_11a431(15, 16, 12, dat_164374[4]);
    dat_33706a.field_1896 = 0;
}

/* 0x11a61c */
void sub_11a61c(void)
{
    sub_11a431(15, 20, 13, dat_164374[5]);
}

/* 0x11a638: not before field_1b42 has reached dat_171b68 times dat_16dcd3. */
void sub_11a638(void)
{
    if (dat_171b68 * dat_16dcd3 <= dat_33706a.field_1b42) {
        sub_11a431(0, 22, 11, dat_164374[6]);
        dat_33706a.field_18de = 1;
        dat_33706a.field_1992 = 1;
        dat_33706a.field_191a = 0;
        dat_33706a.field_191e = 0;
        dat_33706a.field_18e2 = dat_33706a.field_1b32 + 640;
        dat_33706a.field_18e6 = dat_33706a.field_1b36 + 320;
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
    dat_33706a.field_190e = 0;
    dat_33706a.field_1912 = 0;
    dat_33706a.field_1896 = 0;
}

/* 0x11a6f7 */
void sub_11a6f7(void)
{
    sub_11a431(30, 34, 7, dat_164374[9]);
}

/* 0x11a70b: with the worm's field_94 set, 0x11a768's weapon. */
void sub_11a70b(void)
{
    if (WORM.field_94 != 0) {
        sub_11a768();
    } else {
        sub_11a3d5(dat_33706a.field_199a, dat_164374[10], dat_164374[10] + 28);
        sub_11a38d(dat_33706a.field_189a, dat_164374[10], 18);
        sub_11a431(30, 36, 3, dat_164374[10]);
    }
}

/* 0x11a768 */
void sub_11a768(void)
{
    sub_11a3d5(dat_33706a.field_199a, dat_164374[11], dat_164374[11] + 28);
    sub_11a38d(dat_33706a.field_189a, dat_164374[11], 18);
    sub_11a431(50, 54, 20, dat_164374[11]);
}

/* 0x11a7b0 */
void sub_11a7b0(void)
{
    sub_11a3d5(dat_33706a.field_199a, dat_164374[12], dat_164374[12] + 28);
    sub_11a38d(dat_33706a.field_189a, dat_164374[12], 18);
    sub_11a431(50, 67, 21, dat_164374[12]);
}

/* 0x11a7ec: not before field_1b42 has reached dat_171b6c times dat_16dcd3. */
void sub_11a7ec(void)
{
    if (dat_171b6c * dat_16dcd3 <= dat_33706a.field_1b42) {
        sub_11a431(30, 38, 10, dat_164374[13]);
        dat_33706a.field_18e2 = dat_33706a.field_1b32 + 640;
        dat_33706a.field_18de = 1;
        dat_33706a.field_18e6 = dat_33706a.field_1b36 + 320;
    }
}

/* 0x11a849: with the worm's field_90 set, 0x11a88a's weapon. */
void sub_11a849(void)
{
    if (WORM.field_90 != 0) {
        sub_11a88a();
    } else {
        sub_11a431(5, 39, 5, dat_164374[14]);
        dat_33706a.field_195e = 0;
    }
}

/* 0x11a88a */
void sub_11a88a(void)
{
    sub_11a431(5, 47, 18, dat_164374[17]);
    dat_33706a.field_195e = 0;
}

/* 0x11a8b2: not before field_1b42 has reached dat_171b70 times dat_16dcd3. */
void sub_11a8b2(void)
{
    if (dat_171b70 * dat_16dcd3 <= dat_33706a.field_1b42) {
        sub_11a431(50, 43, 1, dat_164374[16]);
        dat_33706a.field_18de = 1;
        dat_33706a.field_192a = 0;
        dat_33706a.field_18e2 = dat_33706a.field_1b32 + 640;
        dat_33706a.field_18e6 = dat_33706a.field_1b36 + 336;
    }
}

/* 0x11a919: sets field_193e, which choosing another weapon clears. */
void sub_11a919(void)
{
    dat_33706a.field_193e = 1;
    sub_11a431(0, 63, 15, dat_164374[19]);
}

/* 0x11a93d: the same with field_193a. */
void sub_11a93d(void)
{
    dat_33706a.field_193a = 1;
    sub_11a431(0, 56, 14, dat_164374[20]);
}

/* 0x11a961 */
void sub_11a961(void)
{
    dat_33706a.field_1976 = 4;
    sub_1182c7();
    sub_11a431(0, 20, 16, dat_164374[15]);
    dat_33706a.field_18de = 1;
    dat_33706a.field_18e2 = dat_33706a.field_1b32 + 640;
    dat_33706a.field_197a = 1;
    dat_33706a.field_19ce = 1;
    dat_33706a.field_18e6 = dat_33706a.field_1b36 + 336;
}

/* 0x11a9bf */
void sub_11a9bf(void)
{
    sub_11a431(0, 52, -1, dat_164374[21]);
}

/* 0x11a9d8: chooses what 0x11969a does with field_1a86 at 1, ending the
 * turn's activity. */
void sub_11a9d8(void)
{
    sub_11a431(0, 61, -1, dat_164374[22]);
    dat_33706a.field_1a86 = 1;
}

/* 0x11a9ff: the same with 2, giving up. */
void sub_11a9ff(void)
{
    sub_11a431(0, 61, -1, dat_164374[23]);
    dat_33706a.field_1a86 = 2;
}

/* 0x11aa26: the keys that act on the weapons. While a timed weapon is chosen,
 * keys 1 to 5 set its fuse and the keys of - and = its bounce. F1 to F11 each
 * choose a weapon, and a second weapon when pressed again. At the end
 * field_18de is cleared if the team has none of the weapon in stock. */
void sub_11aa26(void)
{
    dat_33706a.field_1a06 = 0;
    if (WORM.field_48 == 4) {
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
    if (WORM.field_48 == 36) {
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
    if (WORM.field_48 == 54) {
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
    if (WORM.field_48 == 67) {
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
        dat_33706a.field_1b4a = 1;
        dat_33706a.field_1a06 = 0x3b;
        if (dat_33706a.field_1a0a != dat_33706a.field_1a06) {
            if (dat_33706a.field_1a06 == dat_33706a.field_1a0e)
                dat_33706a.field_1a26 ^= 1;
            dat_33706a.field_1a0e = dat_33706a.field_1a06;
            if (dat_33706a.field_1a26 == 0)
                sub_11a51b();
            else
                sub_11a8b2();
        }
    }
    if (dat_342bd8[0x3c] != 0) {
        dat_33706a.field_1b4a = 1;
        dat_33706a.field_1a06 = 0x3c;
        if (dat_33706a.field_1a0a != dat_33706a.field_1a06) {
            if (dat_33706a.field_1a06 == dat_33706a.field_1a0e)
                dat_33706a.field_1a2a ^= 1;
            dat_33706a.field_1a0e = dat_33706a.field_1a06;
            if (dat_33706a.field_1a2a == 0)
                sub_11a52e();
            else
                sub_11a70b();
        }
    }
    if (dat_342bd8[0x3d] != 0) {
        dat_33706a.field_1b4a = 1;
        dat_33706a.field_1a06 = 0x3d;
        if (dat_33706a.field_1a0a != dat_33706a.field_1a06) {
            if (dat_33706a.field_1a06 == dat_33706a.field_1a0e)
                dat_33706a.field_1a2e ^= 1;
            dat_33706a.field_1a0e = dat_33706a.field_1a06;
            if (dat_33706a.field_1a2e == 0)
                sub_11a56f();
            else
                sub_11a849();
        }
    }
    if (dat_342bd8[0x3e] != 0) {
        dat_33706a.field_1b4a = 1;
        dat_33706a.field_1a06 = 0x3e;
        if (dat_33706a.field_1a0a != dat_33706a.field_1a06) {
            if (dat_33706a.field_1a06 == dat_33706a.field_1a0e)
                dat_33706a.field_1a32 ^= 1;
            dat_33706a.field_1a0e = dat_33706a.field_1a06;
            if (dat_33706a.field_1a32 == 0)
                sub_11a6a8();
            else
                sub_11a6f7();
        }
    }
    if (dat_342bd8[0x3f] != 0) {
        dat_33706a.field_1b4a = 1;
        dat_33706a.field_1a06 = 0x3f;
        if (dat_33706a.field_1a0a != dat_33706a.field_1a06) {
            if (dat_33706a.field_1a06 == dat_33706a.field_1a0e)
                dat_33706a.field_1a36 ^= 1;
            dat_33706a.field_1a0e = dat_33706a.field_1a06;
            if (dat_33706a.field_1a36 == 0)
                sub_11a588();
            else
                sub_11a5bc();
        }
    }
    if (dat_342bd8[0x40] != 0) {
        dat_33706a.field_1b4a = 1;
        dat_33706a.field_1a06 = 0x40;
        if (dat_33706a.field_1a0a != dat_33706a.field_1a06) {
            if (dat_33706a.field_1a06 == dat_33706a.field_1a0e)
                dat_33706a.field_1a3a ^= 1;
            dat_33706a.field_1a0e = dat_33706a.field_1a06;
            if (dat_33706a.field_1a3a == 0)
                sub_11a7ec();
            else
                sub_11a638();
        }
    }
    if (dat_342bd8[0x41] != 0) {
        dat_33706a.field_1b4a = 1;
        dat_33706a.field_1a06 = 0x41;
        if (dat_33706a.field_1a0a != dat_33706a.field_1a06) {
            if (dat_33706a.field_1a06 == dat_33706a.field_1a0e)
                dat_33706a.field_1a3e ^= 1;
            dat_33706a.field_1a0e = dat_33706a.field_1a06;
            if (dat_33706a.field_1a3e == 0)
                sub_11a5f4();
            else
                sub_11a61c();
        }
    }
    if (dat_342bd8[0x42] != 0) {
        dat_33706a.field_1b4a = 1;
        dat_33706a.field_1a06 = 0x42;
        if (dat_33706a.field_1a0a != dat_33706a.field_1a06) {
            if (dat_33706a.field_1a06 == dat_33706a.field_1a0e)
                dat_33706a.field_1a42 ^= 1;
            dat_33706a.field_1a0e = dat_33706a.field_1a06;
            if (dat_33706a.field_1a42 == 0)
                sub_11a919();
            else
                sub_11a93d();
        }
    }
    if (dat_342bd8[0x43] != 0) {
        dat_33706a.field_1b4a = 1;
        dat_33706a.field_1a06 = 0x43;
        if (dat_33706a.field_1a0a != dat_33706a.field_1a06) {
            if (dat_33706a.field_1a06 == dat_33706a.field_1a0e)
                dat_33706a.field_1a46 ^= 1;
            dat_33706a.field_1a0e = dat_33706a.field_1a06;
            if (dat_33706a.field_1a46 == 0)
                sub_11a961();
            else
                sub_11a9d8();
        }
    }
    if (dat_342bd8[0x44] != 0) {
        dat_33706a.field_1b4a = 1;
        dat_33706a.field_1a06 = 0x44;
        if (dat_33706a.field_1a0a != dat_33706a.field_1a06) {
            if (dat_33706a.field_1a06 == dat_33706a.field_1a0e)
                dat_33706a.field_1a4a ^= 1;
            dat_33706a.field_1a0e = dat_33706a.field_1a06;
            if (dat_33706a.field_1a4a == 0)
                sub_11a6c8();
            else
                sub_11a9ff();
        }
    }
    if (dat_342bd8[0x57] != 0) {
        dat_33706a.field_1b4a = 1;
        dat_33706a.field_1a06 = 0x57;
        if (dat_33706a.field_1a0a != dat_33706a.field_1a06) {
            if (dat_33706a.field_1a06 == dat_33706a.field_1a0e)
                dat_33706a.field_1a4e ^= 1;
            dat_33706a.field_1a0e = dat_33706a.field_1a06;
            if (dat_33706a.field_1a4e == 0)
                sub_11a9bf();
            else
                sub_11a7b0();
        }
    }
    if (dat_33706a.field_1208[dat_33706a.field_187a * 22 + dat_33706a.field_197e] == 0)
        dat_33706a.field_18de = 0;
    dat_33706a.field_1a0a = dat_33706a.field_1a06;
}

/* 0x11b1ae: while the worm's field_3c is 66: lifts it by 8 pixels if it is
 * blocked both 4 and 8 pixels up (inferred), and sets it off to the side its
 * field_30 says, upwards, with a sound. Only the distance of the final jump,
 * to the call and what follows it in 0x11969a, differs. */
void sub_11b1ae(int worm)
{
    dat_33706a.field_18c2 = 1;
    if (dat_33706a.field_04d8[worm].field_3c == 66) {
        if (sub_12a374(worm, dat_33706a.field_04d8[worm].field_18 / 512,
                       dat_33706a.field_04d8[worm].field_1c / 512 - 4) == 0
            && sub_12a374(worm, dat_33706a.field_04d8[worm].field_18 / 512,
                          dat_33706a.field_04d8[worm].field_1c / 512 - 8) == 0)
            dat_33706a.field_04d8[worm].field_1c -= 0x800;
        if (dat_33706a.field_04d8[worm].field_30 == 0)
            dat_33706a.field_04d8[worm].field_30 = -1;
        dat_33706a.field_04d8[worm].field_34 =
            dat_33706a.field_04d8[worm].field_30;
        dat_33706a.field_04d8[worm].field_10 =
            dat_33706a.field_04d8[worm].field_30 * 486;
        dat_33706a.field_04d8[worm].field_14 = -1023;
        dat_33706a.field_04d8[worm].field_40 = 1;
        sub_13b472(sub_128021(0, 1) + 32, sub_118357(worm), 255, worm);
    }
}

/* 0x11b2bb: after a step: if the cell map has another worm's bit ahead of this
 * one, at its height, one cell on, or 8 pixels up and one cell on: unless the
 * two face the same way (a field_30 of 0 counting as -1) or the spot 3 pixels
 * up and four steps on is solid or off the landscape, moves this worm to a
 * whole pixel and answers -0x10000; else answers -0x20001 if the other worm is
 * not below. Then, if 0x12a374 holds here but not 8 pixels up, it moves the
 * worm 4 pixels up. Returns `result` where no case changes it. The original
 * makes the solid test's 1 or 0 before testing it, and its frame and register
 * allocation differ; ours is 33 bytes shorter. */
int sub_11b2bb(int result, int worm)
{
    int x, y, direction, mask, found, other;

    x = dat_33706a.field_04d8[worm].field_18 / 512;
    y = dat_33706a.field_04d8[worm].field_1c / 512;
    direction = dat_33706a.field_04d8[worm].field_30 > 0 ? 1 : -1;
    dat_33706a.field_1864 = (1 << worm) ^ 0xffff;
    mask = dat_33706a.field_1864;
    found = mask & (dat_196350[y / 2][x / 2]
                    | dat_196350[y / 2][x / 2 + direction * 2]);
    found |= mask & dat_196350[(y - 8) / 2][x / 2 + direction * 2];
    if (found != 0) {
        for (other = 0; (found & 1) == 0 && other++ < 16;)
            found >>= 1;
        dat_33706a.field_1864 = 0;
        if ((dat_33706a.field_04d8[worm].field_30
                 == dat_33706a.field_04d8[other].field_30
             || (dat_33706a.field_04d8[other].field_30 == 0 && direction == -1))
            && !SOLID(dat_33706a.field_04d8[worm].field_30 * 4 + x, y - 3)) {
            dat_33706a.field_04d8[worm].field_1c = y << 9;
            result = -0x10000;
        } else if (dat_33706a.field_04d8[other].field_1c / 512 <= y) {
            result = -0x20001;
        }
        dat_33706a.field_1864 = mask;
        if (sub_12a374(worm, x, y) != 0 && result > -0x20000
            && sub_12a374(worm, x, y - 8) == 0) {
            dat_33706a.field_04d8[worm].field_1c = (y - 4) << 9;
            dat_33706a.field_04d8[worm].field_14 = 0;
        }
    }
    return result;
}

/* 0x11b566: one step of a worm that walks, in `direction` (inferred). Nothing
 * happens while field_18ce and field_1b46 are 0, unless its field_48 is 11 or
 * 51. */
void sub_11b566(int worm, int direction)
{
    int x, y, result, out0, out1;

    if (dat_33706a.field_18ce != 0 || dat_33706a.field_04d8[worm].field_48 == 11
        || dat_33706a.field_04d8[worm].field_48 == 51
        || dat_33706a.field_1b46 != 0) {
        dat_33706a.field_18c2 = 1;
        x = dat_33706a.field_04d8[worm].field_18 / 512;
        y = dat_33706a.field_04d8[worm].field_1c / 512;
        result = sub_12a346(worm, x, y, &out0, &out1, direction);
        if (worm == dat_33706a.field_1876)
            result = sub_11b2bb(result, worm);
        if (result > -0x20000
            || direction != dat_33706a.field_04d8[worm].field_30) {
            dat_33706a.field_04d8[worm].field_34 =
                dat_33706a.field_04d8[worm].field_30;
            if (direction != dat_33706a.field_04d8[worm].field_30)
                dat_33706a.field_19f6 = 4;
            if (dat_33706a.field_19f6 != 0) {
                dat_33706a.field_19f6--;
                dat_33706a.field_04d8[worm].field_00 = 0;
            } else {
                dat_33706a.field_04d8[worm].field_28 = direction * 176;
            }
            dat_33706a.field_04d8[worm].field_50 = 1;
            dat_33706a.field_04d8[worm].field_30 = direction;
        }
        if (result <= -0x20000) {
            dat_33706a.field_04d8[worm].field_20 =
                dat_33706a.field_04d8[worm].field_18;
            dat_33706a.field_04d8[worm].field_24 =
                dat_33706a.field_04d8[worm].field_1c;
        }
    }
}

/* 0x11b6b2: with the right weapon and field_188a at 16, the keys of the up and
 * down arrows (by their scan codes, 0x48 and 0x50) move field_1896 one step
 * within -64 and 64. For weapons 16 and 31 the step then becomes 32, wrapping,
 * with a pause of 8 ticks. */
void sub_11b6b2(void)
{
    int turn;

    if (dat_33706a.field_1906 != 0)
        dat_33706a.field_1906--;
    if (dat_33706a.field_1906 == 0 && dat_33706a.field_1926 == 0
        && dat_33706a.field_188a == 16 && dat_33706a.field_18de == 0
        && (WORM.field_48 == 0 || WORM.field_48 == 4 || WORM.field_48 == 36
            || WORM.field_48 == 67 || WORM.field_48 == 11
            || WORM.field_48 == 54 || WORM.field_48 == 16
            || WORM.field_48 == 31 || WORM.field_48 == 39
            || WORM.field_48 == 47 || WORM.field_48 == 43
            || WORM.field_48 == 6 || WORM.field_48 == 56)) {
        turn = 0;
        if (dat_342bd8[0x48] != 0 && dat_33706a.field_1896 < 64) {
            turn = 1;
            dat_33706a.field_18c2 = 1;
            dat_33706a.field_1896++;
            sub_1182c7();
            WORM.field_78 = 1;
        }
        if (dat_342bd8[0x50] != 0 && dat_33706a.field_1896 > -64) {
            dat_33706a.field_18c2 = 1;
            dat_33706a.field_1896--;
            sub_1182c7();
            turn = -1;
            WORM.field_78 = 1;
        }
        if (WORM.field_48 == 16) {
            dat_33706a.field_1906 = 8;
            if (turn > 0) {
                if (dat_33706a.field_1896-- < 32)
                    dat_33706a.field_1896 += 32;
            }
            if (turn < 0) {
                if (dat_33706a.field_1896++ > -32)
                    dat_33706a.field_1896 -= 32;
            }
        } else if (WORM.field_48 == 31) {
            dat_33706a.field_1906 = 8;
            if (turn > 0) {
                if (dat_33706a.field_1896-- < 64)
                    dat_33706a.field_1896 += 32;
            }
            if (turn < 0) {
                if (dat_33706a.field_1896++ > -64)
                    dat_33706a.field_1896 -= 32;
            }
        }
    }
}

/* 0x11b8a1: while field_18da is set, the key of scan code 0x39 sets field_1a66,
 * unless field_1a02 is set. At field_18da 1 it ends what the current worm is
 * doing (inferred): moves it to the animation 41 entries on, or for weapon 20
 * to none, and nudges it as field_1902 says. */
void sub_11b8a1(void)
{
    if (dat_33706a.field_18da == 0)
        return;
    if (dat_342bd8[0x39] != 0 && dat_33706a.field_1a02 == 0)
        dat_33706a.field_1a66 = 1;
    if (dat_33706a.field_18da != 1)
        return;
    WORM.field_78 = 1;
    if (WORM.field_48 == 20) {
        WORM.field_04 = 0;
        WORM.field_00 = 0;
        WORM.field_9c = 0;
        WORM.field_a0 = 0;
    } else {
        WORM.field_04 = WORM.field_04 + 41;
        WORM.field_00 = dat_16e1dc[WORM.field_04].field_00 << 4;
        WORM.field_9c = dat_16e1dc[WORM.field_04].field_0c;
        WORM.field_a0 = dat_16e1dc[WORM.field_04].field_10;
    }
    dat_33706a.field_188a = 16;
    dat_33706a.field_18da = 0;
    dat_33706a.field_18fe = 0;
    dat_33706a.field_18ce = 0;
    dat_33706a.field_1b12 = 50;
    if (dat_33706a.field_1902 != 0) {
        if (WORM.field_48 == 20) {
            WORM.field_1c -= 0x200;
            WORM.field_18 += WORM.field_30 << 10;
        } else if (dat_33706a.field_1902 >= 0) {
            WORM.field_1c -= 0x600;
        }
    }
}

/* 0x11ba43: whether the landscape is solid anywhere on a diagonal of 8 pixels
 * about the point at a quarter of field_18e2 and field_18e6. The original ends
 * in a jump to the epilogue in 0x118413 and multiplies the row each time, where
 * ours strength-reduces it. */
int sub_11ba43(void)
{
    int x, y, end, found;

    x = dat_33706a.field_18e2 / 4 - 2;
    y = dat_33706a.field_18e6 / 4 - 2;
    found = 0;
    for (end = y + 8; y < end && !found; y++, x++) {
        if (y >= 0)
            found = SOLID(x, y);
    }
    return found;
}

/* 0x11bafe: one tick of weapon 22, the teleport: runs the countdowns field_191a
 * and field_191e, and starts it once the team has one in stock, dat_3354e0 is
 * set and the point chosen is clear. Only the end differs: the original jumps
 * to the epilogue in 0x118e53, and ours keeps one of its own. */
void sub_11bafe(void)
{
    if (dat_33706a.field_191a != 0) {
        if (--dat_33706a.field_191a == 0)
            WORM.field_04 = 23;
        else if (dat_33706a.field_191a == 12)
            sub_13b472(18, sub_118357(dat_33706a.field_1876), 255,
                       dat_33706a.field_1876);
    }
    if (dat_33706a.field_191e != 0 && --dat_33706a.field_191e == 0) {
        WORM.field_04 = 24;
        WORM.field_14 = 0x300;
        dat_33706a.field_18ce = 0;
        dat_33706a.field_1b12 = 1600;
        sub_13b472(18, sub_118357(dat_33706a.field_1876), 255,
                   dat_33706a.field_1876);
    }
    if (dat_33706a.field_19da == 0
        && dat_33706a.field_1208[dat_33706a.field_1876 / 4 * 22
                                 + dat_33706a.field_197e] != 0
        && dat_3354e0 != 0 && dat_3354e8 == 0 && dat_16dd67 == 0
        && WORM.field_48 == 22 && !sub_11ba43()) {
        dat_33706a.field_19da = 1;
        sub_119612();
        sub_118323();
        sub_1182c7();
        dat_33706a.field_188a = 17;
        dat_33706a.field_199e = 1;
        dat_33706a.field_18de = 0;
        dat_33706a.field_189e = 500;
        WORM.field_00 = 0;
        WORM.field_04 = 0;
        WORM.field_84 = 1;
        WORM.field_00 = 0;
        dat_33706a.field_191a = 75;
        sub_119661();
        sub_11a21b(dat_33706a.field_1982);
        sub_11a326(dat_33706a.field_1982);
        sub_13b472(49, sub_118357(dat_33706a.field_1876), 255,
                   dat_33706a.field_1876);
    }
}

/* 0x11bd19: the same for weapon 38, after the countdown field_1922. Only where
 * it ends differs: the original jumps to the epilogue in 0x118e53, ours to
 * 0x11bafe's. */
void sub_11bd19(void)
{
    if (dat_33706a.field_1922 != 0 && --dat_33706a.field_1922 == 0) {
        dat_33706a.field_18ce = 0;
        sub_12b62c();
    }
    if (dat_33706a.field_19da == 0 && dat_3354e0 != 0 && dat_3354e8 == 0
        && dat_16dd67 == 0 && WORM.field_48 == 38
        && dat_33706a.field_1208[dat_33706a.field_1876 / 4 * 22
                                 + dat_33706a.field_197e] != 0) {
        dat_33706a.field_19da = 1;
        sub_13b472(66, sub_118357(dat_33706a.field_1876), 255,
                   dat_33706a.field_1876);
        sub_1182c7();
        dat_33706a.field_199e = 1;
        dat_33706a.field_188a = 16;
        dat_33706a.field_18de = 0;
        dat_33706a.field_189e = 500;
        dat_33706a.field_1922 = 1;
        dat_33706a.field_19d6 = 1;
        WORM.field_00 = 0;
        sub_119661();
        sub_11a21b(dat_33706a.field_1982);
        sub_11a326(dat_33706a.field_1982);
        sub_118323();
    }
}

/* 0x11be4d: with weapon 43 and field_18de set, once dat_3354e0 is: takes the
 * point at a quarter of field_18e2 and field_18e6 as the target (inferred). */
void sub_11be4d(void)
{
    if (dat_3354e0 != 0 && dat_3354e8 == 0 && WORM.field_48 == 43
        && dat_33706a.field_18de != 0) {
        sub_119612();
        sub_1182c7();
        dat_33706a.field_188a = 16;
        dat_33706a.field_1932 = 1;
        dat_33706a.field_192a = dat_33706a.field_18e2 / 4;
        dat_33706a.field_192e = dat_33706a.field_18e6 / 4 - 2;
        dat_33706a.field_189e = 500;
        dat_33706a.field_18de = 0;
    }
}

/* 0x11beed: moves a three-way blink on: clears field_60 of every worm, or sets
 * it, or sets it for all but the current worm's team, and waits 12 ticks. */
void sub_11beed(void)
{
    int i, first;

    dat_33706a.field_1a7a = (dat_33706a.field_1a7a + 1) % 3;
    if (dat_33706a.field_1a7a == 0) {
        for (i = 0; i < 16; i++)
            dat_33706a.field_04d8[i].field_60 = 0;
    } else if (dat_33706a.field_1a7a == 1) {
        for (i = 0; i < 16; i++)
            dat_33706a.field_04d8[i].field_60 = 1;
        first = dat_33706a.field_1876 & ~3;
        for (i = first; i < first + 4; i++)
            dat_33706a.field_04d8[i].field_60 = 0;
    } else if (dat_33706a.field_1a7a == 2) {
        for (i = 0; i < 16; i++)
            dat_33706a.field_04d8[i].field_60 = 1;
    }
    dat_33706a.field_1b12 = 12;
}

/* 0x11bfa1: one tick of the current worm's turn under the player's hands: the
 * clock and the countdowns, the keys that move, aim, fire, jump (Enter) and
 * pass the view on (Alt with M, inferred). The original has three of the
 * constants it stores in EDX or EAX where ours takes another register. */
void sub_11bfa1(void)
{
    int worm, sound, team, i;

    if ((dat_33706a.field_1872 == 0 && dat_33706a.field_1b12 == 0
         && dat_33706a.field_1a7e != 0)
        || (dat_33706a.field_18ce == 0 && dat_33706a.field_1b12 == 0))
        sub_119182();
    if (dat_33706a.field_1872 != 0 && dat_33706a.field_1872 <= 300
        && dat_33706a.field_1872 % 50 == 0 && dat_33706a.field_199e == 0)
        sub_13b472(30, sub_118357(dat_33706a.field_1876), 255,
                   dat_33706a.field_1876);
    worm = dat_33706a.field_1876;
    if (dat_33706a.field_04d8[worm].field_3c != 0)
        sub_11b1ae(worm);
    if (dat_33706a.field_1b46 != 0) {
        dat_33706a.field_18ce = 1;
        dat_33706a.field_1b16 = 0;
        dat_342bd8[0x39] = 0;
        dat_172208 = 1;
        if (--dat_33706a.field_1b46 == 0) {
            dat_33706a.field_18ce = 0;
            dat_33706a.field_1b16 = 1;
        }
    }
    if (dat_33706a.field_1b16 == 0) {
        dat_33706a.field_18c2 = 0;
        if (dat_33706a.field_1872 == 0 && dat_33706a.field_1b12 == 0
            && dat_33706a.field_1a7e == 0) {
            dat_33706a.field_199e = 1;
            dat_33706a.field_1b16 = 1;
            sub_11a30c(dat_16414c, 0, 50);
            dat_33706a.field_1a7e = 1;
            dat_33706a.field_1b12 = 50;
            dat_33706a.field_197a = 0;
            sub_13b472(45, sub_118357(dat_33706a.field_1876), 255,
                       dat_33706a.field_1876);
        }
        if (dat_1719c0 == 70)
            dat_33706a.field_1872 = 3549;
        sub_11b8a1();
        sub_11bafe();
        sub_11bd19();
        sub_11be4d();
        if (dat_33706a.field_193e == 1
            && dat_33706a.field_1208[dat_33706a.field_187a * 22
                                     + dat_33706a.field_197e] != 0)
            sub_134a2f();
        if (dat_342bd8[0x53] != 0 && dat_33706a.field_1b12 == 0)
            sub_11beed();
        if (dat_342bd8[0x39] == 0)
            dat_33706a.field_1a02 = 0;
        if (dat_342bd8[0x2e] != 0)
            sub_119612();
        if (dat_33706a.field_04d8[worm].field_48 == 38
            || dat_33706a.field_04d8[worm].field_48 == 22)
            dat_342bd8[0x39] = 0;
        if (dat_33706a.field_04d8[worm].field_04 == 15
            || (dat_33706a.field_04d8[worm].field_04 == 0
                && dat_33706a.field_04d8[worm].field_3c == 0)) {
            if (dat_33706a.field_18ce != 0 && dat_33706a.field_1872 > 150
                && dat_33706a.field_189e-- <= 0
                && dat_33706a.field_04d8[worm].field_3c == 0) {
                dat_33706a.field_04d8[worm].field_00 = 0;
                dat_33706a.field_04d8[worm].field_04 = 15;
                dat_33706a.field_189e = 500;
            }
            if (dat_342bd8[0x39] != 0 && dat_33706a.field_1a86 != 0)
                sub_11969a();
            if (dat_342bd8[0x39] != 0)
                sub_1182c7();
            if (dat_342bd8[0x39] != 0
                && dat_33706a.field_04d8[worm].field_30 != 0
                && dat_33706a.field_18ce != 0
                && (dat_33706a.field_1208[worm / 4 * 22 + dat_33706a.field_197e]
                        != 0
                    || dat_33706a.field_04d8[worm].field_48 == 52
                    || dat_33706a.field_1a9a != 0)
                && dat_33706a.field_197a == 0 && dat_33706a.field_1872 > 2
                && dat_33706a.field_191a == 0 && dat_33706a.field_191e == 0
                && abs(dat_33706a.field_04d8[worm].field_14) < 256) {
                WORM.field_78 = 1;
                dat_33706a.field_1a02 = 1;
                dat_33706a.field_199e = 1;
                if (dat_33706a.field_04d8[worm].field_48 == 43) {
                    if (dat_33706a.field_192a != 0) {
                        dat_33706a.field_18c2 = 1;
                        dat_33706a.field_1b12 = 50;
                        dat_33706a.field_188a += 2;
                    } else {
                        dat_33706a.field_199e = 0;
                    }
                } else {
                    dat_33706a.field_18c2 = 1;
                    dat_33706a.field_1b12 = 50;
                    if (dat_33706a.field_188a == 16
                        && (dat_33706a.field_04d8[worm].field_48 == 0
                            || dat_33706a.field_04d8[worm].field_48 == 43
                            || dat_33706a.field_04d8[worm].field_48 == 4
                            || dat_33706a.field_04d8[worm].field_48 == 36
                            || dat_33706a.field_04d8[worm].field_48 == 67
                            || dat_33706a.field_04d8[worm].field_48 == 54)) {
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
                        sub_13b472(sound, sub_118357(dat_33706a.field_1876), 255,
                                   dat_33706a.field_1876);
                    }
                    dat_33706a.field_188a += 2;
                    if (dat_33706a.field_04d8[worm].field_48 == 6
                        || dat_33706a.field_04d8[worm].field_48 == 34
                        || dat_33706a.field_04d8[worm].field_48 == 25
                        || dat_33706a.field_04d8[worm].field_48 == 31
                        || dat_33706a.field_04d8[worm].field_48 == 51
                        || dat_33706a.field_04d8[worm].field_48 == 47
                        || dat_33706a.field_04d8[worm].field_48 == 52
                        || dat_33706a.field_04d8[worm].field_48 == 16
                        || dat_33706a.field_04d8[worm].field_48 == 20
                        || dat_33706a.field_04d8[worm].field_48 == 56
                        || dat_33706a.field_04d8[worm].field_48 == 62
                        || dat_33706a.field_04d8[worm].field_48 == 39) {
                        dat_33706a.field_188a = 17;
                        dat_342bd8[0x39] = 0;
                    }
                }
            }
            if (dat_33706a.field_193e != 0) {
                dat_33706a.field_188a = 16;
                dat_342bd8[0x39] = 0;
                dat_33706a.field_199e = 0;
            } else if ((dat_33706a.field_19da == 0 && dat_33706a.field_188a != 16
                        && dat_342bd8[0x39] == 0)
                       || dat_33706a.field_188a > 150) {
                sub_11994a();
                dat_342bd8[0x1c] = 0;
            }
            if (dat_33706a.field_18ce != 0
                && (dat_33706a.field_1b4a == 0 || dat_33706a.field_1b46 == 0)) {
                sub_11b6b2();
                if (dat_33706a.field_1a9e == 0 && dat_33706a.field_188a == 16)
                    sub_11aa26();
            }
            dat_33706a.field_04d8[worm].field_28 = 0;
            dat_33706a.field_04d8[worm].field_50 = 0;
            if (dat_342bd8[0x4b] != 0 || dat_342bd8[0x4d] != 0)
                dat_33706a.field_19fa = 1;
            if (dat_33706a.field_04d8[worm].field_14 <= 0x200
                && dat_33706a.field_04d8[worm].field_14 >= 0
                && dat_33706a.field_18ce != 0 && dat_33706a.field_1872 != 0
                && dat_33706a.field_1a02 == 0 && dat_33706a.field_191a == 0
                && dat_33706a.field_191e == 0 && dat_33706a.field_18de == 0) {
                if (dat_342bd8[0x4b] != 0
                    && dat_33706a.field_04d8[worm].field_3c == 0)
                    sub_11b566(worm, -1);
                if (dat_342bd8[0x4d] != 0
                    && dat_33706a.field_04d8[worm].field_3c == 0)
                    sub_11b566(worm, 1);
                if (dat_342bd8[0x1c] != 0
                    && dat_33706a.field_04d8[worm].field_14 == 0
                    && dat_33706a.field_04d8[worm].field_3c == 0
                    && dat_33706a.field_04d8[worm].field_38 == 0
                    && sub_12a374(worm,
                                  dat_33706a.field_04d8[worm].field_18 / 512,
                                  dat_33706a.field_04d8[worm].field_1c / 512 + 1)
                           != 0
                    && dat_342bd8[0x39] == 0) {
                    dat_33706a.field_19fe = 0;
                    dat_33706a.field_18c2 = 1;
                    dat_33706a.field_04d8[worm].field_3c = 0x92;
                    dat_33706a.field_04d8[worm].field_28 = 0;
                    sub_1182c7();
                }
                dat_33706a.field_1864 = 0xffff;
            }
            if (dat_171b7c != 0 && dat_33706a.field_1b4a == 0
                && dat_342bd8[0x38] != 0 && dat_342bd8[0x32] != 0
                && dat_16f6d4 == 0 && dat_1726d4 == 0) {
                team = dat_33706a.field_187a;
                i = 0;
                do {
                    sub_118bed();
                    WORM.field_84 = 0;
                } while (team != dat_33706a.field_187a && i++ < 16);
                dat_33706a.field_18c2 = 0;
                sub_119612();
                dat_16f6d4 = 25;
            }
        }
        if (dat_33706a.field_18c2 != 0) {
            if (dat_33706a.field_1b46 != 0)
                dat_172250 = 25;
            dat_33706a.field_1b4a = 1;
            dat_33706a.field_04d8[worm].field_84 = 1;
            dat_33706a.field_189e = 500;
            if (dat_33706a.field_04d8[worm].field_04 == 15) {
                dat_33706a.field_04d8[worm].field_04 = 0;
                dat_33706a.field_04d8[worm].field_00 = 0;
            }
        }
        if (dat_16f6d4 != 0)
            dat_16f6d4--;
    } else {
        WORM.field_50 = 0;
    }
}

/* 0x11c78b: a worm that was thrown (field_38 set, moving sideways) hits
 * another whose cell is its own, two to a side or four up in the cell map: if
 * that one is at rest it is sent flying at the same speed, with a sound.
 * Returns whether it met one. */
int sub_11c78b(int worm)
{
    uint16_t (*row)[480];
    int column, found, other, hit;

    hit = 0;
    if (dat_33706a.field_18fa == 0 && dat_33706a.field_04d8[worm].field_38 != 0
        && dat_33706a.field_04d8[worm].field_10 != 0) {
        dat_33706a.field_1864 = (1 << worm) ^ 0xffff;
        row = &dat_196350[dat_33706a.field_04d8[worm].field_1c / 512 / 2];
        column = dat_33706a.field_04d8[worm].field_18 / 512 / 2;
        found = (row[0][column] & dat_33706a.field_1864) | (row[0][column - 2] & dat_33706a.field_1864)
                | (row[-4][column] & dat_33706a.field_1864) | (row[0][column + 2] & dat_33706a.field_1864);
        if (found != 0) {
            other = 0;
            while ((found & 1) == 0) {
                if (other++ >= 16)
                    break;
                found >>= 1;
            }
            hit = 1;
            if (dat_33706a.field_04d8[other].field_10 == 0
                && dat_33706a.field_04d8[other].field_14 == 0
                && dat_33706a.field_04d8[other].field_04 == 0) {
                dat_33706a.field_04d8[other].field_10 =
                    dat_33706a.field_04d8[worm].field_10;
                dat_33706a.field_04d8[other].field_14 = 0;
                dat_33706a.field_04d8[other].field_38 = 1;
                dat_33706a.field_04d8[other].field_3c = 0;
                if (dat_33706a.field_04d8[worm].field_10 > 0)
                    dat_33706a.field_04d8[other].field_30 = 1;
                else
                    dat_33706a.field_04d8[other].field_30 = -1;
                dat_33706a.field_04d8[other].field_34 =
                    dat_33706a.field_04d8[other].field_30;
                sub_13b472(sub_128021(0, 2) + 6, sub_118357(worm), 255, worm);
            }
        }
    }
    return hit;
}

/* 0x11c928 */
void sub_11c928(int worm)
{
    dat_33706a.field_04d8[worm].field_40 = 0;
    dat_33706a.field_04d8[worm].field_00 = 0;
    dat_33706a.field_04d8[worm].field_78 = 1;
    dat_33706a.field_04d8[worm].field_04 = 0;
    dat_33706a.field_04d8[worm].field_3c = 0;
    dat_33706a.field_04d8[worm].field_10 = 0;
}

/* 0x11c95e */
void sub_11c95e(int worm)
{
    dat_33706a.field_04d8[worm].field_04 = 30;
    dat_33706a.field_04d8[worm].field_00 = 0;
    dat_33706a.field_04d8[worm].field_10 = 0;
}

/* 0x11c982 */
void sub_11c982(int worm)
{
    dat_33706a.field_04d8[worm].field_38 = 0;
    dat_33706a.field_04d8[worm].field_10 = 0;
    dat_33706a.field_04d8[worm].field_14 = 0;
    dat_33706a.field_04d8[worm].field_2c = 0;
    dat_33706a.field_04d8[worm].field_04 = 12;
    dat_33706a.field_04d8[worm].field_00 = 0;
}

/* 0x11c9b8 */
void sub_11c9b8(int worm)
{
    dat_33706a.field_04d8[worm].field_10 = 0;
    dat_33706a.field_04d8[worm].field_14 = 0;
    dat_33706a.field_04d8[worm].field_3c = 0;
    dat_33706a.field_04d8[worm].field_04 = 14;
    dat_33706a.field_04d8[worm].field_00 = 0;
    sub_13b472(25, sub_118357(worm), 255, worm);
}

/* 0x11ca06 */
void sub_11ca06(int worm)
{
    dat_33706a.field_04d8[worm].field_10 = 0;
    dat_33706a.field_04d8[worm].field_14 = 0;
    dat_33706a.field_04d8[worm].field_38 = 0;
    dat_33706a.field_04d8[worm].field_04 = 13;
    dat_33706a.field_04d8[worm].field_00 = 0;
    sub_13b472(20, sub_118357(worm), 255, worm);
}

/* 0x11ca4c: what a flying worm at (x, y) in pixels does about the landscape:
 * it grunts when it starts up against a ceiling, bounces off a wall, and with
 * `landed` set comes down, leaving its body drawn into the landscape if it was
 * thrown and is slow. It then stops or slows the slides. The abs() around a
 * comparison is the original's. The original allocates the landscape tests'
 * registers differently and is 3 bytes longer. */
void sub_11ca4c(int worm, int landed, int x, int y)
{
    int bounced, column;

    sub_11c78b(worm);
    bounced = 0;
    dat_33706a.field_1864 = 0;
    if (SOLID(x, y - 8) && dat_33706a.field_04d8[worm].field_14 < 0) {
        if (dat_33706a.field_19de == 0)
            dat_33706a.field_04d8[worm].field_14 =
                -dat_33706a.field_04d8[worm].field_14;
        if (abs(dat_33706a.field_04d8[worm].field_14 > 64))
            sub_13b472(sub_128021(0, 2) + 3, sub_118357(worm), 255, worm);
    }
    if ((SOLID(x - 3, y - 4)
         && dat_33706a.field_04d8[worm].field_10 < 0)
        || (SOLID(x + 4, y - 4)
            && dat_33706a.field_04d8[worm].field_10 > 0)) {
        bounced = 1;
        dat_33706a.field_04d8[worm].field_10 =
            dat_33706a.field_04d8[worm].field_10 * -60 / 100;
        dat_33706a.field_04d8[worm].field_18 =
            (dat_33706a.field_04d8[worm].field_18 & 0x1ff) | (x << 9);
        if (dat_33706a.field_04d8[worm].field_38 != 0) {
            dat_33706a.field_04d8[worm].field_30 =
                -dat_33706a.field_04d8[worm].field_30;
            dat_33706a.field_04d8[worm].field_34 =
                dat_33706a.field_04d8[worm].field_30;
        }
    }
    if (landed != 0) {
        bounced = 1;
        if (dat_33706a.field_04d8[worm].field_3c != 0
            && dat_33706a.field_04d8[worm].field_14 > 0x600)
            sub_11c9b8(worm);
        if (dat_33706a.field_04d8[worm].field_38 != 0) {
            if (dat_33706a.field_04d8[worm].field_30 > 0)
                column = dat_33706a.field_04d8[worm].field_20 / 512 - 13
                         - dat_33706a.field_04d8[worm].field_9c;
            else
                column = dat_33706a.field_04d8[worm].field_9c
                         + (dat_33706a.field_04d8[worm].field_20 / 512 - 3);
            sub_12f526(dat_33706a.field_04d8[worm].field_a4, dat_2addb0, column,
                       dat_33706a.field_04d8[worm].field_a0
                           + (dat_33706a.field_04d8[worm].field_24 / 512 - 12),
                       16, 16, 320, 960);
            if (abs(dat_33706a.field_04d8[worm].field_10) < 256
                && dat_33706a.field_04d8[worm].field_14 > 0x700) {
                sub_11ca06(worm);
            } else {
                if (dat_33706a.field_04d8[worm].field_14 > 0x200)
                    sub_13b472(sub_128021(0, 2) + 3, sub_118357(worm), 255,
                               worm);
                if (dat_16ddb3 != 0)
                    dat_33706a.field_04d8[worm].field_44 = 1;
            }
        }
        if (dat_33706a.field_04d8[worm].field_04 == 29)
            sub_11c95e(worm);
        dat_33706a.field_04d8[worm].field_14 = 0;
        dat_33706a.field_04d8[worm].field_1c =
            (dat_33706a.field_04d8[worm].field_1c & 0x1ff) | (y << 9);
    }
    if (dat_33706a.field_04d8[worm].field_3c != 0) {
        if (dat_33706a.field_04d8[worm].field_10 == 0
            || dat_33706a.field_04d8[worm].field_14 == 0)
            dat_33706a.field_19fe++;
        if ((abs(dat_33706a.field_04d8[worm].field_10) < 0x380
             && dat_33706a.field_04d8[worm].field_14 == 0)
            || dat_33706a.field_19fe > 4)
            sub_11c928(worm);
    }
    if (dat_33706a.field_04d8[worm].field_38 != 0) {
        if ((SOLID(x, y) || SOLID(x, y + 1) || bounced != 0)
            && abs(dat_33706a.field_04d8[worm].field_10) < 102
            && abs(dat_33706a.field_04d8[worm].field_14) < 102)
            sub_11c982(worm);
    }
    if (dat_33706a.field_04d8[worm].field_14 == 0)
        dat_33706a.field_04d8[worm].field_10 =
            dat_33706a.field_04d8[worm].field_10 * dat_33706a.field_1956 / 256;
}

/* 0x11cfe9: one tick of the worms' movement. One worm a tick, in turn, falls
 * if nothing is under it, and the current one if it is at rest. Then every worm
 * that is moving moves: it is lifted out of the landscape, falls, flies by
 * 0x12a406 or 0x12b02a, and is taken out if it has left the landscape. Ours
 * keeps the cell half of the test after the mask is cleared, a 0, in a 4 bytes
 * larger frame, and loads the operands of two tests in the other order. */
void sub_11cfe9(void)
{
    int worm, x, y, old_x, old_y, hit, out1, out0;

    dat_33706a.field_1864 = 0;
    dat_33706a.field_19f2++;
    dat_33706a.field_19f2 &= 15;
    worm = dat_33706a.field_19f2;
    if (worm != dat_33706a.field_1876
        && dat_33706a.field_04d8[worm].field_18 != 0
        && dat_33706a.field_04d8[worm].field_38 == 0
        && !SOLID(dat_33706a.field_04d8[dat_33706a.field_19f2].field_18 / 512,
                  dat_33706a.field_04d8[dat_33706a.field_19f2].field_1c
                      / 512)) {
        dat_33706a.field_04d8[dat_33706a.field_19f2].field_14 += 0x200;
    } else if (worm == dat_33706a.field_1876 && WORM.field_18 != 0
               && WORM.field_38 == 0 && WORM.field_14 == 0
               && WORM.field_50 == 0 && WORM.field_3c == 0
               && !SOLID(
                   dat_33706a.field_04d8[dat_33706a.field_19f2].field_18 / 512,
                   dat_33706a.field_04d8[dat_33706a.field_19f2].field_1c
                       / 512)) {
        dat_33706a.field_04d8[dat_33706a.field_19f2].field_14 += 0x80;
    }
    for (worm = 0; worm < 16; worm++) {
        if (dat_33706a.field_04d8[worm].field_18 != 0
            && (dat_33706a.field_04d8[worm].field_10 != 0
                || dat_33706a.field_04d8[worm].field_14 != 0
                || dat_33706a.field_04d8[worm].field_28 != 0
                || dat_33706a.field_04d8[worm].field_04 != 0
                || dat_33706a.field_04d8[worm].field_40 != 0
                || dat_33706a.field_04d8[worm].field_38 != 0)) {
            if (dat_33706a.field_04d8[worm].field_28 != 0
                || dat_33706a.field_04d8[worm].field_10 != 0
                || dat_33706a.field_04d8[worm].field_38 != 0
                || dat_33706a.field_04d8[worm].field_04 != 0)
                dat_33706a.field_04d8[worm].field_60 = 1;
            dat_33706a.field_04d8[worm].field_18 +=
                dat_33706a.field_04d8[worm].field_28;
            dat_33706a.field_04d8[worm].field_28 = 0;
            if (worm == dat_33706a.field_1876 && dat_33706a.field_18da != 0
                && dat_33706a.field_04d8[worm].field_48 == 20
                && !SOLID(dat_33706a.field_04d8[worm].field_18 / 512,
                          dat_33706a.field_04d8[worm].field_1c / 512 + 5)) {
                if (dat_33706a.field_1a76++ % 3 == 0)
                    sub_11e41c(worm);
                dat_33706a.field_04d8[worm].field_1c += 0x400;
            }
            if (worm != dat_33706a.field_1876
                || (dat_33706a.field_18da == 0 && dat_33706a.field_191e == 0
                    && dat_33706a.field_04d8[worm].field_04 != 24
                    && dat_33706a.field_18fa == 0)) {
                x = dat_33706a.field_04d8[worm].field_18 / 512;
                y = dat_33706a.field_04d8[worm].field_1c / 512;
                if (y > 8) {
                    while (dat_2addb0[y * 960 + x] != 128) {
                        y--;
                        dat_33706a.field_04d8[worm].field_1c = y << 9;
                        dat_33706a.field_04d8[worm].field_14 = 0;
                    }
                }
                dat_33706a.field_04d8[worm].field_18 +=
                    dat_33706a.field_04d8[worm].field_10;
                dat_33706a.field_04d8[worm].field_1c +=
                    dat_33706a.field_04d8[worm].field_14;
                dat_33706a.field_1864 = 0;
                old_x = x;
                old_y = y;
                if (!SOLID(x, y + 1) || y < 8)
                    dat_33706a.field_04d8[worm].field_14 +=
                        dat_33706a.field_1952;
                x = dat_33706a.field_04d8[worm].field_18 / 512;
                y = dat_33706a.field_04d8[worm].field_1c / 512;
                if (dat_33706a.field_18fa == 0) {
                    if (worm == dat_33706a.field_1876
                        && dat_33706a.field_04d8[worm].field_3c != 0
                        && dat_33706a.field_04d8[worm].field_14 < 0)
                        hit = sub_12b02a(&x, &y, old_x, old_y, &out1, &out0);
                    else
                        hit = sub_12a406(worm, &x, &y, old_x, old_y, &out1,
                                         &out0);
                    dat_33706a.field_1864 = 0;
                } else {
                    hit = sub_12b02a(&x, &y, old_x, old_y, &out1, &out0);
                }
                if (y > 8
                    && (worm != dat_33706a.field_1876
                        || dat_33706a.field_19d2 == 0
                        || dat_33706a.field_04d8[worm].field_14 >= 0))
                    sub_11ca4c(worm, hit, x, y);
                if (dat_33706a.field_04d8[worm].field_3c > 65) {
                    dat_33706a.field_04d8[worm].field_1c = y << 9;
                    dat_33706a.field_04d8[worm].field_14 = 0;
                }
                if (dat_33706a.field_04d8[worm].field_14 > 0x800) {
                    if (worm == dat_33706a.field_1876
                        && dat_33706a.field_1a6a == 0) {
                        dat_33706a.field_18ce = 0;
                        if (dat_171b8c != 0 && dat_33706a.field_1b3e == 0) {
                            dat_33706a.field_1b3e = 1;
                            sub_11f494(worm,
                                       dat_33706a.field_04d8[worm].field_14
                                               / 512
                                           + sub_128021(-1, 2));
                        }
                    }
                    dat_33706a.field_04d8[worm].field_38 = 1;
                    dat_33706a.field_04d8[worm].field_3c = 0;
                }
                if (worm == dat_33706a.field_1876 && hit != 0)
                    dat_33706a.field_1a6a = 0;
                if (dat_33706a.field_04d8[worm].field_18 < 0
                    || dat_33706a.field_04d8[worm].field_18 > 960 * 512
                    || y > 382) {
                    dat_16f6bc++;
                    sub_11849f(worm);
                }
            }
        }
    }
}

/* 0x11d67a: puts a worm's picture back when a move ends, and returns a number
 * the cases leave in one local. With field_04 at 10 the worm is first drawn
 * out and its position cleared. With dat_171b80 set, a weapon whose picture
 * was in its last stage starts field_1b46. */
int sub_11d67a(int worm)
{
    int n, old, found;

    if (dat_33706a.field_04d8[worm].field_04 == 10) {
        if (dat_33706a.field_04d8[worm].field_30 > 0)
            n = -8;
        else
            n = 2;
        sub_12b335(dat_33706a.field_04d8[worm].field_18 - ((n + 12) << 9),
                   dat_33706a.field_04d8[worm].field_1c - 0x3000, 25, 30, 10);
        if ((uint32_t)dat_33706a.field_04d8[worm].field_18 < 960 * 512
            && dat_33706a.field_04d8[worm].field_1c < 382 * 512)
            sub_130edd(dat_33706a.field_04d8[worm].field_18,
                       dat_33706a.field_04d8[worm].field_1c, worm);
        dat_33706a.field_04d8[worm].field_18 = 0;
    }
    dat_33706a.field_04d8[worm].field_78 = 2;
    if (dat_33706a.field_18da != 0
        && (dat_33706a.field_04d8[worm].field_48 == 16
            || dat_33706a.field_04d8[worm].field_48 == 20)) {
        if (dat_33706a.field_1a66 != 0)
            dat_33706a.field_18da = 1;
        else
            dat_33706a.field_18da--;
        n = dat_33706a.field_04d8[worm].field_04;
        dat_33706a.field_04d8[worm].field_00 = (dat_16e1dc[n].field_00 + 6)
                                               << 4;
        dat_33706a.field_04d8[worm].field_1c += dat_33706a.field_1902;
        if (dat_33706a.field_04d8[worm].field_30 == 1)
            dat_33706a.field_04d8[worm].field_18 += dat_33706a.field_18fe;
        else
            dat_33706a.field_04d8[worm].field_18 -= dat_33706a.field_18fe;
        dat_33706a.field_04d8[worm].field_20 =
            dat_33706a.field_04d8[worm].field_18;
        dat_33706a.field_04d8[worm].field_24 =
            dat_33706a.field_04d8[worm].field_1c;
    } else if (dat_33706a.field_04d8[worm].field_04 >= 25
               && dat_33706a.field_04d8[worm].field_04 <= 29) {
        if (dat_33706a.field_04d8[worm].field_14 < -102)
            n = 27;
        if (abs(dat_33706a.field_04d8[worm].field_14) <= 102)
            n = 28;
        if (dat_33706a.field_04d8[worm].field_14 > 102)
            n = 29;
        dat_33706a.field_04d8[worm].field_04 = n;
        dat_33706a.field_04d8[worm].field_00 = dat_16e1dc[n].field_00 << 4;
    } else {
        old = dat_33706a.field_04d8[worm].field_04;
        dat_33706a.field_04d8[worm].field_04 = 0;
        n = dat_33706a.field_04d8[worm].field_48;
        dat_33706a.field_04d8[worm].field_9c = dat_16e1dc[n].field_0c;
        dat_33706a.field_04d8[worm].field_a0 = dat_16e1dc[n].field_10;
        dat_33706a.field_04d8[worm].field_00 = dat_16e1dc[n].field_00 << 4;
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
                dat_33706a.field_1b12 = 50;
                dat_33706a.field_1b46 = dat_171b80 * 50;
            }
        }
    }
    return n;
}

/* 0x11d980: the sprite of a worm in flight, and its offset from the worm in
 * field_9c and field_a0: rolling if it was thrown, somersaulting after a jump
 * otherwise (the pictures' meaning inferred). */
int sub_11d980(int worm)
{
    int frame;

    dat_33706a.field_1b12 = 50;
    if (dat_33706a.field_04d8[worm].field_38 != 0) {
        dat_33706a.field_04d8[worm].field_3c = 0;
        if (dat_33706a.field_04d8[worm].field_44 != 0) {
            dat_33706a.field_04d8[worm].field_00 =
                (dat_33706a.field_04d8[worm].field_00 + 2) & 63;
            frame = dat_33706a.field_04d8[worm].field_00 / 16 + 311;
            dat_33706a.field_04d8[worm].field_9c = -4;
            dat_33706a.field_04d8[worm].field_a0 = -2;
        } else {
            dat_33706a.field_04d8[worm].field_00 =
                (dat_33706a.field_04d8[worm].field_00 + 4) & 127;
            frame = dat_33706a.field_04d8[worm].field_00 / 16 + 303;
            dat_33706a.field_04d8[worm].field_9c = -4;
            dat_33706a.field_04d8[worm].field_a0 = -2;
        }
    } else {
        dat_33706a.field_04d8[worm].field_3c -= 4;
        if (dat_33706a.field_04d8[worm].field_3c <= 1)
            dat_33706a.field_04d8[worm].field_3c += 64;
        frame = 9 - (dat_33706a.field_04d8[worm].field_3c - 1) / 16 + 530;
        dat_33706a.field_04d8[worm].field_9c = -3;
        dat_33706a.field_04d8[worm].field_a0 = 0;
    }
    return frame;
}

/* 0x11da8d: returns what it puts in field_08, or 0 for a weapon without. The
 * original keeps the weapon in EDX and the value in EAX from the start. */
int sub_11da8d(int worm)
{
    int sprite;

    sprite = 0;
    switch ((unsigned)dat_33706a.field_04d8[worm].field_48) {
    case 0:
        if (dat_33706a.field_1896 > 16)
            sprite = 3;
        else if (dat_33706a.field_1896 < -16)
            sprite = 2;
        else
            sprite = 1;
        break;
    case 43:
        if (dat_33706a.field_1896 > 16)
            sprite = 46;
        else if (dat_33706a.field_1896 < -16)
            sprite = 45;
        else
            sprite = 44;
        break;
    case 6:
        if (dat_33706a.field_1896 > 16)
            sprite = 9;
        else if (dat_33706a.field_1896 < -16)
            sprite = 8;
        else
            sprite = 7;
        break;
    case 39:
        if (dat_33706a.field_1896 > 16)
            sprite = 42;
        else if (dat_33706a.field_1896 < -16)
            sprite = 41;
        else
            sprite = 40;
        break;
    case 47:
        if (dat_33706a.field_1896 > 16)
            sprite = 50;
        else if (dat_33706a.field_1896 < -16)
            sprite = 49;
        else
            sprite = 48;
        break;
    case 16:
        sprite = 17;
        if (dat_33706a.field_18fe != 0) {
            if (dat_33706a.field_1896 > 16)
                sprite = 19;
            else if (dat_33706a.field_1896 < -16)
                sprite = 18;
        }
        break;
    default:
        return sprite;
    }
    dat_33706a.field_04d8[worm].field_08 = sprite;
    return sprite;
}

/* 0x11dbf1: fills in entry n of the table at 0x16e1dc, and the offsets at
 * 0x16f6dc, for an aim in the direction of (dx, dy): sideways, up, down or
 * diagonal, in the mirrored sheet for a negative dx. The original keeps a
 * second copy of n on the stack, shares other ends of the branches and holds
 * the offsets in other registers. */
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
            if (WORM.field_30 == -1)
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
            dat_16f6dc = 0;
            dat_16f6e0 = 0;
            dat_16f6e8 = 10;
            part = 48;
        } else {
            picture = 0x37d;
            if (dx > 0) {
                dat_16f6e4 = 0;
                offset_x = -2;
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
    dat_16e1dc[n].field_0c = offset_x;
    dat_16e1dc[n].field_10 = offset_y;
    dat_16e1dc[n].field_00 = picture;
    dat_16e1dc[n].field_04 = picture + 1;
    if (dx < 0)
        dat_16f6d8 = dat_26edf0[384] + 224 + part;
    else
        dat_16f6d8 = dat_201db0[384] + 224 + part;
}

/* 0x11dddb: what the current worm's weapon does when its animation reaches
 * entry n (inferred): most weapons are let go here. The original holds the
 * constants in other registers and so merges the cases' ends differently; ours
 * is 60 bytes longer. */
void sub_11dddb(int n)
{
    int worm, offset, other;

    worm = dat_33706a.field_1876;
    switch ((unsigned)n) {
    case 5:
        sub_12ba66(4);
        dat_33706a.field_188a = 16;
        dat_33706a.field_1b12 = 50;
        dat_33706a.field_18ce--;
        break;
    case 37:
        sub_12ba66(36);
        dat_33706a.field_188a = 16;
        dat_33706a.field_1b12 = 50;
        dat_33706a.field_18ce--;
        break;
    case 68:
        sub_12ba66(67);
        dat_33706a.field_188a = 16;
        dat_33706a.field_1b12 = 50;
        dat_33706a.field_18ce--;
        break;
    case 55:
        sub_12ba66(54);
        dat_33706a.field_188a = 16;
        dat_33706a.field_1b12 = 50;
        dat_33706a.field_18ce--;
        break;
    case 1:
    case 2:
    case 3:
        sub_12d136(0);
        dat_33706a.field_188a = 16;
        dat_33706a.field_1b12 = 50;
        dat_33706a.field_18ce--;
        break;
    case 44:
    case 45:
    case 46:
        sub_12d136(2);
        dat_33706a.field_18de = 0;
        dat_33706a.field_188a = 16;
        dat_33706a.field_1b12 = 50;
        dat_33706a.field_18ce--;
        break;
    case 7:
    case 8:
    case 9:
    case 39:
    case 47:
        sub_12d136(1);
        dat_33706a.field_188a = 16;
        dat_33706a.field_1b12 = 50;
        dat_33706a.field_18ce--;
        break;
    case 22:
        dat_33706a.field_188a = 16;
        dat_33706a.field_04d8[worm].field_18 =
            (dat_33706a.field_18e2 / 4 + 4) << 9;
        dat_33706a.field_04d8[worm].field_1c =
            (dat_33706a.field_18e6 / 4 + 2) << 9;
        dat_33706a.field_04d8[worm].field_20 =
            dat_33706a.field_04d8[worm].field_18;
        dat_33706a.field_04d8[worm].field_24 =
            dat_33706a.field_04d8[worm].field_1c;
        sub_119612();
        dat_33706a.field_1b12 = 50;
        dat_33706a.field_191e = 75;
        break;
    case 26:
        dat_33706a.field_188a = 16;
        sub_11e6d6(worm);
        dat_33706a.field_1a72 = 0;
        dat_33706a.field_19d2 = 1;
        if (sub_12a374(worm, dat_33706a.field_04d8[worm].field_18 / 512,
                       dat_33706a.field_04d8[worm].field_1c / 512 - 4) == 0)
            dat_33706a.field_04d8[worm].field_1c -= 0x800;
        dat_33706a.field_04d8[worm].field_14 = -1535;
        dat_33706a.field_1b12 = 50;
        dat_33706a.field_18ce = 0;
        sub_13b472(52, sub_118357(worm), 255, worm);
        break;
    case 32:
        dat_33706a.field_18fa = 1;
        dat_33706a.field_04d8[worm].field_04 = 33;
        dat_33706a.field_04d8[worm].field_00 = 0;
        if (dat_33706a.field_190e == 0) {
            dat_33706a.field_190e = 1;
            dat_33706a.field_1912 = 0;
        }
        dat_33706a.field_1b12 = 50;
        n++;
        dat_33706a.field_18ce = 0;
        sub_11dbf1(n, dat_33706a.field_188e * 0x8800 / 256,
                   -(dat_33706a.field_1892 * 0x8800 / 256));
        dat_33706a.field_04d8[worm].field_00 = dat_16e1dc[n].field_00 << 4;
        break;
    case 33:
        if (dat_33706a.field_04d8[worm].field_10 == 0
            && abs(dat_33706a.field_04d8[worm].field_14) < 128)
            sub_13b472(37, sub_118357(dat_33706a.field_1876), 255,
                       dat_33706a.field_1876);
        dat_33706a.field_04d8[worm].field_10 =
            dat_33706a.field_188e * 0x8800 / 256;
        dat_33706a.field_04d8[worm].field_14 =
            -(dat_33706a.field_1892 * 0x8800 / 256);
        dat_33706a.field_04d8[worm].field_00 = dat_16e1dc[n].field_00 << 4;
        dat_33706a.field_1b12 = 50;
        break;
    case 35:
        sub_12d136(34);
        dat_33706a.field_188a = 16;
        dat_33706a.field_18ce = 0;
        dat_33706a.field_1b12 = 50;
        break;
    case 53:
        dat_33706a.field_188a = 16;
        dat_33706a.field_18ce = 0;
        dat_33706a.field_1b12 = 50;
        if (dat_33706a.field_04d8[worm].field_30 > 0)
            offset = 0xa00;
        else
            offset = -0xc00;
        if (sub_12d870(dat_33706a.field_04d8[worm].field_18 + offset,
                       dat_33706a.field_04d8[worm].field_1c - 0x800, 0x1000,
                       0x2400)
            != 0) {
            dat_33706a.field_04d8[dat_33706a.field_18be].field_38 = 1;
            dat_33706a.field_04d8[dat_33706a.field_18be].field_00 = 0;
            dat_33706a.field_04d8[dat_33706a.field_18be].field_30 =
                dat_33706a.field_04d8[worm].field_30;
            dat_33706a.field_04d8[dat_33706a.field_18be].field_10 =
                dat_33706a.field_04d8[worm].field_30 << 9;
            dat_33706a.field_04d8[dat_33706a.field_18be].field_14 = 0;
            other = sub_118357(dat_33706a.field_1876);
            sub_13b472(sub_128021(0, 2) + 3, other, 64,
                       dat_33706a.field_1876);
        }
        break;
    case 64:
        dat_33706a.field_04d8[worm].field_04 = 65;
        dat_33706a.field_04d8[worm].field_00 = 0;
        dat_33706a.field_1b12 = 50;
        sub_13b472(46, sub_118357(dat_33706a.field_1876), 255,
                   dat_33706a.field_1876);
        break;
    case 65:
        dat_33706a.field_193e = 3;
        dat_33706a.field_04d8[worm].field_04 = 0;
        dat_33706a.field_04d8[worm].field_00 = 0;
        dat_33706a.field_1b12 = 50;
        break;
    }
}

/* 0x11e41c: draws a piece into the landscape beside where the worm was,
 * facing its way. */
void sub_11e41c(int worm)
{
    const uint8_t *picture;
    int x, y;

    x = dat_33706a.field_04d8[worm].field_20 / 512;
    y = dat_33706a.field_04d8[worm].field_24 / 512 - 3;
    if (dat_33706a.field_04d8[worm].field_30 == 1) {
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
 * field_70 of the current worm, and when the animation reaches its seventh step
 * the worm digs and drops. The original holds `direction` in EDX. */
void sub_11e490(int worm, int n)
{
    int x, y, offset, direction;

    x = dat_33706a.field_04d8[worm].field_20 / 512;
    y = dat_33706a.field_04d8[worm].field_24 / 512;
    if (dat_33706a.field_04d8[worm].field_30 == 1)
        offset = 2;
    else
        offset = -4;
    if (sub_12d870((x + offset) << 9, y << 9, 0x1400, 0x1400) != 0) {
        dat_33706a.field_04d8[dat_33706a.field_18be].field_38 = 1;
        dat_33706a.field_04d8[dat_33706a.field_18be].field_00 = 0;
        dat_33706a.field_04d8[dat_33706a.field_18be].field_1c -= 0x200;
        if (dat_33706a.field_04d8[dat_33706a.field_18be].field_18
            < WORM.field_18)
            direction = -1;
        else
            direction = 1;
        dat_33706a.field_04d8[dat_33706a.field_18be].field_10 =
            direction * 0x300;
        sub_11f494(dat_33706a.field_18be, WORM.field_70);
    }
    dat_33706a.field_18fe = 0;
    if ((dat_16e1dc[n].field_00 + 6) << 4
        == dat_33706a.field_04d8[worm].field_00) {
        if (SOLID(x, y + 4))
            sub_13b472(53, sub_118357(worm), 255, worm);
        dat_33706a.field_1902 = 0x600;
        sub_11e41c(worm);
        if (sub_12a374(worm, x + 8, y + 10) == 0) {
            dat_33706a.field_04d8[worm].field_14 += dat_33706a.field_1952;
            dat_33706a.field_04d8[worm].field_1c +=
                dat_33706a.field_04d8[worm].field_14;
            dat_33706a.field_04d8[worm].field_24 =
                dat_33706a.field_04d8[worm].field_1c;
        } else {
            dat_33706a.field_04d8[worm].field_14 = 0;
        }
    }
    if (y > 376)
        dat_33706a.field_18da = 1;
}

/* 0x11e6d6: every third call, draws another piece into the landscape under a
 * rising worm. The original has `picture` in ESI and `x` in EDI, ours the
 * other way round. */
void sub_11e6d6(int worm)
{
    const uint8_t *picture;
    int x, y;

    if (dat_33706a.field_04d8[worm].field_30 == 1) {
        picture = dat_201db0[688] + 304;
        x = -4;
    } else {
        picture = dat_26edf0[688] + 304;
        x = -12;
    }
    x += dat_33706a.field_04d8[worm].field_20 / 512;
    y = dat_33706a.field_04d8[worm].field_24 / 512 - 15;
    if (dat_33706a.field_1a72 == 0
        && dat_33706a.field_04d8[worm].field_14 < 0)
        sub_12f526(picture, dat_2addb0, x, y, 16, 14, 320, 960);
    dat_33706a.field_1a72 = (dat_33706a.field_1a72 + 1) % 3;
}
