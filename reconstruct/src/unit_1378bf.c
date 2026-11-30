/* WRMS.EXE (Worms, Team17, 1995), code object, 0x1378bf-0x13865e: more of the
 * translation unit of unit_1354cc.c, after unit_136c28.c: it holds the
 * epilogue at 0x138449, in 0x1383eb, which 0x1354cc, 0x1365b1, 0x136c28,
 * 0x1378bf and 0x137d29 jump to. Inferred: the computer player's walking. The
 * code map does not list 0x1383c2, for which no caller was found; bytematch.py
 * has it in UNLISTED. */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>

#include "worms.h"

/* 0x1378bf: if the team has one of 0x137585's weapons, walks the ground in
 * thought from dat_1726d0's worm towards dir, over up to 3/4 of field_18d2
 * pixels: it stops within 32 pixels of an entry of field_0118, at a drop or
 * climb of more than 32, under something solid, or where 0x1116ed's slope is
 * too steep. The first worm of another team it comes within 8 pixels of turns
 * it round, to aim at where it did so, up to 8 times dat_1726d8 pixels on the
 * new way. 1 if the walk ends further than 64 less 16 times dat_1726d8 pixels
 * from that aim and 0x137600 holds. Kept, not matched: alone it differs in the
 * end only, a jump to the epilogue at 0x138449; in a copy of unit_1354cc.c
 * with unit_136c28.c and this file appended, only that jump's distance
 * differs. */
int sub_1378bf(int dir)
{
    int y, count, state, old_y, top_y, energy, slope, d, x;

    if (!sub_137585())
        return 0;
    x = dat_33706a.field_04d8[dat_1726d0].field_18 / 512;
    y = dat_33706a.field_04d8[dat_1726d0].field_1c / 512;
    count = dat_33706a.field_18d2 * 3 / 4;
    dat_35b980 = x;
    dat_35b984 = x;
    dat_35b970 = 8;
    dat_35b974 = 8;
    dat_35b97c = -1;
    dat_33706a.field_1864 = (1 << dat_1726d0) ^ 0xffff;
    state = 1;
    while (state != 0 && x > 0 && x < 960 && y < 378
           && sub_135572(x, y - 8) > 0x400 && count > 0) {
        if (state == 1) {
            energy = sub_1357f1(x, y, 0x40);
            if (energy != 0) {
                dat_35b984 = x;
                dir = -dir;
                dat_35b97c = energy;
                dat_35b984 += sub_135992(0, dat_1726d8 * 8) * dir;
                state = 2;
            }
        }
        x += dir;
        old_y = y;
        while (!(SOLID(x, y)) && y < 400)
            y++;
        if (y - old_y > 32)
            state = 0;
        top_y = y;
        while (SOLID(x, y) && y > 0)
            y--;
        if (top_y - y > 32)
            state = 0;
        if (SOLID(x, y - 8))
            state = 0;
        slope = sub_1116ed(x, y, &dat_35ba14, &dat_35ba10, dir);
        if (slope <= -0x20000 || slope > 0x20000)
            state = 0;
        count--;
    }
    dat_33706a.field_1864 = 0xffff;
    if (dat_35b97c >= 0) {
        dat_35b978 = x;
        d = dat_35b984 - x;
        if (d < 0)
            d = -d;
        if (d > 64 - dat_1726d8 * 16 && sub_137600())
            return 1;
    }
    return 0;
}

/* 0x137c20: a step of walking dat_1726d0's worm to target by the keys,
 * rightwards if dir is above 0: presses the key while short of it, and counts
 * dat_35b970 down while the worm does not get further, to 0 at the target.
 * Once it is 0, returns 1 after the worm has rested, field_10, field_14,
 * field_28 and field_3c all 0, for dat_35b974's count, and sets both counts
 * to 8 again. */
int sub_137c20(int target, int dir)
{
    int x;

    if (dat_35b970 <= 0) {
        if (dat_33706a.field_04d8[dat_1726d0].field_3c == 0
            && dat_33706a.field_04d8[dat_1726d0].field_10 == 0
            && dat_33706a.field_04d8[dat_1726d0].field_14 == 0
            && dat_33706a.field_04d8[dat_1726d0].field_28 == 0) {
            if (dat_35b974-- <= 0) {
                dat_35b970 = 8;
                dat_35b974 = 8;
                return 1;
            }
        } else {
            dat_35b974 = 8;
            return 0;
        }
    } else {
        x = dat_33706a.field_04d8[dat_1726d0].field_18 / 512;
        if (dir > 0) {
            if (x <= dat_35b980)
                dat_35b970--;
            else
                dat_35b970 = 8;
            if (x < target)
                dat_342bd8[0x4d] = 1;
            else
                dat_35b970 = 0;
        } else {
            if (x >= dat_35b980)
                dat_35b970--;
            else
                dat_35b970 = 8;
            if (x > target)
                dat_342bd8[0x4b] = 1;
            else
                dat_35b970 = 0;
        }
        dat_35b980 = x;
    }
    return 0;
}

/* 0x137d29: walks the ground in thought from dat_1726d0's worm towards dir,
 * as 0x1378bf does, with a jump where the ground 16 pixels ahead is too steep
 * to walk up. Of the places walked to before the first jump the one of most
 * 0x13591b is kept, with 0x10000000 more if 0x135ce5 holds above it and
 * 0x1000000 more if 0x135d42 is above 32 (its count starts as the score:
 * see 0x135d42); the best starts at 0 near a crate. With dat_1726f8 set it
 * walks from where it last did, up to 1024 pixels, keeps nothing and plots
 * the way on the screen, 0xff short of dat_35b95c and 0xfe from it on. On
 * landing it takes off each part of the position, which is in 1/512 pixel,
 * the pixel's number over 512, here as in the original. Differs in registers,
 * stack slots and the order operands are loaded in; it ends in a jump to the epilogue at
 * 0x138449. */
void sub_137d29(int dir)
{
    int x, y, px, py, vx, vy, count, jumping, state, old_y, top_y, score;
    int slope, sx, sy, colour;

    x = dat_33706a.field_04d8[dat_1726d0].field_18;
    y = dat_33706a.field_04d8[dat_1726d0].field_1c;
    if (dat_1726f8 == 0 && dir < 0) {
        dat_35b964 = x / 512;
        dat_35b95c = x / 512;
        dat_35b960 = 0;
        dat_35b968 = 8;
        dat_35b96c = 8;
    }
    count = dat_33706a.field_18d2 * 3 / 4;
    if (dat_1726f8 != 0) {
        count = 1024;
        x = dat_1726f0;
        y = dat_1726f4;
    } else {
        dat_1726f0 = x;
        dat_1726f4 = y;
    }
    px = x;
    x /= 512;
    py = y;
    y /= 512;
    px -= x << 9;
    py -= y << 9;
    dat_33706a.field_1864 = (1 << dat_1726d0) ^ 0xffff;
    jumping = 0;
    state = 1;
    while (state != 0 && x > 0 && x < 960 && y < 378
           && sub_135572(x, y - 8) > 0x400 && count > 0) {
        if (jumping == 0) {
            if (dat_1726f8 == 0) {
                if (sub_1355d6(x, y) < 0x40)
                    dat_35b960 = 0;
                score = sub_13591b(x, y, dat_33706a.field_1864);
                if (sub_135ce5(x, y - 8))
                    score += 0x10000000;
                if (sub_135d42(x, y - 8) > 32)
                    score += 0x1000000;
                if (score > dat_35b960) {
                    dat_35b95c = x;
                    dat_35b958 = y;
                    dat_35b960 = score;
                    dat_35b954 = dir;
                }
            }
            x += dir;
            old_y = y;
            while (!(SOLID(x, y)) && y < 400)
                y++;
            if (y - old_y > 32)
                state = 0;
            top_y = y;
            while (SOLID(x, y) && y > 0)
                y--;
            if (top_y - y > 32)
                state = 0;
            if (SOLID(x, y - 8))
                state = 0;
            if (state != 0
                && sub_1116ed(x + (dir << 4), y, &dat_35ba14, &dat_35ba10,
                              dir) <= -0x20000) {
                px += x << 9;
                py += y << 9;
                jumping = 1;
                vx = dir * 486;
                vy = -1023;
            }
        } else {
            py += vy;
            vy += dat_33706a.field_1952;
            px += vx;
            x = px / 512;
            y = py / 512;
            if (SOLID(x, y + 1)) {
                px -= x / 512;
                py -= y / 512;
                jumping = 0;
            }
            if (vy > 0x600 || SOLID(x, y - 16) || SOLID(x, y))
                state = 0;
        }
        if (jumping == 0) {
            slope = sub_1116ed(x, y, &dat_35ba14, &dat_35ba10, dir);
            if (slope <= -0x20000 || slope > 0x100000)
                state = 0;
        }
        count--;
        if (dat_1726f8 != 0) {
            sx = x - dat_33706a.field_1b32 / 4;
            sy = y - dat_33706a.field_1b36 / 4;
            colour = 0xff;
            if (dir < 0 && x <= dat_35b95c)
                colour = 0xfe;
            if (dir > 0 && x >= dat_35b95c)
                colour = 0xfe;
            if (sx >= 0 && sx < 320 && sy >= 0 && sy < 168)
                dat_25b2f0[sy * 320 + sx] = colour;
        }
    }
    dat_33706a.field_1864 = 0xffff;
}

/* 0x1383c2: draws 0x137d29's walk both ways. No caller was found. */
void sub_1383c2(void)
{
    dat_1726f8 = 1;
    sub_137d29(-1);
    sub_137d29(1);
    dat_1726f8 = 0;
}

/* 0x1383eb: a step of walking dat_1726d0's worm by the keys to the place
 * 0x137d29 kept: presses right or left, and the key of scan code 0x1c (to
 * jump, inferred) when still over 32 pixels short and the ground 16 pixels
 * ahead is too steep. dat_35b968 counts down while the worm stands on solid
 * ground and gets no further, to 0 at the place. Once it is 0, returns 1
 * after the worm has rested for dat_35b96c's count, as 0x137c20 does, but
 * sets neither count again. Differs in where the
 * epilogue lies and in two tails: the original has it after the first `return
 * 1`, ours at the end; the original stores dat_35b964 once more, in the branch
 * of a worm off the ground, and keeps its own copy of the clearing of
 * dat_35b968 after the walk to the right, which ours merges. It holds the unit's
 * epilogue. */
int sub_1383eb(void)
{
    int x, y;

    if (dat_35b968 <= 0) {
        if (dat_33706a.field_04d8[dat_1726d0].field_3c == 0
            && dat_33706a.field_04d8[dat_1726d0].field_10 == 0
            && dat_33706a.field_04d8[dat_1726d0].field_14 == 0
            && dat_33706a.field_04d8[dat_1726d0].field_28 == 0) {
            if (dat_35b96c-- <= 0)
                return 1;
        } else {
            dat_35b96c = 8;
            return 0;
        }
    } else {
        x = dat_33706a.field_04d8[dat_1726d0].field_18 / 512;
        y = dat_33706a.field_04d8[dat_1726d0].field_1c / 512;
        if (dat_33706a.field_04d8[dat_1726d0].field_3c != 0) {
            if (dat_35b954 > 0) {
                if (dat_33706a.field_04d8[dat_1726d0].field_10 < 0)
                    dat_35b968 = 0;
            } else {
                if (dat_33706a.field_04d8[dat_1726d0].field_10 > 0)
                    dat_35b968 = 0;
            }
        } else if (dat_35b954 > 0) {
            if (x <= dat_35b964) {
                if (SOLID(x, y + 1))
                    dat_35b968--;
            } else {
                dat_35b968 = 8;
            }
            if (x < dat_35b95c) {
                dat_342bd8[0x4d] = 1;
                if (dat_35b95c - x > 32
                    && sub_1116ed(x + 16, y, &dat_35ba14, &dat_35ba10, 1)
                       <= -0x20000)
                    dat_342bd8[0x1c] = 1;
            } else {
                dat_35b968 = 0;
            }
        } else {
            if (x >= dat_35b964) {
                if (SOLID(x, y + 1))
                    dat_35b968--;
            } else {
                dat_35b968 = 8;
            }
            if (x > dat_35b95c) {
                dat_342bd8[0x4b] = 1;
                if (x - dat_35b95c > 32
                    && sub_1116ed(x - 16, y, &dat_35ba14, &dat_35ba10, -1)
                       <= -0x20000)
                    dat_342bd8[0x1c] = 1;
            } else {
                dat_35b968 = 0;
            }
        }
        dat_35b964 = x;
    }
    return 0;
}
