/* WRMS.EXE (Worms, Team17, 1995), code object, 0x119612-0x11994a. It follows
 * unit_118b57.c. */
#include <stdint.h>

#include "worms.h"

/* "TEAM 0 HAS GIVEN UP!", whose byte 17 is the team's digit. */
extern char dat_164c0b[];
/* The key of scan code 0x39, inside the keys at 0x342bd8. */
extern uint8_t dat_342c11;

/* As in unit_11041d.c: a point of the 960-wide landscape is solid if its pixel
 * is not 128 or its 2x2 cell has one of the bits in field_1864. */
#define SOLID(x, y)                                                       \
    ((y) > 0 && (uint32_t)(x) < 960 &&                                    \
     ((dat_2addb0[(y) * 960 + (x)] != 128) |                              \
      (dat_196350[(y) / 2][(x) / 2] & dat_33706a.field_1864)))

extern void sub_11a21b(char *text);
extern void sub_11a326(const char *text);

/* 0x119612: aims the view at the current worm, as 0x11862a does, with no
 * bounds. */
void sub_119612(void)
{
    dat_33706a.field_1b2a =
        dat_33706a.field_04d8[dat_33706a.field_1876].field_18 / 512 * 4 - 640;
    dat_33706a.field_1b2e =
        dat_33706a.field_04d8[dat_33706a.field_1876].field_1c / 512 * 4 - 448;
}

/* 0x119661: takes one of the chosen weapon from the team's stock, unless it has
 * none or no end of it. */
void sub_119661(void)
{
    if (dat_33706a.field_1208[dat_33706a.field_187a * 22 + dat_33706a.field_197e] > 0)
        dat_33706a.field_1208[dat_33706a.field_187a * 22 + dat_33706a.field_197e]--;
}

/* 0x11969a: once field_1b12 has run out: with field_1a86 at 1 ends the turn's
 * activity, with 2 takes the current worm's team out (it has given up); a
 * sound either way. Until then it holds the key at 0x342c11 down. It ends in a
 * jump to the epilogue in 0x118413. The original makes one zero from two equal
 * registers and assigns others differently. */
void sub_11969a(void)
{
    int worm;

    if (dat_33706a.field_1b12 == 0) {
        dat_33706a.field_19ce = 1;
        if (dat_33706a.field_1a86 == 1) {
            dat_33706a.field_18ce = 0;
            dat_33706a.field_1b16 = 1;
            dat_33706a.field_1b12 = 50;
            dat_33706a.field_1a8e = 0;
        } else if (dat_33706a.field_1a86 == 2) {
            worm = dat_33706a.field_1876 & ~3;
            dat_33706a.field_18ce = 0;
            dat_33706a.field_1b16 = 1;
            dat_33706a.field_1b12 = 50;
            dat_33706a.field_04d8[worm].field_7c = 1;
            dat_33706a.field_04d8[worm + 1].field_7c = 1;
            dat_33706a.field_04d8[worm + 2].field_7c = 1;
            dat_33706a.field_04d8[worm + 3].field_7c = 1;
            dat_164c0b[17] = dat_33706a.field_1876 / 4 + '1';
            sub_11a326(dat_164c0b);
        }
        sub_13b472(50, sub_118357(dat_33706a.field_1876), 255,
                   dat_33706a.field_1876);
    } else {
        dat_33706a.field_188a = 16;
        dat_33706a.field_1a02 = 0;
        dat_342c11 = 0;
    }
}

/* 0x1197ab: uses up one of the chosen weapon and writes its line again, and
 * shows it unless the stock has no end. */
void sub_1197ab(void)
{
    sub_119661();
    sub_11a21b(dat_33706a.field_1982);
    if (dat_33706a.field_1208[dat_33706a.field_187a * 22 + dat_33706a.field_197e] >= 0)
        sub_11a326(dat_33706a.field_1982);
}

/* 0x1197ed: whether anything of the landscape, the cell map aside (its mask is
 * cleared first), lies on the two diagonals of a 9x9 square at the current
 * worm, shifted by twice its field_30. It ends in a jump to the epilogue in
 * 0x118413. The original walks the square with less spilled strength
 * reduction. */
int sub_1197ed(void)
{
    int found;
    int x, x2, y, end;

    found = 0;
    dat_33706a.field_1864 = 0;
    x = dat_33706a.field_04d8[dat_33706a.field_1876].field_18 / 512 - 4
        + dat_33706a.field_04d8[dat_33706a.field_1876].field_30 * 2;
    if (dat_33706a.field_04d8[dat_33706a.field_1876].field_30 < 0)
        x--;
    y = dat_33706a.field_04d8[dat_33706a.field_1876].field_1c / 512 - 13;
    x2 = x + 9;
    for (end = y + 9; y != end; y++) {
        found |= SOLID(x, y);
        found |= SOLID(x2, y);
        x++;
        x2--;
    }
    return found;
}
