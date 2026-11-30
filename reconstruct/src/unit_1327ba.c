/* WRMS.EXE (Worms, Team17, 1995), code object, 0x1327ba-0x133007: the unit of
 * unit_12a0c2.c goes on here (docs/units.md): a line from the worm that it
 * swings on (the rope, inferred). It runs from (field_19a2, field_19a6) to
 * (field_19aa, field_19ae) as asked for, and has field_1936 for its length
 * and dat_172210 for its angle. Routines that end in jumps into epilogues of
 * earlier files read DIFF alone; 0x1327ba, 0x132993, 0x132ba8 and 0x132e09 are
 * MATCH in the scratch copy that unit_131533.c's header describes. */
/* wcc-flags: -zq -ox -s -5r */
#include <math.h>
#include <stdint.h>
#include <stdlib.h>

#include "worms.h"

/* The angle, 0x800 for a quarter turn, by 2048 times the part of the length
 * that goes down, from -2048 to 2048. */
extern int32_t dat_169caf[4097];
/* The angle, in 1/512 of the table's units, and a copy of it as it first was.
 * 0x1000000 would be a turn. */
extern int32_t dat_172210;
extern int32_t dat_35b8f4;
/* How fast the angle changes. */
extern int32_t dat_17221c;
/* Set to 25 with a new line; what else it is for is not known. */
extern int32_t dat_172214;
/* Cleared with a new line. */
extern int32_t dat_17268c;
/* With it set the arrows across do not push. */
extern int32_t dat_172690;

/* 0x1327ba: makes the line from (field_19a2, field_19a6) to what field_19aa
 * and field_19ae give: field_193a goes to 2. A line under 4 pixels long is let
 * go at once, from the worm's own place. Then, if dat_172210 is 0x17fe00, 32 is
 * taken from dat_17221c. Kept, not matched: MATCH in the joined copy; alone,
 * its last jumps differ. */
void sub_1327ba(void)
{
    int dx, dy, entry;

    dat_17221c = 0;
    dat_33706a.field_193a = 2;
    dat_33706a.field_19b2 = dat_33706a.field_19aa;
    dat_33706a.field_19b6 = dat_33706a.field_19ae;
    sub_1326e5(dat_33706a.field_19a2, dat_33706a.field_19a6,
               dat_33706a.field_19b2, dat_33706a.field_19b6,
               &dat_33706a.field_19c2, &dat_33706a.field_19c6);
    dat_33706a.field_19ba = dat_33706a.field_19a2;
    dat_33706a.field_19be = dat_33706a.field_19a6;
    dx = (dat_33706a.field_19b2 - dat_33706a.field_19a2) / 512;
    dy = (dat_33706a.field_19b6 - dat_33706a.field_19a6) / 512;
    dat_33706a.field_1936 = sqrt(dx * dx + dy * dy);
    if (dat_33706a.field_1936 == 0)
        dat_33706a.field_1936 = 1;
    entry = (dy << 11) / dat_33706a.field_1936 + 0x800;
    dat_172210 = dat_169caf[entry];
    if (dx < 0)
        dat_172210 = 0x1000 - dat_172210;
    else
        dat_172210 += 0x800;
    dat_172210 <<= 9;
    dat_35b8f4 = dat_172210;
    dat_33706a.field_1936 <<= 9;
    dat_172214 = 25;
    dat_17268c = 0;
    dat_172690 = 0;
    if (dat_33706a.field_1936 < 0x800) {
        dat_33706a.field_19a2 = WORM.field_18;
        dat_33706a.field_19a6 = WORM.field_1c;
        dat_33706a.field_19ba = dat_33706a.field_19a2;
        dat_33706a.field_19be = dat_33706a.field_19a6;
        sub_132993();
    }
    if (dat_172210 == 0x17fe00)
        dat_17221c -= 0x20;
}

/* 0x13295e: forgets the line, field_193a and field_193e. */
void sub_13295e(void)
{
    dat_33706a.field_19a2 = 0;
    dat_33706a.field_19a6 = 0;
    dat_33706a.field_19aa = 0;
    dat_33706a.field_19ae = 0;
    dat_33706a.field_19b2 = 0;
    dat_33706a.field_19b6 = 0;
    dat_33706a.field_193a = 0;
    dat_33706a.field_193e = 0;
}

/* 0x132993: lets go: the current worm gets 17/16 of the last step of
 * (field_19a2, field_19a6) from (field_19ba, field_19be) for its speed, is
 * moved 2 pixels down if that point is not solid, has field_30 set to 1 or -1
 * by the sign of its speed across, and field_38 set. A sound if dat_17221c was
 * over 0x2000 either way. The line is forgotten, 0x11a93d sets field_193a
 * again, and the key at 0x342c11 is let go. Kept, not matched: MATCH in the
 * joined copy; alone, its last jump differs. */
void sub_132993(void)
{
    int x, y;

    x = WORM.field_18 / 512;
    y = WORM.field_1c / 512;
    dat_33706a.field_193a = 0;
    WORM.field_10 = (dat_33706a.field_19a2 - dat_33706a.field_19ba) * 272
                    / 256;
    WORM.field_14 = (dat_33706a.field_19a6 - dat_33706a.field_19be) * 272
                    / 256;
    if (!SOLID(x, y + 2))
        WORM.field_1c += 0x400;
    if (WORM.field_10 > 0)
        WORM.field_30 = 1;
    else
        WORM.field_30 = -1;
    WORM.field_38 = 1;
    WORM.field_9c = 0;
    WORM.field_a0 = 0;
    if (abs(dat_17221c) > 0x2000)
        sub_13b472(63, sub_118357(dat_33706a.field_1876), 255,
                   dat_33706a.field_1876);
    dat_33706a.field_19a2 = 0;
    dat_33706a.field_19a6 = 0;
    dat_33706a.field_19aa = 0;
    dat_33706a.field_19ae = 0;
    dat_33706a.field_19b2 = 0;
    dat_33706a.field_19b6 = 0;
    dat_33706a.field_1a6a = 1;
    dat_33706a.field_18fa = 0;
    dat_33706a.field_199e = 0;
    sub_11a93d();
    if (dat_172218 != 0)
        sub_12b4d2();
    dat_172218 = 0;
    dat_342bd8[57] = 0;
}

/* 0x132ba8: the arrows while swinging, with field_1864 0. Either arrow across,
 * with dat_172690 0, changes dat_17221c away from 0, downwards if it is 0: by
 * 0x1000 if it is under 0x200 and (field_19a2, field_19a6) is solid, else by
 * 32. Then, with dat_16dd73 0, it is cut to 232/256 if the angle, taken in 21
 * bits, is between 0x100000 and 0x180000 and it is above 0, or above 0x180000
 * and it is below 0. The test of the angle below 0, which the mask rules out,
 * is the original's. The arrows up and down shorten and lengthen the line, from
 * 4 to 150 pixels. Kept, not matched: MATCH in the joined copy; alone, its
 * jumps out differ. */
void sub_132ba8(void)
{
    int angle, way;

    dat_33706a.field_1864 = 0;
    if ((dat_342bd8[77] != 0 || dat_342bd8[75] != 0) && dat_172690 == 0) {
        if (dat_17221c > 0)
            way = 1;
        else
            way = -1;
        if (abs(dat_17221c) < 0x200
            && SOLID(dat_33706a.field_19a2 / 512,
                     dat_33706a.field_19a6 / 512))
            dat_17221c += way << 12;
        else
            dat_17221c += way << 5;
        if (dat_16dd73 == 0) {
            angle = dat_172210 & 0x1fffff;
            if (angle > 0x100000 && angle < 0x180000 && dat_17221c > 0)
                dat_17221c = dat_17221c * 232 / 256;
            if (angle < 0 || (angle > 0x180000 && dat_17221c < 0))
                dat_17221c = dat_17221c * 232 / 256;
        }
    }
    if (dat_342bd8[72] != 0) {
        dat_33706a.field_1936 -= 0x400;
        if (dat_33706a.field_1936 < 0x800)
            dat_33706a.field_1936 = 0x800;
    }
    if (dat_342bd8[80] != 0) {
        dat_33706a.field_1936 += 0x400;
        if (dat_33706a.field_1936 > 0x12c00)
            dat_33706a.field_1936 = 0x12c00;
    }
}

/* 0x132db2: forgets the line altogether, calls 0x11849f for the current worm
 * and clears field_18ce. */
void sub_132db2(void)
{
    dat_33706a.field_19a2 = 0;
    dat_33706a.field_19a6 = 0;
    dat_33706a.field_19aa = 0;
    dat_33706a.field_19ae = 0;
    dat_33706a.field_19b2 = 0;
    dat_33706a.field_19b6 = 0;
    dat_33706a.field_18fa = 0;
    dat_33706a.field_199e = 0;
    dat_172218 = 0;
    dat_33706a.field_193a = 0;
    dat_33706a.field_193e = 0;
    sub_11849f(dat_33706a.field_1876);
    dat_33706a.field_18ce = 0;
}

/* 0x132e09: whether the landscape is solid at (field_19a2, field_19a6), 4
 * above it, 4 above and 3 to the left, or 4 above and 4 to the right. Kept, not
 * matched: as 0x132993. */
int sub_132e09(void)
{
    int x, y;

    x = dat_33706a.field_19a2 / 512;
    y = dat_33706a.field_19a6 / 512;
    if (SOLID(x, y) || SOLID(x, y - 4) || SOLID(x - 3, y - 4)
        || SOLID(x + 4, y - 4))
        return 1;
    return 0;
}
