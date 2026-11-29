/* WRMS.EXE (Worms, Team17, 1995), code object, 0x122f5b-0x123212: the saved
 * settings loaded, saved and reset, and the screen that asks for which. It
 * continues the translation unit of unit_1204e4.c: its functions jump among
 * that unit's epilogues. */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>

#include "worms.h"

/* dat_335510 as it was when the settings were last saved. */
extern int32_t dat_1719e0;
/* The file of settings, or 0; which of the three things the screen was asked
 * to do; and a value that 0x1231b4 clears. */
extern char *dat_171f73;
extern int32_t dat_171f77, dat_171f7b;
/* A second block of 0x12d8 bytes that can be saved, laid out as the one at
 * 0x1709e0 (inferred). */
extern saved_t dat_357dbc;
extern char dat_161706[], dat_161713[], dat_161720[];

extern void sub_13af91(int rate);

int sub_122f40(const char *name);
void sub_123146(void);

/* 0x122f5b: puts the settings into effect: two volumes, and the video mode if
 * it is not the one saved. */
void sub_122f5b(void)
{
    sub_13d102();
    sub_13c425(dat_1719cc * 255 / 10);
    sub_13d13e();
    sub_13af91(dat_1719d4 * 1000 + 5000);
    if (dat_1719e0 != dat_335510) {
        dat_335510 ^= 1;
        sub_12074d();
        dat_16dcbf = 0;
        sub_1129b6(dat_335510);
        sub_1207aa();
    }
}

/* 0x122fdf: saves the settings. Returns 0. */
int sub_122fdf(void)
{
    dat_1719e0 = dat_335510;
    if (dat_171f73 != 0)
        sub_1167a4(dat_171f73, dat_1709e0, sizeof(saved_t));
    return 0;
}

/* 0x12300b: saves the second block to the same file. Returns 0. */
int sub_12300b(void)
{
    dat_1719e0 = dat_335510;
    if (dat_171f73 != 0)
        sub_1167a4(dat_171f73, &dat_357dbc, sizeof(saved_t));
    return 0;
}

/* 0x123037: if the file is there, sets the defaults, loads it over them and
 * puts the settings into effect. Returns 0. */
int sub_123037(void)
{
    if (dat_171f73 != 0 && sub_122f40(dat_171f73) != 0) {
        *(saved_t *)dat_1709e0 = dat_16f708;
        sub_11666b(dat_171f73, dat_1709e0);
        sub_122f5b();
    }
    return 0;
}

/* 0x12307c: sets the defaults and puts them into effect. */
void sub_12307c(void)
{
    *(saved_t *)dat_1709e0 = dat_16f708;
    sub_122f5b();
}

/* 0x123099: one tick of the screen with a button held: lines 1 to 3 choose
 * what is to be done; lines 5 and 6 leave the screen. The original's code is
 * the same but for its registers (the 14 the loop stores is in ECX, which it
 * also saves, ours in EDI) and its jumps to the epilogue at 0x12118d, in
 * 0x121069. */
void sub_123099(void)
{
    int i;

    if (dat_3354e0 != 0 || dat_3354dc != 0) {
        for (i = 0; i < 3; i++) {
            if (sub_120b1c(dat_171cc4, dat_171cc8) == i + 1) {
                dat_171f77 = i;
                dat_171cf8 = 0;
                dat_171d1d = 14;
            }
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 5) {
            dat_171cf8 = 0;
            dat_171d1d = 40;
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 6) {
            dat_171cf8 = 0;
            dat_171d1d = 4;
        }
    } else {
        dat_171d25 = 0;
    }
}

/* 0x123146: draws what was chosen as a question, and two answers. */
void sub_123146(void)
{
    sub_127cb1();
    dat_3590ac = 0;
    switch (dat_171f77) {
    case 0:
        sub_1208f1(78, dat_161706);
        break;
    case 1:
        sub_1208f1(78, dat_161713);
        break;
    case 2:
        sub_1208f1(78, dat_161720);
        break;
    }
    sub_120aa3(144, 90, dat_1615bb);
    sub_120aa3(176, 90, dat_1615bf);
}

/* 0x1231b4: opens the screen that asks. Only the end differs: the original
 * jumps to 0x1223b8, in 0x122366. */
void sub_1231b4(void)
{
    sub_123146();
    dat_171f7b = 0;
    dat_171cc4 = 176;
    dat_171cc8 = 96;
    dat_171d1d = 14;
    dat_171cf0 = 168;
    dat_171cf4 = -168;
    dat_171cf8 = 1;
    dat_171cfc = dat_33706a.field_1b1a;
}
