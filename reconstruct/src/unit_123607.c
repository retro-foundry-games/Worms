/* WRMS.EXE (Worms, Team17, 1995), code object, 0x123607-0x123c02: the button
 * held on the ranking's screen, the question about clearing the league's
 * statistics, and the first page of the game options. It continues the
 * translation unit of unit_1204e4.c: its functions jump among that unit's
 * epilogues. */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>

#include "worms.h"

/* The first page of the game options: its settings (meanings inferred from
 * their values), and its eleven lines. */
extern int32_t dat_1719ac, dat_1719b0, dat_1719b4, dat_1719b8, dat_1719bc,
    dat_1719c8, dat_171a3c, dat_171a40;
extern char *dat_171fa3[11];
extern char dat_161798[], dat_16177b[];

void sub_123755(int line);
void sub_1238e2(void);

/* 0x123607: one tick of the ranking's screen: line 1 leaves it. */
void sub_123607(void)
{
    if (dat_3354e0 != 0 || dat_3354dc != 0) {
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 1) {
            dat_171cf8 = 0;
            dat_171d1d = 1;
        }
    } else {
        dat_171d25 = 0;
    }
}

/* 0x12364a: draws the question and opens its screen. Only the end differs:
 * the original jumps to 0x1231f1, in 0x1231b4. */
void sub_12364a(void)
{
    dat_171cc4 = 176;
    dat_171cc8 = 96;
    sub_127cb1();
    dat_3590ac = 0;
    sub_1208f1(78, dat_16177b);
    sub_120aa3(144, 90, dat_1615bb);
    sub_120aa3(176, 90, dat_1615bf);
    dat_171d1d = 8;
    dat_171cf0 = 168;
    dat_171cf4 = -168;
    dat_171cf8 = 1;
    dat_171cfc = dat_33706a.field_1b1a;
}

/* 0x1236c3: one tick of that screen: line 1 clears the counts, line 2 does
 * not, and both leave. Only the ends differ: the original jumps to 0x12118e,
 * in 0x121069, and to 0x122010, in 0x121ead. */
void sub_1236c3(void)
{
    if (dat_3354e0 != 0) {
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 1) {
            sub_120fde();
            dat_171cf8 = 0;
            dat_171d1d = 5;
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 2) {
            dat_171cf8 = 0;
            dat_171d1d = 5;
        }
    }
}

/* 0x123755: writes the value of one of the first page's lines into it. Line 8
 * has none. The code map lists no jump table at 0x123729. */
void sub_123755(int line)
{
    switch (line) {
    case 0:
        sub_121013(dat_171fa3[line] + 27, dat_1719b8, 3);
        break;
    case 1:
        if (dat_1719bc < 35) {
            sub_121013(dat_171fa3[line] + 27, dat_1719bc, 3);
        } else {
            dat_171fa3[line][27] = 'O';
            dat_171fa3[line][28] = 'F';
            dat_171fa3[line][29] = 'F';
        }
        break;
    case 2:
        if (dat_1719c0 < 70) {
            sub_121013(dat_171fa3[line] + 27, dat_1719c0, 3);
        } else {
            dat_171fa3[line][27] = 'O';
            dat_171fa3[line][28] = 'F';
            dat_171fa3[line][29] = 'F';
        }
        break;
    case 3:
        if (dat_1719b0 != 0) {
            dat_171fa3[line][24] = 'R';
            dat_171fa3[line][25] = 'A';
            dat_171fa3[line][26] = 'N';
            dat_171fa3[line][27] = 'D';
            dat_171fa3[line][28] = 'O';
            dat_171fa3[line][29] = 'M';
        } else {
            dat_171fa3[line][24] = ' ';
            dat_171fa3[line][25] = 'T';
            dat_171fa3[line][26] = 'E';
            dat_171fa3[line][27] = 'A';
            dat_171fa3[line][28] = 'M';
            dat_171fa3[line][29] = 'S';
        }
        break;
    case 4:
        if (dat_171a3c != 0) {
            sub_121013(dat_171fa3[line] + 27, dat_171a3c, 3);
        } else {
            dat_171fa3[line][27] = 'O';
            dat_171fa3[line][28] = 'F';
            dat_171fa3[line][29] = 'F';
        }
        break;
    case 5:
        if (dat_1719ac != 0) {
            dat_171fa3[line][27] = ' ';
            dat_171fa3[line][28] = 'O';
            dat_171fa3[line][29] = 'N';
        } else {
            dat_171fa3[line][27] = 'O';
            dat_171fa3[line][28] = 'F';
            dat_171fa3[line][29] = 'F';
        }
        break;
    case 6:
        if (dat_1719b4 != 0) {
            dat_171fa3[line][27] = ' ';
            dat_171fa3[line][28] = 'O';
            dat_171fa3[line][29] = 'N';
        } else {
            dat_171fa3[line][27] = 'O';
            dat_171fa3[line][28] = 'F';
            dat_171fa3[line][29] = 'F';
        }
        break;
    case 7:
        if (dat_1719c8 != 0) {
            dat_171fa3[line][27] = ' ';
            dat_171fa3[line][28] = 'O';
            dat_171fa3[line][29] = 'N';
        } else {
            dat_171fa3[line][27] = 'O';
            dat_171fa3[line][28] = 'F';
            dat_171fa3[line][29] = 'F';
        }
        break;
    case 8:
        break;
    case 9:
        if (dat_171a40 != 0) {
            dat_171fa3[line][27] = ' ';
            dat_171fa3[line][28] = 'O';
            dat_171fa3[line][29] = 'N';
        } else {
            dat_171fa3[line][27] = 'O';
            dat_171fa3[line][28] = 'F';
            dat_171fa3[line][29] = 'F';
        }
        break;
    case 10:
        if (dat_171a44 != 0) {
            dat_171fa3[line][27] = ' ';
            dat_171fa3[line][28] = 'O';
            dat_171fa3[line][29] = 'N';
        } else {
            dat_171fa3[line][27] = 'O';
            dat_171fa3[line][28] = 'F';
            dat_171fa3[line][29] = 'F';
        }
        break;
    }
}

/* 0x1238e2: draws the first page of the game options. Only the end differs:
 * the original jumps to 0x122b04, in the code before 0x122b0e. */
void sub_1238e2(void)
{
    int i, y;

    sub_127cb1();
    sub_12092c(160, 0, dat_161798);
    dat_3590ac = 0;
    i = 0;
    while (i < 11) {
        sub_123755(i);
        if (i < 8)
            y = i * 12 + 15;
        else if (i == 8)
            y = 140;
        else
            y = (i - 1) * 12 + 15;
        sub_120aa3(160, y, dat_171fa3[i]);
        i++;
    }
    sub_120aa3(215, 157, dat_161611);
    sub_120aa3(105, 157, dat_161651);
}

/* 0x123974: opens the first page. Only the end differs: the original jumps
 * to 0x12239b, in 0x122366. */
void sub_123974(void)
{
    dat_171cc4 = 105;
    dat_171cc8 = 161;
    sub_1238e2();
    dat_171d1d = 5;
    dat_171cf0 = 168;
    dat_171cf4 = -168;
    dat_171cf8 = 1;
    dat_171cfc = dat_33706a.field_1b1a;
}

/* 0x1239dd: one tick of the first page. With a button held, every 36 ticks,
 * the line pointed at steps its setting, up with the button of dat_3354e0 and
 * down with the other; line 9 goes to screen 8. Lines 12 and 13 leave for the
 * screens 4 and 41. Only the ends differ: the original jumps to 0x1224f0, in
 * 0x1223c2, to 0x12118d, in 0x121069, and to 0x122a20, in 0x1229a6. */
void sub_1239dd(void)
{
    int step, elapsed, i;

    if (dat_3354e0 != 0 || dat_3354dc != 0) {
        if (dat_3354e0 != 0)
            step = 1;
        else
            step = -1;
        elapsed = dat_33706a.field_1b1a - dat_171d25;
        if (elapsed > 35)
            dat_171d25 = dat_33706a.field_1b1a;
        if (elapsed > 35) {
            for (i = 0; i < 11; i++) {
                if (sub_120b1c(dat_171cc4, dat_171cc8) == i + 1) {
                    switch (i) {
                    case 0:
                        dat_1719b8 += step;
                        if (dat_1719b8 < 1)
                            dat_1719b8 = 9;
                        if (dat_1719b8 > 9)
                            dat_1719b8 = 1;
                        break;
                    case 1:
                        dat_1719bc += step * 5;
                        if (dat_1719bc < 5)
                            dat_1719bc = 35;
                        if (dat_1719bc > 35)
                            dat_1719bc = 5;
                        break;
                    case 2:
                        dat_1719c0 += step * 10;
                        if (dat_1719c0 < 10)
                            dat_1719c0 = 70;
                        if (dat_1719c0 > 70)
                            dat_1719c0 = 10;
                        dat_33706a.field_18d2 = dat_1719c0 * 50;
                        break;
                    case 3:
                        dat_1719b0 ^= 1;
                        break;
                    case 4:
                        dat_171a3c += step;
                        if (dat_171a3c < 0)
                            dat_171a3c = 8;
                        if (dat_171a3c > 8)
                            dat_171a3c = 0;
                        break;
                    case 5:
                        dat_1719ac ^= 1;
                        break;
                    case 6:
                        dat_1719b4 ^= 1;
                        break;
                    case 7:
                        dat_1719c8 ^= 1;
                        break;
                    case 8:
                        dat_171cf8 = 0;
                        dat_171d1d = 8;
                        break;
                    case 9:
                        dat_171a40 ^= 1;
                        break;
                    case 10:
                        dat_171a44 ^= 1;
                        break;
                    }
                    sub_123755(i);
                    sub_120d09(i + 1);
                }
            }
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 12) {
            dat_171cf8 = 0;
            dat_171d1d = 4;
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 13) {
            dat_171cf8 = 0;
            dat_171d1d = 41;
        }
    } else {
        dat_171d25 = 0;
    }
}
