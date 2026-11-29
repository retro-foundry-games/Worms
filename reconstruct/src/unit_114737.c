/* WRMS.EXE (Worms, Team17, 1995), code object, 0x114737-0x114de0. In the same
 * translation unit as unit_11041d.c (docs/units.md). */
#include <stdint.h>

#include "worms.h"

/* An entry of the weapon panel, two pages of 12. unit_114080.c's
 * entry16f3b4_t is the same record. */
typedef struct {
    char *text;
    void (*select)(void);
    int32_t icon;          /* offset of its picture, none if negative */
    int32_t field_0c;
    int32_t weapon;        /* -1 if it is not a weapon, inferred */
} panel_entry_t;
STATIC_ASSERT(panel_entry_t_size, sizeof(panel_entry_t) == 0x14);

extern char dat_16414c[];
extern int32_t dat_16dcdf, dat_16dd43, dat_16dd47, dat_16dd4f, dat_16dd53;
extern int32_t dat_16dd57, dat_16dd5b, dat_16dd5f, dat_16dd63, dat_16dd67;
extern int32_t dat_16f60c, dat_16f610, dat_16f614, dat_16f618;
extern panel_entry_t dat_16f3b4[];
extern int32_t dat_171b68, dat_171b6c, dat_171b70;
extern uint8_t dat_1d5750[];
extern uint8_t dat_22c7f0[];
extern int32_t dat_3354b0, dat_3354b4, dat_3354c8, dat_3354e0, dat_3354e8;
extern uint8_t dat_342c11;

extern int sub_118357(int worm);
extern void sub_11a30c(char *text, int n, int time);
extern void sub_11a349(char *text);
extern void sub_11a51b(void);
extern void sub_13b472(int sound, int pan, int volume, int worm);

/* 0x114737: opens the weapon panel, or closes it. Store scheduling and register
 * allocation differ; the original exits through shared epilogue 0x111478. */
void sub_114737(void)
{
    if (dat_16dd43 == 0) {
        dat_16f60c = dat_33706a.field_1b1a;
        dat_33706a.field_1b4a = 1;
        dat_16dd43 = 1;
        dat_16dd4f = 0;
        dat_16dd53 = 0;
        dat_16dd5f = 0;
        dat_16dd67 = 1;
        dat_16dda7 = 0;
        dat_3354e4 = 1;
        dat_33706a.field_04d8[dat_33706a.field_1876].field_50 = 0;
        dat_33706a.field_1b16 = 1;
        dat_16dd63 = -1;
        dat_33706a.field_197a = 0;
        dat_3354fc = -1;
        dat_16dd47 = -2;
        dat_33706a.field_18de = 0;
        dat_33550c = 0x1400;
    } else {
        dat_16dd47 = 2;
        dat_16dd53 = 1;
    }
    sub_13b472(30, sub_118357(dat_33706a.field_1876), 255, dat_33706a.field_1876);
}

/* 0x114817: puts the panel away at once. */
void sub_114817(void)
{
    dat_16dda7 = 0;
    dat_16dd47 = 0;
    dat_16dd43 = 0;
    dat_16dd67 = 0;
    dat_16dd53 = 0;
    dat_16dd4b = 176;
}

/* 0x114847: takes the entry under the cursor, if it may be taken. Extra saved
 * registers and team-row scaling differ, and its exits tail-merge into 114817;
 * the original keeps its own epilogue. Reordered locals and flat indexing did
 * not resolve that, so the direct form stays. */
void sub_114847(void)
{
    int icon;
    int weapon;

    icon = dat_16f3b4[dat_16dd4f * 12 + dat_16dd63].icon;
    weapon = dat_16f3b4[dat_16dd4f * 12 + dat_16dd63].weapon;
    if (icon < 0 && weapon != -1)
        return;
    if (icon < 0)
        return;
    if (weapon != -1 && dat_33706a.field_1208[dat_33706a.field_187a][weapon] == 0)
        return;
    if (dat_16f3b4[dat_16dd4f * 12 + dat_16dd63].weapon == 10
        && dat_171b6c * dat_16dcd3 > dat_33706a.field_1b42)
        return;
    if (dat_16f3b4[dat_16dd4f * 12 + dat_16dd63].weapon == 11
        && dat_171b68 * dat_16dcd3 > dat_33706a.field_1b42)
        return;
    if (dat_16f3b4[dat_16dd4f * 12 + dat_16dd63].weapon == 1
        && dat_171b70 * dat_16dcd3 > dat_33706a.field_1b42)
        return;
    dat_16dda7 = 0;
    dat_16dd47 = 2;
    dat_16dd43 = 0;
    dat_33706a.field_1a8e = 50;
    dat_16dd53 = 0;
    dat_33706a.field_188a = 16;
    dat_3354e8 = 1;
    dat_3354e0 = 1;
    dat_342c11 = 0;
    if (dat_16dcc3 != 0) {
        sub_11a51b();
    } else if (dat_16f3b4[dat_16dd4f * 12 + dat_16dd63].icon >= 0) {
        dat_16f3b4[dat_16dd4f * 12 + dat_16dd63].select();
        dat_33706a.field_199e = 0;
    }
    sub_13b472(30, sub_118357(dat_33706a.field_1876), 255, dat_33706a.field_1876);
}

/* 0x114a32: draws the page's 12 icons, the one under the cursor blinking.
 * Loop addressing and register allocation differ; the original also exits
 * through shared epilogue 0x111478. */
void sub_114a32(void)
{
    int i;
    int blink;

    if (dat_16f614 == 0)
        return;
    for (i = 0; i < 12; i++) {
        if (dat_16f3b4[dat_16dd4f * 12 + i].icon >= 0) {
            blink = 0;
            if (dat_16dd4f * 12 + i == dat_16dd4f * 12 + dat_16dd5f && dat_16dd47 == 0
                && dat_16f610 < 8)
                blink = 0x3c00;
            sub_118117(dat_1d5750 + dat_16f3b4[dat_16dd4f * 12 + i].icon + blink,
                       dat_25b2f0, 16 + i * 24, dat_16dd4b, 24, 24, 320, 320);
        }
    }
    dat_16f614 = 0;
}

/* 0x114ae1: slides the panel. Three closing-state stores are scheduled
 * differently; the original exits through shared epilogue 0x111478. */
void sub_114ae1(void)
{
    int ticks;

    ticks = dat_33706a.field_1b1a - dat_16f60c;
    dat_16f60c = dat_33706a.field_1b1a;
    if (ticks == 0)
        ticks = 1;
    dat_16dd4b += ticks * dat_16dd47;
    if (dat_16dd4b < 132) {
        dat_16dd47 = 0;
        dat_16dd4b = 132;
    }
    if (dat_16dd4b > 176) {
        dat_16dd4b = 176;
        if (dat_16dd53 != 0 && dat_33706a.field_1872 != 0) {
            dat_16dd47 = -2;
            dat_16dd63 = -1;
            dat_16dd4f = (dat_16dd4f + 1) & 1;
        } else {
            dat_16dd47 = 0;
            dat_16dd67 = 0;
            if (dat_33706a.field_1872 == 0) {
                dat_16dd43 = 0;
                dat_16dd53 = 0;
                dat_16dd4f = 0;
                dat_33706a.field_18ce = 0;
                sub_11a30c(dat_16414c, 0, 50);
                dat_33706a.field_1b12 = 50;
                dat_33706a.field_199e = 1;
                dat_33706a.field_1a7e = 1;
                sub_13b472(45, sub_118357(dat_33706a.field_1876), 255,
                           dat_33706a.field_1876);
            }
        }
    }
    dat_16f614 = 1;
    dat_16f610 = (dat_16f610 + 1) & 15;
}

/* 0x114c24: draws the pointer. */
void sub_114c24(void)
{
    if (dat_16f618 != 0) {
        sub_118117(dat_22c7f0, dat_25b2f0, dat_3354b4, dat_3354b0, 16, 13, 320, 320);
        dat_16f618 = 0;
    }
}

/* 0x114c65: follows the pointer over the panel. Call/store scheduling differs;
 * the original exits through shared epilogue 0x111478. */
void sub_114c65(void)
{
    int x;
    int y;

    if (dat_16dd57 < 0x40)
        dat_16dd57 = 0x40;
    if (dat_16dd57 > 0x4a0)
        dat_16dd57 = 0x4a0;
    if (dat_16dd5b < 0)
        dat_16dd5b = 0;
    if (dat_16dd5b > 0x48)
        dat_16dd5b = 0x48;
    x = dat_16dd57 / 4;
    y = dat_16dd5b / 4 + dat_16dd4b;
    dat_3354c8 = 0;
    if (dat_16dcc3 == 0) {
        dat_3354b4 = x;
        dat_3354b0 = y;
        dat_16f618 = 1;
    }
    dat_16dd5f = (x - 16) / 24;
    if (dat_16dd5f != dat_16dd63 || dat_16dcdf != 0) {
        dat_16dd63 = dat_16dd5f;
        if (dat_16f3b4[dat_16dd4f * 12 + dat_16dd5f].field_0c == 0
            && dat_16f3b4[dat_16dd4f * 12 + dat_16dd5f].weapon != -1) {
            dat_33706a.field_197e = dat_16f3b4[dat_16dd4f * 12 + dat_16dd5f].weapon;
            dat_33706a.field_1982 = dat_16f3b4[dat_16dd4f * 12 + dat_16dd5f].text;
            sub_11a21b(dat_16f3b4[dat_16dd4f * 12 + dat_16dd5f].text);
        }
        sub_11a349(dat_16f3b4[dat_16dd4f * 12 + dat_16dd5f].text);
        dat_3354fc = -1;
    }
    if (dat_16dcdf != 0)
        dat_16dcdf--;
}
