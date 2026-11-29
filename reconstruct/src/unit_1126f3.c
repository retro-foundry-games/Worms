/* WRMS.EXE (Worms, Team17, 1995), code object, 0x1126f3-0x112a5e. */
/* wcc-flags: -zq -oax -s -5r */
#include <stdint.h>

extern int32_t dat_165307, dat_16530b;
extern int32_t dat_16dcb3, dat_16dcb7, dat_16dcbf, dat_16dcc3, dat_16dccb;
extern uint8_t dat_175390[];
extern uint8_t dat_1fd530[];
extern uint8_t dat_2430b0[];
extern uint8_t dat_25b2f0[];
extern uint8_t dat_25b300[];
extern uint8_t dat_2684f0[];
extern int32_t dat_335510;
extern int32_t dat_3388c6, dat_3388f4, dat_338914, dat_338918, dat_33891c, dat_338920;
extern int32_t dat_338924, dat_338934, dat_3389e8, dat_338b84, dat_338b90;

extern void sub_11162c(int y);
extern void sub_114f76(int y);
extern void sub_11691b(void);
extern void sub_116a7f(int mode);
extern void sub_1169c7(void);
extern void sub_118053(const uint8_t *src, uint8_t *dst);
extern void sub_11a21b(char *text);
extern void sub_120453(int arg);
extern void sub_1276dd(int y);
extern void sub_14744a(const uint8_t *src, uint8_t *dst);

void sub_112872(const uint8_t *src, uint8_t *dst);
void sub_1128c0(const uint8_t *src, uint8_t *dst);

/* 0x1126f3: slides the 288x14 panel in or out at the top of the screen. */
void sub_1126f3(void)
{
    const uint8_t *src;
    uint8_t *dst;
    int ticks;
    int top;
    int row;
    int x;

    ticks = dat_338b84 - dat_16dcb7;
    if (ticks < 0 || ticks > 50)
        ticks = 0;
    dat_16dcb7 = dat_338b84;
    if (dat_16dcc3 != 0 || dat_16dccb != 0) {
        dat_16dcb3 += ticks;
        if (dat_16dcb3 > 40)
            dat_16dcb3 = 40;
    } else {
        dat_16dcb3 -= ticks;
        if (dat_16dcb3 < 0)
            dat_16dcb3 = 0;
    }
    top = 16 - (dat_16dcb3 + dat_338b90 / 5);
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
        src += 320;
        dst += 320;
    }
}

/* 0x1128c0: the same, 58 bytes a row. */
void sub_1128c0(const uint8_t *src, uint8_t *dst)
{
    int x, y;

    for (y = 0; y < 6; y++) {
        for (x = 0; x < 58; x++)
            dst[x] = src[x];
        src += 320;
        dst += 320;
    }
}

/* 0x112904 */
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
    dat_3388f4 = 16;
    dat_338920 = 16;
    dat_338924 = 16;
    dat_3388c6 = 0;
    dat_338914 = 0;
    dat_338918 = 0;
    dat_33891c = 0;
    dat_338934 = 0;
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
    dat_3389e8 = weapon;
    sub_11a21b(text);
}
