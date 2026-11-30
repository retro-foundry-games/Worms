/* WRMS.EXE (Worms, Team17, 1995), code object, 0x131c49-0x1327ba: the unit of
 * unit_12a0c2.c goes on here (docs/units.md): what is dropped for the worms to
 * collect (crates, inferred), field_1154. Routines that end in jumps into
 * epilogues of earlier files read DIFF alone; 0x132537 and 0x1326e5 are MATCH
 * in the scratch copy that unit_131533.c's header describes. */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>
#include <stdlib.h>

#include "worms.h"

/* The names and the contents of a drop's 24 places, in four pairs, of which
 * dat_171b94, dat_1727f8 and dat_1727fc choose one (0x131f32); dat_1723e4 is
 * in worms.h. */
extern char *dat_172384[24], *dat_172444[24], *dat_172504[24],
    *dat_1725c4[24];
extern int32_t dat_1724a4[24], dat_172564[24], dat_172624[24];
extern int32_t dat_1727fc;
/* The times between drops by dat_172308, one table for each setting of
 * dat_171b74 from 1 to 3. Each table lies 10 entries ahead of the next, and
 * dat_172308 goes on to 40: from 10 on the original reads past its table. */
extern int32_t dat_17230c[], dat_172334[], dat_17235c[];
/* The place in the landscape of the last drop, in pixels, which the view
 * follows by 0x12ae82 while it falls. */
extern int32_t dat_172684, dat_172688;
/* The message of a drop. */
extern char dat_164c34[];

/* 0x131c49: once time has come to dat_35b8fc, with dat_171b74 set: looks in up
 * to 16 columns for a place where there is something solid below with none of
 * a worm (0x128fcb), field_0118 or field_1154 near, and, if one of the first 3
 * of field_1154 is free (5 with dat_171b74 3), drops one of a random kind
 * there from 128 higher, no higher than line 8, or from line 8 with field_1b1e
 * other than 0x10000. Sets the time of the next drop either way. With all of those in use the search reads one entry further, which with
 * 5 is past the array, in field_1208. Differs (700 of 702 bytes in the joined
 * copy): ours keeps the count of entries in EBP, where the original has it in
 * ESI after reading dat_171b74 into it, and from there other registers hold
 * the constants of the new entry, with one zero for all its zeros, and what
 * is read to set the next time. */
void sub_131c49(int time)
{
    int found, tries, x, y, i, count, spread;
    int32_t *times;

    found = 0;
    if (dat_171b74 != 0 && time >= dat_35b8fc) {
        dat_33706a.field_1a96 = 0;
        for (tries = 0; tries < 16 && !found; tries++) {
            x = sub_128021(0x40, 0x380);
            for (y = 0; y < 366 && !found; y++)
                found = SOLID(x, y);
            if (found && (sub_128fcb(x << 9, y << 9) || sub_131b8c(x, y)
                          || sub_131bed(x, y)))
                found = 0;
        }
        if (tries >= 16)
            found = 0;
        if (found) {
            i = 0;
            if (dat_171b74 == 3)
                count = 5;
            else
                count = 3;
            while (dat_33706a.field_1154[i].field_00 != 0 && i++ < count)
                ;
            if (i < count) {
                dat_172688 = y;
                y -= 128;
                dat_172684 = x;
                if (y < 8)
                    y = 8;
                if (dat_33706a.field_1b1e != 0x10000)
                    y = 8;
                dat_33706a.field_1154[i].field_00 = x << 9;
                dat_33706a.field_1154[i].field_04 = y << 9;
                dat_33706a.field_1154[i].field_0c = 0x155;
                dat_33706a.field_1154[i].field_10 = 0;
                dat_33706a.field_1154[i].field_08 = 0;
                dat_33706a.field_1154[i].field_14 = sub_128021(0, 23);
                dat_33706a.field_1154[i].field_18 = 0;
                dat_33706a.field_1154[i].field_20 = 175;
                dat_33706a.field_1154[i].field_1c = 100;
                sub_11a326(dat_164c34);
                dat_33706a.field_1b12 = 50;
                dat_33706a.field_18ce = 0;
                dat_172250 = 0;
                dat_33706a.field_187e = 500;
                dat_33706a.field_199e = 1;
                sub_13b472(66, sub_1183b9(0x3c000), 128, sub_118a3e());
                sub_12ae82(dat_172684, dat_172688, 0x78000, 0);
            }
        }
        if (dat_171b74 == 1) {
            times = dat_17230c;
            spread = 5;
        } else if (dat_171b74 == 2) {
            times = dat_172334;
            spread = 5;
        } else {
            times = dat_17235c;
            spread = 3;
        }
        dat_35b8fc = sub_128021(1, spread) + times[dat_172308];
        if (dat_172308 < 40)
            dat_172308++;
    }
}

/* 0x131f07: 0x131b10 for each of field_1154 in use and drawn into the
 * landscape. */
void sub_131f07(void)
{
    int i;

    for (i = 0; i < 5; i++)
        if (dat_33706a.field_1154[i].field_00 != 0
            && dat_33706a.field_1154[i].field_18 != 0)
            sub_131b10(i);
}

/* 0x131f32: the tick of field_1154. Each in use waits, falls, and bounces off
 * what it hits until slow, when it is drawn into the landscape. A worm that
 * 0x12d987 finds at it once it lies still, or that 0x12da8b finds, collects
 * it, unless its field_38 is set: kind 0 blows up; 30 and 31 add 25 and 50 to
 * the worm's energy; 32 to 34 set field_00 to field_08 of the team's
 * field_0f98, 34 then giving a weapon 19 as well; any other is one more of
 * that weapon for the team. The first time for the current worm's team,
 * weapons 18 to 20 call 0x1144c0, 0x11451c or 0x114578, 18 then setting the
 * count to -1. dat_172254 is set meanwhile. Kept, not matched: with this
 * function in that copy as well, only the distance of its last jump differs
 * (2 bytes), into 0x12ca71's code, and no other status changes; alone it also
 * ends in an epilogue of its own. */
void sub_131f32(void)
{
    int x, y, old_x, old_y, hit_x, hit_y, i;
    int kind, weapon, first, power;
    char **names;
    const int32_t *holds;

    dat_172254 = 1;
    for (i = 0; i < 5; i++) {
        if (dat_33706a.field_1154[i].field_00 != 0) {
            old_x = dat_33706a.field_1154[i].field_00 / 512;
            old_y = dat_33706a.field_1154[i].field_04 / 512;
            if (dat_33706a.field_1154[i].field_1c != 0) {
                dat_33706a.field_1154[i].field_1c--;
            } else {
                dat_33706a.field_1154[i].field_00 +=
                    dat_33706a.field_1154[i].field_08;
                dat_33706a.field_1154[i].field_04 +=
                    dat_33706a.field_1154[i].field_0c;
            }
            if (dat_33706a.field_1154[i].field_20 != 0)
                dat_33706a.field_1154[i].field_20--;
            else if (dat_33706a.field_1154[i].field_0c != 0)
                dat_33706a.field_1154[i].field_0c += dat_33706a.field_1952;
            x = dat_33706a.field_1154[i].field_00 / 512;
            y = dat_33706a.field_1154[i].field_04 / 512;
            if (dat_33706a.field_1154[i].field_0c != 0) {
                dat_33706a.field_1872 = dat_33706a.field_18d2;
                sub_12ae82(dat_172684, dat_172688, 0x78000, 0);
                dat_33706a.field_1a82 = 1;
            }
            if (dat_171b94 != 0) {
                if (dat_1727f8 == 0 && dat_1727fc == 0) {
                    names = dat_1725c4;
                    holds = dat_172624;
                } else {
                    names = dat_172444;
                    holds = dat_1724a4;
                }
            } else {
                if (dat_1727f8 == 0 && dat_1727fc == 0) {
                    names = dat_172504;
                    holds = dat_172564;
                } else {
                    names = dat_172384;
                    holds = dat_1723e4;
                }
            }
            kind = holds[dat_33706a.field_1154[i].field_14];
            if (sub_12b02a(&x, &y, old_x, old_y, &hit_x, &hit_y)) {
                dat_33706a.field_1154[i].field_00 = x << 9;
                dat_33706a.field_1154[i].field_04 = y << 9;
                dat_33706a.field_1154[i].field_0c =
                    -dat_33706a.field_1154[i].field_0c / 4;
                if (abs(dat_33706a.field_1154[i].field_0c) < 0x100) {
                    dat_33706a.field_1154[i].field_0c = 0;
                    dat_33706a.field_1154[i].field_10 = 4;
                    dat_33706a.field_1a82 = 0;
                    dat_33706a.field_1154[i].field_18 =
                        (y - 11) * 960 + (x - 6);
                    sub_131aa2(i);
                    if (kind == 30 || kind == 31)
                        sub_128183(dat_201db0[0], 240, 78, 13, 12,
                                   dat_2addb0, x - 6, y - 11, 320, 960, 400);
                    else
                        sub_128183(dat_201db0[0], 304, 30, 13, 12,
                                   dat_2addb0, x - 6, y - 11, 320, 960, 400);
                }
            }
            if ((sub_12d987(x << 9, (y - 6) << 9, 0x2000, 0x1c00)
                 && dat_33706a.field_191e == 0
                 && dat_33706a.field_1154[i].field_0c == 0)
                || sub_12da8b(x << 9, (y - 6) << 9, 0x2000, 0x1c00)) {
                if (dat_33706a.field_04d8[dat_33706a.field_18be].field_38
                    == 0) {
                    weapon = dat_33706a.field_18be / 4 * 22 + kind;
                    if (kind == 0) {
                        if (dat_171b94 == 1)
                            power = 5;
                        else if (dat_171b94 == 2)
                            power = 15;
                        else
                            power = 25;
                        sub_12b335(dat_33706a.field_1154[i].field_00 - 0x3000,
                                   dat_33706a.field_1154[i].field_04 - 0x3000,
                                   45, power, 0);
                    } else {
                        if (kind == 30) {
                            dat_33706a.field_04d8[dat_33706a.field_18be]
                                .field_64 += 25;
                            sub_11138d(dat_33706a.field_18be);
                        } else if (kind == 31) {
                            dat_33706a.field_04d8[dat_33706a.field_18be]
                                .field_64 += 50;
                            sub_11138d(dat_33706a.field_18be);
                        } else if (kind == 32) {
                            dat_33706a.field_0f98[dat_33706a.field_18be / 4]
                                .field_00 = 1;
                        } else if (kind == 33) {
                            dat_33706a.field_0f98[dat_33706a.field_18be / 4]
                                .field_04 = 1;
                        } else {
                            if (kind == 34) {
                                dat_33706a.field_0f98[dat_33706a.field_18be
                                                      / 4].field_08 = 1;
                                weapon = dat_33706a.field_18be / 4 * 22 + 19;
                                kind = 19;
                            }
                            if (dat_33706a.field_1208[weapon] >= 0)
                                dat_33706a.field_1208[weapon]++;
                            if (kind == 18
                                && dat_33706a.field_04d8[
                                       dat_33706a.field_1876].field_90 == 0) {
                                first = dat_33706a.field_1876 & ~3;
                                dat_33706a.field_04d8[first].field_90 = 1;
                                dat_33706a.field_04d8[first + 1].field_90 = 1;
                                dat_33706a.field_04d8[first + 2].field_90 = 1;
                                dat_33706a.field_04d8[first + 3].field_90 = 1;
                                sub_1144c0();
                                dat_33706a.field_1208[weapon] = -1;
                            } else if (kind == 20
                                && dat_33706a.field_04d8[
                                       dat_33706a.field_1876].field_94 == 0) {
                                first = dat_33706a.field_1876 & ~3;
                                dat_33706a.field_04d8[first].field_94 = 1;
                                dat_33706a.field_04d8[first + 1].field_94 = 1;
                                dat_33706a.field_04d8[first + 2].field_94 = 1;
                                dat_33706a.field_04d8[first + 3].field_94 = 1;
                                sub_11451c();
                            } else if (kind == 19
                                && dat_33706a.field_04d8[
                                       dat_33706a.field_1876].field_98 == 0) {
                                first = dat_33706a.field_1876 & ~3;
                                dat_33706a.field_04d8[first].field_98 = 1;
                                dat_33706a.field_04d8[first + 1].field_98 = 1;
                                dat_33706a.field_04d8[first + 2].field_98 = 1;
                                dat_33706a.field_04d8[first + 3].field_98 = 1;
                                sub_114578();
                            }
                        }
                        sub_13b472(68,
                                   sub_1183b9(dat_33706a.field_1154[i]
                                                  .field_00 / 512),
                                   255, dat_33706a.field_1876);
                    }
                    if (dat_33706a.field_1154[i].field_18 != 0)
                        sub_131b10(i);
                    sub_11a30c(names[dat_33706a.field_1154[i].field_14],
                               0, 50);
                    dat_16dda7 = 75;
                    dat_33706a.field_1154[i].field_00 = 0;
                }
            }
            if (dat_33706a.field_1154[i].field_10 != 0
                && dat_33706a.field_1154[i].field_10 < 0x100) {
                dat_33706a.field_1154[i].field_10 += 4;
                if (dat_33706a.field_1154[i].field_10 == 0x100)
                    dat_33706a.field_1b12 = 0;
            }
        }
    }
    dat_172254 = 0;
}

/* 0x132537: draws field_1154: one waiting to move not at all, one with
 * field_20 set as the 23 lines falling, any other still moving as the 12 lines
 * below them; one at rest is part of the landscape. The picture is one for
 * kinds 30 and 31 and another for the rest, by the tables that dat_171b94
 * chooses, not 0x131f32's choice of four. Kept, not matched: MATCH in the
 * joined copy; alone, its last jump differs. */
void sub_132537(void)
{
    int i;
    const int32_t *holds;
    const uint8_t *picture;

    if (dat_171b94 != 0)
        holds = dat_1724a4;
    else
        holds = dat_1723e4;
    for (i = 0; i < 5; i++) {
        if (dat_33706a.field_1154[i].field_00 != 0) {
            if (holds[dat_33706a.field_1154[i].field_14] == 30
                || holds[dat_33706a.field_1154[i].field_14] == 31)
                picture = dat_201db0[67] + 240;
            else
                picture = dat_201db0[19] + 304;
            if (dat_33706a.field_1154[i].field_20 != 0) {
                if (dat_33706a.field_1154[i].field_1c == 0)
                    sub_118076(picture,
                               dat_33706a.field_1154[i].field_00 / 512 - 6,
                               dat_33706a.field_1154[i].field_04 / 512 - 22,
                               13, 23);
            } else if (dat_33706a.field_1154[i].field_0c != 0) {
                sub_118076(picture + 11 * 320,
                           dat_33706a.field_1154[i].field_00 / 512 - 6,
                           dat_33706a.field_1154[i].field_04 / 512 - 11,
                           13, 12);
            }
        }
    }
}

/* 0x13262c: whether any of five points of the landscape on a diagonal is
 * solid, from 2 left of and 5 above (field_18e2, field_18e6) over 4 down to
 * the right. No call of it and no pointer to it was found, and the code map
 * does not list it. Differs: ours has x, y and the y to stop at in other
 * registers, and sets found to 0 sooner; alone, the last jump as well. */
int sub_13262c(void)
{
    int i, x, y, found;

    found = 0;
    x = dat_33706a.field_18e2 / 4 - 2;
    y = dat_33706a.field_18e6 / 4 - 5;
    for (i = 0; i < 5 && !found; i++)
        found = SOLID(x + i, y + i);
    return found;
}

/* 0x1326e5: the step from (x, y) towards (to_x, to_y), all in 1/512 pixel: 512
 * along the axis with more pixels to go, y if they are equal, and along
 * the other the share of it. Kept, not matched: as 0x132537. */
void sub_1326e5(int x, int y, int to_x, int to_y, int *step_x, int *step_y)
{
    int dx, dy;

    dx = (to_x - x) / 512;
    dy = (to_y - y) / 512;
    if (abs(dx) > abs(dy)) {
        if (x < to_x)
            *step_x = 0x200;
        else
            *step_x = -0x200;
        if (dx == 0)
            dx = 1;
        *step_y = (dy << 9) / abs(dx);
    } else {
        if (y < to_y)
            *step_y = 0x200;
        else
            *step_y = -0x200;
        if (dy == 0)
            dy = 1;
        *step_x = (dx << 9) / abs(dy);
    }
}
