/* WRMS.EXE (Worms, Team17, 1995), code object, 0x131533-0x131c49: the unit of
 * unit_12a0c2.c goes on here (docs/units.md): a piece put into the landscape
 * where the pointer is (a girder, inferred), the pictures saved from under
 * field_1154, and two box tests. 0x13182d, 0x131958, 0x131aa2 and 0x131b10 end
 * in jumps into epilogues of earlier routines of the unit, and alone in this
 * file read DIFF. They are MATCH in docs/units.md's scratch copy: the texts of
 * unit_12fd0c.c, unit_1303cb.c, unit_130da9.c, this file, unit_131c49.c and
 * unit_1327ba.c, after their includes, appended to unit_12a0c2.c, with
 * 0x12fd0c, 0x12fdeb, 0x1304ea, 0x130989, 0x130fef and 0x13131b left out and
 * <math.h> included. */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>
#include <stdlib.h>

#include "worms.h"

/* 40 bytes; 4 at 0x17225c: the pieces. The picture is in the sheets from 736
 * on. The offsets, in pixels, are added to the pointer's place. */
typedef struct {
    int32_t src_x, src_y;
    int32_t width, height;
    int32_t second_x, second_y;         /* of the second of two from the first */
    int32_t one_x, one_y;               /* of one alone */
    int32_t first_x, first_y;           /* of the first of two */
} piece_t;
STATIC_ASSERT(piece_t_size, sizeof(piece_t) == 0x28);
extern piece_t dat_17225c[4];
/* 0x172300: set while the key at 0x342c11 is down and 0x13182d acts on it;
 * keeps the sound of a refusal from being repeated. */
extern int32_t dat_172300;
/* 0x172304: set while dat_3354e0 stays as it was when it turned the piece. */
extern int32_t dat_172304;
/* 0x35b5d0: what lay under each of field_1154, 13 by 12. */
extern uint8_t dat_35b5d0[5][12][13];

/* 0x131533: if piece n would touch nothing (0x13131b) at one_x, one_y from
 * (x, y), puts it into the landscape, at (field_18e2, field_18e6) over 4
 * without that offset; else makes a sound twice, unless dat_172300 is set. */
void sub_131533(int n, int picture, int x, int y)
{
    int place_x, place_y;

    x += dat_17225c[n].one_x;
    y += dat_17225c[n].one_y;
    if (!sub_13131b(dat_17225c[n].width, dat_17225c[n].height, picture, x, y)) {
        sub_13b472(53, sub_1183b9(x << 9), 255,
                   dat_33706a.field_1876);
        dat_33706a.field_199e = 1;
        dat_33706a.field_18de = 0;
        dat_33706a.field_18ce = 0;
        dat_33706a.field_1b12 = 50;
        dat_33706a.field_19ce = 1;
        dat_33706a.field_197a = 0;
        place_x = dat_33706a.field_18e2 / 4;
        place_y = dat_33706a.field_18e6 / 4;
        sub_12808b(dat_201db0[736], dat_17225c[n].src_x, dat_17225c[n].src_y,
                   dat_17225c[n].width, dat_17225c[n].height, dat_2addb0,
                   place_x, place_y, 320, 960, 400, 0);
        sub_119661();
    } else if (dat_172300 == 0) {
        sub_13b472(30, sub_118357(dat_33706a.field_1876), 255,
                   dat_33706a.field_1876);
        sub_13b472(30, sub_118357(dat_33706a.field_1876), 255,
                   dat_33706a.field_1876);
    }
}

/* 0x131677: the same for two of piece n, the first at first_x, first_y from
 * (x, y) and the second at second_x, second_y from the first; both must touch
 * nothing. They are put, by 0x13148f, at those offsets from (field_18e2,
 * field_18e6) over 4. Kept, not matched: differs only in ending in an epilogue
 * of its own, where the original jumps to the one at 0x12f6bc, in 0x12f62b,
 * which does not match. */
void sub_131677(int n, int picture, int x, int y)
{
    int touching;

    x += dat_17225c[n].first_x;
    y += dat_17225c[n].first_y;
    touching = sub_13131b(dat_17225c[n].width, dat_17225c[n].height, picture,
                          x, y);
    x += dat_17225c[n].second_x;
    y += dat_17225c[n].second_y;
    if (!(sub_13131b(dat_17225c[n].width, dat_17225c[n].height, picture, x, y)
          + touching)) {
        sub_13b472(53, sub_1183b9(x << 9), 255, dat_33706a.field_1876);
        dat_33706a.field_199e = 1;
        dat_33706a.field_18de = 0;
        dat_33706a.field_18ce = 0;
        dat_33706a.field_1b12 = 50;
        dat_33706a.field_19ce = 1;
        dat_33706a.field_197a = 0;
        x = dat_33706a.field_18e2 / 4;
        y = dat_33706a.field_18e6 / 4;
        x += dat_17225c[n].first_x;
        y += dat_17225c[n].first_y;
        sub_13148f(dat_201db0[736], dat_17225c[n].src_x, dat_17225c[n].src_y,
                   dat_17225c[n].width, dat_17225c[n].height, dat_2addb0,
                   x, y);
        x += dat_17225c[n].second_x;
        y += dat_17225c[n].second_y;
        sub_13148f(dat_201db0[736], dat_17225c[n].src_x, dat_17225c[n].src_y,
                   dat_17225c[n].width, dat_17225c[n].height, dat_2addb0,
                   x, y);
        sub_119661();
    } else if (dat_172300 == 0) {
        sub_13b472(30, sub_118357(dat_33706a.field_1876), 255,
                   dat_33706a.field_1876);
        sub_13b472(30, sub_118357(dat_33706a.field_1876), 255,
                   dat_33706a.field_1876);
    }
}

/* 0x13182d: the tick while field_197a is set and the current team has of
 * weapon field_197e. With dat_3354e0 other than 0 and than dat_3354e8,
 * field_1976 goes to the next of 8, once until dat_3354e0 has been 0 again: the
 * low 2 bits are the piece, and from 4 on two of it are placed. While the key
 * at 0x342c11 is down it tries to place them. Kept, not matched: MATCH in the
 * joined copy; alone, its jumps out differ. */
void sub_13182d(void)
{
    int n, picture, x, y;

    if (dat_33706a.field_197a != 0
        && dat_33706a.field_1208[dat_33706a.field_187a * 22
                                 + dat_33706a.field_197e] != 0) {
        if (dat_3354e0 != 0 && dat_3354e0 != dat_3354e8 && dat_172304 == 0) {
            dat_33706a.field_1976 = (dat_33706a.field_1976 + 1) % 8;
            dat_172304 = 1;
        }
        if (dat_3354e0 == 0)
            dat_172304 = 0;
        n = dat_33706a.field_1976 % 4;
        picture = dat_17225c[n].src_y * 320 + dat_17225c[n].src_x;
        x = dat_33706a.field_18e2 / 4;
        y = dat_33706a.field_18e6 / 4;
        if (dat_342bd8[57] != 0) {
            if (dat_33706a.field_1976 < 4)
                sub_131533(n, picture, x, y);
            else
                sub_131677(n, picture, x, y);
            dat_172300 = 1;
        } else {
            dat_172300 = 0;
        }
    }
}

/* 0x131958: under the conditions of 0x13182d, draws the piece, or the two of
 * them, at its offsets from (field_18e2, field_18e6) over 4. Kept, not matched:
 * as 0x13182d. */
void sub_131958(void)
{
    int n, x, y;

    n = dat_33706a.field_1976 % 4;
    if (dat_33706a.field_197a != 0
        && dat_33706a.field_1208[dat_33706a.field_187a * 22
                                 + dat_33706a.field_197e] != 0) {
        x = dat_33706a.field_18e2 / 4;
        y = dat_33706a.field_18e6 / 4;
        if (dat_33706a.field_1976 >= 4) {
            x += dat_17225c[n].first_x;
            y += dat_17225c[n].first_y;
        } else {
            x += dat_17225c[n].one_x;
            y += dat_17225c[n].one_y;
        }
        sub_118076(dat_201db0[736 + dat_17225c[n].src_y] + dat_17225c[n].src_x,
                   x, y, dat_17225c[n].width, dat_17225c[n].height);
        if (dat_33706a.field_1976 >= 4)
            sub_118076(dat_201db0[736 + dat_17225c[n].src_y]
                           + dat_17225c[n].src_x,
                       x + dat_17225c[n].second_x,
                       y + dat_17225c[n].second_y,
                       dat_17225c[n].width, dat_17225c[n].height);
    }
}

/* 0x131aa2: saves the 13 by 12 of the landscape at field_18 of entry n of
 * field_1154. Kept, not matched: as 0x13182d. */
void sub_131aa2(int n)
{
    int row, column;
    const uint8_t *from;
    uint8_t *to;

    from = dat_2addb0 + dat_33706a.field_1154[n].field_18;
    to = dat_35b5d0[n][0];
    for (row = 0; row < 12; row++) {
        for (column = 0; column < 13; column++)
            to[column] = from[column];
        from += 960;
        to += 13;
    }
}

/* 0x131b10: puts them back, and, with dat_16dd6f set, draws them there by
 * 0x12a65c as well, before the copy. Kept, not matched: as 0x13182d. */
void sub_131b10(int n)
{
    uint8_t *to;
    const uint8_t *from;
    int row, column;

    to = dat_2addb0 + dat_33706a.field_1154[n].field_18;
    from = dat_35b5d0[n][0];
    if (dat_16dd6f != 0)
        sub_12a65c(from, to, 13, 12, 13, 960);
    for (row = 0; row < 12; row++) {
        for (column = 0; column < 13; column++)
            to[column] = from[column];
        to += 960;
        from += 13;
    }
}

/* 0x131b8c: whether one of the 24 of field_0118 is within 23 pixels of (x, y)
 * both ways. Neither whether an entry is in use is looked at. */
int sub_131b8c(int x, int y)
{
    int i, found;

    found = 0;
    for (i = 0; i < 24; i++)
        if (abs(dat_33706a.field_0118[i].field_00 / 512 - x) < 24
            && abs(dat_33706a.field_0118[i].field_04 / 512 - y) < 24)
            found = 1;
    return found;
}

/* 0x131bed: the same for the 5 of field_1154. */
int sub_131bed(int x, int y)
{
    int i, found;

    found = 0;
    for (i = 0; i < 5; i++)
        if (abs(dat_33706a.field_1154[i].field_00 / 512 - x) < 24
            && abs(dat_33706a.field_1154[i].field_04 / 512 - y) < 24)
            found = 1;
    return found;
}
