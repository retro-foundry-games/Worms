/* WRMS.EXE (Worms, Team17, 1995), code object, 0x133007-0x133f4e: the unit of
 * unit_12a0c2.c goes on here (docs/units.md): the tick of the line that
 * unit_1327ba.c makes and its drawing, and the entry of field_1768. 0x133007,
 * 0x133793 and 0x1339da end in jumps into epilogues of earlier files. Without
 * unit_133f4e.c, each of the three moves the shared epilogue in the scratch
 * copy that docs/units.md describes; with it, all of this file is in the copy,
 * no match is lost, and 0x1339da differs in the distances of its jumps only. */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>
#include <stdlib.h>

#include "worms.h"

/* 0x133007: a tick of the line. With field_193a 2 the worm swings: the arrows
 * act once dat_172214 is 0; the line is let go if there is nothing solid from 1
 * above to 1 below (field_19aa, field_19ae), or, with the key at 0x342c11, at
 * (field_19a2, field_19a6). Otherwise the worm goes to field_1936 from there
 * at the angle dat_172210; if 0x132e09 finds it in the landscape, the angle goes
 * back and dat_17221c turns round, at half speed without an arrow across. Then
 * gravity, from field_1952, and the speed move the angle, a shorter line
 * faster; a fast swing passing a quarter turn either way makes a sound; the
 * speed is damped; and the worm's picture follows the angle. Whatever
 * field_193a, a worm that has left the landscape gives the line up. Differs:
 * 1928 bytes for 1932. Ours keeps the two angles, the point (x, y) and values
 * of the second half in other registers, loads the mask and the cell in another
 * order in some of the SOLID tests, orders some loads and stores differently
 * around the reads of dat_165caf, and ends in an epilogue of its own where the
 * original jumps to 0x12a1e3. */
void sub_133007(void)
{
    int length, angle, side, x, y, new_angle, old_angle, speed, frame;

    if (dat_172224 != 0)
        dat_172224--;
    if (dat_33706a.field_193a == 0)
        return;
    length = dat_33706a.field_1936;
    if (dat_172214 == 0)
        sub_132ba8();
    angle = dat_172210 / 512 & 0xfff;
    side = (angle + 0x400) & 0xfff;
    if (dat_33706a.field_193a == 2) {
        if (dat_172690 != 0)
            dat_172690--;
        dat_33706a.field_199e = 1;
        if (dat_172214 != 0 && --dat_172214 == 0)
            sub_1197ab();
        x = dat_33706a.field_19aa / 512;
        y = dat_33706a.field_19ae / 512;
        if ((dat_342bd8[57] != 0
             && !SOLID(dat_33706a.field_19a2 / 512,
                       dat_33706a.field_19a6 / 512)
             && dat_172214 == 0)
            || (!SOLID(x, y - 1) && !SOLID(x, y) && !SOLID(x, y + 1)
                && dat_172214 == 0)) {
            sub_132993();
        } else {
            dat_172218 = 1;
            dat_33706a.field_19ba = dat_33706a.field_19a2;
            dat_33706a.field_19be = dat_33706a.field_19a6;
            dat_33706a.field_19a2 = dat_33706a.field_19aa
                + (dat_165caf[side] << 9) / 65536
                * (dat_33706a.field_1936 / 512);
            dat_33706a.field_19a6 = dat_33706a.field_19ae
                + (dat_33706a.field_1936 / 512)
                * ((dat_165caf[angle] << 9) / 65536);
            WORM.field_10 = 1;
            WORM.field_14 = 1;
            WORM.field_18 = dat_33706a.field_19a2;
            WORM.field_1c = dat_33706a.field_19a6;
            WORM.field_20 = dat_33706a.field_19a2;
            WORM.field_24 = dat_33706a.field_19a6;
            dat_33706a.field_18fa = 1;
            dat_33706a.field_1864 = 0;
            if (sub_132e09()) {
                dat_172210 = dat_35b8f4;
                if (dat_342bd8[75] != 0 || dat_342bd8[77] != 0)
                    dat_17221c = -dat_17221c;
                else
                    dat_17221c = -dat_17221c / 2;
                dat_33706a.field_1936 = length;
                dat_172690 = 1;
                if (dat_342bd8[57] != 0)
                    sub_132993();
            }
            dat_33706a.field_1864 = 0xffff;
            dat_17221c += (dat_165caf[side] << 9) * dat_33706a.field_1952
                          / 65536 / 128;
            dat_35b8f4 = dat_172210;
            length = dat_33706a.field_1936 / 2048;
            if (length < 4)
                length = 4;
            else if (length > 50)
                length = 50;
            dat_172210 += dat_17221c * 25 / length;
            new_angle = dat_172210 / 512 & 0xfff;
            old_angle = dat_35b8f4 / 512 & 0xfff;
            if (abs(dat_17221c) > 0x200) {
                if (sub_128021(0, 3) == 0 && dat_17268c == 0
                    && new_angle < 0x800 && old_angle < 0x800
                    && ((new_angle > 0x400 && old_angle < 0x400)
                        || (new_angle < 0x400 && old_angle > 0x400))) {
                    dat_17268c = 25;
                    sub_13b472(62, sub_1183b9(dat_33706a.field_19a2), 255,
                               dat_33706a.field_1876);
                } else if (new_angle > 0x800 && old_angle > 0x800
                           && ((new_angle > 0xc00 && old_angle < 0xc00)
                               || (new_angle < 0xc00 && old_angle > 0xc00))) {
                    sub_13b472(63, sub_1183b9(dat_33706a.field_19a2), 255,
                               dat_33706a.field_1876);
                }
            }
            speed = abs(dat_17221c) / 256;
            if (speed > 8)
                speed = 8;
            dat_17221c = dat_17221c * dat_172694[speed] / 65536;
            frame = (dat_172210 & 0x1fffff) / 256 / 512 & 0xf;
            WORM.field_9c = -4;
            if (WORM.field_30 > 0) {
                WORM.field_9c = -3;
                frame = (7 - frame) & 0xf;
            }
            WORM.field_00 = frame * 16 + 0x3840;
            WORM.field_04 = 57;
            WORM.field_a0 = 6;
        }
    }
    if (WORM.field_18 < 0 || WORM.field_18 > 0x78000
        || WORM.field_1c > 0x2fc00)
        sub_132db2();
    if (dat_17268c != 0)
        dat_17268c--;
}

/* 0x133793: draws the line, from (field_19aa, field_19ae) to just short of
 * (field_19a2, field_19a6), into the screen's 168 rows through the view
 * (field_1b22, field_1b26, field_1b1e), in colours 9 and 10 by turns. It does
 * so with field_193a set or field_193e at least 2, unless field_19a2 is 0.
 * Differs: 593 bytes for 583. Ours keeps the ends and dx and dy in other
 * registers and stack slots, and rotates both loops, with the test at the
 * bottom where the original has it at the top. */
void sub_133793(void)
{
    int x0, y0, x1, y1, dx, dy, x, y, step, slope;

    if ((dat_33706a.field_193a == 0 && dat_33706a.field_193e < 2)
        || dat_33706a.field_19a2 == 0)
        return;
    x0 = dat_33706a.field_19a2 / 512 - dat_33706a.field_1b22;
    x1 = dat_33706a.field_19aa / 512 - dat_33706a.field_1b22;
    y0 = dat_33706a.field_19a6 / 512 - dat_33706a.field_1b26;
    y1 = dat_33706a.field_19ae / 512 - dat_33706a.field_1b26;
    dx = dat_33706a.field_19a2 - dat_33706a.field_19aa;
    dy = dat_33706a.field_19a6 - dat_33706a.field_19ae;
    if (dat_33706a.field_193e >= 2) {
        x1 -= dat_1726b8;
        dx += dat_1726b8 << 9;
    }
    x1 = (x1 << 16) / dat_33706a.field_1b1e;
    x0 = (x0 << 16) / dat_33706a.field_1b1e;
    y1 = (y1 << 16) / dat_33706a.field_1b1e;
    y0 = (y0 << 16) / dat_33706a.field_1b1e;
    if (abs(dy) < abs(dx)) {
        step = x1 < x0 ? 1 : -1;
        if (dx == 0)
            dx = 1;
        slope = (dy << 9) / abs(dx);
        y = (y1 << 9) + 0x100;
        for (x = x1; x != x0; x += step) {
            if ((uint32_t)x < 320 && (uint32_t)y < 0x15000)
                dat_25b2f0[y / 512 * 320 + x] = (x & 1) + 9;
            y += slope;
        }
    } else {
        step = y1 < y0 ? 1 : -1;
        if (dy == 0)
            dy = 1;
        slope = (dx << 9) / abs(dy);
        x = (x1 << 9) + 0x100;
        for (y = y1; y != y0; y += step) {
            if ((uint32_t)x < 0x28000 && (uint32_t)y < 168)
                dat_25b2f0[y * 320 + x / 512] = (y & 1) + 9;
            x += slope;
        }
    }
}

/* 0x1339da: puts the entry of field_1768 into the landscape: one pixel from the
 * current worm the way it faces, 6 above it, or, if the way there is blocked,
 * one pixel the other way; if that is blocked too, nothing is done. Its way is
 * the one taken, and its picture is of dat_201db0 going right, else of
 * dat_26edf0. Kept, not matched: alone, ours ends in an epilogue of its own
 * where the original jumps to 0x12a654. In the joined copy of all the files
 * (docs/units.md) only the distances of its three jumps there differ, ours
 * reaching another copy of those pops. */
void sub_1339da(void)
{
    int x, y, old_x, old_y, way, hit_x, hit_y, i = 0;

    dat_33706a.field_1864 = 0;
    old_x = WORM.field_18 / 512;
    old_y = WORM.field_1c / 512;
    old_y -= 6;
    way = WORM.field_30;
    x = old_x + way;
    y = old_y;
    if (sub_12b02a(&x, &y, old_x, old_y, &hit_x, &hit_y)) {
        way = -way;
        x = old_x + way;
        if (sub_12b02a(&x, &y, old_x, old_y, &hit_x, &hit_y))
            return;
    }
    dat_33706a.field_1b02 = 0;
    dat_33706a.field_1768[i].field_00 = x << 9;
    dat_33706a.field_1768[i].field_08 = 0;
    dat_33706a.field_1768[i].field_0c = 0;
    dat_33706a.field_1768[i].field_24 = 0;
    dat_33706a.field_1768[i].field_14 = 0;
    dat_33706a.field_1768[i].field_20 = 500;
    dat_33706a.field_1768[i].field_04 = (y + 6) << 9;
    dat_33706a.field_1768[i].field_18 = dat_33706a.field_1768[i].field_00;
    dat_33706a.field_1768[i].field_1c = dat_33706a.field_1768[i].field_04;
    dat_33706a.field_1b06 = 12;
    dat_33706a.field_1768[i].field_10 = way;
    if (way > 0)
        dat_33706a.field_1768[i].field_28 = dat_201db0[756] + 112;
    else
        dat_33706a.field_1768[i].field_28 = dat_26edf0[756] + 112;
}

/* 0x133b27: what the ground does to the entry of field_1768, at (x, y) in
 * pixels, going dx across. It jumps, up and the way of dx, for 10 ticks, with
 * a sound if field_1b06 is 0, which is then set to 50: if x, y + 1 is solid, x,
 * y - 15 is not, and x + dx or x + dx / 2, 4 above, is; or if x, y + 8 is not
 * solid and field_14 is 0. Else, with land above 0 and x, y + 1 solid, it
 * stands there, at y. Differs: 1069 bytes for 1063. Ours has a frame of 16
 * bytes for 12, with its slots 4 further up, so that the accesses at [ESP] in
 * the original are longer in ours; in the third and fourth SOLID tests it also
 * adds up the cell's and the pixel's address in another order. */
void sub_133b27(int x, int y, int dx, int land)
{
    int i = 0;

    dat_33706a.field_1864 = (1 << dat_33706a.field_1876) ^ 0xffff;
    if (y > 0) {
        if ((SOLID(x, y + 1) && !SOLID(x, y - 15)
             && (SOLID(x + dx, y - 4) || SOLID(x + dx / 2, y - 4)))
            || (!SOLID(x, y + 8) && dat_33706a.field_1768[i].field_14 == 0)) {
            dat_33706a.field_1768[i].field_08 = 0x251;
            dat_33706a.field_1768[i].field_0c = -0x500;
            if (dx < 0)
                dat_33706a.field_1768[i].field_08 =
                    -dat_33706a.field_1768[i].field_08;
            dat_33706a.field_1768[i].field_14 = 10;
            if (dat_33706a.field_1b06 == 0) {
                sub_13b472(17, sub_1183b9(x << 9), 255,
                           dat_33706a.field_1876);
                dat_33706a.field_1b06 = 50;
            }
        } else if (SOLID(x, y + 1) && land > 0) {
            dat_33706a.field_1768[i].field_04 = y << 9;
            dat_33706a.field_1768[i].field_0c = 0;
            dat_33706a.field_1768[i].field_08 = 0;
            dat_33706a.field_1768[i].field_14 = 0;
        }
    }
}
