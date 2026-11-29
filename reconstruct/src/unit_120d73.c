/* WRMS.EXE (Worms, Team17, 1995), code object, 0x120d73-0x12145d: screens of
 * text drawn on the view, among them a table of 16 teams. 0x121013 and
 * 0x1213e0 jump back to epilogues of 0x120aa3 and 0x120d73, 0x120f49 and
 * 0x12128d forward into later functions, so this continues the translation
 * unit of unit_1204e4.c. */
#include <stdint.h>

#include "worms.h"

/* Counts kept for the 16 teams, which 0x121069 prints and 0x121194 sorts by. */
typedef struct {
    int32_t field_00;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    int32_t field_10;
    int32_t field_14;
} rec1717c8_t;
typedef char rec1717c8_size[sizeof(rec1717c8_t) == 0x18 ? 1 : -1];
extern rec1717c8_t dat_1717c8[16];
/* The table's line for each team. */
extern char *dat_171d7c[16];
/* The teams in the order the table shows them. */
extern int32_t dat_343c3c[16];
/* 0x3590a8 is the page of 8 teams shown and 0x3590a4 has a bit per team;
 * 0x3590a0 is compared with 1 or 2 (meanings inferred). */
extern int32_t dat_3590a0, dat_3590a4, dat_3590a8;
extern int32_t dat_1719a8;
extern int32_t dat_171cbc, dat_1745f2;

/* Lines of text the screens show. */
extern char dat_160b55[], dat_161514[], dat_161526[], dat_16153b[],
    dat_161545[], dat_161550[], dat_16155c[], dat_161569[], dat_161571[],
    dat_16157f[], dat_16158e[], dat_1615a1[], dat_1615ae[], dat_1615bb[],
    dat_1615bf[], dat_1615c2[], dat_1615da[], dat_1615f3[], dat_161611[],
    dat_161616[], dat_16161c[], dat_161625[], dat_16162e[], dat_161633[];

extern void sub_13fd91(void);

void sub_121013(char *dst, int value, int width);
void sub_121069(void);
void sub_121194(void);
void sub_12128d(void);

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
            dat_171d7c[i][j] = dat_1709e0[i].field_00[j];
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
 * past one with a higher field_82 (0x1709e0). At most 255 passes are made.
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
                || dat_1709e0[dat_343c3c[i]].field_82
                       < dat_1709e0[dat_343c3c[i + 1]].field_82) {
                swap = dat_343c3c[i + 1];
                again = 1;
                dat_343c3c[i + 1] = dat_343c3c[i];
                dat_343c3c[i] = swap;
            }
        }
    }
}

/* 0x12128d: draws the page of the table. A team whose field_82 is 0 is shown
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
        if (dat_1709e0[team].field_82 == 0)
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
