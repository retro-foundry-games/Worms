/* WRMS.EXE (Worms, Team17, 1995), code object, 0x123212-0x123607: the
 * countdowns of the screen that asks about the saved settings, and the screen
 * of the worms' ranking. It continues the translation unit of unit_1204e4.c:
 * its functions jump among that unit's epilogues. */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>

#include "worms.h"

/* Ticks until the screen closes after an action, and the action that is about
 * to be done: 1 saves and 2 loads, in the low half, once the high half, a
 * countdown, is used up. dat_171f77 is what was chosen. */
extern int32_t dat_171f7f, dat_171f7b, dat_171f77;
/* The eight lines of the ranking. */
extern char *dat_171f83[8];

/* The ranking: per worm of dat_1709e0, which it is (team in the high half,
 * name number in the low) and its score, field_5a of it in the low half and
 * in the high half field_5a as a percentage of field_96 (inferred). */
typedef struct {
    int32_t worm;
    int32_t score;
} rank_t;
typedef char rank_size[sizeof(rank_t) == 8 ? 1 : -1];
extern rank_t dat_3439bc[80];

extern char dat_161730[], dat_16173e[], dat_16174d[], dat_16175c[];

extern int sub_122fdf(void);
extern int sub_123037(void);
extern void sub_12307c(void);

void sub_12334b(void);
void sub_12356b(void);

/* 0x123212: one tick of the screen that asks: counts down to the action and
 * to leaving, and else, with the button held, takes the answer. Only the ends
 * differ: the original's jumps go to the epilogue in 0x120d73. */
void sub_123212(void)
{
    if (dat_171f7f != 0) {
        dat_171f7f--;
        if (dat_171f7f == 0) {
            dat_171cf8 = 0;
            dat_171d1d = 12;
        }
    } else if (dat_171f7b != 0) {
        if (dat_171f7b > 2) {
            dat_171f7b -= 0x10000;
        } else {
            if (dat_171f7b == 1)
                sub_122fdf();
            if (dat_171f7b == 2)
                sub_123037();
            dat_171cf8 = 0;
            dat_171d1d = 12;
        }
    } else if (dat_3354e0 != 0) {
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 1) {
            switch (dat_171f77) {
            case 0:
                dat_171f7b = 0x20001;
                sub_1208f1(114, dat_161730);
                break;
            case 1:
                dat_171f7b = 0x20002;
                sub_1208f1(114, dat_16173e);
                break;
            case 2:
                sub_12307c();
                dat_171cf8 = 0;
                dat_171d1d = 12;
                break;
            }
        }
        if (sub_120b1c(dat_171cc4, dat_171cc8) == 2) {
            dat_171cf8 = 0;
            dat_171d1d = 12;
        }
    }
}

/* 0x12334b: ranks the 80 worms of dat_1709e0, those with field_96 at 0 last,
 * and writes the first eight into the lines: the worm's name, the team's and
 * the points, with a '-' before them if the score is negative. The original
 * has a frame 4 bytes smaller than ours: ours spills where a worm's name
 * starts while copying the names. It also steps the two team counters through
 * registers, ours in memory, enters the loop that skips spaces at its test,
 * and ends in a jump to the epilogue in 0x121a9b. */
void sub_12334b(void)
{
    int team, worm, i, j, n, swapped;
    rank_t swap;

    n = 0;
    for (team = 0; team < 20; team++) {
        for (worm = 1; worm < 5; worm++) {
            dat_3439bc[n].worm = team << 16 | worm;
            if (dat_1709e0[team].field_96[worm] != 0) {
                dat_3439bc[n].score =
                    (dat_1709e0[team].field_5a[worm] * 100
                     / dat_1709e0[team].field_96[worm]) << 16
                    | dat_1709e0[team].field_5a[worm];
                if (dat_3439bc[n].score > 9999 << 16)
                    dat_3439bc[n].score =
                        dat_1709e0[team].field_5a[worm] | 9999 << 16;
            } else {
                dat_3439bc[n].score = 0xf0000001;
            }
            n++;
        }
    }
    while (n != 0) {
        n = 0;
        for (i = 0; i < 79; i++) {
            if (dat_3439bc[i].score < dat_3439bc[i + 1].score) {
                swap = dat_3439bc[i];
                dat_3439bc[i] = dat_3439bc[i + 1];
                dat_3439bc[i + 1] = swap;
                n = 1;
            }
        }
    }
    for (i = 0; i < 8; i++) {
        if (dat_3439bc[i].score != 0xf0000001) {
            team = dat_3439bc[i].worm >> 16;
            worm = dat_3439bc[i].worm & 0xffff;
            for (j = 0; j < 16; j++) {
                dat_171f83[i][j] = dat_1709e0[team].name[worm][j];
                if (j < 8)
                    dat_171f83[i][17 + j] = dat_1709e0[team].name[0][j];
            }
            sub_121013(dat_171f83[i] + 25, dat_3439bc[i].score >> 16, 5);
            for (j = 25; dat_171f83[i][j] == ' ' && j < 30; j++)
                ;
            if (dat_3439bc[i].score < 0)
                dat_171f83[i][j - 1] = '-';
        } else {
            for (j = 0; j < 16; j++) {
                dat_171f83[i][j] = '-';
                if (j < 8)
                    dat_171f83[i][17 + j] = '-';
            }
            sub_121013(dat_171f83[i] + 25, 0, 5);
        }
    }
}

/* 0x12356b: draws the ranking. Only the end differs: the original jumps to the
 * last call of 0x1220a0. */
void sub_12356b(void)
{
    int y, i;

    sub_127cb1();
    dat_3590ac = 0;
    sub_12092c(160, 0, dat_16174d);
    sub_12092c(160, 24, dat_16175c);
    for (i = 0, y = 42; i < 8; i++, y += 12)
        sub_12092c(160, y, dat_171f83[i]);
    sub_120aa3(160, 144, dat_161611);
}

/* 0x1235c8: ranks the worms and opens the screen. Only the end differs: the
 * original jumps into 0x122366. */
void sub_1235c8(void)
{
    dat_171cc4 = 160;
    dat_171cc8 = 150;
    sub_12334b();
    sub_12356b();
    dat_171d1d = 16;
    dat_171cf0 = 168;
    dat_171cf4 = -168;
    dat_171cf8 = 1;
    dat_171cfc = dat_33706a.field_1b1a;
}
