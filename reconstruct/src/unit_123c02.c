/* WRMS.EXE (Worms, Team17, 1995), code object, 0x123c02-0x124011: the second
 * page of the game options. It continues the translation unit of
 * unit_1204e4.c: its functions jump among that unit's epilogues. */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>

#include "worms.h"

/* The second page's settings that only the page itself is seen to use
 * (worms.h has the others), and its eleven lines. */
extern int32_t dat_171b74, dat_171b78, dat_171b84, dat_171b88, dat_171b90;
extern char *dat_171fcf[11];
extern char dat_1617a6[];

void sub_123c02(char **lines, int on, int line);
void sub_123c31(char **lines, int value, int line);
void sub_123c75(char **lines, int level, int line);
void sub_123d01(int line);
void sub_123d95(void);

/* 0x123c02: writes " ON" or "OFF" at the 28th character of a line. */
void sub_123c02(char **lines, int on, int line)
{
    if (on != 0) {
        lines[line][27] = ' ';
        lines[line][28] = 'O';
        lines[line][29] = 'N';
    } else {
        lines[line][27] = 'O';
        lines[line][28] = 'F';
        lines[line][29] = 'F';
    }
}

/* 0x123c31: the same, with one digit, or "OFF" for 0. */
void sub_123c31(char **lines, int value, int line)
{
    if (value == 0) {
        lines[line][27] = 'O';
        lines[line][28] = 'F';
        lines[line][29] = 'F';
    } else {
        lines[line][27] = ' ';
        lines[line][28] = ' ';
        lines[line][29] = value + '0';
    }
}

/* 0x123c75: the same, with one of four levels by name. */
void sub_123c75(char **lines, int level, int line)
{
    switch (level) {
    case 0:
        lines[line][27] = 'O';
        lines[line][28] = 'F';
        lines[line][29] = 'F';
        break;
    case 1:
        lines[line][27] = 'M';
        lines[line][28] = 'I';
        lines[line][29] = 'N';
        break;
    case 2:
        lines[line][27] = 'M';
        lines[line][28] = 'E';
        lines[line][29] = 'D';
        break;
    case 3:
        lines[line][27] = 'M';
        lines[line][28] = 'A';
        lines[line][29] = 'X';
        break;
    }
}

/* 0x123d01: writes the value of one of the second page's lines into it. */
void sub_123d01(int line)
{
    switch (line) {
    case 0:
        sub_123c31(dat_171fcf, dat_171b68, line);
        break;
    case 1:
        sub_123c31(dat_171fcf, dat_171b6c, line);
        break;
    case 2:
        sub_123c31(dat_171fcf, dat_171b70, line);
        break;
    case 3:
        sub_123c75(dat_171fcf, dat_171b74, line);
        break;
    case 4:
        sub_123c75(dat_171fcf, dat_171b78, line);
        break;
    case 5:
        sub_123c02(dat_171fcf, dat_171b7c, line);
        break;
    case 6:
        sub_123c31(dat_171fcf, dat_171b80, line);
        break;
    case 7:
        sub_123c02(dat_171fcf, dat_171b84, line);
        break;
    case 8:
        sub_123c02(dat_171fcf, dat_171b88, line);
        break;
    case 9:
        sub_123c02(dat_171fcf, dat_171b8c, line);
        break;
    case 10:
        sub_123c02(dat_171fcf, dat_171b90, line);
        break;
    }
}

/* 0x123d95: draws the second page of the game options. Only the end differs:
 * the original jumps into 0x1238e2, to its last two calls. */
void sub_123d95(void)
{
    int i, y;

    sub_127cb1();
    sub_12092c(160, 0, dat_1617a6);
    dat_3590ac = 0;
    for (i = 0, y = 15; i < 11; i++, y += 12) {
        sub_123d01(i);
        sub_120aa3(160, y, dat_171fcf[i]);
    }
    sub_120aa3(215, 157, dat_161611);
    sub_120aa3(105, 157, dat_161651);
}

/* 0x123deb: opens the second page. Only the end differs: the original jumps
 * to 0x12239b, in 0x122366. */
void sub_123deb(void)
{
    dat_171cc4 = 105;
    dat_171cc8 = 161;
    sub_123d95();
    dat_171d1d = 41;
    dat_171cf0 = 168;
    dat_171cf4 = -168;
    dat_171cf8 = 1;
    dat_171cfc = dat_33706a.field_1b1a;
}

/* 0x123e51: one tick of the second page, as 0x1239dd of the first: lines 1 to
 * 5 and 7 step through 0 to 3, the others flip. Only the ends differ: the
 * original jumps to 0x1207a4, in 0x12074d. */
void sub_123e51(void)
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
                        dat_171b68 = (dat_171b68 + step) & 3;
                        break;
                    case 1:
                        dat_171b6c = (dat_171b6c + step) & 3;
                        break;
                    case 2:
                        dat_171b70 = (dat_171b70 + step) & 3;
                        break;
                    case 3:
                        dat_171b74 = (dat_171b74 + step) & 3;
                        break;
                    case 4:
                        dat_171b78 = (dat_171b78 + step) & 3;
                        break;
                    case 5:
                        dat_171b7c ^= 1;
                        break;
                    case 6:
                        dat_171b80 = (dat_171b80 + step) & 3;
                        break;
                    case 7:
                        dat_171b84 ^= 1;
                        break;
                    case 8:
                        dat_171b88 ^= 1;
                        break;
                    case 9:
                        dat_171b8c ^= 1;
                        break;
                    case 10:
                        dat_171b90 ^= 1;
                        break;
                    }
                    sub_123d01(i);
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
            dat_171d1d = 42;
        }
    } else {
        dat_171d25 = 0;
    }
}
