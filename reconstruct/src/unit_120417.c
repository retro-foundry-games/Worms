/* WRMS.EXE (Worms, Team17, 1995), code object, 0x120417-0x128003: the VGA's
 * retraces and palette, the palette's fades, text in the 10-pixel font, the
 * table of lines on the view, the front end's screens (the table of teams, a
 * team's names and typing them, its flag, the weapons' starting stocks, the
 * audio options, the custom files, loading and saving, the ranking, the game
 * options, the challenge mode and the worm options), the round's time, the quit
 * options, the results of a round and of a match, the statistics, the credits
 * and the artists of the custom levels, the main menu, the front end's tick,
 * the opening of its screens, what is set up for a round, what is counted per
 * worm and per side, the start of a match, the wait before a demonstration,
 * the time left drawn over the view, the front end's pointer, a check of the
 * credits, and the front end's screen sliding in and over the view. */
/* One translation unit, which starts at 0x1203b1 with data in the code object
 * (initial values of automatic arrays, not in this file) and ends after
 * 0x127ce5 and by 0x128055 (docs/units.md). It is cut at 0x128003, the
 * candidate the data favours; that is not shown. Compiled with -ox, without
 * -oa (docs/bytematching.md). The original's shared epilogue that most jumps
 * of 0x1204f8-0x127ce5 reach is at 0x12118d, in 0x121069, and ours keeps its
 * copy there too. A jump into a tail that itself ends in a jump matches only
 * when everything between has the original's length. */
/* wcc-flags: -zq -ox -s -5r */
#include <conio.h>
#include <i86.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "worms.h"

#pragma intrinsic(inp, outp)
#pragma intrinsic(strcat)

extern int32_t dat_171ce8, dat_171cec;

/* The characters of glyphs 0x2e onwards; no terminator. */
extern char dat_171d00[17];
/* The palette that the 32-step fades work from. */
extern uint8_t dat_343f7c[0x400];

/* Per entry of dat_343cfc: while it is not 0, 0x120c75 and 0x120d09 draw the
 * line from the font's second sheet. */
extern int32_t dat_343c7c[32];


/* Whether the line at the bottom of the view is shown. */
extern int32_t dat_35909c;

/* Lines of text the screens show. */
extern char dat_161514[], dat_161526[], dat_16153b[],
    dat_161545[], dat_161550[], dat_16155c[], dat_161569[], dat_161571[],
    dat_16158e[], dat_1615a1[], dat_1615ae[], dat_1615c2[],
    dat_1615da[], dat_1615f3[], dat_161616[], dat_16162e[], dat_161633[],
    dat_161638[], dat_16164c[], dat_161656[], dat_16165c[];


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

/* The lines of the audio options, and of the screen with three switches. */
extern char *dat_171ec4[7];
extern char *dat_171f30[3];
/* On the audio screen: two more volumes (inferred), a sound effect and a
 * track, both numbers that the screen steps through. */
extern int32_t dat_171ee0, dat_171ee4;
/* The first of the three switches of 0x122a31; the others are dat_335510 and
 * dat_171bac. */
extern int32_t dat_1719dc;
extern char dat_161678[], dat_16169d[];


/* On the list of custom files, the name of the kind that is listed, and 1 for
 * the first kind or 0 for the second. The lines of the screen for loading and
 * saving. */
extern char dat_171f3c[11];
extern int32_t dat_171f47;
extern char *dat_171f4b[5];
extern char dat_1616ac[], dat_1616c1[], dat_1616c4[], dat_1616da[],
    dat_1616e5[], dat_1616f0[], dat_161703[];

/* dat_335510 as it was when the settings were last saved. */
extern int32_t dat_1719e0;
/* Which of the three things the screen that asks was asked to do. The action
 * that is about to be done: 1 saves and 2 loads, in the low half, once the high
 * half, a countdown, is used up (0x1231b4 clears it). And ticks until the
 * screen closes after an action. */
extern int32_t dat_171f77, dat_171f7b, dat_171f7f;
extern char dat_161706[], dat_161713[], dat_161720[];

/* The eight lines of the ranking. */
extern char *dat_171f83[8];

/* The ranking: per worm of dat_1709e0, which it is (team in the high half,
 * name number in the low) and its score, field_5a of it in the low half and
 * in the high half field_5a as a percentage of field_96 (inferred). */
typedef struct {
    int32_t worm;
    int32_t score;
} rank_t;
STATIC_ASSERT(rank_t_size, sizeof(rank_t) == 8);
extern rank_t dat_3439bc[80];

extern char dat_16173e[], dat_16174d[], dat_16175c[];

/* The first page of the game options: its settings (meanings inferred from
 * their values; worms.h has some), and its eleven lines. */
extern char *dat_171fa3[11];
extern char dat_161798[], dat_16177b[];

/* The second page's eleven lines (worms.h has its settings). */
extern char *dat_171fcf[11];
extern char dat_1617a6[];

/* The third page's five lines (worms.h has its settings). */
extern char *dat_171ffb[5];
extern char dat_1617bb[], dat_1617d0[], dat_1617e2[], dat_1617ec[];
/* The line with the password, "PASSWORD:" with what is typed from its 10th
 * character, up to 8. */
extern char dat_34399c[];
/* Whether a password is being typed, and how many characters it has. */
extern int32_t dat_17200f, dat_172013;
extern char dat_1617f1[];

/* The lines of the ten records of the rankings that are shown. */
extern char *dat_172017[10];


/* Ten lines of the screen of the challenge mode, and the five of the worm
 * options. */
extern char *dat_17203f[10], *dat_171f5f[5];
extern char dat_161812[];

/* Three lines with a time in them: the round's, the round's again for the
 * challenge mode, and the match's with the number of rounds, which is
 * dat_1720ef. */
extern char dat_17209a[], dat_1720d8[], dat_1720f3[];
/* The values 0x124fb0 sets aside. */
extern int32_t dat_17210b, dat_17210f, dat_172113, dat_172117, dat_17211b;
extern char dat_161820[], dat_16182c[], dat_16183d[], dat_16185e[],
    dat_16186c[], dat_16187c[], dat_161888[], dat_161899[];

/* The line each of the three results puts the winners' names into, as an
 * automatic array starts: Watcom keeps such initial values at the start of the
 * object's code (docs/units.md). The names go over the first 8 characters. */
typedef struct {
    char text[24];
} line24_t;
typedef struct {
    char text[28];
} line28_t;
STATIC_ASSERT(line24_t_size, sizeof(line24_t) == 24);
STATIC_ASSERT(line28_t_size, sizeof(line28_t) == 28);
extern const line24_t dat_1203b1, dat_1203c9;
extern const line28_t dat_1203e1;

/* Lines with a number in them: the round's, with and without "(AFTER TIME
 * OUT)", the challenge's, the same two, and the score. */
extern char dat_172077[], dat_172091[], dat_1720ad[], dat_1720cb[],
    dat_17212f[];
/* A line that takes the next password from its 19th character. */
extern char *dat_17212b;
extern char dat_1618ab[], dat_1618be[], dat_1618cf[], dat_1618eb[];

/* The text that takes an award's number, as an automatic array starts. */
typedef struct {
    char text[7];
} text7_t;
STATIC_ASSERT(text7_t_size, sizeof(text7_t) == 7);
extern const text7_t dat_1203fd;

/* On the screen of the statistics: ticks until it closes after saving, ticks of
 * the countdown that saves, and a flag that takes "EXIT" out of use
 * (inferred; nothing found sets it). */
extern int32_t dat_172150, dat_172154, dat_17214c;
/* The credits' lines and the lines naming the artists of the custom levels:
 * each character of the credits' is moved up by the line's number plus 1. */
extern char *dat_172158[11];
extern char *dat_172184[11];
extern char dat_161909[], dat_16191c[], dat_161927[], dat_161935[],
    dat_161943[], dat_16194f[], dat_161953[], dat_161961[];

/* The line being typed into: where its name starts and how long the name may
 * be. dat_171d2d: where the cursor is. */
extern char *dat_359098;
extern int32_t dat_359094;
extern int32_t dat_171d2d;
/* Ticks for which no key is taken (inferred). */
extern int32_t dat_1721b0;

/* The pictures of the flags: 13x14 pixels each, side by side every 16 pixels
 * of 320-wide lines. */
extern uint8_t dat_200c30[];

extern int32_t dat_16dd13;


/* Per side: how many worms it had after the last turn. */
extern int32_t dat_34368c[4];
/* 4 less dat_172123, or 0 once the match is decided (0x127483). */
extern int32_t dat_172127;
/* Seconds of 50 ticks without a press before a demonstration starts
 * (inferred), the tick that wait began at, and a flag that holds it off. */
extern int32_t dat_171cb8, dat_1721d8, dat_171ccc;
/* What 0x127a8d keeps of dat_33706a.field_1b16 and field_1a8e while dat_16dcc3
 * is set. */
extern int32_t dat_1721d0, dat_1721d4;
/* Cleared with dat_171d15. */
extern int32_t dat_171d19;

/* The initial values of 0x127338's counts. */
typedef struct {
    int32_t n[4];
} counts4_t;
STATIC_ASSERT(counts4_t_size, sizeof(counts4_t) == 16);
extern const counts4_t dat_120404;
/* The two characters the time left is drawn from, and a terminator: the
 * initial value of 0x1276dd's. */
typedef struct {
    char text[3];
} text3_t;
STATIC_ASSERT(text3_t_size, sizeof(text3_t) == 3);
extern const text3_t dat_120414;

void sub_120417(void);
void sub_120426(void);
void sub_1204e4(int target);
void sub_12074d(void);
void sub_1207aa(void);
void sub_121069(void);
void sub_121194(void);
int sub_121904(const char *a, const char *b, int n);
void sub_12204e(int n);
void sub_1220a0(void);
void sub_1222e1(int on);
void sub_122519(int line);
void sub_12261c(void);
void sub_122a31(int line);
void sub_122aa6(void);
void sub_122c34(void);
void sub_122ebd(void);
int sub_122fdf(void);
void sub_12307c(void);
void sub_123146(void);
void sub_12334b(void);
void sub_12356b(void);
void sub_123755(int line);
void sub_1238e2(void);
void sub_123c02(char **lines, int on, int line);
void sub_123c31(char **lines, int value, int line);
void sub_123c75(char **lines, int level, int line);
void sub_123d01(int line);
void sub_123d95(void);
void sub_124011(int line);
void sub_124127(void);
void sub_124300(void);
void sub_124426(void);
int sub_124456(void);
void sub_124499(void);
void sub_12460d(void);
void sub_1246b4(void);
void sub_1247b3(void);
void sub_1248fe(void);
void sub_124d7a(void);
int sub_1252b5(int mask, int y);
void sub_125370(int mask);
void sub_1256e5(int mask);
void sub_125821(void);
void sub_125c57(void);
void sub_125e33(int n);
void sub_125edd(void);
void sub_126189(void);
void sub_1261f9(void);
void sub_1263bd(void);
void sub_126423(void);
void sub_126783(void);
void sub_126905(void);
void sub_126cee(void);
void sub_126f6c(int worm);
int sub_1275e1(int team);
void sub_127616(int winners);
int sub_12789e(void);

/* 0x120417: waits for a vertical retrace to be under way. */
void sub_120417(void)
{
    while ((inp(0x3da) & 8) == 0)
        ;
}

/* 0x120426: waits for the display to be out of a vertical retrace. */
void sub_120426(void)
{
    while ((inp(0x3da) & 8) != 0)
        ;
}

/* 0x120435: waits for the next vertical retrace to begin: it ends in a jump
 * back to 0x120417. */
void sub_120435(void)
{
    sub_120426();
    sub_120417();
}

/* 0x12043c: sets one colour of the VGA's palette. No caller was found. */
void sub_12043c(uint8_t index, uint8_t red, uint8_t green, uint8_t blue)
{
    outp(0x3c8, index);
    outp(0x3c9, red);
    outp(0x3c9, green);
    outp(0x3c9, blue);
}

/* 0x120453: at the next retrace, loads the VGA's palette from 256 entries of
 * 4 bytes, the fourth unused and the others scaled down to 6 bits, or makes it
 * black for a null pointer. */
void sub_120453(const uint8_t *palette)
{
    int i;

    sub_120435();
    outp(0x3c8, 0);
    if (palette == 0) {
        for (i = 0; i < 768;) {
            i++;
            outp(0x3c9, 0);
        }
    } else {
        for (i = 0; i < 1024; i++) {
            if (i & 3)
                outp(0x3c9, palette[i] >> 2);
        }
    }
}

/* 0x1204a0: sets the VGA's overscan colour to 0 through the BIOS. */
void sub_1204a0(void)
{
    union REGS regs;

    regs.w.ax = 0x1001;
    regs.w.bx = 0;
    int386(0x10, &regs, &regs);
}

/* 0x1204c9: whether the fade to black has reached level 0: dat_171cd4 is 0 and
 * dat_171ce4 is not (what they stand for is inferred, docs/structures.md). */
int sub_1204c9(void)
{
    if (dat_171cd4 == 0 && dat_171ce4 != 0)
        return 1;
    return 0;
}

/* 0x1204e4: starts a fade towards `target`: the level, dat_171cd4, goes there
 * from where it is. */
void sub_1204e4(int target)
{
    int time;

    time = dat_33706a.field_1b1a;
    dat_171cd8 = target;
    dat_171ce0 = time;
}

/* 0x1204f8 */
void sub_1204f8(void)
{
    dat_171ce0 = dat_33706a.field_1b1a;
    dat_171cd8 = 80;
}

/* 0x120510 */
void sub_120510(void)
{
    dat_171ce0 = dat_33706a.field_1b1a;
    dat_171cd8 = 0;
}

/* 0x12051a: makes the palette as shown, dat_3575bc, the one to fade, and
 * starts all of it fading to black from the full level. */
void sub_12051a(void)
{
    int i;

    for (i = 0; i < 0x400; i++)
        dat_3350b0[i] = dat_3575bc[i];
    dat_171cd4 = 255;
    dat_171ce0 = dat_33706a.field_1b1a;
    dat_171cdc = 256;
    dat_171cd8 = 0;
    dat_171ce4 = 1;
}

/* 0x12056c */
void sub_12056c(void)
{
    dat_171ce0 = dat_33706a.field_1b1a;
    dat_171cd8 = 255;
}

/* 0x120579: starts a fade from the palette at dat_3350b0 to `palette`. */
void sub_120579(uint8_t *palette)
{
    dat_171cd0 = palette;
    dat_171cd4 = 0;
    sub_1204e4(255);
}

/* 0x120593: loads the palette into the VGA if a fade step has changed it. */
void sub_120593(void)
{
    if (dat_171ce8 != 0) {
        dat_171ce8 = 0;
        sub_120453(dat_3575bc);
    }
}

/* 0x1205b1: one step of a fade, by the time since the last one: moves the
 * level towards its target and computes dat_3575bc from the first dat_171cdc
 * colours of dat_3350b0, either scaled by the level out of 255 or moved that
 * far towards the palette at dat_171cd0. At the target, a fade to a palette
 * makes what is shown the one at dat_3350b0. */
void sub_1205b1(void)
{
    int step, i;

    dat_171cec = 0;
    step = (int)(dat_33706a.field_1b1a - dat_171ce0) * 288 / 50;
    if (step != 0 && dat_171cd4 != dat_171cd8) {
        dat_171ce0 = dat_33706a.field_1b1a;
        if (dat_171cd4 != dat_171cd8) {
            if (dat_171cd4 > dat_171cd8) {
                dat_171cd4 -= step;
                if (dat_171cd4 < dat_171cd8)
                    dat_171cd4 = dat_171cd8;
            } else {
                dat_171cd4 += step;
                if (dat_171cd4 > dat_171cd8)
                    dat_171cd4 = dat_171cd8;
            }
            if (dat_171cd0 == 0) {
                for (i = 0; i < dat_171cdc * 4; i++)
                    dat_3575bc[i] = dat_3350b0[i] * dat_171cd4 / 255;
            } else {
                for (i = 0; i < dat_171cdc * 4; i++)
                    dat_3575bc[i] = (dat_171cd0[i] - dat_3350b0[i])
                                    * dat_171cd4 / 255 + dat_3350b0[i];
            }
            dat_171cec = 1;
            dat_171ce8 = 1;
        }
        if (dat_171cd4 == dat_171cd8) {
            if (dat_171cd0 != 0) {
                for (i = 0; i < 0x400; i++)
                    dat_3350b0[i] = dat_3575bc[i];
            }
            dat_171cdc = 0xb0;
            dat_171cd0 = 0;
        }
    }
}

/* 0x120718: fades towards `target` and returns when the level is there, taking
 * one off the time of the last step each round, so that the fade moves however
 * fast the loop is. */
void sub_120718(int target)
{
    int time;

    time = dat_33706a.field_1b1a;
    dat_171cd8 = target;
    dat_171ce0 = time;
    while (dat_171cd4 != dat_171cd8) {
        sub_1205b1();
        sub_120593();
        dat_171ce0--;
    }
}

/* 0x12074d: fades the palette as shown to black in 32 steps. */
void sub_12074d(void)
{
    int i, level;

    for (i = 0; i < 0x400; i++)
        dat_343f7c[i] = dat_3575bc[i];
    for (level = 0; level < 32; level++) {
        for (i = 0; i < 0x400; i++)
            dat_3575bc[i] = dat_343f7c[i] * (31 - level) / 31;
        sub_120453(dat_3575bc);
    }
}

/* 0x1207aa: fades from black to the palette 0x12074d kept, in 32 steps. */
void sub_1207aa(void)
{
    int i, level;

    for (level = 0; level < 32; level++) {
        for (i = 0; i < 0x400; i++)
            dat_3575bc[i] = dat_343f7c[i] * level / 31;
        sub_120453(dat_3575bc);
    }
}

/* 0x1207ed: the font's glyph for a character: 0 for a space, the capitals from
 * 1, the digits 1 to 9 from 0x22 and 0 after them, then the characters of the
 * table at 0x171d00, and 0x3f for any other. */
int sub_1207ed(char c)
{
    int i;

    if (c == ' ')
        return 0;
    if (c >= 'A' && c <= 'Z')
        return c - 0x40;
    if (c == '0')
        return 0x2b;
    if (c >= '1' && c <= '9')
        return c - 0xf;
    for (i = 0; i < sizeof(dat_171d00) && c != dat_171d00[i]; i++)
        ;
    return i + 0x2e;
}

/* 0x120842: draws a string into a 320-wide buffer, 10 pixels a character, from
 * the font's sheet dat_171d11. A '_' is a '-' drawn 4 lines lower. */
void sub_120842(uint8_t *dst, char *text)
{
    int sheet;
    int glyph, drop;

    sheet = dat_171d11;
    for (; *text != 0; text++) {
        if (*text != ' ') {
            if (*text == '_') {
                glyph = sub_1207ed('-');
                drop = 4 * 320;
            } else {
                glyph = sub_1207ed(*text);
                drop = 0;
            }
            if (glyph < 64)
                sub_14a1db(dat_34437c + glyph / 32 * (10 * 320)
                               + glyph % 32 * 10 + sheet * (20 * 320),
                           dst + drop, 10, 0);
        }
        dst += 10;
    }
}

/* 0x1208f1: draws a string centred in the view, at line y. */
void sub_1208f1(int y, char *text)
{
    sub_120842(dat_34a3bc + y * 320 + 160 - strlen(text) * 10 / 2, text);
}

/* 0x12092c: draws a string centred on (x, y) of the view. */
void sub_12092c(int x, int y, char *text)
{
    sub_120842(dat_34a3bc + y * 320 + x - strlen(text) * 10 / 2, text);
}

/* 0x120969: makes entry n of the table at 0x343cfc the string, centred at
 * column x with its top at line y. A negative x or y keeps the centre or the
 * line that the entry had. */
void sub_120969(int n, int x, int y, char *text)
{
    if (n < 32) {
        if (x < 0)
            x = dat_343cfc[n].x + strlen(dat_343cfc[n].text) * 10 / 2;
        if (y < 0)
            y = dat_343cfc[n].y;
        dat_343cfc[n].x = x - strlen(text) * 10 / 2;
        dat_343cfc[n].y = y;
        dat_343cfc[n].width = strlen(text) * 10;
        dat_343cfc[n].height = 10;
        dat_343cfc[n].text = text;
    }
}

/* 0x120a30: adds a line, centred in the view at line y: draws it and puts it
 * in the next entry of the table. Entry 31 is reused once the table is full. */
void sub_120a30(int y, char *text)
{
    sub_120842(dat_34a3bc + y * 320 + 160 - strlen(text) * 10 / 2, text);
    dat_3590ac &= 31;
    if (dat_3590ac < 31)
        dat_3590ac++;
    sub_120969(dat_3590ac, 160, y, text);
}

/* 0x120aa3: the same, centred at column x. */
void sub_120aa3(int x, int y, char *text)
{
    sub_120842(dat_34a3bc + y * 320 + x - strlen(text) * 10 / 2, text);
    dat_3590ac &= 31;
    if (dat_3590ac < 31)
        dat_3590ac++;
    sub_120969(dat_3590ac, x, y, text);
}

/* 0x120b1c: the entry whose rectangle has (x, y) inside it, or 0. dat_3354c8
 * says whether there is one. */
int sub_120b1c(int x, int y)
{
    int i;

    dat_3354c8 = 0;
    for (i = 1; i <= dat_3590ac; i++) {
        if (x > dat_343cfc[i].x
            && x < dat_343cfc[i].x + dat_343cfc[i].width
            && y > dat_343cfc[i].y
            && y < dat_343cfc[i].y + dat_343cfc[i].height) {
            dat_3354c8 = 1;
            return i;
        }
    }
    return 0;
}

/* 0x120b92: draws entry n where it is. */
void sub_120b92(int n)
{
    if (n != 0)
        sub_120842(dat_34a3bc + dat_343cfc[n].y * 320 + dat_343cfc[n].x,
                   dat_343cfc[n].text);
}

/* 0x120bd1: erases entry n: copies its rectangle, widened to whole 4-byte
 * words, from the picture at 0x1dcf50. */
void sub_120bd1(int n)
{
    uint8_t *src, *dst;
    int x, row, skew, width;

    if (n != 0) {
        src = dat_1dcf50 + dat_343cfc[n].y * 320 + dat_343cfc[n].x;
        dst = dat_34a3bc + dat_343cfc[n].y * 320 + dat_343cfc[n].x;
        skew = (uintptr_t)dst & 3;
        dst -= skew;
        src -= skew;
        width = skew + dat_343cfc[n].width;
        for (row = 0; row < dat_343cfc[n].height; row++) {
            for (x = 0; x < width; x += 4)
                *(uint32_t *)(dst + x) = *(uint32_t *)(src + x);
            src += 320;
            dst += 320;
        }
    }
}

/* 0x120c75: raises or lowers entry n's count and redraws it, from the second
 * sheet while the count is not 0. */
void sub_120c75(int n, int add)
{
    if (n != 0) {
        if (add != 0)
            dat_343c7c[n]++;
        else
            dat_343c7c[n]--;
        if (dat_343c7c[n] != 0) {
            dat_171d11 = 1;
            sub_120b92(n);
            dat_171d11 = 0;
        } else {
            sub_120b92(n);
        }
    }
}

/* 0x120cc6: clears the counts. */
void sub_120cc6(void)
{
    int i;

    for (i = 0; i < 32;)
        dat_343c7c[i++] = 0;
}

/* 0x120cdd: moves the highlight from the entry at 0x171d15 to entry n. */
void sub_120cdd(int n)
{
    if (n != dat_171d15) {
        sub_120c75(dat_171d15, 0);
        sub_120c75(n, 1);
        dat_171d15 = n;
    }
}

/* 0x120d09: erases entry n and draws it again, from the sheet its count
 * selects. */
void sub_120d09(int n)
{
    if (n != 0) {
        if (dat_343c7c[n] != 0) {
            dat_171d11 = 1;
            sub_120bd1(n);
            sub_120b92(n);
            dat_171d11 = 0;
        } else {
            sub_120bd1(n);
            sub_120b92(n);
        }
    }
}

/* 0x120d4b: whether two or more of the 16 records have a first field that is
 * not 0. */
int sub_120d4b(void)
{
    int i, count;

    count = 0;
    for (i = 0; i < 16; i++) {
        if (dat_1709e0[i].named[0] != 0)
            count++;
    }
    return count >= 2;
}

/* 0x120d73: draws a screen and starts music track 16. The original loads the
 * first line's address after zeroing the second of the two keys; ours before
 * zeroing the first. */
void sub_120d73(void)
{
    if (dat_16f6fc != 0) {
        sub_13fd91();
        dat_16f6fc = 0;
        dat_1745f2 = 0;
    }
    dat_171cbc = 0;
    dat_16f390 = 0;
    dat_33706a.field_1858 = 1;
    dat_16dd3f = 0;
    dat_33706a.field_18a2 = 0;
    dat_342cd8[0x39] = 0;
    dat_342bd8[0x39] = 0;
    sub_112904();
    dat_33706a.field_185c = 1;
    dat_33706a.field_18d6 = 0;
    dat_17278c = 0;
    sub_127cb1();
    dat_3590ac = 0;
    sub_12092c(160, 0, dat_161514);
    sub_12092c(160, 12, dat_161526);
    if (sub_120d4b()) {
        dat_171cc4 = 160;
        dat_171cc8 = 54;
        sub_120a30(48, dat_16153b);
    } else {
        dat_171cc4 = 160;
        dat_171cc8 = 66;
        sub_120a30(48, dat_160b55);
    }
    sub_120a30(60, dat_161545);
    sub_120a30(150, dat_161550);
    sub_120a30(72, dat_16155c);
    if (dat_1727f8 != 0)
        sub_120a30(96, dat_161569);
    else
        sub_120a30(120, dat_161569);
    sub_120a30(84, dat_161571);
    if (dat_1727f8 == 0) {
        sub_120a30(96, dat_16157f);
        sub_120a30(108, dat_16158e);
    }
    sub_12092c(160, 24, dat_1615a1);
    dat_171d1d = 1;
    dat_171cf0 = 168;
    dat_171cf4 = -168;
    dat_171cf8 = 1;
    dat_171cfc = dat_33706a.field_1b1a;
    sub_13d102();
    sub_110096(16, 255);
    sub_13d13e();
}

/* 0x120f49: draws a screen with two choices. Only the final jump's distance
 * differs: it reaches the same code as the original's, at 0x1223b8, in
 * 0x122366. */
void sub_120f49(void)
{
    sub_127cb1();
    dat_3590ac = 0;
    sub_1208f1(78, dat_1615ae);
    sub_120aa3(144, 90, dat_1615bb);
    sub_120aa3(176, 90, dat_1615bf);
    dat_171cc4 = 176;
    dat_171cc8 = 96;
    dat_171d1d = 2;
    dat_171cf0 = 168;
    dat_171cf4 = -168;
    dat_171cf8 = 1;
    dat_171cfc = dat_33706a.field_1b1a;
}

/* 0x120fde: clears the teams' counts. */
void sub_120fde(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        dat_1717c8[i].field_00 = 0;
        dat_1717c8[i].field_04 = 0;
        dat_1717c8[i].field_08 = 0;
        dat_1717c8[i].field_0c = 0;
        dat_1717c8[i].field_10 = 0;
        dat_1717c8[i].field_14 = 0;
    }
}

/* 0x121013: writes the magnitude of `value` in decimal into the `width`
 * characters at dst, right aligned and filled with spaces. */
void sub_121013(char *dst, int value, int width)
{
    int digit;

    if (value < 0)
        value = -value;
    width--;
    if (value == 0)
        dst[width--] = '0';
    while (value != 0 && width >= 0) {
        digit = value % 10;
        dst[width--] = digit + '0';
        value /= 10;
    }
    while (width >= 0)
        dst[width--] = ' ';
}

/* 0x121069: fills in the table's 16 lines: the name's first 8 characters, four
 * of the counts, and the difference of the last two, with its sign just before
 * the first digit. It has the epilogue at 0x12118d that others jump to. */
void sub_121069(void)
{
    int i, j, difference, sign;

    i = 0;
    while (i < 16) {
        for (j = 0; j < 8; j++)
            dat_171d7c[i][j] = dat_1709e0[i].name[0][j];
        sub_121013(dat_171d7c[i] + 9, dat_1717c8[i].field_00, 4);
        sub_121013(dat_171d7c[i] + 13, dat_1717c8[i].field_04, 4);
        sub_121013(dat_171d7c[i] + 17, dat_1717c8[i].field_0c, 4);
        sub_121013(dat_171d7c[i] + 21, dat_1717c8[i].field_10, 4);
        difference = dat_1717c8[i].field_0c - dat_1717c8[i].field_10;
        sub_121013(dat_171d7c[i] + 25, difference, 4);
        sign = 25;
        if (dat_171d7c[i][sign + 1] == ' ')
            sign++;
        if (dat_171d7c[i][sign + 1] == ' ')
            sign++;
        if (difference > 0)
            dat_171d7c[i][sign] = '+';
        if (difference < 0)
            dat_171d7c[i][sign] = '-';
        i++;
    }
}

/* 0x121194: sorts the teams: those whose field_00 is not 0 first, by field_14
 * from the highest and then field_00 from the lowest; and a team moves down
 * past one with a higher named[0] (0x1709e0). At most 255 passes are made. */
void sub_121194(void)
{
    int i, again, passes, swap;

    for (i = 0; i < 16; i++)
        dat_343c3c[i] = i;
    again = 1;
    passes = 0;
    while (again != 0 && ++passes < 256) {
        again = 0;
        for (i = 0; i < 15; i++) {
            if ((dat_1717c8[dat_343c3c[i]].field_14
                     < dat_1717c8[dat_343c3c[i + 1]].field_14
                 && dat_1717c8[dat_343c3c[i + 1]].field_00 != 0)
                || (dat_1717c8[dat_343c3c[i]].field_00 == 0
                    && dat_1717c8[dat_343c3c[i + 1]].field_00 != 0)
                || (dat_1717c8[dat_343c3c[i]].field_14
                        == dat_1717c8[dat_343c3c[i + 1]].field_14
                    && dat_1717c8[dat_343c3c[i]].field_00
                           > dat_1717c8[dat_343c3c[i + 1]].field_00
                    && dat_1717c8[dat_343c3c[i + 1]].field_00 != 0)
                || dat_1709e0[dat_343c3c[i]].named[0]
                       < dat_1709e0[dat_343c3c[i + 1]].named[0]) {
                swap = dat_343c3c[i];
                again = 1;
                dat_343c3c[i] = dat_343c3c[i + 1];
                dat_343c3c[i + 1] = swap;
            }
        }
    }
}

/* 0x12128d: draws the page of the table. A team whose named[0] is 0 is shown
 * as the line at 0x160b55, and one with its bit in dat_3590a4 is highlighted.
 * The original reads the index with a scaled address, saves one register
 * fewer, and ends in a jump to the last call in 0x122aa6. */
void sub_12128d(void)
{
    int i, y, team;
    char *text;

    sub_127cb1();
    dat_3590ac = 0;
    if (dat_16f6fc != 0)
        sub_1208f1(0, dat_1615c2);
    else
        sub_1208f1(0, dat_1615da);
    sub_1208f1(24, dat_1615f3);
    y = 42;
    for (i = 0; i < 8; i++) {
        team = dat_343c3c[dat_3590a8 * 8 + i];
        text = dat_171d7c[team];
        if (dat_1709e0[team].named[0] == 0)
            text = dat_160b55;
        sub_120aa3(160, y, text);
        y += 12;
        if (dat_3590a4 & (1 << team))
            sub_120c75(i + 1, 1);
    }
    sub_120aa3(280, 150, dat_161611);
    sub_120aa3(200, 150, dat_161616);
    if (dat_16f6fc != 0) {
        if (dat_3590a0 < 1)
            sub_120bd1(10);
    } else {
        if (dat_3590a0 < 2)
            sub_120bd1(10);
    }
    if (dat_16f6fc != 0) {
        sub_120aa3(120, 150, dat_160b55);
    } else {
        switch (dat_1719a8) {
        case 0:
            sub_120aa3(120, 150, dat_16161c);
            break;
        case 1:
            sub_120aa3(120, 150, dat_161625);
            break;
        }
    }
    if (dat_3590a8 != 0)
        sub_120aa3(40, 150, dat_16162e);
    else
        sub_120aa3(40, 150, dat_161633);
}

/* 0x1213e0: opens the table's screen at its first page. */
void sub_1213e0(void)
{
    dat_3590a8 = 0;
    dat_3590a4 = 0;
    dat_3590a0 = 0;
    dat_171cc4 = 280;
    dat_171cc8 = 156;
    sub_121194();
    sub_121069();
    sub_12128d();
    sub_120cc6();
    dat_171d1d = 10;
    dat_171cf0 = 168;
    dat_171cf4 = -168;
    dat_171cf8 = 1;
    dat_171cfc = dat_33706a.field_1b1a;
}

/* 0x12145d: one tick of the table's screen with a button held: chooses and
 * drops teams, leaves by lines 9 and 10 of the screen, changes line 11 and
 * turns the page by line 12. All but the leaving waits 35 ticks between
 * presses. */
void sub_12145d(void)
{
    int direction, elapsed, i, team, mask, chosen;

    if (dat_16f6fc != 0)
        dat_1719c4 = 1;
    else
        dat_1719c4 = 4;
    if (dat_3354e0 != 0 || dat_3354dc != 0) {
        if (dat_3354e0 != 0)
            direction = 1;
        else
            direction = -1;
        elapsed = dat_33706a.field_1b1a - dat_171d25;
        if (elapsed > 35) {
            dat_171d25 = dat_33706a.field_1b1a;
            for (i = 0; i < 8; i++) {
                if (sub_120b1c(dat_171cc4, dat_171cc8) == i + 1) {
                    team = dat_343c3c[dat_3590a8 * 8 + i];
                    if (dat_1709e0[team].named[0] != 0) {
                        if (dat_3590a4 == 0)
                            dat_171dc0 = team;
                        if (dat_171728[dat_171dc0] == 3 || dat_16f6fc == 0) {
                            mask = 1 << team;
                            chosen = dat_3590a4 ^ mask;
                            if (dat_3590a4 & mask) {
                                dat_3590a4 = chosen;
                                dat_3590a0--;
                                sub_120c75(i + 1, 0);
                            } else if (dat_3590a0 < dat_1719c4) {
                                dat_3590a0++;
                                dat_3590a4 = chosen;
                                sub_120c75(i + 1, 1);
                            }
                            if (dat_3590a0 > 1
                                || (dat_16f6fc != 0 && dat_3590a0 >= 1))
                                sub_120b92(10);
                            else
                                sub_120bd1(10);
                        }
                    }
                }
            }
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 9) {
            dat_171cf8 = 0;
            dat_171d1d = 1;
            dat_16f6fc = 0;
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 10) {
            if (dat_16f6fc != 0 && dat_3590a0 >= 1) {
                dat_171cf8 = 0;
                dat_171d1d = 43;
                sub_13b472(26, 0x80, 255, 0);
            } else if (dat_3590a0 > 1) {
                dat_17278c = 0;
                dat_171cf8 = 0;
                dat_171d1d = -1;
                sub_120510();
                sub_13b472(26, 0x80, 255, 0);
            }
        }
        if (elapsed > 35 && sub_120b1c(dat_171cc4, dat_171cc8) == 11
            && dat_16f6fc == 0) {
            dat_1719a8 += direction;
            if (dat_1719a8 > 1)
                dat_1719a8 = 0;
            if (dat_1719a8 < 0)
                dat_1719a8 = 1;
            switch (dat_1719a8) {
            case 0:
                dat_343cfc[11].text = dat_16161c;
                break;
            case 1:
                dat_343cfc[11].text = dat_161625;
                break;
            }
            sub_120d09(11);
        }
        if (elapsed > 35 && sub_120b1c(dat_171cc4, dat_171cc8) == 12) {
            dat_3590a8 ^= 1;
            sub_12128d();
        }
    } else {
        dat_171d25 = 0;
    }
}

/* 0x12174c: sets up the four sides from the teams chosen for them: the names,
 * each team name's width at 5 pixels a character, and two values per team. A
 * side without a team gets blank names. */
void sub_12174c(void)
{
    int side, team, i, worm;

    side = 0;
    while (side < 4) {
        team = dat_171d3c[side];
        if (team >= 0) {
            if (dat_17278c != 0)
                dat_171d4c[side] = 0;
            else
                dat_171d4c[side] = dat_171728[team];
            dat_171d5c[side] = dat_171778[team];
            i = 0;
            while (i < 16) {
                if (i < 8)
                    dat_16e03b[side][i] = dat_1709e0[team].name[0][i];
                else
                    dat_16e03b[side][i] = ' ';
                for (worm = 0; worm < 4; worm++)
                    (dat_16df3a + side * 4)[worm][i] =
                        dat_1709e0[team].name[worm + 1][i];
                i++;
            }
            for (i = 7; i > 0 && dat_16e03b[side][i] == ' '; i--)
                ;
            dat_16e07c[side] = (i + 1) * 5;
        } else {
            dat_171d4c[side] = 3;
            for (i = 0; i < 16; i++) {
                dat_16e03b[side][i] = ' ';
                dat_16df3a[side * 4][i] = ' ';
                dat_16df3a[side * 4 + 1][i] = ' ';
                dat_16df3a[side * 4 + 2][i] = ' ';
                dat_16df3a[side * 4 + 3][i] = ' ';
            }
            dat_16e07c[side] = 5;
        }
        side++;
    }
    sub_11147f();
    sub_11158f();
}

/* 0x121904: whether the n characters at a and at b are the same. */
int sub_121904(const char *a, const char *b, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        if (*a != *b)
            return 0;
        b++;
        a++;
    }
    return 1;
}

/* 0x121926: whether the n characters at text are all spaces. */
int sub_121926(const char *text, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        if (*text != ' ')
            return 0;
        text++;
    }
    return 1;
}

/* 0x12194a: whether a name that is not blank is taken: among the 16 team names
 * for entry 0, else among all their worms' names, leaving out the one at
 * (team, entry). */
int sub_12194a(const char *name, int team, int entry)
{
    int length, first, end, i, j;
    const rec1709e0_t *record;

    if (entry != 0)
        length = 16;
    else
        length = 8;
    if (!sub_121926(name, length)) {
        if (entry != 0) {
            first = 1;
            end = 5;
        } else {
            first = 0;
            end = 1;
        }
        for (i = 0, record = dat_1709e0; i < 16; record++, i++) {
            for (j = first; j < end; j++) {
                if ((i != team || j != entry)
                    && sub_121904(name, record->name[j], length))
                    return 1;
            }
        }
    }
    return 0;
}

/* 0x121a2b: writes the names of team dat_171d21 into the five lines, from
 * their 14th character. Only the final jump's distance differs: it goes to the
 * end of 0x120bd1. */
void sub_121a2b(void)
{
    int length, j, i;

    for (i = 0; i < 5; i++) {
        if (i != 0)
            length = 16;
        else
            length = 8;
        for (j = 0; j < length; j++)
            dat_171dc4[i][j + 13] = dat_1709e0[dat_171d21].name[i][j];
    }
}

/* 0x121a9b: takes the five names of team dat_171d21 back from the lines of the
 * screen. Each name's flag says whether it is not blank, and a blank name's
 * counts are cleared. The team's own flag is then cleared if four or more of
 * the five are blank, and else set if the team's name is not. The original
 * keeps other values on the stack and in the registers, and ends in a jump to
 * the epilogue in 0x121069. */
void sub_121a9b(void)
{
    int length, j, i, blank;

    blank = 0;
    for (i = 0; i < 5; i++) {
        if (i != 0)
            length = 16;
        else
            length = 8;
        for (j = 0; j < length; j++)
            dat_1709e0[dat_171d21].name[i][j] = dat_171dc4[i][j + 13];
        dat_1709e0[dat_171d21].named[i] =
            !sub_121926(dat_1709e0[dat_171d21].name[i], length);
        if (dat_1709e0[dat_171d21].named[i] == 0) {
            dat_1709e0[dat_171d21].field_96[i] = 0;
            dat_1709e0[dat_171d21].field_5a[i] = 0;
            dat_1709e0[dat_171d21].field_6e[i] = 0;
            blank++;
        }
    }
    if (blank >= 4)
        dat_1709e0[dat_171d21].named[0] = 0;
    else if (!sub_121926(dat_1709e0[dat_171d21].name[0], 8))
        dat_1709e0[dat_171d21].named[0] = 1;
}

/* 0x121be1: shows the line at 0x161638 at line 156 of the view, once. */
void sub_121be1(void)
{
    if (dat_35909c == 0) {
        sub_12092c(160, 156, dat_161638);
        dat_35909c = 1;
    }
}

/* 0x121c0d: erases that line: copies its 10 lines of pixels from the picture
 * at 0x1dcf50. */
void sub_121c0d(void)
{
    uint8_t *src, *dst;
    int i;

    if (dat_35909c != 0) {
        src = dat_1dcf50;
        dst = dat_34a3bc;
        src += 156 * 320;
        dst += 156 * 320;
        for (i = 0; i < 10 * 320; i += 4)
            *(uint32_t *)(dst + i) = *(uint32_t *)(src + i);
        dat_35909c = 0;
    }
}

/* 0x121c51: right aligns the part before the first space of 8 characters. n is
 * that part's length, then the number of spaces before it. */
void sub_121c51(const char *src, char *dst)
{
    int n, i;

    n = 0;
    while (n < 8 && src[n] != ' ')
        n++;
    n = 8 - n;
    i = 0;
    while (i < n)
        dst[i++] = ' ';
    while (i < 8) {
        dst[i] = src[i - n];
        i++;
    }
}

/* 0x121ca1: draws the screen of team dat_171d21. */
void sub_121ca1(void)
{
    int i, y;

    sub_121069();
    dat_35909c = 0;
    sub_121a2b();
    sub_127cb1();
    dat_3590ac = 0;
    sub_120aa3(160, 6, dat_171dc4[0]);
    sub_121c51(dat_171a50[dat_171d21].name, dat_171dd8 + 16);
    y = 42;
    for (i = 1; i < 5; i++) {
        sub_120aa3(160, y, dat_171dc4[i]);
        y += 12;
    }
    sub_120aa3(55, 24, dat_171d6c[dat_171728[dat_171d21]]);
    sub_120aa3(55, 138, dat_16164c);
    sub_120aa3(55, 126, dat_161651);
    sub_120aa3(265, 132, dat_161611);
    sub_121013(dat_171d31 + 7, dat_171778[dat_171d21], 3);
    sub_120aa3(232, 24, dat_171d31);
    sub_120aa3(160, 132, dat_161656);
    sub_120aa3(160, 96, dat_171df1);
    sub_120aa3(160, 108, dat_171dd8);
    sub_1263bd();
}

/* 0x121df5: blanks the names of team dat_171d21 and clears what is kept for
 * it, and sets its dat_171728 to 3 and its dat_171778 to 100. */
void sub_121df5(void)
{
    int i, j;

    for (i = 0; i < 5; i++) {
        j = 0;
        while (j < 16) {
            dat_1709e0[dat_171d21].name[i][j] = ' ';
            j++;
        }
        dat_1709e0[dat_171d21].field_96[i] = 0;
        dat_1709e0[dat_171d21].field_5a[i] = 0;
        dat_1709e0[dat_171d21].field_6e[i] = 0;
        dat_1709e0[dat_171d21].named[i] = 0;
    }
    dat_1717c8[dat_171d21].field_00 = 0;
    dat_1717c8[dat_171d21].field_04 = 0;
    dat_1717c8[dat_171d21].field_08 = 0;
    dat_1717c8[dat_171d21].field_0c = 0;
    dat_1717c8[dat_171d21].field_10 = 0;
    dat_1717c8[dat_171d21].field_14 = 0;
    dat_171728[dat_171d21] = 3;
    dat_171778[dat_171d21] = 100;
}

/* 0x121ead: opens the screen of team dat_171d21. */
void sub_121ead(void)
{
    dat_171cc4 = 265;
    dat_171cc8 = 150;
    dat_171d29 = 0;
    sub_121ca1();
    dat_171d1d = 3;
    dat_171cf0 = 168;
    dat_171cf4 = -168;
    dat_171cf8 = 1;
    dat_16f704 = -1;
    dat_171cfc = dat_33706a.field_1b1a;
}

/* 0x121f16: draws another screen with two choices. */
void sub_121f16(void)
{
    dat_16dd3f = 0;
    sub_127cb1();
    dat_3590ac = 0;
    sub_1208f1(78, dat_16165c);
    sub_120aa3(144, 90, dat_1615bb);
    sub_120aa3(176, 90, dat_1615bf);
    dat_171cc4 = 176;
    dat_171cc8 = 96;
    dat_171d1d = 15;
    dat_171cf0 = 168;
    dat_171cf4 = -168;
    dat_171cf8 = 1;
    dat_171cfc = dat_33706a.field_1b1a;
}

/* 0x121fb1: one tick of the screen of a team's names with a button held: line
 * 1 blanks the team, and lines 1 and 2 leave the screen (inferred). */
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

/* 0x122366: opens the screen of stocks. */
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

/* 0x1223c2: one tick of the screen of stocks with a button held: either button
 * steps the stock of the line pointed at, within -1 to 9, once in 36 ticks;
 * line 19 leaves the screen. */
void sub_1223c2(void)
{
    int elapsed, i, step, stock;

    if (dat_3354e0 != 0 || dat_3354dc != 0) {
        if (dat_3354e0 != 0)
            step = 1;
        else
            step = -1;
        elapsed = dat_33706a.field_1b1a - dat_171d25;
        if (elapsed > 35)
            dat_171d25 = dat_33706a.field_1b1a;
        if (elapsed > 35) {
            for (i = 0; i < 18; i++) {
                if (sub_120b1c(dat_171cc4, dat_171cc8) == i + 1 && i < 18) {
                    stock = i;
                    if (dat_16f700 != 0) {
                        switch (i) {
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
                    dat_1719e4[stock] += step;
                    if (dat_1719e4[stock] < -1)
                        dat_1719e4[stock] = 9;
                    if (dat_1719e4[stock] > 9)
                        dat_1719e4[stock] = -1;
                    sub_12204e(i);
                    sub_120d09(i + 1);
                }
            }
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 19) {
            dat_171cf8 = 0;
            dat_171d1d = 4;
        }
    } else {
        dat_171d25 = 0;
    }
}

/* 0x122519: writes the value of a line of the audio options into it. */
void sub_122519(int line)
{
    char *name;

    switch (line) {
    case 0:
        sub_121013(dat_171ec4[line] + 22, dat_1719cc, 2);
        break;
    case 1:
        sub_121013(dat_171ec4[line] + 22, dat_1719d0, 2);
        break;
    case 2:
        sub_121013(dat_171ec4[line] + 22, dat_171ee0, 2);
        sub_121013(dat_171ec4[line] + 18, 68, 2);
        break;
    case 3:
        sub_121013(dat_171ec4[line] + 22, dat_171ee4, 2);
        sub_121013(dat_171ec4[line] + 18, 16, 2);
        break;
    case 4:
        sub_121013(dat_171ec4[line] + 22, dat_1719d4, 2);
        break;
    case 6:
        name = dat_342dd8[dat_16f704];
        if (dat_171cbc == 0)
            sub_121c51(dat_171a50[dat_171d3c[0]].name, dat_171ec4[line] + 16);
        else
            sub_121c51(name, dat_171ec4[line] + 16);
        break;
    }
}

/* 0x12261c: draws the audio options: 7 lines. The original computes each
 * line's y from i behind a `cmp ecx, 6` whose result nothing uses, perhaps two
 * arms that came out alike; ours steps y instead. The original ends in a jump
 * to the last call of 0x1220a0; ours keeps its own last call, which 0x122aa6
 * and others use, and jumps to the epilogue. */
void sub_12261c(void)
{
    int i;

    sub_127cb1();
    sub_1208f1(12, dat_161678);
    dat_3590ac = 0;
    for (i = 0; i < 7; i++) {
        sub_122519(i);
        sub_120aa3(160, i * 12 + 48, dat_171ec4[i]);
    }
    sub_120aa3(160, 144, dat_161611);
}

/* 0x122670: opens the audio options. */
void sub_122670(void)
{
    dat_171cc4 = 160;
    dat_171cc8 = 150;
    dat_171ee0 = 0;
    dat_171ee4 = 0;
    sub_116cd4(dat_161687);
    sub_12261c();
    dat_171d1d = 7;
    dat_171cf0 = 168;
    dat_171cf4 = -168;
    dat_171cf8 = 1;
    dat_171cfc = dat_33706a.field_1b1a;
}

/* 0x122701: one tick of the audio options with a button held: either button
 * steps the value of the line pointed at, once in 36 ticks, and lets it be
 * heard; line 8 leaves the screen. Only a jump's distance differs: it reaches
 * the same code as the original's. */
void sub_122701(void)
{
    int elapsed, i, step, sound;

    if (dat_3354e0 != 0 || dat_3354dc != 0) {
        if (dat_3354e0 != 0)
            step = 1;
        else
            step = -1;
        elapsed = dat_33706a.field_1b1a - dat_171d25;
        if (elapsed > 35)
            dat_171d25 = dat_33706a.field_1b1a;
        if (elapsed > 35) {
            for (i = 0; i < 7; i++) {
                if (sub_120b1c(dat_171cc4, dat_171cc8) == i + 1) {
                    switch (i) {
                    case 0:
                        dat_1719cc += step;
                        if (dat_1719cc < 0)
                            dat_1719cc = 10;
                        if (dat_1719cc > 10)
                            dat_1719cc = 0;
                        sub_13d102();
                        sub_13c425(dat_1719cc * 255 / 10);
                        sub_13d13e();
                        break;
                    case 1:
                        dat_1719d0 += step;
                        if (dat_1719d0 < 0)
                            dat_1719d0 = 10;
                        if (dat_1719d0 > 10)
                            dat_1719d0 = 0;
                        dat_16dcc3 = 0;
                        sub_13b472(sub_128021(0, 2) + 3, 128, 255, 0);
                        dat_16dcc3 = 1;
                        break;
                    case 2:
                        dat_171ee0 += step;
                        if (dat_171ee0 < 0)
                            dat_171ee0 = 68;
                        if (dat_171ee0 >= 69)
                            dat_171ee0 = 0;
                        dat_16dcc3 = 0;
                        sound = dat_171ee0;
                        if (sound == 59)
                            sound = 3;
                        sub_13b472(sound, 128, 255, 0);
                        dat_16dcc3 = 1;
                        break;
                    case 3:
                        dat_171ee4 += step;
                        if (dat_171ee4 < 0)
                            dat_171ee4 = 16;
                        if (dat_171ee4 > 16)
                            dat_171ee4 = 0;
                        sub_13d102();
                        sub_110096(dat_171ee8[dat_171ee4],
                                   dat_1719cc * 255 / 10);
                        sub_13d13e();
                        break;
                    case 4:
                        dat_1719d4 += step;
                        if (dat_1719d4 < 0)
                            dat_1719d4 = 10;
                        if (dat_1719d4 > 10)
                            dat_1719d4 = 0;
                        sub_13af91(dat_1719d4 * 1000 + 5000);
                        break;
                    case 5:
                        sub_13d102();
                        sub_110096(dat_171ee8[16], dat_1719cc * 255 / 10);
                        sub_13d13e();
                        break;
                    case 6:
                        dat_16f704 += step;
                        if (dat_16f704 < 0)
                            dat_16f704 = dat_16f692 - 1;
                        dat_16f704 %= dat_16f692;
                        sub_13b6c0(0, dat_342dd8[dat_16f704]);
                        dat_172794[0] = 0;
                        dat_33706a.field_1876 = 0;
                        dat_171cbc = 1;
                        break;
                    }
                    sub_122519(i);
                    sub_120d09(i + 1);
                }
            }
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 8) {
            sub_13d102();
            sub_110096(dat_171ee8[0], dat_1719cc * 255 / 10);
            sub_13d13e();
            dat_171cf8 = 0;
            dat_171d1d = 4;
        }
    } else {
        dat_171d25 = 0;
    }
}

/* 0x122a31: writes " ON" or "OFF" at the 25th character of a switch's line. */
void sub_122a31(int line)
{
    switch (line) {
    case 0:
        if (dat_1719dc != 0) {
            dat_171f30[line][24] = ' ';
            dat_171f30[line][25] = 'O';
            dat_171f30[line][26] = 'N';
        } else {
            dat_171f30[line][24] = 'O';
            dat_171f30[line][25] = 'F';
            dat_171f30[line][26] = 'F';
        }
        break;
    case 1:
        if (dat_335510 != 0) {
            dat_171f30[line][24] = ' ';
            dat_171f30[line][25] = 'O';
            dat_171f30[line][26] = 'N';
        } else {
            dat_171f30[line][24] = 'O';
            dat_171f30[line][25] = 'F';
            dat_171f30[line][26] = 'F';
        }
        break;
    case 2:
        if (dat_171bac != 0) {
            dat_171f30[line][24] = ' ';
            dat_171f30[line][25] = 'O';
            dat_171f30[line][26] = 'N';
        } else {
            dat_171f30[line][24] = 'O';
            dat_171f30[line][25] = 'F';
            dat_171f30[line][26] = 'F';
        }
        break;
    }
}

/* 0x122aa6: draws the screen with the three switches. Only the end differs:
 * the original makes its last call and jumps to the epilogue in 0x121069; ours
 * jumps to that call in 0x12261c. */
void sub_122aa6(void)
{
    int y, i;

    sub_127cb1();
    sub_1208f1(12, dat_16169d);
    dat_3590ac = 0;
    for (i = 0, y = 48; i < 3; i++, y += 24) {
        sub_122a31(i);
        sub_120aa3(160, y, dat_171f30[i]);
    }
    sub_120aa3(160, 144, dat_161611);
}

/* 0x122b0e: opens the screen with the three switches. Only the final jump's
 * distance differs: it reaches the same code as the original's, at 0x12239b,
 * in 0x122366. */
void sub_122b0e(void)
{
    dat_171cc4 = 160;
    dat_171cc8 = 150;
    sub_122aa6();
    dat_171d1d = 9;
    dat_171cf0 = 168;
    dat_171cf4 = -168;
    dat_171cf8 = 1;
    dat_171cfc = dat_33706a.field_1b1a;
}

/* 0x122b48: one tick of that screen with a button held: flips the switch
 * pointed at, once in 36 ticks, the second with the palette faded out around
 * the change; line 4 leaves the screen. */
void sub_122b48(void)
{
    int elapsed, i;

    if (dat_3354e0 != 0 || dat_3354dc != 0) {
        elapsed = dat_33706a.field_1b1a - dat_171d25;
        if (elapsed > 35)
            dat_171d25 = dat_33706a.field_1b1a;
        if (elapsed > 35) {
            for (i = 0; i < 3; i++) {
                if (sub_120b1c(dat_171cc4, dat_171cc8) == i + 1) {
                    switch (i) {
                    case 0:
                        dat_1719dc ^= 1;
                        break;
                    case 1:
                        dat_335510 ^= 1;
                        sub_12074d();
                        dat_16dcbf = 0;
                        sub_1129b6(dat_335510);
                        sub_1207aa();
                        break;
                    case 2:
                        dat_171bac ^= 1;
                        break;
                    }
                    sub_122a31(i);
                    sub_120d09(i + 1);
                }
            }
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 4) {
            dat_171cf8 = 0;
            dat_171d1d = 4;
        }
    } else {
        dat_171d25 = 0;
    }
}

/* 0x122c34: draws the list of custom files: 8 names from dat_16f704. */
void sub_122c34(void)
{
    char name[9];
    const char *entry;
    int i, j;

    sub_127cb1();
    sub_1208f1(12, dat_1616ac);
    dat_3590ac = 0;
    name[8] = 0;
    entry = dat_342dd8[dat_16f704];
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++)
            name[j] = entry[j];
        sub_12092c(160, i * 12 + 48, name);
        entry += 8;
    }
    sub_120aa3(55, 36, dat_1616c1);
    sub_120aa3(55, i * 12 + 48, dat_161633);
    sub_120aa3(265, i * 12 + 48, dat_161611);
    sub_120aa3(265, 36, dat_171f3c);
}

/* 0x122cf0: opens the list of custom files with the first kind. Only the final
 * jump's distance differs: it reaches the same code as the original's, at
 * 0x1223b8, in 0x122366. */
void sub_122cf0(void)
{
    dat_16f704 = 0;
    sub_116cd4(dat_1616c4);
    dat_171f47 = 1;
    dat_171cc4 = 265;
    dat_171cc8 = 150;
    sub_122c34();
    dat_171d1d = 40;
    dat_171cf0 = 168;
    dat_171cf4 = -168;
    dat_171cf8 = 1;
    dat_171cfc = dat_33706a.field_1b1a;
}

/* 0x122d5e: one tick of that list with a button held: lines 1 and 2 scroll it,
 * once in 6 ticks; line 4 changes the kind of file, once in 26; line 3 leaves
 * the screen. Only the jumps differ: they reach the same code as the
 * original's. */
void sub_122d5e(void)
{
    int elapsed;

    if (dat_3354e0 != 0 || dat_3354dc != 0) {
        elapsed = dat_33706a.field_1b1a - dat_171d25;
        if (elapsed > 5) {
            if (sub_120b1c(dat_171cc4, dat_171cc8) == 1) {
                dat_16f704--;
                if (dat_16f704 < 0)
                    dat_16f704 = 0;
                sub_122c34();
                dat_171d25 = dat_33706a.field_1b1a;
            }
            if (sub_120b1c(dat_171cc4, dat_171cc8) == 2) {
                if (dat_16f704 < dat_16f692 - 8)
                    dat_16f704++;
                sub_122c34();
                dat_171d25 = dat_33706a.field_1b1a;
            }
        }
        if (elapsed > 25) {
            if (sub_120b1c(dat_171cc4, dat_171cc8) == 4) {
                dat_171f47 ^= 1;
                if (dat_171f47 != 0) {
                    sub_14a29d(dat_171f3c, dat_1616da);
                    dat_16f704 = 0;
                    sub_116cd4(dat_1616c4);
                } else {
                    sub_14a29d(dat_171f3c, dat_1616e5);
                    dat_16f704 = 0;
                    sub_116cd4(dat_161687);
                }
                sub_122c34();
                dat_171d25 = dat_33706a.field_1b1a;
            }
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 3) {
            dat_171cf8 = 0;
            dat_171d1d = 12;
        }
    } else {
        dat_171d25 = 0;
    }
}

/* 0x122ebd: draws the screen for loading and saving: 5 lines. Only the final
 * jump's distance differs: it reaches the same code as the original's, at
 * 0x122109, in 0x1220a0. */
void sub_122ebd(void)
{
    int i, y;

    sub_127cb1();
    sub_1208f1(12, dat_1616f0);
    dat_3590ac = 0;
    for (i = 0, y = 60; i < 5; i++, y += 12)
        sub_120aa3(160, y, dat_171f4b[i]);
    sub_120aa3(160, 144, dat_161611);
}

/* 0x122f06: opens the screen for loading and saving. Only the final jump's
 * distance differs: it reaches the same code as the original's, at 0x12239b,
 * in 0x122366. */
void sub_122f06(void)
{
    dat_171cc4 = 160;
    dat_171cc8 = 150;
    sub_122ebd();
    dat_171d1d = 12;
    dat_171cf0 = 168;
    dat_171cf4 = -168;
    dat_171cf8 = 1;
    dat_171cfc = dat_33706a.field_1b1a;
}

/* 0x122f40: whether the file can be opened for reading. */
int sub_122f40(const char *name)
{
    FILE *file;

    file = fopen(name, dat_161703);
    if (file != 0) {
        fclose(file);
        return 1;
    }
    return 0;
}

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
 * what is to be done; lines 5 and 6 leave the screen. Only the jumps differ:
 * they reach the same code as the original's (0x1224f0, in 0x1223c2, among
 * it). */
void sub_123099(void)
{
    int i;

    if (dat_3354e0 != 0 || dat_3354dc != 0) {
        i = 0;
        while (i < 3) {
            if (sub_120b1c(dat_171cc4, dat_171cc8) == i + 1) {
                dat_171f77 = i;
                dat_171cf8 = 0;
                dat_171d1d = 14;
            }
            i++;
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

/* 0x1231b4: opens the screen that asks. Only the final jump's distance
 * differs: it reaches the same code as the original's, at 0x1223b8, in
 * 0x122366. */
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

/* 0x123212: one tick of the screen that asks: counts down to the action and to
 * leaving, and else, with the button held, takes the answer. */
void sub_123212(void)
{
    if (dat_171f7f != 0) {
        dat_171f7f--;
        if (dat_171f7f == 0) {
            dat_171cf8 = 0;
            dat_171d1d = 12;
        }
    } else if (dat_171f7b != 0) {
        if (dat_171f7b > 2) {
            dat_171f7b -= 0x10000;
        } else {
            if (dat_171f7b == 1)
                sub_122fdf();
            if (dat_171f7b == 2)
                sub_123037();
            dat_171cf8 = 0;
            dat_171d1d = 12;
        }
    } else if (dat_3354e0 != 0) {
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 1) {
            switch (dat_171f77) {
            case 0:
                dat_171f7b = 0x20001;
                sub_1208f1(114, dat_161730);
                break;
            case 1:
                dat_171f7b = 0x20002;
                sub_1208f1(114, dat_16173e);
                break;
            case 2:
                sub_12307c();
                dat_171cf8 = 0;
                dat_171d1d = 12;
                break;
            }
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 2) {
            dat_171cf8 = 0;
            dat_171d1d = 12;
        }
    }
}

/* 0x12334b: ranks the 80 worms of dat_1709e0, those with field_96 at 0 last,
 * and writes the first eight into the lines: the worm's name, the team's and
 * the points, with a '-' before them if the score is negative. Only the final
 * jump's distance differs: it goes to the epilogue in 0x121a9b, which does not
 * match. */
void sub_12334b(void)
{
    int team, i, j, worm, n;
    rank_t swap;

    n = 0;
    team = 0;
    while (team < 20) {
        for (worm = 1; worm < 5; worm++) {
            dat_3439bc[n].worm = team << 16 | worm;
            if (dat_1709e0[team].field_96[worm] != 0) {
                dat_3439bc[n].score =
                    (dat_1709e0[team].field_5a[worm] * 100
                     / dat_1709e0[team].field_96[worm]) << 16
                    | dat_1709e0[team].field_5a[worm];
                if (dat_3439bc[n].score > 9999 << 16)
                    dat_3439bc[n].score =
                        dat_1709e0[team].field_5a[worm] | 9999 << 16;
            } else {
                dat_3439bc[n].score = 0xf0000001;
            }
            n++;
        }
        team++;
    }
    while (n != 0) {
        n = 0;
        for (i = 0; i < 79; i++) {
            if (dat_3439bc[i].score < dat_3439bc[i + 1].score) {
                swap = dat_3439bc[i];
                dat_3439bc[i] = dat_3439bc[i + 1];
                dat_3439bc[i + 1] = swap;
                n = 1;
            }
        }
    }
    i = 0;
    while (i < 8) {
        if (dat_3439bc[i].score != 0xf0000001) {
            team = dat_3439bc[i].worm >> 16;
            worm = dat_3439bc[i].worm & 0xffff;
            j = 0;
            while (j < 16) {
                dat_171f83[i][j] = dat_1709e0[team].name[worm][j];
                if (j < 8)
                    dat_171f83[i][17 + j] = dat_1709e0[team].name[0][j];
                j++;
            }
            sub_121013(dat_171f83[i] + 25, dat_3439bc[i].score >> 16, 5);
            j = 25;
            while (dat_171f83[i][j] == ' ' && j < 30)
                j++;
            if (dat_3439bc[i].score < 0)
                dat_171f83[i][j - 1] = '-';
        } else {
            j = 0;
            while (j < 16) {
                dat_171f83[i][j] = '-';
                if (j < 8)
                    dat_171f83[i][17 + j] = '-';
                j++;
            }
            sub_121013(dat_171f83[i] + 25, 0, 5);
        }
        i++;
    }
}

/* 0x12356b: draws the ranking. Only the final jump's distance differs: it
 * reaches the same code as the original's, at 0x122109, in 0x1220a0. */
void sub_12356b(void)
{
    int y, i;

    sub_127cb1();
    dat_3590ac = 0;
    sub_12092c(160, 0, dat_16174d);
    sub_12092c(160, 24, dat_16175c);
    for (i = 0, y = 42; i < 8; i++, y += 12)
        sub_12092c(160, y, dat_171f83[i]);
    sub_120aa3(160, 144, dat_161611);
}

/* 0x1235c8: ranks the worms and opens the screen. Only the final jump's
 * distance differs: it reaches the same code as the original's, at 0x12239b,
 * in 0x122366. */
void sub_1235c8(void)
{
    dat_171cc4 = 160;
    dat_171cc8 = 150;
    sub_12334b();
    sub_12356b();
    dat_171d1d = 16;
    dat_171cf0 = 168;
    dat_171cf4 = -168;
    dat_171cf8 = 1;
    dat_171cfc = dat_33706a.field_1b1a;
}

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

/* 0x12364a: draws the question and opens its screen. */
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
 * not, and both leave. Only the jumps differ: they reach the same code as the
 * original's, and the last goes to 0x122010, in 0x121fb1. */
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
 * the original jumps to 0x122b04, in 0x122aa6; ours to the same last call,
 * which it keeps in 0x12261c. */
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

/* 0x123974: opens the first page. Only the final jump's distance differs: it
 * reaches the same code as the original's, at 0x12239b, in 0x122366. */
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
 * screens 4 and 41. Only the jumps differ: they reach the same code as the
 * original's (0x1224f0, in 0x1223c2, and 0x122a20, in 0x122701, among it). */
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

/* 0x123d95: draws the second page of the game options. */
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

/* 0x123deb: opens the second page. Only the final jump's distance differs: it
 * reaches the same code as the original's, at 0x12239b, in 0x122366. */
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
 * 5 and 7 step through 0 to 3, the others flip. */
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

/* 0x124011: writes the value of one of the third page's lines into it. It has
 * two jump tables end to end, 5 entries at 0x123fe9 and 5 at 0x123ffd. */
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
 * the original jumps to 0x122aff, in 0x122aa6; ours to the same code, which it
 * keeps in 0x12261c. */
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

/* 0x124187: opens the third page. Only the final jump's distance differs: it
 * reaches the same code as the original's, at 0x12239b, in 0x122366. */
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

/* 0x1241d5: one tick of the third page, as 0x1239dd of the first: line 1 steps
 * through 0 to 3, line 3 through 0 to 4, the others flip. Only the jumps
 * differ: they reach the same code as the original's (0x1224f0, in 0x1223c2,
 * among it). */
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
 * differs: the original jumps to 0x122b04, in 0x122aa6; ours to the same last
 * call, which it keeps in 0x12261c. */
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

/* 0x1243ec: opens the screen of the mission. Only the final jump's distance
 * differs: it reaches the same code as the original's, at 0x12239b, in
 * 0x122366. */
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

/* 0x124426: starts typing a password. */
void sub_124426(void)
{
    sub_14a29d(dat_34399c, dat_1617e2);
    dat_17200f = 1;
    dat_16dd3f = 1;
    dat_172013 = 0;
}

/* 0x124456: looks the typed password up and chooses its mission. Returns 0 if
 * there is one. */
int sub_124456(void)
{
    int result, i;

    result = 1;
    i = 0;
    while (i < 25 && result != 0) {
        result = strcmp(dat_34399c + 9, dat_17293c[i].password);
        i++;
        if (result == 0)
            dat_1745f6 = i - 1;
    }
    return result;
}

/* 0x124499: takes a key of the password: a capital, a digit or a space is
 * added, 8 takes the last one away, and 10 ends: with a mission's password,
 * its screen is left for screen 43. */
void sub_124499(void)
{
    uint8_t c;
    int length;

    c = sub_11634e();
    length = 8;
    if (c == 0)
        return;
    if (((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == ' ')
        && dat_172013 < length) {
        dat_34399c[9 + dat_172013] = c;
        dat_34399c[10 + dat_172013] = 0;
        if (dat_172013 < length)
            dat_172013++;
    } else if (c == 8 && dat_172013 != 0) {
        dat_172013--;
        dat_34399c[9 + dat_172013] = ' ';
        dat_34399c[10 + dat_172013] = 0;
    } else if (c == 10) {
        dat_17200f = 0;
        dat_16dd3f = 0;
        if (sub_124456() == 0) {
            dat_171cf8 = 0;
            dat_171d1d = 43;
        }
    }
    sub_120d09(1);
}

/* 0x12456b: one tick of the password's screen: line 1 starts typing, line 2
 * leaves; and takes a key while typing. */
void sub_12456b(void)
{
    if (dat_3354e0 != 0 || dat_3354dc != 0) {
        if ((int)(dat_33706a.field_1b1a - dat_171d25) > 35)
            dat_171d25 = dat_33706a.field_1b1a;
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 1) {
            sub_124426();
            sub_120d09(1);
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 2) {
            dat_17278c = 0;
            dat_171cf8 = 0;
            dat_171d1d = -1;
            sub_120510();
        }
    } else {
        dat_171d25 = 0;
    }
    if (dat_17200f != 0)
        sub_124499();
}

/* 0x12460d: writes the rankings' lines. */
void sub_12460d(void)
{
    int i, j;

    for (i = 0; i < 10; i++)
        for (j = 0; j < 20; j++)
            dat_172017[i][j] = ' ';
    i = 0;
    while (i < 10) {
        for (j = 0; j < 8; j++)
            dat_172017[i][j] = dat_171bb0[i].name[j];
        sub_121013(dat_172017[i] + 12, dat_171bb0[i].field_10, 5);
        sub_121013(dat_172017[i] + 22, dat_171bb0[i].field_14 * 100 / 25, 2);
        i++;
    }
}

/* 0x1246b4: draws the rankings of the challenge mode. */
void sub_1246b4(void)
{
    int i, y;

    sub_127cb1();
    sub_12460d();
    sub_12092c(160, 0, dat_1617f1);
    dat_3590ac = 0;
    for (i = 0, y = 24; i < 10; i++, y += 12)
        sub_1208f1(y, dat_172017[i]);
    sub_120aa3(160, 153, dat_161611);
}

/* 0x124711: opens the rankings. Only the final jump's distance differs: it
 * reaches the same code as the original's, at 0x12239b, in 0x122366. */
void sub_124711(void)
{
    sub_140223();
    dat_171cc4 = 160;
    dat_171cc8 = 157;
    sub_1246b4();
    dat_171d1d = 44;
    dat_171cf0 = 168;
    dat_171cf4 = -168;
    dat_171cf8 = 1;
    dat_171cfc = dat_33706a.field_1b1a;
}

/* 0x124750: one tick of the rankings: line 1 leaves them. */
void sub_124750(void)
{
    if (dat_3354e0 != 0 || dat_3354dc != 0) {
        if ((int)(dat_33706a.field_1b1a - dat_171d25) > 35)
            dat_171d25 = dat_33706a.field_1b1a;
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 1) {
            dat_17278c = 0;
            dat_171cf8 = 0;
            dat_171d1d = 1;
        }
    } else {
        dat_171d25 = 0;
    }
}

/* 0x1247b3: draws the ten lines under "CHALLENGE MODE". Only the final jump's
 * distance differs: it reaches the same code as the original's, at 0x122113,
 * in 0x1220a0. */
void sub_1247b3(void)
{
    int i, y;

    sub_127cb1();
    sub_12092c(160, 0, dat_16157f);
    dat_3590ac = 0;
    for (i = 0, y = 24; i < 10; i++, y += 12)
        sub_12092c(160, y, dat_17203f[i]);
    sub_120aa3(160, 147, dat_161809);
}

/* 0x124808: opens that screen and starts a tune. */
void sub_124808(void)
{
    dat_171cc4 = 160;
    dat_171cc8 = 151;
    sub_1247b3();
    dat_171d1d = 45;
    dat_171cf0 = 168;
    dat_171cf4 = -168;
    dat_171cf8 = 1;
    dat_171cfc = dat_33706a.field_1b1a;
    sub_13d102();
    sub_110096(dat_171ee8[14], dat_1719cc * 255 / 10);
    sub_13d13e();
}

/* 0x124896: one tick of that screen: line 1 goes on to screen 44. */
void sub_124896(void)
{
    if (dat_3354e0 != 0 || dat_3354dc != 0) {
        if ((int)(dat_33706a.field_1b1a - dat_171d25) > 35)
            dat_171d25 = dat_33706a.field_1b1a;
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 1) {
            dat_17278c = 0;
            dat_171cf8 = 0;
            dat_171d1d = 44;
        }
    } else {
        dat_171d25 = 0;
    }
}

/* 0x1248fe: draws the screen of the worm options. Only the final jump's
 * distance differs: it reaches the same code as the original's, at 0x122109,
 * in 0x1220a0. */
void sub_1248fe(void)
{
    int i, y;

    sub_127cb1();
    dat_3590ac = 0;
    sub_12092c(160, 12, dat_161812);
    for (i = 0, y = 48; i < 5; i++, y += 12)
        sub_120aa3(160, y, dat_171f5f[i]);
    sub_120aa3(160, 144, dat_161611);
}

/* 0x12494c: opens it. Only the final jump's distance differs: it reaches the
 * same code as the original's, at 0x12239b, in 0x122366. */
void sub_12494c(void)
{
    dat_171cc4 = 160;
    dat_171cc8 = 150;
    sub_1248fe();
    dat_171d1d = 4;
    dat_171cf0 = 168;
    dat_171cf4 = -168;
    dat_171cf8 = 1;
    dat_171cfc = dat_33706a.field_1b1a;
}

/* 0x124986: one tick of it: each of its six lines goes to a screen. Only the
 * jumps differ: they reach the same code as the original's (0x1224df, in
 * 0x1223c2, among it). */
void sub_124986(void)
{
    if (dat_3354e0 != 0) {
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 1) {
            dat_171cf8 = 0;
            dat_171d1d = 5;
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 2) {
            dat_171cf8 = 0;
            dat_171d1d = 6;
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 3) {
            dat_171cf8 = 0;
            dat_171d1d = 12;
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 4) {
            dat_171cf8 = 0;
            dat_171d1d = 7;
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 5) {
            dat_171cf8 = 0;
            dat_171d1d = 9;
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 6) {
            dat_171cf8 = 0;
            dat_171d1d = 1;
        }
    }
}

/* 0x124a85: counts a tick of the round and of the match, and of the time left
 * if the round's time is not off. */
void sub_124a85(void)
{
    if (dat_16dcc3 == 0 && dat_16dccb == 0 && dat_16f390 == 0
        && dat_33706a.field_18d6 != 0 && dat_17206b >= 0) {
        if (dat_1719bc < 35 && dat_17206b != 0)
            dat_17206b--;
        dat_17206f++;
        dat_172067++;
    }
}

/* 0x124aec: sets the round's time: 3000 ticks per step of the option, 15000
 * with dat_171dbc set, and 250 more. With dat_17278c set it is 6000, and once,
 * one time in six, 14000. */
void sub_124aec(void)
{
    if (dat_17278c != 0) {
        dat_17206b = 6000;
        if (dat_16dd77 == 0 && sub_128021(0, 5) == 0) {
            dat_17206b = 14000;
            dat_16dd77 = 1;
        }
    } else {
        dat_17206b = dat_1719bc * 3000;
    }
    if (dat_171dbc != 0)
        dat_17206b = 15000;
    dat_17206f = 0;
    dat_17206b += 250;
}

/* 0x124b79: starts the match's time and the round's. */
void sub_124b79(void)
{
    dat_172067 = 0;
    sub_124aec();
}

/* 0x124b89: the round's time left in seconds of 50 ticks. */
int sub_124b89(void)
{
    dat_172073 = dat_17206b / 50 == 0;
    return dat_17206b / 50;
}

/* 0x124bba: writes the round's time, minutes and seconds of 50 ticks, into a
 * line and draws it at y. */
void sub_124bba(int y)
{
    int total, minutes, seconds;

    total = dat_17206f / 50;
    minutes = total / 60;
    seconds = total % 60;
    if (dat_16f6fc != 0) {
        sub_121013(dat_1720d8 + 17, minutes, 2);
        if (dat_1720d8[17] == ' ')
            dat_1720d8[17] = '0';
        sub_121013(dat_1720d8 + 20, seconds, 2);
        if (dat_1720d8[20] == ' ')
            dat_1720d8[20] = '0';
        sub_12092c(160, y, dat_1720d8);
    } else {
        sub_121013(dat_17209a + 13, minutes, 2);
        if (dat_17209a[13] == ' ')
            dat_17209a[13] = '0';
        sub_121013(dat_17209a + 16, seconds, 2);
        if (dat_17209a[16] == ' ')
            dat_17209a[16] = '0';
        sub_12092c(160, y, dat_17209a);
    }
}

/* 0x124cac: the same with the match's time and its number of rounds, with an
 * 'S' behind "ROUND" for more than one. */
void sub_124cac(int y)
{
    int total, minutes, seconds;

    total = dat_172067 / 50;
    minutes = total / 60;
    seconds = total % 60;
    sub_121013(dat_1720f3 + 6, minutes, 2);
    if (dat_1720f3[6] == ' ')
        dat_1720f3[6] = '0';
    sub_121013(dat_1720f3 + 9, seconds, 2);
    if (dat_1720f3[9] == ' ')
        dat_1720f3[9] = '0';
    sub_121013(dat_1720f3 + 13, dat_1720ef, 2);
    if (dat_1720f3[13] == ' ')
        dat_1720f3[13] = '0';
    if (dat_1720ef > 1)
        dat_1720f3[21] = 'S';
    else
        dat_1720f3[21] = ' ';
    sub_12092c(160, y, dat_1720f3);
}

/* 0x124d7a: draws "ROUND DRAWN", whether the time ran out, the round's time and
 * how the match goes on. */
void sub_124d7a(void)
{
    sub_127cb1();
    dat_3590ac = 0;
    sub_1208f1(48, dat_161820);
    if (dat_172073 != 0)
        sub_1208f1(60, dat_16182c);
    sub_124bba(84);
    if (dat_1719c8 != 0 && dat_171dbc == 0)
        sub_120aa3(160, 144, dat_16183d);
    else
        sub_120aa3(160, 144, dat_16184f);
}

/* 0x124dea: opens that screen. It takes an argument that it does not read:
 * 0x12789e passes the winners' bits. */
void sub_124dea(int unused)
{
    dat_171cc4 = 160;
    dat_171cc8 = 150;
    sub_124d7a();
    dat_171d1d = 20;
    dat_171cf0 = 168;
    dat_171cf4 = -168;
    dat_171cf8 = 1;
    dat_171cfc = dat_33706a.field_1b1a;
    dat_33706a.field_18d6 = 1;
    dat_33706a.field_1b16 = 1;
    dat_33706a.field_1a8e = 0;
}

/* 0x124e5a: one tick of it: line 1 goes on, into sudden death, with the round's
 * time carried over, if that option is set and it has not begun. */
void sub_124e5a(void)
{
    int time;

    if (dat_3354e0 != 0) {
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 1) {
            if (dat_1719c8 != 0 && dat_171dbc == 0) {
                dat_16dcd7 = 1;
                dat_171dbc = 1;
                dat_33706a.field_18d6 = 1;
                time = dat_17206f;
                sub_124aec();
                dat_17206f += time;
                dat_172073 = 0;
                dat_171cf8 = 0;
                dat_171d1d = -3;
                sub_119612();
                sub_12056c();
            } else {
                dat_33706a.field_18d6 = 0;
                dat_17278c = 0;
                dat_171cf8 = 0;
                dat_171d1d = -2;
                sub_120510();
            }
        }
    }
}

/* 0x124f09: draws the quit options; in the challenge mode (inferred) the
 * first two are blank. */
void sub_124f09(void)
{
    sub_127cb1();
    sub_12092c(160, 12, dat_16185e);
    dat_3590ac = 0;
    if (dat_16f6fc == 0) {
        sub_120aa3(160, 48, dat_16183d);
        sub_120aa3(160, 72, dat_16186c);
        sub_120aa3(160, 96, dat_16187c);
    } else {
        sub_120aa3(160, 48, dat_160b55);
        sub_120aa3(160, 72, dat_160b55);
        sub_120aa3(160, 84, dat_161888);
    }
    sub_120aa3(160, 144, dat_161899);
}

/* 0x124fb0: sets five settings aside and gives them other values. */
void sub_124fb0(void)
{
    dat_17210b = dat_16dd4b;
    dat_16dd4b = 176;
    dat_17210f = dat_16dd47;
    dat_16dd47 = 0;
    dat_172113 = dat_16dd43;
    dat_16dd43 = 0;
    dat_172117 = dat_16dd67;
    dat_16dd67 = 0;
    dat_17211b = dat_16dd53;
    dat_16dd53 = 0;
}

/* 0x12500c: puts them back. */
void sub_12500c(void)
{
    dat_16dd4b = dat_17210b;
    dat_16dd47 = dat_17210f;
    dat_16dd43 = dat_172113;
    dat_16dd67 = dat_172117;
    dat_16dd53 = dat_17211b;
}

/* 0x12503f: opens the quit options. Only the final jump's distance differs:
 * it reaches the same code as the original's, at 0x1223b8, in 0x122366. */
void sub_12503f(void)
{
    dat_16f390 = 1;
    sub_124fb0();
    if (dat_16f6fc != 0) {
        dat_171cc4 = 160;
        dat_171cc8 = 90;
    } else {
        dat_171cc4 = 160;
        dat_171cc8 = 102;
    }
    sub_124f09();
    dat_171d1d = 30;
    dat_171cf0 = 168;
    dat_171cf4 = -168;
    dat_171cf8 = 1;
    dat_171cfc = dat_33706a.field_1b1a;
}

/* 0x1250c5: one tick of them: lines 1 and 2, not there in the challenge mode,
 * start sudden death and draw the round; line 3 resumes and line 4 leaves for
 * the main menu. */
void sub_1250c5(void)
{
    int time;

    if (dat_3354e0 != 0) {
        if (dat_16f6fc == 0 && sub_120b1c(dat_171cc4, dat_171cc8) == 1) {
            sub_13d102();
            sub_13c3d9();
            sub_113d7b();
            sub_13d13e();
            dat_16dda7 = 50;
            dat_16dcd7 = 1;
            dat_16f390 = 0;
            dat_33706a.field_18de = dat_17211f;
            dat_171dbc = 1;
            dat_33706a.field_18d6 = 1;
            time = dat_17206f;
            sub_124aec();
            dat_17206f += time;
            dat_172073 = 0;
            dat_171cf8 = 0;
            dat_171d1d = -3;
            dat_33706a.field_04d8[dat_33706a.field_1876].field_84 = 1;
            sub_12056c();
        }
        if (dat_16f6fc == 0 && sub_120b1c(dat_171cc4, dat_171cc8) == 2) {
            dat_16f390 = 0;
            dat_17278c = 0;
            dat_171cf8 = 0;
            dat_171d1d = -2;
            dat_16dceb = 1;
            dat_16dce7 = 1;
            sub_120510();
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 3) {
            sub_13d102();
            sub_13c3d9();
            sub_113d7b();
            sub_13d13e();
            dat_33706a.field_18de = dat_17211f;
            dat_16dda7 = 50;
            dat_16f390 = 0;
            dat_33706a.field_18d6 = 1;
            dat_171cf8 = 0;
            dat_171d1d = -3;
            dat_33706a.field_04d8[dat_33706a.field_1876].field_84 = 1;
            sub_12500c();
            sub_12056c();
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 4) {
            dat_33706a.field_1858 = 1;
            dat_33706a.field_18d6 = 0;
            dat_171cf8 = 0;
            dat_171d1d = 1;
            dat_16f390 = 0;
            dat_16f6c8 = 0;
            dat_172244 = 0;
            dat_17223c = 0;
            dat_172248 = 0;
        }
    }
}

/* 0x1252b5: for each of the four sides in `mask` that has a team, draws a
 * line with the team's name, which of the three lines y tells, and moves y
 * down by 12. Returns y. */
int sub_1252b5(int mask, int y)
{
    line24_t round = dat_1203b1;
    line24_t match = dat_1203c9;
    line28_t challenge = dat_1203e1;
    char *line;
    int i, j, team;

    if (y == 85)
        line = challenge.text;
    else if (y == 72)
        line = match.text;
    else
        line = round.text;
    i = 0;
    while (i < 4) {
        if ((mask & 1 << i) != 0 && (team = dat_171d3c[i]) >= 0) {
            for (j = 0; j < 8; j++)
                line[j] = dat_1709e0[team].name[0][j];
            sub_1208f1(y, line);
            y += 12;
        }
        i++;
    }
    return y;
}

/* 0x125370: draws the result of a round, or in the challenge mode of a
 * mission. With "AFTER TIME OUT" the mission's number is the one from 0, one
 * less than without. Only the final jump's distance differs: the last arm
 * goes, as the original's does, to 0x125f27, the last call and epilogue of
 * 0x125edd. */
void sub_125370(int mask)
{
    sub_127cb1();
    dat_3590ac = 0;
    if (dat_16f6fc != 0) {
        sub_121013(dat_1720cb + 10, dat_1745f6 + 1, 2);
        if (dat_1720cb[10] == ' ')
            dat_1720cb[10] = '0';
        sub_121013(dat_1720ad + 10, dat_1745f6, 2);
        if (dat_1720ad[10] == ' ')
            dat_1720ad[10] = '0';
        if (dat_172073 != 0)
            sub_1208f1(18, dat_1720ad);
        else
            sub_1208f1(18, dat_1720cb);
        sub_124bba(48);
        sub_1252b5(mask, 85);
        if (dat_16dd07 != 0) {
            sub_1401ba();
            if (dat_1745f6 + 1 == 25)
                sub_120aa3(160, 144, dat_161809);
            else
                sub_120aa3(160, 144, dat_1618ab);
            if (dat_1745f6 + 1 != 25) {
                sub_14a29d(dat_17212b + 18,
                           dat_17293c[dat_1745f6 + 1].password);
                sub_12092c(160, 114, dat_17212b);
            }
        } else {
            sub_120aa3(160, 144, dat_1618be);
            sub_121013(dat_17212f + 15, dat_172938, 5);
            sub_1208f1(114, dat_17212f);
        }
    } else {
        sub_121013(dat_172091 + 6, dat_1720ef, 2);
        if (dat_172091[6] == ' ')
            dat_172091[6] = '0';
        sub_121013(dat_172077 + 6, dat_1720ef, 2);
        if (dat_172077[6] == ' ')
            dat_172077[6] = '0';
        if (dat_172073 != 0)
            sub_1208f1(24, dat_172077);
        else
            sub_1208f1(24, dat_172091);
        sub_124bba(48);
        sub_1252b5(mask, 84);
        sub_120aa3(160, 144, dat_16184f);
    }
}

/* 0x125572: opens that screen with its tune; after the last mission, goes to
 * the end of the challenge mode instead. The two calls of 0x110096 share the
 * tail of 0x124808 at 0x124883. */
void sub_125572(int mask)
{
    int level;

    if (dat_16f6fc != 0 && dat_16dd07 != 0 && dat_1745f6 + 1 == 25) {
        sub_124808();
    } else {
        dat_171cc4 = 160;
        dat_171cc8 = 150;
        sub_125370(mask);
        dat_171d1d = 21;
        dat_171cf0 = 168;
        dat_171cf4 = -168;
        dat_171cf8 = 1;
        dat_171cfc = dat_33706a.field_1b1a;
        sub_13d102();
        level = dat_1719cc * 255 / 10;
        if (dat_16f6fc == 0 || dat_16dd07 != 0)
            sub_110096(dat_171ee8[13], level);
        else
            sub_110096(dat_171ee8[15], level);
        sub_13d13e();
    }
}

/* 0x125636: one tick of it: line 1 goes on, in the challenge mode to the next
 * mission, the end or the rankings. */
void sub_125636(void)
{
    if (dat_3354e0 != 0) {
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 1) {
            if (dat_16f6fc != 0) {
                if (dat_16dd07 != 0) {
                    dat_1745f6++;
                    dat_171cf8 = 0;
                    if (dat_1745f6 != 25)
                        dat_171d1d = 43;
                    else
                        dat_171d1d = 45;
                } else {
                    dat_171cf8 = 0;
                    dat_171d1d = 44;
                }
            } else {
                dat_17278c = 0;
                dat_171cf8 = 0;
                dat_171d1d = -2;
                sub_120510();
            }
        }
    }
}

/* 0x1256e5: draws the result of a match. */
void sub_1256e5(int mask)
{
    sub_127cb1();
    dat_3590ac = 0;
    if (dat_172073 != 0 && dat_172123 > 1)
        sub_1208f1(0, dat_1618cf);
    else
        sub_1208f1(0, dat_1618eb);
    sub_124cac(36);
    sub_1252b5(mask, 72);
    sub_120aa3(160, 144, dat_1618f8);
    sub_13d102();
    sub_110096(dat_171ee8[14], dat_1719cc * 255 / 10);
    sub_13d13e();
}

/* 0x12577d: opens that screen. Only the final jump's distance differs: it
 * reaches the same code as the original's, at 0x12239b, in 0x122366. */
void sub_12577d(int mask)
{
    dat_171cc4 = 160;
    dat_171cc8 = 150;
    sub_1256e5(mask);
    dat_171d1d = 22;
    dat_171cf0 = 168;
    dat_171cf4 = -168;
    dat_171cf8 = 1;
    dat_171cfc = dat_33706a.field_1b1a;
}

/* 0x1257b7: one tick of it: line 1 goes on to screen 23. */
void sub_1257b7(void)
{
    if (dat_3354e0 != 0) {
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 1) {
            dat_171cf8 = 0;
            dat_171d1d = 23;
        }
    }
}

/* 0x125821: finds the worms of the match's four awards and draws each that
 * has one: its name and a number. A tie goes to the later worm. Unless a
 * switch of the table's screen or dat_17278c is set, the match's counts are
 * added to the teams' records. A fifth value is looked for and never used.
 * The body differs: the winners and their values take other stack slots and
 * registers; the original keeps "shown" in the slot of the name's last
 * position and tests it there, where ours knows it in a register, shares more
 * of the four cases and is 49 bytes shorter; and it ends in a jump to the
 * epilogue at 0x12118d. */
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

/* 0x125cb4: opens that screen with its tune. */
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

/* 0x125edd: draws the credits. 0x125370 and 0x125fa7 jump to its last call
 * and epilogue. */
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

/* 0x125f35: opens the screen of the credits. Only the final jump's distance
 * differs: it reaches the same code as the original's, at 0x12239b, in
 * 0x122366. */
void sub_125f35(void)
{
    dat_171cc4 = 160;
    dat_171cc8 = 156;
    sub_125edd();
    dat_171d1d = 11;
    dat_171cf0 = 168;
    dat_171cf4 = -168;
    dat_171cf8 = 1;
    dat_171cfc = dat_33706a.field_1b1a;
}

/* 0x125f6f: one tick of it: line 1 goes on to screen 46. */
void sub_125f6f(void)
{
    if (dat_3354e0 != 0) {
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 1) {
            dat_171cf8 = 0;
            dat_171d1d = 46;
        }
    }
}

/* 0x125fa7: draws the artists of the custom levels. It ends in a jump into
 * 0x125edd, to its last call. */
void sub_125fa7(void)
{
    int i, y;

    sub_127cb1();
    sub_12092c(160, 0, dat_161961);
    dat_3590ac = 0;
    for (i = 0, y = 18; i < 11; i++, y += 12)
        sub_1208f1(y, dat_172184[i]);
    sub_120aa3(160, 150, dat_161611);
}

/* 0x125ff1: opens the screen of the custom levels' artists. Only the final
 * jump's distance differs (it goes to 0x12239b, in 0x122366). */
void sub_125ff1(void)
{
    dat_171cc4 = 160;
    dat_171cc8 = 156;
    sub_125fa7();
    dat_171d1d = 46;
    dat_171cf0 = 168;
    dat_171cf4 = -168;
    dat_171cf8 = 1;
    dat_171cfc = dat_33706a.field_1b1a;
}

/* 0x12602b: one tick of it: line 1 leaves for screen 1. */
void sub_12602b(void)
{
    int line;

    if (dat_3354e0 != 0) {
        line = sub_120b1c(dat_171cc4, dat_171cc8);
        if (line == 1) {
            dat_171d1d = line;
            dat_171cf8 = 0;
        }
    }
}

/* 0x12605b: starts typing into line 1 to 5 of the screen of a team's names, the
 * cursor after what is there: the first name takes 8 characters, the others
 * 16. Any other number stops typing. A blank name is read one character before
 * its start. */
void sub_12605b(int line)
{
    dat_171d29 = line;
    dat_359094 = 16;
    if (line >= 1 && line <= 5) {
        dat_359098 = dat_171dc4[line - 1] + 13;
        if (line == 1)
            dat_359094 = 8;
        dat_16dd3f = 1;
    } else {
        dat_171d29 = 0;
        dat_16dd3f = 0;
    }
    if (dat_171d29 != 0) {
        dat_171d2d = dat_359094 - 1;
        while (dat_359098[dat_171d2d] == ' ' && dat_171d2d >= 0)
            dat_171d2d--;
        dat_171d2d++;
        dat_359098[dat_171d2d] = '_';
        sub_120c75(dat_171d29, 1);
        sub_120d09(dat_171d29);
        dat_359098[dat_171d2d] = ' ';
    } else {
        dat_16dd3f = 0;
    }
}

/* 0x126141: if the team's name is blank while it is being typed, stops typing,
 * leaves for screen 15 and returns 1; else returns 0. No caller was found. */
int sub_126141(void)
{
    int line;

    line = dat_171d29 - 1;
    if (line == 0 && sub_121926(dat_171dc4[line] + 13, 8)) {
        dat_171d29 = 0;
        dat_171cf8 = 0;
        dat_171d1d = 15;
        return 1;
    }
    return 0;
}

/* 0x126189: if a line is being typed into, takes the names back and stops. */
void sub_126189(void)
{
    if (dat_171d29 != 0) {
        sub_121a9b();
        sub_120c75(dat_171d29, 0);
        sub_120d09(dat_171d29);
        dat_171d29 = 0;
    }
}

/* 0x1261ba: stops typing unless the name typed is taken: then shows the line
 * that says so and returns 0; else returns 1. */
int sub_1261ba(void)
{
    if (dat_171d29 != 0) {
        if (sub_12194a(dat_359098, dat_171d21, dat_171d29 - 1)) {
            sub_121be1();
            return 0;
        }
        sub_121c0d();
        sub_126189();
    }
    return 1;
}

/* 0x1261f9: goes on to type into the next line, unless the name typed is
 * taken. */
void sub_1261f9(void)
{
    if (dat_171d29 != 0) {
        if (sub_12194a(dat_359098, dat_171d21, dat_171d29 - 1)) {
            sub_121be1();
        } else {
            sub_121a9b();
            sub_120c75(dat_171d29, 0);
            sub_120d09(dat_171d29);
            sub_12605b(++dat_171d29);
        }
    }
}

/* 0x126256: one tick of typing: takes a key. A character from ' ' to 'Z' is
 * added; 8 takes the last one away, with a shift key held all of them; 10 goes
 * on to the next line. Then draws the line with the cursor, if it changed. The
 * body differs in register allocation: the original also saves ECX and uses it
 * for the count of ticks it steps down, and loads the cursor into EDX before
 * testing it for 8, where ours tests it in memory. The original's jumps go to
 * the epilogue at 0x12118d, in 0x121069, ours, which does not save ECX, to
 * another epilogue. Ours is 330 bytes of 326. */
void sub_126256(void)
{
    uint8_t c;
    int at;

    if (dat_171d29 == 0)
        return;
    if (dat_1721b0 != 0) {
        dat_1721b0--;
        return;
    }
    c = sub_11634e();
    if (c != 0) {
        if (c >= ' ' && c <= 'Z' && dat_171d2d < dat_359094) {
            dat_359098[dat_171d2d] = c;
            dat_171d2d++;
            dat_1721b4 = 1;
            sub_121c0d();
        }
        if (c == 8 && dat_171d2d != 0) {
            dat_359098[--dat_171d2d] = ' ';
            if (dat_342bd8[0x2a] != 0 || dat_342bd8[0x36] != 0) {
                while (dat_171d2d != 0)
                    dat_359098[--dat_171d2d] = ' ';
            }
            dat_1721b4 = 1;
            sub_121c0d();
        }
        if (c == 10) {
            dat_16dd3f = 1;
            sub_1261f9();
            dat_1721b4 = 1;
        }
    }
    if (dat_171d29 != 0 && dat_1721b4 != 0) {
        at = dat_171d2d;
        dat_359098[at] = '_';
        sub_120d09(dat_171d29);
        dat_359098[at] = ' ';
    }
}

/* 0x12639c: while dat_16dcc3 is set and a line is being typed into, clears the
 * keys of scan codes 0x21 and 0x32 (F and M). No caller was found. */
void sub_12639c(void)
{
    if (dat_16dcc3 != 0 && dat_171d29 != 0) {
        dat_342bd8[0x21] = 0;
        dat_342bd8[0x32] = 0;
    }
}

/* 0x1263bd: draws the flag of team dat_171d21 on the view, at (268, 94). The
 * number of the flag is in the team's record in dat_171a50. */
void sub_1263bd(void)
{
    int x, y;
    const uint8_t *src;
    uint8_t *dst;

    src = dat_200c30 + dat_171a50[dat_171d21].flag * 16;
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
 * set. Its jumps go to the epilogue at 0x12118d, in 0x121069. */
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
                dat_171a50[dat_171d21].flag += step;
                if (dat_171a50[dat_171d21].flag < 0)
                    dat_171a50[dat_171d21].flag = 7;
                dat_171a50[dat_171d21].flag %= 8;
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
                    dat_171a50[dat_171d21].name[i] = name[i];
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
 * and 8 are not looked at while dat_1727f8 is set. */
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

/* 0x126bac: opens the screen dat_171d1d, if it is one that is opened so. Each
 * number is looked at in turn, also after a screen has been opened. */
void sub_126bac(void)
{
    if (dat_171d1d == 1)
        sub_120d73();
    if (dat_171d1d == 2)
        sub_120f49();
    if (dat_171d1d == 3)
        sub_121ead();
    if (dat_171d1d == 4)
        sub_12494c();
    if (dat_171d1d == 5)
        sub_123974();
    if (dat_171d1d == 6)
        sub_122366();
    if (dat_171d1d == 7)
        sub_122670();
    if (dat_171d1d == 8)
        sub_12364a();
    if (dat_171d1d == 9)
        sub_122b0e();
    if (dat_171d1d == 10)
        sub_1213e0();
    if (dat_171d1d == 11)
        sub_125f35();
    if (dat_171d1d == 12)
        sub_122f06();
    if (dat_171d1d == 14)
        sub_1231b4();
    if (dat_171d1d == 15)
        sub_121f16();
    if (dat_171d1d == 16)
        sub_1235c8();
    if (dat_171d1d == 23)
        sub_125cb4();
    if (dat_171d1d == 40)
        sub_122cf0();
    if (dat_171d1d == 41)
        sub_123deb();
    if (dat_171d1d == 42)
        sub_124187();
    if (dat_171d1d == 43)
        sub_1243ec();
    if (dat_171d1d == 44)
        sub_124711();
    if (dat_171d1d == 45)
        sub_124808();
    if (dat_171d1d == 46)
        sub_125ff1();
}

/* 0x126cee: gives each side's worms the value of dat_171d5c as their field_64
 * (energy, inferred). */
void sub_126cee(void)
{
    int i, j, value;

    for (i = 0; i < 4; i++) {
        value = dat_171d5c[i];
        dat_16dcef[i] = value;
        for (j = 0; j < 4; j++) {
            dat_33706a.field_04d8[i * 4 + j].field_64 = value;
            sub_11138d(i * 4 + j);
        }
    }
}

/* 0x126d38: sets up the sides' worms: a worm of a team with a name for it is
 * counted in dat_34369c, any other worm of such a team has three fields
 * cleared; for sides from dat_16dcd3 on, only field_18 of both is cleared. */
void sub_126d38(void)
{
    int i, j;

    sub_122122();
    sub_126cee();
    for (i = 0; i < 4; i++) {
        if (i >= dat_16dcd3) {
            for (j = 0; j < 4; j++) {
                dat_33706a.field_04d8[i * 4 + j].field_18 = 0;
                dat_34369c[i * 4 + j].field_18 = 0;
            }
        } else {
            for (j = 0; j < 4; j++) {
                if (dat_1709e0[dat_171d3c[i]].named[j + 1] != 0) {
                    dat_34369c[i * 4 + j].field_18 = 1;
                    dat_34369c[i * 4 + j].field_00 =
                        dat_33706a.field_04d8[i * 4 + j].field_64;
                } else {
                    dat_33706a.field_04d8[i * 4 + j].field_18 = 0;
                    dat_33706a.field_04d8[i * 4 + j].field_10 = 0;
                    dat_33706a.field_04d8[i * 4 + j].field_14 = 0;
                    dat_34369c[i * 4 + j].field_18 = 0;
                }
            }
        }
    }
}

/* 0x126def: sets up a round: in the challenge mode the mission, then one of
 * 0x1137fb and 0x113896, the sides, the round's values and time, and as many
 * draws from 0x135992 as a first draw of 5 to 10, drawn anew at each test,
 * says; and counts the round. */
void sub_126def(void)
{
    int i;

    if (dat_16f6fc != 0) {
        sub_13fe80(dat_1745f6);
        dat_34366c[0] = 0;
        dat_34366c[1] = 0;
        dat_16dd07 = 0;
        dat_16dd13 = 0;
    }
    dat_16dce3 = 1;
    dat_33706a.field_1b42 = 0;
    if (dat_16dceb != 0) {
        dat_16dceb = 0;
        if (dat_171b90 == 0)
            sub_1137fb();
    } else if (dat_171b90 != 0) {
        sub_113896();
    } else {
        sub_1137fb();
    }
    sub_12174c();
    dat_1721c8 = 0;
    dat_171dbc = 0;
    dat_33706a.field_18d2 = dat_1719c0 * 50;
    for (i = 0; i < sub_135992(5, 10); i++)
        dat_16dd2f += sub_135992(0, 0x7fff);
    dat_33706a.field_18d6 = 1;
    dat_1726d0 = -1;
    dat_16dcbb = 1;
    dat_1721c0 = -1;
    dat_1721c4 = 0;
    dat_1721cc = 0;
    sub_124aec();
    dat_172073 = 0;
    dat_1720ef++;
}

/* 0x126f12: starts what is counted per worm: all 16 count. */
void sub_126f12(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        dat_34369c[i].field_18 = 1;
        dat_34369c[i].field_04 = 0;
        dat_34369c[i].field_1c = 0;
        dat_34369c[i].field_24 = 0;
        dat_34369c[i].field_20 = 0;
        dat_34369c[i].field_08 = 0;
        dat_34369c[i].field_0c = 0;
        dat_34369c[i].field_10 = 0;
        dat_34369c[i].field_14 = 0;
        dat_34369c[i].field_28 = 0;
        dat_34369c[i].field_2c = 0;
    }
}

/* 0x126f6c: counts what the turn of `worm` did: for every worm still counted
 * whose energy changed, what it lost, and for `worm` what it took from other
 * sides' worms and how many of them it finished off, the most in one turn too.
 * Then adds the turn's time and counts the turn. */
void sub_126f6c(int worm)
{
    int kills, team, i;

    kills = dat_34369c[worm].field_04;
    team = worm / 4;
    for (i = 0; i < dat_16dcd3 * 4; i++) {
        if (dat_34369c[i].field_18 == 1
            && dat_34369c[i].field_00 != dat_33706a.field_04d8[i].field_64) {
            if (i / 4 != team) {
                dat_34369c[worm].field_0c++;
                dat_34369c[worm].field_24 +=
                    dat_34369c[i].field_00 - dat_33706a.field_04d8[i].field_64;
            }
            dat_34369c[i].field_20 +=
                dat_34369c[i].field_00 - dat_33706a.field_04d8[i].field_64;
            dat_34369c[i].field_08++;
            if (dat_33706a.field_04d8[i].field_64 == 0) {
                dat_34369c[i].field_18 = 2;
                dat_34369c[i].field_28++;
                if (i / 4 != team)
                    dat_34369c[worm].field_04++;
                dat_34369c[i].field_10++;
            }
            dat_34369c[i].field_00 = dat_33706a.field_04d8[i].field_64;
        }
    }
    kills = dat_34369c[worm].field_04 - kills;
    if (kills > dat_34369c[worm].field_1c)
        dat_34369c[worm].field_1c = kills;
    dat_34369c[worm].field_14 += dat_1721cc;
    dat_34369c[worm].field_2c++;
}

/* 0x1270df: starts a match: the sides, drawn for a demonstration, else the
 * teams chosen (the bits of dat_3590a4), and its first round. */
void sub_1270df(void)
{
    int i, n;

    sub_11383f();
    dat_16dce7 = 1;
    dat_1720ef = 0;
    if (dat_17278c != 0)
        dat_3590a0 = sub_128021(2, 4);
    if (dat_16f6fc != 0) {
        dat_3590a0 = 2;
        dat_3590a4 |= 0x80000;
    }
    dat_16dcd3 = dat_3590a0;
    dat_16dcff[3].field_08 = 0;
    dat_16dcff[2].field_08 = 0;
    dat_16dcff[1].field_08 = 0;
    dat_16dcff[0].field_08 = 0;
    sub_126f12();
    for (i = 0; i < 4; i++) {
        dat_34366c[i] = 0;
        dat_34367c[i] = 0;
        dat_34365c[i] = 0;
        dat_171d3c[i] = -1;
    }
    if (dat_17278c != 0) {
        n = sub_128021(0, 3);
        for (i = 0; i < dat_16dcd3; i++) {
            dat_171d3c[i] = n + 16;
            n = (n + 1) & 3;
        }
    } else {
        for (i = 0, n = 0; i < dat_16dcd3; i++, n++) {
            while ((dat_3590a4 & (1 << n)) == 0)
                n++;
            dat_171d3c[i] = n;
        }
    }
    sub_124b79();
    sub_126def();
    dat_16df32 = 1;
}

/* 0x12721c: unless dat_16f6c8 is 2 or 3: after dat_171cb8 seconds on a screen
 * of the front end with nothing pressed, starts a demonstration between 2 to
 * dat_1719c4 teams. */
void sub_12721c(void)
{
    int past, i, delay;

    past = dat_171d1d > 1;
    if (dat_16f6c8 == 2 || dat_16f6c8 == 3)
        return;
    delay = dat_171cb8;
    if (dat_33706a.field_18d6 != 0 || past || dat_171d1d >= 20)
        dat_1721d8 = dat_33706a.field_1b1a;
    if (dat_16dcc3 == 0 || dat_171ccc != 0 || dat_1721b4 != 0 || dat_171d29 != 0)
        dat_1721d8 = dat_33706a.field_1b1a;
    if (delay * 50 + dat_1721d8 < (int32_t)dat_33706a.field_1b1a
        && dat_171d1d > 0) {
        dat_17278c = 1;
        dat_3590a0 = sub_135992(2, dat_1719c4);
        dat_3590a4 = 0;
        for (i = 0; i < dat_3590a0; i++)
            dat_3590a4 |= 1 << i;
        dat_171cf8 = 0;
        dat_171d1d = -1;
        sub_120510();
    }
}

/* 0x127338: once a turn is over (another worm is the current one, or the
 * round's tick has stopped), counts what each side lost in it, and calls
 * 0x126f6c for the worm whose turn it was. Returns that worm's successor, -1
 * before the first turn, or -2 once the round is over. */
int sub_127338(void)
{
    counts4_t alive = dat_120404;
    int i, lost;

    if (dat_1721c0 == -2)
        return dat_1721c0;
    if (dat_33706a.field_1aaa != 0)
        dat_1721cc = 1;
    if ((dat_33706a.field_1876 != dat_1721c0
         && (int32_t)dat_33706a.field_1b1a >= dat_1721c4)
        || dat_33706a.field_18d6 == 0) {
        if (dat_1721c0 == -1) {
            for (i = 0; i < 4;)
                dat_34368c[i++] = 4;
        } else {
            i = 0;
            while (i < 16) {
                if (dat_33706a.field_04d8[i].field_18 != 0)
                    alive.n[i / 4]++;
                i++;
            }
            for (i = 0; i < dat_16dcd3; i++) {
                lost = dat_34368c[i] - alive.n[i];
                if (lost != 0) {
                    dat_34365c[i] += lost;
                    if (i != dat_1721c0 / 4)
                        dat_34367c[dat_1721c0 / 4] += lost;
                }
                dat_34368c[i] = alive.n[i];
            }
            sub_126f6c(dat_1721c0);
        }
        dat_1721c0 = dat_33706a.field_1876;
        dat_1721cc = 0;
        dat_1721c4 = dat_33706a.field_1b1a;
    }
    if (dat_33706a.field_18d6 == 0) {
        dat_1721c0 = -2;
        dat_1721cc = 0;
    }
    return dat_1721c0;
}

/* 0x127483: orders the sides: those with a worm left by their worms' energy
 * (2000 added for each), the rest by what others lost in their turns; with
 * dat_1719c8 set, only whether a worm is left counts. dat_172123 takes the
 * number that share the first place. While 4 less that is more than 0 and not
 * ruled out by dat_1719c8, returns their bits; else 0. */
int sub_127483(void)
{
    int order[4];
    int i, team, swapped, top, winners, t;

    i = 0;
    while (i < 4) {
        if (dat_171d3c[i] >= 0) {
            if (dat_1719c8 != 0)
                order[i] = i;
            else
                order[i] = ((dat_34367c[i] << 4) | i) & 0xff;
        } else {
            order[i] = -1;
        }
        i++;
    }
    for (i = 0; i < 16; i++) {
        if (dat_33706a.field_04d8[i].field_18 != 0
            && dat_33706a.field_04d8[i].field_7c == 0) {
            team = i / 4;
            if (dat_1719c8 != 0)
                order[team] = team + 0x10000;
            else
                order[team] += (dat_33706a.field_04d8[i].field_64 + 2000) << 8;
        }
    }
    swapped = 1;
    while (swapped != 0) {
        swapped = 0;
        for (i = 0; i < 3; i++) {
            if (order[i] < order[i + 1]) {
                t = order[i];
                order[i] = order[i + 1];
                order[i + 1] = t;
                swapped = 1;
            }
        }
    }
    top = order[0] & ~0xf;
    dat_172123 = 0;
    winners = 0;
    if (top != 0) {
        for (i = 0; i < 4; i++) {
            if ((order[i] & ~0xf) == top) {
                winners |= 1 << (order[i] & 0xf);
                dat_172123++;
            }
        }
    }
    dat_172127 = dat_16dcd3 - dat_172123;
    if (dat_1719c8 != 0 && dat_172123 > 1)
        dat_172127 = 0;
    if (dat_172127 > 0)
        return winners;
    dat_172127 = 0;
    return 0;
}

/* 0x1275e1: how many of a team's four worms have field_18 clear. No caller was
 * found. */
int sub_1275e1(int team)
{
    int i, n;

    n = 0;
    for (i = team * 4; i < team * 4 + 4; i++) {
        if (dat_33706a.field_04d8[i].field_18 == 0)
            n++;
    }
    return n;
}

/* 0x127616: adds a round to what is counted for the teams that played it, with
 * the sides of the bits of `winners` first: nothing for a demonstration, or
 * with dat_1719a8 set. */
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
 * Seconds are drawn for the first half of each second only. */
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
 * with dat_17206b at -1 or in a demonstration the main menu. Returns 0. */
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

/* 0x127ce5: unless dat_16dd3f is set, moves the front end's pointer by what
 * the mouse has moved, within 0 to 317 and 0 to 167, and notes whether the
 * mouse moved or a button is held. */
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


/* The picture the front end's pointer is drawn from. */
extern uint8_t dat_22c800[];
/* Nine lines of the credits, 40 characters and a terminator each. */
extern char dat_163f60[9][41];

/* Copies `rows` lines of 320 pixels (inferred from its callers). */
extern void sub_148ab2(const uint8_t *src, uint8_t *dst, int rows);

uint32_t sub_127ddc(const char *text);

/* 0x127dac: draws the front end's pointer, 16x14 pixels, where it is. */
void sub_127dac(void)
{
    sub_118117(dat_22c800, dat_25b2f0, dat_171cc4, dat_171cc8, 16, 14, 320, 320);
}

/* 0x127ddc: a checksum of a string: each character is exclusive-ored in and the
 * sum turned right by a bit. */
uint32_t sub_127ddc(const char *text)
{
    uint32_t sum;

    sum = 0;
    for (; *text != 0; text++) {
        sum ^= (uint8_t)*text;
        sum = (sum >> 1) | ((sum & 1) << 31);
    }
    return sum;
}

/* 0x127dff: exits with status 1 if the nine lines of the credits are not the
 * ones their checksums were made from. */
void sub_127dff(void)
{
    if (sub_127ddc(dat_163f60[0]) + sub_127ddc(dat_163f60[1])
            + sub_127ddc(dat_163f60[2]) + sub_127ddc(dat_163f60[3])
            + sub_127ddc(dat_163f60[4]) + sub_127ddc(dat_163f60[5])
            + sub_127ddc(dat_163f60[6]) + sub_127ddc(dat_163f60[7])
            + sub_127ddc(dat_163f60[8])
        != 0x685d4392) {
        sub_116a7f(3);
        sub_1164ee();
        sub_11630c();
        sub_13b093();
        exit(1);
    }
}

/* 0x127e98: clears field_18de and puts the front end's pointer at
 * (160, 100). */
void sub_127e98(void)
{
    dat_33706a.field_18de = 0;
    dat_171cc4 = 160;
    dat_171cc8 = 100;
}

/* 0x127ebd: one tick of the front end: its screen slides in by 5 lines a tick
 * while dat_171cf8 is set, and then is ticked; or slides out, and then the next
 * is opened. */
void sub_127ebd(void)
{
    sub_127a63();
    dat_171cfc = dat_33706a.field_1b1a;
    if (dat_171cf8 != 0) {
        if (dat_171cf4 < 0) {
            dat_171cf4 += 5;
            if (dat_171cf4 > 0)
                dat_171cf4 = 0;
        }
        if (dat_171cf4 == 0) {
            sub_127ce5();
            sub_126a11();
        }
    } else if (dat_171cf4 < 168) {
        sub_120b92(dat_171d15);
        dat_171cf4 += 5;
        if (dat_171cf4 > 168) {
            dat_3354c8 = 0;
            dat_171cf4 = 168;
        }
    } else {
        sub_126bac();
    }
}

/* 0x127f59: while dat_16dcc3 is set, copies what of the front end's screen has
 * slid into the view, and draws the pointer once it is all there. */
void sub_127f59(void)
{
    int rows;

    if (dat_16dcc3 == 0)
        return;
    if (dat_171cf8 != 0) {
        if (dat_171cf4 < 0)
            rows = dat_171cf4 + 168;
        else
            rows = 168;
        if (rows > 0)
            sub_148ab2(dat_34a3bc + (168 - rows) * 320, dat_25b2f0, rows);
        if (dat_171cf4 == 0 && dat_16dd3f == 0)
            sub_127dac();
    } else if (dat_171cf4 < 168) {
        rows = 168 - dat_171cf4;
        if (rows > 0)
            sub_148ab2(dat_34a3bc, dat_25b2f0 + dat_171cf4 * 320, rows);
    }
}
