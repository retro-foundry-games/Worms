/* WRMS.EXE (Worms, Team17, 1995), code object, 0x110477-0x110ea5. */
/* wcc-flags: -zq -oax -s -5r */
#include <stdint.h>

#include "worms.h"

extern int32_t dat_16dd3b;
extern int32_t dat_16dd6f;
extern int32_t dat_16dd7f;
extern int32_t dat_16dd83;
extern int32_t dat_16dd87;
extern int32_t dat_16dd8b;
extern int32_t dat_1719cc;
extern uint8_t dat_174f90[];
extern uint8_t dat_1ea290[];
extern uint8_t dat_243fb0[];
extern uint8_t dat_30c8b0[];
extern uint8_t dat_320cb0[];
extern uint8_t dat_3350b0[];
extern int32_t dat_3354cc, dat_3354d8, dat_3354dc, dat_3354e0, dat_3354e8;
extern int32_t dat_3354f0, dat_3354f4, dat_335500, dat_335504, dat_335508;
extern int32_t dat_335514;

/* File names, in the data object. */
extern char dat_160046[], dat_160057[], dat_160068[], dat_16007a[], dat_16008c[];
extern char dat_16009c[];
extern char dat_1600ac[], dat_1600bc[], dat_1600cc[], dat_1600dc[], dat_1600ec[];
extern char dat_1600fc[];
extern char dat_160107[], dat_160116[], dat_160125[], dat_16013a[], dat_16014d[];
extern char dat_16015f[];
extern char dat_16016f[], dat_160181[], dat_160191[], dat_1601a3[], dat_1601b3[];
extern char dat_1601c7[];
extern char dat_1601d9[], dat_1601ec[], dat_1601fd[], dat_160210[], dat_160221[];
extern char dat_160232[];
extern char dat_160241[], dat_160253[], dat_160263[], dat_160277[], dat_160289[];
extern char dat_16029b[];
extern char dat_1602ab[], dat_1602bd[], dat_1602cd[], dat_1602df[], dat_1602ef[];
extern char dat_160301[];

extern void sub_110010(int from, int to);
extern void sub_110096(int track, int level);
extern void sub_110456(void);
extern void sub_11666b(const char *name, void *dst);
extern void sub_13c3ad(void);
extern void sub_13c3d9(void);
extern int sub_13c459(void);
extern void sub_13d102(void);
extern void sub_13d13e(void);

/* 0x110477: store order and values agree, but the constant registers differ;
 * the original also shares an epilogue with the later function at 0x11138d. */
void sub_110477(void)
{
    sub_110456();
    dat_33706a.field_1b46 = 0;
    dat_33706a.field_1b4a = 0;
    dat_33706a.field_1858 = 0;
    dat_33706a.field_185c = 0;
    dat_16dd6f = 0;
    dat_33706a.field_1860 = 0;
    dat_335510 = 0;
    dat_335514 = 0;
    dat_33706a.field_1b2a = 0;
    dat_33706a.field_1b32 = 0;
    dat_33706a.field_1b2e = 0;
    dat_33706a.field_1b36 = 0;
    dat_3354f4 = 0x200;
    dat_3354f0 = 0x200;
    dat_3354e0 = 0;
    dat_3354dc = 0;
    dat_335504 = 0x200;
    dat_335508 = 0x200;
    dat_3354e8 = 0;
    dat_335500 = 0;
    dat_3354d8 = 0;
    dat_3354d0 = 0;
    dat_3354cc = 0;
    dat_33706a.field_1866 = 0;
    dat_33706a.field_186a = 0;
    dat_33706a.field_1b1a = 0;
    dat_33706a.field_186e = 0;
    dat_33706a.field_1876 = 0;
    dat_33706a.field_187a = 0;
    dat_33706a.field_187e = 150;
    dat_33706a.field_1882 = 0;
    dat_33706a.field_1886 = 0;
    dat_33706a.field_188e = 0;
    dat_33706a.field_1892 = 0;
    dat_33706a.field_1896 = 0;
    dat_33706a.field_189a = 150;
    dat_33706a.field_189e = 500;
    dat_33706a.field_18a2 = 0;
    dat_33706a.field_18a6 = 0;
    dat_33706a.field_18aa = 0;
    dat_33706a.field_18ae = 0;
    dat_33706a.field_18b2 = 0;
    dat_33706a.field_18be = 0;
    dat_33706a.field_18c2 = 0;
    dat_33706a.field_1b3a = 0;
    dat_33706a.field_1b12 = 0;
    dat_33706a.field_18ce = 0;
    dat_33706a.field_18d2 = 0x513;
    dat_33706a.field_18da = 0;
    dat_33706a.field_18e2 = 0;
    dat_33706a.field_18e6 = 0;
    dat_33706a.field_18f6 = 0;
    dat_33706a.field_18fe = 0;
    dat_33706a.field_1902 = 0;
    dat_33706a.field_1b22 = 0;
    dat_33706a.field_190e = 0;
    dat_33706a.field_1912 = 0;
    dat_33706a.field_1864 = 0xffff;
    dat_33706a.field_1872 = 0x1356;
    dat_33706a.field_188a = 16;
    dat_33706a.field_18b6 = 16;
    dat_33706a.field_18ba = 16;
    dat_33706a.field_18c6 = 16;
    dat_33706a.field_18ca = 16;
    dat_33706a.field_18d6 = 1;
    dat_33706a.field_18de = 0;
    dat_33706a.field_18ea = 0;
    dat_33706a.field_18ee = 0;
    dat_33706a.field_18f2 = 0;
    dat_33706a.field_18fa = 0;
    dat_33706a.field_1906 = 0;
    dat_33706a.field_190a = 0;
    dat_33706a.field_1b26 = 0;
    dat_33706a.field_1916 = 0;
    dat_33706a.field_1b1e = 0x10000;
    dat_33706a.field_191e = 0;
    dat_33706a.field_1922 = 0;
    dat_33706a.field_1926 = 0;
    dat_33706a.field_192a = 0;
    dat_33706a.field_192e = 0;
    dat_33706a.field_1932 = 0;
    dat_33706a.field_193a = 0;
    dat_33706a.field_193e = 0;
    dat_33706a.field_1942 = 0;
    dat_33706a.field_191a = 0;
    dat_33706a.field_194a = 64;
    dat_33706a.field_194e = 0;
    dat_33706a.field_1956 = 230;
    dat_33706a.field_195e = 0;
    dat_33706a.field_1946 = 4;
    dat_33706a.field_1936 = 150;
    dat_33706a.field_195a = 16;
    dat_33706a.field_1962 = 0;
    dat_33706a.field_1966 = 0;
    dat_33706a.field_196a = 0;
    dat_33706a.field_196e = 0;
    dat_33706a.field_1972 = 0;
    dat_33706a.field_1976 = 0;
    dat_33706a.field_197a = 0;
    dat_33706a.field_197e = 0;
    dat_33706a.field_1982 = 0;
    dat_33706a.field_1986 = 0;
    dat_33706a.field_198a = 0;
    dat_33706a.field_198e = 0;
    dat_33706a.field_1b16 = 0;
    dat_33706a.field_1992 = 0;
    dat_33706a.field_1996 = 0;
    dat_33706a.field_199a = 0;
    dat_33706a.field_199e = 0;
    dat_33706a.field_19a2 = 0;
    dat_33706a.field_19a6 = 0;
    dat_33706a.field_19aa = 0;
    dat_33706a.field_19ae = 0;
    dat_33706a.field_19b2 = 0;
    dat_33706a.field_19b6 = 0;
    dat_33706a.field_19ba = 0;
    dat_33706a.field_19be = 0;
    dat_33706a.field_19c2 = 0;
    dat_33706a.field_19c6 = 0;
    dat_33706a.field_19ca = 0;
    dat_33706a.field_1b0e = 0;
    dat_33706a.field_19ce = 0;
    dat_33706a.field_19d2 = 0;
    dat_33706a.field_19d6 = 0;
    dat_33706a.field_19da = 0;
    dat_33706a.field_19de = 0;
    dat_33706a.field_19f2 = 0;
    dat_33706a.field_19f6 = 0;
    dat_33706a.field_19fa = 0;
    dat_33706a.field_19fe = 0;
    dat_33706a.field_1a06 = 0;
    dat_33706a.field_1a0a = 0;
    dat_33706a.field_1a0e = 0;
    dat_33706a.field_1a12 = 0;
    dat_33706a.field_1a16 = 0;
    dat_33706a.field_1a1a = 0;
    dat_33706a.field_1a1e = 0;
    dat_33706a.field_1a22 = 0;
    dat_33706a.field_1a26 = 0;
    dat_33706a.field_1a2a = 0;
    dat_33706a.field_1a2e = 0;
    dat_33706a.field_1a32 = 0;
    dat_33706a.field_1a36 = 0;
    dat_33706a.field_1a3a = 0;
    dat_33706a.field_1a3e = 0;
    dat_33706a.field_1a42 = 0;
    dat_33706a.field_1a46 = 0;
    dat_33706a.field_1a4a = 0;
    dat_33706a.field_1952 = 61;
    dat_33706a.field_1a4e = 0;
    dat_33706a.field_1a02 = 1;
    dat_33706a.field_1a52 = 0;
    dat_33706a.field_1a56 = 0;
    dat_33706a.field_1a5a = 0;
    dat_33706a.field_1a5e = 0;
    dat_33706a.field_1a62 = 0;
    dat_33706a.field_1a66 = 0;
    dat_33706a.field_1a6a = 0;
    dat_33706a.field_1a6e = 0;
    dat_33706a.field_1a72 = 0;
    dat_33706a.field_1a76 = 0;
    dat_33706a.field_1a7a = 0;
    dat_33706a.field_1a7e = 0;
    dat_33706a.field_1a82 = 0;
    dat_33706a.field_1a86 = 0;
    dat_33706a.field_1a8a = 0;
    dat_33706a.field_1a8e = 0;
    dat_33706a.field_1a92 = 0;
    dat_33706a.field_1a96 = 0;
    dat_33706a.field_1a9a = 0;
    dat_33706a.field_1a9e = 0;
    dat_33706a.field_1aa2 = 0;
    dat_33706a.field_1aaa = 0;
    dat_33706a.field_1aae = 0;
    dat_33706a.field_1ab2 = 0;
    dat_33706a.field_1ab6 = 0;
    dat_33706a.field_1aba = 0;
    dat_33706a.field_1abe = 0;
    dat_33706a.field_1ac2 = 0;
    dat_33706a.field_1ac6 = 0;
    dat_33706a.field_1aca = 0;
    dat_33706a.field_1ace = 0;
    dat_33706a.field_1ad2 = 0;
    dat_33706a.field_1ad6 = 0;
    dat_33706a.field_1ade = 0;
    dat_33706a.field_1af2[0] = 0;
    dat_33706a.field_1af2[1] = 0;
    dat_33706a.field_1af2[2] = 0;
    dat_33706a.field_1af2[3] = 0;
    dat_33706a.field_1aa6 = -1;
    dat_33706a.field_1ada = 16;
    dat_33706a.field_1b02 = 0;
    dat_33706a.field_1b06 = 0;
    dat_33706a.field_19e2[0] = 3;
    dat_33706a.field_19e2[1] = 3;
    dat_33706a.field_19e2[2] = 3;
    dat_33706a.field_19e2[3] = 3;
    dat_33706a.field_1b0a = 0;
    dat_33706a.field_1b3e = 0;
    dat_33706a.field_1b42 = 0;
}

/* 0x11099e: the arithmetic agrees, but our compiler reuses EDX where the
 * original uses ECX and ESI for the second and third input bytes. */
void sub_11099e(void)
{
    int i;

    for (i = 0; i < 0x2c0; i += 4) {
        dat_3350b0[i] = 0;
        dat_3350b0[i + 1] = dat_3350b0[i + 1] * 192 / 256;
        dat_3350b0[i + 2] = dat_3350b0[i + 2] * 192 / 256;
        dat_3350b0[i + 3] = dat_3350b0[i + 3] * 192 / 256;
    }
}

/* 0x110a38 */
void sub_110a38(int theme)
{
    if (theme != dat_16dd83) {
        switch (theme) {
        case 0:
            sub_11666b(dat_160046, dat_30c8b0);
            sub_11666b(dat_160057, dat_320cb0);
            break;
        case 1:
            sub_11666b(dat_160068, dat_30c8b0);
            sub_11666b(dat_16007a, dat_320cb0);
            break;
        case 2:
            sub_11666b(dat_16008c, dat_30c8b0);
            sub_11666b(dat_16009c, dat_320cb0);
            break;
        case 3:
            sub_11666b(dat_1600ac, dat_30c8b0);
            sub_11666b(dat_1600bc, dat_320cb0);
            break;
        case 4:
            sub_11666b(dat_1600ac, dat_30c8b0);
            sub_11666b(dat_1600cc, dat_320cb0);
            break;
        case 5:
            sub_11666b(dat_1600dc, dat_30c8b0);
            sub_11666b(dat_1600ec, dat_320cb0);
            break;
        }
        dat_16dd83 = theme;
    }
}

/* 0x110b0a */
void sub_110b0a(unsigned int water)
{
    if (water != dat_16dd7f) {
        switch (water) {
        case 0:
            sub_11666b(dat_1600fc, dat_243fb0);
            break;
        case 1:
            sub_11666b(dat_160107, dat_243fb0);
            break;
        case 2:
            sub_11666b(dat_160116, dat_243fb0);
            break;
        }
        dat_16dd7f = water;
    }
}

/* 0x110b94 */
void sub_110b94(void)
{
    int level;
    int i;

    sub_13d102();
    level = sub_13c459();
    sub_110010(level, 0);
    sub_13c3ad();
    sub_13d13e();
    dat_3354cc = dat_3354d0;
    switch (dat_3354cc) {
    case 0:
        sub_11666b(dat_160125, dat_3350b0);
        sub_11666b(dat_16013a, dat_1ea290);
        sub_110a38(0);
        sub_110b0a(0);
        break;
    case 1:
        sub_11666b(dat_16014d, dat_3350b0);
        sub_11666b(dat_16015f, dat_1ea290);
        sub_110a38(0);
        sub_110b0a(0);
        break;
    case 2:
        sub_11666b(dat_16016f, dat_3350b0);
        sub_11666b(dat_160181, dat_1ea290);
        sub_110a38(1);
        sub_110b0a(1);
        break;
    case 3:
        sub_11666b(dat_160191, dat_3350b0);
        sub_11666b(dat_1601a3, dat_1ea290);
        sub_110a38(2);
        sub_110b0a(2);
        break;
    case 4:
        sub_11666b(dat_1601b3, dat_3350b0);
        sub_11666b(dat_1601c7, dat_1ea290);
        sub_110a38(0);
        sub_110b0a(0);
        break;
    case 5:
        sub_11666b(dat_1601d9, dat_3350b0);
        sub_11666b(dat_1601ec, dat_1ea290);
        sub_110a38(0);
        sub_110b0a(0);
        break;
    case 6:
        sub_11666b(dat_1601fd, dat_3350b0);
        sub_11666b(dat_160210, dat_1ea290);
        sub_110a38(0);
        sub_110b0a(0);
        break;
    case 7:
        sub_11666b(dat_160221, dat_3350b0);
        sub_11666b(dat_160232, dat_1ea290);
        sub_110a38(0);
        sub_110b0a(0);
        break;
    case 8:
        sub_11666b(dat_160241, dat_3350b0);
        sub_11666b(dat_160253, dat_1ea290);
        sub_110a38(0);
        sub_110b0a(0);
        break;
    case 9:
        sub_11666b(dat_160263, dat_3350b0);
        sub_11666b(dat_160277, dat_1ea290);
        sub_110a38(1);
        sub_110b0a(0);
        break;
    case 10:
        sub_11666b(dat_160289, dat_3350b0);
        sub_11666b(dat_16029b, dat_1ea290);
        sub_110a38(5);
        sub_110b0a(0);
        break;
    case 11:
        sub_11666b(dat_1602ab, dat_3350b0);
        sub_11666b(dat_1602bd, dat_1ea290);
        sub_110a38(4);
        sub_110b0a(0);
        break;
    case 12:
        sub_11666b(dat_1602cd, dat_3350b0);
        sub_11666b(dat_1602df, dat_1ea290);
        sub_110a38(0);
        sub_110b0a(0);
        break;
    case 13:
        sub_11666b(dat_1602ef, dat_3350b0);
        sub_11666b(dat_160301, dat_1ea290);
        sub_110a38(3);
        sub_110b0a(0);
        break;
    case -1:
        if (dat_16dd87 != 0x8888)
            sub_110a38(dat_16dd87);
        sub_110b0a(dat_16dd8b);
        break;
    }
    dat_3350b0[0] = 0;
    dat_3350b0[1] = 0;
    dat_3350b0[2] = 0;
    dat_3350b0[3] = 0;
    if (dat_16dccb) {
        for (i = 0; i < 0x400; i++)
            dat_174f90[i] = dat_3350b0[i];
        sub_11099e();
    }
    sub_13d102();
    if (dat_16dd3b == 0) {
        sub_13c3d9();
        sub_110010(0, level);
    } else {
        dat_16dd3b = 0;
        sub_110096(16, 0);
        sub_110010(0, dat_1719cc * 255 / 10);
    }
    sub_13d13e();
}

/* 0x110e85 */
void sub_110e85(uint8_t *p, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        if (*p == 128)
            *p = 0;
        p++;
    }
}
