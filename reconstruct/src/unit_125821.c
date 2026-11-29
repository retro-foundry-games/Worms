/* WRMS.EXE (Worms, Team17, 1995), code object, 0x125821-0x125f35: the match's
 * statistics with its four awards, the screen that shows them and can save the
 * status, and the credits with the routines for their enciphered lines. It
 * continues the translation unit of unit_1204e4.c: its functions jump among
 * that unit's epilogues. Judged joined to the files before it, 0x125cb4
 * matches. */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "worms.h"

/* The text that takes an award's number, as an automatic array starts (see
 * unit_12503f.c). */
typedef struct {
    char text[7];
} text7_t;
STATIC_ASSERT(text7_t_size, sizeof(text7_t) == 7);
extern const text7_t dat_1203fd;

/* On the screen of the statistics: ticks until it closes after saving, ticks of
 * the countdown that saves, and a flag that takes "EXIT" out of use
 * (inferred; nothing found sets it). */
extern int32_t dat_172150, dat_172154, dat_17214c;
/* The credits' lines, each character moved up by the line's number plus 1. */
extern char *dat_172158[11];
extern char dat_161909[], dat_16191c[], dat_161927[], dat_161935[],
    dat_1618f8[], dat_161943[], dat_16194f[], dat_161953[], dat_161730[];

extern int sub_122fdf(void);
extern void sub_13b093(void);

void sub_125821(void);
void sub_125c57(void);
void sub_125e33(int n);

/* 0x125821: finds the worms of the match's four awards and draws each that has
 * one: its name and a number. A tie goes to the later worm. Unless a switch of
 * the table's screen or dat_17278c is set, the match's counts are added to the
 * teams' records. A fifth value is looked for and never used. The body differs:
 * the winners and their values take other stack slots and registers; the
 * original keeps "shown" in the slot of the name's last position and tests it
 * there, where ours knows it in a register, shares more of the four cases and
 * is 47 bytes shorter; and it ends in a jump to the epilogue at 0x12118d. */
void sub_125821(void)
{
    char name[17];
    text7_t kills = dat_1203fd;
    int best_value = 0, best_worm = 0;
    int useless_value = 0x7fffffff, useless_worm = 0;
    int shot_value = 0, shot_worm = 0;
    int violent_value = 0, violent_worm = 0;
    int unused_value = 0;
    int title_y, line_y, gap;
    int i, j, k, value, last, shown, c;

    for (i = 0; i < dat_16dcd3 * 4; i++) {
        if (dat_34369c[i].field_18 != 0 && dat_34369c[i].field_2c != 0) {
            value = ((dat_34369c[i].field_24 - dat_34369c[i].field_20) << 16)
                    + dat_34369c[i].field_24;
            if (value >= best_value) {
                best_worm = i;
                best_value = value;
            }
            value = dat_34369c[i].field_24 << 8
                    | (1 - dat_33706a.field_04d8[i].field_7c);
            if (value <= useless_value) {
                useless_worm = i;
                useless_value = value;
            }
            value = (dat_34369c[i].field_1c << 16) + dat_34369c[i].field_24;
            if (value >= shot_value) {
                shot_worm = i;
                shot_value = value;
            }
            value = (dat_34369c[i].field_04 << 16) + dat_34369c[i].field_24;
            if (value >= violent_value) {
                violent_worm = i;
                violent_value = value;
            }
            value = (dat_34369c[i].field_08 << 16)
                    + (0xffff - dat_34369c[i].field_24);
            if (value >= unused_value)
                unused_value = value;
            if (dat_1719a8 == 0 && dat_17278c == 0) {
                dat_1709e0[dat_171d3c[i / 4]].field_6e[i % 4 + 1] +=
                    dat_34369c[i].field_28;
                dat_1709e0[dat_171d3c[i / 4]].field_5a[i % 4 + 1] +=
                    dat_34369c[i].field_04;
                dat_1709e0[dat_171d3c[i / 4]].field_96[i % 4 + 1]++;
            }
        }
    }

    title_y = 24;
    line_y = 36;
    gap = 0;
    for (k = 0; k < 4; k++) {
        last = 0;
        for (j = 0; j < 16; j++) {
            switch (k) {
            case 0:
                c = dat_16df3a[best_worm][j];
                if (best_value == 0)
                    c = '-';
                break;
            case 1:
                c = dat_16df3a[shot_worm][j];
                if (shot_value == 0)
                    c = '-';
                break;
            case 2:
                c = dat_16df3a[violent_worm][j];
                if (violent_value == 0)
                    c = '-';
                break;
            case 3:
                c = dat_16df3a[useless_worm][j];
                if (useless_value == 0x7fffffff)
                    c = '-';
                break;
            }
            if (c != ' ')
                last = j;
            name[j] = c;
        }
        name[last + 1] = 0;
        shown = 0;
        switch (k) {
        case 0:
            if (best_value != 0) {
                sub_121013(kills.text + 1, dat_34369c[best_worm].field_04, 2);
                shown = 1;
            }
            break;
        case 1:
            if (shot_value != 0) {
                sub_121013(kills.text + 1, dat_34369c[shot_worm].field_1c, 2);
                shown = 1;
            }
            break;
        case 2:
            if (violent_value != 0) {
                sub_121013(kills.text + 1, dat_34369c[violent_worm].field_04,
                           2);
                shown = 1;
            }
            break;
        case 3:
            if (useless_value != 0x7fffffff) {
                sub_121013(kills.text + 1, dat_34369c[useless_worm].field_04,
                           2);
                shown = 1;
            }
            break;
        }
        if (shown != 0) {
            switch (k) {
            case 0:
                sub_1208f1(title_y + gap, dat_161909);
                break;
            case 1:
                sub_1208f1(title_y + gap, dat_16191c);
                break;
            case 2:
                sub_1208f1(title_y + gap, dat_161927);
                break;
            case 3:
                sub_1208f1(title_y + gap, dat_161935);
                break;
            }
            sub_12092c(90, line_y + gap, name);
            sub_12092c(260, line_y + gap, kills.text);
            title_y += 24;
            line_y += 24;
            gap += 6;
        }
    }
}

/* 0x125c57: draws the screen of the statistics; the two choices are left out
 * while it is saving or about to close. */
void sub_125c57(void)
{
    sub_127cb1();
    dat_3590ac = 0;
    sub_1208f1(0, dat_1618f8);
    sub_125821();
    if (dat_172150 == 0 && dat_172154 == 0) {
        sub_120aa3(266, 144, dat_161611);
        sub_120aa3(114, 144, dat_161943);
    }
}

/* 0x125cb4: opens that screen with its tune. Only the end differs: the
 * original jumps to the epilogue at 0x1226dd, in 0x1223c2. */
void sub_125cb4(void)
{
    dat_171cc4 = 120;
    dat_171cc8 = 150;
    dat_172154 = 0;
    dat_172150 = 0;
    sub_125c57();
    dat_171d1d = 23;
    dat_171cf0 = 168;
    dat_171cf4 = -168;
    dat_171cf8 = 1;
    dat_171cfc = dat_33706a.field_1b1a;
    sub_13d102();
    sub_110096(dat_171ee8[12], dat_1719cc * 255 / 10);
    sub_13d13e();
}

/* 0x125d4e: one tick of it: line 1 leaves, line 2 saves the status after 4
 * ticks, with the screen left 100 or so ticks later. */
void sub_125d4e(void)
{
    if (dat_172154 != 0) {
        dat_172154--;
        if (dat_172154 == 0) {
            dat_171cf8 = 0;
            dat_171d1d = 1;
        } else if (dat_172154 > 96) {
            sub_125c57();
        }
    } else if (dat_172150 != 0) {
        dat_172150--;
        if (dat_172150 == 0) {
            sub_122fdf();
            dat_171cf8 = 0;
            dat_171d1d = 1;
        } else {
            sub_125c57();
            sub_1208f1(144, dat_161730);
        }
    } else if (dat_3354e0 != 0) {
        if (dat_17214c == 0 && sub_120b1c(dat_171cc4, dat_171cc8) == 1) {
            dat_171cf8 = 0;
            dat_171d1d = 1;
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 2)
            dat_172150 = 4;
    }
}

/* 0x125e33: deciphers line n of the credits, up to 32 characters. */
void sub_125e33(int n)
{
    int i;

    for (i = 0; i < 32 && dat_172158[n][i] != 0; i++)
        dat_172158[n][i] += n + 1;
}

/* 0x125e5f: prints every line of the credits deciphered and exits; nothing
 * found calls it. */
void sub_125e5f(void)
{
    int i;

    sub_116a7f(3);
    sub_1164ee();
    sub_11630c();
    sub_13b093();
    for (i = 0; i < 11; i++) {
        sub_125e33(i);
        printf(dat_16194f, dat_172158[i]);
    }
    exit(1);
}

/* 0x125eb1: enciphers line n; nothing found calls it. */
void sub_125eb1(int n)
{
    int i;

    for (i = 0; i < 32 && dat_172158[n][i] != 0; i++)
        dat_172158[n][i] -= n + 1;
}

/* 0x125edd: draws the credits. Its last call and epilogue are jumped to from
 * 0x125370. */
void sub_125edd(void)
{
    int i, y;

    sub_127cb1();
    sub_12092c(160, 0, dat_161953);
    dat_3590ac = 0;
    for (i = 0, y = 18; i < 11; i++, y += 12)
        sub_1208f1(y, dat_172158[i]);
    sub_120aa3(160, 150, dat_161651);
}
