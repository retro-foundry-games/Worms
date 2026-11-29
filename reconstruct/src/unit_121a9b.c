/* wcc-flags: -zq -ox -s -5r */
/* WRMS.EXE (Worms, Team17, 1995), code object, 0x121a9b-0x121fb1: the screen
 * with one team's names and counts. 0x121a9b and 0x121df5 end in jumps to the
 * epilogue in 0x121069, 0x121c51 in one to that in 0x120aa3, and 0x121ead and
 * 0x121f16 jump forward to 0x1223b8, so this continues the translation unit
 * of unit_1204e4.c. Compiled with -ox: 0x121ca1 matches only without -oa
 * (docs/bytematching.md). */
#include <stdint.h>

#include "worms.h"

/* As in unit_120d73.c, which declares it too: it belongs in worms.h. */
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

/* Lines of 14 characters; a team's has 8 characters to show from its 5th. */
extern char dat_171a50[][14];
/* Lines of the screen. 0x121ca1 writes a number at the 8th character of the
 * first and a name from the 17th of the second. */
extern char dat_171d31[], dat_171dd8[], dat_171df1[];
/* Four lines of text, one per value of dat_171728. */
extern char *dat_171d6c[4];
/* Whether the line at the bottom of the view is shown. */
extern int32_t dat_35909c;
extern int32_t dat_171d29;
extern int32_t dat_16f704;
extern char dat_1615bb[], dat_1615bf[], dat_161611[], dat_161638[],
    dat_16164c[], dat_161651[], dat_161656[], dat_16165c[];

extern void sub_1263bd(void);

int sub_121926(const char *text, int n);
void sub_121013(char *dst, int value, int width);
void sub_121069(void);
void sub_121c51(const char *src, char *dst);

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
