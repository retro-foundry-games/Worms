/* WRMS.EXE (Worms, Team17, 1995), code object, 0x124426-0x1247b3: typing a
 * mission's password and the rankings of the challenge mode. It continues the
 * translation unit of unit_1204e4.c: its functions jump among that unit's
 * epilogues. */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>
#include <string.h>

#include "worms.h"

/* The line "PASSWORD:" with what is typed from its 10th character, up to 8. */
extern char dat_34399c[];
/* Whether a password is being typed, and how many characters it has. */
extern int32_t dat_17200f, dat_172013;
extern char dat_1617e2[], dat_1617f1[];

/* The ten records of the rankings: a name, of which 8 characters are shown,
 * a number and a count of 25, shown as a percentage. */
typedef struct {
    char name[16];
    int32_t field_10;
    int32_t field_14;
} rec171bb0_t;
STATIC_ASSERT(rec171bb0_t_size, sizeof(rec171bb0_t) == 0x18);
extern rec171bb0_t dat_171bb0[10];
/* Their lines. */
extern char *dat_172017[10];

extern int sub_14a29d(char *buf, const char *format, ...);
extern void sub_140223(void);

void sub_124426(void);
int sub_124456(void);
void sub_124499(void);
void sub_12460d(void);
void sub_1246b4(void);

/* 0x124426: starts typing a password. */
void sub_124426(void)
{
    sub_14a29d(dat_34399c, dat_1617e2);
    dat_17200f = 1;
    dat_16dd3f = 1;
    dat_172013 = 0;
}

/* 0x124456: looks the typed password up and chooses its mission. Returns 0 if
 * there is one. Only the end differs: the original jumps to the epilogue at
 * 0x1238de, in 0x123755. */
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
 * its screen is left for screen 43. Only the ends differ: the original jumps
 * to 0x12118e, in 0x121069. */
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

/* 0x12460d: writes the rankings' lines. Only the end differs: the original
 * jumps to 0x12118a, in 0x121069. */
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

/* 0x124711: opens the rankings. Only the end differs: the original jumps to
 * 0x12239b, in 0x122366. */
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
