/* WRMS.EXE (Worms, Team17, 1995), code object, 0x11b6b2-0x11bfa1. It follows
 * unit_11aa26.c. */
#include <stdint.h>

#include "worms.h"

extern void sub_12b62c(void);

/* 0x11b6b2: with the right weapon and field_188a at 16, the keys of the up and
 * down arrows (by their scan codes, 0x48 and 0x50) move field_1896 one step
 * within -64 and 64. For weapons 16 and 31 the step then becomes 32, wrapping,
 * with a pause of 8 ticks. Only the jumps to 0x118413's epilogue differ. */
void sub_11b6b2(void)
{
    int turn;

    if (dat_33706a.field_1906 != 0)
        dat_33706a.field_1906--;
    if (dat_33706a.field_1906 == 0 && dat_33706a.field_1926 == 0
        && dat_33706a.field_188a == 16 && dat_33706a.field_18de == 0
        && (WORM.field_48 == 0 || WORM.field_48 == 4 || WORM.field_48 == 36
            || WORM.field_48 == 67 || WORM.field_48 == 11
            || WORM.field_48 == 54 || WORM.field_48 == 16
            || WORM.field_48 == 31 || WORM.field_48 == 39
            || WORM.field_48 == 47 || WORM.field_48 == 43
            || WORM.field_48 == 6 || WORM.field_48 == 56)) {
        turn = 0;
        if (dat_342bd8[0x48] != 0 && dat_33706a.field_1896 < 64) {
            turn = 1;
            dat_33706a.field_18c2 = 1;
            dat_33706a.field_1896++;
            sub_1182c7();
            WORM.field_78 = 1;
        }
        if (dat_342bd8[0x50] != 0 && dat_33706a.field_1896 > -64) {
            dat_33706a.field_18c2 = 1;
            dat_33706a.field_1896--;
            sub_1182c7();
            turn = -1;
            WORM.field_78 = 1;
        }
        if (WORM.field_48 == 16) {
            dat_33706a.field_1906 = 8;
            if (turn > 0) {
                if (dat_33706a.field_1896-- < 32)
                    dat_33706a.field_1896 += 32;
            }
            if (turn < 0) {
                if (dat_33706a.field_1896++ > -32)
                    dat_33706a.field_1896 -= 32;
            }
        } else if (WORM.field_48 == 31) {
            dat_33706a.field_1906 = 8;
            if (turn > 0) {
                if (dat_33706a.field_1896-- < 64)
                    dat_33706a.field_1896 += 32;
            }
            if (turn < 0) {
                if (dat_33706a.field_1896++ > -64)
                    dat_33706a.field_1896 -= 32;
            }
        }
    }
}

/* 0x11b8a1: while field_18da is set, the key of scan code 0x39 sets field_1a66,
 * unless field_1a02 is set. At field_18da 1 it ends what the current worm is
 * doing (inferred): moves it to the animation 41 entries on, or for weapon 20
 * to none, and nudges it as field_1902 says. */
void sub_11b8a1(void)
{
    if (dat_33706a.field_18da == 0)
        return;
    if (dat_342bd8[0x39] != 0 && dat_33706a.field_1a02 == 0)
        dat_33706a.field_1a66 = 1;
    if (dat_33706a.field_18da != 1)
        return;
    WORM.field_78 = 1;
    if (WORM.field_48 == 20) {
        WORM.field_04 = 0;
        WORM.field_00 = 0;
        WORM.field_9c = 0;
        WORM.field_a0 = 0;
    } else {
        WORM.field_04 = WORM.field_04 + 41;
        WORM.field_00 = dat_16e1dc[WORM.field_04].field_00 << 4;
        WORM.field_9c = dat_16e1dc[WORM.field_04].field_0c;
        WORM.field_a0 = dat_16e1dc[WORM.field_04].field_10;
    }
    dat_33706a.field_188a = 16;
    dat_33706a.field_18da = 0;
    dat_33706a.field_18fe = 0;
    dat_33706a.field_18ce = 0;
    dat_33706a.field_1b12 = 50;
    if (dat_33706a.field_1902 != 0) {
        if (WORM.field_48 == 20) {
            WORM.field_1c -= 0x200;
            WORM.field_18 += WORM.field_30 << 10;
        } else if (dat_33706a.field_1902 >= 0) {
            WORM.field_1c -= 0x600;
        }
    }
}

/* 0x11ba43: whether the landscape is solid anywhere on a diagonal of 8 pixels
 * about the point at a quarter of field_18e2 and field_18e6. The original ends
 * in a jump to the epilogue in 0x118413 and multiplies the row each time, where
 * ours strength-reduces it. */
int sub_11ba43(void)
{
    int x, y, end, found;

    x = dat_33706a.field_18e2 / 4 - 2;
    y = dat_33706a.field_18e6 / 4 - 2;
    found = 0;
    for (end = y + 8; y < end && !found; y++, x++) {
        if (y >= 0)
            found = SOLID(x, y);
    }
    return found;
}

/* 0x11bafe: one tick of weapon 22, the teleport: runs the countdowns field_191a
 * and field_191e, and starts it once the team has one in stock, dat_3354e0 is
 * set and the point chosen is clear. The original ends in jumps to the epilogue
 * in 0x118e53, takes the zero for field_18de from the test of dat_3354e8 and
 * assigns its constants to other registers; same length. */
void sub_11bafe(void)
{
    if (dat_33706a.field_191a != 0) {
        if (--dat_33706a.field_191a == 0)
            WORM.field_04 = 23;
        else if (dat_33706a.field_191a == 12)
            sub_13b472(18, sub_118357(dat_33706a.field_1876), 255,
                       dat_33706a.field_1876);
    }
    if (dat_33706a.field_191e != 0 && --dat_33706a.field_191e == 0) {
        WORM.field_04 = 24;
        WORM.field_14 = 0x300;
        dat_33706a.field_18ce = 0;
        dat_33706a.field_1b12 = 1600;
        sub_13b472(18, sub_118357(dat_33706a.field_1876), 255,
                   dat_33706a.field_1876);
    }
    if (dat_33706a.field_19da == 0
        && dat_33706a.field_1208[dat_33706a.field_1876 / 4 * 22
                                 + dat_33706a.field_197e] != 0
        && dat_3354e0 != 0 && dat_3354e8 == 0 && dat_16dd67 == 0
        && WORM.field_48 == 22 && !sub_11ba43()) {
        dat_33706a.field_19da = 1;
        sub_119612();
        sub_118323();
        sub_1182c7();
        dat_33706a.field_189e = 500;
        dat_33706a.field_188a = 17;
        dat_33706a.field_199e = 1;
        dat_33706a.field_18de = 0;
        WORM.field_00 = 0;
        WORM.field_04 = 0;
        WORM.field_84 = 1;
        WORM.field_00 = 0;
        dat_33706a.field_191a = 75;
        sub_119661();
        sub_11a21b(dat_33706a.field_1982);
        sub_11a326(dat_33706a.field_1982);
        sub_13b472(49, sub_118357(dat_33706a.field_1876), 255,
                   dat_33706a.field_1876);
    }
}

/* 0x11bd19: the same for weapon 38, after the countdown field_1922. The original
 * ends in jumps to the epilogue in 0x118e53; registers and the order of stores
 * differ. */
void sub_11bd19(void)
{
    if (dat_33706a.field_1922 != 0 && --dat_33706a.field_1922 == 0) {
        dat_33706a.field_18ce = 0;
        sub_12b62c();
    }
    if (dat_33706a.field_19da == 0 && dat_3354e0 != 0 && dat_3354e8 == 0
        && dat_16dd67 == 0 && WORM.field_48 == 38
        && dat_33706a.field_1208[dat_33706a.field_1876 / 4 * 22
                                 + dat_33706a.field_197e] != 0) {
        dat_33706a.field_19da = 1;
        sub_13b472(66, sub_118357(dat_33706a.field_1876), 255,
                   dat_33706a.field_1876);
        sub_1182c7();
        dat_33706a.field_199e = 1;
        dat_33706a.field_1922 = 1;
        dat_33706a.field_19d6 = 1;
        dat_33706a.field_188a = 16;
        dat_33706a.field_18de = 0;
        dat_33706a.field_189e = 500;
        WORM.field_00 = 0;
        sub_119661();
        sub_11a21b(dat_33706a.field_1982);
        sub_11a326(dat_33706a.field_1982);
        sub_118323();
    }
}

/* 0x11be4d: with weapon 43 and field_18de set, once dat_3354e0 is: takes the
 * point at a quarter of field_18e2 and field_18e6 as the target (inferred). */
void sub_11be4d(void)
{
    if (dat_3354e0 != 0 && dat_3354e8 == 0 && WORM.field_48 == 43
        && dat_33706a.field_18de != 0) {
        sub_119612();
        sub_1182c7();
        dat_33706a.field_188a = 16;
        dat_33706a.field_1932 = 1;
        dat_33706a.field_192a = dat_33706a.field_18e2 / 4;
        dat_33706a.field_192e = dat_33706a.field_18e6 / 4 - 2;
        dat_33706a.field_189e = 500;
        dat_33706a.field_18de = 0;
    }
}

/* 0x11beed: moves a three-way blink on: clears field_60 of every worm, or sets
 * it, or sets it for all but the current worm's team, and waits 12 ticks. */
void sub_11beed(void)
{
    int i, first;

    dat_33706a.field_1a7a = (dat_33706a.field_1a7a + 1) % 3;
    if (dat_33706a.field_1a7a == 0) {
        for (i = 0; i < 16; i++)
            dat_33706a.field_04d8[i].field_60 = 0;
    } else if (dat_33706a.field_1a7a == 1) {
        for (i = 0; i < 16; i++)
            dat_33706a.field_04d8[i].field_60 = 1;
        first = dat_33706a.field_1876 & ~3;
        for (i = first; i < first + 4; i++)
            dat_33706a.field_04d8[i].field_60 = 0;
    } else if (dat_33706a.field_1a7a == 2) {
        for (i = 0; i < 16; i++)
            dat_33706a.field_04d8[i].field_60 = 1;
    }
    dat_33706a.field_1b12 = 12;
}
