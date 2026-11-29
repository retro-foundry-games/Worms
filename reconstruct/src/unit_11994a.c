/* WRMS.EXE (Worms, Team17, 1995), code object, 0x11994a-0x11a431. It follows
 * unit_119612.c. */
#include <stdint.h>

#include "worms.h"

/* The current worm. */
#define WORM dat_33706a.field_04d8[dat_33706a.field_1876]

/* 24 bytes, as far as it is read here. */
typedef struct {
    int32_t field_00;
    uint8_t gap_04[20];
} rec16e1dc_t;
STATIC_ASSERT(rec16e1dc_t_size, sizeof(rec16e1dc_t) == 0x18);
/* 0x16e1dc: indexed by a worm's field_04. */
extern rec16e1dc_t dat_16e1dc[];
/* Per weapon: where in its line the stock is written. */
extern int32_t dat_16e08c[];
extern int32_t dat_172208, dat_172224;
/* " GENERATED LANDSCAPE : " */
extern char dat_164322[];
/* The two texts for a weapon's bounce, 12 bytes each of which are copied. */
extern char dat_164bf1[], dat_164bfe[];

/* unit_11041d.c calls the second parameter `unused`; it is given the
 * graphics at 0x1c6a50. */
extern void sub_12ba66(int arg);
extern void sub_12d136(int arg);
extern void sub_130479(int arg, int y);
extern void sub_1339da(void);

/* 0x11994a: fires: what the current worm's field_48 says, using up the weapon.
 * Weapons that need one of the records at 0x338032 or 0x338176 free do nothing
 * while it is taken. It ends in a jump to the epilogue in 0x118413. The cases'
 * order is that of the original's code, which is 3 bytes longer: it reuses the
 * worm's index in other places, allocates and orders stores differently, and
 * adds the weapon to the team's row before scaling. */
void sub_11994a(void)
{
    int worm, none;

    dat_16f6d0 = 1;
    switch (WORM.field_48) {
    case 0:
        if (dat_33706a.field_0fc8[0].field_00 == 0) {
            WORM.field_04 = WORM.field_08;
            WORM.field_00 = 0;
            sub_1197ab();
            sub_118323();
            sub_13b472(43, sub_118357(dat_33706a.field_1876), 255,
                       dat_33706a.field_1876);
        }
        break;
    case 4:
        if (dat_33706a.field_0fc8[9].field_00 == 0) {
            WORM.field_04 = 5;
            WORM.field_00 = 0;
            sub_1197ab();
            sub_118323();
        }
        break;
    case 36:
        if (dat_33706a.field_0fc8[9].field_00 == 0) {
            WORM.field_04 = 37;
            WORM.field_00 = 0;
            sub_1197ab();
            sub_118323();
        }
        break;
    case 67:
        WORM.field_04 = 68;
        WORM.field_00 = 0;
        sub_1197ab();
        sub_118323();
        break;
    case 54:
        WORM.field_04 = 55;
        WORM.field_00 = 0;
        sub_1197ab();
        if (dat_33706a.field_1208[dat_33706a.field_187a * 22 + dat_33706a.field_197e]
            == 0) {
            worm = dat_33706a.field_1876 & ~3;
            dat_33706a.field_04d8[worm].field_94 = 0;
            dat_33706a.field_04d8[worm + 1].field_94 = 0;
            dat_33706a.field_04d8[worm + 2].field_94 = 0;
            dat_33706a.field_04d8[worm + 3].field_94 = 0;
        }
        sub_118323();
        break;
    case 6:
        if (dat_33706a.field_0fc8[0].field_00 == 0) {
            dat_33706a.field_188a = 17;
            WORM.field_04 = WORM.field_08;
            WORM.field_00 = 0;
            dat_16f6bc = 0;
            if (dat_33706a.field_1a9a == 0) {
                dat_33706a.field_1a9a = 1;
                sub_1197ab();
            }
            sub_118323();
            dat_33706a.field_1a9e = 1;
            dat_33706a.field_1a96++;
            sub_13b472(12, sub_118357(dat_33706a.field_1876), 255,
                       dat_33706a.field_1876);
        }
        break;
    case 39:
        if (dat_33706a.field_0fc8[0].field_00 == 0) {
            dat_33706a.field_188a = 16;
            WORM.field_04 = WORM.field_08;
            WORM.field_00 = dat_16e1dc[WORM.field_04].field_00 * 16 + 16;
            dat_33706a.field_1926 = 84;
            dat_33706a.field_189e = 500;
            sub_1197ab();
            sub_118323();
        }
        break;
    case 47:
        if (dat_33706a.field_0fc8[0].field_00 == 0) {
            dat_33706a.field_188a = 16;
            WORM.field_04 = WORM.field_08;
            WORM.field_00 = dat_16e1dc[WORM.field_04].field_00 * 16 + 16;
            dat_33706a.field_1926 = 72;
            dat_33706a.field_189e = 500;
            sub_1197ab();
            sub_118323();
        }
        break;
    case 11:
        if (dat_33706a.field_0fc8[9].field_00 == 0) {
            sub_12ba66(11);
            dat_33706a.field_188a = 16;
            dat_33706a.field_1a9e = 1;
            sub_1197ab();
            sub_118323();
            dat_33706a.field_19da = 1;
            dat_172208 = 1;
        }
        break;
    case 51:
        if (dat_33706a.field_188a != 16) {
            sub_13b472(38, sub_118357(dat_33706a.field_1876), 255,
                       dat_33706a.field_1876);
            dat_33706a.field_1a92 = 250;
            sub_130479(WORM.field_20, WORM.field_1c - 512);
            dat_33706a.field_188a = 16;
            dat_33706a.field_1a9e = 1;
            sub_1197ab();
            sub_118323();
            dat_33706a.field_19da = 1;
        }
        break;
    case 16:
        sub_1197ab();
        sub_118323();
        dat_33706a.field_1a82 = 1;
        dat_33706a.field_1a02 = 1;
        dat_342c11 = 1;
        dat_33706a.field_18da = 21;
        dat_33706a.field_1a66 = 0;
        dat_33706a.field_188a = 17;
        WORM.field_00 = 0;
        if (dat_33706a.field_1896 > 16)
            WORM.field_04 = 19;
        else if (dat_33706a.field_1896 < -16)
            WORM.field_04 = 18;
        else
            WORM.field_04 = 17;
        break;
    case 20:
        sub_1197ab();
        sub_118323();
        dat_342c11 = 1;
        dat_33706a.field_18da = 21;
        dat_33706a.field_1a82 = 1;
        dat_33706a.field_188a = 17;
        dat_33706a.field_1a66 = 0;
        dat_33706a.field_1a02 = 1;
        WORM.field_04 = 21;
        WORM.field_00 = 0;
        break;
    case 25:
        dat_33706a.field_19de = 1;
        sub_1197ab();
        sub_118323();
        dat_33706a.field_188a = 17;
        WORM.field_00 = 0;
        WORM.field_04 = 26;
        break;
    case 31:
        sub_1197ab();
        sub_118323();
        dat_33706a.field_188a = 17;
        WORM.field_00 = 0;
        WORM.field_04 = 32;
        dat_33706a.field_1a82 = 1;
        dat_33706a.field_190e = 0;
        dat_33706a.field_1912 = 0;
        break;
    case 34:
        sub_1197ab();
        sub_118323();
        dat_33706a.field_188a = 17;
        WORM.field_00 = 0;
        WORM.field_04 = 35;
        sub_13b472(22, sub_118357(dat_33706a.field_1876), 255,
                   dat_33706a.field_1876);
        break;
    case 52:
        sub_118323();
        dat_33706a.field_188a = 17;
        WORM.field_00 = 0;
        WORM.field_04 = 53;
        break;
    case 43:
        if (dat_33706a.field_0fc8[0].field_00 == 0) {
            sub_1197ab();
            sub_118323();
            WORM.field_04 = WORM.field_08;
            WORM.field_00 = 0;
            dat_33706a.field_1946 = 4;
            dat_33706a.field_194a = dat_33706a.field_188a / 3;
            dat_33706a.field_194e = 0;
            sub_13b472(43, sub_118357(dat_33706a.field_1876), 255,
                       dat_33706a.field_1876);
        }
        break;
    case 56:
        if (dat_172224 == 0 && !sub_1197ed()) {
            dat_33706a.field_193a = 1;
            dat_33706a.field_188a = 16;
            sub_12d136(56);
            dat_33706a.field_1b12 = 50;
            dat_33706a.field_19a2 = WORM.field_18;
            dat_33706a.field_19a6 = WORM.field_1c - 0x800;
            dat_33706a.field_19aa = dat_33706a.field_19a2;
            dat_33706a.field_19ae = dat_33706a.field_19a6;
        } else {
            dat_33706a.field_188a = 16;
            dat_33706a.field_199e = 0;
        }
        break;
    case 62:
        sub_13b472(38, sub_118357(dat_33706a.field_1876), 255,
                   dat_33706a.field_1876);
        sub_1339da();
        dat_33706a.field_18ce = 0;
        dat_33706a.field_1a8e = 0;
        dat_33706a.field_1b16 = 1;
        dat_33706a.field_188a = 16;
        dat_33706a.field_19da = 1;
        dat_33706a.field_199e = 1;
        sub_1197ab();
        none = dat_33706a.field_1208[dat_33706a.field_187a * 22 + dat_33706a.field_197e] == 0;
        if (none) {
            worm = dat_33706a.field_1876 & ~3;
            dat_33706a.field_04d8[worm].field_98 = 0;
            dat_33706a.field_04d8[worm + 1].field_98 = 0;
            dat_33706a.field_04d8[worm + 2].field_98 = 0;
            dat_33706a.field_04d8[worm + 3].field_98 = 0;
        }
        sub_118323();
        break;
    }
}

/* 0x11a21b: writes the team's stock of the chosen weapon into its line: "(0)",
 * nothing for no end of it, "(-)" while its reinforcement is still to come, or
 * the number, "+" above 9. It ends in a jump to the epilogue in 0x118413. The
 * original adds the weapon to the team's row before scaling and allocates
 * differently. */
void sub_11a21b(char *text)
{
    int count;

    text += dat_16e08c[dat_33706a.field_197e];
    count = dat_33706a.field_1208[dat_33706a.field_187a * 22 + dat_33706a.field_197e];
    if (count == 0) {
        text[0] = '(';
        text[1] = '0';
        text[2] = ')';
    } else if (count == -1) {
        text[0] = ' ';
        text[1] = ' ';
        text[2] = ' ';
    } else {
        *text++ = '(';
        count = dat_33706a.field_1208[dat_33706a.field_187a * 22 + dat_33706a.field_197e];
        if ((dat_33706a.field_197e == 10
             && dat_171b6c * dat_16dcd3 > dat_33706a.field_1b42)
            || (dat_33706a.field_197e == 11
                && dat_171b68 * dat_16dcd3 > dat_33706a.field_1b42)
            || (dat_33706a.field_197e == 1
                && dat_171b70 * dat_16dcd3 > dat_33706a.field_1b42))
            *text++ = '-';
        else if (count > 9)
            *text++ = '+';
        else
            *text++ = count + '0';
        *text = ')';
    }
}

/* 0x11a30c: queues a message with 0x111989, unless dat_17278c is set. */
void sub_11a30c(char *text, int n, int time)
{
    if (dat_17278c == 0)
        sub_111989(text, dat_1c6a50, n, time);
}

/* 0x11a326: shows a line for 200 ticks (inferred), unless dat_17278c is set. */
void sub_11a326(const char *text)
{
    if (dat_17278c == 0) {
        sub_111915(text, dat_1c6a50);
        dat_3354fc = 200;
    }
}

/* 0x11a349: shows a line, twice as long and with two more settings. While
 * dat_17278c is set only the landscape's line is shown. */
void sub_11a349(char *text)
{
    if (dat_17278c == 0 || text == dat_164322) {
        sub_111915(text, dat_1c6a50);
        dat_33550c = 0x1400;
        dat_3354fc = 400;
        dat_3354e4 = 1;
    }
}

/* 0x11a38d: sets the fuse, 50 ticks a second, writing the seconds' digit at
 * `column` of the weapon's line, which it shows with no time limit
 * (inferred). */
void sub_11a38d(int fuse, char *line, int column)
{
    line[column] = fuse / 50 + '0';
    sub_11a349(line);
    dat_33706a.field_189a = fuse;
    if (dat_17278c == 0)
        dat_3354fc = -1;
    dat_33706a.field_1b4a = 1;
}

/* 0x11a3d5: sets the bounce, writing which into the weapon's line at `at`. */
void sub_11a3d5(int bounce, char *line, char *at)
{
    int i;

    if (bounce != 0) {
        for (i = 0; i < 12; i++)
            at[i] = dat_164bf1[i];
    } else {
        for (i = 0; i < 12; i++)
            at[i] = dat_164bfe[i];
    }
    sub_11a349(line);
    dat_33706a.field_199a = bounce;
    if (dat_17278c == 0)
        dat_3354fc = -1;
    dat_33706a.field_1b4a = 1;
}
