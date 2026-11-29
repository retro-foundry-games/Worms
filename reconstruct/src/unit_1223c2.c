/* WRMS.EXE (Worms, Team17, 1995), code object, 0x1223c2-0x122b0e: the screen
 * of stocks with a button held, the screen of the audio options, and the one
 * with three switches. It continues the translation unit of unit_1204e4.c: its
 * functions jump among that unit's epilogues. */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>

#include "worms.h"

/* The lines of the audio options, and of the screen with three switches. */
extern char *dat_171ec4[7];
extern char *dat_171f30[3];
/* On the audio screen: two more volumes (inferred), a sound effect and a
 * track, both numbers that the screen steps through. */
extern int32_t dat_1719d0, dat_1719d4, dat_171ee0, dat_171ee4;
/* The tracks the audio screen chooses among: numbers for 0x110096. */
extern int32_t dat_171ee8[17];
/* The first of the three switches; the others are dat_335510 and
 * dat_171bac. */
extern int32_t dat_1719dc;
extern char dat_161678[], dat_161687[], dat_16169d[];

extern void sub_13af91(int rate);
extern void sub_13b6c0(int arg, const char *name);

extern void sub_12204e(int n);
extern void sub_1220a0(void);

void sub_122519(int line);
void sub_12261c(void);
void sub_122a31(int line);

/* 0x1223c2: one tick of the screen of stocks with a button held: either
 * button steps the stock of the line pointed at, within -1 to 9, once in 36
 * ticks; line 19 leaves the screen. Only the ends differ: the original's jumps
 * go to the epilogue at 0x12118d, in 0x121069. */
void sub_1223c2(void)
{
    int elapsed, i, step, stock;

    if (dat_3354e0 != 0 || dat_3354dc != 0) {
        if (dat_3354e0 != 0)
            step = 1;
        else
            step = -1;
        elapsed = dat_33706a.field_1b1a - dat_171d25;
        if (elapsed > 35)
            dat_171d25 = dat_33706a.field_1b1a;
        if (elapsed > 35) {
            for (i = 0; i < 18; i++) {
                if (sub_120b1c(dat_171cc4, dat_171cc8) == i + 1 && i < 18) {
                    stock = i;
                    if (dat_16f700 != 0) {
                        switch (i) {
                        case 3:
                            stock = 20;
                            break;
                        case 5:
                            stock = 18;
                            break;
                        case 9:
                            stock = 19;
                            break;
                        }
                    }
                    dat_1719e4[stock] += step;
                    if (dat_1719e4[stock] < -1)
                        dat_1719e4[stock] = 9;
                    if (dat_1719e4[stock] > 9)
                        dat_1719e4[stock] = -1;
                    sub_12204e(i);
                    sub_120d09(i + 1);
                }
            }
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 19) {
            dat_171cf8 = 0;
            dat_171d1d = 4;
        }
    } else {
        dat_171d25 = 0;
    }
}

/* 0x122519: writes the value of a line of the audio options into it. */
void sub_122519(int line)
{
    char *name;

    switch (line) {
    case 0:
        sub_121013(dat_171ec4[line] + 22, dat_1719cc, 2);
        break;
    case 1:
        sub_121013(dat_171ec4[line] + 22, dat_1719d0, 2);
        break;
    case 2:
        sub_121013(dat_171ec4[line] + 22, dat_171ee0, 2);
        sub_121013(dat_171ec4[line] + 18, 68, 2);
        break;
    case 3:
        sub_121013(dat_171ec4[line] + 22, dat_171ee4, 2);
        sub_121013(dat_171ec4[line] + 18, 16, 2);
        break;
    case 4:
        sub_121013(dat_171ec4[line] + 22, dat_1719d4, 2);
        break;
    case 6:
        name = dat_342dd8[dat_16f704];
        if (dat_171cbc == 0)
            sub_121c51(dat_171a50[dat_171d3c[0]] + 4, dat_171ec4[line] + 16);
        else
            sub_121c51(name, dat_171ec4[line] + 16);
        break;
    }
}

/* 0x12261c: draws the audio options: 7 lines. The original computes each
 * line's y from i behind a `cmp ecx, 6` whose result nothing uses, perhaps two
 * arms that came out alike; ours steps y instead. The original ends in a jump
 * to the last call of 0x1220a0, which is in another file. */
void sub_12261c(void)
{
    int i;

    sub_127cb1();
    sub_1208f1(12, dat_161678);
    dat_3590ac = 0;
    for (i = 0; i < 7; i++) {
        sub_122519(i);
        sub_120aa3(160, i * 12 + 48, dat_171ec4[i]);
    }
    sub_120aa3(160, 144, dat_161611);
}

/* 0x122670: opens the audio options. */
void sub_122670(void)
{
    dat_171cc4 = 160;
    dat_171cc8 = 150;
    dat_171ee0 = 0;
    dat_171ee4 = 0;
    sub_116cd4(dat_161687);
    sub_12261c();
    dat_171d1d = 7;
    dat_171cf0 = 168;
    dat_171cf4 = -168;
    dat_171cf8 = 1;
    dat_171cfc = dat_33706a.field_1b1a;
}

/* 0x122701: one tick of the audio options with a button held: either button
 * steps the value of the line pointed at, once in 36 ticks, and lets it be
 * heard; line 8 leaves the screen. Only the ends differ: the original's jumps
 * go to the epilogue at 0x12118d, in 0x121069. */
void sub_122701(void)
{
    int elapsed, i, step, sound;

    if (dat_3354e0 != 0 || dat_3354dc != 0) {
        if (dat_3354e0 != 0)
            step = 1;
        else
            step = -1;
        elapsed = dat_33706a.field_1b1a - dat_171d25;
        if (elapsed > 35)
            dat_171d25 = dat_33706a.field_1b1a;
        if (elapsed > 35) {
            for (i = 0; i < 7; i++) {
                if (sub_120b1c(dat_171cc4, dat_171cc8) == i + 1) {
                    switch (i) {
                    case 0:
                        dat_1719cc += step;
                        if (dat_1719cc < 0)
                            dat_1719cc = 10;
                        if (dat_1719cc > 10)
                            dat_1719cc = 0;
                        sub_13d102();
                        sub_13c425(dat_1719cc * 255 / 10);
                        sub_13d13e();
                        break;
                    case 1:
                        dat_1719d0 += step;
                        if (dat_1719d0 < 0)
                            dat_1719d0 = 10;
                        if (dat_1719d0 > 10)
                            dat_1719d0 = 0;
                        dat_16dcc3 = 0;
                        sub_13b472(sub_128021(0, 2) + 3, 128, 255, 0);
                        dat_16dcc3 = 1;
                        break;
                    case 2:
                        dat_171ee0 += step;
                        if (dat_171ee0 < 0)
                            dat_171ee0 = 68;
                        if (dat_171ee0 >= 69)
                            dat_171ee0 = 0;
                        dat_16dcc3 = 0;
                        sound = dat_171ee0;
                        if (sound == 59)
                            sound = 3;
                        sub_13b472(sound, 128, 255, 0);
                        dat_16dcc3 = 1;
                        break;
                    case 3:
                        dat_171ee4 += step;
                        if (dat_171ee4 < 0)
                            dat_171ee4 = 16;
                        if (dat_171ee4 > 16)
                            dat_171ee4 = 0;
                        sub_13d102();
                        sub_110096(dat_171ee8[dat_171ee4],
                                   dat_1719cc * 255 / 10);
                        sub_13d13e();
                        break;
                    case 4:
                        dat_1719d4 += step;
                        if (dat_1719d4 < 0)
                            dat_1719d4 = 10;
                        if (dat_1719d4 > 10)
                            dat_1719d4 = 0;
                        sub_13af91(dat_1719d4 * 1000 + 5000);
                        break;
                    case 5:
                        sub_13d102();
                        sub_110096(dat_171ee8[16], dat_1719cc * 255 / 10);
                        sub_13d13e();
                        break;
                    case 6:
                        dat_16f704 += step;
                        if (dat_16f704 < 0)
                            dat_16f704 = dat_16f692 - 1;
                        dat_16f704 %= dat_16f692;
                        sub_13b6c0(0, dat_342dd8[dat_16f704]);
                        dat_172794 = 0;
                        dat_33706a.field_1876 = 0;
                        dat_171cbc = 1;
                        break;
                    }
                    sub_122519(i);
                    sub_120d09(i + 1);
                }
            }
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 8) {
            sub_13d102();
            sub_110096(dat_171ee8[0], dat_1719cc * 255 / 10);
            sub_13d13e();
            dat_171cf8 = 0;
            dat_171d1d = 4;
        }
    } else {
        dat_171d25 = 0;
    }
}

/* 0x122a31: writes " ON" or "OFF" at the 25th character of a switch's line. */
void sub_122a31(int line)
{
    switch (line) {
    case 0:
        if (dat_1719dc != 0) {
            dat_171f30[line][24] = ' ';
            dat_171f30[line][25] = 'O';
            dat_171f30[line][26] = 'N';
        } else {
            dat_171f30[line][24] = 'O';
            dat_171f30[line][25] = 'F';
            dat_171f30[line][26] = 'F';
        }
        break;
    case 1:
        if (dat_335510 != 0) {
            dat_171f30[line][24] = ' ';
            dat_171f30[line][25] = 'O';
            dat_171f30[line][26] = 'N';
        } else {
            dat_171f30[line][24] = 'O';
            dat_171f30[line][25] = 'F';
            dat_171f30[line][26] = 'F';
        }
        break;
    case 2:
        if (dat_171bac != 0) {
            dat_171f30[line][24] = ' ';
            dat_171f30[line][25] = 'O';
            dat_171f30[line][26] = 'N';
        } else {
            dat_171f30[line][24] = 'O';
            dat_171f30[line][25] = 'F';
            dat_171f30[line][26] = 'F';
        }
        break;
    }
}

/* 0x122aa6: draws the screen with the three switches. Only the end differs:
 * the original jumps to the epilogue in 0x121069. */
void sub_122aa6(void)
{
    int y, i;

    sub_127cb1();
    sub_1208f1(12, dat_16169d);
    dat_3590ac = 0;
    for (i = 0, y = 48; i < 3; i++, y += 24) {
        sub_122a31(i);
        sub_120aa3(160, y, dat_171f30[i]);
    }
    sub_120aa3(160, 144, dat_161611);
}
