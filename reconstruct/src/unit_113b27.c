/* WRMS.EXE (Worms, Team17, 1995), code object, 0x113b27-0x114080. In the same
 * translation unit as unit_11041d.c (docs/units.md). */
#include <stdint.h>

#include "worms.h"

extern char dat_1640fa[], dat_164101[], dat_164117[], dat_164123[];
extern int32_t dat_16dd63, dat_16dda7;
extern int32_t dat_16f388, dat_16f38c, dat_16f394, dat_16f398, dat_16f3ac;
extern int32_t dat_17206b;
extern uint8_t dat_205820[];
extern uint8_t dat_25c1f8[];
extern uint8_t dat_342bf1, dat_342c0a, dat_342c10;

extern void sub_11862a(void);
extern void sub_11a326(const char *text);
extern void sub_13c3ad(void);
extern void sub_13c3d9(void);
extern void sub_13c425(int arg);
extern int sub_13c459(void);

/* 0x113b27: moves two values a step towards their targets. */
void sub_113b27(void)
{
    if (dat_33706a.field_188a != dat_33706a.field_18b6) {
        if (dat_33706a.field_18b6 > dat_33706a.field_188a) {
            dat_33706a.field_18b6 -= 2;
            if (dat_33706a.field_18b6 < dat_33706a.field_188a)
                dat_33706a.field_18b6 = dat_33706a.field_188a;
        } else {
            dat_33706a.field_18b6 += 2;
            if (dat_33706a.field_18b6 > dat_33706a.field_188a)
                dat_33706a.field_18b6 = dat_33706a.field_188a;
        }
    }
    if (dat_33706a.field_18aa != dat_33706a.field_18ae) {
        if (dat_33706a.field_18ae > dat_33706a.field_18aa)
            dat_33706a.field_18ae--;
        else
            dat_33706a.field_18ae++;
    }
}

/* 0x113b8e: the body agrees; its exits use the shared 0x111478 epilogue,
 * which is unavailable in this standalone unit. */
void sub_113b8e(void)
{
    if (dat_342c10 != 0)
        return;
    if (dat_16dcc3 == 0 && dat_16dccb == 0 && dat_16f390 == 0) {
        if (dat_342c0a != 0 && dat_33706a.field_1b1e == 0x10000 && dat_33706a.field_1858 == 0)
            dat_33706a.field_1858 = 1;
        if (dat_342c0a != 0 && dat_33706a.field_1b1e == 0x20000 && dat_33706a.field_1858 == 0)
            dat_33706a.field_1858 = 2;
    }
    if (dat_33706a.field_1858 == 0)
        return;
    if (dat_33706a.field_1858 == 1) {
        dat_33706a.field_1b1e += 0x600;
        if (dat_33706a.field_1b1e >= 0x20000) {
            dat_33706a.field_1858 = 0;
            dat_33706a.field_1b1e = 0x20000;
        }
    } else {
        dat_33706a.field_1b1e -= 0x600;
        if (dat_33706a.field_1b1e <= 0x10000) {
            dat_33706a.field_1858 = 0;
            dat_33706a.field_1b1e = 0x10000;
        }
    }
    if (dat_342c0a == 0)
        sub_11862a();
    dat_33706a.field_187e = 0;
}

/* 0x113c99: a blinking 48x8 sign. */
void sub_113c99(void)
{
    uint8_t *p;

    dat_16f388++;
    dat_16f388 &= 63;
    if (dat_17206b >= 0 && dat_16dcc3 == 0) {
        if (dat_16f388 < 32) {
            p = dat_201db0[0];
            sub_118117(p + 48 * 320 + 272, dat_25b2f0, 136, 100, 48, 8, 320, 320);
        } else {
            p = dat_201db0[0];
            sub_118117(p + 56 * 320 + 272, dat_25b2f0, 136, 100, 48, 8, 320, 320);
        }
    }
}

/* 0x113d25: counts up to limit. The code map does not list it. */
int sub_113d25(int limit)
{
    int n;

    for (n = 0; n < limit; n++)
        ;
    return n;
}

/* 0x113d33: one step of the volume fade. */
void sub_113d33(void)
{
    if (dat_16f38c != 0)
        dat_16f38c--;
    if (dat_16f38c != 0) {
        if (dat_1719cc * 255 / 10 > dat_16f38c)
            sub_13c425(dat_1719cc * 255 / 10 - dat_16f38c);
    }
}

/* 0x113d7b */
void sub_113d7b(void)
{
    dat_16f38c = 0;
    sub_110010(0, dat_1719cc * 255 / 10);
}

/* 0x113daa: times the weapon message and handles the pause key. A postincrement
 * fill makes everything but the exits agree, but stays out under the matching
 * rules; the original exits jump to the shared 0x111478 epilogue. */
void sub_113daa(void)
{
    int i;

    sub_13d102();
    sub_113d33();
    sub_13d13e();
    if (dat_16dda7 != 0) {
        dat_16dda7--;
        if (dat_16dda7 == 0) {
            sub_11a326(dat_33706a.field_1982);
            dat_16dd63 = -1;
            if (dat_17278c == 0)
                dat_3354fc = -1;
        }
    }
    if (dat_33706a.field_18d6 == 0 || dat_33706a.field_18a2 != 0 || dat_16dcc3 != 0
        || dat_17278c != 0)
        return;
    if (dat_16f394 != 0)
        dat_16f394--;
    if (dat_16f390 != 0)
        dat_3354fc = 50;
    if (dat_342bf1 != 0 && dat_16f394 == 0) {
        dat_16f390 ^= 1;
        dat_16f394 = 12;
        if (dat_16f390 == 0) {
            sub_13d102();
            sub_13c3d9();
            sub_113d7b();
            sub_13d13e();
            dat_33706a.field_04d8[dat_33706a.field_1876].field_84 = 1;
            sub_11a326(dat_164123);
            dat_16dda7 = 50;
        } else {
            dat_16dda7 = 0;
            sub_110fe9();
            for (i = 0; i < 16; i++)
                dat_164101[i] = ' ';
            for (i = 0; i < dat_33706a.field_04d8[dat_33706a.field_1876].field_54; i++)
                dat_164101[i] = dat_16df3a[dat_33706a.field_1876][i];
            for (i = 0; i < 10; i++)
                dat_164117[i] = dat_16433c[i];
            sub_11a326(dat_1640fa);
            sub_13d102();
            sub_110010(sub_13c459(), 0);
            sub_13c3ad();
            sub_13d13e();
        }
    }
}

/* 0x113f55 */
void sub_113f55(void)
{
    if (dat_16f398 != 0 && dat_16dcc3 == 0) {
        dat_16f398 = (dat_16f398 & 7) + 1;
        if (dat_16f398 > 3)
            sub_147572(dat_205820, dat_25c1f8, 16, 18);
    }
}

/* 0x113f98: tries up to 128 landscape codes while dat_16f3a4 stays set. */
void sub_113f98(void)
{
    int i;

    dat_16f3a4 = 1;
    dat_16f3ac = 0;
    while (dat_16f3a4 != 0 && dat_16f3ac < 128) {
        if (dat_16f3ac < 64) {
            sub_113137();
        } else {
            dat_164313[0] = (dat_164313[0] - 45) % 10 + '0';
            dat_164313[1] = (dat_164313[1] - 41) % 10 + '0';
            dat_164313[2] = (dat_164313[2] - 45) % 10 + '0';
        }
        dat_16dd2f = sub_128055(dat_164313);
        for (i = 0; i < 14; i++)
            dat_16433c[i] = dat_164313[i];
        sub_112e3c(dat_16dd2f);
        dat_16f3ac++;
    }
    if (dat_16dd37 != 0) {
        dat_16f3a8 = 0;
        dat_16dd37 = 0;
    }
}
