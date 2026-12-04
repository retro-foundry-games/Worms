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
int snd_parse_hex(const uint8_t *s)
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
int snd_parse_decimal(const uint8_t *s)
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
void pal_set_colour_rgb(int colour, int red, int green, int blue)
{
    outp(0x3c8, colour);
    outp(0x3c9, red);
    outp(0x3c9, green);
    outp(0x3c9, blue);
}

/* 0x1397f2: allocates bytes of DOS memory (DPMI function 0x100): the block's
 * selector in the upper half and its real-mode segment in the lower; 0 if
 * that fails. */
uint32_t dpmi_dos_alloc(int bytes)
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
int dpmi_dos_largest_block(void)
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
int dpmi_dos_free(uint32_t block)
{
    union REGS regs;

    regs.x.eax = 0x101;
    regs.x.edx = block >> 16;
    int386(0x31, &regs, &regs);
    return regs.x.cflag;
}

/* 0x13989b: writes the word value to register reg of voice. */
void snd_gus_write_reg_word(int voice, int reg, int value)
{
    outp(snd_gus_voice_port, voice);
    outp(snd_gus_register_port, reg);
    outpw(snd_gus_data_low_port, value);
}

/* 0x1398ba: writes the byte value to the high half of register reg of
 * voice. */
void snd_gus_write_reg_byte(int voice, int reg, int value)
{
    outp(snd_gus_voice_port, voice);
    outp(snd_gus_register_port, reg);
    outp(snd_gus_data_high_port, value);
}

/* 0x1398d8: reads the word in register reg of voice. */
int snd_gus_read_reg_word(int voice, int reg)
{
    outp(snd_gus_voice_port, voice);
    outp(snd_gus_register_port, reg);
    return inpw(snd_gus_data_low_port);
}

/* 0x1398f7: reads the byte in the high half of register reg of voice. */
int snd_gus_read_reg_byte(int voice, int reg)
{
    outp(snd_gus_voice_port, voice);
    outp(snd_gus_register_port, reg);
    return inp(snd_gus_data_high_port);
}



/* 0x1619ac: the environment variable's name. */
extern char snd_env_ultrasnd[];

/* An address in the card's memory goes to two registers: bits 7 and up to
 * reg, bits 0 to 6 to the top of reg + 1. */
#define SET_ADDRESS(voice, reg, address)                                  \
    do {                                                                  \
        snd_gus_write_reg_word((voice), (reg), ((address) >> 7) & 0xffff);            \
        snd_gus_write_reg_word((voice), (reg) + 1, ((address) & 0x7f) << 9);          \
    } while (0)

/* 0x139915: writes a byte to the card's memory. */
void snd_gus_poke(int address, int value)
{
    snd_gus_write_reg_word(0, 0x43, address & 0xffff);
    snd_gus_write_reg_byte(0, 0x44, (address >> 16) & 0xff);
    outp(snd_gus_dram_port, value);
}

/* 0x13995a: reads a byte of the card's memory. */
int snd_gus_peek(int address)
{
    snd_gus_write_reg_word(0, 0x43, address & 0xffff);
    snd_gus_write_reg_byte(0, 0x44, (address >> 16) & 0xff);
    return inp(snd_gus_dram_port);
}

/* 0x139997: copies bytes to the card's memory from address on, writing the
 * high part of the address only when the low 16 bits wrap. The fourth
 * parameter is not read: 0x13b7db passes snd_gus_port in ECX, which the
 * original changes without saving. */
void snd_gus_upload(const uint8_t *from, int bytes, int address, int unused)
{
    int i, low, high, value;

    high = (address >> 16) & 0xff;
    low = address & 0xffff;
    snd_gus_write_reg_word(0, 0x43, low);
    snd_gus_write_reg_byte(0, 0x44, high);
    outp(snd_gus_register_port, 0x43);
    for (i = 0; i < bytes; i++) {
        outpw(snd_gus_data_low_port, low);
        value = from[i];
        outp(snd_gus_dram_port, value);
        low++;
        if (low > 0xffff) {
            outp(snd_gus_register_port, 0x44);
            high++;
            outp(snd_gus_data_high_port, high);
            outp(snd_gus_register_port, 0x43);
            low = 0;
        }
    }
}

/* 0x139a2a: copies bytes from the card's memory from address on, setting the
 * whole address for each. No caller was found. */
void snd_gus_download(int address, int bytes, uint8_t *to)
{
    int i;

    for (i = 0; i < bytes; i++) {
        snd_gus_write_reg_word(0, 0x43, address & 0xffff);
        snd_gus_write_reg_byte(0, 0x44, (address >> 16) & 0xff);
        *to++ = inp(snd_gus_dram_port);
        address++;
    }
}

/* 0x139a7a: sets register 1 of voice and of voice + 8 to twice rate times 512
 * over snd_gus_rate_divisor, rounded. */
void snd_gus_set_voice_rate(int voice, int rate)
{
    int step;

    step = ((rate << 9) + (snd_gus_rate_divisor >> 1)) / snd_gus_rate_divisor * 2;
    snd_gus_write_reg_word(voice, 1, step);
    snd_gus_write_reg_word(voice + 8, 1, step);
}

/* 0x139abc: sets register 9, the volume, of voice from left and of voice + 8
 * from right, each unless below 0: 255 times 128 for each unit, as a mantissa
 * of up to 255 in bits 4 to 11 and the number of halvings from bit 12. */
void snd_gus_set_voice_volume(int voice, int left, int right)
{
    int volume, exponent;

    if (left >= 0) {
        volume = left * 255 * 0x8000 / 256;
        exponent = 0;
        while (volume > 255) {
            volume >>= 1;
            exponent++;
        }
        snd_gus_write_reg_word(voice, 9, (volume << 4) | (exponent << 12));
    }
    if (right >= 0) {
        volume = right * 255 * 0x8000 / 256;
        exponent = 0;
        while (volume > 255) {
            volume >>= 1;
            exponent++;
        }
        snd_gus_write_reg_word(voice + 8, 9, (volume << 4) | (exponent << 12));
    }
}

/* 0x139b44: sets voice and voice + 8 to play the sample from begin to end,
 * addresses that snd_current_bank is taken from to get the card's. Both are stopped
 * first (register 0, 2) and the rate set unless below 0. loop equal to end,
 * or equal to snd_current_bank, is no loop; registers 2 and 3 take loop - 1 or else
 * begin, 4 and 5 end - 1, 10 and 11 begin. Then the volumes are set and, if
 * voice's bit of snd_gus_start_mask is set, both are started, looping (8) or not (0).
 * The sixth argument is not read. */
void snd_gus_start_voice(int voice, int begin, int end, int rate, int loop, int unused,
                int left, int right)
{
    begin -= (int)snd_current_bank;
    end -= (int)snd_current_bank;
    loop -= (int)snd_current_bank;
    snd_gus_write_reg_byte(voice, 0, 2);
    snd_gus_write_reg_byte(voice + 8, 0, 2);
    if (rate >= 0)
        snd_gus_set_voice_rate(voice, rate);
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
    snd_gus_set_voice_volume(voice, left, right);
    if (snd_gus_start_mask & (1 << voice)) {
        if (loop) {
            snd_gus_write_reg_byte(voice, 0, 8);
            snd_gus_write_reg_byte(voice + 8, 0, 8);
        } else {
            snd_gus_write_reg_byte(voice, 0, 0);
            snd_gus_write_reg_byte(voice + 8, 0, 0);
        }
    }
}

/* 0x139d28: resets the card: stops every one of snd_gus_voices voices and clears
 * its registers, with the panning of the first 8 at 15 and of the others at
 * 0. */
void snd_gus_reset_voices(void)
{
    int voice;

    snd_gus_write_reg_byte(0, 0x4c, 1);
    outp(snd_gus_port - 0x100, 0x43);
    outp(snd_gus_port - 0xf5, 0);
    outp(snd_gus_port - 0x100, 3);
    outp(snd_gus_port - 0xf5, 0);
    snd_gus_write_reg_byte(0, 0xe, (snd_gus_voices - 1) | 0xc0);
    for (voice = 0; voice < snd_gus_voices; voice++) {
        snd_gus_write_reg_byte(voice, 0, 2);
        snd_gus_write_reg_byte(voice, 13, 2);
        snd_gus_write_reg_word(voice, 1, 0);
        snd_gus_write_reg_word(voice, 2, 0);
        snd_gus_write_reg_word(voice, 3, 0);
        snd_gus_write_reg_word(voice, 4, 0);
        snd_gus_write_reg_word(voice, 5, 0);
        snd_gus_write_reg_word(voice, 10, 0);
        snd_gus_write_reg_word(voice, 11, 0);
        snd_gus_write_reg_byte(voice, 6, 0);
        snd_gus_write_reg_byte(voice, 7, 0);
        snd_gus_write_reg_byte(voice, 8, 0);
        if (voice < 8)
            snd_gus_write_reg_byte(voice, 12, 15);
        else
            snd_gus_write_reg_byte(voice, 12, 0);
    }
    snd_gus_write_reg_byte(0, 0x4c, 3);
}

/* 0x139e85: 0x139d28 twice, then writes 1 to the port 0x100 below
 * snd_gus_port and 0 to the first two bytes of the card's memory, which leaves
 * snd_gus_next_addr at 2. */
void snd_gus_reset(void)
{
    snd_gus_reset_voices();
    snd_gus_reset_voices();
    outp(snd_gus_port - 0x100, 1);
    snd_gus_next_addr = 0;
    snd_gus_poke(snd_gus_next_addr++, 0);
    snd_gus_poke(snd_gus_next_addr++, 0);
}

/* 0x139ed2: writes 3 to the port 0x100 below snd_gus_port and 0 to register
 * 0x4c. 0x13b0cd jumps here too. */
void snd_gus_shutdown(void)
{
    outp(snd_gus_port - 0x100, 3);
    snd_gus_write_reg_byte(0, 0x4c, 0);
}

/* 0x139ef4: the card's memory in KB, found by writing a byte at 0 and at each
 * further 256 KB and reading back all those so far: 0 if the first fails, else
 * 256 for each that holds, 0x200 also if only the fourth fails. */
int snd_gus_probe_memory(void)
{
    snd_gus_poke(0, 0x80);
    if (snd_gus_peek(0) != 0x80)
        return 0;
    snd_gus_poke(0x40000, 0x81);
    if (snd_gus_peek(0) != 0x80 || snd_gus_peek(0x40000) != 0x81)
        return 0x100;
    snd_gus_poke(0x80000, 0x82);
    if (snd_gus_peek(0) != 0x80 || snd_gus_peek(0x40000) != 0x81
        || snd_gus_peek(0x80000) != 0x82)
        return 0x200;
    snd_gus_poke(0xc0000, 0x83);
    if (snd_gus_peek(0) != 0x80 || snd_gus_peek(0x40000) != 0x81
        || snd_gus_peek(0x80000) != 0x82 || snd_gus_peek(0xc0000) != 0x83)
        return 0x200;
    return 0x400;
}

/* 0x139fe5: takes the card's base port from ULTRASND, its first three
 * characters in hexadecimal, and works out the registers' ports. If snd_gus_port
 * is then 0x310 to 0x360, resets the card and sizes its memory: snd_gus_memory_kb is
 * 0x200 if there is that much, else 0 and 0x139ed2 is called. Returns
 * snd_gus_memory_kb. */
int snd_gus_detect(void)
{
    char value[0x80];
    int port;

    snd_gus_memory_kb = 0;
    strcpy(value, getenv(snd_env_ultrasnd));
    strupr(value);
    value[3] = 0;
    port = snd_parse_hex((const uint8_t *)value);
    snd_gus_port = port + 0x100;
    snd_gus_voice_port = port + 0x102;
    snd_gus_register_port = port + 0x103;
    snd_gus_data_low_port = port + 0x104;
    snd_gus_data_high_port = port + 0x105;
    snd_gus_dram_port = port + 0x107;
    if (snd_gus_port >= 0x310 && snd_gus_port <= 0x360) {
        snd_gus_reset();
        snd_gus_memory_kb = snd_gus_probe_memory();
        if (snd_gus_memory_kb < 0x200)
            snd_gus_memory_kb = 0;
        else
            snd_gus_memory_kb = 0x200;
        if (!snd_gus_memory_kb)
            snd_gus_shutdown();
    }
    return snd_gus_memory_kb;
}

/* 0x1619b5: the environment variable's name. */
extern char snd_env_blaster[];

/* 0x37bc4d to 0x37bc69: the counters of 0x13a728 and 0x13a813, each its own
 * (inferred: static variables of theirs): the samples to fill, whether a voice
 * has been mixed, the voice and the sample. */
extern int32_t snd_stereo_mix_count, snd_stereo_mix_started, snd_stereo_mix_voice, snd_stereo_mix_sample;
extern int32_t snd_mono_mix_count, snd_mono_mix_started, snd_mono_mix_voice, snd_mono_mix_sample;

/* 0x13a0d5: the DSP's version (command 0xe1), major in the high byte, held to
 * snd_sb_dsp_limit at most. */
int snd_sb_dsp_version(void)
{
    int version;

    asm_dsp_write(0xe1);
    asm_dsp_wait();
    version = inp(snd_dsp_read_port);
    asm_dsp_wait();
    version <<= 8;
    version |= inp(snd_dsp_read_port);
    if (version > snd_sb_dsp_limit) {
        version = snd_sb_dsp_limit;
    }
    return version;
}

/* 0x13a138: resets the DSP (1 and then 0 to base + 6, a millisecond each) and
 * reads the byte it answers with, once one is there or the wait ends. */
int snd_sb_dsp_reset_once(void)
{
    outp(snd_base_port + 6, 1);
    delay(1);
    outp(snd_base_port + 6, 0);
    delay(1);
    asm_dsp_wait();
    return inp(snd_base_port + 0xa);
}

/* 0x13a185: if snd_dsp_v3 is set, sets bit 1 of register 0xe of the mixer. */
void snd_sb_mixer_set_bit1(void)
{
    int value;

    if (snd_dsp_v3) {
        outp(snd_base_port + 4, 0xe);
        value = inp(snd_base_port + 5);
        outp(snd_base_port + 4, 0xe);
        outp(snd_base_port + 5, value | 2);
    }
}

/* 0x13a1c7: calls 0x13a138, which resets the DSP and reads a byte of it, until
 * that is 0xaa or 100 times; whether it was. */
int snd_sb_dsp_reset(void)
{
    int i, value;

    value = 0;
    for (i = 0; (i < 100) & (value != 0xaa); i++)
        value = snd_sb_dsp_reset_once();
    return value == 0xaa;
}

/* 0x13a207: resets the DSP, takes its version and from it which of the
 * versions it is (2 or later, 3, 4, neither 3 nor 4), sets the mixer's bit
 * for version 3 and turns the speaker on (command 0xd1). */
void snd_sb_init_dsp(void)
{
    snd_sb_present = snd_sb_dsp_reset();
    snd_dsp_version = snd_sb_dsp_version();
    if (snd_dsp_version >= 0x200)
        snd_dsp_v2_or_later = 1;
    else
        snd_dsp_v2_or_later = 0;
    if (snd_dsp_version >> 8 == 3)
        snd_dsp_v3 = 1;
    else
        snd_dsp_v3 = 0;
    if (snd_dsp_version >> 8 == 4)
        snd_dsp_v4 = 1;
    else
        snd_dsp_v4 = 0;
    if (snd_dsp_v3 || snd_dsp_v4) {
        snd_dsp_v1 = 0;
    } else {
        snd_dsp_v1 = 1;
    }
    snd_sb_mixer_set_bit1();
    asm_dsp_write(0xd1);
}

/* 0x13a2a0: finds the first key in s and copies what follows it, up to a space
 * or the end, to to; an empty string if there is no key. */
void snd_blaster_field(char key, const char *s, char *to)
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
 * snd_sb_present. 0 without that if snd_sb_dsp_limit, the highest DSP version taken
 * (inferred, from 0x13a0d5), is below 0x100 or BLASTER is empty. */
int snd_sb_detect(void)
{
    char settings[0x80];
    char value[0x80];

    snd_dsp_v4 = 0;
    snd_dsp_v3 = 0;
    snd_dsp_v1 = 0;
    snd_sb_present = 0;
    if (snd_sb_dsp_limit < 0x100)
        return 0;
    strcpy(settings, getenv(snd_env_blaster));
    strupr(settings);
    if (!settings[0])
        return 0;
    snd_blaster_field('A', settings, value);
    snd_base_port = snd_parse_hex((const uint8_t *)value);
    snd_blaster_field('I', settings, value);
    snd_irq_vector = snd_parse_decimal((const uint8_t *)value);
    snd_blaster_field('D', settings, value);
    snd_dma_channel = snd_parse_decimal((const uint8_t *)value);
    snd_blaster_field('T', settings, value);
    snd_blaster_type = snd_parse_decimal((const uint8_t *)value);
    snd_dsp_read_port = snd_base_port + 0xa;
    snd_dsp_write_port = snd_base_port + 0xc;
    snd_dsp_ack_port = snd_base_port + 0xe;
    if (snd_irq_vector < 8) {
        snd_pic_command_port = 0x20;
        snd_pic_mask_port = 0x21;
        snd_irq_vector += 8;
    } else {
        snd_pic_command_port = 0xa0;
        snd_pic_mask_port = 0xa1;
        snd_irq_vector += 0x68;
    }
    if (snd_dma_channel == 0)
        snd_dma_page_port = 0x87;
    if (snd_dma_channel == 1)
        snd_dma_page_port = 0x83;
    if (snd_dma_channel == 2)
        snd_dma_page_port = 0x81;
    if (snd_dma_channel == 3)
        snd_dma_page_port = 0x82;
    snd_dma_address_port = snd_dma_channel * 2;
    snd_dma_count_port = snd_dma_channel * 2 + 1;
    snd_dma_mask_port = 0xa;
    snd_dma_unmask_value = snd_dma_channel;
    snd_dma_mask_value = snd_dma_channel + 4;
    snd_dma_mode_port = 0xb;
    snd_dma_flipflop_port = 0xc;
    snd_dma_mode = snd_dma_channel + 0x48;
    snd_sb_init_dsp();
    return snd_sb_present;
}

/* 0x13a500: sets the output rate, for version 4 as the rate itself (command
 * 0x41, high byte first), else as the time constant (0x40), then the DMA
 * channel's mode and the page of the buffer to be played next. */
void snd_sb_set_rate(void)
{
    if (snd_dsp_v4) {
        asm_dsp_write(0x41);
        asm_dsp_write(snd_sb_rate >> 8);
        asm_dsp_write(snd_sb_rate);
    } else {
        asm_dsp_write(0x40);
        asm_dsp_write(snd_time_constant);
    }
    outp(snd_dma_mode_port, snd_dma_mode);
    outp(snd_dma_page_port, (int)snd_next_buffer >> 16);
}

/* 0x13a591: returns 0. No caller was found. */
int snd_return_zero(void)
{
    return 0;
}

/* 0x13a594: starts the DSP on a block of snd_block_samples samples, twice as many
 * for version 3 or 4: for 4, 8-bit auto-initialised output in stereo (0xc6,
 * mode 0x20); for 2 or later the block's size (0x48) and auto-initialised
 * output (0x1c), at high speed (0x90) from 23000 on; before 2, single-cycle
 * output (0x14), at high speed (0x48, 0x91) from 23000 on. */
void snd_sb_start_block(void)
{
    int rate, count, high;
    uint8_t low;

    rate = snd_sb_rate;
    if (snd_dsp_v3 || snd_dsp_v4) {
        count = snd_block_samples * 2;
    } else {
        count = snd_block_samples;
    }
    low = --count;
    high = count >> 8;
    if (snd_dsp_v4) {
        asm_dsp_write(0xc6);
        asm_dsp_write(0x20);
        asm_dsp_write(low);
        asm_dsp_write(high);
    } else if (snd_dsp_v2_or_later) {
        if (rate < 0x59d8) {
            asm_dsp_write(0x48);
            asm_dsp_write(low);
            asm_dsp_write(high);
            asm_dsp_write(0x1c);
        } else {
            asm_dsp_write(0x48);
            asm_dsp_write(low);
            asm_dsp_write(high);
            asm_dsp_write(0x90);
        }
    } else {
        if (rate < 0x59d8) {
            asm_dsp_write(0x14);
            asm_dsp_write(low);
            asm_dsp_write(high);
        } else {
            asm_dsp_write(0x48);
            asm_dsp_write(low);
            asm_dsp_write(high);
            asm_dsp_write(0x91);
        }
    }
}

/* 0x13a728: fills snd_next_buffer with snd_block_samples times 2 bytes. The voices that
 * are playing are mixed into words after that address by 0x13c473, and the
 * high byte of each word, made unsigned, is then stored; with none playing
 * every byte is 0x80, written four at a time. */
void snd_mix_buffer_stereo(void)
{
    snd_stereo_mix_count = snd_block_samples * 2;
    snd_stereo_mix_started = 0;
    for (snd_stereo_mix_voice = 0; snd_stereo_mix_voice < 8; snd_stereo_mix_voice++) {
        if (snd_voice_positions[snd_stereo_mix_voice]) {
            if (snd_stereo_mix_started)
                snd_mix_voice_stereo(snd_stereo_mix_voice, 1, snd_next_buffer, snd_next_buffer + snd_stereo_mix_count * 2);
            else
                snd_mix_voice_stereo(snd_stereo_mix_voice, 0, snd_next_buffer, snd_next_buffer + snd_stereo_mix_count * 2);
            snd_stereo_mix_started = 1;
        }
    }
    if (snd_stereo_mix_started) {
        for (snd_stereo_mix_sample = 0; snd_stereo_mix_sample < snd_stereo_mix_count; snd_stereo_mix_sample++)
            snd_next_buffer[snd_stereo_mix_sample] = snd_next_buffer[snd_stereo_mix_sample * 2 + 1] ^ 0x80;
    } else {
        for (snd_stereo_mix_sample = 0; snd_stereo_mix_sample < snd_stereo_mix_count; snd_stereo_mix_sample += 4)
            *(uint32_t *)(snd_next_buffer + snd_stereo_mix_sample) = 0x80808080;
    }
}

/* 0x13a813: as 0x13a728 for snd_block_samples bytes, with 0x13c586 as the mixer. */
void snd_mix_buffer_mono(void)
{
    snd_mono_mix_count = snd_block_samples;
    snd_mono_mix_started = 0;
    for (snd_mono_mix_voice = 0; snd_mono_mix_voice < 8; snd_mono_mix_voice++) {
        if (snd_voice_positions[snd_mono_mix_voice]) {
            if (snd_mono_mix_started)
                snd_mix_voice_mono(snd_mono_mix_voice, 1, snd_next_buffer, snd_next_buffer + snd_mono_mix_count * 2);
            else
                snd_mix_voice_mono(snd_mono_mix_voice, 0, snd_next_buffer, snd_next_buffer + snd_mono_mix_count * 2);
            snd_mono_mix_started = 1;
        }
    }
    if (snd_mono_mix_started) {
        for (snd_mono_mix_sample = 0; snd_mono_mix_sample < snd_mono_mix_count; snd_mono_mix_sample++)
            snd_next_buffer[snd_mono_mix_sample] = snd_next_buffer[snd_mono_mix_sample * 2 + 1] ^ 0x80;
    } else {
        for (snd_mono_mix_sample = 0; snd_mono_mix_sample < snd_mono_mix_count; snd_mono_mix_sample += 4)
            *(uint32_t *)(snd_next_buffer + snd_mono_mix_sample) = 0x80808080;
    }
}

/* 0x13a900: the card's interrupt handler: programs the DMA channel for the
 * buffer at snd_next_buffer, acknowledges the card, starts the next block unless
 * snd_dsp_v2_or_later is set (0x13a594), turns to the other of the two buffers and,
 * unless a call of it is still filling one, fills that. */
void __interrupt __far snd_sb_isr(void)
{
    int32_t block, count, gain;
    uint8_t which;

    asm_out(snd_dma_mask_value, snd_dma_mask_port);
    asm_out(0, snd_dma_flipflop_port);
    asm_out_w((uint32_t)snd_next_buffer, snd_dma_address_port);
    block = asm_pass_eax(snd_block_samples);
    count = asm_pass_ecx(snd_dsp_v4 | snd_dsp_v3);
    block = asm_shl_cl(block, count);
    asm_out_w(block - 1, snd_dma_count_port);
    asm_out(snd_dma_unmask_value, snd_dma_mask_port);
    asm_in(snd_dsp_ack_port);
    if (!snd_dsp_v2_or_later)
        snd_sb_start_block();
    which = asm_xor_ah_1(snd_buffer_index);
    snd_next_buffer = snd_output_buffers[which];
    snd_buffer_index = which;
    asm_pass_edx(snd_irq_count++);
    gain = asm_pass_edx(snd_irq_step);
    snd_irq_sum += gain;
    if (!snd_sb_filling) {
        snd_sb_filling = asm_pass_edi(1);
        if (snd_dsp_v3 || snd_dsp_v4)
            snd_mix_buffer_stereo();
        else if (snd_dsp_v1)
            snd_mix_buffer_mono();
        snd_sb_filling = 0;
    }
    outp(0x20, 0x20);
    if (snd_pic_command_port != 0x20)
        outp(snd_pic_command_port, 0x20);
}

/* 0x13aa0a: takes the interrupt snd_irq_vector for 0x13a900, keeping the old
 * handler, and unmasks its line, and line 2 if the vector is 0x70 or more. */
void snd_sb_hook_irq(void)
{
    int mask;

    snd_irq_count = 0;
    snd_irq_sum = 0;
    snd_irq_step = 0xb6db;
    /* Worked out ahead of the two calls, which the match needs. */
    mask = (1 << (snd_irq_vector & 7)) ^ 0xff;
    snd_old_irq_handler = _dos_getvect(snd_irq_vector);
    _dos_setvect(snd_irq_vector, snd_sb_isr);
    snd_old_irq_mask = inp(snd_pic_mask_port);
    outp(snd_pic_mask_port, snd_old_irq_mask & mask);
    if (snd_irq_vector >= 0x70) {
        snd_old_master_mask = inp(0x21);
        outp(0x21, snd_old_master_mask & 0xfb);
    }
}

/* 0x13aa9a: with interrupts disabled, halts the DSP's DMA (0xd0) and masks
 * the channel, four times, resets the DSP, puts back the interrupt masks
 * 0x13aa0a found and the interrupt's old handler. */
void snd_sb_unhook_irq(void)
{
    asm_pushf_cli();
    asm_dsp_write(0xd0);
    asm_out(snd_dma_mask_value, snd_dma_mask_port);
    asm_dsp_write(0xd0);
    asm_out(snd_dma_mask_value, snd_dma_mask_port);
    asm_dsp_write(0xd0);
    asm_out(snd_dma_mask_value, snd_dma_mask_port);
    asm_dsp_write(0xd0);
    asm_out(snd_dma_mask_value, snd_dma_mask_port);
    snd_sb_dsp_reset();
    outp(snd_pic_mask_port, snd_old_irq_mask);
    if (snd_irq_vector >= 0x70) {
        outp(0x21, snd_old_master_mask);
    }
    _dos_setvect(snd_irq_vector, snd_old_irq_handler);
    asm_popf();
}

/* 0x13ab64: fills snd_volume_table, 256 samples for each of 256 volumes: the sample,
 * taken as signed, times the volume times 200, or 400 if snd_dsp_v4 or
 * snd_dsp_v3 is set, over 800. */
void snd_build_volume_table(void)
{
    int n, i, volume, scale;

    scale = 200;
    if (snd_dsp_v4 || snd_dsp_v3)
        scale *= 2;
    n = 0;
    volume = 0;
    while (volume < 256) {
        for (i = 0; i < 128; i++)
            snd_volume_table[n++] = i * volume * scale / 800;
        for (i = -128; i < 0; i++)
            snd_volume_table[n++] = i * volume * scale / 800;
        volume++;
    }
}

/* 0x1619bd, 0x1619d1, 0x1619e5, 0x1619f1, 0x1619f4, 0x161a0b, 0x161a26,
 * 0x161a34, 0x161a43, 0x161a58, 0x161a69, 0x161a6e: messages, names and the
 * mode "rb". */
extern char snd_dos_alloc_error_text[], snd_dos_free_error_text[], snd_lock_error_text[], snd_file_mode_read[];
extern char snd_missing_file_fmt[], snd_raw_glob[], snd_dir_error_text[], snd_define_fmt[];
extern char snd_bank_path[], snd_custom_dir[], snd_sfx_suffix[], snd_no_memory_text[];

/* 0x13974d: in the code object, a path whose file name 0x13b326 replaces. */
typedef struct {
    char text[34];
} path13974d_t;
extern const path13974d_t snd_raw_path_template;

/* 0x13ac38: sets the rate of voice, unless rate is below 0, and its step
 * through a sample, 16 bits of it a fraction. */
void snd_voice_set_rate(int voice, int rate)
{
    if (rate < 0)
        rate = snd_voice_rates[voice];
    else
        snd_voice_rates[voice] = rate;
    snd_voice_steps[voice] = (uint32_t)(snd_voice_rates[voice] << 16) / snd_sb_rate_divisor;
    if (snd_gus_memory_kb)
        snd_gus_set_voice_rate(voice, rate);
}

/* 0x13ac88: sets the volume of voice, held within 0 to 255, unless volume is
 * below 0, and the two sides' shares of it. */
void snd_voice_set_volume(int voice, int volume)
{
    int first, second;

    if (volume < 0)
        volume = snd_voice_volumes[voice];
    if (volume < 0)
        volume = 0;
    if (volume > 255)
        volume = 255;
    snd_voice_volumes[voice] = volume;
    first = (uint32_t)(volume * snd_voice_pans[voice]) >> 8;
    second = snd_voice_volumes[voice] - first;
    snd_voice_first_volumes[voice] = first;
    snd_voice_second_volumes[voice] = second;
    if (snd_gus_memory_kb)
        snd_gus_set_voice_volume(voice, first, second);
}

/* 0x13aceb: as 0x13ac88 for the pan, the first side's share of 256. */
void snd_voice_set_pan(int voice, int pan)
{
    int first, second;

    if (pan < 0)
        pan = snd_voice_pans[voice];
    if (pan < 0)
        pan = 0;
    if (pan > 255)
        pan = 255;
    snd_voice_pans[voice] = pan;
    first = (uint32_t)(snd_voice_volumes[voice] * snd_voice_pans[voice]) >> 8;
    second = snd_voice_volumes[voice] - first;
    snd_voice_first_volumes[voice] = first;
    snd_voice_second_volumes[voice] = second;
    if (snd_gus_memory_kb)
        snd_gus_set_voice_volume(voice, first, second);
}

/* 0x13ad53: starts voice on the sample from begin to end, which goes back to
 * loop at the end unless loop is 0. The mixer finds the voice stopped while
 * the other fields are set. */
void snd_voice_play(int voice, const uint8_t *begin, const uint8_t *end, int rate,
                const uint8_t *loop, int volume, int pan)
{
    snd_voice_ends[voice] = end;
    snd_voice_loops[voice] = loop;
    snd_voice_positions[voice] = 0;
    snd_voice_fractions[voice] = 0;
    if (!loop)
        loop = end;
    if (snd_gus_memory_kb)
        snd_gus_start_voice(voice, (int)begin, (int)end, 0, (int)loop, (int)end, 0, 0);
    snd_voice_set_pan(voice, pan);
    snd_voice_set_volume(voice, volume);
    snd_voice_set_rate(voice, rate);
    snd_voice_positions[voice] = begin;
}

/* 0x13adca: with interrupts disabled, fills the buffer to be played next,
 * halts the DSP's DMA and masks the channel four times, sets the rate, then
 * programs the channel for the buffer as 0x13a900 does, acknowledges the DSP
 * and starts its block. */
void snd_sb_start_output(void)
{
    int32_t block, count;

    asm_pushf_cli();
    if (snd_dsp_v3 || snd_dsp_v4) {
        snd_mix_buffer_stereo();
    } else if (snd_dsp_v1) {
        snd_mix_buffer_mono();
    }
    asm_dsp_write(0xd0);
    asm_out(snd_dma_mask_value, snd_dma_mask_port);
    asm_dsp_write(0xd0);
    asm_out(snd_dma_mask_value, snd_dma_mask_port);
    asm_dsp_write(0xd0);
    asm_out(snd_dma_mask_value, snd_dma_mask_port);
    asm_dsp_write(0xd0);
    asm_out(snd_dma_mask_value, snd_dma_mask_port);
    snd_sb_set_rate();
    asm_out(0, snd_dma_flipflop_port);
    asm_out_w((uint32_t)snd_next_buffer, snd_dma_address_port);
    block = asm_pass_eax(snd_block_samples);
    count = asm_pass_ecx(snd_dsp_v4 | snd_dsp_v3);
    block = asm_shl_cl(block, count);
    asm_out_w(block - 1, snd_dma_count_port);
    asm_out(snd_dma_unmask_value, snd_dma_mask_port);
    asm_in(snd_dsp_ack_port);
    snd_sb_start_block();
    asm_popf();
}

/* 0x13aed0: sets the output to rate, held within 4000 to 40000 and rounded to
 * what the card's time constant gives: a buffer holds 1/70 of a second, and
 * with snd_dsp_v3 set, where the output is stereo (inferred), the mixer runs
 * at half the rate. Sets the voices again and calls 0x13adca. */
void snd_sb_set_output_rate(int rate)
{
    int voice;

    if ((uint32_t)rate < 4000)
        rate = 4000;
    if ((uint32_t)rate > 40000)
        rate = 40000;
    snd_sb_rate = rate;
    snd_time_constant = 256 - 1000000 / rate;
    snd_sb_rate = 1000000 / (256 - snd_time_constant);
    snd_block_samples = snd_sb_rate / 70;
    if (snd_dsp_v3) {
        snd_sb_rate_divisor = snd_sb_rate / 2;
        snd_block_samples >>= 1;
    } else {
        snd_sb_rate_divisor = snd_sb_rate;
    }
    for (voice = 0; voice < 8; voice++) {
        snd_voice_set_rate(voice, snd_voice_rates[voice]);
        snd_voice_set_volume(voice, snd_voice_volumes[voice]);
    }
    snd_sb_start_output();
}

/* 0x13af91: 0x13aed0, if there is a Sound Blaster. */
void snd_set_output_rate(int rate)
{
    if (snd_sb_present)
        snd_sb_set_output_rate(rate);
}

/* 0x13af9f: stops the voices and centres them; with a Sound Blaster also
 * allocates 64 KB of DOS memory, places the two buffers of 16 KB where the
 * first 32 KB do not cross a 64 KB boundary, and starts the output. */
void snd_start_mixer(void)
{
    int voice;
    int end_page;

    for (voice = 0; voice < 8; voice++) {
        snd_voice_positions[voice] = 0;
        snd_voice_fractions[voice] = 0;
        snd_voice_ends[voice] = 0;
        snd_voice_loops[voice] = 0;
        snd_voice_steps[voice] = 0;
        snd_voice_rates[voice] = 0;
        snd_voice_volumes[voice] = 0;
        snd_voice_first_volumes[voice] = 0;
        snd_voice_second_volumes[voice] = 0;
        snd_voice_pans[voice] = 0x7f;
    }
    if (snd_sb_present) {
        snd_dos_block = dpmi_dos_alloc(0x10000);
        if (!snd_dos_block) {
            printf(snd_dos_alloc_error_text);
            exit(1);
        }
        snd_next_buffer = (uint8_t *)((snd_dos_block & 0xffff) << 4);
        for (;;) {
            end_page = ((int)snd_next_buffer + 0x8000) >> 16;
            if ((int)snd_next_buffer >> 16 == end_page)
                break;
            snd_next_buffer++;
        }
        snd_output_buffers[0] = snd_next_buffer;
        snd_output_buffers[1] = snd_next_buffer + 0x4000;
        snd_buffer_index = 0;
        snd_build_volume_table();
        snd_sb_hook_irq();
        snd_sb_set_output_rate(snd_sb_rate);
    }
}

/* 0x13b093: stops the cards' output and frees the DOS memory. */
void snd_shutdown(void)
{
    if (snd_sb_present) {
        snd_sb_unhook_irq();
        if (dpmi_dos_free(snd_dos_block)) {
            printf(snd_dos_free_error_text);
            exit(1);
        }
    }
    if (snd_gus_memory_kb)
        snd_gus_shutdown();
}

/* 0x13b0d4: locks bytes of memory from start (DPMI function 0x600). */
void dpmi_lock_memory(const void *start, uint32_t bytes)
{
    union REGS regs;

    regs.x.eax = 0x600;
    regs.x.ebx = (uint32_t)start >> 16;
    regs.x.ecx = (uint32_t)start & 0xffff;
    regs.x.esi = bytes >> 16;
    regs.x.edi = bytes & 0xffff;
    int386(0x31, &regs, &regs);
    if (regs.x.cflag) {
        gfx_set_bios_mode(3);
        printf(snd_lock_error_text);
        exit(1);
    }
}

/* 0x13b13f: resamples bytes of signed samples at rate to new_rate, in steps of
 * 1/1024 of a sample with linear interpolation; returns the number written.
 * It reads one sample past from's last. */
int snd_resample_linear(const int8_t *from, uint8_t *to, uint32_t bytes, int rate,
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

/* 0x13b1b7: loads a bank from the file name to snd_current_bank, resampling what
 * follows its tables from rate to new_rate through file_read_buffer, adds 255 zero
 * bytes and rewrites the tables: each sound's length becomes
 * new_rate * 3 / rate thirds of what it was, and the sounds follow each
 * other. Returns the bank's length. */
int snd_bank_load_resampled(const char *name, int rate, int new_rate)
{
    FILE *file;
    uint8_t *to;
    int left, scale, i;
    uint32_t fill, position, length;

    to = (uint8_t *)snd_current_bank;
    left = file_unpacked_length(name);
    file = fopen(name, snd_file_mode_read);
    if (!file) {
        printf(snd_missing_file_fmt, name);
        exit(1);
    }
    fread(to, sizeof(sfxbank_t), 1, file);
    left -= sizeof(sfxbank_t);
    to += sizeof(sfxbank_t);
    while (left) {
        if (left > 0x8000) {
            fread(file_read_buffer, 0x8000, 1, file);
            left -= 0x8000;
            to += snd_resample_linear((const int8_t *)file_read_buffer, to, 0x8000, rate,
                             new_rate);
        } else {
            fread(file_read_buffer, left, 1, file);
            to += snd_resample_linear((const int8_t *)file_read_buffer, to, left, rate,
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
        length = snd_current_bank->end[i] - snd_current_bank->start[i];
        snd_current_bank->start[i] = position * scale / 3;
        position += length;
        snd_current_bank->end[i] = position * scale / 3;
    }
    return to - (uint8_t *)snd_current_bank;
}

/* 0x13b326: makes a bank at snd_current_bank of the files that match snd_raw_glob, in
 * the order the directory gives, each read 0x100 bytes ahead of its place and
 * resampled down to it from 20000 to 0x3c00; prints a #define of each name
 * and writes the bank to the file snd_bank_path. */
void snd_bank_build_from_dir(void)
{
    path13974d_t path = snd_raw_path_template;
    DIR *dir;
    struct dirent *entry;
    int count, bytes, position;
    uint8_t *sample;

    count = 0;
    position = 0;
    dir = opendir(snd_raw_glob);
    if (!dir) {
        printf(snd_dir_error_text);
        exit(1);
    }
    entry = readdir(dir);
    while (entry) {
        snd_current_bank->start[count] = position;
        strcpy(path.text + 21, entry->d_name);
        bytes = file_unpacked_length(path.text);
        file_load(path.text, (uint8_t *)(snd_current_bank + 1) + position + 0x100);
        sample = (uint8_t *)(snd_current_bank + 1) + position;
        position += snd_resample_linear((const int8_t *)(sample + 0x100), sample, bytes,
                               20000, 0x3c00);
        snd_current_bank->end[count] = position;
        printf(snd_define_fmt, entry->d_name, count);
        count++;
        entry = readdir(dir);
    }
    closedir(dir);
    file_save(snd_bank_path, snd_current_bank, position + sizeof(sfxbank_t));
}

/* 0x13b472: plays sound on the next voice in turn, from the Sound Blaster's
 * bank worm / 4, or the second bank with an UltraSound. With menu_overlay_open set
 * only sounds 0x3d and 0x1a are played. */
void snd_play(int sound, int pan, int volume, int worm)
{
    if (menu_overlay_open && sound != 0x3d && sound != 0x1a)
        return;
    if (!demo_running) {
        snd_next_voice = (snd_next_voice + 1) & 7;
        if (snd_gus_memory_kb)
            snd_current_bank = snd_banks[1];
        else
            snd_current_bank = snd_banks[worm / 4];
        snd_voice_play(snd_next_voice,
                   (uint8_t *)(snd_current_bank + 1) + snd_current_bank->start[sound],
                   (uint8_t *)(snd_current_bank + 1) + snd_current_bank->end[sound],
                   snd_play_rate, 0, volume * saved_settings.effects_volume / 10, pan);
    }
}

/* 0x13b51e: copies the bank from to to, bytes of it at rate resampled to
 * new_rate without interpolation: the 512 offsets of its tables divided by
 * the step of 1/256 of a sample, the samples, and then zeros, four at a time,
 * from the end of them to offset 0xbe000 after to's tables. Sets
 * snd_play_rate, the rate sounds are played at, to new_rate. */
void snd_bank_resample(const uint8_t *from, uint8_t *to, int bytes, int rate,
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
    snd_play_rate = new_rate;
}

/* 0x13b5d4: loads the sound effects again for each team whose name has
 * changed, going by a hash of it: the team menu_first_team for the UltraSound's one
 * bank, and each side's for the Sound Blaster's. */
void snd_reload_team_banks(void)
{
    int team, side, i;
    int32_t hash;

    input_tick_save();
    if (snd_gus_memory_kb) {
        team = menu_first_team;
        side = 0;
        hash = 0;
        for (i = 0;
             i < 8 && saved_settings.team_flags[team].name[i] != ' '
             && saved_settings.team_flags[team].name[i];
             i++) {
            hash = (hash ^ saved_settings.team_flags[team].name[i]) * 2;
        }
        if (hash != snd_bank_hashes[side]) {
            snd_bank_hashes[side] = hash;
            snd_bank_load_team(side, saved_settings.team_flags[team].name);
        }
    }
    if (snd_sb_present) {
        for (side = 0; side < menu_teams_chosen; side++) {
            team = match_side_teams[side];
            hash = 0;
            for (i = 0;
                 i < 8 && saved_settings.team_flags[team].name[i] != ' '
                 && saved_settings.team_flags[team].name[i];
                 i++) {
                hash = (hash ^ saved_settings.team_flags[team].name[i]) * 2;
            }
            if (hash != snd_bank_hashes[side]) {
                snd_bank_hashes[side] = hash;
                snd_bank_load_team(side, saved_settings.team_flags[team].name);
            }
        }
    }
    input_tick_restore();
}

/* 0x13b6c0: loads to the bank slot the file named after the first word of
 * name, of up to 8 characters; with an UltraSound, copies snd_gus_memory_kb KB to the
 * card from the bank loaded, or, with 0x200 KB or less, from the bank 1 that
 * 0x13b51e makes of it at 0x2800. As the original, it reads name[8] before it
 * finds n at 8: for a team's name, the byte after it in the record. */
void snd_bank_load_team(int slot, const char *name)
{
    char path[0x80];
    char word[9];
    int n;

    input_tick_save();
    if (snd_sb_present || snd_gus_memory_kb) {
        n = 0;
        while (name[n] != ' ' && name[n] && n < 8) {
            word[n] = name[n];
            n++;
        }
        word[n] = 0;
        sprintf(path, snd_custom_dir);
        strcat(path, word);
        strcat(path, snd_sfx_suffix);
        file_load(path, snd_banks[slot]);
        if (snd_gus_memory_kb) {
            if (snd_gus_memory_kb > 0x200) {
                snd_gus_upload((const uint8_t *)snd_banks[0], snd_gus_memory_kb << 10, 0,
                           snd_gus_port);
            } else {
                snd_bank_resample((const uint8_t *)snd_banks[0],
                           (uint8_t *)snd_banks[1], 0xbe800, 0x3c00, 0x2800);
                snd_gus_upload((const uint8_t *)snd_banks[1], snd_gus_memory_kb << 10, 0,
                           snd_gus_port);
            }
        }
    }
    input_tick_restore();
}

/* 0x13b7f1: sets up the sound at the output rate given: locks the mixers'
 * code, looks for a Sound Blaster and, failing that, an UltraSound, and
 * returns 0 for neither. The first time, allocates and locks the four banks
 * and loads the effects. */
int snd_init(int rate)
{
    int i;

    if (!snd_banks_loaded)
        snd_play_rate = 0x3c00;
    snd_card_present = 0;
    snd_sample_space = 0x300000;
    dpmi_lock_memory((const void *)snd_mixer_code_start,
               (const char *)snd_mixer_code_end - (const char *)snd_mixer_code_start);
    if (!snd_sb_detect() && !snd_gus_detect())
        return 0;
    if (snd_gus_memory_kb && snd_gus_memory_kb < 0x400)
        snd_sample_space = 0x80000;
    if (snd_gus_memory_kb || snd_sb_present)
        snd_card_present = 1;
    if (!snd_banks_loaded && (snd_gus_memory_kb || snd_sb_present)) {
        for (i = 0; i < 4; i++) {
            snd_banks[i] = malloc(0xc0000);
            if (!snd_banks[i]) {
                gfx_set_bios_mode(3);
                printf(snd_no_memory_text);
                exit(1);
            }
            dpmi_lock_memory(snd_banks[i], 0xc0000);
        }
    }
    if (!snd_banks_loaded) {
        if (snd_gus_memory_kb)
            snd_bank_load_team(0, saved_settings.team_flags[0].name);
        if (snd_sb_present) {
            for (i = 0; i < 4; i++)
                snd_bank_load_team(i, saved_settings.team_flags[i].name);
        }
        snd_banks_loaded = 1;
    }
    snd_start_mixer();
    snd_set_output_rate(rate);
    return 1;
}

/* 0x13b94f: frees the four banks. */
void snd_free_banks(void)
{
    int i;

    for (i = 0; i < 4; i++)
        free(snd_banks[i]);
}
