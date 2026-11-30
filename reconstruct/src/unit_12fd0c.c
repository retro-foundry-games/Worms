/* WRMS.EXE (Worms, Team17, 1995), code object, 0x12fd0c-0x1303cb: the unit of
 * unit_12a0c2.c goes on here (docs/units.md): what a blast leaves behind and
 * the blasts' tick, and a shot's end. A file of its own because with 0x12fd0c
 * in unit_12a0c2.c ours keeps the shared epilogue in 0x12fc28 and no longer in
 * 0x12a1eb, and routines there that match read DIFF by the distances of their
 * jumps. Routines here jump into epilogues and calls there, and read DIFF
 * alone: judge them with this file's text, after its include, appended to
 * unit_12a0c2.c. */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>

#include "worms.h"

/* 0x12fd0c: the same for a size from 32 to 49: 41 by 41, and 12 pieces. Kept,
 * not matched: joined, only the distance of its last jump, to 0x12fc28's call,
 * differs, by the two bytes ours of 0x12fc28 is then longer. */
void sub_12fd0c(int n)
{
    sub_12f62b(dat_33706a.field_1794[n].field_00 / 512 + 24,
               dat_33706a.field_1794[n].field_04 / 512, n, 47);
    sub_12f9ca(dat_33706a.field_1794[n].field_00 + 0x3000,
               dat_33706a.field_1794[n].field_04 + 0x4000, n, 64);
    sub_12f6c3(dat_33706a.field_1794[n].field_00 + 0x3000,
               dat_33706a.field_1794[n].field_04 + 0x4000, n, 12);
    sub_12f526(dat_201db0[545] + 200, dat_2addb0,
               dat_33706a.field_1794[n].field_00 / 512 - 2,
               dat_33706a.field_1794[n].field_04 / 512 + 6, 41, 41, 320, 960);
}

/* 0x12fdeb: the same for a size below 32: 25 by 25, half the particles and 8
 * pieces. Kept, not matched, as 0x12fd0c. */
void sub_12fdeb(int n)
{
    sub_12f62b(dat_33706a.field_1794[n].field_00 / 512 + 12,
               dat_33706a.field_1794[n].field_04 / 512, n, 21);
    sub_12f9ca(dat_33706a.field_1794[n].field_00 + 0x1800,
               dat_33706a.field_1794[n].field_04 + 0x4000, n, 32);
    sub_12f6c3(dat_33706a.field_1794[n].field_00 + 0x1800,
               dat_33706a.field_1794[n].field_04 + 0x4000, n, 8);
    sub_12f526(dat_201db0[545] + 168, dat_2addb0,
               dat_33706a.field_1794[n].field_00 / 512 - 2,
               dat_33706a.field_1794[n].field_04 / 512 + 10, 25, 25, 320, 960);
}

/* 0x12feca: a tick. Counts dat_17220c down, and as it ends plays sound 17 one
 * time in eight. Moves the particles and pieces of the eight sets; both put
 * what is returned, field_1b12, into dat_1fd090, the pieces too, whose own
 * flags in dat_35b5b0 stay set. Then steps the entries of field_1794 in use,
 * with field_08 their age and field_0c their size: at 2 an entry pushes what is
 * near it and blasts the worms, at 5 it leaves its mark by its size, and at 10
 * it ends. Kept, not matched: only the end differs. The original jumps to the
 * add esp, 0xc that ends 0x12a0c2; ours of that has a frame of 0x10, so this
 * keeps its own. */
void sub_12feca(void)
{
    int i;

    if (dat_17220c != 0) {
        dat_17220c--;
        if (dat_17220c == 0 && sub_128021(0, 7) == 0)
            sub_13b472(17, sub_1183b9(0x3c000), 255, dat_33706a.field_1876);
    }
    i = 0;
    while (i < 8) {
        if (dat_1fd090[i] != 0)
            dat_1fd090[i] = sub_12fa63(i * 128);
        if (dat_35b5b0[i] != 0)
            dat_1fd090[i] = sub_12f760(i * 16);
        if (dat_33706a.field_1794[i].field_00 != 0) {
            dat_33706a.field_1b12 = 50;
            dat_33706a.field_1794[i].field_08++;
            if (dat_33706a.field_1794[i].field_08 >= 10)
                dat_33706a.field_1794[i].field_00 = 0;
            if (dat_33706a.field_1794[i].field_08 == 2) {
                int size;

                size = dat_33706a.field_1794[i].field_0c;
                if ((dat_171a40 == 0 && size != 23 && size != 56
                     && dat_33706a.field_19d6 == 0)
                    || (dat_171a40 != 0 && size != 34 && size != 84
                        && dat_33706a.field_19d6 == 0))
                    sub_12f32a(dat_33706a.field_1794[i].field_00,
                               dat_33706a.field_1794[i].field_04, size);
                sub_12f20d(dat_33706a.field_1794[i].field_00,
                           dat_33706a.field_1794[i].field_04, size);
                sub_12f422(dat_33706a.field_1794[i].field_00,
                           dat_33706a.field_1794[i].field_04, size);
                sub_12e78f(dat_33706a.field_1794[i].field_00,
                           dat_33706a.field_1794[i].field_04, size,
                           dat_33706a.field_1794[i].field_10,
                           dat_33706a.field_1794[i].field_14);
            }
            if (dat_33706a.field_1794[i].field_08 == 5) {
                if (dat_33706a.field_1794[i].field_0c >= 50)
                    sub_12fc28(i);
                else if (dat_33706a.field_1794[i].field_0c >= 32)
                    sub_12fd0c(i);
                else
                    sub_12fdeb(i);
            }
        }
        i++;
    }
}

/* 0x13009b: a shot's end: clears a shape 21 by 21 out of the landscape and,
 * if solid, takes set 0 for 128 particles thrown away from the way the shot
 * went. Then a blast of 20 pixels with the current worm's field_70, and
 * pushes. The particles are placed back by a 1024th of -1 or 1, which is
 * nothing. Kept, not matched: MATCH joined; alone, the jump into 0x12b335's
 * epilogue differs. */
void sub_13009b(int x, int y, int speed_x, int speed_y, int solid)
{
    int i, side;

    sub_12f526(dat_201db0[545] + 144, dat_2addb0, x / 512 - 10,
               y / 512 - 10, 21, 21, 320, 960);
    if (speed_x > 0)
        side = -1;
    else
        side = 1;
    x += 0xc00;
    y += 0x400;
    if (solid != 0) {
        dat_1fd090[0] = 1;
        for (i = 0; i < 128; i++) {
            dat_1d0f50[i].x = x - side / 1024;
            dat_1d0f50[i].y = y - speed_y / 1024;
            dat_1d0f50[i].speed_x = sub_128021(-0x200, 0x600) * side;
            dat_1d0f50[i].speed_y = sub_128021(-0x400, 0x400);
            dat_1d0f50[i].colour = dat_1fd0b0[sub_128021(0, 3)];
            dat_1d0f50[i].age = 0;
        }
    }
    if (side == 1)
        x += 0x1400;
    x -= 0x2000;
    y -= 0x2000;
    sub_12ec91(x, y, 20, WORM.field_70, 0);
    sub_12f20d(x, y, 20);
    sub_12f422(x, y, 32);
}

/* 0x13020c: another shot's end, with a shape 9 by 9 put back along the speed.
 * The particles are 64 of the first set not in use, or of set 0 if all are,
 * and the blast is of 16 pixels, the pushes 6 above it. Differs: the original
 * keeps the set's number in its frame, from before the first call, and the side
 * in EBP, where speed_x was; ours the other way about, with speed_x saved in
 * the frame. As in 0x12f9ca, it reads the colour at (set * 4 + n) * 4. */
void sub_13020c(int x, int y, int speed_x, int speed_y, int solid)
{
    int i, side, set;

    set = 0;
    sub_12f526(dat_201db0[545] + 128, dat_2addb0,
               x / 512 - 4 - speed_x / 4096, y / 512 - 4 - speed_y / 4096,
               9, 9, 320, 960);
    if (speed_x > 0)
        side = -1;
    else
        side = 1;
    for (i = 0; i < 8; i++) {
        if (dat_1fd090[i] == 0) {
            set = i;
            i = 8;
        }
    }
    y += 0x400;
    if (solid != 0) {
        dat_1fd090[set] = 1;
        for (i = set * 128; i < set * 128 + 64; i++) {
            dat_1d0f50[i].x = x;
            dat_1d0f50[i].y = y;
            dat_1d0f50[i].speed_x = sub_128021(-0x200, 0x600) * side;
            dat_1d0f50[i].speed_y = sub_128021(-0x400, 0x400);
            dat_1d0f50[i].colour = dat_1fd0b0[set * 4 + sub_128021(0, 3)];
            dat_1d0f50[i].age = 0;
        }
    }
    x += 0xc00;
    if (side == 1)
        x += 0x1400;
    y -= 0x1000;
    x -= 0x2000;
    sub_12ec91(x, y, 16, WORM.field_70, 0);
    y -= 0xc00;
    sub_12f20d(x, y, 16);
    sub_12f422(x, y, 32);
}
