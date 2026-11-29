/* WRMS.EXE (Worms, Team17, 1995), code object, 0x1183b9-0x11a431. Part of the
 * translation unit whose epilogue is in 0x118413 (docs/units.md). */
#include <stdint.h>

#include "worms.h"

extern int32_t dat_172208, dat_17220c, dat_172228;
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

extern void sub_12ba66(int arg);
extern void sub_12d136(int arg);
extern void sub_130479(int arg, int y);
extern void sub_1339da(void);
extern void sub_13295e(void);
extern int sub_124b89(void);
extern void sub_131c49(int arg);
extern int sub_13962e(void);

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
