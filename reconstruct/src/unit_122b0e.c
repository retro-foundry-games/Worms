/* WRMS.EXE (Worms, Team17, 1995), code object, 0x122b0e-0x122f5b: the screen
 * with three switches opened and with a button held, the screen that lists the
 * custom files, and the one for loading and saving. It continues the
 * translation unit of unit_1204e4.c: its functions jump among that unit's
 * epilogues. */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>
#include <stdio.h>

#include "worms.h"

/* The first of the three switches of 0x122a31; the others are dat_335510 and
 * dat_171bac. */
extern int32_t dat_1719dc;
/* On the list of custom files, the name of the kind that is listed, and 1 for
 * the first kind or 0 for the second. The lines of the screen for loading and
 * saving. */
extern char dat_171f3c[11];
extern int32_t dat_171f47;
extern char *dat_171f4b[5];
extern char dat_161633[], dat_161687[], dat_1616ac[], dat_1616c1[],
    dat_1616c4[], dat_1616da[], dat_1616e5[], dat_1616f0[], dat_161703[];

extern int sub_14a29d(char *buf, const char *format, ...);

extern void sub_122a31(int line);
extern void sub_122aa6(void);

void sub_122c34(void);
void sub_122ebd(void);

/* 0x122b0e: opens the screen with the three switches. Only the end differs:
 * the original jumps into 0x122366. */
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

/* 0x122cf0: opens the list of custom files with the first kind. Only the end
 * differs: the original jumps to 0x1223b8, in 0x122366. */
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
 * the screen. Only the ends differ: the original's jumps go to the epilogue at
 * 0x12118d, in 0x121069. */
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

/* 0x122ebd: draws the screen for loading and saving: 5 lines. Only the end
 * differs: the original jumps to the last call of 0x1220a0. */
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

/* 0x122f06: opens the screen for loading and saving. Only the end differs: the
 * original jumps into 0x122366. */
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
