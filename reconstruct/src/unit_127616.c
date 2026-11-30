/* WRMS.EXE (Worms, Team17, 1995), code object, 0x127616-0x127dac: the teams'
 * results of a match, the time left drawn over the view, the end of a round,
 * the front end's tick of the game, the picture of a screen put back, and the
 * front end's pointer moved by the mouse. It continues the translation unit of
 * unit_120417.c (docs/units.md). */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>

#include "worms.h"

/* The two characters the time left is drawn from, and a terminator: the
 * initial value of 0x1276dd's. */
typedef struct {
    char text[3];
} text3_t;
STATIC_ASSERT(text3_t_size, sizeof(text3_t) == 3);
extern const text3_t dat_120414;

/* What 0x127a8d keeps of dat_33706a.field_1b16 and field_1a8e while dat_16dcc3
 * is set. */
extern int32_t dat_1721d0, dat_1721d4;
/* A flag that holds off the wait for a demonstration, and the seconds that wait
 * takes (0x12721c). */
extern int32_t dat_171ccc, dat_171cb8;
/* Per side: the rounds of the match it has won; dat_1719b8 of them win the
 * match. unit_120417.c writes its first two as int32_t of their own. */
extern int32_t dat_34366c[4];
/* Cleared with dat_171d15. */
extern int32_t dat_171d19;

void sub_127616(int winners);
void sub_127a63(void);
int sub_12789e(void);
void sub_127ce5(void);

/* 0x127616: adds a round to what is counted for the teams that played it, with
 * the sides of the bits of `winners` first: nothing for a demonstration, or
 * with dat_1719a8 set. Kept, not matched: only the end differs, the original
 * jumping to the epilogue at 0x12118d, in 0x121069; appended to unit_120417.c
 * after unit_126f6c.c, with 0x126783 a declaration, it matches
 * (docs/units.md). */
void sub_127616(int winners)
{
    int i, team;

    if (dat_1719a8 != 0 || dat_17278c != 0)
        return;
    for (i = 0; i < 4; i++) {
        team = dat_171d3c[i];
        if (team >= 0) {
            if ((winners & (1 << i)) != 0)
                dat_1717c8[team].field_04++;
            else
                dat_1717c8[team].field_08++;
            dat_1717c8[team].field_00++;
            dat_1717c8[team].field_0c += dat_34367c[i];
            dat_1717c8[team].field_10 += dat_34365c[i];
            dat_1717c8[team].field_14 = dat_1717c8[team].field_04 << 16;
            dat_1717c8[team].field_14 +=
                dat_1717c8[team].field_0c - dat_1717c8[team].field_10;
        }
    }
}

/* 0x1276dd: with dat_1719b4 set and dat_1719bc not 35, takes the round's time
 * left as minutes, or from 59 down as seconds, to two digits; and draws the
 * two characters at the top of the view, y lines down or cut off above it.
 * Seconds are drawn for the first half of each second only. Kept, not matched
 * (as 0x127616); only the end differs: the original's jumps go to 0x12118a
 * and 0x12118d, in 0x121069. */
void sub_1276dd(int y)
{
    text3_t time = dat_120414;
    int left, value, seconds, c;
    const uint8_t *glyph;

    left = sub_124b89();
    seconds = 0;
    if (dat_1719b4 != 0 && dat_1719bc != 35) {
        value = left;
        if (value < 0)
            value = 0;
        if (value > 99 * 60)
            value = 99 * 60;
        if (value > 59)
            value /= 60;
        else
            seconds = 1;
        sub_121013(time.text, value, 2);
        if (time.text[0] == ' ')
            time.text[0] = '0';
    }
    if (y > -10) {
        if (seconds == 0 || dat_17206b % 50 < 25) {
            c = sub_1207ed(time.text[0]);
            if (c < 64) {
                glyph = dat_34437c + c / 32 * (10 * 320) + c % 32 * 10;
                if (y < 0) {
                    glyph += -y * 320;
                    sub_14a1db(glyph, dat_25b2f0 + 150, y + 10, 0);
                } else {
                    sub_14a1db(glyph, dat_25b2f0 + 150 + y * 320, 10, 0);
                }
            }
            c = sub_1207ed(time.text[1]);
            if (c < 64) {
                glyph = dat_34437c + c / 32 * (10 * 320) + c % 32 * 10;
                if (y < 0) {
                    glyph += -y * 320;
                    sub_14a1db(glyph, dat_25b2f0 + 160, y + 10, 0);
                } else {
                    sub_14a1db(glyph, dat_25b2f0 + 160 + y * 320, 10, 0);
                }
            }
        }
    }
}

/* 0x12789e: once the round's tick has stopped (field_18d6 clear and nothing
 * left of field_1b12): finds who has won (0x127483), counts it, keeps what
 * 0x127a8d keeps, and opens the screen of the result: a round's, a match's, or
 * with dat_17206b at -1 or in a demonstration the main menu. Returns 0. Kept,
 * not matched (as 0x127616); only jumps to the shared epilogue differ: the
 * original ends in a jump to 0x12118d, and goes there too when field_18d6 is
 * set, where ours goes to its own return of 0. The original passes
 * `winners` to 0x124dea, which reads no argument; unit_120417.c defines it
 * without one. */
int sub_12789e(void)
{
    int i, winners;

    if (dat_17206b == -1) {
        sub_12174c();
        dat_33706a.field_18d6 = 0;
        dat_33706a.field_1b12 = 0;
    }
    if (sub_124b89() == 0 && dat_33706a.field_1a6e != 0) {
        dat_33706a.field_18d6 = 0;
        dat_33706a.field_1b12 = 0;
    }
    dat_33706a.field_1a6e = 0;
    if (dat_33706a.field_1b12 != 0 || dat_16f6c8 == 2 || dat_16f6c8 == 3)
        return 0;
    if (dat_33706a.field_18d6 != 0)
        return 0;
    dat_1721c8 = 1;
    winners = sub_127483();
    if (dat_172123 == 0)
        dat_171dbc = 1;
    if (winners != 0) {
        dat_1721c8 = 2;
        i = 0;
        while (i < 4) {
            if ((winners & (1 << i)) != 0) {
                dat_34366c[i]++;
                if (dat_34366c[i] >= dat_1719b8 || dat_17278c != 0)
                    dat_1721c8 = 3;
            }
            i++;
        }
        if (dat_1721c8 == 3)
            sub_127616(winners);
        if ((winners & 1) != 0)
            dat_16dcff[0].field_08++;
        if ((winners & 2) != 0)
            dat_16dcff[1].field_08++;
        if ((winners & 4) != 0)
            dat_16dcff[2].field_08++;
        if ((winners & 8) != 0)
            dat_16dcff[3].field_08++;
    }
    dat_16dcc3 = 1;
    sub_127e98();
    dat_1721d0 = dat_33706a.field_1b16;
    dat_33706a.field_1b16 = 1;
    dat_33706a.field_1a8e = 0;
    if (dat_17206b == -1 || dat_17278c != 0) {
        if (dat_17278c != 0)
            dat_171cb8 = 5;
        sub_120d73();
    } else {
        switch (dat_1721c8) {
        case 1:
            sub_124dea(winners);
            break;
        case 2:
            sub_125572(winners);
            break;
        case 3:
            sub_12577d(winners);
            break;
        }
    }
    sub_1204f8();
    return 0;
}

/* 0x127a63: clears what the front end counts for a screen that is opened. */
void sub_127a63(void)
{
    dat_16f6c8 = 0;
    dat_172244 = 0;
    dat_17223c = 0;
    dat_172248 = 0;
    dat_16f6bc = -16;
}

/* 0x127a8d: the front end's part of a tick of the game: counts the turn, opens
 * the menu of a round for Esc (a key in a demonstration ends it), starts a
 * match or a round that a screen has asked for by its number -1 to -3, ticks
 * the screen shown and the wait for a demonstration. */
void sub_127a8d(void)
{
    int key;

    dat_1721b4 = 0;
    sub_127338();
    dat_1719ac = dat_16dcc7 != 0;
    if (dat_17278c != 0 && (key = sub_11634e()) != 0) {
        dat_171cb8 = 30;
        dat_342bd8[1] = 1;
    }
    if (dat_171d1d == 0 && dat_171cf4 >= 168 && dat_171cd4 == 255) {
        if (dat_16dcc3 != 0) {
            dat_33706a.field_1b16 = dat_1721d0;
            dat_16dcc3 = 0;
            dat_33706a.field_1a8e = dat_1721d4;
        }
        if (dat_342bd8[1] != 0 && dat_16dccb == 0 && dat_16f6b8 == 0
            && dat_16f6c8 != 3) {
            dat_33706a.field_18a2 = 0;
            dat_16dcc3 = 1;
            dat_17211f = dat_33706a.field_18de;
            sub_127e98();
            dat_1721d0 = dat_33706a.field_1b16;
            dat_33706a.field_1b16 = 1;
            dat_1721d4 = dat_33706a.field_1a8e;
            dat_33706a.field_1a8e = 0;
            if (dat_17278c != 0)
                sub_120d73();
            else
                sub_12503f();
            sub_1204f8();
        } else {
            sub_12789e();
        }
    }
    if (dat_171d1d == -1 && dat_171cf4 >= 168 && dat_171cd4 == 0) {
        sub_1152d1();
        sub_1270df();
        dat_16dcc3 = 0;
        dat_33706a.field_1b16 = 0;
        dat_33706a.field_1a8e = 0;
        dat_171d1d = 0;
    }
    if (dat_171d1d == -2 && dat_171cf4 >= 168 && dat_171cd4 == 0) {
        sub_1152d1();
        sub_126def();
        dat_16dcc3 = 0;
        dat_33706a.field_1b16 = 0;
        dat_33706a.field_1a8e = 0;
        dat_171d1d = 0;
    }
    if (dat_171d1d == -3 && dat_171cf4 >= 168 && dat_171cd4 == dat_171cd8) {
        sub_1152d1();
        dat_16dcc3 = 0;
        dat_33706a.field_1b16 = 0;
        dat_33706a.field_1a8e = 0;
        dat_171d1d = 0;
    }
    if (dat_16dcc3 != 0)
        sub_127ebd();
    sub_122299();
    dat_16dcc7 = dat_1719ac != 0;
    sub_12721c();
}

/* 0x127cb1: clears the highlights of dat_343cfc, and copies the 320x168
 * picture at 0x1dcf50 over the view. */
void sub_127cb1(void)
{
    int i;

    sub_120cc6();
    dat_171d15 = 0;
    dat_171d19 = 0;
    dat_171d29 = 0;
    for (i = 0; i < 168 * 320; i += 4)
        *(int32_t *)(dat_34a3bc + i) = *(const int32_t *)(dat_1dcf50 + i);
}

/* 0x127ce5: unless dat_16dd3f is set, moves the front end's pointer by what the
 * mouse has moved, within 0 to 317 and 0 to 167, and notes whether the mouse
 * moved or a button is held. Kept, not matched (as 0x127616); only the jumps
 * to the shared epilogue differ. */
void sub_127ce5(void)
{
    int x, y;

    if (dat_16dd3f != 0)
        return;
    x = dat_3354f4 - dat_335504;
    y = dat_3354f0 - dat_335508;
    if (x != 0 || y != 0 || dat_3354e0 != 0 || dat_3354dc != 0)
        dat_171ccc = 1;
    else
        dat_171ccc = 0;
    dat_171cc4 += x;
    dat_171cc8 += y;
    if (dat_171cc4 < 0)
        dat_171cc4 = 0;
    if (dat_171cc8 < 0)
        dat_171cc8 = 0;
    if (dat_171cc8 > 167)
        dat_171cc8 = 167;
    if (dat_171cc4 > 317)
        dat_171cc4 = 317;
}
