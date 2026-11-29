/* WRMS.EXE (Worms, Team17, 1995), code object, 0x124bba-0x12503f: the round's
 * and the match's time written out, the screen at a round's end drawn without a
 * winner, the quit options, and keys set aside and put back. It continues the
 * translation unit of unit_1204e4.c: its functions jump among that unit's
 * epilogues. Judged joined to that file, 0x124cac and 0x124f09 match, and
 * 0x124bba and 0x124dea differ only in their jumps to the shared epilogue. */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>

#include "worms.h"

/* Three lines with a time in them: the round's, the round's again for the
 * challenge mode, and the match's with the number of rounds, a number that lies
 * just before its line. */
extern char dat_17209a[], dat_1720d8[], dat_1720f3[];
extern int32_t dat_1720ef;
/* The values 0x124fb0 sets aside. */
extern int32_t dat_17210b, dat_17210f, dat_172113, dat_172117, dat_17211b;
extern char dat_161820[], dat_16182c[], dat_16183d[], dat_16184f[],
    dat_16185e[], dat_16186c[], dat_16187c[], dat_161888[], dat_161899[];

void sub_124bba(int y);
void sub_124d7a(void);

/* 0x124bba: writes the round's time, minutes and seconds of 50 ticks, into a
 * line and draws it at y. Only the end differs: the original jumps to the
 * epilogue at 0x12118e, in 0x121069. */
void sub_124bba(int y)
{
    int total, minutes, seconds;

    total = dat_17206f / 50;
    minutes = total / 60;
    seconds = total % 60;
    if (dat_16f6fc != 0) {
        sub_121013(dat_1720d8 + 17, minutes, 2);
        if (dat_1720d8[17] == ' ')
            dat_1720d8[17] = '0';
        sub_121013(dat_1720d8 + 20, seconds, 2);
        if (dat_1720d8[20] == ' ')
            dat_1720d8[20] = '0';
        sub_12092c(160, y, dat_1720d8);
    } else {
        sub_121013(dat_17209a + 13, minutes, 2);
        if (dat_17209a[13] == ' ')
            dat_17209a[13] = '0';
        sub_121013(dat_17209a + 16, seconds, 2);
        if (dat_17209a[16] == ' ')
            dat_17209a[16] = '0';
        sub_12092c(160, y, dat_17209a);
    }
}

/* 0x124cac: the same with the match's time and its number of rounds, with an
 * 'S' behind "ROUND" for more than one. Only the final jump differs: the
 * original's goes back into 0x124bba, to 0x124c9b, its last call, as ours
 * does, but that tail ends in a jump of its own. */
void sub_124cac(int y)
{
    int total, minutes, seconds;

    total = dat_172067 / 50;
    minutes = total / 60;
    seconds = total % 60;
    sub_121013(dat_1720f3 + 6, minutes, 2);
    if (dat_1720f3[6] == ' ')
        dat_1720f3[6] = '0';
    sub_121013(dat_1720f3 + 9, seconds, 2);
    if (dat_1720f3[9] == ' ')
        dat_1720f3[9] = '0';
    sub_121013(dat_1720f3 + 13, dat_1720ef, 2);
    if (dat_1720f3[13] == ' ')
        dat_1720f3[13] = '0';
    if (dat_1720ef > 1)
        dat_1720f3[21] = 'S';
    else
        dat_1720f3[21] = ' ';
    sub_12092c(160, y, dat_1720f3);
}

/* 0x124d7a: draws "ROUND DRAWN", whether the time ran out, the round's time and
 * how the match goes on. */
void sub_124d7a(void)
{
    sub_127cb1();
    dat_3590ac = 0;
    sub_1208f1(48, dat_161820);
    if (dat_172073 != 0)
        sub_1208f1(60, dat_16182c);
    sub_124bba(84);
    if (dat_1719c8 != 0 && dat_171dbc == 0)
        sub_120aa3(160, 144, dat_16183d);
    else
        sub_120aa3(160, 144, dat_16184f);
}

/* 0x124dea: opens that screen. Only the end differs: the original jumps to
 * the epilogue at 0x12118d, in 0x121069. */
void sub_124dea(void)
{
    dat_171cc4 = 160;
    dat_171cc8 = 150;
    sub_124d7a();
    dat_171d1d = 20;
    dat_171cf0 = 168;
    dat_171cf4 = -168;
    dat_171cf8 = 1;
    dat_171cfc = dat_33706a.field_1b1a;
    dat_33706a.field_18d6 = 1;
    dat_33706a.field_1b16 = 1;
    dat_33706a.field_1a8e = 0;
}

/* 0x124e5a: one tick of it: line 1 goes on, into sudden death, with the round's
 * time carried over, if that option is set and it has not begun. */
void sub_124e5a(void)
{
    int time;

    if (dat_3354e0 != 0) {
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 1) {
            if (dat_1719c8 != 0 && dat_171dbc == 0) {
                dat_16dcd7 = 1;
                dat_171dbc = 1;
                dat_33706a.field_18d6 = 1;
                time = dat_17206f;
                sub_124aec();
                dat_17206f += time;
                dat_172073 = 0;
                dat_171cf8 = 0;
                dat_171d1d = -3;
                sub_119612();
                sub_12056c();
            } else {
                dat_33706a.field_18d6 = 0;
                dat_17278c = 0;
                dat_171cf8 = 0;
                dat_171d1d = -2;
                sub_120510();
            }
        }
    }
}

/* 0x124f09: draws the quit options; in the challenge mode (inferred) the first
 * two are blank. Only the final jump's distance differs: it goes to 0x124dd8, in
 * 0x124d7a, as the original's does. */
void sub_124f09(void)
{
    sub_127cb1();
    sub_12092c(160, 12, dat_16185e);
    dat_3590ac = 0;
    if (dat_16f6fc == 0) {
        sub_120aa3(160, 48, dat_16183d);
        sub_120aa3(160, 72, dat_16186c);
        sub_120aa3(160, 96, dat_16187c);
    } else {
        sub_120aa3(160, 48, dat_160b55);
        sub_120aa3(160, 72, dat_160b55);
        sub_120aa3(160, 84, dat_161888);
    }
    sub_120aa3(160, 144, dat_161899);
}

/* 0x124fb0: sets five settings aside and gives them other values. */
void sub_124fb0(void)
{
    dat_17210b = dat_16dd4b;
    dat_16dd4b = 176;
    dat_17210f = dat_16dd47;
    dat_16dd47 = 0;
    dat_172113 = dat_16dd43;
    dat_16dd43 = 0;
    dat_172117 = dat_16dd67;
    dat_16dd67 = 0;
    dat_17211b = dat_16dd53;
    dat_16dd53 = 0;
}

/* 0x12500c: puts them back. */
void sub_12500c(void)
{
    dat_16dd4b = dat_17210b;
    dat_16dd47 = dat_17210f;
    dat_16dd43 = dat_172113;
    dat_16dd67 = dat_172117;
    dat_16dd53 = dat_17211b;
}
