/* WRMS.EXE (Worms, Team17, 1995), code object, 0x11158f-0x111dc5. */
/* wcc-flags: -zq -oax -s -5r */
#include <stdint.h>

#include "worms.h"

/* One queued message. */
typedef struct {
    char *text;
    int32_t n;
    int32_t time;
} message_t;
STATIC_ASSERT(message_t_size, sizeof(message_t) == 0x0c);

extern int32_t dat_16e07c[4];
extern char *dat_16e0e0[];
extern uint8_t dat_16e03b[4][16];
typedef struct {
    int32_t field_00;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    int32_t field_10;
} queue_state_t;
STATIC_ASSERT(queue_state_t_size, sizeof(queue_state_t) == 0x14);

extern queue_state_t dat_16f364;
extern int32_t dat_17223c;
extern message_t dat_174f48[4];
extern uint16_t dat_196350[][480];
extern uint8_t dat_1c6a50[];
extern uint8_t dat_1cdd50[];
extern uint8_t dat_1cdda0[];
extern uint8_t dat_1cddf0[];
extern uint8_t dat_1cde40[];
extern uint8_t dat_26def0[];
extern uint8_t dat_2addb0[];
extern int32_t dat_3354e4, dat_3354ec, dat_3354f8, dat_3354fc, dat_33550c;

/* Message templates and their fixed parts, 40 characters each. */
extern char dat_164175[], dat_16419e[], dat_1641c7[];
extern char dat_16427e[], dat_1642a7[], dat_1642d0[];

extern void sub_14a122(const uint8_t *src, uint8_t *dst);

void sub_111915(const char *text, uint8_t *dst);

/* A point of the 960-wide landscape is solid if its pixel is not 128 or its
 * 2x2 cell has one of the bits in dat_33706a.field_1864. */
#define SOLID(x, y)                                                       \
    ((y) > 0 && (uint32_t)(x) < 960 &&                                    \
     ((dat_2addb0[(y) * 960 + (x)] != 128) |                              \
      (dat_196350[(y) / 2][(x) / 2] & dat_33706a.field_1864)))

/* 0x11158f: the original has a byte-fill loop where this build calls
 * __STOSB; its loop registers differ and its epilogue is at 0x111478. */
void sub_11158f(void)
{
    const uint8_t *font;
    uint8_t *dst;
    int i;
    int team;
    int j;

    for (i = 0; i < 1920; i++)
        dat_1cdd50[i] = 0x80;
    for (team = 0; team < 4; team++) {
        font = dat_2ac1f0 + team * 1776;
        dst = dat_1cdd50 + team * 80;
        for (j = 0; j < 16; j++)
            sub_111245(dat_16e03b[team][j], dst + j * 5, font);
    }
}

/* 0x11162c: y/width temporaries use different registers, and the original
 * shares the epilogue at 0x111478 outside this unit. */
void sub_11162c(int y)
{
    sub_118117(dat_1cdd50, dat_25b2f0, 18, y - 6, dat_16e07c[0], 6, 320, 320);
    sub_118117(dat_1cdda0, dat_25b2f0, 304 - dat_16e07c[1], y - 6, dat_16e07c[1], 6, 320, 320);
    sub_118117(dat_1cddf0, dat_25b2f0, 18, y + 15, dat_16e07c[2], 6, 320, 320);
    sub_118117(dat_1cde40, dat_25b2f0, 304 - dat_16e07c[3], y + 15, dat_16e07c[3], 6, 320, 320);
}

/* 0x1116ed: four steps of dx along the ground from (x, y). The cell-map
 * addressing agrees; mask operands and output/loop registers still differ. */
int sub_1116ed(int x, int y, int *out_x, int *out_y, int dx)
{
    int i;
    int start;

    start = y;
    for (i = 0; i < 4; i++) {
        x += dx;
        if (SOLID(x, y)) {
            while (SOLID(x, y) && y > 0)
                y--;
        } else {
            while (!SOLID(x, y) && y < 400)
                y++;
            y--;
        }
    }
    *out_x = x;
    *out_y = y;
    if (SOLID(x, y - 4))
        return -0x20001;
    return ((y - start) << 16) / 4;
}

/* 0x111915: 40 characters of the 8-wide font. */
void sub_111915(const char *text, uint8_t *dst)
{
    int i;
    int c;

    for (i = 0; i < 40; i++) {
        c = (uint8_t)text[i];
        if (c == 0)
            c = ' ';
        sub_14a122(dat_26def0 + (c - 32) * 8, dst + i * 8);
    }
    dat_33550c = 0;
    dat_3354ec = 0;
    if (dat_17223c)
        dat_3354fc = 25;
    else
        dat_3354fc = 50;
    dat_3354e4 = 0;
}

/* 0x111989: queues a message. The second argument is not used. */
void sub_111989(char *text, int unused, int n, int time)
{
    dat_174f48[dat_16f364.field_00].n = n;
    dat_174f48[dat_16f364.field_00].text = text;
    dat_174f48[dat_16f364.field_00++].time = time;
    dat_16f364.field_00 %= 4;
    dat_16f364.field_04++;
}

/* 0x1119dd: shows the oldest queued message. Queue/rendering locals use
 * different registers and stack slots; the epilogue at 0x111478 is external. */
void sub_1119dd(void)
{
    char *text;
    int n;
    int time;
    int pos;
    int i;

    text = dat_174f48[dat_16f364.field_08].text;
    n = dat_174f48[dat_16f364.field_08].n;
    time = dat_174f48[dat_16f364.field_08].time;
    dat_16f364.field_08++;
    dat_16f364.field_08 %= 4;
    dat_16f364.field_0c++;
    if (text == dat_164175) {
        pos = (40 - (dat_33706a.field_04d8[n].field_54 + 8)) / 2;
        for (i = 0; i < 40; i++)
            text[i] = ' ';
        for (i = 0; i < 9; i++)
            text[pos + i] = dat_16427e[i];
        for (i = 0; i < dat_33706a.field_04d8[n].field_54; i++)
            text[pos + 8 + i] = dat_16df3a[n][i];
    }
    if (text == dat_16419e) {
        pos = (40 - (dat_33706a.field_04d8[n].field_54 + 14)) / 2;
        for (i = 0; i < 40; i++)
            text[i] = ' ';
        for (i = 0; i < dat_33706a.field_04d8[n].field_54; i++)
            text[pos + i] = dat_16df3a[n][i];
        for (i = 0; i < 14; i++)
            text[pos + dat_33706a.field_04d8[n].field_54 + 1 + i] = dat_1642a7[i];
    }
    if (text == dat_1641c7) {
        /* dat_16e07c is a team name's width in pixels, 5 a character. */
        pos = (40 - (dat_16e07c[n / 4] / 5 + 22)) / 2;
        for (i = 0; i < 40; i++)
            text[i] = ' ';
        for (i = 0; i < dat_16e07c[n / 4] / 5; i++)
            text[pos + i] = dat_16e03b[n / 4][i];
        for (i = 0; i < 22; i++)
            text[pos + dat_16e07c[n / 4] / 5 + i] = dat_1642d0[i];
    }
    sub_111915(text, dat_1c6a50);
    dat_3354fc = time;
}

/* 0x111c5c: one tick of the message line. Several globals use different
 * registers, and the original shares the external epilogue at 0x111478. */
void sub_111c5c(void)
{
    if (dat_16f364.field_04 > dat_16f364.field_0c && (dat_3354e4 == 2 || dat_16f364.field_10 == 0)) {
        dat_16f364.field_10 = 1;
        sub_1119dd();
    } else if (dat_3354e4 == 2) {
        if (dat_17278c) {
            dat_16f364.field_10 = 0;
            dat_3354f8 %= 16;
            sub_111915(dat_16e0e0[++dat_3354f8], dat_1c6a50);
            dat_3354fc = 100;
        } else {
            dat_16f364.field_10 = 0;
        }
    }
    if (dat_3354fc == -1)
        dat_16f364.field_10 = 0;
    if (dat_16f364.field_10 && dat_3354fc != -1)
        dat_33706a.field_1b12 = 50;
    if (dat_3354e4 == 1 && dat_3354fc > 0)
        dat_3354fc--;
    if (dat_3354fc != 0 && dat_3354e4 == 0) {
        dat_33550c += 256;
        if (dat_33550c > 0x1400) {
            dat_33550c = 0x1400;
            dat_3354e4 = 1;
        }
    }
    if (dat_3354fc == 0 && dat_3354e4 != 0) {
        dat_33550c -= 256;
        if (dat_33550c < 0) {
            dat_33550c = 0;
            dat_3354e4 = 2;
        }
    }
}
