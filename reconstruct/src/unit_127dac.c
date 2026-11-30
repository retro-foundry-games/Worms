/* WRMS.EXE (Worms, Team17, 1995), code object, 0x127dac-0x128021: the front
 * end's pointer drawn, a check of the credits, the front end's tick and the
 * slide of its screen over the view, and the setting of the random numbers'
 * state. No shared tail ties these to the translation unit of unit_120417.c,
 * which reaches 0x127ce5 at least, or parts them from it (docs/units.md). */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>
#include <stdlib.h>

#include "worms.h"

/* The picture the front end's pointer is drawn from. */
extern uint8_t dat_22c800[];
/* Nine lines of the credits, 40 characters and a terminator each. */
extern char dat_163f60[9][41];

/* Copies `rows` lines of 320 pixels (inferred from its callers). */
extern void sub_148ab2(const uint8_t *src, uint8_t *dst, int rows);

uint32_t sub_127ddc(const char *text);

/* 0x127dac: draws the front end's pointer, 16x14 pixels, where it is. */
void sub_127dac(void)
{
    sub_118117(dat_22c800, dat_25b2f0, dat_171cc4, dat_171cc8, 16, 14, 320, 320);
}

/* 0x127ddc: a checksum of a string: each character is exclusive-ored in and the
 * sum turned right by a bit. */
uint32_t sub_127ddc(const char *text)
{
    uint32_t sum;

    sum = 0;
    for (; *text != 0; text++) {
        sum ^= (uint8_t)*text;
        sum = (sum >> 1) | ((sum & 1) << 31);
    }
    return sum;
}

/* 0x127dff: exits with status 1 if the nine lines of the credits are not the
 * ones their checksums were made from. */
void sub_127dff(void)
{
    if (sub_127ddc(dat_163f60[0]) + sub_127ddc(dat_163f60[1])
            + sub_127ddc(dat_163f60[2]) + sub_127ddc(dat_163f60[3])
            + sub_127ddc(dat_163f60[4]) + sub_127ddc(dat_163f60[5])
            + sub_127ddc(dat_163f60[6]) + sub_127ddc(dat_163f60[7])
            + sub_127ddc(dat_163f60[8])
        != 0x685d4392) {
        sub_116a7f(3);
        sub_1164ee();
        sub_11630c();
        sub_13b093();
        exit(1);
    }
}

/* 0x127e98: clears field_18de and puts the front end's pointer at
 * (160, 100). */
void sub_127e98(void)
{
    dat_33706a.field_18de = 0;
    dat_171cc4 = 160;
    dat_171cc8 = 100;
}

/* 0x127ebd: one tick of the front end: its screen slides in by 5 lines a tick
 * while dat_171cf8 is set, and then is ticked; or slides out, and then the next
 * is opened. */
void sub_127ebd(void)
{
    sub_127a63();
    dat_171cfc = dat_33706a.field_1b1a;
    if (dat_171cf8 != 0) {
        if (dat_171cf4 < 0) {
            dat_171cf4 += 5;
            if (dat_171cf4 > 0)
                dat_171cf4 = 0;
        }
        if (dat_171cf4 == 0) {
            sub_127ce5();
            sub_126a11();
        }
    } else if (dat_171cf4 < 168) {
        sub_120b92(dat_171d15);
        dat_171cf4 += 5;
        if (dat_171cf4 > 168) {
            dat_3354c8 = 0;
            dat_171cf4 = 168;
        }
    } else {
        sub_126bac();
    }
}

/* 0x127f59: while dat_16dcc3 is set, copies what of the front end's screen has
 * slid into the view, and draws the pointer once it is all there. */
void sub_127f59(void)
{
    int rows;

    if (dat_16dcc3 == 0)
        return;
    if (dat_171cf8 != 0) {
        if (dat_171cf4 < 0)
            rows = dat_171cf4 + 168;
        else
            rows = 168;
        if (rows > 0)
            sub_148ab2(dat_34a3bc + (168 - rows) * 320, dat_25b2f0, rows);
        if (dat_171cf4 == 0 && dat_16dd3f == 0)
            sub_127dac();
    } else if (dat_171cf4 < 168) {
        rows = 168 - dat_171cf4;
        if (rows > 0)
            sub_148ab2(dat_34a3bc, dat_25b2f0 + dat_171cf4 * 320, rows);
    }
}

/* 0x128003: sets the two halves of the random numbers' state (0x128021 steps
 * it) from one 32-bit number. */
void sub_128003(uint32_t seed)
{
    dat_33706a.field_1866 = seed & 0xffff;
    dat_33706a.field_186a = (seed >> 16) & 0xffff;
}
