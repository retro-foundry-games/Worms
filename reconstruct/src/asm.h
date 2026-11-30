/* Assembly macros: the hardware steps that neither Watcom C/C++32 10.0a's C
 * nor an intrinsic of its headers gives (docs/bytematching.md, Rules). Each is
 * one step and carries no computation, call or game variable; what it reads
 * or writes passes through parm, value and modify, so the compiler allocates
 * the registers. */
#ifndef ASM_H
#define ASM_H

#include <stdint.h>

/* pushfd; cli: saves the flags on the stack and disables interrupts, for a
 * section that must leave the interrupt flag as its caller had it.
 * `<i86.h>`'s `_disable` and `_enable` do not restore what was there, and no
 * header names pushfd. Must be paired with asm_popf in the same function,
 * with no local of the stack frame addressed between. */
void asm_pushf_cli(void);
#pragma aux asm_pushf_cli = "pushfd" "cli";

/* popfd: restores the flags asm_pushf_cli saved, the interrupt flag among
 * them. No header names popfd. */
void asm_popf(void);
#pragma aux asm_popf = "popfd";

/* The DSP's wait and write: up to 0xffff reads of port until bit 7 is clear,
 * then value written to it. C's loop compiles to a count and a branch, never
 * to loopne, and no header has the wait. */
void asm_dsp_write(int port, uint8_t value);
#pragma aux asm_dsp_write = \
    "mov ecx,0ffffh" \
    "again: in al,dx" \
    "test al,80h" \
    "loopne again" \
    "mov al,ah" \
    "out dx,al" \
    parm [edx] [ah] modify [eax ecx];

/* The DSP's wait for a byte to read: up to 0xffff reads of port until bit 7
 * is set (loope). The read itself is inp's. */
void asm_dsp_wait(int port);
#pragma aux asm_dsp_wait = \
    "mov ecx,0ffffh" \
    "again: in al,dx" \
    "test al,80h" \
    "loope again" \
    parm [edx] modify [eax ecx];

/* rol al, 1: rotates a byte left by one, bit 7 into bit 0. 10.0a compiles
 * C's (v << 1 | v >> 7) on a uint8_t to shifts and an or, and `<stdlib.h>`'s
 * _rotl and _lrotl rotate the whole dword. */
uint8_t asm_rolb(uint8_t value);
#pragma aux asm_rolb = "rol al,1" parm [al] value [al];

#endif
