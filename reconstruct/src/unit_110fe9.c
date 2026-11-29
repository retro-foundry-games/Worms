/* WRMS.EXE (Worms, Team17, 1995), code object, 0x110fe9-0x11158f. */
#include <stdint.h>

#include "worms.h"

extern int32_t dat_16dd4b;
extern int32_t dat_1719c0;
extern uint8_t dat_1c8350[];
extern uint8_t dat_201ea0[];
extern uint8_t dat_22c820[];
extern uint8_t dat_22dc10[];

extern void sub_118076(void *sprite, int x, int y, int width, int height);
extern void sub_147572(const uint8_t *src, uint8_t *dst, int width, int height);

void sub_11138d(int n);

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

/* 0x11118a: some values take other registers, mostly in the divisions and the
 * screen offset, and the original ends in a jump to a shared epilogue. */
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

/* 0x11129c: ECX, EBP and EDI take other roles, and the original ends in a jump
 * to the epilogue at 0x1128ba, outside this unit. */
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
