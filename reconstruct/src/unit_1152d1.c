/* WRMS.EXE (Worms, Team17, 1995), code object, 0x1152d1-0x115b19. In the same
 * translation unit as unit_11041d.c (docs/units.md). The code map lists none
 * of 0x115477, 0x115502, 0x115591, 0x115a95 and 0x115ab4: until bytematch.py's
 * UNLISTED does, 0x1152d1 reads as LENGTH and the others as unchecked. With
 * them listed, 0x1152d1, 0x115477, 0x115591 and 0x115a95 are MATCH. */
#include <math.h>
#include <stdint.h>
#include <stdlib.h>

#include "worms.h"

/* File names, in the data object. */
extern char dat_160503[], dat_160519[], dat_16052f[], dat_160543[], dat_160557[];
extern char dat_16056b[];
extern int32_t dat_16ddab;
extern int32_t dat_171a44, dat_171cd4, dat_171cdc, dat_172250;
extern uint8_t *dat_172929;
/* The squares of 0 to 255. */
extern int32_t dat_174b00[256];
extern uint8_t dat_243150[], dat_267870[], dat_268ef0[], dat_269cb0[];
extern int32_t dat_3435e4;
extern uint8_t dat_3575bc[0x400];

extern void sub_117cb7(void);
extern void sub_117de8(void);
extern void sub_1180c2(void);
extern void sub_1169a1(void);
extern void sub_118053(const uint8_t *src, uint8_t *dst);
extern void sub_120435(void);
extern void sub_120593(void);
extern void sub_127f59(void);
extern void sub_12e692(void);
extern void sub_133793(void);
extern void sub_146e84(const uint8_t *src, uint8_t *dst);
extern void sub_1471a7(const uint8_t *src, uint8_t *dst);
/* Copies to the four planes of unchained video memory. */
extern void sub_14748d(const uint8_t *src, uint8_t *dst, int count);
extern void sub_14761f(const uint8_t *src, uint8_t *dst);

void sub_115477(int wait, const uint8_t *src);

/* 0x1152d1: draws a frame and puts it on the screen. */
void sub_1152d1(void)
{
    dat_16ddab = 1;
    sub_117de8();
    sub_11524c();
    sub_12e692();
    sub_1180c2();
    if (dat_33706a.field_199e == 0 && dat_16dcc3 == 0 && dat_17206b >= 0)
        sub_11118a();
    sub_111fc8();
    sub_114a32();
    sub_114c24();
    sub_133793();
    sub_1126f3();
    if (dat_172929 == 0) {
        if (dat_3354e4 != 2 && dat_16dcc3 == 0 && dat_16dd47 == 0)
            sub_14761f(dat_1c5150 + dat_33550c / 512 * 640, dat_267870);
    } else {
        sub_14761f(dat_172929, dat_267870);
    }
    if (dat_16dccb != 0 && dat_16dcc3 == 0)
        sub_1150fc();
    sub_113f55();
    sub_1151c1();
    sub_127f59();
    sub_11115c();
    if (dat_16f390 != 0)
        sub_113c99();
    sub_120593();
    if (dat_335510 != 0) {
        sub_1125a1(dat_243150, dat_25b2f0);
        sub_14748d(dat_268ef0, (uint8_t *)(dat_335514 + 0xa3700), 240);
        sub_111dc5(dat_2430b0, dat_25b2f0);
        sub_14748d(dat_269cb0, (uint8_t *)(dat_335514 + 0xa3a70), 240);
        sub_1471a7(dat_25b2f0, (uint8_t *)(dat_335514 + 0xa0000));
        sub_1169a1();
    } else {
        sub_1125a1(dat_243150, (uint8_t *)0xa0000);
        sub_111dc5(dat_2430b0, (uint8_t *)0xa0000);
        sub_146e84(dat_25b2f0, (uint8_t *)0xa0000);
    }
    dat_16ddab = 0;
}

/* 0x115477: shows a picture and fades it in; with `wait`, holds it and fades
 * it out again. */
void sub_115477(int wait, const uint8_t *src)
{
    int i;

    if (dat_335510 != 0) {
        sub_1471a7(src, (uint8_t *)0xa0000);
        sub_1471a7(src, (uint8_t *)0xa4000);
        sub_1471a7(src, (uint8_t *)0xa8000);
        sub_1471a7(src, (uint8_t *)0xac000);
    } else {
        sub_118053(src, (uint8_t *)0xa0000);
    }
    dat_171cdc = 0x100;
    sub_120718(255);
    if (wait != 0) {
        for (i = 0; i < 150; i++)
            sub_120435();
        dat_171cdc = 0x100;
        sub_120718(0);
    }
}

/* 0x115502: shows the loading screen. The second fill and the final stores take
 * other registers, and the original ends in the shared epilogue at 0x111479. */
void sub_115502(void)
{
    int i;

    sub_11666b(dat_160503, dat_25b2f0);
    sub_11666b(dat_160519, dat_3350b0);
    for (i = 0; i < 0x400;)
        dat_3575bc[i++] = 0;
    dat_171cd4 = 0;
    sub_115477(0, dat_25b2f0);
    dat_171cdc = 0x100;
    for (i = 0; i < 0x2c0; i++) {
        dat_3575bc[i] = 0;
        dat_3350b0[i] = 0;
    }
    dat_171cdc = 0xb0;
    dat_171cd4 = 0;
    dat_16ddaf = 1;
}

/* 0x115591: the two logos. */
void sub_115591(void)
{
    sub_11666b(dat_16052f, dat_25b2f0);
    sub_11666b(dat_160543, dat_3350b0);
    sub_115477(1, dat_25b2f0);
    sub_11666b(dat_160557, dat_25b2f0);
    sub_11666b(dat_16056b, dat_3350b0);
    sub_115477(1, dat_25b2f0);
}

/* 0x1155ee */
void sub_1155ee(void)
{
    int i;

    for (i = 0; i < 25; i++)
        sub_120435();
    for (i = 0; i < 0x400;)
        dat_3575bc[i++] = 0;
    dat_33706a.field_1b1a = 0;
    dat_3435e4 = 0;
}

/* 0x11561e: moves the pointer, or scrolls by it. The original's exits jump to
 * the shared epilogue at 0x1128ba. */
void sub_11561e(void)
{
    if (dat_16dd67 != 0) {
        dat_16dd57 += dat_3354f4 - dat_335504;
        dat_16dd5b += dat_3354f0 - dat_335508;
    }
    if (dat_33706a.field_18de == 0 || dat_33706a.field_199e != 0)
        return;
    dat_33706a.field_18e2 += (dat_3354f4 - dat_335504) * 4;
    dat_33706a.field_18e6 += (dat_3354f0 - dat_335508) * 4;
    if (dat_33706a.field_18e2 < 0)
        dat_33706a.field_18e2 = 0;
    if (dat_33706a.field_18e2 > 0xed4)
        dat_33706a.field_18e2 = 0xed4;
    if (dat_33706a.field_18e6 < 0x20)
        dat_33706a.field_18e6 = 0x20;
    if (dat_33706a.field_18e6 > 0x600)
        dat_33706a.field_18e6 = 0x600;
    if (dat_33706a.field_197a == 0)
        return;
    if (dat_33706a.field_18e6 < 0xa8)
        dat_33706a.field_18e6 = 0xa8;
    if (dat_33706a.field_18e2 - dat_33706a.field_1b2a > 0x480)
        dat_33706a.field_1b2a = dat_33706a.field_18e2 - 0x480;
    if (dat_33706a.field_18e2 - dat_33706a.field_1b2a < 0x80)
        dat_33706a.field_1b2a = dat_33706a.field_18e2 - 0x80;
    if (dat_33706a.field_18e6 - dat_33706a.field_1b2e > 0x220)
        dat_33706a.field_1b2e = dat_33706a.field_18e6 - 0x220;
    if (dat_33706a.field_18e6 - dat_33706a.field_1b2e < 0x80)
        dat_33706a.field_1b2e = dat_33706a.field_18e6 - 0x80;
}

/* Widens the box to take in the point. */
#define BOUND(x, y)                                                       \
    {                                                                     \
        if (left > (x))                                                   \
            left = (x);                                                   \
        if (right < (x))                                                  \
            right = (x);                                                  \
        if (top > (y))                                                    \
            top = (y);                                                    \
        if (bottom < (y))                                                 \
            bottom = (y);                                                 \
    }

/* 0x1157b1: once the mouse has been still for a while, points the view at the
 * middle of what is moving. The four bounds take other registers, ours reduces
 * the one-element loop to a constant offset where the original multiplies the
 * index at each access, and the original exits through 0x111478. */
void sub_1157b1(void)
{
    int left, right, top, bottom;
    int i;
    int moving;

    left = 0x78000;
    top = 0x32000;
    right = 0;
    bottom = 0;
    if (dat_16dcc3 != 0 || dat_16dccb != 0)
        return;
    if (abs((dat_335504 - dat_3354f4) * 8) > 0x40
        || abs((dat_335508 - dat_3354f0) * 8) > 0x40)
        dat_172250 = 100;
    if (dat_172250 != 0)
        dat_172250--;
    if (dat_171a44 == 0 || dat_172250 != 0)
        return;
    for (i = 0; i < 16; i++) {
        moving = dat_33706a.field_04d8[i].field_10 != 0
            || abs(dat_33706a.field_04d8[i].field_14) > 0x100
            || dat_33706a.field_04d8[i].field_38 != 0
            || dat_33706a.field_04d8[i].field_04 == 10;
        if (dat_33706a.field_04d8[i].field_18 != 0 && moving)
            BOUND(dat_33706a.field_04d8[i].field_18, dat_33706a.field_04d8[i].field_1c)
    }
    for (i = 0; i < 1; i++) {
        if (dat_33706a.field_1768[i].field_00 != 0)
            BOUND(dat_33706a.field_1768[i].field_00, dat_33706a.field_1768[i].field_04)
    }
    for (i = 0; i < 24; i++) {
        if (dat_33706a.field_0118[i].field_00 != 0) {
            moving = (abs(dat_33706a.field_0118[i].field_10) & ~0x1ff) != 0
                || (abs(dat_33706a.field_0118[i].field_14) & ~0x1ff) != 0;
            if (moving || dat_33706a.field_0118[i].field_24 > 0) {
                if (dat_33706a.field_0118[i].field_24 == 0)
                    dat_33706a.field_0118[i].field_24 = 7;
                BOUND(dat_33706a.field_0118[i].field_00, dat_33706a.field_0118[i].field_04)
            }
        }
    }
    for (i = 0; i < 10; i++) {
        moving = (abs(dat_33706a.field_0000[i].field_08) & ~0xff) != 0
            || (abs(dat_33706a.field_0000[i].field_0c) & ~0xff) != 0;
        if (dat_33706a.field_0000[i].field_00 != 0 && moving)
            BOUND(dat_33706a.field_0000[i].field_00, dat_33706a.field_0000[i].field_04)
    }
    if (left > right || top > bottom)
        return;
    dat_33706a.field_1b2a = (left + right) / 2 / 512 * 4 - 0x280;
    dat_33706a.field_1b2e = (top + bottom) / 2 / 512 * 4 - 0x1a0;
}

/* 0x115a95: fills the table of squares. */
void sub_115a95(void)
{
    int i;

    for (i = 0; i < 256; i++)
        dat_174b00[i] = i * i;
}

/* 0x115ab4: the square root of the magnitude, by search up to 0x10000. The
 * search takes other registers, and the original ends in the shared epilogue at
 * 0x111475. */
int sub_115ab4(int value)
{
    int result;
    int n, step;
    int i;

    value = abs(value);
    n = 0x80;
    step = 0x80;
    if (value > 0x10000) {
        result = sqrt(value);
    } else {
        for (i = 0; i < 7; i++) {
            step /= 2;
            if (value < dat_174b00[n])
                n -= step;
            else
                n += step;
        }
        result = n;
    }
    return result;
}
