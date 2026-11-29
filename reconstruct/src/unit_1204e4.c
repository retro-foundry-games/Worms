/* WRMS.EXE (Worms, Team17, 1995), code object, 0x1204e4-0x121fb1: the
 * palette's fades, text in the 10-pixel font, the table of lines on the view,
 * and the screens with the table of teams and with one team's names. */
/* 0x1205b1 ends in a jump forward to 0x12118d, 0x120718 jumps back into
 * 0x120579, and later functions jump among the epilogues here, so this is one
 * translation unit, which runs on past this file (docs/units.md). Compiled
 * with -ox, without -oa (docs/bytematching.md). */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>
#include <string.h>

#include "worms.h"

extern int32_t dat_171ce8, dat_171cec;

/* The font, in 320-wide lines: per sheet two rows of 32 glyphs of 10x10
 * pixels. The number of sheets is not known. */
extern uint8_t dat_34437c[];
/* The characters of glyphs 0x2e onwards; no terminator. */
extern char dat_171d00[17];
/* The palette that the 32-step fades work from. */
extern uint8_t dat_343f7c[0x400];

/* Copies `rows` lines of 10 pixels between 320-wide pictures, leaving the
 * destination where the source is 0. It does nothing if `skip` is not 0 (the
 * name is inferred). */
extern void sub_14a1db(const uint8_t *src, uint8_t *dst, int rows, int skip);

/* Per entry of dat_343cfc: while it is not 0, 0x120c75 and 0x120d09 draw the
 * line from the font's second sheet. */
extern int32_t dat_343c7c[32];

/* The entry that 0x120cdd has highlighted. */
extern int32_t dat_171d15;

extern int32_t dat_1745f2;

/* How many teams the screen lets be chosen. */
extern int32_t dat_1719c4;
/* The first team chosen. */
extern int32_t dat_171dc0;

/* Lines of the screen. 0x121ca1 writes a number at the 8th character of the
 * first and a name from the 17th of the second. */
extern char dat_171d31[], dat_171dd8[], dat_171df1[];
/* Four lines of text, one per value of dat_171728. */
extern char *dat_171d6c[4];
/* Whether the line at the bottom of the view is shown. */
extern int32_t dat_35909c;
extern int32_t dat_171d29;

/* Lines of text the screens show. */
extern char dat_160b55[], dat_161514[], dat_161526[], dat_16153b[],
    dat_161545[], dat_161550[], dat_16155c[], dat_161569[], dat_161571[],
    dat_16157f[], dat_16158e[], dat_1615a1[], dat_1615ae[], dat_1615c2[],
    dat_1615da[], dat_1615f3[], dat_161616[], dat_16162e[], dat_161633[],
    dat_161638[], dat_16164c[], dat_161651[], dat_161656[], dat_16165c[];

extern void sub_13fd91(void);
extern void sub_1263bd(void);

void sub_1204e4(int target);
void sub_12074d(void);
void sub_1207aa(void);
int sub_1207ed(char c);
void sub_120b92(int n);
void sub_120bd1(int n);
void sub_120c75(int n, int add);
void sub_121013(char *dst, int value, int width);
void sub_121069(void);
void sub_121194(void);
void sub_12128d(void);
int sub_121904(const char *a, const char *b, int n);
int sub_121926(const char *text, int n);
void sub_121c51(const char *src, char *dst);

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

/* 0x1205b1: one step of a fade, by the time since the last one: moves the level
 * towards its target and computes dat_3575bc from the first dat_171cdc colours
 * of dat_3350b0, either scaled by the level out of 255 or moved that far
 * towards the palette at dat_171cd0. At the target, a fade to a palette makes
 * what is shown the one at dat_3350b0. Only the end differs: the original's
 * jumps go to the epilogue at 0x12118d, in 0x121069. */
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
 * words, from the picture at 0x1dcf50. The original copies a word through the
 * registers the other way round, advancing the source before the store, and
 * ends in a jump to 0x12118d, an epilogue. */
void sub_120bd1(int n)
{
    uint8_t *src, *dst;
    int row, x, skew, width;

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

/* 0x120f49: draws a screen with two choices. The original ends in a jump to
 * 0x1223b8, which stores the time and returns, and 0x60 and 0xb0 come to it in
 * other registers than ours would need there. */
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
 * characters at dst, right aligned and filled with spaces. The original
 * indexes dst through EAX, holds the value in ECX and ends in a jump to the
 * epilogue in 0x120aa3. */
void sub_121013(char *dst, int value, int width)
{
    if (value < 0)
        value = -value;
    width--;
    if (value == 0)
        dst[width--] = '0';
    while (value != 0 && width >= 0) {
        dst[width--] = value % 10 + '0';
        value /= 10;
    }
    while (width >= 0)
        dst[width--] = ' ';
}

/* 0x121069: fills in the table's 16 lines: the name's first 8 characters,
 * four of the counts, and the difference of the last two, with its sign just
 * before the first digit. The original subtracts before it loads the line's
 * address, and adds 0xaa through EBX. It has the epilogue at 0x12118d that
 * others jump to; ours jumps elsewhere. */
void sub_121069(void)
{
    int i, j, difference, sign;

    for (i = 0; i < 16; i++) {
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
    }
}

/* 0x121194: sorts the teams: those whose field_00 is not 0 first, by field_14
 * from the highest and then field_00 from the lowest; and a team moves down
 * past one with a higher named[0] (0x1709e0). At most 255 passes are made.
 * Only the end differs: the original jumps back to the epilogue in
 * 0x121069. */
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
                swap = dat_343c3c[i + 1];
                again = 1;
                dat_343c3c[i + 1] = dat_343c3c[i];
                dat_343c3c[i] = swap;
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
 * presses. Only the end differs: the original's jumps go to the epilogue at
 * 0x12118d, in 0x121069. */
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
 * side without a team gets blank names. The original keeps the side's number
 * and four values derived from it on the stack, in a frame 4 bytes larger than
 * ours, and blanks a name by one index that ours does not use for the end of
 * that loop. It ends in a jump to the epilogue in 0x121069. */
void sub_12174c(void)
{
    int side, team, i, worm;

    for (side = 0; side < 4; side++) {
        team = dat_171d3c[side];
        if (team >= 0) {
            if (dat_17278c != 0)
                dat_171d4c[side] = 0;
            else
                dat_171d4c[side] = dat_171728[team];
            dat_171d5c[side] = dat_171778[team];
            for (i = 0; i < 16; i++) {
                if (i < 8)
                    dat_16e03b[side][i] = dat_1709e0[team].name[0][i];
                else
                    dat_16e03b[side][i] = ' ';
                for (worm = 0; worm < 4; worm++)
                    dat_16df3a[side * 4 + worm][i] =
                        dat_1709e0[team].name[worm + 1][i];
            }
            for (i = 7; i > 0 && dat_16e03b[side][i] == ' '; i--)
                ;
            dat_16e07c[side] = (i + 1) * 5;
        } else {
            dat_171d4c[side] = 3;
            for (i = 0; i < 16; i++) {
                for (worm = 0; worm < 4; worm++)
                    dat_16df3a[side * 4 + worm][i] = ' ';
                dat_16e03b[side][i] = ' ';
            }
            dat_16e07c[side] = 5;
        }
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
 * their 14th character. Only the end differs: the original jumps to the
 * epilogue in 0x120bd1, and ours to another place in it. */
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

/* 0x121c51: right aligns the part before the first space of 8 characters. The
 * original tests its first two loops at the top, where ours tests at the
 * bottom, keeps src and dst in each other's registers, and ends in a jump to
 * the epilogue in 0x120aa3. */
void sub_121c51(const char *src, char *dst)
{
    int length, pad, i;

    for (length = 0; length < 8; length++) {
        if (src[length] == ' ')
            break;
    }
    pad = 8 - length;
    for (i = 0; i < pad; i++)
        dst[i] = ' ';
    for (; i < 8; i++)
        dst[i] = src[i - pad];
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
    sub_121c51(dat_171a50[dat_171d21] + 4, dat_171dd8 + 16);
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
 * it, and sets its dat_171728 to 3 and its dat_171778 to 100. The original
 * computes each name's offset from i, which it counts, and zeroes from EDX;
 * ours steps the offset to an end value and uses other registers. It ends in a
 * jump to the epilogue in 0x121069. */
void sub_121df5(void)
{
    int i, j;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 16; j++)
            dat_1709e0[dat_171d21].name[i][j] = ' ';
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

/* 0x121ead: opens the screen of team dat_171d21. Only the end differs: the
 * original jumps to 0x1223b8, which stores the time and returns. */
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

/* 0x121f16: draws another screen with two choices. Only the end differs: the
 * original jumps to 0x1223b8, which stores the time and returns. */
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
