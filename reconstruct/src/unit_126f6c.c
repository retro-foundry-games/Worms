/* WRMS.EXE (Worms, Team17, 1995), code object, 0x126f6c-0x127616: what is
 * counted per worm after a turn, the start of a match, the wait before a
 * demonstration starts, and who has won a round. It continues the translation
 * unit of unit_120417.c (docs/units.md). */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>

#include "worms.h"

/* Per side: how many worms it has lost; a count that only 0x1270df is seen to
 * clear (0x126def clears the first two); what other sides lost in its turns;
 * and how many worms it had after the last turn. dat_34366c is also written, as
 * two int32_t, by unit_120417.c. */
extern int32_t dat_34365c[4], dat_34366c[4], dat_34367c[4], dat_34368c[4];
/* 4 less dat_172123, or 0 once the match is decided (0x127483). */
extern int32_t dat_172127;
/* Seconds of 50 ticks without a press before a demonstration starts
 * (inferred), the tick that wait began at, and a flag that holds it off. */
extern int32_t dat_171cb8, dat_1721d8, dat_171ccc;
extern int32_t dat_16df32;

/* The initial values of 0x127338's counts. */
typedef struct {
    int32_t n[4];
} counts4_t;
extern const counts4_t dat_120404;

void sub_126f6c(int worm);
int sub_1275e1(int team);

/* 0x126f6c: counts what the turn of `worm` did: for every worm still counted
 * whose energy changed, what it lost, and for `worm` what it took from other
 * sides' worms and how many of them it finished off, the most in one turn
 * too. Then adds the turn's time and counts the turn. Kept, not matched (as
 * 0x12721c); only the end differs:
 * the original jumps to the epilogue at 0x12118d, in 0x121069. */
void sub_126f6c(int worm)
{
    int kills, team, i;

    kills = dat_34369c[worm].field_04;
    team = worm / 4;
    for (i = 0; i < dat_16dcd3 * 4; i++) {
        if (dat_34369c[i].field_18 == 1
            && dat_34369c[i].field_00 != dat_33706a.field_04d8[i].field_64) {
            if (i / 4 != team) {
                dat_34369c[worm].field_0c++;
                dat_34369c[worm].field_24 +=
                    dat_34369c[i].field_00 - dat_33706a.field_04d8[i].field_64;
            }
            dat_34369c[i].field_20 +=
                dat_34369c[i].field_00 - dat_33706a.field_04d8[i].field_64;
            dat_34369c[i].field_08++;
            if (dat_33706a.field_04d8[i].field_64 == 0) {
                dat_34369c[i].field_18 = 2;
                dat_34369c[i].field_28++;
                if (i / 4 != team)
                    dat_34369c[worm].field_04++;
                dat_34369c[i].field_10++;
            }
            dat_34369c[i].field_00 = dat_33706a.field_04d8[i].field_64;
        }
    }
    kills = dat_34369c[worm].field_04 - kills;
    if (kills > dat_34369c[worm].field_1c)
        dat_34369c[worm].field_1c = kills;
    dat_34369c[worm].field_14 += dat_1721cc;
    dat_34369c[worm].field_2c++;
}

/* 0x1270df: starts a match: the sides, drawn for a demonstration, else the
 * teams chosen (the bits of dat_3590a4), and its first round. Kept, not
 * matched (as 0x12721c); only the end differs: the original jumps to the
 * epilogue at 0x12118d, in 0x121069. */
void sub_1270df(void)
{
    int i, n;

    sub_11383f();
    dat_16dce7 = 1;
    dat_1720ef = 0;
    if (dat_17278c != 0)
        dat_3590a0 = sub_128021(2, 4);
    if (dat_16f6fc != 0) {
        dat_3590a0 = 2;
        dat_3590a4 |= 0x80000;
    }
    dat_16dcd3 = dat_3590a0;
    dat_16dcff[3].field_08 = 0;
    dat_16dcff[2].field_08 = 0;
    dat_16dcff[1].field_08 = 0;
    dat_16dcff[0].field_08 = 0;
    sub_126f12();
    for (i = 0; i < 4; i++) {
        dat_34366c[i] = 0;
        dat_34367c[i] = 0;
        dat_34365c[i] = 0;
        dat_171d3c[i] = -1;
    }
    if (dat_17278c != 0) {
        n = sub_128021(0, 3);
        for (i = 0; i < dat_16dcd3; i++) {
            dat_171d3c[i] = n + 16;
            n = (n + 1) & 3;
        }
    } else {
        for (i = 0, n = 0; i < dat_16dcd3; i++, n++) {
            while ((dat_3590a4 & (1 << n)) == 0)
                n++;
            dat_171d3c[i] = n;
        }
    }
    sub_124b79();
    sub_126def();
    dat_16df32 = 1;
}

/* 0x12721c: unless dat_16f6c8 is 2 or 3: after dat_171cb8 seconds on a screen
 * of the front end with nothing pressed, starts a demonstration between 2 to
 * dat_1719c4 teams. Kept, not matched: here ours saves EBP where the original
 * saves EDI and holds a few values in other registers (same length); appended
 * to unit_120417.c, with 0x126783 a declaration, it matches (docs/units.md). */
void sub_12721c(void)
{
    int past, i, delay;

    past = dat_171d1d > 1;
    if (dat_16f6c8 == 2 || dat_16f6c8 == 3)
        return;
    delay = dat_171cb8;
    if (dat_33706a.field_18d6 != 0 || past || dat_171d1d >= 20)
        dat_1721d8 = dat_33706a.field_1b1a;
    if (dat_16dcc3 == 0 || dat_171ccc != 0 || dat_1721b4 != 0 || dat_171d29 != 0)
        dat_1721d8 = dat_33706a.field_1b1a;
    if (delay * 50 + dat_1721d8 < (int32_t)dat_33706a.field_1b1a
        && dat_171d1d > 0) {
        dat_17278c = 1;
        dat_3590a0 = sub_135992(2, dat_1719c4);
        dat_3590a4 = 0;
        for (i = 0; i < dat_3590a0; i++)
            dat_3590a4 |= 1 << i;
        dat_171cf8 = 0;
        dat_171d1d = -1;
        sub_120510();
    }
}

/* 0x127338: once a turn is over (another worm is the current one, or the
 * round's tick has stopped), counts what each side lost in it, and calls
 * 0x126f6c for the worm whose turn it was. Returns that worm's successor, -1
 * before the first turn, or -2 once the round is over. Kept, not matched (as
 * 0x12721c); only the end differs: the original jumps to the epilogue at
 * 0x12118e. */
int sub_127338(void)
{
    counts4_t alive = dat_120404;
    int i, lost;

    if (dat_1721c0 == -2)
        return dat_1721c0;
    if (dat_33706a.field_1aaa != 0)
        dat_1721cc = 1;
    if ((dat_33706a.field_1876 != dat_1721c0
         && (int32_t)dat_33706a.field_1b1a >= dat_1721c4)
        || dat_33706a.field_18d6 == 0) {
        if (dat_1721c0 == -1) {
            for (i = 0; i < 4;)
                dat_34368c[i++] = 4;
        } else {
            i = 0;
            while (i < 16) {
                if (dat_33706a.field_04d8[i].field_18 != 0)
                    alive.n[i / 4]++;
                i++;
            }
            for (i = 0; i < dat_16dcd3; i++) {
                lost = dat_34368c[i] - alive.n[i];
                if (lost != 0) {
                    dat_34365c[i] += lost;
                    if (i != dat_1721c0 / 4)
                        dat_34367c[dat_1721c0 / 4] += lost;
                }
                dat_34368c[i] = alive.n[i];
            }
            sub_126f6c(dat_1721c0);
        }
        dat_1721c0 = dat_33706a.field_1876;
        dat_1721cc = 0;
        dat_1721c4 = dat_33706a.field_1b1a;
    }
    if (dat_33706a.field_18d6 == 0) {
        dat_1721c0 = -2;
        dat_1721cc = 0;
    }
    return dat_1721c0;
}

/* 0x127483: orders the sides: those with a worm left by their worms' energy
 * (2000 added for each), the rest by what others lost in their turns; with
 * dat_1719c8 set, only whether a worm is left counts. dat_172123 takes the
 * number that share the first place. While 4 less that is more than 0 and not
 * ruled out by dat_1719c8, returns their bits; else 0. Kept, not matched (as
 * 0x12721c); only the end differs: the original jumps to the end of 0x126f6c
 * at 0x1270d7. */
int sub_127483(void)
{
    int order[4];
    int i, team, swapped, top, winners, t;

    i = 0;
    while (i < 4) {
        if (dat_171d3c[i] >= 0) {
            if (dat_1719c8 != 0)
                order[i] = i;
            else
                order[i] = ((dat_34367c[i] << 4) | i) & 0xff;
        } else {
            order[i] = -1;
        }
        i++;
    }
    for (i = 0; i < 16; i++) {
        if (dat_33706a.field_04d8[i].field_18 != 0
            && dat_33706a.field_04d8[i].field_7c == 0) {
            team = i / 4;
            if (dat_1719c8 != 0)
                order[team] = team + 0x10000;
            else
                order[team] += (dat_33706a.field_04d8[i].field_64 + 2000) << 8;
        }
    }
    swapped = 1;
    while (swapped != 0) {
        swapped = 0;
        for (i = 0; i < 3; i++) {
            if (order[i] < order[i + 1]) {
                t = order[i];
                order[i] = order[i + 1];
                order[i + 1] = t;
                swapped = 1;
            }
        }
    }
    top = order[0] & ~0xf;
    dat_172123 = 0;
    winners = 0;
    if (top != 0) {
        for (i = 0; i < 4; i++) {
            if ((order[i] & ~0xf) == top) {
                winners |= 1 << (order[i] & 0xf);
                dat_172123++;
            }
        }
    }
    dat_172127 = dat_16dcd3 - dat_172123;
    if (dat_1719c8 != 0 && dat_172123 > 1)
        dat_172127 = 0;
    if (dat_172127 > 0)
        return winners;
    dat_172127 = 0;
    return 0;
}

/* 0x1275e1: how many of a team's four worms have field_18 clear. No caller was
 * found. */
int sub_1275e1(int team)
{
    int i, n;

    n = 0;
    for (i = team * 4; i < team * 4 + 4; i++) {
        if (dat_33706a.field_04d8[i].field_18 == 0)
            n++;
    }
    return n;
}
