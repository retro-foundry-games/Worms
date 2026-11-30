/* WRMS.EXE (Worms, Team17, 1995), code object, 0x136c28-0x1378bf: more of the
 * translation unit of unit_1354cc.c, after that file. 0x136c28 copies its
 * automatic arrays from the data at 0x135490, ahead of the unit's first
 * function, and ends in a jump to the unit's epilogue at 0x138449. Inferred:
 * the computer player's shots and how it fires them. */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>

#include "worms.h"

/* 0x136c28: looks for a shot with weapon 6, a straight line at each worm of
 * another team from (dat_35ba28, dat_35ba2c) to 2 pixels above it, flown over
 * the landscape with 0x12b02a. A target must be further than 32 pixels and
 * nearer than 128 times 5, 3 or 1 by dat_1726d8, with no worm of dat_1726d0's
 * team within 24 pixels of where the shot ends, and within the limits of
 * dat_135490 and dat_13549c; dat_35ba08, or a team with none of weapons 0, 4
 * and 0x24, lifts the limits, dat_35ba08 the distances too. The one that ends
 * nearest is kept. Returns its flight in ticks, 0 for none, or at dat_1726d8 2
 * without dat_35ba08 half the time at random. time and end_time are not set
 * when both parts of the velocity are 0, here as in the original. Kept, not
 * matched: alone it differs in the end only, where the original jumps to the
 * epilogue at 0x138449, in a later routine; in a copy of unit_1354cc.c with
 * this file and unit_1378bf.c appended, only that jump's distance differs. */
int sub_136c28(void)
{
    skill3_t limit_energy = dat_135490;
    skill3_t limit_miss = dat_13549c;
    int i, tx, ty, dx, dy, out1, out0, vy, time, end_time, ix, iy, hit;
    int ex, ey, d, max_energy, max_miss, half, none, vx, length;

    dat_35ba20 = 0x7fffffff;
    dat_35ba1c = 0;
    dat_35ba24 = 0;
    dat_35ba58 = 6;
    if (dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 4] == 0
        && dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 5] == 0)
        return 0;
    dat_35ba34 = 0;
    dat_35ba38 = 0;
    none = dat_33706a.field_1208[dat_1726d0 / 4 * 22] == 0
           && dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 2] == 0
           && dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 3] == 0;
    if (dat_35ba08 != 0 || none) {
        max_energy = 1000;
        max_miss = 0x100000;
    } else {
        max_energy = limit_energy.value[dat_1726d8];
        max_miss = limit_miss.value[dat_1726d8];
    }
    dat_33706a.field_1864 = (1 << dat_1726d0) ^ 0xffff;
    half = max_energy / 2;
    i = 0;
    while (i < 16) {
        if (i / 4 != dat_1726d0 / 4
            && dat_33706a.field_04d8[i].field_18 != 0) {
            tx = dat_33706a.field_04d8[i].field_18;
            ty = dat_33706a.field_04d8[i].field_1c - 0x400;
            sub_13631d(&tx, &ty);
            dx = (tx - dat_35ba28) / 512;
            dy = (ty - dat_35ba2c) / 512;
            length = sub_1354cc(dx * dx + dy * dy);
            if ((length > 32 && length < (5 - dat_1726d8 * 2) << 7)
                || dat_35ba08 != 0) {
                vx = dx * 12000 / length;
                vy = dy * 12000 / length;
                if (vx != 0)
                    time = (dx << 9) / vx;
                else if (vy != 0)
                    time = (dy << 9) / vy;
                if (time == 0)
                    time = 50;
                dat_33706a.field_1864 ^= 1 << i;
                ix = tx / 512;
                iy = ty / 512;
                hit = sub_12b02a(&ix, &iy, dat_35ba28 / 512,
                                 dat_35ba2c / 512, &out1, &out0);
                dat_33706a.field_1864 ^= 1 << i;
                ex = tx / 512 - out1;
                ey = ty / 512 - out0;
                if (vx != 0)
                    end_time = ((out1 << 9) - dat_35ba28) / vx;
                else if (vy != 0)
                    end_time = ((out0 << 9) - dat_35ba2c) / vy;
                d = ex * ex + ey * ey;
                if (d < max_miss
                    && dat_33706a.field_04d8[i].field_64 <= max_energy
                    && !sub_1360c6(out1 << 9, out0 << 9, 0x240)) {
                    if (d < dat_35ba20
                        || (d == dat_35ba20
                            && dat_35b900[i] > dat_35ba24)) {
                        dat_35ba20 = d;
                        dat_35ba24 = dat_35b900[i];
                        dat_35ba44 = vx;
                        dat_35ba48 = vy;
                        if (hit)
                            dat_35ba3c = end_time;
                        else
                            dat_35ba3c = time;
                        dat_35ba50 = 1;
                        if (vx < 0)
                            dat_35ba30 = -1;
                        else
                            dat_35ba30 = 1;
                        dat_35ba1c = time;
                        if (dat_33706a.field_04d8[i].field_64 < half)
                            dat_35ba04 = 0;
                        else
                            dat_35ba04 = 1;
                    }
                }
            }
        }
        i++;
    }
    dat_33706a.field_1864 = 0xffff;
    if (dat_1726d8 == 2 && dat_35ba08 == 0 && sub_135992(0, 1))
        dat_35ba1c = 0;
    return dat_35ba1c;
}

/* 0x1370f4: a step of firing the shot in dat_35ba58 and the rest by the keys:
 * 0x135aa3 until the weapon is chosen, then dat_1726ec calls of nothing, then
 * 0x1359c6; 1 once that is done. */
int sub_1370f4(void)
{
    if (sub_135aa3(dat_35ba58, dat_35ba3c, dat_35ba50)) {
        if (dat_1726ec != 0) {
            dat_1726ec--;
            return 0;
        }
        if (sub_1359c6(dat_35ba4c, dat_35ba30, dat_35ba40, 0))
            return 1;
    }
    return 0;
}

/* 0x137155: looks for a shot with weapon 0 and keeps it. */
void sub_137155(void)
{
    dat_35ba58 = 0;
    dat_35b9f8 = sub_1365b1(0);
    dat_35b9e0 = dat_35ba44;
    dat_35b9dc = dat_35ba48;
    dat_35b9e8 = dat_35ba34;
    dat_35b9e4 = dat_35ba38;
    dat_35b9d8 = dat_35ba24;
    dat_35b9f0 = dat_35ba3c;
    dat_35b9f4 = dat_35ba20;
    dat_35b9ec = dat_35ba30;
}

/* 0x1371bc: looks for a shot with weapon 4 and keeps it. */
void sub_1371bc(void)
{
    dat_35ba58 = 4;
    dat_35ba00 = sub_1365b1(4);
    dat_35b998 = dat_35ba44;
    dat_35b99c = dat_35ba48;
    dat_35b98c = dat_35ba34;
    dat_35b990 = dat_35ba38;
    dat_35b9c4 = dat_35ba50;
    dat_35b9ac = dat_35ba24;
    dat_35b9c8 = dat_35ba3c;
    dat_35b9cc = dat_35ba20;
    dat_35b9fc = dat_35ba30;
    dat_35b9c0 = dat_35ba58 == 0x24;
}

/* 0x137248: looks for a shot with weapon 6 and keeps it, 0x136c28's time its
 * result; forced goes to dat_35ba08. If there is one, makes it weapon 0x27 if
 * the team has none of weapon 6 left, or at random if it has both and the
 * target has less than half the limit; never 0x27 if forced. */
int sub_137248(int forced)
{
    dat_35ba08 = forced;
    dat_35ba58 = 6;
    dat_35b9b4 = sub_136c28();
    if (dat_35b9b4 != 0) {
        dat_35b9d4 = dat_35ba44;
        dat_35b9d0 = dat_35ba48;
        dat_35b9bc = dat_35ba34;
        dat_35b9b8 = dat_35ba38;
        dat_35b9a0 = dat_35ba50;
        dat_35b988 = dat_35ba24;
        dat_35b9a4 = dat_35ba3c;
        dat_35b9b0 = dat_35ba20;
        dat_35b9a8 = dat_35ba30;
        dat_35b994 = dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 4] == 0;
        if (dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 4] != 0
            && dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 5] != 0) {
            if (dat_35ba04 != 0)
                dat_35b994 = 0;
            else
                dat_35b994 = sub_135992(0, 1);
        }
        if (dat_35b994 != 0)
            dat_35ba58 = 0x27;
        else
            dat_35ba58 = 6;
        if (dat_35ba08 != 0)
            dat_35ba58 = 6;
    }
    return dat_35b9b4;
}

/* 0x13738c: if there is a shot, the power and the aim that give its velocity:
 * the aim from the table at dat_169caf by the sine, or 64 straight down and
 * -64 straight up. */
void sub_13738c(void)
{
    int length, up, entry;

    if (dat_35ba1c > 0) {
        length = sub_1354cc(dat_35ba44 * dat_35ba44
                            + dat_35ba48 * dat_35ba48);
        dat_35ba40 = (length << 3) / 349 + 15;
        up = -dat_35ba48;
        if (dat_35ba44 != 0) {
            entry = (up << 11) / length + 0x800;
            dat_35ba4c = (dat_169caf[entry] << 6) / 1024;
        }
        else if (up < 0)
            dat_35ba4c = -64;
        else
            dat_35ba4c = 64;
    }
}

/* 0x137437: puts back the better of the kept shots with weapon 0 and with 4 or
 * 0x24: the smaller miss, or if the misses are equal or both 0x40 or less,
 * the target of more value, at random if as much. Returns its time. */
int sub_137437(void)
{
    int weapon;

    dat_35ba1c = 0;
    if (dat_35b9f4 == dat_35b9cc
        || (dat_35b9f4 <= 0x40 && dat_35b9cc <= 0x40)) {
        if (dat_35b9d8 > dat_35b9ac)
            weapon = 0;
        else
            weapon = 4;
        if (dat_35b9d8 == dat_35b9ac) {
            if (sub_135992(0, 1))
                weapon = 0;
            else
                weapon = 4;
        }
    } else {
        if (dat_35b9f4 < dat_35b9cc)
            weapon = 0;
        else
            weapon = 4;
    }
    switch (weapon) {
    case 0:
        dat_35ba44 = dat_35b9e0;
        dat_35ba48 = dat_35b9dc;
        dat_35ba34 = dat_35b9e8;
        dat_35ba38 = dat_35b9e4;
        dat_35ba3c = dat_35b9f0;
        dat_35ba1c = dat_35b9f8;
        dat_35ba20 = dat_35b9f4;
        dat_35ba58 = 0;
        dat_35ba30 = dat_35b9ec;
        break;
    case 4:
        if (dat_35b9c0 != 0)
            dat_35ba58 = 0x24;
        else
            dat_35ba58 = 4;
        dat_35ba44 = dat_35b998;
        dat_35ba48 = dat_35b99c;
        dat_35ba34 = dat_35b98c;
        dat_35ba38 = dat_35b990;
        dat_35ba3c = dat_35b9c8;
        dat_35ba50 = dat_35b9c4;
        dat_35ba1c = dat_35ba00;
        dat_35ba20 = dat_35b9cc;
        dat_35ba30 = dat_35b9fc;
        break;
    }
    return dat_35ba1c;
}

/* 0x137585: whether the team has any of weapons 0x19, 0x22 or 0xb, or of
 * weapon 0x33 with its entry 19 at 0 (inferred: 0x137600 tries the same
 * four). */
int sub_137585(void)
{
    if (dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 6] != 0)
        return 1;
    if (dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 7] != 0)
        return 1;
    if (dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 19] == 0
        && dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 9] != 0)
        return 1;
    if (dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 8] != 0)
        return 1;
    return 0;
}

/* 0x137600: whether dat_35b97c is below the limit of one of 0x137585's
 * weapons that the team has: 20, 30, 50 and 70 more than 40 times
 * dat_1726d8. */
int sub_137600(void)
{
    int limit = dat_1726d8 * 40;

    if (dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 6] != 0
        && limit + 20 > dat_35b97c)
        return 1;
    if (dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 7] != 0
        && limit + 30 > dat_35b97c)
        return 1;
    if (dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 19] == 0
        && dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 9] != 0
        && limit + 50 > dat_35b97c)
        return 1;
    if (dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 8] != 0
        && limit + 70 > dat_35b97c)
        return 1;
    return 0;
}

/* 0x13770f: a step of using the first of 0x137600's weapons that qualifies:
 * once 0x135aa3 has chosen it, presses space and returns 1. */
int sub_13770f(void)
{
    int limit = dat_1726d8 * 40;

    if (dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 6] != 0
        && limit + 20 > dat_35b97c) {
        if (sub_135aa3(0x19, 50, 1)) {
            dat_342bd8[0x39] = 1;
            return 1;
        }
        return 0;
    }
    if (dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 7] != 0
        && limit + 30 > dat_35b97c) {
        if (sub_135aa3(0x22, 50, 1)) {
            dat_342bd8[0x39] = 1;
            return 1;
        }
        return 0;
    }
    if (dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 19] == 0
        && dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 9] != 0
        && limit + 50 > dat_35b97c) {
        if (sub_135aa3(0x33, 50, 1)) {
            dat_342bd8[0x39] = 1;
            return 1;
        }
        return 0;
    }
    if (dat_33706a.field_1208[dat_1726d0 / 4 * 22 + 8] != 0
        && limit + 70 > dat_35b97c) {
        if (sub_135aa3(0xb, 50, 1)) {
            dat_342bd8[0x39] = 1;
            return 1;
        }
        return 0;
    }
    return 0;
}
