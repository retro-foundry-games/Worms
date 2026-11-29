/* WRMS.EXE (Worms, Team17, 1995), code object, 0x12503f-0x125821: the quit
 * options opened and with a button held, the names of the winning teams, and
 * the screens of a round's and of a match's result. It continues the
 * translation unit of unit_1204e4.c: its functions jump among that unit's
 * epilogues. Judged joined to that file and unit_124bba.c, 0x12503f, 0x1252b5
 * and 0x125636 match. */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>

#include "worms.h"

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
extern const line24_t dat_1203b1, dat_1203c9;
extern const line28_t dat_1203e1;

/* Lines with a number in them: the round's, with and without "(AFTER TIME
 * OUT)", the challenge's, the same two, and the score. */
extern char dat_172077[], dat_172091[], dat_1720ad[], dat_1720cb[],
    dat_17212f[];
/* The number of the match's rounds, which lies before the line of 0x124cac. */
extern int32_t dat_1720ef;
/* 0x172123: compared with 1 for "AFTER TIME OUT" (meaning not known). 0x17212b:
 * a line that takes the next password from its 19th character. */
extern int32_t dat_172123;
extern char *dat_17212b;
extern int32_t dat_17211f;
extern int32_t dat_172938;
/* Whether the mission was won (inferred). */
extern int32_t dat_16dd07;
extern int32_t dat_16dceb, dat_16dce7;
extern int32_t dat_172244, dat_172248;
extern char dat_1618ab[], dat_1618be[], dat_1618cf[], dat_1618eb[],
    dat_1618f8[], dat_161809[], dat_16184f[];

extern int sub_14a29d(char *buf, const char *format, ...);
extern void sub_1401ba(void);

int sub_1252b5(int mask, int y);
void sub_125370(int mask);
void sub_1256e5(int mask);

/* 0x12503f: opens the quit options. Only the end differs: the original jumps
 * to 0x1223b8, in 0x122366. */
void sub_12503f(void)
{
    dat_16f390 = 1;
    sub_124fb0();
    if (dat_16f6fc != 0) {
        dat_171cc4 = 160;
        dat_171cc8 = 90;
    } else {
        dat_171cc4 = 160;
        dat_171cc8 = 102;
    }
    sub_124f09();
    dat_171d1d = 30;
    dat_171cf0 = 168;
    dat_171cf4 = -168;
    dat_171cf8 = 1;
    dat_171cfc = dat_33706a.field_1b1a;
}

/* 0x1250c5: one tick of them: lines 1 and 2, not there in the challenge mode,
 * start sudden death and draw the round; line 3 resumes and line 4 leaves for
 * the main menu. The body differs in register allocation: after the first two
 * lines' test the original keeps 50 and 1 in ECX and ESI and stores that 1
 * again after the call of 0x124aec, ours loads it anew, and later blocks use
 * other registers too. Its jumps to the end go to the epilogue at 0x12118d, in
 * 0x121069. */
void sub_1250c5(void)
{
    int time;

    if (dat_3354e0 != 0) {
        if (dat_16f6fc == 0 && sub_120b1c(dat_171cc4, dat_171cc8) == 1) {
            sub_13d102();
            sub_13c3d9();
            sub_113d7b();
            sub_13d13e();
            dat_16f390 = 0;
            dat_16dda7 = 50;
            dat_16dcd7 = 1;
            dat_33706a.field_18de = dat_17211f;
            dat_171dbc = 1;
            dat_33706a.field_18d6 = 1;
            time = dat_17206f;
            sub_124aec();
            dat_17206f += time;
            dat_172073 = 0;
            dat_171cf8 = 0;
            dat_171d1d = -3;
            dat_33706a.field_04d8[dat_33706a.field_1876].field_84 = 1;
            sub_12056c();
        }
        if (dat_16f6fc == 0 && sub_120b1c(dat_171cc4, dat_171cc8) == 2) {
            dat_16f390 = 0;
            dat_17278c = 0;
            dat_171cf8 = 0;
            dat_171d1d = -2;
            dat_16dceb = 1;
            dat_16dce7 = 1;
            sub_120510();
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 3) {
            sub_13d102();
            sub_13c3d9();
            sub_113d7b();
            sub_13d13e();
            dat_33706a.field_18de = dat_17211f;
            dat_16dda7 = 50;
            dat_16f390 = 0;
            dat_33706a.field_18d6 = 1;
            dat_171cf8 = 0;
            dat_171d1d = -3;
            dat_33706a.field_04d8[dat_33706a.field_1876].field_84 = 1;
            sub_12500c();
            sub_12056c();
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 4) {
            dat_33706a.field_1858 = 1;
            dat_33706a.field_18d6 = 0;
            dat_171cf8 = 0;
            dat_171d1d = 1;
            dat_16f390 = 0;
            dat_16f6c8 = 0;
            dat_172244 = 0;
            dat_17223c = 0;
            dat_172248 = 0;
        }
    }
}

/* 0x1252b5: for each of the four sides in `mask` that has a team, draws a line
 * with the team's name, which of the three lines y tells, and moves y down by
 * 12. Returns y. Only the end differs: the original jumps to the epilogue at
 * 0x1208eb. */
int sub_1252b5(int mask, int y)
{
    line24_t round = dat_1203b1;
    line24_t match = dat_1203c9;
    line28_t challenge = dat_1203e1;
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
        if ((mask & 1 << i) != 0 && (team = dat_171d3c[i]) >= 0) {
            for (j = 0; j < 8; j++)
                line[j] = dat_1709e0[team].name[0][j];
            sub_1208f1(y, line);
            y += 12;
        }
        i++;
    }
    return y;
}

/* 0x125370: draws the result of a round, or in the challenge mode of a
 * mission. With "AFTER TIME OUT" the mission's number is the one from 0, one
 * less than without. Only the end differs: the original's last arm jumps to
 * 0x125f27, the last call and epilogue of a later function. */
void sub_125370(int mask)
{
    sub_127cb1();
    dat_3590ac = 0;
    if (dat_16f6fc != 0) {
        sub_121013(dat_1720cb + 10, dat_1745f6 + 1, 2);
        if (dat_1720cb[10] == ' ')
            dat_1720cb[10] = '0';
        sub_121013(dat_1720ad + 10, dat_1745f6, 2);
        if (dat_1720ad[10] == ' ')
            dat_1720ad[10] = '0';
        if (dat_172073 != 0)
            sub_1208f1(18, dat_1720ad);
        else
            sub_1208f1(18, dat_1720cb);
        sub_124bba(48);
        sub_1252b5(mask, 85);
        if (dat_16dd07 != 0) {
            sub_1401ba();
            if (dat_1745f6 + 1 == 25)
                sub_120aa3(160, 144, dat_161809);
            else
                sub_120aa3(160, 144, dat_1618ab);
            if (dat_1745f6 + 1 != 25) {
                sub_14a29d(dat_17212b + 18,
                           dat_17293c[dat_1745f6 + 1].password);
                sub_12092c(160, 114, dat_17212b);
            }
        } else {
            sub_120aa3(160, 144, dat_1618be);
            sub_121013(dat_17212f + 15, dat_172938, 5);
            sub_1208f1(114, dat_17212f);
        }
    } else {
        sub_121013(dat_172091 + 6, dat_1720ef, 2);
        if (dat_172091[6] == ' ')
            dat_172091[6] = '0';
        sub_121013(dat_172077 + 6, dat_1720ef, 2);
        if (dat_172077[6] == ' ')
            dat_172077[6] = '0';
        if (dat_172073 != 0)
            sub_1208f1(24, dat_172077);
        else
            sub_1208f1(24, dat_172091);
        sub_124bba(48);
        sub_1252b5(mask, 84);
        sub_120aa3(160, 144, dat_16184f);
    }
}

/* 0x125572: opens that screen with its tune; after the last mission, goes to
 * the end of the challenge mode instead. Only the end differs: the original's
 * two calls of 0x110096 share the tail of 0x124808 at 0x124883. */
void sub_125572(int mask)
{
    int level;

    if (dat_16f6fc != 0 && dat_16dd07 != 0 && dat_1745f6 + 1 == 25) {
        sub_124808();
    } else {
        dat_171cc4 = 160;
        dat_171cc8 = 150;
        sub_125370(mask);
        dat_171d1d = 21;
        dat_171cf0 = 168;
        dat_171cf4 = -168;
        dat_171cf8 = 1;
        dat_171cfc = dat_33706a.field_1b1a;
        sub_13d102();
        level = dat_1719cc * 255 / 10;
        if (dat_16f6fc == 0 || dat_16dd07 != 0)
            sub_110096(dat_171ee8[13], level);
        else
            sub_110096(dat_171ee8[15], level);
        sub_13d13e();
    }
}

/* 0x125636: one tick of it: line 1 goes on, in the challenge mode to the next
 * mission, the end or the rankings. Only the end differs: the original jumps
 * to the epilogue at 0x1226dd, in 0x1223c2. */
void sub_125636(void)
{
    if (dat_3354e0 != 0) {
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 1) {
            if (dat_16f6fc != 0) {
                if (dat_16dd07 != 0) {
                    dat_1745f6++;
                    dat_171cf8 = 0;
                    if (dat_1745f6 != 25)
                        dat_171d1d = 43;
                    else
                        dat_171d1d = 45;
                } else {
                    dat_171cf8 = 0;
                    dat_171d1d = 44;
                }
            } else {
                dat_17278c = 0;
                dat_171cf8 = 0;
                dat_171d1d = -2;
                sub_120510();
            }
        }
    }
}

/* 0x1256e5: draws the result of a match. */
void sub_1256e5(int mask)
{
    sub_127cb1();
    dat_3590ac = 0;
    if (dat_172073 != 0 && dat_172123 > 1)
        sub_1208f1(0, dat_1618cf);
    else
        sub_1208f1(0, dat_1618eb);
    sub_124cac(36);
    sub_1252b5(mask, 72);
    sub_120aa3(160, 144, dat_1618f8);
    sub_13d102();
    sub_110096(dat_171ee8[14], dat_1719cc * 255 / 10);
    sub_13d13e();
}

/* 0x12577d: opens that screen. Only the end differs: the original jumps to
 * 0x12239b, in 0x122366. */
void sub_12577d(int mask)
{
    dat_171cc4 = 160;
    dat_171cc8 = 150;
    sub_1256e5(mask);
    dat_171d1d = 22;
    dat_171cf0 = 168;
    dat_171cf4 = -168;
    dat_171cf8 = 1;
    dat_171cfc = dat_33706a.field_1b1a;
}

/* 0x1257b7: one tick of it: line 1 goes on to screen 23. */
void sub_1257b7(void)
{
    if (dat_3354e0 != 0) {
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 1) {
            dat_171cf8 = 0;
            dat_171d1d = 23;
        }
    }
}
