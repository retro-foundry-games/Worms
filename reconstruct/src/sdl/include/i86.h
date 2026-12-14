/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Watcom's <i86.h>, the part the units use. */
#ifndef SDL_PORT_I86_H
#define SDL_PORT_I86_H

struct DWORDREGS { unsigned int eax, ebx, ecx, edx, esi, edi, cflag; };
struct WORDREGS {
    unsigned short ax, hax, bx, hbx, cx, hcx, dx, hdx, si, hsi, di, hdi;
    unsigned int cflag;
};
struct BYTEREGS {
    unsigned char al, ah; unsigned short hax;
    unsigned char bl, bh; unsigned short hbx;
    unsigned char cl, ch; unsigned short hcx;
    unsigned char dl, dh; unsigned short hdx;
};
union REGS { struct DWORDREGS x; struct WORDREGS w; struct BYTEREGS h; };
union REGPACK {
    struct { unsigned int eax, ebx, ecx, edx, ebp, esi, edi;
             unsigned short ds, es, fs, gs; unsigned int flags; } x;
    struct { unsigned short ax, hax, bx, hbx, cx, hcx, dx, hdx, bp, hbp, si, hsi, di, hdi,
             ds, es, fs, gs; unsigned int flags; } w;
    struct { unsigned char al, ah; unsigned short hax; unsigned char bl, bh; unsigned short hbx;
             unsigned char cl, ch; unsigned short hcx; unsigned char dl, dh; unsigned short hdx; } h;
};
void intr(int vector, union REGPACK *regs);
struct SREGS { unsigned short es, cs, ss, ds, fs, gs; };

int int386(int vector, union REGS *in, union REGS *out);
int int386x(int vector, union REGS *in, union REGS *out, struct SREGS *sregs);
void segread(struct SREGS *sregs);
void _disable(void);
void _enable(void);
void delay(unsigned int milliseconds);

/* Flat model: a far pointer's offset is the address. */
#define FP_OFF(p) ((unsigned int)(p))
#define FP_SEG(p) ((unsigned short)0)

#endif
