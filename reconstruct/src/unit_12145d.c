/* WRMS.EXE (Worms, Team17, 1995), code object, 0x12145d-0x121a9b: the screen
 * with the table of teams, and the teams' names. 0x12145d and 0x12174c end in
 * jumps to the epilogue in 0x121069, and 0x121a2b in one to that in
 * 0x120bd1, so this continues the translation unit of unit_1204e4.c.
 * docs/bytematching.md has evidence that the unit was compiled with -ox; no
 * function here matches for that, so the default flags stay. */
#include <stdint.h>

#include "worms.h"

/* Per side of a game: the team of dat_1709e0 that plays it, or a negative
 * number, and what 0x12174c copies for that team. */
extern int32_t dat_171d3c[4], dat_171d4c[4], dat_171d5c[4];
/* The time of the screen's last repeated press. */
extern int32_t dat_171d25;
/* How many teams the screen lets be chosen. */
extern int32_t dat_1719c4;
/* The first team chosen. */
extern int32_t dat_171dc0;
/* The team whose names 0x121a2b writes into the five lines at 0x171dc4. */
extern int32_t dat_171d21;
extern char *dat_171dc4[5];

int sub_121904(const char *a, const char *b, int n);
int sub_121926(const char *text, int n);

/* 0x12145d: one tick of the table's screen with a button held: chooses and
 * drops teams, leaves by lines 9 and 10 of the screen, changes line 11 and
 * turns the page by line 12. All but the leaving waits 35 ticks between
 * presses. Only the end differs: the original jumps to the epilogue in
 * 0x121069. */
void sub_12145d(void)
{
    int direction, elapsed, i, team, mask, chosen;

    if (dat_16f6fc != 0)
        dat_1719c4 = 1;
    else
        dat_1719c4 = 4;
    if (dat_3354e0 != 0 || dat_3354dc != 0) {
        if (dat_3354e0 != 0)
            direction = 1;
        else
            direction = -1;
        elapsed = dat_33706a.field_1b1a - dat_171d25;
        if (elapsed > 35) {
            dat_171d25 = dat_33706a.field_1b1a;
            for (i = 0; i < 8; i++) {
                if (sub_120b1c(dat_171cc4, dat_171cc8) == i + 1) {
                    team = dat_343c3c[dat_3590a8 * 8 + i];
                    if (dat_1709e0[team].field_82 != 0) {
                        if (dat_3590a4 == 0)
                            dat_171dc0 = team;
                        if (dat_171728[dat_171dc0] == 3 || dat_16f6fc == 0) {
                            mask = 1 << team;
                            chosen = dat_3590a4 ^ mask;
                            if (dat_3590a4 & mask) {
                                dat_3590a4 = chosen;
                                dat_3590a0--;
                                sub_120c75(i + 1, 0);
                            } else if (dat_3590a0 < dat_1719c4) {
                                dat_3590a0++;
                                dat_3590a4 = chosen;
                                sub_120c75(i + 1, 1);
                            }
                            if (dat_3590a0 > 1
                                || (dat_16f6fc != 0 && dat_3590a0 >= 1))
                                sub_120b92(10);
                            else
                                sub_120bd1(10);
                        }
                    }
                }
            }
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 9) {
            dat_171cf8 = 0;
            dat_171d1d = 1;
            dat_16f6fc = 0;
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 10) {
            if (dat_16f6fc != 0 && dat_3590a0 >= 1) {
                dat_171cf8 = 0;
                dat_171d1d = 43;
                sub_13b472(26, 0x80, 255, 0);
            } else if (dat_3590a0 > 1) {
                dat_17278c = 0;
                dat_171cf8 = 0;
                dat_171d1d = -1;
                sub_120510();
                sub_13b472(26, 0x80, 255, 0);
            }
        }
        if (elapsed > 35 && sub_120b1c(dat_171cc4, dat_171cc8) == 11
            && dat_16f6fc == 0) {
            dat_1719a8 += direction;
            if (dat_1719a8 > 1)
                dat_1719a8 = 0;
            if (dat_1719a8 < 0)
                dat_1719a8 = 1;
            switch (dat_1719a8) {
            case 0:
                dat_343cfc[11].text = dat_16161c;
                break;
            case 1:
                dat_343cfc[11].text = dat_161625;
                break;
            }
            sub_120d09(11);
        }
        if (elapsed > 35 && sub_120b1c(dat_171cc4, dat_171cc8) == 12) {
            dat_3590a8 ^= 1;
            sub_12128d();
        }
    } else {
        dat_171d25 = 0;
    }
}

/* 0x12174c: sets up the four sides from the teams chosen for them: the names,
 * each team name's width at 5 pixels a character, and two values per team. A
 * side without a team gets blank names. The original keeps the side's number
 * and four values derived from it on the stack, in a frame 4 bytes larger than
 * ours, and blanks a name by one index that ours does not use for the end of
 * that loop. It ends in a jump to the epilogue in 0x121069. */
void sub_12174c(void)
{
    int side, team, i, worm;

    for (side = 0; side < 4; side++) {
        team = dat_171d3c[side];
        if (team >= 0) {
            if (dat_17278c != 0)
                dat_171d4c[side] = 0;
            else
                dat_171d4c[side] = dat_171728[team];
            dat_171d5c[side] = dat_171778[team];
            for (i = 0; i < 16; i++) {
                if (i < 8)
                    dat_16e03b[side][i] = dat_1709e0[team].name[0][i];
                else
                    dat_16e03b[side][i] = ' ';
                for (worm = 0; worm < 4; worm++)
                    dat_16df3a[side * 4 + worm][i] =
                        dat_1709e0[team].name[worm + 1][i];
            }
            for (i = 7; i > 0 && dat_16e03b[side][i] == ' '; i--)
                ;
            dat_16e07c[side] = (i + 1) * 5;
        } else {
            dat_171d4c[side] = 3;
            for (i = 0; i < 16; i++) {
                for (worm = 0; worm < 4; worm++)
                    dat_16df3a[side * 4 + worm][i] = ' ';
                dat_16e03b[side][i] = ' ';
            }
            dat_16e07c[side] = 5;
        }
    }
    sub_11147f();
    sub_11158f();
}

/* 0x121904: whether the n characters at a and at b are the same. */
int sub_121904(const char *a, const char *b, int n)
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
int sub_121926(const char *text, int n)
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
int sub_12194a(const char *name, int team, int entry)
{
    int length, first, end, i, j;
    const rec1709e0_t *record;

    if (entry != 0)
        length = 16;
    else
        length = 8;
    if (!sub_121926(name, length)) {
        if (entry != 0) {
            first = 1;
            end = 5;
        } else {
            first = 0;
            end = 1;
        }
        for (i = 0, record = dat_1709e0; i < 16; record++, i++) {
            for (j = first; j < end; j++) {
                if ((i != team || j != entry)
                    && sub_121904(name, record->name[j], length))
                    return 1;
            }
        }
    }
    return 0;
}

/* 0x121a2b: writes the names of team dat_171d21 into the five lines, from
 * their 14th character. The original reads dat_171d21 again for each
 * character, which ours, with the default flags, keeps in a register and
 * stores back; it ends in a jump to the epilogue in 0x120bd1. */
void sub_121a2b(void)
{
    int length, j, i;

    for (i = 0; i < 5; i++) {
        if (i != 0)
            length = 16;
        else
            length = 8;
        for (j = 0; j < length; j++)
            dat_171dc4[i][j + 13] = dat_1709e0[dat_171d21].name[i][j];
    }
}
