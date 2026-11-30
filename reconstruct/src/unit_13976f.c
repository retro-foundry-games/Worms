/* WRMS.EXE (Worms, Team17, 1995), code object, 0x13976f-0x13b968: the sound
 * driver, one translation unit whose code starts at 0x13974d with the 34 bytes
 * of 0x13b326's automatic path (initial values of an automatic array, which
 * Watcom puts ahead of an object's functions; not in this file). In it:
 *
 * * To 0x13a0d5: a Gravis UltraSound's driver (inferred, from the ports
 * 0x13a040-0x13a07b sets up, base + 0x102 to 0x107, and the card's registers
 * 0x43 and 0x44, taken as the address of a byte of its memory): the hex and
 * decimal readers for its settings, a VGA colour (0x1397d8), the card's
 * registers, its memory, a voice's rate, volume and addresses, its reset, and
 * finding it.
 *
 * * From 0x13a185: a Sound Blaster driver: its mixer, the BLASTER settings,
 * the filling of the output buffer, the interrupt handler and the volume
 * table.
 *
 * * From 0x13ac38: the sound code above the cards: the 8 voices of the Sound
 * Blaster's mixer, which the UltraSound plays too where there is one, the
 * output's buffers and rate, and the sound effect banks.
 *
 * * Jumps that tie it: 0x1397b5 into 0x13976f's end, 0x13983c and 0x139873
 * into 0x1397f2's; 0x13ab64, 0x13b326 and 0x13b7f1 into 0x13a2e1's pops
 * (0x13a4f9), 0x13b51e into 0x13b13f's end (0x13b1b1), and 0x13b093 in a
 * conditional jump to 0x139ed2, which it matches only with that routine in
 * the same file. 0x13a0d5, 0x13a138, 0x13a207, 0x13a500, 0x13a594, 0x13aa9a
 * and 0x13adca wait on the DSP, and the last two save the flags around a cli,
 * with asm.h's macros. The code map does not list 0x1397d8, 0x13983c, 0x1398d8,
 * 0x1398f7, 0x139a2a, 0x13a591, 0x13a900, 0x13b13f, 0x13b1b7, 0x13b326 or
 * 0x13b94f; bytematch.py has them in UNLISTED. No caller was found for them
 * but 0x13a900 and 0x13b13f (inferred: 0x13b1b7 and 0x13b326 made the
 * banks). -bt=dos is for <direct.h>'s struct dirent. */
/* wcc-flags: -zq -ox -s -5r -bt=dos */
#include <conio.h>
#include <direct.h>
#include <dos.h>
#include <i86.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "asm.h"
#include "worms.h"


#pragma intrinsic(inp, inpw, outp, outpw, strcat, strcpy)

/* 0x13976f: the value of s read as hexadecimal; any other character counts
 * as a digit 0. */
int sub_13976f(const uint8_t *s)
{
    int c, value = 0;

    while ((c = *s++) != 0) {
        value <<= 4;
        if (c >= '0' && c <= '9')
            value = value + c - '0';
        if (c >= 'A' && c <= 'F')
            value = value + c - 'A' + 10;
        if (c >= 'a' && c <= 'f')
            value = value + c - 'a' + 10;
    }
    return value;
}

/* 0x1397b5: as 0x13976f, in decimal. */
int sub_1397b5(const uint8_t *s)
{
    int c, value = 0;

    while ((c = *s++) != 0) {
        value *= 10;
        if (c >= '0' && c <= '9')
            value = value + c - '0';
    }
    return value;
}

/* 0x1397d8: sets a colour of the VGA's palette. */
void sub_1397d8(int colour, int red, int green, int blue)
{
    outp(0x3c8, colour);
    outp(0x3c9, red);
    outp(0x3c9, green);
    outp(0x3c9, blue);
}

/* 0x1397f2: allocates bytes of DOS memory (DPMI function 0x100): the block's
 * selector in the upper half and its real-mode segment in the lower; 0 if
 * that fails. */
uint32_t sub_1397f2(int bytes)
{
    union REGS regs;

    regs.x.eax = 0x100;
    regs.x.ebx = (bytes + 15) >> 4;
    int386(0x31, &regs, &regs);
    if (regs.x.cflag)
        return 0;
    return ((uint32_t)regs.w.dx << 16) | regs.w.ax;
}

/* 0x13983c: asks DPMI for 0x7ffffff paragraphs of DOS memory, so that it
 * fails and gives the largest block there is: its bytes, from BX; 0 if the
 * call does not fail. */
int sub_13983c(void)
{
    union REGS regs;

    regs.x.eax = 0x100;
    regs.x.ebx = 0x7ffffff;
    int386(0x31, &regs, &regs);
    if (regs.x.cflag)
        return regs.w.bx << 4;
    return 0;
}

/* 0x139873: frees a block of 0x1397f2's (DPMI function 0x101); returns the
 * carry. */
int sub_139873(uint32_t block)
{
    union REGS regs;

    regs.x.eax = 0x101;
    regs.x.edx = block >> 16;
    int386(0x31, &regs, &regs);
    return regs.x.cflag;
}

/* 0x13989b: writes the word value to register reg of voice. */
void sub_13989b(int voice, int reg, int value)
{
    outp(dat_37bc38, voice);
    outp(dat_37bc34, reg);
    outpw(dat_37bc28, value);
}

/* 0x1398ba: writes the byte value to the high half of register reg of
 * voice. */
void sub_1398ba(int voice, int reg, int value)
{
    outp(dat_37bc38, voice);
    outp(dat_37bc34, reg);
    outp(dat_37bc2c, value);
}

/* 0x1398d8: reads the word in register reg of voice. */
int sub_1398d8(int voice, int reg)
{
    outp(dat_37bc38, voice);
    outp(dat_37bc34, reg);
    return inpw(dat_37bc28);
}

/* 0x1398f7: reads the byte in the high half of register reg of voice. */
int sub_1398f7(int voice, int reg)
{
    outp(dat_37bc38, voice);
    outp(dat_37bc34, reg);
    return inp(dat_37bc2c);
}



/* 0x1619ac: the environment variable's name. */
extern char dat_1619ac[];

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
    begin -= (int)dat_37bc3c;
    end -= (int)dat_37bc3c;
    loop -= (int)dat_37bc3c;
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

/* 0x139ef4: the card's memory in KB, found by writing a byte at 0 and at each
 * further 256 KB and reading back all those so far: 0 if the first fails, else
 * 256 for each that holds, 0x200 also if only the fourth fails. */
int sub_139ef4(void)
{
    sub_139915(0, 0x80);
    if (sub_13995a(0) != 0x80)
        return 0;
    sub_139915(0x40000, 0x81);
    if (sub_13995a(0) != 0x80 || sub_13995a(0x40000) != 0x81)
        return 0x100;
    sub_139915(0x80000, 0x82);
    if (sub_13995a(0) != 0x80 || sub_13995a(0x40000) != 0x81
        || sub_13995a(0x80000) != 0x82)
        return 0x200;
    sub_139915(0xc0000, 0x83);
    if (sub_13995a(0) != 0x80 || sub_13995a(0x40000) != 0x81
        || sub_13995a(0x80000) != 0x82 || sub_13995a(0xc0000) != 0x83)
        return 0x200;
    return 0x400;
}

/* 0x139fe5: takes the card's base port from ULTRASND, its first three
 * characters in hexadecimal, and works out the registers' ports. If dat_17270c
 * is then 0x310 to 0x360, resets the card and sizes its memory: dat_172710 is
 * 0x200 if there is that much, else 0 and 0x139ed2 is called. Returns
 * dat_172710. */
int sub_139fe5(void)
{
    char value[0x80];
    int port;

    dat_172710 = 0;
    strcpy(value, getenv(dat_1619ac));
    strupr(value);
    value[3] = 0;
    port = sub_13976f((const uint8_t *)value);
    dat_17270c = port + 0x100;
    dat_37bc38 = port + 0x102;
    dat_37bc34 = port + 0x103;
    dat_37bc28 = port + 0x104;
    dat_37bc2c = port + 0x105;
    dat_37bc30 = port + 0x107;
    if (dat_17270c >= 0x310 && dat_17270c <= 0x360) {
        sub_139e85();
        dat_172710 = sub_139ef4();
        if (dat_172710 < 0x200)
            dat_172710 = 0;
        else
            dat_172710 = 0x200;
        if (!dat_172710)
            sub_139ed2();
    }
    return dat_172710;
}

/* 0x1619b5: the environment variable's name. */
extern char dat_1619b5[];

/* 0x37bc4d to 0x37bc69: the counters of 0x13a728 and 0x13a813, each its own
 * (inferred: static variables of theirs): the samples to fill, whether a voice
 * has been mixed, the voice and the sample. */
extern int32_t dat_37bc4d, dat_37bc51, dat_37bc55, dat_37bc59;
extern int32_t dat_37bc5d, dat_37bc61, dat_37bc65, dat_37bc69;

/* 0x13a0d5: the DSP's version (command 0xe1), major in the high byte, held to
 * dat_172774 at most. Differs in the order of two instructions after the
 * first read: the original keeps the byte before it loads the next wait's
 * port, ours after. */
int sub_13a0d5(void)
{
    int version;

    asm_dsp_write(dat_37bc14, 0xe1);
    asm_dsp_wait(dat_37bc0c);
    version = inp(dat_37bc10);
    asm_dsp_wait(dat_37bc0c);
    version <<= 8;
    version |= inp(dat_37bc10);
    if (version > dat_172774) {
        version = dat_172774;
    }
    return version;
}

/* 0x13a138: resets the DSP (1 and then 0 to base + 6, a millisecond each) and
 * reads the byte it answers with, once one is there or the wait ends. */
int sub_13a138(void)
{
    outp(dat_37bc18 + 6, 1);
    delay(1);
    outp(dat_37bc18 + 6, 0);
    delay(1);
    asm_dsp_wait(dat_37bc0c);
    return inp(dat_37bc18 + 0xa);
}

/* 0x13a185: if dat_37bc04 is set, sets bit 1 of register 0xe of the mixer. */
void sub_13a185(void)
{
    int value;

    if (dat_37bc04) {
        outp(dat_37bc18 + 4, 0xe);
        value = inp(dat_37bc18 + 5);
        outp(dat_37bc18 + 4, 0xe);
        outp(dat_37bc18 + 5, value | 2);
    }
}

/* 0x13a1c7: calls 0x13a138, which resets the DSP and reads a byte of it, until
 * that is 0xaa or 100 times; whether it was. */
int sub_13a1c7(void)
{
    int i, value;

    value = 0;
    for (i = 0; (i < 100) & (value != 0xaa); i++)
        value = sub_13a138();
    return value == 0xaa;
}

/* 0x13a207: resets the DSP, takes its version and from it which of the
 * versions it is (2 or later, 3, 4, neither 3 nor 4), sets the mixer's bit
 * for version 3 and turns the speaker on (command 0xd1). Differs: the
 * original stores the 0 of dat_37bc08 through ESI, which it saves, ours
 * through ECX. */
void sub_13a207(void)
{
    dat_172770 = sub_13a1c7();
    dat_37bc24 = sub_13a0d5();
    dat_37bc1c = dat_37bc24 >= 0x200;
    dat_37bc04 = dat_37bc24 >> 8 == 3;
    dat_37bc20 = dat_37bc24 >> 8 == 4;
    if (dat_37bc04 || dat_37bc20) {
        dat_37bc08 = 0;
    } else {
        dat_37bc08 = 1;
    }
    sub_13a185();
    asm_dsp_write(dat_37bc14, 0xd1);
}

/* 0x13a2a0: finds the first key in s and copies what follows it, up to a space
 * or the end, to to; an empty string if there is no key. */
void sub_13a2a0(char key, const char *s, char *to)
{
    while (*s != key && *s)
        s++;
    if (*s++ == key) {
        while ((*s != ' ') & (*s != 0))
            *to++ = *s++;
    }
    *to = 0;
}

/* 0x13a2e1: takes the card's settings from BLASTER, A the base port, I the
 * interrupt, D the DMA channel and T the card's type, works out the ports and
 * the values to write to them, and starts the card (0x13a207); returns
 * dat_172770. 0 without that if dat_172774, the highest DSP version taken
 * (inferred, from 0x13a0d5), is below 0x100 or BLASTER is empty. */
int sub_13a2e1(void)
{
    char settings[0x80];
    char value[0x80];

    dat_37bc20 = 0;
    dat_37bc04 = 0;
    dat_37bc08 = 0;
    dat_172770 = 0;
    if (dat_172774 < 0x100)
        return 0;
    strcpy(settings, getenv(dat_1619b5));
    strupr(settings);
    if (!settings[0])
        return 0;
    sub_13a2a0('A', settings, value);
    dat_37bc18 = sub_13976f((const uint8_t *)value);
    sub_13a2a0('I', settings, value);
    dat_37bbcc = sub_1397b5((const uint8_t *)value);
    sub_13a2a0('D', settings, value);
    dat_37bbd0 = sub_1397b5((const uint8_t *)value);
    sub_13a2a0('T', settings, value);
    dat_37bbfc = sub_1397b5((const uint8_t *)value);
    dat_37bc10 = dat_37bc18 + 0xa;
    dat_37bc14 = dat_37bc18 + 0xc;
    dat_37bc0c = dat_37bc18 + 0xe;
    if (dat_37bbcc < 8) {
        dat_37bbc8 = 0x20;
        dat_37bbd4 = 0x21;
        dat_37bbcc += 8;
    } else {
        dat_37bbc8 = 0xa0;
        dat_37bbd4 = 0xa1;
        dat_37bbcc += 0x68;
    }
    if (dat_37bbd0 == 0)
        dat_37bbdc = 0x87;
    if (dat_37bbd0 == 1)
        dat_37bbdc = 0x83;
    if (dat_37bbd0 == 2)
        dat_37bbdc = 0x81;
    if (dat_37bbd0 == 3)
        dat_37bbdc = 0x82;
    dat_37bbec = dat_37bbd0 * 2;
    dat_37bbe0 = dat_37bbd0 * 2 + 1;
    dat_37bbf4 = 0xa;
    dat_37bbd8 = dat_37bbd0;
    dat_37bbf0 = dat_37bbd0 + 4;
    dat_37bbc0 = 0xb;
    dat_37bbc4 = 0xc;
    dat_37bbf8 = dat_37bbd0 + 0x48;
    sub_13a207();
    return dat_172770;
}

/* 0x13a500: sets the output rate, for version 4 as the rate itself (command
 * 0x41, high byte first), else as the time constant (0x40), then the DMA
 * channel's mode and the page of the buffer to be played next. Differs where
 * a DSP write's byte comes from memory or a register: the original sets AH
 * before it loads the port, ours after. */
void sub_13a500(void)
{
    if (dat_37bc20) {
        asm_dsp_write(dat_37bc14, 0x41);
        asm_dsp_write(dat_37bc14, dat_172778 >> 8);
        asm_dsp_write(dat_37bc14, dat_172778);
    } else {
        asm_dsp_write(dat_37bc14, 0x40);
        asm_dsp_write(dat_37bc14, dat_37bbb4);
    }
    outp(dat_37bbc0, dat_37bbf8);
    outp(dat_37bbdc, (int)dat_37bbe4 >> 16);
}

/* 0x13a591: returns 0. No caller was found. */
int sub_13a591(void)
{
    return 0;
}

/* 0x13a594: starts the DSP on a block of dat_37bbe8 samples, twice as many
 * for version 3 or 4: for 4, 8-bit auto-initialised output in stereo (0xc6,
 * mode 0x20); for 2 or later the block's size (0x48) and auto-initialised
 * output (0x1c), at high speed (0x90) from 23000 on; before 2, single-cycle
 * output (0x14), at high speed (0x48, 0x91) from 23000 on. Differs: the
 * original moves the count's low byte to BL, ours the whole count to EBX, and
 * where a DSP write's byte comes from a register the original sets AH before
 * it loads the port, ours after. */
void sub_13a594(void)
{
    int rate, count, high, low;

    rate = dat_172778;
    if (dat_37bc04 || dat_37bc20) {
        count = dat_37bbe8 * 2;
    } else {
        count = dat_37bbe8;
    }
    count--;
    low = count;
    high = count >> 8;
    if (dat_37bc20) {
        asm_dsp_write(dat_37bc14, 0xc6);
        asm_dsp_write(dat_37bc14, 0x20);
        asm_dsp_write(dat_37bc14, low);
        asm_dsp_write(dat_37bc14, high);
    } else if (dat_37bc1c) {
        if (rate < 0x59d8) {
            asm_dsp_write(dat_37bc14, 0x48);
            asm_dsp_write(dat_37bc14, low);
            asm_dsp_write(dat_37bc14, high);
            asm_dsp_write(dat_37bc14, 0x1c);
        } else {
            asm_dsp_write(dat_37bc14, 0x48);
            asm_dsp_write(dat_37bc14, low);
            asm_dsp_write(dat_37bc14, high);
            asm_dsp_write(dat_37bc14, 0x90);
        }
    } else {
        if (rate < 0x59d8) {
            asm_dsp_write(dat_37bc14, 0x14);
            asm_dsp_write(dat_37bc14, low);
            asm_dsp_write(dat_37bc14, high);
        } else {
            asm_dsp_write(dat_37bc14, 0x48);
            asm_dsp_write(dat_37bc14, low);
            asm_dsp_write(dat_37bc14, high);
            asm_dsp_write(dat_37bc14, 0x91);
        }
    }
}

/* 0x13a728: fills dat_37bbe4 with dat_37bbe8 times 2 bytes. The voices that
 * are playing are mixed into words after that address by 0x13c473, and the
 * high byte of each word, made unsigned, is then stored; with none playing
 * every byte is 0x80, written four at a time. */
void sub_13a728(void)
{
    dat_37bc4d = dat_37bbe8 * 2;
    dat_37bc51 = 0;
    for (dat_37bc55 = 0; dat_37bc55 < 8; dat_37bc55++) {
        if (dat_37bb84[dat_37bc55]) {
            if (dat_37bc51)
                sub_13c473(dat_37bc55, 1, dat_37bbe4, dat_37bbe4 + dat_37bc4d * 2);
            else
                sub_13c473(dat_37bc55, 0, dat_37bbe4, dat_37bbe4 + dat_37bc4d * 2);
            dat_37bc51 = 1;
        }
    }
    if (dat_37bc51) {
        for (dat_37bc59 = 0; dat_37bc59 < dat_37bc4d; dat_37bc59++)
            dat_37bbe4[dat_37bc59] = dat_37bbe4[dat_37bc59 * 2 + 1] ^ 0x80;
    } else {
        for (dat_37bc59 = 0; dat_37bc59 < dat_37bc4d; dat_37bc59 += 4)
            *(uint32_t *)(dat_37bbe4 + dat_37bc59) = 0x80808080;
    }
}

/* 0x13a813: as 0x13a728 for dat_37bbe8 bytes, with 0x13c586 as the mixer. */
void sub_13a813(void)
{
    dat_37bc5d = dat_37bbe8;
    dat_37bc61 = 0;
    for (dat_37bc65 = 0; dat_37bc65 < 8; dat_37bc65++) {
        if (dat_37bb84[dat_37bc65]) {
            if (dat_37bc61)
                sub_13c586(dat_37bc65, 1, dat_37bbe4, dat_37bbe4 + dat_37bc5d * 2);
            else
                sub_13c586(dat_37bc65, 0, dat_37bbe4, dat_37bbe4 + dat_37bc5d * 2);
            dat_37bc61 = 1;
        }
    }
    if (dat_37bc61) {
        for (dat_37bc69 = 0; dat_37bc69 < dat_37bc5d; dat_37bc69++)
            dat_37bbe4[dat_37bc69] = dat_37bbe4[dat_37bc69 * 2 + 1] ^ 0x80;
    } else {
        for (dat_37bc69 = 0; dat_37bc69 < dat_37bc5d; dat_37bc69 += 4)
            *(uint32_t *)(dat_37bbe4 + dat_37bc69) = 0x80808080;
    }
}

/* 0x13a900: the card's interrupt handler: programs the DMA channel for the
 * buffer at dat_37bbe4, acknowledges the card, starts the next block unless
 * dat_37bc1c is set (0x13a594), turns to the other of the two buffers and,
 * unless a call of it is still filling one, fills that. Differs: the
 * original's port accesses are not the intrinsics' (inferred: assembly macros
 * of the driver's, as the DSP's waits are). It loads the port before the
 * value, sends the low and then the high byte of the address and of the count
 * through one load of each (mov al, ah), and reads dat_37bc0c without clearing
 * eax. Ours loads the value first and works out the address and the count
 * again for the high bytes. After the ports, the original turns dat_37bc4c
 * through AH where ours xors it in memory, and it loads dat_37bc00, increments
 * it in memory and adds to dat_37bbbc in memory, where ours goes through
 * registers; registers differ to the end. */
void __interrupt __far sub_13a900(void)
{
    outp(dat_37bbf4, dat_37bbf0);
    outp(dat_37bbc4, 0);
    outp(dat_37bbec, (uint32_t)dat_37bbe4);
    outp(dat_37bbec, (uint32_t)dat_37bbe4 >> 8);
    outp(dat_37bbe0, (dat_37bbe8 << (dat_37bc20 | dat_37bc04)) - 1);
    outp(dat_37bbe0, ((dat_37bbe8 << (dat_37bc20 | dat_37bc04)) - 1) >> 8);
    outp(dat_37bbf4, dat_37bbd8);
    inp(dat_37bc0c);
    if (!dat_37bc1c)
        sub_13a594();
    dat_37bc4c ^= 1;
    dat_37bbe4 = dat_37ba5c[dat_37bc4c];
    dat_37bc00++;
    dat_37bbbc += dat_37bbb8;
    if (!dat_172780) {
        dat_172780 = 1;
        if (dat_37bc04 || dat_37bc20)
            sub_13a728();
        else if (dat_37bc08)
            sub_13a813();
        dat_172780 = 0;
    }
    outp(0x20, 0x20);
    if (dat_37bbc8 != 0x20)
        outp(dat_37bbc8, 0x20);
}

/* 0x13aa0a: takes the interrupt dat_37bbcc for 0x13a900, keeping the old
 * handler, and unmasks its line, and line 2 if the vector is 0x70 or more.
 * Differs from the start: the original works the line's bit out around the two
 * calls, in ESI, which it saves; ours does after reading the port, in EDX. A
 * local for 1 << (dat_37bbcc & 7) set ahead of the calls gives that, but then
 * 0xb6db is stored through ECX, a byte longer than the original's store of the
 * constant. That matches with dat_37bbb8 and dat_37bbbc volatile, which is not
 * shown: only 0x13a900, and this ahead of installing it, were found to name
 * them. */
void sub_13aa0a(void)
{
    dat_37bc00 = 0;
    dat_37bbbc = 0;
    dat_37bbb8 = 0xb6db;
    dat_37bc40 = _dos_getvect(dat_37bbcc);
    _dos_setvect(dat_37bbcc, sub_13a900);
    dat_37bbb0 = inp(dat_37bbd4);
    outp(dat_37bbd4, dat_37bbb0 & ((1 << (dat_37bbcc & 7)) ^ 0xff));
    if (dat_37bbcc >= 0x70) {
        dat_37bbac = inp(0x21);
        outp(0x21, dat_37bbac & 0xfb);
    }
}

/* 0x13aa9a: with interrupts disabled, halts the DSP's DMA (0xd0) and masks
 * the channel, four times, resets the DSP, puts back the interrupt masks
 * 0x13aa0a found and the interrupt's old handler. Differs: the original loads
 * each mask port before the mask, ours after. */
void sub_13aa9a(void)
{
    asm_pushf_cli();
    asm_dsp_write(dat_37bc14, 0xd0);
    outp(dat_37bbf4, dat_37bbf0);
    asm_dsp_write(dat_37bc14, 0xd0);
    outp(dat_37bbf4, dat_37bbf0);
    asm_dsp_write(dat_37bc14, 0xd0);
    outp(dat_37bbf4, dat_37bbf0);
    asm_dsp_write(dat_37bc14, 0xd0);
    outp(dat_37bbf4, dat_37bbf0);
    sub_13a1c7();
    outp(dat_37bbd4, dat_37bbb0);
    if (dat_37bbcc >= 0x70) {
        outp(0x21, dat_37bbac);
    }
    _dos_setvect(dat_37bbcc, dat_37bc40);
    asm_popf();
}

/* 0x13ab64: fills dat_35ba5c, 256 samples for each of 256 volumes: the sample,
 * taken as signed, times the volume times 200, or 400 if dat_37bc20 or
 * dat_37bc04 is set, over 800. */
void sub_13ab64(void)
{
    int n, i, volume, scale;

    scale = 200;
    if (dat_37bc20 || dat_37bc04)
        scale *= 2;
    n = 0;
    volume = 0;
    while (volume < 256) {
        for (i = 0; i < 128; i++)
            dat_35ba5c[n++] = i * volume * scale / 800;
        for (i = -128; i < 0; i++)
            dat_35ba5c[n++] = i * volume * scale / 800;
        volume++;
    }
}

/* 0x1619bd, 0x1619d1, 0x1619e5, 0x1619f1, 0x1619f4, 0x161a0b, 0x161a26,
 * 0x161a34, 0x161a43, 0x161a58, 0x161a69, 0x161a6e: messages, names and the
 * mode "rb". */
extern char dat_1619bd[], dat_1619d1[], dat_1619e5[], dat_1619f1[];
extern char dat_1619f4[], dat_161a0b[], dat_161a26[], dat_161a34[];
extern char dat_161a43[], dat_161a58[], dat_161a69[], dat_161a6e[];

/* 0x13974d: in the code object, a path whose file name 0x13b326 replaces. */
typedef struct {
    char text[34];
} path13974d_t;
extern const path13974d_t dat_13974d;

/* 0x13ac38: sets the rate of voice, unless rate is below 0, and its step
 * through a sample, 16 bits of it a fraction. */
void sub_13ac38(int voice, int rate)
{
    if (rate < 0)
        rate = dat_37bb64[voice];
    else
        dat_37bb64[voice] = rate;
    dat_37bae4[voice] = (uint32_t)(dat_37bb64[voice] << 16) / dat_17277c;
    if (dat_172710)
        sub_139a7a(voice, rate);
}

/* 0x13ac88: sets the volume of voice, held within 0 to 255, unless volume is
 * below 0, and the two sides' shares of it. */
void sub_13ac88(int voice, int volume)
{
    int first, second;

    if (volume < 0)
        volume = dat_37ba64[voice];
    if (volume < 0)
        volume = 0;
    if (volume > 255)
        volume = 255;
    dat_37ba64[voice] = volume;
    first = (uint32_t)(volume * dat_37bb24[voice]) >> 8;
    second = dat_37ba64[voice] - first;
    dat_37bb04[voice] = first;
    dat_37bb44[voice] = second;
    if (dat_172710)
        sub_139abc(voice, first, second);
}

/* 0x13aceb: as 0x13ac88 for the pan, the first side's share of 256. */
void sub_13aceb(int voice, int pan)
{
    int first, second;

    if (pan < 0)
        pan = dat_37bb24[voice];
    if (pan < 0)
        pan = 0;
    if (pan > 255)
        pan = 255;
    dat_37bb24[voice] = pan;
    first = (uint32_t)(dat_37ba64[voice] * dat_37bb24[voice]) >> 8;
    second = dat_37ba64[voice] - first;
    dat_37bb04[voice] = first;
    dat_37bb44[voice] = second;
    if (dat_172710)
        sub_139abc(voice, first, second);
}

/* 0x13ad53: starts voice on the sample from begin to end, which goes back to
 * loop at the end unless loop is 0. The mixer finds the voice stopped while
 * the other fields are set. */
void sub_13ad53(int voice, const uint8_t *begin, const uint8_t *end, int rate,
                const uint8_t *loop, int volume, int pan)
{
    dat_37bac4[voice] = end;
    dat_37baa4[voice] = loop;
    dat_37bb84[voice] = 0;
    dat_37ba84[voice] = 0;
    if (!loop)
        loop = end;
    if (dat_172710)
        sub_139b44(voice, (int)begin, (int)end, 0, (int)loop, (int)end, 0, 0);
    sub_13aceb(voice, pan);
    sub_13ac88(voice, volume);
    sub_13ac38(voice, rate);
    dat_37bb84[voice] = begin;
}

/* 0x13adca: with interrupts disabled, fills the buffer to be played next,
 * halts the DSP's DMA and masks the channel four times, sets the rate, then
 * programs the channel for the buffer as 0x13a900 does, acknowledges the DSP
 * and starts its block. Differs as 0x13a900 does: the original loads each
 * port before its value, sends the address's and count's two bytes through
 * one load (mov al, ah) and reads dat_37bc0c without clearing EAX. */
void sub_13adca(void)
{
    asm_pushf_cli();
    if (dat_37bc04 || dat_37bc20) {
        sub_13a728();
    } else if (dat_37bc08) {
        sub_13a813();
    }
    asm_dsp_write(dat_37bc14, 0xd0);
    outp(dat_37bbf4, dat_37bbf0);
    asm_dsp_write(dat_37bc14, 0xd0);
    outp(dat_37bbf4, dat_37bbf0);
    asm_dsp_write(dat_37bc14, 0xd0);
    outp(dat_37bbf4, dat_37bbf0);
    asm_dsp_write(dat_37bc14, 0xd0);
    outp(dat_37bbf4, dat_37bbf0);
    sub_13a500();
    outp(dat_37bbc4, 0);
    outp(dat_37bbec, (uint32_t)dat_37bbe4);
    outp(dat_37bbec, (uint32_t)dat_37bbe4 >> 8);
    outp(dat_37bbe0, (dat_37bbe8 << (dat_37bc20 | dat_37bc04)) - 1);
    outp(dat_37bbe0, ((dat_37bbe8 << (dat_37bc20 | dat_37bc04)) - 1) >> 8);
    outp(dat_37bbf4, dat_37bbd8);
    inp(dat_37bc0c);
    sub_13a594();
    asm_popf();
}

/* 0x13aed0: sets the output to rate, held within 4000 to 40000 and rounded to
 * what the card's time constant gives: a buffer holds 1/70 of a second, and
 * with dat_37bc04 set, where the output is stereo (inferred), the mixer runs
 * at half the rate. Sets the voices again and calls 0x13adca. */
void sub_13aed0(int rate)
{
    int voice;

    if ((uint32_t)rate < 4000)
        rate = 4000;
    if ((uint32_t)rate > 40000)
        rate = 40000;
    dat_172778 = rate;
    dat_37bbb4 = 256 - 1000000 / rate;
    dat_172778 = 1000000 / (256 - dat_37bbb4);
    dat_37bbe8 = dat_172778 / 70;
    if (dat_37bc04) {
        dat_17277c = dat_172778 / 2;
        dat_37bbe8 >>= 1;
    } else {
        dat_17277c = dat_172778;
    }
    for (voice = 0; voice < 8; voice++) {
        sub_13ac38(voice, dat_37bb64[voice]);
        sub_13ac88(voice, dat_37ba64[voice]);
    }
    sub_13adca();
}

/* 0x13af91: 0x13aed0, if there is a Sound Blaster. */
void sub_13af91(int rate)
{
    if (dat_172770)
        sub_13aed0(rate);
}

/* 0x13af9f: stops the voices and centres them; with a Sound Blaster also
 * allocates 64 KB of DOS memory, places the two buffers of 16 KB where the
 * first 32 KB do not cross a 64 KB boundary, and starts the output. */
void sub_13af9f(void)
{
    int voice;
    int end_page;

    for (voice = 0; voice < 8; voice++) {
        dat_37bb84[voice] = 0;
        dat_37ba84[voice] = 0;
        dat_37bac4[voice] = 0;
        dat_37baa4[voice] = 0;
        dat_37bae4[voice] = 0;
        dat_37bb64[voice] = 0;
        dat_37ba64[voice] = 0;
        dat_37bb04[voice] = 0;
        dat_37bb44[voice] = 0;
        dat_37bb24[voice] = 0x7f;
    }
    if (dat_172770) {
        dat_37bba8 = sub_1397f2(0x10000);
        if (!dat_37bba8) {
            printf(dat_1619bd);
            exit(1);
        }
        dat_37bbe4 = (uint8_t *)((dat_37bba8 & 0xffff) << 4);
        for (;;) {
            end_page = ((int)dat_37bbe4 + 0x8000) >> 16;
            if ((int)dat_37bbe4 >> 16 == end_page)
                break;
            dat_37bbe4++;
        }
        dat_37ba5c[0] = dat_37bbe4;
        dat_37ba5c[1] = dat_37bbe4 + 0x4000;
        dat_37bc4c = 0;
        sub_13ab64();
        sub_13aa0a();
        sub_13aed0(dat_172778);
    }
}

/* 0x13b093: stops the cards' output and frees the DOS memory. */
void sub_13b093(void)
{
    if (dat_172770) {
        sub_13aa9a();
        if (sub_139873(dat_37bba8)) {
            printf(dat_1619d1);
            exit(1);
        }
    }
    if (dat_172710)
        sub_139ed2();
}

/* 0x13b0d4: locks bytes of memory from start (DPMI function 0x600). */
void sub_13b0d4(const void *start, uint32_t bytes)
{
    union REGS regs;

    regs.x.eax = 0x600;
    regs.x.ebx = (uint32_t)start >> 16;
    regs.x.ecx = (uint32_t)start & 0xffff;
    regs.x.esi = bytes >> 16;
    regs.x.edi = bytes & 0xffff;
    int386(0x31, &regs, &regs);
    if (regs.x.cflag) {
        sub_116a7f(3);
        printf(dat_1619e5);
        exit(1);
    }
}

/* 0x13b13f: resamples bytes of signed samples at rate to new_rate, in steps of
 * 1/1024 of a sample with linear interpolation; returns the number written.
 * It reads one sample past from's last. */
int sub_13b13f(const int8_t *from, uint8_t *to, uint32_t bytes, int rate,
               int new_rate)
{
    int step;
    uint32_t position;
    int delta;
    uint32_t i;

    step = (rate << 10) / new_rate;
    bytes = (bytes << 10) / step;
    position = 0;
    for (i = 0; i < bytes; i++) {
        delta = ((from[(position >> 10) + 1] - from[position >> 10])
                 * (position & 0x3ff)) >> 10;
        to[i] = from[position >> 10] + delta;
        position += step;
    }
    return bytes;
}

/* 0x13b1b7: loads a bank from the file name to dat_37bc3c, resampling what
 * follows its tables from rate to new_rate through dat_338bd8, adds 255 zero
 * bytes and rewrites the tables: each sound's length becomes
 * new_rate * 3 / rate thirds of what it was, and the sounds follow each
 * other. Returns the bank's length. */
int sub_13b1b7(const char *name, int rate, int new_rate)
{
    FILE *file;
    uint8_t *to;
    int left, scale, i;
    uint32_t fill, position, length;

    to = (uint8_t *)dat_37bc3c;
    left = sub_1165c5(name);
    file = fopen(name, dat_1619f1);
    if (!file) {
        printf(dat_1619f4, name);
        exit(1);
    }
    fread(to, sizeof(sfxbank_t), 1, file);
    left -= sizeof(sfxbank_t);
    to += sizeof(sfxbank_t);
    while (left) {
        if (left > 0x8000) {
            fread(dat_338bd8, 0x8000, 1, file);
            left -= 0x8000;
            to += sub_13b13f((const int8_t *)dat_338bd8, to, 0x8000, rate,
                             new_rate);
        } else {
            fread(dat_338bd8, left, 1, file);
            to += sub_13b13f((const int8_t *)dat_338bd8, to, left, rate,
                             new_rate);
            left = 0;
        }
    }
    for (fill = 0; fill < 255; fill++)
        *to++ = 0;
    fclose(file);
    scale = new_rate * 3 / rate;
    position = 0;
    for (i = 0; i < 256; i++) {
        length = dat_37bc3c->end[i] - dat_37bc3c->start[i];
        dat_37bc3c->start[i] = position * scale / 3;
        position += length;
        dat_37bc3c->end[i] = position * scale / 3;
    }
    return to - (uint8_t *)dat_37bc3c;
}

/* 0x13b326: makes a bank at dat_37bc3c of the files that match dat_161a0b, in
 * the order the directory gives, each read 0x100 bytes ahead of its place and
 * resampled down to it from 20000 to 0x3c00; prints a #define of each name
 * and writes the bank to the file dat_161a43. */
void sub_13b326(void)
{
    path13974d_t path = dat_13974d;
    DIR *dir;
    struct dirent *entry;
    int count, bytes, position;
    uint8_t *sample;

    count = 0;
    position = 0;
    dir = opendir(dat_161a0b);
    if (!dir) {
        printf(dat_161a26);
        exit(1);
    }
    entry = readdir(dir);
    while (entry) {
        dat_37bc3c->start[count] = position;
        strcpy(path.text + 21, entry->d_name);
        bytes = sub_1165c5(path.text);
        sub_11666b(path.text, (uint8_t *)(dat_37bc3c + 1) + position + 0x100);
        sample = (uint8_t *)(dat_37bc3c + 1) + position;
        position += sub_13b13f((const int8_t *)(sample + 0x100), sample, bytes,
                               20000, 0x3c00);
        dat_37bc3c->end[count] = position;
        printf(dat_161a34, entry->d_name, count);
        count++;
        entry = readdir(dir);
    }
    closedir(dir);
    sub_1167a4(dat_161a43, dat_37bc3c, position + sizeof(sfxbank_t));
}

/* 0x13b472: plays sound on the next voice in turn, from the Sound Blaster's
 * bank worm / 4, or the second bank with an UltraSound. With dat_16dcc3 set
 * only sounds 0x3d and 0x1a are played. */
void sub_13b472(int sound, int pan, int volume, int worm)
{
    if (dat_16dcc3 && sound != 0x3d && sound != 0x1a)
        return;
    if (!dat_17278c) {
        dat_172790 = (dat_172790 + 1) & 7;
        if (dat_172710)
            dat_37bc3c = dat_1726fc[1];
        else
            dat_37bc3c = dat_1726fc[worm / 4];
        sub_13ad53(dat_172790,
                   (uint8_t *)(dat_37bc3c + 1) + dat_37bc3c->start[sound],
                   (uint8_t *)(dat_37bc3c + 1) + dat_37bc3c->end[sound],
                   dat_37bba4, 0, volume * dat_1719d0 / 10, pan);
    }
}

/* 0x13b51e: copies the bank from to to, bytes of it at rate resampled to
 * new_rate without interpolation: the 512 offsets of its tables divided by
 * the step of 1/256 of a sample, the samples, and then zeros, four at a time,
 * from the end of them to offset 0xbe000 after to's tables. Sets
 * dat_37bba4, the rate sounds are played at, to new_rate. */
void sub_13b51e(const uint8_t *from, uint8_t *to, int bytes, int rate,
                int new_rate)
{
    int i, position, step, count;

    step = (rate << 8) / new_rate;
    bytes -= sizeof(sfxbank_t);
    count = bytes / rate * new_rate;
    for (i = 0; i < 256 * 2; i++)
        ((int32_t *)to)[i] = (((const int32_t *)from)[i] << 8) / step;
    from += sizeof(sfxbank_t);
    to += sizeof(sfxbank_t);
    position = 0;
    for (i = 0; i < count; i++) {
        to[i] = from[position >> 8];
        position += step;
    }
    for (i = count; i < 0xbe000; i += 4)
        *(uint32_t *)(to + i) = 0;
    dat_37bba4 = new_rate;
}

/* 0x13b5d4: loads the sound effects again for each team whose name has
 * changed, going by a hash of it: the team dat_171dc0 for the UltraSound's one
 * bank, and each side's for the Sound Blaster's. */
void sub_13b5d4(void)
{
    int team, side, i;
    int32_t hash;

    sub_13d102();
    if (dat_172710) {
        team = dat_171dc0;
        side = 0;
        hash = 0;
        for (i = 0;
             i < 8 && dat_171a50[team].name[i] != ' '
             && dat_171a50[team].name[i];
             i++) {
            hash = (hash ^ dat_171a50[team].name[i]) * 2;
        }
        if (hash != dat_172794[side]) {
            dat_172794[side] = hash;
            sub_13b6c0(side, dat_171a50[team].name);
        }
    }
    if (dat_172770) {
        for (side = 0; side < dat_3590a0; side++) {
            team = dat_171d3c[side];
            hash = 0;
            for (i = 0;
                 i < 8 && dat_171a50[team].name[i] != ' '
                 && dat_171a50[team].name[i];
                 i++) {
                hash = (hash ^ dat_171a50[team].name[i]) * 2;
            }
            if (hash != dat_172794[side]) {
                dat_172794[side] = hash;
                sub_13b6c0(side, dat_171a50[team].name);
            }
        }
    }
    sub_13d13e();
}

/* 0x13b6c0: loads to the bank slot the file named after the first word of
 * name, of up to 8 characters; with an UltraSound, copies dat_172710 KB to the
 * card from the bank loaded, or, with 0x200 KB or less, from the bank 1 that
 * 0x13b51e makes of it at 0x2800. As the original, it reads name[8] before it
 * finds n at 8: for a team's name, the byte after it in the record. */
void sub_13b6c0(int slot, const char *name)
{
    char path[0x80];
    char word[9];
    int n;

    sub_13d102();
    if (dat_172770 || dat_172710) {
        n = 0;
        while (name[n] != ' ' && name[n] && n < 8) {
            word[n] = name[n];
            n++;
        }
        word[n] = 0;
        sprintf(path, dat_161a58);
        strcat(path, word);
        strcat(path, dat_161a69);
        sub_11666b(path, dat_1726fc[slot]);
        if (dat_172710) {
            if (dat_172710 > 0x200) {
                sub_139997((const uint8_t *)dat_1726fc[0], dat_172710 << 10, 0,
                           dat_17270c);
            } else {
                sub_13b51e((const uint8_t *)dat_1726fc[0],
                           (uint8_t *)dat_1726fc[1], 0xbe800, 0x3c00, 0x2800);
                sub_139997((const uint8_t *)dat_1726fc[1], dat_172710 << 10, 0,
                           dat_17270c);
            }
        }
    }
    sub_13d13e();
}

/* 0x13b7f1: sets up the sound at the output rate given: locks the mixers'
 * code, looks for a Sound Blaster and, failing that, an UltraSound, and
 * returns 0 for neither. The first time, allocates and locks the four banks
 * and loads the effects. */
int sub_13b7f1(int rate)
{
    int i;

    if (!dat_1727a4)
        dat_37bba4 = 0x3c00;
    dat_172784 = 0;
    dat_172788 = 0x300000;
    sub_13b0d4((const void *)sub_13c470,
               (const char *)sub_13c672 - (const char *)sub_13c470);
    if (!sub_13a2e1() && !sub_139fe5())
        return 0;
    if (dat_172710 && dat_172710 < 0x400)
        dat_172788 = 0x80000;
    if (dat_172710 || dat_172770)
        dat_172784 = 1;
    if (!dat_1727a4 && (dat_172710 || dat_172770)) {
        for (i = 0; i < 4; i++) {
            dat_1726fc[i] = malloc(0xc0000);
            if (!dat_1726fc[i]) {
                sub_116a7f(3);
                printf(dat_161a6e);
                exit(1);
            }
            sub_13b0d4(dat_1726fc[i], 0xc0000);
        }
    }
    if (!dat_1727a4) {
        if (dat_172710)
            sub_13b6c0(0, dat_171a50[0].name);
        if (dat_172770) {
            for (i = 0; i < 4; i++)
                sub_13b6c0(i, dat_171a50[i].name);
        }
        dat_1727a4 = 1;
    }
    sub_13af9f();
    sub_13af91(rate);
    return 1;
}

/* 0x13b94f: frees the four banks. */
void sub_13b94f(void)
{
    int i;

    for (i = 0; i < 4; i++)
        free(dat_1726fc[i]);
}
