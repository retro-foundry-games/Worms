/* WRMS.EXE (Worms, Team17, 1995), code object, 0x11158f-0x111dc5. */
/* wcc-flags: -zq -oax -s -5r */
#include <stdint.h>

/* 172-byte records, as in unit_110fe9.c. */
typedef struct {
    uint8_t pad_00[0x3c];
    int32_t f_3c;
    uint8_t pad_40[0x6c];
} rec_t;

/* One queued message. */
typedef struct {
    char *text;
    int32_t n;
    int32_t time;
} message_t;

extern int32_t dat_16e07c[4];
extern char *dat_16e0e0[];
extern uint8_t dat_16df3a[16][16];
extern uint8_t dat_16e03b[4][16];
extern int32_t dat_16f364, dat_16f368, dat_16f36c, dat_16f370, dat_16f374;
extern int32_t dat_17223c;
extern int32_t dat_17278c;
extern message_t dat_174f48[4];
extern uint16_t dat_196350[];
extern uint8_t dat_1c6a50[];
extern uint8_t dat_1cdd50[];
extern uint8_t dat_1cdda0[];
extern uint8_t dat_1cddf0[];
extern uint8_t dat_1cde40[];
extern uint8_t dat_25b2f0[];
extern uint8_t dat_26def0[];
extern uint8_t dat_2ac1f0[];
extern uint8_t dat_2addb0[];
extern rec_t dat_33755a[];
extern int32_t dat_3354e4, dat_3354ec, dat_3354f8, dat_3354fc, dat_33550c;
extern uint16_t dat_3388ce;
extern int32_t dat_338b7c;

/* Message templates and their fixed parts, 40 characters each. */
extern char dat_164175[], dat_16419e[], dat_1641c7[];
extern char dat_16427e[], dat_1642a7[], dat_1642d0[];

extern void sub_111245(int c, uint8_t *dst, const uint8_t *font);
extern void sub_118117(const uint8_t *src, uint8_t *dst, int x, int y, int width, int height,
                       int src_pitch, int dst_pitch);
extern void sub_14a122(const uint8_t *src, uint8_t *dst);

void sub_111915(const char *text, uint8_t *dst);

/* A point of the 960-wide landscape is solid if its pixel is not 128 or its
 * 2x2 cell has one of the bits in dat_3388ce. */
#define SOLID(x, y)                                                       \
    ((y) > 0 && (uint32_t)(x) < 960 &&                                    \
     ((dat_2addb0[(y) * 960 + (x)] != 128) |                              \
      (dat_196350[(y) / 2 * 480 + (x) / 2] & dat_3388ce)))

/* 0x11158f */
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

/* 0x11162c */
void sub_11162c(int y)
{
    sub_118117(dat_1cdd50, dat_25b2f0, 18, y - 6, dat_16e07c[0], 6, 320, 320);
    sub_118117(dat_1cdda0, dat_25b2f0, 304 - dat_16e07c[1], y - 6, dat_16e07c[1], 6, 320, 320);
    sub_118117(dat_1cddf0, dat_25b2f0, 18, y + 15, dat_16e07c[2], 6, 320, 320);
    sub_118117(dat_1cde40, dat_25b2f0, 304 - dat_16e07c[3], y + 15, dat_16e07c[3], 6, 320, 320);
}

/* 0x1116ed: four steps of dx along the ground from (x, y). */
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
    dat_174f48[dat_16f364].text = text;
    dat_174f48[dat_16f364].n = n;
    dat_174f48[dat_16f364].time = time;
    dat_16f364++;
    dat_16f364 %= 4;
    dat_16f368++;
}

/* 0x1119dd: shows the oldest queued message. */
void sub_1119dd(void)
{
    char *text;
    int n;
    int time;
    int pos;
    int i;

    text = dat_174f48[dat_16f36c].text;
    n = dat_174f48[dat_16f36c].n;
    time = dat_174f48[dat_16f36c].time;
    dat_16f36c++;
    dat_16f36c %= 4;
    dat_16f370++;
    if (text == dat_164175) {
        pos = (40 - (dat_33755a[n].f_3c + 8)) / 2;
        for (i = 0; i < 40; i++)
            text[i] = ' ';
        for (i = 0; i < 9; i++)
            text[pos + i] = dat_16427e[i];
        for (i = 0; i < dat_33755a[n].f_3c; i++)
            text[pos + 8 + i] = dat_16df3a[n][i];
    }
    if (text == dat_16419e) {
        pos = (40 - (dat_33755a[n].f_3c + 14)) / 2;
        for (i = 0; i < 40; i++)
            text[i] = ' ';
        for (i = 0; i < dat_33755a[n].f_3c; i++)
            text[pos + i] = dat_16df3a[n][i];
        for (i = 0; i < 14; i++)
            text[pos + dat_33755a[n].f_3c + 1 + i] = dat_1642a7[i];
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

/* 0x111c5c: one tick of the message line. */
void sub_111c5c(void)
{
    if (dat_16f368 > dat_16f370 && (dat_3354e4 == 2 || dat_16f374 == 0)) {
        dat_16f374 = 1;
        sub_1119dd();
    } else if (dat_3354e4 == 2) {
        if (dat_17278c) {
            dat_16f374 = 0;
            dat_3354f8 %= 16;
            sub_111915(dat_16e0e0[++dat_3354f8], dat_1c6a50);
            dat_3354fc = 100;
        } else {
            dat_16f374 = 0;
        }
    }
    if (dat_3354fc == -1)
        dat_16f374 = 0;
    if (dat_16f374 && dat_3354fc != -1)
        dat_338b7c = 50;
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
