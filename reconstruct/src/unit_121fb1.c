/* WRMS.EXE (Worms, Team17, 1995), code object, 0x121fb1-0x1223c2: the screen of the weapons' starting
 * stocks, and the two codes typed on it that turn the cheat on and off. It
 * continues the translation unit of unit_1204e4.c: its functions jump to the
 * epilogue in 0x121069. */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>

#include "worms.h"

/* The lines that are changed while the cheat is on, and what each of three of
 * the lines of dat_171e0a reads with the cheat on and off. */
extern char dat_171e52[11], dat_171e5d[11], dat_171e68[11], dat_171e73[11],
    dat_171e7e[11], dat_171e89[11];
/* The stocks 20, 18 and 19, in that order, kept while the cheat is off. */
extern int32_t dat_171e94, dat_171e98, dat_171e9c;
/* How much of each code has been typed, and the two codes. */
extern int32_t dat_171ea0, dat_171ea4;
extern uint8_t dat_171ea8[6], dat_171eae[6];
extern char dat_161668[];

extern void sub_121013(char *dst, int value, int width);
extern void sub_121df5(void);

void sub_1220a0(void);
void sub_1222e1(int on);

/* 0x121fb1: one tick of the screen of a team's names with a button held: line
 * 1 blanks the team, and lines 1 and 2 leave the screen (inferred). Only the
 * end differs: the original jumps to the epilogue in 0x121069. */
void sub_121fb1(void)
{
    if (dat_3354e0 != 0) {
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 1) {
            sub_121df5();
            dat_171cf8 = 0;
            dat_171d1d = 3;
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 2) {
            dat_171cf8 = 0;
            dat_171d1d = 3;
        }
    }
}

/* 0x122021: writes a stock into 3 characters: " ON" if it is negative, "OFF"
 * if it is 0, else the number. */
void sub_122021(char *dst, int value)
{
    if (value < 0) {
        dst[0] = ' ';
        dst[1] = 'O';
        dst[2] = 'N';
    } else if (value == 0) {
        dst[0] = 'O';
        dst[1] = 'F';
        dst[2] = 'F';
    } else {
        sub_121013(dst, value, 3);
    }
}

/* 0x12204e: writes the stock of line n at the 12th character of the line. With
 * the cheat on, lines 3, 5 and 9 show the stocks 20, 18 and 19. */
void sub_12204e(int n)
{
    int stock;

    stock = n;
    if (dat_16f700 != 0) {
        switch (n) {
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
    if (n < 18)
        sub_122021(dat_171e0a[n] + 11, dat_1719e4[stock]);
}

/* 0x1220a0: draws the screen: 18 lines in two columns. */
void sub_1220a0(void)
{
    int i, y;

    sub_127cb1();
    sub_12092c(160, 0, dat_161668);
    dat_3590ac = 0;
    y = 24;
    i = 0;
    while (i < 18) {
        sub_12204e(i);
        sub_120aa3(80, y, dat_171e0a[i++]);
        sub_12204e(i);
        sub_120aa3(240, y, dat_171e0a[i]);
        i++;
        y += 12;
    }
    sub_120aa3(160, 144, dat_161611);
}

/* 0x122122: with the cheat on, sets three values of every worm. */
void sub_122122(void)
{
    int i;

    if (dat_16f700 != 0)
        for (i = 0; i < 16; i++) {
            dat_33706a.field_04d8[i].field_90 = 1;
            dat_33706a.field_04d8[i].field_94 = 1;
            dat_33706a.field_04d8[i].field_98 = 1;
        }
}

/* 0x122153: gives every team the starting stocks 18 to 20. */
void sub_122153(void)
{
    int team;

    for (team = 0; team < 4; team++) {
        dat_33706a.field_1208[team * 22 + 20] = dat_1719e4[20];
        dat_33706a.field_1208[team * 22 + 18] = dat_1719e4[18];
        dat_33706a.field_1208[team * 22 + 19] = dat_1719e4[19];
    }
}

/* 0x1222e1: turns the cheat on or off, if that is a change: the stocks 18 to
 * 20, three of the screen's lines, and the screen if it is shown. It stands
 * here in the source, ahead of 0x122211: for the tail call in 0x122299 the
 * compiler moves the code from its entry to the first jump behind that
 * function, and leaves the other arm and the end here, at 0x122186. */
void sub_1222e1(int on)
{
    int i;

    if (on != dat_16f700) {
        dat_16f700 = on;
        if (on != 0) {
            sub_1145d4();
            dat_1719e4[20] = dat_171e94;
            dat_1719e4[18] = dat_171e98;
            dat_1719e4[19] = dat_171e9c;
            sub_122153();
            for (i = 0; i < 11; i++) {
                dat_171e0a[3][i] = dat_171e68[i];
                dat_171e0a[5][i] = dat_171e52[i];
                dat_171e0a[9][i] = dat_171e7e[i];
            }
        } else {
            sub_1146e1();
            dat_171e94 = dat_1719e4[20];
            dat_1719e4[20] = 0;
            dat_171e98 = dat_1719e4[18];
            dat_1719e4[18] = 0;
            dat_171e9c = dat_1719e4[19];
            dat_1719e4[19] = 0;
            sub_122153();
            for (i = 0; i < 11; i++) {
                dat_171e0a[3][i] = dat_171e73[i];
                dat_171e0a[5][i] = dat_171e5d[i];
                dat_171e0a[9][i] = dat_171e89[i];
            }
        }
        if (dat_171d1d == 6 && dat_16dcc3 != 0)
            sub_1220a0();
    }
}

/* 0x122211: takes a key and returns 1 when the first code has been typed, 2
 * when the second has, and else 0. */
int sub_122211(void)
{
    uint8_t key;

    key = sub_11634e();
    if (key != 0) {
        if (key == dat_171ea8[dat_171ea0])
            dat_171ea0++;
        else
            dat_171ea0 = 0;
        if (key == dat_171eae[dat_171ea4])
            dat_171ea4++;
        else
            dat_171ea4 = 0;
    }
    if (dat_171ea0 > 5) {
        dat_171ea0 = 0;
        dat_171ea4 = 0;
        return 1;
    }
    if (dat_171ea4 > 5) {
        dat_171ea0 = 0;
        dat_171ea4 = 0;
        return 2;
    }
    return 0;
}

/* 0x122299: on the screen of stocks, or on screen 0 while neither dat_16dccb
 * nor dat_16dcc3 is set, looks for the codes. */
void sub_122299(void)
{
    if ((dat_171d1d == 6 && dat_16dcc3 != 0)
        || (dat_16dccb == 0 && dat_16dcc3 == 0 && dat_171d1d == 0)) {
        switch (sub_122211()) {
        case 1:
            sub_1222e1(1);
            break;
        case 2:
            sub_1222e1(0);
            break;
        }
    }
}

/* 0x122366: opens the screen of stocks. Only the end differs: the original
 * jumps to the epilogue at 0x12118d, in 0x121069. */
void sub_122366(void)
{
    dat_171cc4 = 160;
    dat_171cc8 = 150;
    sub_1220a0();
    dat_171d1d = 6;
    dat_171cf0 = 168;
    dat_171cf4 = -168;
    dat_171cf8 = 1;
    dat_171cfc = dat_33706a.field_1b1a;
}
