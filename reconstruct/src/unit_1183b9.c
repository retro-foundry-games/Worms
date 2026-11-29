/* WRMS.EXE (Worms, Team17, 1995), code object, 0x1183b9-0x118b57. It follows
 * unit_118053.c. */
#include <stdint.h>

#include "worms.h"

/* One per team, 1 once a worm of it has died. Other units declare the four
 * apart. */
/* The last team that 0x118897 holds for. */
extern int32_t dat_16f6b0;
extern int32_t dat_16f6cc, dat_16f6d0, dat_172208, dat_17220c, dat_172228;

extern void sub_13295e(void);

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

/* 0x11849f: takes a worm out of the game, with a sound if it left the 960 pixels
 * of width or fell below row 382. The jbe makes a negative x count as outside.
 * Only the displacement of the final jump into 0x118413 differs. */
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
