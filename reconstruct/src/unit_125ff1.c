/* WRMS.EXE (Worms, Team17, 1995), code object, 0x125ff1-0x1263bd: the screen of
 * the custom levels' artists, and typing into a line of the screen of a team's
 * names. It continues the translation unit of unit_120417.c (docs/units.md). */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>

#include "worms.h"

/* The line being typed into: where its name starts and how long the name may
 * be. dat_171d2d: where the cursor is. */
extern char *dat_359098;
extern int32_t dat_359094;
extern int32_t dat_171d2d;
/* Ticks for which no key is taken, and whether the line is to be drawn again
 * with its cursor (both inferred). */
extern int32_t dat_1721b0, dat_1721b4;

void sub_12605b(int line);
void sub_126189(void);
void sub_1261f9(void);

/* 0x125ff1: opens the screen of the custom levels' artists. Only the end
 * differs: the original jumps to 0x12239b, in 0x122366, where this file has an
 * epilogue of its own. */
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
 * for both counts it steps down; ours is 3 bytes shorter. The original ends in
 * a jump to the epilogue at 0x12118d, in 0x121069, ours in its own. */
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
