/* WRMS.EXE (Worms, Team17, 1995), code object, 0x11041d-0x113216: part of one
 * translation unit (docs/units.md). */
#include <stdint.h>
#include <string.h>

#include "worms.h"

#pragma intrinsic(strcat)

/* One queued message. */
typedef struct {
    char *text;
    int32_t n;
    int32_t time;
} message_t;
STATIC_ASSERT(message_t_size, sizeof(message_t) == 0x0c);

typedef struct {
    int32_t field_00;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    int32_t field_10;
} queue_state_t;
STATIC_ASSERT(queue_state_t_size, sizeof(queue_state_t) == 0x14);

/* A bar to redraw: how much of its 133 pixels is filled, and where. */
typedef struct {
    int32_t width;
    int32_t pitch;
    uint8_t *dst;
} bar_t;
STATIC_ASSERT(bar_t_size, sizeof(bar_t) == 0x0c);

/* 294-byte records whose first field is a name. */
typedef struct {
    char *name;
    uint8_t pad_04[0x122];
} entry_t;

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
/* Text in the data object. */
extern char dat_1603dd[], dat_1603f0[], dat_160421[], dat_160423[], dat_16044a[];
extern char dat_160460[];
extern char dat_160477[], dat_160482[], dat_160495[];
/* Message templates and their fixed parts, 40 characters each. */
extern char dat_164175[], dat_16419e[], dat_1641c7[];
extern char dat_16427e[], dat_1642a7[], dat_1642d0[];
extern char dat_164313[], dat_16433c[], dat_1642f9[];
/* Lines of 40 characters and a terminator: the weapon names and the source
 * they are copied from. */
extern char dat_164374[][41];
extern char dat_164775[][41];
extern int32_t dat_165307, dat_16530b;
extern int32_t dat_16dcb3, dat_16dcb7, dat_16dcbf;
extern int32_t dat_16dccf;
extern int32_t dat_16dcd3;
extern int32_t dat_16dd3b;
extern int32_t dat_16dd4b;
extern int32_t dat_16dd57, dat_16dd5b, dat_16dd73, dat_16dd7b, dat_16dd8f, dat_16ddb3;
extern int32_t dat_16dd6f;
extern int32_t dat_16dd7f;
extern int32_t dat_16dd83;
extern int32_t dat_16dd87;
extern int32_t dat_16dd8b;
extern uint8_t dat_16e03b[4][16];
extern int32_t dat_16e07c[4];
extern char *dat_16e0e0[];
extern queue_state_t dat_16f364;
/* Per team: the value shown and the value it moves to. */
extern int32_t dat_16f378, dat_16f37c;
extern int32_t dat_16f398, dat_16f3a4, dat_16f628, dat_16f692, dat_16f6b8, dat_16f6fc;
extern int32_t dat_1719c0;
extern int32_t dat_1719cc;
extern int32_t dat_17223c;
extern int32_t dat_1727f8;
extern entry_t dat_172964[];
extern int32_t dat_1745f6;
extern bar_t dat_174f00[6];
extern message_t dat_174f48[4];
extern uint8_t dat_174f90[];
extern uint16_t dat_196350[][480];
extern uint8_t dat_1c6a50[];
extern uint8_t dat_1c8350[];
extern uint8_t dat_1cdd50[];
extern uint8_t dat_1cdda0[];
extern uint8_t dat_1cddf0[];
extern uint8_t dat_1cde40[];
extern uint8_t dat_1ea290[];
extern char dat_1fcf90[];
extern uint8_t dat_1fd530[];
extern uint8_t dat_201db0[784][320];
extern uint8_t dat_201ea0[];
extern uint8_t dat_22c820[];
extern uint8_t dat_22dc10[];
extern uint8_t dat_23f24b[], dat_240170[], dat_240290[], dat_241130[], dat_2411cb[];
extern uint8_t dat_241910[], dat_2419ab[], dat_2420f0[], dat_242210[], dat_2428d0[];
extern uint8_t dat_2429f0[];
extern uint8_t dat_2430b0[];
extern uint8_t dat_243fb0[];
extern uint8_t dat_2684f0[];
extern uint8_t dat_26def0[];
extern uint8_t dat_26edf0[784][320];
extern uint8_t dat_2addb0[];
extern uint8_t dat_30c8b0[];
extern uint8_t dat_320cb0[];
extern uint8_t dat_3350b0[];
extern int32_t dat_3354c8;
extern int32_t dat_3354cc, dat_3354d8, dat_3354dc, dat_3354e0, dat_3354e8;
extern int32_t dat_3354e4, dat_3354ec, dat_3354f8, dat_3354fc, dat_33550c;
extern int32_t dat_3354f0, dat_3354f4, dat_335500, dat_335504, dat_335508;
extern int32_t dat_335514;
extern uint8_t dat_342dd8[][8];

extern void sub_110010(int from, int to);
extern void sub_110096(int track, int level);
extern void sub_113635(void);
extern void sub_113934(void);
extern void sub_1144c0(void);
extern void sub_11451c(void);
extern void sub_114578(void);
extern void sub_1145d4(void);
extern void sub_1146e1(void);
extern void sub_114f76(int y);
extern void sub_11630c(void);
extern void sub_1164ee(void);
extern int sub_11655b(const char *name);
extern int sub_116590(const char *name);
extern void sub_11666b(const char *name, void *dst);
extern void sub_11691b(void);
extern void sub_1169c7(void);
extern void sub_116cd4(const char *pattern);
extern void sub_118053(const uint8_t *src, uint8_t *dst);
extern void sub_118076(void *sprite, int x, int y, int width, int height);
extern void sub_11870d(void);
extern void sub_120453(int arg);
extern void sub_1204a0(void);
extern void sub_12056c(void);
extern void sub_120718(int arg);
extern void sub_126d38(void);
extern void sub_1276dd(int y);
extern int sub_128021(int low, int high);
extern void sub_129753(void);
extern void sub_129a13(int seed);
extern void sub_12a334(void);
extern void sub_131f07(void);
extern int sub_135992(int low, int high);
extern void sub_13b093(void);
extern void sub_13b5d4(void);
extern void sub_13c3ad(void);
extern void sub_13c3d9(void);
extern void sub_13c408(void);
extern int sub_13c459(void);
extern void sub_13fe04(void);
extern void sub_14744a(const uint8_t *src, uint8_t *dst);
extern void sub_147572(const uint8_t *src, uint8_t *dst, int width, int height);
extern void sub_14a122(const uint8_t *src, uint8_t *dst);
extern int sub_14a29d(char *buf, const char *fmt, ...);
extern int sub_14a2e3(const char *fmt, ...);
extern void sub_14a306(int status);

void sub_11138d(int n);
void sub_111915(const char *text, uint8_t *dst);
void sub_111ea0(const uint8_t *src, uint8_t *dst, int width, int height, int pitch);
void sub_11250a(int start, int split, int left, int right, const uint8_t *src, uint8_t *dst);
void sub_112872(const uint8_t *src, uint8_t *dst);
void sub_1128c0(const uint8_t *src, uint8_t *dst);
void sub_112d8f(void);
void sub_1131b2(char *name);

/* A point of the 960-wide landscape is solid if its pixel is not 128 or its
 * 2x2 cell has one of the bits in dat_33706a.field_1864. */
#define SOLID(x, y)                                                       \
    ((y) > 0 && (uint32_t)(x) < 960 &&                                    \
     ((dat_2addb0[(y) * 960 + (x)] != 128) |                              \
      (dat_196350[(y) / 2][(x) / 2] & dat_33706a.field_1864)))

/* 0x11041d */
void sub_11041d(void)
{
    dat_33551c = dat_33706a;
}

/* 0x110437 */
void sub_110437(void)
{
    dat_33706a = dat_33551c;
    sub_12a334();
}

/* 0x110456 */
void sub_110456(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        dat_33706a.field_0f98[i].field_00 = 0;
        dat_33706a.field_0f98[i].field_04 = 0;
        dat_33706a.field_0f98[i].field_08 = 0;
    }
}

/* 0x110477: store order and values agree, but the constant registers differ. */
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

/* 0x110fe9 */
void sub_110fe9(void)
{
    dat_33706a.field_04d8[dat_33706a.field_1876].field_84 = 0;
    dat_33706a.field_04d8[dat_33706a.field_1876].field_34 = 0;
    dat_33706a.field_1886 = dat_33706a.field_04d8[dat_33706a.field_1876].field_1c - 0x4000;
    dat_33706a.field_1882 = 1;
    dat_33706a.field_187e = 0;
}

/* 0x11103b */
void sub_11103b(void)
{
    if (dat_33706a.field_187e == 0 && dat_33706a.field_1886 > -0xa000) {
        if (dat_33706a.field_04d8[dat_33706a.field_1876].field_84 != 0 || dat_16dccb != 0) {
            dat_33706a.field_1882 -= 85;
            if (dat_33706a.field_1886 < 0)
                dat_33706a.field_187e = 0;
        }
        dat_33706a.field_1886 += dat_33706a.field_1882;
        dat_33706a.field_1882 += dat_33706a.field_1952;
        if (dat_33706a.field_1886 > dat_33706a.field_04d8[dat_33706a.field_1876].field_1c) {
            dat_33706a.field_1882 = dat_33706a.field_1952 * 24;
            dat_33706a.field_1882 = -dat_33706a.field_1882;
            dat_33706a.field_1886 = dat_33706a.field_04d8[dat_33706a.field_1876].field_1c;
        }
    }
}

/* 0x1110f9 */
void sub_1110f9(void)
{
    if (dat_33706a.field_187e == 0 && dat_33706a.field_04d8[dat_33706a.field_1876].field_18 != 0)
        sub_118076(dat_22c820, dat_33706a.field_04d8[dat_33706a.field_1876].field_18 / 512 - 8,
                   dat_33706a.field_1886 / 512 - 38, 16, 16);
}

/* 0x11115c */
void sub_11115c(void)
{
    sub_118117(dat_22dc10, dat_25b2f0, 44, 161, 20, 7, 320, 320);
}

/* 0x11118a: some values take other registers, mostly in the divisions and
 * the screen offset. */
void sub_11118a(void)
{
    int value;
    int row;

    value = dat_33706a.field_1872 / 50;
    if (value < 0)
        value = 0;
    if ((dat_1719c0 != 70 || dat_16dccb != 0) && (dat_16dccb & 15) < 8) {
        row = (dat_16dd4b - 40) * 320;
        sub_147572(dat_201ea0 + value / 10 * 8, dat_25b300 + row, 8, 15);
        sub_147572(dat_201ea0 + value % 10 * 8, dat_25b300 + 8 + row, 8, 15);
    }
}

/* 0x111245: copies one 5x6 glyph from a 296-wide font to a 320-wide surface. */
void sub_111245(int c, uint8_t *dst, const uint8_t *font)
{
    int x, y;

    font += (c - 32) * 5;
    for (y = 0; y < 6; y++) {
        for (x = 0; x < 5; x++)
            dst[x] = font[x];
        dst += 320;
        font += 296;
    }
}

/* 0x11129c: ECX, EBP and EDI take other roles. */
void sub_11129c(int n, int value)
{
    const uint8_t *font;
    uint8_t *dst;
    int divisor;
    int digits;
    int i;
    int c;

    digits = 0;
    font = dat_2ac1f0 + n / 4 * 1776;
    dst = dat_1c8350 + n / 3 * 3840 + n % 3 * 100 + 1940;
    divisor = 100;
    for (i = 0; i < 3; i++) {
        c = value / divisor % 10 + '0';
        if (c == '0' && digits == 0 && i < 2)
            c = ' ';
        else
            digits++;
        sub_111245(c, dst, font);
        dst += 5;
        divisor /= 10;
    }
    dat_33706a.field_04d8[n].field_5c = digits;
}

/* 0x11138d: the original keeps n in ESI and turns it into the record offset
 * in place; ours keeps n on the stack, and saves EAX besides. */
void sub_11138d(int n)
{
    const uint8_t *font;
    uint8_t *dst;
    int divisor;
    int digits;
    int i;
    int c;

    digits = 0;
    font = dat_2ac1f0 + n / 4 * 1776;
    dst = dat_1c8350 + n / 3 * 3840 + n % 3 * 100 + 1920;
    divisor = 100;
    for (i = 0; i < 3; i++) {
        c = dat_33706a.field_04d8[n].field_64 / divisor % 10 + '0';
        if (c == '0' && digits == 0 && i < 2)
            c = ' ';
        else
            digits++;
        sub_111245(c, dst, font);
        dst += 5;
        divisor /= 10;
    }
    dat_33706a.field_04d8[n].field_58 = digits;
}

/* 0x11147f: ours calls __STOSB for the fill where the original has a byte
 * loop, and the loops around it take other registers. */
void sub_11147f(void)
{
    const uint8_t *font;
    uint8_t *dst;
    int n;
    int i;
    int j;

    for (n = 0; n < 16; n++) {
        for (i = 15; dat_16df3a[n][i] == ' '; i--)
            ;
        dat_33706a.field_04d8[n].field_54 = i + 1;
    }
    for (i = 0; i < 7200; i++)
        dat_1c8350[i] = 0x80;
    for (n = 0; n < 16; n++) {
        font = dat_2ac1f0 + n / 4 * 1776;
        dst = dat_1c8350 + n / 3 * 3840 + n % 3 * 100;
        for (j = 0; j < 16; j++)
            sub_111245(dat_16df3a[n][j], dst + j * 5, font);
        if (dat_33706a.field_04d8[n].field_18 != 0)
            sub_11138d(n);
    }
}

/* 0x11158f: the original has a byte-fill loop where this build calls
 * __STOSB, and its loop registers differ. */
void sub_11158f(void)
{
    const uint8_t *font;
    uint8_t *dst;
    int i;
    int team;
    int j;

    for (i = 0; i < 1920; i++)
        dat_1cdd50[i] = 0x80;
    for (team = 0; team < 4; team++) {
        font = dat_2ac1f0 + team * 1776;
        dst = dat_1cdd50 + team * 80;
        for (j = 0; j < 16; j++)
            sub_111245(dat_16e03b[team][j], dst + j * 5, font);
    }
}

/* 0x11162c: y/width temporaries use different registers. */
void sub_11162c(int y)
{
    sub_118117(dat_1cdd50, dat_25b2f0, 18, y - 6, dat_16e07c[0], 6, 320, 320);
    sub_118117(dat_1cdda0, dat_25b2f0, 304 - dat_16e07c[1], y - 6, dat_16e07c[1], 6, 320, 320);
    sub_118117(dat_1cddf0, dat_25b2f0, 18, y + 15, dat_16e07c[2], 6, 320, 320);
    sub_118117(dat_1cde40, dat_25b2f0, 304 - dat_16e07c[3], y + 15, dat_16e07c[3], 6, 320, 320);
}

/* 0x1116ed: four steps of dx along the ground from (x, y). The cell-map
 * addressing agrees; mask operands and output/loop registers still differ. */
int sub_1116ed(int x, int y, int *out_x, int *out_y, int dx)
{
    int i;
    int start;

    start = y;
    for (i = 0; i < 4; i++) {
        x += dx;
        if (SOLID(x, y)) {
            while (SOLID(x, y) && y > 0)
                y--;
        } else {
            while (!SOLID(x, y) && y < 400)
                y++;
            y--;
        }
    }
    *out_x = x;
    *out_y = y;
    if (SOLID(x, y - 4))
        return -0x20001;
    return ((y - start) << 16) / 4;
}

/* 0x111915: 40 characters of the 8-wide font. */
void sub_111915(const char *text, uint8_t *dst)
{
    int i;
    int c;

    for (i = 0; i < 40; i++) {
        c = (uint8_t)text[i];
        if (c == 0)
            c = ' ';
        sub_14a122(dat_26def0 + (c - 32) * 8, dst + i * 8);
    }
    dat_33550c = 0;
    dat_3354ec = 0;
    if (dat_17223c)
        dat_3354fc = 25;
    else
        dat_3354fc = 50;
    dat_3354e4 = 0;
}

/* 0x111989: queues a message. The second argument is not used. */
void sub_111989(char *text, int unused, int n, int time)
{
    dat_174f48[dat_16f364.field_00].n = n;
    dat_174f48[dat_16f364.field_00].text = text;
    dat_174f48[dat_16f364.field_00++].time = time;
    dat_16f364.field_00 %= 4;
    dat_16f364.field_04++;
}

/* 0x1119dd: shows the oldest queued message. Queue and rendering locals use
 * different registers and stack slots. */
void sub_1119dd(void)
{
    char *text;
    int n;
    int time;
    int pos;
    int i;

    text = dat_174f48[dat_16f364.field_08].text;
    n = dat_174f48[dat_16f364.field_08].n;
    time = dat_174f48[dat_16f364.field_08].time;
    dat_16f364.field_08++;
    dat_16f364.field_08 %= 4;
    dat_16f364.field_0c++;
    if (text == dat_164175) {
        pos = (40 - (dat_33706a.field_04d8[n].field_54 + 8)) / 2;
        for (i = 0; i < 40; i++)
            text[i] = ' ';
        for (i = 0; i < 9; i++)
            text[pos + i] = dat_16427e[i];
        for (i = 0; i < dat_33706a.field_04d8[n].field_54; i++)
            text[pos + 8 + i] = dat_16df3a[n][i];
    }
    if (text == dat_16419e) {
        pos = (40 - (dat_33706a.field_04d8[n].field_54 + 14)) / 2;
        for (i = 0; i < 40; i++)
            text[i] = ' ';
        for (i = 0; i < dat_33706a.field_04d8[n].field_54; i++)
            text[pos + i] = dat_16df3a[n][i];
        for (i = 0; i < 14; i++)
            text[pos + dat_33706a.field_04d8[n].field_54 + 1 + i] = dat_1642a7[i];
    }
    if (text == dat_1641c7) {
        /* dat_16e07c is a team name's width in pixels, 5 a character. */
        pos = (40 - (dat_16e07c[n / 4] / 5 + 22)) / 2;
        for (i = 0; i < 40; i++)
            text[i] = ' ';
        for (i = 0; i < dat_16e07c[n / 4] / 5; i++)
            text[pos + i] = dat_16e03b[n / 4][i];
        for (i = 0; i < 22; i++)
            text[pos + dat_16e07c[n / 4] / 5 + i] = dat_1642d0[i];
    }
    sub_111915(text, dat_1c6a50);
    dat_3354fc = time;
}

/* 0x111c5c: one tick of the message line. Several globals use different
 * registers. */
void sub_111c5c(void)
{
    if (dat_16f364.field_04 > dat_16f364.field_0c && (dat_3354e4 == 2 || dat_16f364.field_10 == 0)) {
        dat_16f364.field_10 = 1;
        sub_1119dd();
    } else if (dat_3354e4 == 2) {
        if (dat_17278c) {
            dat_16f364.field_10 = 0;
            dat_3354f8 %= 16;
            sub_111915(dat_16e0e0[++dat_3354f8], dat_1c6a50);
            dat_3354fc = 100;
        } else {
            dat_16f364.field_10 = 0;
        }
    }
    if (dat_3354fc == -1)
        dat_16f364.field_10 = 0;
    if (dat_16f364.field_10 && dat_3354fc != -1)
        dat_33706a.field_1b12 = 50;
    if (dat_3354e4 == 1 && dat_3354fc > 0)
        dat_3354fc--;
    if (dat_3354fc != 0 && dat_3354e4 == 0) {
        dat_33550c += 256;
        if (dat_33550c > 0x1400) {
            dat_33550c = 0x1400;
            dat_3354e4 = 1;
        }
    }
    if (dat_3354fc == 0 && dat_3354e4 != 0) {
        dat_33550c -= 256;
        if (dat_33550c < 0) {
            dat_33550c = 0;
            dat_3354e4 = 2;
        }
    }
}

/* 0x111dc5 */
void sub_111dc5(const uint8_t *src, uint8_t *dst)
{
    int start;
    int end;
    int y, x;

    if (dat_33706a.field_188a != dat_33706a.field_18c6 && dat_33706a.field_188a != 17 && dat_33706a.field_18ce != 0) {
        dat_33706a.field_18c6 = dat_33706a.field_18b6;
        start = dat_33706a.field_18ba - 16;
        end = (dat_33706a.field_18b6 - 16) * 150 / 134;
        if (end > 149)
            end = 149;
        dst += 0xea65;
        for (y = 0; y < 6; y++) {
            for (x = start; x < end; x++)
                dst[x] = src[x + 0x780];
            for (x = end; x < 149; x++)
                dst[x] = src[x];
            dst += 320;
            src += 320;
        }
    }
}

/* 0x111ea0: copies a rectangle out of a 288-wide source. Some local stack
 * slots differ. */
void sub_111ea0(const uint8_t *src, uint8_t *dst, int width, int height, int pitch)
{
    const uint8_t *s;
    uint8_t *d;
    int dwords;
    int words;
    int y, x;

    dwords = width & ~3;
    words = width & ~1;
    if (dwords != 0) {
        s = src;
        d = dst;
        for (y = 0; y < height; y++) {
            for (x = 0; x < dwords; x += 4)
                *(uint32_t *)(d + x) = *(const uint32_t *)(s + x);
            s += 288;
            d += pitch;
        }
    }
    if (dwords < words) {
        s = src;
        d = dst;
        for (y = 0; y < height; y++) {
            for (x = dwords; x < words; x += 2)
                *(uint16_t *)(d + x) = *(const uint16_t *)(s + x);
            s += 288;
            d += pitch;
        }
    }
    if (words < width) {
        s = src + words;
        d = dst;
        for (y = 0; y < height; y++) {
            d[words] = *s;
            s += 288;
            d += pitch;
        }
    }
}

/* 0x111fc8: draws the bars marked in dat_16f378. Shared-value scheduling and
 * register allocation differ. */
void sub_111fc8(void)
{
    uint8_t *dst;
    int width;
    int pitch;
    int i;

    for (i = 0; i < 6; i++) {
        if ((1 << i) & dat_16f378) {
            dst = dat_174f00[i].dst;
            width = dat_174f00[i].width;
            pitch = dat_174f00[i].pitch;
            switch (i) {
            case 0:
                sub_111ea0(dat_240170, dst, width, 14, pitch);
                sub_111ea0(dat_23f1b0 + width, dst + width, 133 - width, 14, pitch);
                break;
            case 1:
                sub_111ea0(dat_240290 - width, dst + 288 - width, width, 14, pitch);
                sub_111ea0(dat_23f24b, dst + 155, 133 - width, 14, pitch);
                break;
            case 2:
                sub_111ea0(dat_2420f0, dst, width, 7, pitch);
                sub_111ea0(dat_241130 + width, dst + width, 133 - width, 7, pitch);
                break;
            case 3:
                sub_111ea0(dat_2428d0, dst + pitch * 7, width, 7, pitch);
                sub_111ea0(dat_241910 + width, dst + pitch * 7 + width, 133 - width, 7, pitch);
                break;
            case 4:
                sub_111ea0(dat_242210 - width, dst + 288 - width, width, 7, pitch);
                sub_111ea0(dat_2411cb, dst + 155, 133 - width, 7, pitch);
                break;
            case 5:
                sub_111ea0(dat_2429f0 - width, dst + 155 + pitch * 7 + 133 - width, width, 7, pitch);
                sub_111ea0(dat_2419ab, dst + 155 + pitch * 7, 133 - width, 7, pitch);
                break;
            }
        }
    }
    dat_16f378 = 0;
}

/* 0x1121b2: moves *shown towards *total and marks the bar for redrawing.
 * Step registers and the timeout store's scheduling still differ. */
void sub_1121b2(int32_t *shown, int32_t *total, int slot, uint8_t *dst, int pitch, int rate,
                int full)
{
    int step;
    int width;

    step = full * (rate * 2) / 100;
    if (*shown != *total) {
        if (*shown < *total) {
            *shown += step;
            if (*shown > *total)
                *shown = *total;
        } else {
            *shown -= step;
            if (*shown < *total)
                *shown = *total;
        }
        dat_33706a.field_1b12 = 50;
        width = 133 - *shown * 133 / (full * 4);
        if (width < 0)
            width = 0;
        if (slot > 1)
            dat_16f378 &= 0xfc;
        else
            dat_16f378 &= 3;
        dat_16f378 |= 1 << slot;
        dat_174f00[slot].width = width;
        dat_174f00[slot].dst = dst;
        dat_174f00[slot].pitch = pitch;
    }
}

/* 0x112282: totals field_64 (energy, inferred) over each team's four worms.
 * Total and clamp registers differ, with an extra EBP save. */
void sub_112282(void)
{
    int i;

    dat_16dcff[0].field_04 = 0;
    dat_16dcff[1].field_04 = 0;
    dat_16dcff[2].field_04 = 0;
    dat_16dcff[3].field_04 = 0;
    for (i = 0; i < 4; i++) {
        if (dat_33706a.field_04d8[i].field_18 != 0)
            dat_16dcff[0].field_04 += dat_33706a.field_04d8[i].field_64;
        if (dat_33706a.field_04d8[i + 4].field_18 != 0)
            dat_16dcff[1].field_04 += dat_33706a.field_04d8[i + 4].field_64;
        if (dat_33706a.field_04d8[i + 8].field_18 != 0)
            dat_16dcff[2].field_04 += dat_33706a.field_04d8[i + 8].field_64;
        if (dat_33706a.field_04d8[i + 12].field_18 != 0)
            dat_16dcff[3].field_04 += dat_33706a.field_04d8[i + 12].field_64;
    }
    if (dat_16dcff[0].field_04 != 0 && dat_16dcff[0].field_04 < 10)
        dat_16dcff[0].field_04 = 10;
    if (dat_16dcff[1].field_04 != 0 && dat_16dcff[1].field_04 < 10)
        dat_16dcff[1].field_04 = 10;
    if (dat_16dcff[2].field_04 != 0 && dat_16dcff[2].field_04 < 10)
        dat_16dcff[2].field_04 = 10;
    if (dat_16dcff[3].field_04 != 0 && dat_16dcff[3].field_04 < 10)
        dat_16dcff[3].field_04 = 10;
}

/* 0x1123b8 */
void sub_1123b8(uint8_t *dst, int pitch)
{
    int rate;

    rate = dat_33706a.field_1b1a - dat_16f37c;
    dat_16f37c = dat_33706a.field_1b1a;
    if (rate > 4)
        rate = 4;
    else if (rate == 0)
        rate = 1;
    if (dat_16dcd3 == 2) {
        sub_1121b2(&dat_16dcff[0].field_00, &dat_16dcff[0].field_04, 0, dst, pitch, rate, dat_16dcef[0]);
        sub_1121b2(&dat_16dcff[1].field_00, &dat_16dcff[1].field_04, 1, dst, pitch, rate, dat_16dcef[1]);
    }
    if (dat_16dcd3 >= 3) {
        sub_1121b2(&dat_16dcff[0].field_00, &dat_16dcff[0].field_04, 2, dst, pitch, rate, dat_16dcef[0]);
        sub_1121b2(&dat_16dcff[1].field_00, &dat_16dcff[1].field_04, 4, dst, pitch, rate, dat_16dcef[1]);
        sub_1121b2(&dat_16dcff[2].field_00, &dat_16dcff[2].field_04, 3, dst, pitch, rate, dat_16dcef[2]);
        sub_1121b2(&dat_16dcff[3].field_00, &dat_16dcff[3].field_04, 5, dst, pitch, rate, dat_16dcef[3]);
    }
}

/* 0x1124be */
void sub_1124be(void)
{
    if (dat_33706a.field_185c != 0) {
        if (dat_16dcc3 != 0)
            dat_33706a.field_18aa = 0;
        else
            dat_33706a.field_18aa = sub_135992(-dat_33706a.field_195a, dat_33706a.field_195a);
        dat_33706a.field_18ca = -400;
        dat_33706a.field_185c = 0;
    }
}

/* 0x11250a: six rows of 58 pixels, from one source up to `split` and from
 * another after it. */
void sub_11250a(int start, int split, int left, int right, const uint8_t *src, uint8_t *dst)
{
    const uint8_t *a;
    const uint8_t *b;
    int x, y;

    for (y = 0; y < 6; y++) {
        a = src + left;
        for (x = start; x < split; x++)
            dst[x] = a[x];
        b = src + right;
        for (x = split; x < 58; x++)
            dst[x] = b[x];
        dst += 320;
        src += 320;
    }
}

/* 0x1125a1 */
void sub_1125a1(const uint8_t *src, uint8_t *dst)
{
    int start;
    int value;

    if (dat_33706a.field_18aa != dat_33706a.field_18ca) {
        dat_33706a.field_18ca = dat_33706a.field_18ae;
        start = dat_33706a.field_18b2;
        if (dat_33706a.field_195a == 0)
            value = 0;
        else
            value = dat_33706a.field_18ae * 58 / dat_33706a.field_195a;
        dst += 0xdc00;
        if (value <= 0) {
            value = -value;
            if (value > 58)
                value = 58;
            sub_11250a(start, 58 - value, 0, 0x780, src, dst + 165);
            sub_11250a(start, 0, 0x7ba, 58, src, dst + 255);
        } else {
            if (value > 58)
                value = 58;
            sub_11250a(start, value, 0x7ba, 58, src, dst + 255);
            sub_11250a(start, 58, 0, 0x780, src, dst + 165);
        }
    }
}

/* 0x11267e: mirrors 784 rows of twenty 16-pixel cells, cell by cell. Row and
 * cell temporaries and bounds differ. */
void sub_11267e(void)
{
    int x, y;
    int i;

    for (y = 0; y < 784; y++) {
        for (i = 0; i < 20; i++) {
            for (x = 0; x < 16; x++)
                dat_26edf0[y][i * 16 + x] = dat_201db0[y][i * 16 + 15 - x];
        }
    }
}

/* 0x1126f3: slides the 288x14 panel in or out at the top of the screen. Top,
 * source and destination allocation and tail-copy scheduling differ. */
void sub_1126f3(void)
{
    const uint8_t *src;
    uint8_t *dst;
    int ticks;
    int top;
    int x, row;

    ticks = dat_33706a.field_1b1a - dat_16dcb7;
    if (ticks < 0 || ticks > 50)
        ticks = 0;
    dat_16dcb7 = dat_33706a.field_1b1a;
    if (dat_16dcc3 != 0 || dat_16dccb != 0) {
        dat_16dcb3 += ticks;
        if (dat_16dcb3 > 40)
            dat_16dcb3 = 40;
    } else {
        dat_16dcb3 -= ticks;
        if (dat_16dcb3 < 0)
            dat_16dcb3 = 0;
    }
    top = 16 - (dat_16dcb3 + dat_33706a.field_1b26 / 5);
    sub_1276dd(top + 2);
    sub_114f76(top);
    sub_11162c(top);
    src = dat_175390;
    if (top < 0) {
        row = -top;
        src += row * 288;
        dst = dat_25b300;
    } else {
        dst = dat_25b2f0 + top * 320 + 16;
        row = 0;
    }
    for (; row < 14; row++) {
        for (x = 0; x < 132; x += 4) {
            *(uint32_t *)(dst + x) = *(const uint32_t *)(src + x);
            *(uint32_t *)(dst + x + 154) = *(const uint32_t *)(src + x + 154);
        }
        *(uint16_t *)(dst + 132) = *(const uint16_t *)(src + 132);
        *(uint16_t *)(dst + 286) = *(const uint16_t *)(src + 286);
        src += 288;
        dst += 320;
    }
}

/* 0x112857 */
void sub_112857(void)
{
    int i;

    for (i = 0; i < 0x2800; i += 4)
        *(uint32_t *)(dat_2684f0 + i) = *(uint32_t *)(dat_1fd530 + i);
}

/* 0x112872: six rows of 149 bytes between 320-wide surfaces. */
void sub_112872(const uint8_t *src, uint8_t *dst)
{
    int x, y;

    for (y = 0; y < 6; y++) {
        for (x = 0; x < 149; x++)
            dst[x] = src[x];
        dst += 320;
        src += 320;
    }
}

/* 0x1128c0: the same, 58 bytes a row. */
void sub_1128c0(const uint8_t *src, uint8_t *dst)
{
    int x, y;

    for (y = 0; y < 6; y++) {
        for (x = 0; x < 58; x++)
            dst[x] = src[x];
        dst += 320;
        src += 320;
    }
}

/* 0x112904: the body agrees; the jump to the shared epilogue at 0x111479
 * differs, as 0x11138d's does. */
void sub_112904(void)
{
    if (dat_335510 == 0) {
        sub_112872(dat_2430b0, (uint8_t *)0xaea65);
        sub_1128c0(dat_2430b0, (uint8_t *)0xadca5);
        sub_1128c0(dat_2430b0, (uint8_t *)0xadcff);
    } else {
        sub_112872(dat_2430b0, dat_25b2f0 + 0xea65);
        sub_1128c0(dat_2430b0, dat_25b2f0 + 0xdca5);
        sub_1128c0(dat_2430b0, dat_25b2f0 + 0xdcff);
    }
    dat_33706a.field_188a = 16;
    dat_33706a.field_18b6 = 16;
    dat_33706a.field_18ba = 16;
    dat_33706a.field_185c = 0;
    dat_33706a.field_18aa = 0;
    dat_33706a.field_18ae = 0;
    dat_33706a.field_18b2 = 0;
    dat_33706a.field_18ca = 0;
    dat_165307 = 2;
    dat_16530b = 1;
}

/* 0x1129b6: puts the back buffer on the screen, in one of two video modes. */
void sub_1129b6(void)
{
    if (dat_335510 != 0) {
        if (dat_16dcbf == 0) {
            dat_16dcbf = 1;
            sub_11691b();
        }
        sub_14744a(dat_25b2f0, (uint8_t *)0xa0000);
        sub_14744a(dat_25b2f0, (uint8_t *)0xa4000);
        sub_14744a(dat_25b2f0, (uint8_t *)0xa8000);
        sub_14744a(dat_25b2f0, (uint8_t *)0xac000);
    } else {
        if (dat_16dcbf == 0) {
            dat_16dcbf = 1;
            sub_116a7f(0x13);
            sub_120453(0);
        }
        sub_118053(dat_25b2f0, (uint8_t *)0xa0000);
    }
    sub_1169c7();
}

/* 0x112a53: `text` stays in EAX, where 0x11a21b reads it. */
void sub_112a53(char *text, int weapon)
{
    dat_33706a.field_197e = weapon;
    sub_11a21b(text);
}

/* 0x112a5e */
void sub_112a5e(void)
{
    int i;

    for (i = 0; i < 40; i++) {
        dat_164374[0][i] = dat_164775[0][i];
        dat_164374[1][i] = dat_164775[1][i];
        dat_164374[2][i] = dat_164775[2][i];
        dat_164374[3][i] = dat_164775[3][i];
        dat_164374[4][i] = dat_164775[4][i];
        dat_164374[5][i] = dat_164775[5][i];
        dat_164374[6][i] = dat_164775[6][i];
        dat_164374[7][i] = dat_164775[7][i];
        dat_164374[8][i] = dat_164775[8][i];
        dat_164374[9][i] = dat_164775[9][i];
        dat_164374[10][i] = dat_164775[10][i];
        dat_164374[11][i] = dat_164775[11][i];
        dat_164374[13][i] = dat_164775[13][i];
        dat_164374[14][i] = dat_164775[14][i];
        dat_164374[15][i] = dat_164775[15][i];
        dat_164374[16][i] = dat_164775[16][i];
        dat_164374[17][i] = dat_164775[17][i];
        dat_164374[18][i] = dat_164775[18][i];
        dat_164374[19][i] = dat_164775[19][i];
        dat_164374[20][i] = dat_164775[20][i];
        dat_164374[21][i] = dat_164775[21][i];
        dat_164374[22][i] = dat_164775[22][i];
        dat_164374[23][i] = dat_164775[23][i];
        dat_164374[24][i] = dat_164775[24][i];
        dat_164374[12][i] = dat_164775[12][i];
    }
    sub_112a53(dat_164374[0], 0);
    sub_112a53(dat_164374[1], 2);
    sub_112a53(dat_164374[2], 4);
    sub_112a53(dat_164374[3], 8);
    sub_112a53(dat_164374[4], 12);
    sub_112a53(dat_164374[5], 13);
    sub_112a53(dat_164374[6], 11);
    sub_112a53(dat_164374[7], 6);
    sub_112a53(dat_164374[8], 17);
    sub_112a53(dat_164374[9], 7);
    sub_112a53(dat_164374[10], 3);
    sub_112a53(dat_164374[11], 20);
    sub_112a53(dat_164374[13], 10);
    sub_112a53(dat_164374[14], 5);
    sub_112a53(dat_164374[15], 16);
    sub_112a53(dat_164374[16], 1);
    sub_112a53(dat_164374[17], 18);
    sub_112a53(dat_164374[18], 9);
    sub_112a53(dat_164374[19], 15);
    sub_112a53(dat_164374[20], 14);
    sub_112a53(dat_164374[24], 19);
    sub_112a53(dat_164374[12], 21);
    dat_33706a.field_197e = 0;
}

/* 0x112ce8: counts the records in use. This build caches the count in EDX
 * and stores it after the loop; the original increments memory each time. */
void sub_112ce8(void)
{
    int i;

    dat_16dccf = 0;
    for (i = 0; i < 16; i++) {
        if (dat_33706a.field_04d8[i].field_18 != 0)
            dat_16dccf++;
    }
}

/* 0x112d10: exits unless the CD's file is there with its size. */
void sub_112d10(void)
{
    char name[32];

    sub_14a29d(name, dat_1603dd, dat_16f628);
    if (sub_11655b(name) != 0x1996) {
        sub_116a7f(3);
        sub_14a2e3(dat_1603f0);
        sub_14a2e3(dat_160421);
        sub_14a2e3(dat_160423);
        sub_1164ee();
        sub_11630c();
        sub_13b093();
        sub_13c408();
        sub_14a306(1);
    }
}

/* 0x112d8f: picks one of the user's landscape pictures. */
void sub_112d8f(void)
{
    char name[256];
    const uint8_t *p;
    int last;
    int i;

    if (dat_17278c != 0 && dat_1727f8 == 0 && sub_128021(0, 3) == 0) {
        if (dat_16f692 == 0)
            sub_116cd4(dat_16044a);
        last = dat_16f692 - 1;
        if (last < 0)
            last = 0;
        p = dat_342dd8[sub_128021(0, last)];
        for (i = 0; *p != ' ' && i < 8; i++)
            name[i] = *p++;
        name[i] = 0;
        sub_14a29d(dat_1fcf90, dat_160460, name);
        dat_16dd7b = 1;
    }
}

/* 0x112e3c: sets a round up. The shared 0x3a0 value uses ECX instead of EBX,
 * and the jump to the shared epilogue at 0x111478 differs. */
void sub_112e3c(int seed)
{
    int i;
    int flag;

    sub_13d102();
    sub_1204a0();
    sub_120718(0);
    sub_131f07();
    dat_33706a.field_1926 = 0;
    dat_33706a.field_18da = 0;
    dat_33706a.field_19d2 = 0;
    dat_33706a.field_191e = 0;
    dat_33706a.field_18f2 = 0;
    dat_33706a.field_1a92 = 0;
    dat_33706a.field_1916 = 0;
    dat_33706a.field_1966 = 0;
    dat_33706a.field_18fa = 0;
    sub_113934();
    sub_11870d();
    dat_16f398 = 0;
    dat_3354c8 = 0;
    dat_16f6b8 = 0;
    dat_33706a.field_1896 = 0;
    dat_33706a.field_18d6 = 1;
    dat_33706a.field_18ce = 1;
    dat_33706a.field_18c2 = 0;
    dat_33706a.field_1b12 = 0;
    dat_33706a.field_1b3a = 0;
    dat_33706a.field_1876 = 0;
    dat_33706a.field_187a = 0;
    dat_33706a.field_198e = 0;
    dat_33706a.field_198a = 0;
    dat_33706a.field_1b1e = 0x20000;
    dat_33706a.field_1858 = 0;
    dat_33706a.field_1872 = dat_33706a.field_18d2;
    dat_16dd57 = 640;
    dat_16dd5b = 16;
    sub_113635();
    dat_16dd8f = -1;
    if (dat_16f6fc != 0) {
        sub_1131b2(dat_172964[dat_1745f6].name);
        if (dat_16dd7b != 0) {
            sub_14a29d(dat_164313, dat_160477);
            sub_14a29d(dat_164313, dat_172964[dat_1745f6].name);
            for (i = 0; i < 14; i++)
                dat_16433c[i] = dat_164313[i];
        }
    }
    sub_112d8f();
    flag = dat_16dd7b;
    if (flag != 0)
        sub_129753();
    if (flag == 0 || dat_16f3a4 != 0) {
        sub_129a13(seed);
        if (dat_3354d0 == 1 || dat_3354d0 == 6 || dat_3354d0 == 9)
            dat_33706a.field_1956 = 248;
        else
            dat_33706a.field_1956 = 230;
    }
    sub_13b5d4();
    sub_112d10();
    dat_16ddb3 = dat_33706a.field_1956 == 248;
    sub_126d38();
    sub_112ce8();
    dat_16dcff[0].field_00 = dat_16dcef[0] * 4;
    dat_16dcff[1].field_00 = dat_16dcef[1] * 4;
    dat_16dcff[0].field_04 = 0;
    dat_16dcff[1].field_04 = 0;
    dat_16dcff[2].field_00 = dat_16dcef[2] * 4;
    dat_16dcff[2].field_04 = 0;
    dat_16dcff[3].field_04 = 0;
    dat_16dcff[3].field_00 = dat_16dcef[3] * 4;
    for (i = 0; i < 0xfc0; i++)
        dat_175390[i] = dat_23f1b0[i];
    sub_112a5e();
    sub_1123b8(dat_175390, 288);
    sub_1126f3();
    sub_112857();
    sub_112904();
    dat_33706a.field_1b2a = 0x500;
    dat_33706a.field_1b32 = 0x500;
    dat_33706a.field_1b2e = 0x3a0;
    dat_33706a.field_1b36 = 0x3a0;
    sub_1129b6();
    sub_112282();
    dat_33706a.field_1858 = 0;
    dat_33706a.field_1b1e = 0x20000;
    dat_33706a.field_187e = 1;
    dat_33706a.field_1886 = -0xa000;
    if (dat_16dd73 != 0)
        sub_1145d4();
    else
        sub_1146e1();
    sub_1144c0();
    sub_11451c();
    sub_114578();
    if (dat_16f6fc != 0)
        sub_13fe04();
    sub_12056c();
    sub_13d13e();
}

/* 0x113137: makes up a ten-digit landscape code and pads the prompt around it. */
void sub_113137(void)
{
    int pad;
    int i;

    for (i = 0; i < 14;)
        dat_164313[i++] = ' ';
    for (i = 0; i < 10; i++)
        dat_164313[i] = sub_128021(0, 9) + '0';
    pad = sub_128021(0, 5);
    for (i = 0; i < pad; i++)
        dat_1642f9[36 - pad + i] = ' ';
    dat_1642f9[36 - pad] = 0;
}

/* 0x11319f */
void sub_11319f(void)
{
    int i;

    for (i = 0; i < 14;)
        dat_16433c[i++] = ' ';
}

/* 0x1131b2: looks for a named landscape picture. */
void sub_1131b2(char *name)
{
    sub_14a29d(dat_1fcf90, dat_160482, name);
    strcat(dat_1fcf90, dat_160495);
    if (dat_1727f8 == 0 && sub_116590(dat_1fcf90) != 0)
        dat_16dd7b = 1;
}
