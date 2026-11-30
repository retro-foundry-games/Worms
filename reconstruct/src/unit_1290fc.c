/* WRMS.EXE (Worms, Team17, 1995), code object, 0x1290fc-0x1295a1: the worms
 * and the objects of 0x337182 put on the landscape, its lowest lines cleared,
 * its lowest solid line per column, and a 320-wide picture copied to 324-wide
 * lines with its colours moved, with a part of the palette put aside and back.
 * 0x1290fc, 0x129419, 0x129471 and 0x1294e1 jump into epilogues in
 * unit_128258.c: one translation unit with it (docs/units.md). */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>

#include "worms.h"

/* Per column of the landscape: a line of its surface. */
extern int32_t dat_30b9b0[960];

/* Set the worms apart at random places, not 0, or in a row per side
 * (an option); the number of the objects; and an option under which some of
 * them get -1 in field_1c. */
extern int32_t dat_1719b0, dat_171a3c, dat_171b98;

/* The parts of the palette that 0x129471 and 0x1294e1 put aside: 16 and 48
 * colours of 4 bytes. */
extern uint8_t dat_3590b0[64];
extern uint8_t dat_3590f0[192];

/* 0x128cbe, 0x128fcb and 0x129062 of unit_12871f.c. */
extern void sub_128cbe(int *px, int *py, int below);
extern int sub_128fcb(int x, int y);
extern int sub_129062(int x);

extern int sub_131b8c(int x, int y);

/* 0x1290fc: places the worms of the match's sides. With dat_1719b0 set, each at
 * a place of 0x128cbe's, from above and from below by turns, that is clear of
 * the others, in 513 tries. Else each side's four, 24 columns apart and 128
 * between sides, from column 32, each at the first line 0x129062 gives from the
 * next column on. Sets dat_16f3a4 if one cannot be placed. The loop that is to
 * skip columns by their surface asks for it to be under line 8 and over line
 * 334 at once, and never runs. Only the end differs: the original jumps to the
 * epilogue in 0x128496 (unit_128258.c), with which ours is 2 bytes longer. */
void sub_1290fc(void)
{
    int x, y, i, j, n, below, placed;

    x = 0;
    y = 0;
    below = 0;
    if (dat_1719b0 != 0) {
        for (i = 0; i < dat_16dcd3 * 4; i++) {
            n = 0;
            do {
                sub_128cbe(&x, &y, below);
                below ^= 1;
            } while (sub_128fcb(x << 9, y << 9) && n++ < 512);
            if (n < 512) {
                dat_33706a.field_04d8[i].field_18 = x << 9;
                dat_33706a.field_04d8[i].field_1c = (y - 1) << 9;
                dat_33706a.field_04d8[i].field_20 =
                    dat_33706a.field_04d8[i].field_18;
                dat_33706a.field_04d8[i].field_24 =
                    dat_33706a.field_04d8[i].field_1c;
            } else {
                dat_16f3a4 = 1;
            }
        }
    } else {
        placed = 0;
        x = 32;
        for (i = 0; i < dat_16dcd3 && x < 960; i++) {
            while (dat_30b9b0[x] < 8 && dat_30b9b0[x] > 334 && x < 928)
                x++;
            for (j = 0; j < 4; j++) {
                y = -1;
                while (y < 0 && x < 928) {
                    x++;
                    y = sub_129062(x);
                }
                if (x < 928) {
                    dat_33706a.field_04d8[i * 4 + j].field_18 = x << 9;
                    dat_33706a.field_04d8[i * 4 + j].field_1c = y << 9;
                    placed++;
                }
                x += 24;
            }
            x += 128;
        }
        if (placed < dat_16dcd3 * 4)
            dat_16f3a4 = 1;
    }
}

/* 0x1292a8: places the dat_171a3c objects of field_0118, each 2 lines above a
 * place of 0x128cbe's that is clear of the worms, of what 0x131b8c looks for
 * and of what is solid, in 513 tries; one that cannot be placed gets 0 as its
 * field_00. With dat_171b98 set, one in five gets -1 in field_1c. Only the
 * final jump differs: it goes to the end of 0x1290fc, which does not
 * match. */
void sub_1292a8(void)
{
    int x, y, i, n;

    for (i = 0; i < dat_171a3c; i++) {
        n = 0;
        do {
            sub_128cbe(&x, &y, 0);
            y -= 2;
        } while ((sub_128fcb(x << 9, y << 9) || sub_131b8c(x, y)
                  || SOLID(x, y)) && n++ < 512);
        if (n < 512) {
            dat_33706a.field_0118[i].field_10 = 0;
            dat_33706a.field_0118[i].field_14 = 0;
            dat_33706a.field_0118[i].field_18 = 0;
            dat_33706a.field_0118[i].field_00 = x << 9;
            dat_33706a.field_0118[i].field_20 = 0;
            dat_33706a.field_0118[i].field_04 = y << 9;
            if (dat_171b98 != 0 && sub_128021(0, 4) == 0)
                dat_33706a.field_0118[i].field_1c = -1;
            else
                dat_33706a.field_0118[i].field_1c = 0;
            dat_33706a.field_0118[i].field_24 = 0;
        } else {
            dat_33706a.field_0118[i].field_00 = 0;
        }
    }
}

/* 0x129401: empties the landscape's lines 384 to 399. */
void sub_129401(void)
{
    int i;

    for (i = 384 * 960; i < 400 * 960;)
        dat_2addb0[i++] = 128;
}

/* 0x129419: notes in dat_30b9b0 the first line of each column that is not
 * empty, 0 where the column is. Only the final jump differs: the original's
 * goes to the epilogue in 0x128496 (unit_128258.c). */
void sub_129419(void)
{
    int x, y;

    for (x = 0; x < 960; x++) {
        dat_30b9b0[x] = 0;
        y = 0;
        for (; y < 400; y++) {
            if (dat_2addb0[y * 960 + x] != 128) {
                dat_30b9b0[x] = y;
                y = 400;
            }
        }
    }
}

/* 0x129471: copies a picture of 200 lines of 320 pixels to lines of 324, adding
 * 16 to each pixel and repeating each line's first 4 after it; fills the 56
 * lines after it with the colour at the start of the next to last of its
 * lines; and puts 16 colours of dat_3350b0 aside. Kept, not matched: only the
 * final jump differs, the original's going to the epilogue in 0x12862b; it
 * matches with this file appended to unit_128258.c and unit_12871f.c. */
void sub_129471(const uint8_t *src, uint8_t *dst)
{
    int i, y;
    uint8_t c;
    uint8_t fill;

    for (y = 0; y < 200; y++) {
        for (i = 0; i < 320; i++) {
            c = src[i];
            c += 16;
            dst[i] = c;
        }
        *(int32_t *)(dst + 320) = *(int32_t *)dst;
        src += 320;
        dst += 324;
    }
    dst -= 324;
    fill = dst[-324];
    for (i = 0; i < 56 * 324; i++)
        dst[i] = fill;
    for (i = 0; i < 64;) {
        dat_3590b0[i] = dat_3350b0[i];
        i++;
    }
}

/* 0x1294e1: as 0x129471, for a picture whose pixels of 0 become 128 and the
 * others move by 128; puts 48 colours aside. Kept, not matched: as
 * 0x129471. */
void sub_1294e1(const uint8_t *src, uint8_t *dst)
{
    int i;
    uint8_t c;
    int y;
    uint8_t fill;

    y = 0;
    while (y < 200) {
        for (i = 0; i < 320; i++) {
            c = src[i];
            if (c == 0)
                c = 128;
            else
                c += 128;
            dst[i] = c;
        }
        *(int32_t *)(dst + 320) = *(int32_t *)dst;
        src += 320;
        dst += 324;
        y++;
    }
    dst -= 324;
    fill = dst[-324];
    for (i = 0; i < 56 * 324; i++)
        dst[i] = fill;
    for (i = 0; i < 192;) {
        dat_3590f0[i] = dat_3350b0[i];
        i++;
    }
}

/* 0x129574: puts the colours set aside back into dat_3350b0, from its 17th and
 * its 129th colour. */
void sub_129574(void)
{
    int i;

    for (i = 0; i < 64;) {
        dat_3350b0[64 + i] = dat_3590b0[i];
        i++;
    }
    for (i = 0; i < 192;) {
        dat_3350b0[512 + i] = dat_3590f0[i];
        i++;
    }
}
