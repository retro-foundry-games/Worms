/* WRMS.EXE (Worms, Team17, 1995), code object, 0x139915-0x139ef4: more of the
 * sound card's driver after unit_13976f.c (inferred: a Gravis UltraSound's,
 * the registers' meanings being that card's): its memory, a voice's rate,
 * volume and addresses, and its reset. No jump was found that ties these to
 * that file's routines; the two are taken as one library, and perhaps one
 * object. The code map does not list 0x139a2a, for which no caller was found;
 * bytematch.py has it in UNLISTED. */
/* wcc-flags: -zq -ox -s -5r */
#include <conio.h>
#include <stdint.h>

#include "worms.h"

#pragma intrinsic(inp, outp, outpw)

/* An address in the card's memory goes to two registers: bits 7 and up to
 * reg, bits 0 to 6 to the top of reg + 1. */
#define SET_ADDRESS(voice, reg, address)                                  \
    do {                                                                  \
        sub_13989b((voice), (reg), ((address) >> 7) & 0xffff);            \
        sub_13989b((voice), (reg) + 1, ((address) & 0x7f) << 9);          \
    } while (0)

/* 0x139915: writes a byte to the card's memory. */
void sub_139915(int address, int value)
{
    sub_13989b(0, 0x43, address & 0xffff);
    sub_1398ba(0, 0x44, (address >> 16) & 0xff);
    outp(dat_37bc30, value);
}

/* 0x13995a: reads a byte of the card's memory. */
int sub_13995a(int address)
{
    sub_13989b(0, 0x43, address & 0xffff);
    sub_1398ba(0, 0x44, (address >> 16) & 0xff);
    return inp(dat_37bc30);
}

/* 0x139997: copies bytes to the card's memory from address on, writing the
 * high part of the address only when the low 16 bits wrap. Differs in
 * registers: the original keeps from in EBP, steps a copy of it in EBX at the
 * end of the loop and counts in ESI, where ours keeps it in ESI and counts in
 * EBX, so the registers saved differ too. The fourth parameter is not read:
 * 0x13b7db passes dat_17270c in ECX, which the original changes without
 * saving. With from[i] for *from++, ours differs only before the first call,
 * in the registers and order that compute high. */
void sub_139997(const uint8_t *from, int bytes, int address, int unused)
{
    int i, low, high;

    high = (address >> 16) & 0xff;
    low = address & 0xffff;
    sub_13989b(0, 0x43, low);
    sub_1398ba(0, 0x44, high);
    outp(dat_37bc34, 0x43);
    for (i = 0; i < bytes; i++) {
        outpw(dat_37bc28, low);
        outp(dat_37bc30, *from++);
        low++;
        if (low > 0xffff) {
            outp(dat_37bc34, 0x44);
            high++;
            outp(dat_37bc2c, high);
            outp(dat_37bc34, 0x43);
            low = 0;
        }
    }
}

/* 0x139a2a: copies bytes from the card's memory from address on, setting the
 * whole address for each. No caller was found. */
void sub_139a2a(int address, int bytes, uint8_t *to)
{
    int i;

    for (i = 0; i < bytes; i++) {
        sub_13989b(0, 0x43, address & 0xffff);
        sub_1398ba(0, 0x44, (address >> 16) & 0xff);
        *to++ = inp(dat_37bc30);
        address++;
    }
}

/* 0x139a7a: sets register 1 of voice and of voice + 8 to twice rate times 512
 * over dat_172764, rounded. */
void sub_139a7a(int voice, int rate)
{
    int step;

    step = ((rate << 9) + (dat_172764 >> 1)) / dat_172764 * 2;
    sub_13989b(voice, 1, step);
    sub_13989b(voice + 8, 1, step);
}

/* 0x139abc: sets register 9, the volume, of voice from left and of voice + 8
 * from right, each unless below 0: 255 times 128 for each unit, as a mantissa
 * of up to 255 in bits 4 to 11 and the number of halvings from bit 12. */
void sub_139abc(int voice, int left, int right)
{
    int volume, exponent;

    if (left >= 0) {
        volume = left * 255 * 0x8000 / 256;
        exponent = 0;
        while (volume > 255) {
            volume >>= 1;
            exponent++;
        }
        sub_13989b(voice, 9, (volume << 4) | (exponent << 12));
    }
    if (right >= 0) {
        volume = right * 255 * 0x8000 / 256;
        exponent = 0;
        while (volume > 255) {
            volume >>= 1;
            exponent++;
        }
        sub_13989b(voice + 8, 9, (volume << 4) | (exponent << 12));
    }
}

/* 0x139b44: sets voice and voice + 8 to play the sample from begin to end,
 * addresses that dat_37bc3c is taken from to get the card's. Both are stopped
 * first (register 0, 2) and the rate set unless below 0. loop equal to end,
 * or equal to dat_37bc3c, is no loop; registers 2 and 3 take loop - 1 or else
 * begin, 4 and 5 end - 1, 10 and 11 begin. Then the volumes are set and, if
 * voice's bit of dat_17276c is set, both are started, looping (8) or not (0).
 * The sixth argument is not read. */
void sub_139b44(int voice, int begin, int end, int rate, int loop, int unused,
                int left, int right)
{
    begin -= dat_37bc3c;
    end -= dat_37bc3c;
    loop -= dat_37bc3c;
    sub_1398ba(voice, 0, 2);
    sub_1398ba(voice + 8, 0, 2);
    if (rate >= 0)
        sub_139a7a(voice, rate);
    if (end == loop)
        loop = 0;
    if (loop) {
        SET_ADDRESS(voice, 2, loop - 1);
        SET_ADDRESS(voice + 8, 2, loop - 1);
    } else {
        SET_ADDRESS(voice, 2, begin);
        SET_ADDRESS(voice + 8, 2, begin);
    }
    SET_ADDRESS(voice, 4, end - 1);
    SET_ADDRESS(voice, 10, begin);
    SET_ADDRESS(voice + 8, 4, end - 1);
    SET_ADDRESS(voice + 8, 10, begin);
    sub_139abc(voice, left, right);
    if (dat_17276c & (1 << voice)) {
        if (loop) {
            sub_1398ba(voice, 0, 8);
            sub_1398ba(voice + 8, 0, 8);
        } else {
            sub_1398ba(voice, 0, 0);
            sub_1398ba(voice + 8, 0, 0);
        }
    }
}

/* 0x139d28: resets the card: stops every one of dat_172768 voices and clears
 * its registers, with the panning of the first 8 at 15 and of the others at
 * 0. */
void sub_139d28(void)
{
    int voice;

    sub_1398ba(0, 0x4c, 1);
    outp(dat_17270c - 0x100, 0x43);
    outp(dat_17270c - 0xf5, 0);
    outp(dat_17270c - 0x100, 3);
    outp(dat_17270c - 0xf5, 0);
    sub_1398ba(0, 0xe, (dat_172768 - 1) | 0xc0);
    for (voice = 0; voice < dat_172768; voice++) {
        sub_1398ba(voice, 0, 2);
        sub_1398ba(voice, 13, 2);
        sub_13989b(voice, 1, 0);
        sub_13989b(voice, 2, 0);
        sub_13989b(voice, 3, 0);
        sub_13989b(voice, 4, 0);
        sub_13989b(voice, 5, 0);
        sub_13989b(voice, 10, 0);
        sub_13989b(voice, 11, 0);
        sub_1398ba(voice, 6, 0);
        sub_1398ba(voice, 7, 0);
        sub_1398ba(voice, 8, 0);
        if (voice < 8)
            sub_1398ba(voice, 12, 15);
        else
            sub_1398ba(voice, 12, 0);
    }
    sub_1398ba(0, 0x4c, 3);
}

/* 0x139e85: 0x139d28 twice, then writes 1 to the port 0x100 below
 * dat_17270c and 0 to the first two bytes of the card's memory, which leaves
 * dat_172714 at 2. */
void sub_139e85(void)
{
    sub_139d28();
    sub_139d28();
    outp(dat_17270c - 0x100, 1);
    dat_172714 = 0;
    sub_139915(dat_172714++, 0);
    sub_139915(dat_172714++, 0);
}

/* 0x139ed2: writes 3 to the port 0x100 below dat_17270c and 0 to register
 * 0x4c. 0x13b0cd jumps here too. */
void sub_139ed2(void)
{
    outp(dat_17270c - 0x100, 3);
    sub_1398ba(0, 0x4c, 0);
}
