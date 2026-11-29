/* WRMS.EXE (Worms, Team17, 1995), code object, 0x120718-0x120a30: fades that
 * are waited for, and text in the 10-pixel font. 0x120718 jumps back into
 * 0x120579, so it continues the translation unit of unit_1204e4.c. */
#include <stdint.h>
#include <string.h>

#include "worms.h"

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

void sub_12074d(void);
void sub_1207aa(void);
int sub_1207ed(char c);

/* 0x120718: fades towards `target` and returns when the level is there, taking
 * one off the time of the last step each round, so that the fade moves however
 * fast the loop is. Only the end differs: the original jumps back to the
 * `pop edx; ret` of 0x120579. */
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

/* 0x120842: draws a string into a 320-wide buffer, 10 pixels a character. A
 * '_' is a '-' drawn 4 lines lower. */
void sub_120842(uint8_t *dst, char *text)
{
    int sheet;
    int glyph, drop;

    sheet = dat_171d11 * (20 * 320);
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
                               + glyph % 32 * 10 + sheet,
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
