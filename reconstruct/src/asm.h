/* Assembly macros: the hardware steps that neither Watcom C/C++32 10.0a's C
 * nor an intrinsic of its headers gives (docs/bytematching.md, Rules). Each is
 * one step and carries no computation, call or branch but the DSP's wait. The
 * only game variables one names are the DSP's two status ports, which it
 * loads; anything else it reads or writes passes through parm, value and
 * modify, so the compiler allocates the registers. A port's name cannot be an
 * argument: 10.0a takes each string of a pragma as one instruction and has no
 * _asm, so a macro that names a port is that port's. */
#ifndef ASM_H
#define ASM_H

#include <stdint.h>

#include "worms.h"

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

/* The DSP's wait and write: up to 0xffff reads of its write port snd_dsp_write_port
 * until bit 7 is clear, then value written to it. C's loop compiles to a
 * count and a branch, never to loopne, and no header has the wait. The port
 * is loaded inside: passed in EDX, under either order of the parameters,
 * 10.0a loads it ahead of a value read from memory or a register into AH. */
void asm_dsp_write(uint8_t value);
#pragma aux asm_dsp_write = \
    "mov edx,snd_dsp_write_port" \
    "mov ecx,0ffffh" \
    "again: in al,dx" \
    "test al,80h" \
    "loopne again" \
    "mov al,ah" \
    "out dx,al" \
    parm [ah] modify [eax ecx edx];

/* The DSP's wait for a byte to read: up to 0xffff reads of its read status
 * port snd_dsp_ack_port until bit 7 is set (loope). The read itself is inp's. The
 * port is loaded inside: passed in EDX, 10.0a loads it ahead of a copy of the
 * byte read before. */
void asm_dsp_wait(void);
#pragma aux asm_dsp_wait = \
    "mov edx,snd_dsp_ack_port" \
    "mov ecx,0ffffh" \
    "again: in al,dx" \
    "test al,80h" \
    "loope again" \
    modify [eax ecx edx];

/* out dx, al with the port loaded ahead of the value: `<conio.h>`'s outp
 * loads a value from memory first. 10.0a loads a call's register parameters
 * from the last, so the port is the second parameter. */
void asm_out(int value, int port);
#pragma aux asm_out = "out dx,al" parm [eax] [edx];

/* out 20h, al: a write to the interrupt controller's port with the port in
 * the instruction. outp(0x20, v) loads it into EDX (out dx, al), as asm_out
 * does with a port passed to it. */
void asm_out_20(uint8_t value);
#pragma aux asm_out_20 = "out 20h,al" parm [al];

/* rol al, 1: rotates a byte left by one, bit 7 into bit 0. 10.0a compiles
 * C's (v << 1 | v >> 7) on a uint8_t to shifts and an or, and `<stdlib.h>`'s
 * _rotl and _lrotl rotate the whole dword. */
uint8_t asm_rolb(uint8_t value);
#pragma aux asm_rolb = "rol al,1" parm [al] value [al];

/* lea ecx, [ebx - 2]: a value less 2 into a second register, the source
 * kept. 10.0a compiles C's `v - 2` to a copy and `sub reg, 2`, in the
 * variable's register or a new one; `lea` is its output only for a sum of two
 * registers or a scaled one. Exact modify: lea alters no other register, and
 * with the default list 10.0a moves a variable out of EAX. */
int asm_lea_sub2(int value);
#pragma aux asm_lea_sub2 = "lea ecx,[ebx-2]" parm [ebx] value [ecx] modify exact [ecx];

/* lea edi, [edx - 2]: the same for a value in EDX into EDI. C gives this lea
 * for the first of two such starts, not with the other one a macro's. */
int asm_lea_sub2_edi(int value);
#pragma aux asm_lea_sub2_edi = "lea edi,[edx-2]" parm [edx] value [edi] modify exact [edi];

/* xor eax, eax: a zero in EAX, placed where the statement stands. 10.0a puts
 * the xor of `hit = 0` after the copy of an argument that the next statement
 * makes. */
int asm_zero_eax(void);
#pragma aux asm_zero_eax = "xor eax,eax" value [eax] modify exact [eax];

/* and eax, 0Fh: a value's low nibble in EAX, the argument kept by the caller.
 * 10.0a's `(a & 0xf) == (b & 0xf)` computes the left nibble in place in EAX
 * and compares `cmp eax, edx`; with this macro for the right nibble it keeps
 * the left in EDX and compares `cmp edx, eax`, as 0x13cc00 does. */
int asm_and_f_eax(int value);
#pragma aux asm_and_f_eax = "and eax,0Fh" parm [eax] value [eax] modify exact [eax];

/* out dx, al; mov al, ah; out dx, al: a value's low and then second byte to
 * one port, port loaded ahead of the value as asm_out's. `<conio.h>`'s outpw
 * writes AX to the port in one out, and C's two outp calls load the port and
 * the value again for the second byte. */
void asm_out_w(int value, int port);
#pragma aux asm_out_w = "out dx,al" "mov al,ah" "out dx,al" parm [eax] [edx] modify exact [eax];

/* in al, dx: a read whose byte is not used, with the port loaded and no
 * `sub eax, eax` ahead as `<conio.h>`'s inp gives. */
uint8_t asm_in(int port);
#pragma aux asm_in = "in al,dx" parm [edx] value [al] modify exact [eax];

/* xor ah, 1: a byte held in AH turned over. C's `v ^ 1` on a byte global is
 * `xor byte ptr [v], 1`, or an AL operation, never AH. */
uint8_t asm_xor_ah_1(uint8_t value);
#pragma aux asm_xor_ah_1 = "xor ah,1" parm [ah] value [ah] modify exact [ah];

/* shl eax, cl: a shift of a value in EAX by a count in CL. */
int asm_shl_cl(int value, int count);
#pragma aux asm_shl_cl = "shl eax,cl" parm [eax] [ecx] value [eax] modify exact [eax];

/* No instruction: a value in EAX or in ECX where it is computed. With the
 * count of asm_shl_cl computed in a statement of its own into ECX, 10.0a folds
 * the `or` of two globals into `or ecx, [mem]` and loads the value into EAX
 * ahead of it; given both to the macro as arguments it loads each into its
 * own register and ors them there, or counts first. */
int asm_pass_eax(int value);
#pragma aux asm_pass_eax = parm [eax] value [eax] modify exact [];
int asm_pass_ecx(int value);
#pragma aux asm_pass_ecx = parm [ecx] value [ecx] modify exact [];

/* The same in EDX and in EDI. `asm_pass_edx(counter++)` on a volatile counter
 * puts the load of the expression's value in EDX where `counter++` alone uses
 * EAX; `asm_pass_edx(global)` in a statement of its own loads the next global
 * into EDX; `asm_pass_edi(1)` holds the constant stored to a flag in EDI where
 * the unpinned store takes EBP. 0x13a900 needs all three. */
int asm_pass_edx(int value);
#pragma aux asm_pass_edx = parm [edx] value [edx] modify exact [];
int asm_pass_edi(int value);
#pragma aux asm_pass_edi = parm [edi] value [edi] modify exact [];

/* No instruction: a value in EBX or in ESI where it is computed. */
int asm_pass_ebx(int value);
#pragma aux asm_pass_ebx = parm [ebx] value [ebx] modify exact [];
int asm_pass_esi(int value);
#pragma aux asm_pass_esi = parm [esi] value [esi] modify exact [];

/* The keyboard interrupt's read: zeroes EDX, sets bit 7 of port 61h, reads
 * the scan code from port 60h into BL, clears bit 7 of port 61h and returns
 * the code zero-extended in EDX. One fused step: the constant ports are
 * in the instructions, and C's inp and outp go through DX. */
int asm_kbd_read(void);
#pragma aux asm_kbd_read = \
    "xor edx,edx" \
    "in al,61h" \
    "or al,80h" \
    "out 61h,al" \
    "in al,60h" \
    "mov bl,al" \
    "in al,61h" \
    "and al,7fh" \
    "out 61h,al" \
    "mov dl,bl" \
    value [edx] modify exact [eax ebx edx];

#endif
