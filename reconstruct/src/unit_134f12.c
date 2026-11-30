/* WRMS.EXE (Worms, Team17, 1995), code object, 0x134f12-0x135490: the last
 * routine of the unit of unit_12a0c2.c (docs/units.md): the tick of the worm
 * that hangs with field_193e 2 or more. It ends in jumps into an epilogue of
 * an earlier file and reads DIFF alone. */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>
#include <stdlib.h>

#include "worms.h"

/* The angle of that swaying, 0x200000 to a turn. */
extern int32_t dat_1726c4;

void sub_134b2e(void);
void sub_134d25(void);
void sub_134e5c(void);

/* 0x134f12: a tick of the hanging, from field_193e 2. The arrows act unless
 * dat_17223c is set. While the line grows, under gravity from field_1952, to
 * field_1942, ground at its end stops the worm there. Then, as 0x133007 does
 * it: the key at 0x342c11 lets go if nothing is solid at (field_19a2,
 * field_19a6); the worm goes to the line's end at the angle dat_172210, the
 * length swaying by a quarter of it, less and less; ground that the landscape's
 * picture shows there turns it back; gravity and the speed move the angle; and
 * with field_193e 3 0x134e5c gives it its picture. A worm that has left the
 * landscape gives the line up. Differs: the 1466 bytes up to the next routine
 * in the code map hold 60 of data at 0x135490 (docs/units.md); without them
 * the original is 1406 bytes, as ours is. Ours keeps the two angles and other
 * values in other registers, loads field_1936 and dat_1726bc differently where
 * the line grows, stores field_19a6 and reads it back for y, and orders the
 * stores of field_1864 and field_18fa and some loads near them differently. */
void sub_134f12(void)
{
    int length, angle, side, sway, speed;

    if (dat_33706a.field_193e < 2)
        return;
    length = dat_33706a.field_1936;
    if (dat_17223c == 0)
        sub_134b2e();
    dat_33706a.field_1864 = 0;
    if (dat_1726c0 == 0
        && dat_33706a.field_1936 < dat_33706a.field_1942) {
        if (SOLID(dat_33706a.field_19a2 / 512,
                  dat_33706a.field_19a6 / 512)) {
            sub_134d25();
            WORM.field_10 = 0;
            WORM.field_14 = 0;
            WORM.field_18 = dat_33706a.field_19ba;
            WORM.field_1c = dat_33706a.field_19be;
            return;
        }
        dat_33706a.field_1936 += dat_1726bc;
        dat_1726bc += dat_33706a.field_1952;
        if (dat_33706a.field_1936 >= dat_33706a.field_1942) {
            dat_33706a.field_1936 = dat_33706a.field_1942;
            dat_1726c0 = 1;
        }
    }
    angle = dat_172210 / 512 & 0xfff;
    side = (angle + 0x400) & 0xfff;
    dat_33706a.field_199e = 1;
    if (dat_342bd8[57] != 0
        && !SOLID(dat_33706a.field_19a2 / 512,
                  dat_33706a.field_19a6 / 512)) {
        sub_134d25();
    } else {
        sway = dat_33706a.field_1936 / 4;
        if (sway == 0)
            sway = 0x200;
        sway = dat_165caf[dat_1726c4 / 512] * sway / 65536;
        dat_1726c4 = (dat_1726c4 + 0x7000) & 0x1fffff;
        sway = (sway << 8) / dat_1726c8;
        if (dat_1726c8 < 0x800)
            dat_1726c8 += 2;
        dat_33706a.field_19ba = dat_33706a.field_19a2;
        dat_33706a.field_19be = dat_33706a.field_19a6;
        dat_33706a.field_19a2 = dat_33706a.field_19aa
            + (dat_165caf[side] << 9) / 65536
            * ((dat_33706a.field_1936 + sway) / 512);
        dat_33706a.field_19a6 = (dat_165caf[angle] << 9) / 65536
            * ((dat_33706a.field_1936 + sway) / 512)
            + dat_33706a.field_19ae;
        dat_33706a.field_1864 = 0;
        if (SOLID(dat_33706a.field_19a2 / 512,
                  dat_33706a.field_19a6 / 512)) {
            dat_172210 = dat_35b8f4;
            if (dat_342bd8[75] != 0 || dat_342bd8[77] != 0)
                dat_17221c = -dat_17221c;
            else
                dat_17221c = -dat_17221c / 2;
            dat_33706a.field_1936 = length;
            dat_33706a.field_19a2 = dat_33706a.field_19ba;
            dat_33706a.field_19a6 = dat_33706a.field_19be;
            if (dat_342bd8[57] != 0)
                sub_134d25();
        }
        WORM.field_18 = dat_33706a.field_19a2;
        WORM.field_1c = dat_33706a.field_19a6;
        WORM.field_20 = dat_33706a.field_19a2;
        WORM.field_24 = dat_33706a.field_19a6;
        dat_33706a.field_1864 = 0xffff;
        dat_33706a.field_18fa = 1;
        dat_17221c += (dat_165caf[side] << 9) * dat_33706a.field_1952
                      / 65536 / 128;
        dat_35b8f4 = dat_172210;
        length = dat_33706a.field_1936 / 2048;
        if (length < 4)
            length = 4;
        else if (length > 50)
            length = 50;
        dat_172210 += dat_17221c * 25 / length;
        speed = abs(dat_17221c) / 256;
        if (speed > 8)
            speed = 8;
        dat_17221c = dat_17221c * dat_172694[speed] / 65536;
        if (dat_33706a.field_193e == 3)
            sub_134e5c();
    }
    if (WORM.field_18 < 0 || WORM.field_18 > 0x78000
        || WORM.field_1c > 0x2fc00)
        sub_132db2();
}
