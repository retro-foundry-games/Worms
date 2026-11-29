/* WRMS.EXE (Worms, Team17, 1995), code object, 0x111dc5-0x1126f3. */
/* wcc-flags: -zq -oax -s -5r */
#include <stdint.h>

#include "worms.h"

/* A bar to redraw: how much of its 133 pixels is filled, and where. */
typedef struct {
    int32_t width;
    int32_t pitch;
    uint8_t *dst;
} bar_t;
STATIC_ASSERT(bar_t_size, sizeof(bar_t) == 0x0c);

extern int32_t dat_16dcd3;
/* Per team: the value shown and the value it moves to. */
extern int32_t dat_16f378, dat_16f37c;
extern bar_t dat_174f00[6];
extern uint8_t dat_201db0[784][320];
extern uint8_t dat_23f24b[], dat_240170[], dat_240290[], dat_241130[], dat_2411cb[];
extern uint8_t dat_241910[], dat_2419ab[], dat_2420f0[], dat_242210[], dat_2428d0[];
extern uint8_t dat_2429f0[];
extern uint8_t dat_26edf0[784][320];

extern int sub_135992(int low, int high);

void sub_111ea0(const uint8_t *src, uint8_t *dst, int width, int height, int pitch);
void sub_11250a(int start, int split, int left, int right, const uint8_t *src, uint8_t *dst);

/* 0x111dc5: the body agrees; the original jumps to the epilogue at 0x1128ba. */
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
 * slots differ, and the original jumps to the epilogue at 0x11190f. */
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
 * register allocation differ; the original epilogue is at 0x111478. */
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
 * Total/clamp registers differ (including an extra EBP save), and the original
 * jumps to the epilogue at 0x111478. */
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

/* 0x1123b8: the body agrees; the original jumps to the epilogue at 0x1128ba. */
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

/* 0x1125a1: the body agrees; the original jumps to the epilogue at 0x1128ba. */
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

/* 0x11267e: mirrors 784 rows of twenty 16-pixel cells, cell by cell. Row/cell
 * temporaries and bounds differ, and the original epilogue is at 0x111587. */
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
