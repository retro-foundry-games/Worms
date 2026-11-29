/* WRMS.EXE (Worms, Team17, 1995), code object, 0x124011-0x124426: the third
 * page of the game options and the screen of the challenge missions. It
 * continues the translation unit of unit_1204e4.c: its functions jump among
 * that unit's epilogues. */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>
#include <string.h>

#include "worms.h"

#pragma intrinsic(strcat)

/* The third page's settings (meanings not known) and its five lines. */
extern int32_t dat_171b94, dat_171b98, dat_171b9c, dat_171ba0, dat_171ba4;
extern char *dat_171ffb[5];
extern char dat_1617bb[], dat_1617d0[], dat_1617e2[], dat_1617ec[];
/* The line with the password; what is typed starts at its 10th character. */
extern char dat_34399c[];

extern int sub_14a29d(char *buf, const char *format, ...);
/* 0x123c02 and 0x123c75 write a setting at the 28th character of a line. */
extern void sub_123c02(char **lines, int on, int line);
extern void sub_123c75(char **lines, int level, int line);

void sub_124011(int line);
void sub_124127(void);
void sub_124300(void);

/* 0x124011: writes the value of one of the third page's lines into it. The
 * code is the original's. It has two jump tables end to end, 5 entries at
 * 0x123fe9 and 5 at 0x123ffd, which bytematch.py takes for one table of ours
 * that is too long. */
void sub_124011(int line)
{
    switch (line) {
    case 0:
        sub_123c75(dat_171ffb, dat_171b94, line);
        break;
    case 1:
        sub_123c02(dat_171ffb, dat_171b98, line);
        break;
    case 2:
        switch (dat_171b9c) {
        case 0:
            dat_171ffb[line][27] = 'O';
            dat_171ffb[line][28] = 'F';
            dat_171ffb[line][29] = 'F';
            break;
        case 1:
            dat_171ffb[line][27] = ' ';
            dat_171ffb[line][28] = ' ';
            dat_171ffb[line][29] = '1';
            break;
        case 2:
            dat_171ffb[line][27] = ' ';
            dat_171ffb[line][28] = ' ';
            dat_171ffb[line][29] = '2';
            break;
        case 3:
            dat_171ffb[line][27] = ' ';
            dat_171ffb[line][28] = ' ';
            dat_171ffb[line][29] = '3';
            break;
        case 4:
            dat_171ffb[line][27] = ' ';
            dat_171ffb[line][28] = ' ';
            dat_171ffb[line][29] = 'R';
            break;
        }
        break;
    case 3:
        sub_123c02(dat_171ffb, dat_171ba0, line);
        break;
    case 4:
        sub_123c02(dat_171ffb, dat_171ba4, line);
        break;
    }
}

/* 0x124127: draws the third page of the game options. Only the end differs:
 * the original jumps to 0x122aff, in the code before 0x122b0e. */
void sub_124127(void)
{
    int i, y;

    sub_127cb1();
    sub_12092c(160, 0, dat_1617bb);
    dat_3590ac = 0;
    for (i = 0, y = 51; i < 5; i++, y += 12) {
        sub_124011(i);
        sub_120aa3(160, y, dat_171ffb[i]);
    }
    sub_120aa3(160, 147, dat_161611);
}

/* 0x124187: opens the third page. Only the end differs: the original jumps to
 * 0x12239b, in 0x122366. */
void sub_124187(void)
{
    dat_171cc4 = 160;
    dat_171cc8 = 151;
    sub_124127();
    dat_171d1d = 42;
    dat_171cf0 = 168;
    dat_171cf4 = -168;
    dat_171cf8 = 1;
    dat_171cfc = dat_33706a.field_1b1a;
}

/* 0x1241d5: one tick of the third page, as 0x1239dd of the first: line 1
 * steps through 0 to 3, line 3 through 0 to 4, the others flip. Only the ends
 * differ: the original jumps to 0x1224f0, in 0x1223c2, and to 0x12118d, in
 * 0x121069. */
void sub_1241d5(void)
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
            for (i = 0; i < 5; i++) {
                if (sub_120b1c(dat_171cc4, dat_171cc8) == i + 1) {
                    switch (i) {
                    case 0:
                        dat_171b94 = (dat_171b94 + step) & 3;
                        break;
                    case 1:
                        dat_171b98 ^= 1;
                        break;
                    case 2:
                        dat_171b9c += step;
                        if (dat_171b9c < 0)
                            dat_171b9c = 4;
                        dat_171b9c %= 5;
                        break;
                    case 3:
                        dat_171ba0 ^= 1;
                        break;
                    case 4:
                        dat_171ba4 ^= 1;
                        break;
                    }
                    sub_124011(i);
                    sub_120d09(i + 1);
                }
            }
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 6) {
            dat_171cf8 = 0;
            dat_171d1d = 4;
        }
    } else {
        dat_171d25 = 0;
    }
}

/* 0x124300: draws the chosen mission's text and its password. Only the end
 * differs: the original jumps to 0x122b04, in the code before 0x122b0e. */
void sub_124300(void)
{
    int i, y;

    sub_127cb1();
    sub_12092c(160, 0, dat_16157f);
    dat_3590ac = 0;
    for (i = 0, y = 42; i < 8; i++, y += 12)
        sub_1208f1(y, dat_17293c[dat_1745f6].text[i]);
    sub_1208f1(24, dat_17293c[dat_1745f6].title);
    sub_14a29d(dat_34399c, dat_1617d0);
    sub_120aa3(100, 153, dat_34399c);
    sub_14a29d(dat_34399c, dat_1617e2);
    strcat(dat_34399c, dat_17293c[dat_1745f6].password);
    sub_120d09(1);
    sub_120aa3(265, 153, dat_1617ec);
}

/* 0x1243ec: opens the screen of the mission. Only the end differs: the
 * original jumps to 0x12239b, in 0x122366. */
void sub_1243ec(void)
{
    dat_171cc4 = 265;
    dat_171cc8 = 157;
    sub_124300();
    dat_171d1d = 43;
    dat_171cf0 = 168;
    dat_171cf4 = -168;
    dat_171cf8 = 1;
    dat_171cfc = dat_33706a.field_1b1a;
}
