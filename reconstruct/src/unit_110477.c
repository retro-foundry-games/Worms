/* WRMS.EXE (Worms, Team17, 1995), code object, 0x110477-0x110ea5. */
/* wcc-flags: -zq -oax -s -5r */
#include <stdint.h>

extern int32_t dat_16dccb;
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
extern int32_t dat_3354cc, dat_3354d0, dat_3354d8, dat_3354dc, dat_3354e0, dat_3354e8;
extern int32_t dat_3354f0, dat_3354f4, dat_335500, dat_335504, dat_335508;
extern int32_t dat_335510, dat_335514;
extern int32_t dat_3388c2, dat_3388c6, dat_3388ca;
extern uint16_t dat_3388ce;
extern int32_t dat_3388d0, dat_3388d4, dat_3388d8, dat_3388dc, dat_3388e0, dat_3388e4;
extern int32_t dat_3388e8, dat_3388ec, dat_3388f0, dat_3388f4, dat_3388f8, dat_3388fc;
extern int32_t dat_338900, dat_338904, dat_338908, dat_33890c, dat_338910, dat_338914;
extern int32_t dat_338918, dat_33891c, dat_338920, dat_338924, dat_338928, dat_33892c;
extern int32_t dat_338930, dat_338934, dat_338938, dat_33893c, dat_338940, dat_338944;
extern int32_t dat_338948, dat_33894c, dat_338950, dat_338954, dat_338958, dat_33895c;
extern int32_t dat_338960, dat_338964, dat_338968, dat_33896c, dat_338970, dat_338974;
extern int32_t dat_338978, dat_33897c, dat_338980, dat_338984, dat_338988, dat_33898c;
extern int32_t dat_338990, dat_338994, dat_338998, dat_33899c, dat_3389a0, dat_3389a4;
extern int32_t dat_3389a8, dat_3389ac, dat_3389b0, dat_3389b4, dat_3389b8, dat_3389bc;
extern int32_t dat_3389c0, dat_3389c4, dat_3389c8, dat_3389cc, dat_3389d0, dat_3389d4;
extern int32_t dat_3389d8, dat_3389dc, dat_3389e0, dat_3389e4, dat_3389e8, dat_3389ec;
extern int32_t dat_3389f0, dat_3389f4, dat_3389f8, dat_3389fc, dat_338a00, dat_338a04;
extern int32_t dat_338a08, dat_338a0c, dat_338a10, dat_338a14, dat_338a18, dat_338a1c;
extern int32_t dat_338a20, dat_338a24, dat_338a28, dat_338a2c, dat_338a30, dat_338a34;
extern int32_t dat_338a38, dat_338a3c, dat_338a40, dat_338a44, dat_338a48, dat_338a4c;
extern int32_t dat_338a50, dat_338a54, dat_338a58, dat_338a5c, dat_338a60, dat_338a64;
extern int32_t dat_338a68, dat_338a6c, dat_338a70, dat_338a74, dat_338a78, dat_338a7c;
extern int32_t dat_338a80, dat_338a84, dat_338a88, dat_338a8c, dat_338a90, dat_338a94;
extern int32_t dat_338a98, dat_338a9c, dat_338aa0, dat_338aa4, dat_338aa8, dat_338aac;
extern int32_t dat_338ab0, dat_338ab4, dat_338ab8, dat_338abc, dat_338ac0, dat_338ac4;
extern int32_t dat_338ac8, dat_338acc, dat_338ad0, dat_338ad4, dat_338ad8, dat_338adc;
extern int32_t dat_338ae0, dat_338ae4, dat_338ae8, dat_338aec, dat_338af0, dat_338af4;
extern int32_t dat_338af8, dat_338afc, dat_338b00, dat_338b04, dat_338b08, dat_338b0c;
extern int32_t dat_338b10, dat_338b14, dat_338b18, dat_338b1c, dat_338b20, dat_338b24;
extern int32_t dat_338b28, dat_338b2c, dat_338b30, dat_338b34, dat_338b38, dat_338b3c;
extern int32_t dat_338b40, dat_338b44, dat_338b48, dat_338b5c, dat_338b60, dat_338b64;
extern int32_t dat_338b68, dat_338b6c, dat_338b70, dat_338b74, dat_338b78, dat_338b7c;
extern int32_t dat_338b80, dat_338b84, dat_338b88, dat_338b8c, dat_338b90, dat_338b94;
extern int32_t dat_338b98, dat_338b9c, dat_338ba0, dat_338ba4, dat_338ba8, dat_338bac;
extern int32_t dat_338bb0, dat_338bb4;

/* File names, in the data object. */
extern char dat_160046[], dat_160057[], dat_160068[], dat_16007a[], dat_16008c[], dat_16009c[];
extern char dat_1600ac[], dat_1600bc[], dat_1600cc[], dat_1600dc[], dat_1600ec[], dat_1600fc[];
extern char dat_160107[], dat_160116[], dat_160125[], dat_16013a[], dat_16014d[], dat_16015f[];
extern char dat_16016f[], dat_160181[], dat_160191[], dat_1601a3[], dat_1601b3[], dat_1601c7[];
extern char dat_1601d9[], dat_1601ec[], dat_1601fd[], dat_160210[], dat_160221[], dat_160232[];
extern char dat_160241[], dat_160253[], dat_160263[], dat_160277[], dat_160289[], dat_16029b[];
extern char dat_1602ab[], dat_1602bd[], dat_1602cd[], dat_1602df[], dat_1602ef[], dat_160301[];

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
    dat_338bb0 = 0;
    dat_338bb4 = 0;
    dat_3388c2 = 0;
    dat_3388c6 = 0;
    dat_16dd6f = 0;
    dat_3388ca = 0;
    dat_335510 = 0;
    dat_335514 = 0;
    dat_338b94 = 0;
    dat_338b9c = 0;
    dat_338b98 = 0;
    dat_338ba0 = 0;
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
    dat_3388d0 = 0;
    dat_3388d4 = 0;
    dat_338b84 = 0;
    dat_3388d8 = 0;
    dat_3388e0 = 0;
    dat_3388e4 = 0;
    dat_3388e8 = 150;
    dat_3388ec = 0;
    dat_3388f0 = 0;
    dat_3388f8 = 0;
    dat_3388fc = 0;
    dat_338900 = 0;
    dat_338904 = 150;
    dat_338908 = 500;
    dat_33890c = 0;
    dat_338910 = 0;
    dat_338914 = 0;
    dat_338918 = 0;
    dat_33891c = 0;
    dat_338928 = 0;
    dat_33892c = 0;
    dat_338ba4 = 0;
    dat_338b7c = 0;
    dat_338938 = 0;
    dat_33893c = 0x513;
    dat_338944 = 0;
    dat_33894c = 0;
    dat_338950 = 0;
    dat_338960 = 0;
    dat_338968 = 0;
    dat_33896c = 0;
    dat_338b8c = 0;
    dat_338978 = 0;
    dat_33897c = 0;
    dat_3388ce = 0xffff;
    dat_3388dc = 0x1356;
    dat_3388f4 = 16;
    dat_338920 = 16;
    dat_338924 = 16;
    dat_338930 = 16;
    dat_338934 = 16;
    dat_338940 = 1;
    dat_338948 = 0;
    dat_338954 = 0;
    dat_338958 = 0;
    dat_33895c = 0;
    dat_338964 = 0;
    dat_338970 = 0;
    dat_338974 = 0;
    dat_338b90 = 0;
    dat_338980 = 0;
    dat_338b88 = 0x10000;
    dat_338988 = 0;
    dat_33898c = 0;
    dat_338990 = 0;
    dat_338994 = 0;
    dat_338998 = 0;
    dat_33899c = 0;
    dat_3389a4 = 0;
    dat_3389a8 = 0;
    dat_3389ac = 0;
    dat_338984 = 0;
    dat_3389b4 = 64;
    dat_3389b8 = 0;
    dat_3389c0 = 230;
    dat_3389c8 = 0;
    dat_3389b0 = 4;
    dat_3389a0 = 150;
    dat_3389c4 = 16;
    dat_3389cc = 0;
    dat_3389d0 = 0;
    dat_3389d4 = 0;
    dat_3389d8 = 0;
    dat_3389dc = 0;
    dat_3389e0 = 0;
    dat_3389e4 = 0;
    dat_3389e8 = 0;
    dat_3389ec = 0;
    dat_3389f0 = 0;
    dat_3389f4 = 0;
    dat_3389f8 = 0;
    dat_338b80 = 0;
    dat_3389fc = 0;
    dat_338a00 = 0;
    dat_338a04 = 0;
    dat_338a08 = 0;
    dat_338a0c = 0;
    dat_338a10 = 0;
    dat_338a14 = 0;
    dat_338a18 = 0;
    dat_338a1c = 0;
    dat_338a20 = 0;
    dat_338a24 = 0;
    dat_338a28 = 0;
    dat_338a2c = 0;
    dat_338a30 = 0;
    dat_338a34 = 0;
    dat_338b78 = 0;
    dat_338a38 = 0;
    dat_338a3c = 0;
    dat_338a40 = 0;
    dat_338a44 = 0;
    dat_338a48 = 0;
    dat_338a5c = 0;
    dat_338a60 = 0;
    dat_338a64 = 0;
    dat_338a68 = 0;
    dat_338a70 = 0;
    dat_338a74 = 0;
    dat_338a78 = 0;
    dat_338a7c = 0;
    dat_338a80 = 0;
    dat_338a84 = 0;
    dat_338a88 = 0;
    dat_338a8c = 0;
    dat_338a90 = 0;
    dat_338a94 = 0;
    dat_338a98 = 0;
    dat_338a9c = 0;
    dat_338aa0 = 0;
    dat_338aa4 = 0;
    dat_338aa8 = 0;
    dat_338aac = 0;
    dat_338ab0 = 0;
    dat_338ab4 = 0;
    dat_3389bc = 61;
    dat_338ab8 = 0;
    dat_338a6c = 1;
    dat_338abc = 0;
    dat_338ac0 = 0;
    dat_338ac4 = 0;
    dat_338ac8 = 0;
    dat_338acc = 0;
    dat_338ad0 = 0;
    dat_338ad4 = 0;
    dat_338ad8 = 0;
    dat_338adc = 0;
    dat_338ae0 = 0;
    dat_338ae4 = 0;
    dat_338ae8 = 0;
    dat_338aec = 0;
    dat_338af0 = 0;
    dat_338af4 = 0;
    dat_338af8 = 0;
    dat_338afc = 0;
    dat_338b00 = 0;
    dat_338b04 = 0;
    dat_338b08 = 0;
    dat_338b0c = 0;
    dat_338b14 = 0;
    dat_338b18 = 0;
    dat_338b1c = 0;
    dat_338b20 = 0;
    dat_338b24 = 0;
    dat_338b28 = 0;
    dat_338b2c = 0;
    dat_338b30 = 0;
    dat_338b34 = 0;
    dat_338b38 = 0;
    dat_338b3c = 0;
    dat_338b40 = 0;
    dat_338b48 = 0;
    dat_338b5c = 0;
    dat_338b60 = 0;
    dat_338b64 = 0;
    dat_338b68 = 0;
    dat_338b10 = -1;
    dat_338b44 = 16;
    dat_338b6c = 0;
    dat_338b70 = 0;
    dat_338a4c = 3;
    dat_338a50 = 3;
    dat_338a54 = 3;
    dat_338a58 = 3;
    dat_338b74 = 0;
    dat_338ba8 = 0;
    dat_338bac = 0;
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
