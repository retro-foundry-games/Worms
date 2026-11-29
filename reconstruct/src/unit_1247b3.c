/* WRMS.EXE (Worms, Team17, 1995), code object, 0x1247b3-0x124bba: the end of
 * the challenge mode, the screen of the worm options, and the round's time. It
 * continues the translation unit of unit_1204e4.c: its functions jump among
 * that unit's epilogues. */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>

#include "worms.h"

/* Ten lines of the screen of the challenge mode, and the five of the worm
 * options. */
extern char *dat_17203f[10], *dat_171f5f[5];
/* Ticks: of the whole match and of this round. dat_17206b is the round's time
 * left in ticks, or negative (inferred). */
extern int32_t dat_172067, dat_17206f;
/* Whether the round's time was out when 0x124b89 was last asked. */
extern int32_t dat_172073;
extern int32_t dat_171dbc;
extern char dat_161809[], dat_161812[];

void sub_1247b3(void);
void sub_1248fe(void);
void sub_124aec(void);

/* 0x1247b3: draws the ten lines under "CHALLENGE MODE". Only the end differs:
 * the original jumps to 0x122113, in 0x1220a0. */
void sub_1247b3(void)
{
    int i, y;

    sub_127cb1();
    sub_12092c(160, 0, dat_16157f);
    dat_3590ac = 0;
    for (i = 0, y = 24; i < 10; i++, y += 12)
        sub_12092c(160, y, dat_17203f[i]);
    sub_120aa3(160, 147, dat_161809);
}

/* 0x124808: opens that screen and starts a tune. Only the end differs: the
 * original jumps to 0x12118d, in 0x121069. */
void sub_124808(void)
{
    dat_171cc4 = 160;
    dat_171cc8 = 151;
    sub_1247b3();
    dat_171d1d = 45;
    dat_171cf0 = 168;
    dat_171cf4 = -168;
    dat_171cf8 = 1;
    dat_171cfc = dat_33706a.field_1b1a;
    sub_13d102();
    sub_110096(dat_171ee8[14], dat_1719cc * 255 / 10);
    sub_13d13e();
}

/* 0x124896: one tick of that screen: line 1 goes on to screen 44. */
void sub_124896(void)
{
    if (dat_3354e0 != 0 || dat_3354dc != 0) {
        if ((int)(dat_33706a.field_1b1a - dat_171d25) > 35)
            dat_171d25 = dat_33706a.field_1b1a;
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 1) {
            dat_17278c = 0;
            dat_171cf8 = 0;
            dat_171d1d = 44;
        }
    } else {
        dat_171d25 = 0;
    }
}

/* 0x1248fe: draws the screen of the worm options. Only the end differs: the
 * original jumps to 0x122109, in 0x1220a0. */
void sub_1248fe(void)
{
    int i, y;

    sub_127cb1();
    dat_3590ac = 0;
    sub_12092c(160, 12, dat_161812);
    for (i = 0, y = 48; i < 5; i++, y += 12)
        sub_120aa3(160, y, dat_171f5f[i]);
    sub_120aa3(160, 144, dat_161611);
}

/* 0x12494c: opens it. Only the end differs: the original jumps to 0x12239b,
 * in 0x122366. */
void sub_12494c(void)
{
    dat_171cc4 = 160;
    dat_171cc8 = 150;
    sub_1248fe();
    dat_171d1d = 4;
    dat_171cf0 = 168;
    dat_171cf4 = -168;
    dat_171cf8 = 1;
    dat_171cfc = dat_33706a.field_1b1a;
}

/* 0x124986: one tick of it: each of its six lines goes to a screen. Only the
 * ends differ: the original jumps to 0x12118d, in 0x121069, and to 0x1224df,
 * in 0x1223c2. */
void sub_124986(void)
{
    if (dat_3354e0 != 0) {
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 1) {
            dat_171cf8 = 0;
            dat_171d1d = 5;
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 2) {
            dat_171cf8 = 0;
            dat_171d1d = 6;
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 3) {
            dat_171cf8 = 0;
            dat_171d1d = 12;
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 4) {
            dat_171cf8 = 0;
            dat_171d1d = 7;
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 5) {
            dat_171cf8 = 0;
            dat_171d1d = 9;
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 6) {
            dat_171cf8 = 0;
            dat_171d1d = 1;
        }
    }
}

/* 0x124a85: counts a tick of the round and of the match, and of the time left
 * if the round's time is not off. */
void sub_124a85(void)
{
    if (dat_16dcc3 == 0 && dat_16dccb == 0 && dat_16f390 == 0
        && dat_33706a.field_18d6 != 0 && dat_17206b >= 0) {
        if (dat_1719bc < 35 && dat_17206b != 0)
            dat_17206b--;
        dat_17206f++;
        dat_172067++;
    }
}

/* 0x124aec: sets the round's time: 3000 ticks per step of the option, 15000
 * with dat_171dbc set, and 250 more. With dat_17278c set it is 6000, and once,
 * one time in six, 14000. Only the end differs: the original jumps to
 * 0x12118e, in 0x121069. */
void sub_124aec(void)
{
    if (dat_17278c != 0) {
        dat_17206b = 6000;
        if (dat_16dd77 == 0 && sub_128021(0, 5) == 0) {
            dat_17206b = 14000;
            dat_16dd77 = 1;
        }
    } else {
        dat_17206b = dat_1719bc * 3000;
    }
    if (dat_171dbc != 0)
        dat_17206b = 15000;
    dat_17206f = 0;
    dat_17206b += 250;
}

/* 0x124b79: starts the match's time and the round's. */
void sub_124b79(void)
{
    dat_172067 = 0;
    sub_124aec();
}

/* 0x124b89: the round's time left in seconds of 50 ticks. */
int sub_124b89(void)
{
    dat_172073 = dat_17206b / 50 == 0;
    return dat_17206b / 50;
}
