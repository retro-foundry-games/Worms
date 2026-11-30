/* WRMS.EXE (Worms, Team17, 1995), code object, 0x133f4e-0x134f12: the unit of
 * unit_12a0c2.c goes on here (docs/units.md): the rest of what moves the entry
 * of field_1768, and what starts the line of unit_1327ba.c in a second way,
 * with field_193e 2, after a long enough fall. Routines that end in jumps into
 * epilogues of earlier files read DIFF alone: 0x1345ae, 0x1348c4, 0x134a2f and
 * 0x134b2e. In the scratch copy that docs/units.md describes, this file
 * appended after unit_1327ba.c and unit_133007.c, no match is lost, 0x1348c4,
 * 0x134a2f and 0x134b2e match, and 0x1345ae differs in the distances of its
 * jumps only. */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>
#include <stdlib.h>

#include "worms.h"

/* A word 0x134e5c sets by the picture it chooses. */
extern int32_t dat_16e818;

void sub_1348c4(int fall);

/* 0x133f4e: a tick of the entry of field_1768 at (x, y), in pixels, after
 * 0x133b27. Solid 4 above, it is turned downwards, to 2/3 of its speed if that
 * is over 0x200, and put at the height it had, 2 lower if that is free. With
 * field_14 0 it walks field_10 pixels, turning back where it would hit
 * something 3 above, and follows the ground: up while it is in it, else down
 * up to 3 pixels. Else it flies, and hitting something 4 above turns it back,
 * at half its speed if that was over 0x100. field_1b02, set to 4 by a turn,
 * keeps the next one off for 4 ticks. Differs: 1636 bytes for 1632. Ours has i
 * and a cell's column in each other's stack slots, adds up the cells'
 * addresses in another order in several SOLID tests, and uses other registers
 * around the two loops that follow the ground. */
void sub_133f4e(int x, int y)
{
    int n, i = 0;

    if (SOLID(x, y - 4)) {
        if (dat_33706a.field_1768[i].field_0c < 0) {
            dat_33706a.field_1768[i].field_0c =
                -dat_33706a.field_1768[i].field_0c;
            if (abs(dat_33706a.field_1768[i].field_0c) > 0x200)
                dat_33706a.field_1768[i].field_0c =
                    dat_33706a.field_1768[i].field_0c * 2 / 3;
        }
        y = dat_33706a.field_1768[i].field_1c / 512;
        if (!SOLID(x, y + 2))
            y += 2;
        dat_33706a.field_1768[i].field_04 = y << 9;
        dat_33706a.field_1768[i].field_1c = y << 9;
    }
    if (dat_33706a.field_1768[i].field_14 == 0) {
        dat_33706a.field_1768[i].field_24 =
            (dat_33706a.field_1768[i].field_24 + 4) % 48;
        dat_33706a.field_1768[i].field_00 +=
            dat_33706a.field_1768[i].field_10 << 9;
        if (SOLID(x, y - 3)
            || SOLID(x + dat_33706a.field_1768[i].field_10, y - 3)) {
            if (dat_33706a.field_1b02 == 0) {
                dat_33706a.field_1b02 = 4;
                dat_33706a.field_1768[i].field_10 =
                    -dat_33706a.field_1768[i].field_10;
            }
            dat_33706a.field_1768[i].field_00 =
                dat_33706a.field_1768[i].field_18;
            dat_33706a.field_1768[i].field_04 =
                dat_33706a.field_1768[i].field_1c;
            y = dat_33706a.field_1768[i].field_1c / 512;
        }
        if (SOLID(x, y)) {
            while (SOLID(x, y))
                y--;
        } else {
            n = 0;
            while (!SOLID(x, y) && ++n < 3)
                y++;
            y--;
        }
        dat_33706a.field_1768[i].field_04 = y << 9;
    } else {
        if (dat_33706a.field_1768[i].field_0c < 0)
            dat_33706a.field_1768[i].field_24 = 16;
        else
            dat_33706a.field_1768[i].field_24 = 32;
        if (SOLID(x, y - 4)
            || SOLID(x + dat_33706a.field_1768[i].field_10, y - 4)) {
            if (dat_33706a.field_1b02 == 0) {
                dat_33706a.field_1b02 = 4;
                dat_33706a.field_1768[i].field_08 =
                    -dat_33706a.field_1768[i].field_08;
                if (abs(dat_33706a.field_1768[i].field_08) > 0x100)
                    dat_33706a.field_1768[i].field_08 /= 2;
            }
            dat_33706a.field_1768[i].field_00 =
                dat_33706a.field_1768[i].field_18;
        }
    }
    if (dat_33706a.field_1b02 != 0)
        dat_33706a.field_1b02--;
}

/* 0x1345ae: the tick of the entry of field_1768, if its x is not 0: it moves,
 * under gravity from field_1952, and is put to the ground by 0x133b27 and
 * 0x133f4e; its picture follows its way. With the key at 0x342c11, in its first
 * 4 ticks, it is put in anew by 0x1339da, and field_1b0a, 4 more each time,
 * between 100 and 292 sets its frame. It goes off when field_20, one less each
 * tick, is 0, or on the key once field_20 is 484 or less: a blast of 150 and
 * twice the current worm's field_70 if its team's field_0f98 has field_08 set,
 * else of 75 and field_70. It is gone, too, left or right of the landscape or
 * below line 386, there with a splash. Kept, not matched: its returns are the
 * original's jumps to 0x12e787. Alone ours has an epilogue of its own (712
 * bytes for 715); in the joined copy only the distances of the four jumps
 * differ, which reach the same place in 0x12e692. */
void sub_1345ae(void)
{
    int y, x, way, i = 0;

    if (dat_33706a.field_1768[i].field_00 == 0)
        return;
    dat_33706a.field_1b12 = 50;
    way = dat_33706a.field_1768[i].field_10;
    dat_33706a.field_1768[i].field_20--;
    if (dat_33706a.field_1b06 != 0)
        dat_33706a.field_1b06--;
    dat_33706a.field_1768[i].field_18 = dat_33706a.field_1768[i].field_00;
    dat_33706a.field_1768[i].field_1c = dat_33706a.field_1768[i].field_04;
    dat_33706a.field_1768[i].field_00 += dat_33706a.field_1768[i].field_08;
    dat_33706a.field_1768[i].field_04 += dat_33706a.field_1768[i].field_0c;
    dat_33706a.field_1768[i].field_0c += dat_33706a.field_1952;
    x = dat_33706a.field_1768[i].field_00 / 512;
    y = dat_33706a.field_1768[i].field_04 / 512;
    sub_133b27(x, y, dat_33706a.field_1768[i].field_10 * 30,
               dat_33706a.field_1768[i].field_0c);
    sub_133f4e(x, y);
    if (dat_342bd8[57] != 0 && dat_33706a.field_1768[i].field_20 > 496) {
        sub_1339da();
        dat_33706a.field_1b0a += 4;
        if (dat_33706a.field_1b0a > 100 && dat_33706a.field_1b0a < 292)
            dat_33706a.field_1768[i].field_24 =
                dat_33706a.field_1b0a + 0x71c;
    }
    if (way > 0)
        dat_33706a.field_1768[i].field_28 =
            dat_201db0[756] + 112
            + dat_33706a.field_1768[i].field_24 / 16 * 16;
    else
        dat_33706a.field_1768[i].field_28 =
            dat_26edf0[756] + 112
            + dat_33706a.field_1768[i].field_24 / 16 * 16;
    if (dat_33706a.field_1768[i].field_20 == 0
        || (dat_342bd8[57] != 0
            && dat_33706a.field_1768[i].field_20 <= 484)) {
        if (dat_33706a.field_0f98[dat_33706a.field_1876 / 4].field_08 != 0)
            sub_12b335(dat_33706a.field_1768[i].field_00 - 0x1800,
                       dat_33706a.field_1768[i].field_04 - 0x3000, 150,
                       WORM.field_70 * 2, 0);
        else
            sub_12b335(dat_33706a.field_1768[i].field_00 - 0x1800,
                       dat_33706a.field_1768[i].field_04 - 0x3000, 75,
                       WORM.field_70, 0);
        dat_33706a.field_1768[i].field_00 = 0;
    }
    if ((uint32_t)x > 960 || y > 386) {
        dat_33706a.field_1768[i].field_00 = 0;
        if (y > 386)
            sub_129e61(x << 9, 128);
    }
}

/* 0x134879: draws the entry of field_1768, if its x is not 0. */
void sub_134879(void)
{
    if (dat_33706a.field_1768[0].field_00 != 0)
        sub_118076(dat_33706a.field_1768[0].field_28,
                   dat_33706a.field_1768[0].field_00 / 512 - 8,
                   dat_33706a.field_1768[0].field_04 / 512 - 5, 16, 6);
}

/* 0x1348c4: puts the line of unit_1327ba.c at the current worm, 2 below it,
 * with field_193e 2: it points down, a little to the side by the way the worm
 * faces, and is to be as long as the fall, up to 150, less 24, from 2. The worm
 * loses its picture, field_00 0, and 250 are taken from field_1872, down to
 * 0. Kept, not matched: alone only the distance of its last jump differs; it
 * reads MATCH in the joined copy. */
void sub_1348c4(int fall)
{
    dat_33706a.field_19aa = WORM.field_18;
    dat_1726b8 = WORM.field_30 * 3;
    dat_33706a.field_19ae = WORM.field_1c + 0x400;
    dat_33706a.field_19a2 = dat_33706a.field_19aa;
    dat_33706a.field_19a6 = dat_33706a.field_19ae;
    dat_33706a.field_19ba = dat_33706a.field_19a2;
    dat_33706a.field_19be = dat_33706a.field_19a6;
    dat_33706a.field_19b2 = dat_33706a.field_19aa;
    dat_33706a.field_19b6 = dat_33706a.field_19ae;
    dat_17221c = 0;
    if (WORM.field_30 > 0)
        dat_172210 = 0x40000;
    else
        dat_172210 = 0xc0000;
    if (fall > 150)
        fall = 150;
    dat_33706a.field_1936 = 0x400;
    dat_33706a.field_1942 = (fall - 24) << 9;
    WORM.field_04 = 64;
    WORM.field_00 = 0;
    dat_1726c8 = 0x100;
    dat_1726bc = 0;
    dat_1726c0 = 0;
    dat_33706a.field_188a = 17;
    dat_33706a.field_1b16 = 1;
    dat_33706a.field_1a8e = 0;
    dat_33706a.field_199e = 1;
    dat_33706a.field_18fa = 1;
    dat_33706a.field_1872 -= 250;
    dat_33706a.field_193e = 2;
    if (dat_33706a.field_1872 < 0)
        dat_33706a.field_1872 = 0;
    sub_1197ab();
}

/* 0x134a2f: unless the current worm has field_3c or field_38 set, counts the
 * free pixels under it, down to line 366, and with more than 40 calls
 * 0x1348c4. Kept, not matched: alone its jumps to 0x12a32a differ, ours
 * ending in an `add esp, 4` and a jump to pops; it reads MATCH in the joined
 * copy. */
void sub_134a2f(void)
{
    int x, y, fall, i = dat_33706a.field_1876;

    if (dat_33706a.field_04d8[i].field_3c != 0
        || dat_33706a.field_04d8[i].field_38 != 0)
        return;
    x = dat_33706a.field_04d8[i].field_18 / 512;
    y = dat_33706a.field_04d8[i].field_1c / 512;
    fall = 0;
    while (!SOLID(x, y) && y < 366) {
        y++;
        fall++;
    }
    if (fall > 40)
        sub_1348c4(fall);
}

/* 0x134b2e: the arrows while the worm hangs with field_193e 2. As 0x132ba8,
 * but the push is 0x800 or 16, and the arrows up and down shorten and lengthen
 * the line by 1 pixel, to within 5 of field_1942. The mask is 0 here, so that
 * only the landscape's picture makes a point solid. Kept, not matched: alone
 * only the distances of its jumps to 0x12a32e differ; it reads MATCH in the
 * joined copy. */
void sub_134b2e(void)
{
    int way, angle;

    dat_33706a.field_1864 = 0;
    if (dat_342bd8[77] != 0 || dat_342bd8[75] != 0) {
        if (dat_17221c > 0)
            way = 1;
        else
            way = -1;
        if (abs(dat_17221c) < 0x200
            && SOLID(dat_33706a.field_19a2 / 512,
                     dat_33706a.field_19a6 / 512))
            dat_17221c += way << 11;
        else
            dat_17221c += way << 4;
        if (dat_16dd73 == 0) {
            angle = dat_172210 & 0x1fffff;
            if (angle > 0x100000 && angle < 0x180000 && dat_17221c > 0)
                dat_17221c = dat_17221c * 232 / 256;
            if (angle < 0 || (angle > 0x180000 && dat_17221c < 0))
                dat_17221c = dat_17221c * 232 / 256;
        }
    }
    if (dat_342bd8[72] != 0
        && dat_33706a.field_1942 - 0xa00 < dat_33706a.field_1936)
        dat_33706a.field_1936 -= 0x200;
    if (dat_342bd8[80] != 0
        && dat_33706a.field_1942 + 0xa00 > dat_33706a.field_1936)
        dat_33706a.field_1936 += 0x200;
}

/* 0x134d25: the end of the hanging with field_193e 2: the current worm gets
 * 17/16 of the line's last step for its speed, faces the way it goes and has
 * field_38 set, as 0x132993 does it, and the line is forgotten; then
 * 0x11a919. */
void sub_134d25(void)
{
    dat_33706a.field_193e = 0;
    WORM.field_10 = (dat_33706a.field_19a2 - dat_33706a.field_19ba) * 272
                    / 256;
    WORM.field_14 = (dat_33706a.field_19a6 - dat_33706a.field_19be) * 272
                    / 256;
    if (WORM.field_10 > 0)
        WORM.field_30 = 1;
    else
        WORM.field_30 = -1;
    WORM.field_38 = 1;
    WORM.field_9c = 0;
    WORM.field_a0 = 0;
    dat_33706a.field_19a2 = 0;
    dat_33706a.field_19a6 = 0;
    dat_33706a.field_19aa = 0;
    dat_33706a.field_19ae = 0;
    dat_33706a.field_19b2 = 0;
    dat_33706a.field_19b6 = 0;
    dat_33706a.field_1b16 = 0;
    dat_33706a.field_1a8e = 0;
    dat_33706a.field_188a = 16;
    dat_33706a.field_1a6a = 1;
    dat_33706a.field_18fa = 0;
    dat_33706a.field_199e = 0;
    sub_11a919();
}

/* 0x134e5c: gives the current worm the picture for the angle dat_172210, one
 * of 8 over the first quarter turns, the first one above 0x180000, mirrored
 * when it faces left; sets dat_16e818 to -12 from the fifth on, else 0. */
void sub_134e5c(void)
{
    int angle, frame;

    angle = dat_172210 & 0x1fffff;
    frame = angle / 256 / 512;
    if (angle > 0x180000)
        frame = 0;
    if (frame >= 7)
        frame = 7;
    if (WORM.field_30 < 0)
        frame = 7 - frame;
    WORM.field_04 = 66;
    frame *= 16;
    WORM.field_00 = frame + 0x3740;
    if (frame >= 0x40)
        dat_16e818 = -12;
    else
        dat_16e818 = 0;
    WORM.field_a0 = 10;
}
