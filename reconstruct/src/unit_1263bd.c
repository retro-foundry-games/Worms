/* WRMS.EXE (Worms, Team17, 1995), code object, 0x1263bd-0x126bac: a team's
 * flag drawn, the ticks of the screen of a team's names with a button held, of
 * the main menu and of the screen at 0x126905, and the front end's tick, which
 * calls the current screen's. It continues the translation unit of
 * unit_120417.c (docs/units.md). */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>

#include "worms.h"

/* The pictures of the flags: 13x14 pixels each, side by side every 16 pixels
 * of 320-wide lines. */
extern uint8_t dat_200c30[];

void sub_1263bd(void);
void sub_126423(void);
void sub_126783(void);
void sub_126905(void);

/* 0x1263bd: draws the flag of team dat_171d21 on the view, at (268, 94). The
 * number of the flag is the first 4 bytes of the team's record in
 * dat_171a50. Only the end differs: the original jumps to 0x12118a, in
 * 0x121069, ours to an end of its own. */
void sub_1263bd(void)
{
    int x, y;
    const uint8_t *src;
    uint8_t *dst;

    src = dat_200c30 + *(int32_t *)dat_171a50[dat_171d21] * 16;
    dst = dat_34a3bc + 94 * 320 + 268;
    for (y = 0; y < 14; y++) {
        for (x = 0; x < 13; x++)
            dst[x] = src[x];
        src += 320;
        dst += 320;
    }
}

/* 0x126423: one tick of the screen of a team's names: takes a key, and with a
 * button held, once in 36 ticks: lines 1 to 5 start typing into that line;
 * line 6 steps a value of 0 to 3, 7 and 8 go to the team before and after, 10
 * steps a number of 75 to 500 by 25, 11 blanks the team, 12 steps the flag and
 * 13 the name of a picture. Line 9 leaves, whether or not the 36 ticks have
 * passed; before they have, the original tests a line number that has not been
 * set. Only the end differs: the original's jumps go to the epilogue at
 * 0x12118d, in 0x121069, ours to its own. */
void sub_126423(void)
{
    int elapsed, step, line, i;
    const char *name;

    elapsed = dat_33706a.field_1b1a - dat_171d25;
    sub_126256();
    if (dat_3354e0 != 0 || dat_3354dc != 0) {
        if (dat_3354e0 != 0)
            step = 1;
        else
            step = -1;
        if (elapsed > 35) {
            line = sub_120b1c(dat_171cc4, dat_171cc8);
            if (line < 6 && line != dat_171d29) {
                if (sub_1261ba()) {
                    sub_11632f();
                    sub_12605b(line);
                    if (dat_171d29 != 0)
                        dat_16dd3f = 1;
                }
            }
            if (line == 6) {
                dat_171728[dat_171d21] += step;
                if (dat_171728[dat_171d21] > 3)
                    dat_171728[dat_171d21] = 0;
                if (dat_171728[dat_171d21] < 0)
                    dat_171728[dat_171d21] = 3;
                sub_120969(6, -1, -1, dat_171d6c[dat_171728[dat_171d21]]);
                sub_120d09(6);
                dat_171d25 = dat_33706a.field_1b1a;
            }
            if (line == 7) {
                if (sub_1261ba()) {
                    dat_171d21 = (dat_171d21 - 1) & 15;
                    sub_121ca1();
                    sub_120d09(line);
                    dat_171d25 = dat_33706a.field_1b1a;
                }
            }
            if (line == 8) {
                if (sub_1261ba()) {
                    dat_171d21 = (dat_171d21 + 1) & 15;
                    sub_121ca1();
                    sub_120d09(line);
                    dat_171d25 = dat_33706a.field_1b1a;
                }
            }
            if (line == 10) {
                dat_171778[dat_171d21] += step * 25;
                if (dat_171778[dat_171d21] > 500)
                    dat_171778[dat_171d21] = 75;
                if (dat_171778[dat_171d21] < 75)
                    dat_171778[dat_171d21] = 500;
                sub_121013(dat_171d31 + 7, dat_171778[dat_171d21], 3);
                sub_120d09(10);
                dat_171d25 = dat_33706a.field_1b1a;
            }
            if (line == 11) {
                sub_121df5();
                sub_121ca1();
                sub_120d09(line);
                dat_171d25 = dat_33706a.field_1b1a;
            }
            if (line == 12) {
                *(int32_t *)dat_171a50[dat_171d21] += step;
                if (*(int32_t *)dat_171a50[dat_171d21] < 0)
                    *(int32_t *)dat_171a50[dat_171d21] = 7;
                *(int32_t *)dat_171a50[dat_171d21] %= 8;
                sub_1263bd();
                dat_171d25 = dat_33706a.field_1b1a;
            }
            if (line == 13) {
                if (dat_16f704 == -1)
                    sub_116cd4(dat_161687);
                dat_16f704 += step;
                if (dat_16f704 < 0)
                    dat_16f704 = dat_16f692 - 1;
                dat_16f704 = dat_16f704 % dat_16f692;
                name = dat_342dd8[dat_16f704];
                sub_121c51(name, dat_171dd8 + 16);
                for (i = 0; i < 8; i++)
                    dat_171a50[dat_171d21][4 + i] = name[i];
                sub_120d09(13);
                dat_171d25 = dat_33706a.field_1b1a;
            }
        }
        if (line == 9) {
            if (sub_1261ba()) {
                dat_171cf8 = 0;
                dat_171d1d = 1;
            }
        }
    } else {
        dat_171d25 = 0;
    }
}

/* 0x126783: one tick of the main menu. Lines 1 and 7, which need 0x120d4b's
 * answer, go to screen 10, 7 to the challenge mode from its first mission; 7
 * and 8 are not looked at while dat_1727f8 is set. Only the jumps differ: the
 * original's go to the epilogue at 0x12118d, in 0x121069, and for line 8 to
 * 0x126768, in 0x126423, as ours does. */
void sub_126783(void)
{
    if (dat_3354e0 != 0) {
        if (sub_120d4b() && sub_120b1c(dat_171cc4, dat_171cc8) == 1) {
            dat_171cf8 = 0;
            dat_171d1d = 10;
            dat_16f6fc = 0;
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 2) {
            dat_171cf8 = 0;
            dat_171d1d = 3;
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 3) {
            dat_171cf8 = 0;
            dat_171d1d = 2;
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 4) {
            dat_171cf8 = 0;
            dat_171d1d = 4;
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 5) {
            dat_171cf8 = 0;
            dat_171d1d = 11;
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 6) {
            dat_171cf8 = 0;
            dat_171d1d = 16;
        }
        if (dat_1727f8 == 0 && sub_120d4b()) {
            if (sub_120b1c(dat_171cc4, dat_171cc8) == 7) {
                dat_171cf8 = 0;
                dat_171d1d = 10;
                dat_16f6fc = 1;
                dat_1745f6 = 0;
            }
            if (sub_120b1c(dat_171cc4, dat_171cc8) == 8) {
                dat_171cf8 = 0;
                dat_171d1d = 44;
            }
        }
    }
}

/* 0x126905: one tick of a screen with two lines: line 1 starts a fade
 * (0x12051a), line 2 leaves for screen 1. */
void sub_126905(void)
{
    if (dat_3354e0 != 0) {
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 1)
            sub_12051a();
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 2) {
            dat_171cf8 = 0;
            dat_171d1d = 1;
        }
    }
}

/* 0x126a11: one tick of the front end, unless dat_171ce4 is set: highlights the
 * line pointed at, except where screens 3 and 10 leave the highlight as it is,
 * and calls the current screen's tick. */
void sub_126a11(void)
{
    int line;

    if (dat_171ce4 != 0)
        return;
    line = sub_120b1c(dat_171cc4, dat_171cc8);
    if (!((dat_171d1d == 10 && line <= 8 && line != 0)
          || (dat_171d1d == 3 && line <= 5 && line != 0)
          || (dat_171d1d == 10 && line == 10 && dat_3590a0 <= 1
              && (dat_16f6fc == 0 || dat_3590a0 < 1))))
        sub_120cdd(line);
    switch (dat_171d1d) {
    case 1:
        sub_126783();
        break;
    case 2:
        sub_126905();
        break;
    case 3:
        sub_126423();
        break;
    case 4:
        sub_124986();
        break;
    case 5:
        sub_1239dd();
        break;
    case 6:
        sub_1223c2();
        break;
    case 7:
        sub_122701();
        break;
    case 8:
        sub_1236c3();
        break;
    case 9:
        sub_122b48();
        break;
    case 10:
        sub_12145d();
        break;
    case 11:
        sub_125f6f();
        break;
    case 12:
        sub_123099();
        break;
    case 14:
        sub_123212();
        break;
    case 15:
        sub_121fb1();
        break;
    case 16:
        sub_123607();
        break;
    case 20:
        sub_124e5a();
        break;
    case 21:
        sub_125636();
        break;
    case 22:
        sub_1257b7();
        break;
    case 23:
        sub_125d4e();
        break;
    case 30:
        sub_1250c5();
        break;
    case 40:
        sub_122d5e();
        break;
    case 41:
        sub_123e51();
        break;
    case 42:
        sub_1241d5();
        break;
    case 43:
        sub_12456b();
        break;
    case 44:
        sub_124750();
        break;
    case 45:
        sub_124896();
        break;
    case 46:
        sub_12602b();
        break;
    }
}
