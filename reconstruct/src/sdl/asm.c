/* SPDX-License-Identifier: GPL-2.0-or-later */
/* asm.h's single steps in C, and the calls from C into the assembly units,
 * whose routines take their arguments in registers as Watcom passes them. */
#include <stdint.h>

#include <conio.h>

#include "port.h"

void asm_out(int value, int port) { outp(port, value & 0xff); }

void asm_out_w(int value, int port)
{
    outp(port, value & 0xff);
    outp(port, value >> 8 & 0xff);
}

uint8_t asm_in(int port) { return inp(port); }
void asm_out_20(uint8_t value) { (void)value; }
void asm_dsp_write(uint8_t value) { (void)value; }
void asm_dsp_wait(void) { }
uint8_t asm_rolb(uint8_t value) { return value << 1 | value >> 7; }
uint8_t asm_xor_ah_1(uint8_t value) { return value ^ 1; }
int asm_shl_cl(int value, int count) { return (uint32_t)value << (count & 31); }
int asm_lea_sub2(int value) { return value - 2; }
int asm_lea_sub2_edi(int value) { return value - 2; }
int asm_zero_eax(void) { return 0; }
int asm_and_f_eax(int value) { return value & 15; }
int asm_pass_eax(int value) { return value; }
int asm_pass_ebx(int value) { return value; }
int asm_pass_ecx(int value) { return value; }
int asm_pass_edx(int value) { return value; }
int asm_pass_edi(int value) { return value; }
int asm_pass_esi(int value) { return value; }
int asm_kbd_read(void) { return irq_key_read(); }

/* cdecl name(a, b, c, d) -> native_name with eax, edx, ebx, ecx. */
#define WATCOM(name)                                                        \
    __asm__(".text\n.globl " #name "\n" #name ":\n"                         \
            "push %ebp\n push %ebx\n push %esi\n push %edi\n"               \
            "mov 20(%esp), %eax\n mov 24(%esp), %edx\n"                     \
            "mov 28(%esp), %ebx\n mov 32(%esp), %ecx\n"                     \
            "call native_" #name "\n"                                       \
            "pop %edi\n pop %esi\n pop %ebx\n pop %ebp\n ret\n")

WATCOM(gfx_copy_view_linear);
WATCOM(gfx_copy_glyph8);
WATCOM(gfx_blit_sprite);
WATCOM(gfx_overlay_msg_line);
WATCOM(gfx_overlay_rows);
WATCOM(gfx_blit_glyph10);
WATCOM(snd_mix_voice_stereo);
WATCOM(snd_mix_voice_mono);
