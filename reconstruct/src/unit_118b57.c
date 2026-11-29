/* WRMS.EXE (Worms, Team17, 1995), code object, 0x118b57-0x119612. It follows
 * unit_1183b9.c. */
#include <stdint.h>

#include "worms.h"

/* The lines for the three timed weapons, which the two routines below fill in. */
extern char dat_16439d[], dat_16450e[], dat_164537[];
/* "REINFORCEMENT ARRIVED!" and the line a turn starts with. */
extern char dat_1641f0[], dat_164175[];
/* A table of int32_t read at dat_33706a.field_198a. It is not aligned. */
extern int32_t dat_165caf[];
extern int32_t dat_171bac;
/* One per team, 1 once a worm of it has died. */

extern void sub_110065(void);
extern int sub_124b89(void);
extern void sub_131c49(int arg);
extern int sub_13962e(void);
extern void sub_119612(void);
extern void sub_11fc4a(void);
extern void sub_11a38d(int value, char *line, int column);
extern void sub_11a3d5(int value, char *line, char *bounce);

/* 0x118b57: writes the fuse and the bounce into the lines of the three timed
 * weapons, with dat_17278c set meanwhile. */
void sub_118b57(void)
{
    int saved;

    saved = dat_17278c;
    dat_17278c = 1;
    sub_11a3d5(dat_33706a.field_199a, dat_16439d, dat_16439d + 25);
    sub_11a38d(dat_33706a.field_189a, dat_16439d, 15);
    sub_11a3d5(dat_33706a.field_199a, dat_16450e, dat_16450e + 28);
    sub_11a38d(dat_33706a.field_189a, dat_16450e, 18);
    sub_11a3d5(dat_33706a.field_199a, dat_164537, dat_164537 + 28);
    sub_11a38d(dat_33706a.field_189a, dat_164537, 18);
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
 * worm, as in the original. Only the displacements of the two jumps to
 * 0x118413's epilogue, in unit_1183b9.c, differ. */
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
